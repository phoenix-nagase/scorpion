"""Schedule independent instructions around branch and load delays."""
import re
import sys

# Restrict to an unscheduled, non-likely branch on a fresh comparison.
BRANCH = re.compile(
    r"(?m)^\tsltu?\t(?P<reg>\$[23]),\$\d+,\$\d+\n"
    r"(?P<branch>\tb(?:eq|ne)\t(?P=reg),\$0,(?P<target>\$L\d+)\n)"
)
LOAD = re.compile(r"\tli\t(\$[23]),(0x[0-9a-fA-F]{8})[ \t]*(?:#[^\n]*)?\n")
JUMP = re.compile(
    r"\t\.set\tnoreorder\n\t\.set\tnomacro\n\tj\t\$L\d+\n"
    r"\txori\t\$\d+,\$\d+,0x[0-9a-fA-F]{1,4}\n"
    r"\t\.set\tmacro\n\t\.set\treorder\n\n\Z"
)


# A frame adjustment does not affect an absolute global load. Only move
# the load before the frame when its use still has an independent slot.
ENTRY = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n)"
    r"(?P<push>\tsubu\t\$sp,\$sp,(?P<size>[1-9]\d{0,4})\n)"
    r"(?P<load>\tlw\t\$3,[A-Za-z_]\w*\n)"
    r"(?=(?: #APP\n #NO_APP\n)?\tli\t\$2,)"
)

# With a stream passed by argument, a byte load and its pointer
# increment are independent of a leaf function's stack adjustment.
# The adjustment fills the load delay without touching the pointer.
BYTE_ENTRY = re.compile(
    r"(?m)^(?P<head>\t\.mask\t0x00000000,0\n\t\.fmask\t0x00000000,0\n)"
    r"(?P<push>\tsubu\t\$sp,\$sp,(?P<size>[1-9]\d{0,4})\n)"
    r"(?P<load>\tlbu\t\$(?:[89]|1[0-5]),0\((?P<src>\$[4-7])\)\n)"
    r"(?=\taddu\t(?P=src),(?P=src),1\n)"
)

# Fill the restored return address's load delay with an independent
# immediate operation. Handle both pre- and post-epilogue.py assembly.
TAIL = re.compile(
    r"(?m)^(?P<op>\tori\t\$2,\$2,0x[0-9a-fA-F]{1,4}\n)"
    r"(?P<load>\tlw\t\$31,(?P<offset>[1-9]\d{0,4})\(\$sp\)\n)"
    r"(?=(?:\t\.set\tnoreorder\n\tj\t\$31\n)?"
    r"\taddu\t\$sp,\$sp,(?P<size>[1-9]\d{0,4})\n"
    r"(?:\tj\t\$31\n|\t\.set\treorder\n)\t\.end\t)"
)


def schedule_frame(m):
    size = int(m['size'])
    if size > 32767 or size % 8:
        return m[0]
    if 'offset' in m.groupdict():
        offset = int(m['offset'])
        if offset >= size or offset % 4:
            return m[0]
        return m['load'] + m['op']
    return m['head'] + m['load'] + m['push']


# Move a second bounds check into the first branch's slot. On the
# fall-through path a direct jump skips the check. At the merge, both
# the branch and its delay instruction are independent of the old $2,
# and that delay instruction unconditionally replaces $2.
OTHER = r"\$(?:[3-9]|1[0-9]|2[0-5])"
BOUNDS = re.compile(
    r"(?m)^(?P<branch>\tb(?:eq|ne)\t\$2,\$0,(?P<target>\$L\d+)\n)"
    r"(?P<skip>\t\.set\tnoreorder\n\t\.set\tnomacro\n\tj\t(?P<join>\$L\d+)\n"
    rf"\tli\t{OTHER},(?:0x0000[0-9a-fA-F]{{4}}|-\d{{1,4}})[ \t]*(?:#[^\n]*)?\n"
    r"\t\.set\tmacro\n\t\.set\treorder\n\n(?P=target):\n)"
    rf"(?P<check>\tslt\t\$2,{OTHER},\d{{1,4}}\n)"
    r"(?=(?:[^:\n]+\n){1,8}(?P=join):\n(?: #APP\n #NO_APP\n)?"
    r"\t\.set\tnoreorder\n\t\.set\tnomacro\n"
    rf"\t(?:b(?:eq|ne)\t{OTHER},\$0,|b(?:gez|gtz|lez|ltz)\t{OTHER},)\$L\d+\n"
    rf"\t(?:sll\t\$2,{OTHER},\d+|li\t\$2,0x0000[0-9a-fA-F]{{4}}[ \t]*(?:#[^\n]*)?)\n)"
)


# A split high/low constant can use the same diamond when the
# fall-through jump copies two other registers and the join replaces
# the scratch register. Match only a single-instruction upper load.
UPPER = re.compile(
    r"(?m)^(?P<branch>\tb(?:eq|ne)\t\$2,\$0,(?P<target>\$L\d+)\n)"
    r"(?P<skip>(?: #APP\n #NO_APP\n)?\t\.set\tnoreorder\n\t\.set\tnomacro\n"
    rf"\tj\t(?P<join>\$L\d+)\n\tmove\t{OTHER},{OTHER}\n"
    r"\t\.set\tmacro\n\t\.set\treorder\n\n(?P=target):\n)"
    r"(?P<check>\tli\t\$2,(?P<upper>-?\d{1,10}|0x[\da-fA-F]{8})[ \t]*(?:#[^\n]*)?\n)"
    r"(?=(?: #APP\n #NO_APP\n)?"
    rf"\tlw\t{OTHER},\d{{1,4}}\({OTHER}\)\n"
    r"\tori\t\$2,\$2,0x[\da-fA-F]{1,4}\n"
    rf"\taddu\t{OTHER},{OTHER},\$2\n(?P=join):\n"
    r"\t\.set\tnoreorder\n\t\.set\tnomacro\n"
    rf"\tb(?:gez|ltz)\t{OTHER},\$L\d+\n\tmove\t\$2,{OTHER}\n)"
)


def schedule_bounds(m):
    if 'upper' in m.groupdict():
        upper = int(m['upper'], 16 if m['upper'].startswith('0x') else 10)
        if not -(1 << 31) <= upper < (1 << 32) or upper & 0xffff:
            return m[0]
    refs = re.findall(re.escape(m['target']) + r'(?!\w)', m.string)
    before = m.string[:m.start()]
    if len(refs) != 2 or before.rfind('\t.set\tnoreorder') > before.rfind('\t.set\treorder'):
        return m[0]
    return "\t.set\tnoreorder\n" + m['branch'] + m['check'] + "\t.set\treorder\n" + m['skip']


# The sequence handler has one spilled halfword argument. Its C declaration
# reserves a private slot for it before the compiler's spill area. Locate
# both slots from compiler output so the pass needs no frame offsets.
SCRATCH = re.compile(r"(?m)^\t# halfword spill (\d+)\(\$sp\)$")
HALF = re.compile(r"(?m)^\t(sh|lhu?)\t\$\d+,(\d+)\(\$sp\)$")
LOOP = re.compile(
    r"(?m)^(\$L\d+):\n(\tsll\t\$16,\$17,16\n)"
    r"(\tsra\t\$16,\$16,16\n(?:[^:\n]*\n){1,40}\tslt\t\$2,\$17,\$2\n)"
    r"\tbne\t\$2,\$0,\1\n"
)
MASK = re.compile(
    r"(?m)^(\tbeq\t\$2,\$0,\$L\d+\n)"
    r"( #APP\n\t# halfword spill \d+\(\$sp\)\n #NO_APP\n)"
    r"(\tandi\t\$3,\$22,0x00ff\n)"
)


def schedule_spill(text):
    scratch = SCRATCH.findall(text)
    if len(scratch) != 1 or text.count("\t.end\t") != 1:
        return text
    dest = int(scratch[0])
    stores = [int(n) for op, n in HALF.findall(text) if op == "sh" and int(n) > dest]
    if len(stores) != 1 or dest % 4 or stores[0] <= dest:
        return text
    source = stores[0]
    for line in SCRATCH.sub("", text).splitlines():
        ref = re.search(r",(\d+)\(\$sp\)", line)
        if ref:
            offset = int(ref[1])
            if dest <= offset < dest + 4 or (
                    source <= offset < source + 2 and (offset != source or not HALF.fullmatch(line))):
                return text
    text = HALF.sub(lambda m: m[0].replace(f",{source}(", f",{dest}("), text)
    # The annotated loop's sign-extension scratch dies on exit. Reuse
    # the next iteration's first shift on the back edge. The byte mask
    # is also safe on either edge, but repeated on fall-through.
    text = LOOP.sub(r"\1:\n\2\1_next:\n\3\t.set\tnoreorder\n"
                    r"\tbne\t$2,$0,\1_next\n\2\t.set\treorder\n", text)
    return MASK.sub(r"\t.set\tnoreorder\n\1\3\t.set\treorder\n\2\3", text)


# Some compiler/assembler combinations left an explicit load delay
# between the halves of an unaligned word. Enable only for those units.
PAIR = re.compile(r"(?m)^(\tlwl\t(\$\d+),(\d+)\((\$\d+)\)\n)"
                  r"(?=\tlwr\t\2,(\d+)\(\4\)\n)")


def space_pairs(text):
    return PAIR.sub(lambda m: m[1] + ("\tnop\n" if int(m[3]) == int(m[5]) + 3 else ""), text)


# The loop index is incremented before a non-likely branch. Its scaled
# value can replace the comparison result in the delay slot if the exit
# path overwrites that result before any read. Keep the shift at the
# original entry for the initial iteration and any other predecessors.
BACK_EDGE = re.compile(
    r"(?m)^\taddu\t(?P<idx>\$1[6-9]),(?P=idx),1\n"
    r"\tslt\t\$2,(?P=idx),[1-9][0-9]{0,3}\n"
    r"(?P<branch>\tbne\t\$2,\$0,(?P<target>\$L\d+)\n)"
    r"(?=(?: #APP\n #NO_APP\n)?\tsll\t\$3,(?P<source>\$1[6-9]),[1-9]\n"
    r"\tsubu\t\$3,\$3,(?P=source)\n\tsll\t\$2,\$3,[1-9]\n)"
)


def schedule_back_edges(text):
    for m in reversed(list(BACK_EDGE.finditer(text))):
        head = text[:m.start()]
        if head.rfind('\t.set\tnoreorder') > head.rfind('\t.set\treorder'):
            continue
        label = m['target']
        after = label + '_scaled'
        if after in text or text.count(label + ':\n') != 1:
            continue
        shift = f"\tsll\t$2,{m['idx']},2\n"
        entry = label + ':\n' + shift
        pos = head.rfind('\n' + entry)
        if pos < 0 or '\t.end\t' in head[pos:]:
            continue
        pos += 1 + len(entry)
        branch = m['branch'].replace(label, after)
        text = (text[:pos] + after + ':\n' + text[pos:m.start('branch')] +
                '\t.set\tnoreorder\n' + branch + shift + '\t.set\treorder\n' +
                text[m.end():])
    return text


# For integer scaling at entry the dividend is an absolute global,
# and a small positive constant divisor rules out both divide traps.
# Move independent saves past the arithmetic, retaining the original
# value of the remainder destination before it is overwritten.
SAVED_FRAME = (
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n)"
    r"(?P<push>\tsubu\t\$sp,\$sp,(?P<size>[1-9]\d{0,4})\n)"
    r"(?P<saves>(?:\tsw\t\$(?:1[6-9]|2[0-3]|fp|31),\d{1,5}\(\$sp\)\n){2,10})"
)

# A direct global load into a caller-saved register is also independent
# of the frame and its private save slots. Only move it across saves,
# never across other memory accesses or an address calculation.
GLOBAL_ENTRY = re.compile(
    SAVED_FRAME +
    r"(?P<load>\tlw\t\$[23],[A-Za-z_]\w*\n)"
    r"(?=\tla\t\$(?:[23]|1[6-9]|2[0-3]),[A-Za-z_]\w*\n)"
)

# The boot stack grows down below the overlays (docs/boot.md). A
# packed, absolute input inside the overlay RAM range cannot alias
# private save slots. Keep the global resets and byte loads in order.
PACKED_ENTRY = re.compile(
    SAVED_FRAME +
    r"(?P<load>\tli\t\$2,-1[ \t]*(?:#[^\n]*)?\n"
    r"(?:\tsw\t\$2,[A-Za-z_]\w*\n){2}"
    r"\tlbu\t\$2,(?P<middle>-\d{10})\n"
    r"\tlbu\t\$3,(?P<low>-\d{10})\n"
    r"\tsll\t\$2,\$2,8\n\tor\t\$3,\$3,\$2\n"
    r"\tlbu\t\$2,(?P<high>-\d{10})\n)"
    r"(?=\tla\t\$4,[A-Za-z_]\w*\n)"
)

DIV_ENTRY = re.compile(
    SAVED_FRAME +
    r"(?P<div>\tlw\t(?P<src>\$[23]),[A-Za-z_]\w*\n"
    r"\tli\t(?P<factor>\$[23]),0x0000(?P<num>[0-9a-fA-F]{4})[ \t]*(?:#[^\n]*)?\n"
    r"(?: #APP\n #NO_APP\n)?(?:\tsll\t(?P=src),(?P=src),[1-9]\d?\n)?"
    r"\tdiv\t(?P<dst>\$[2-7]),(?P=src),(?P=factor)\n)"
    r"(?P<rem>\trem\t(?P<out>\$(?:1[6-9]|2[0-3])),(?P=dst),(?P=factor)\n)?"
)


def schedule_entry(m):
    size = int(m['size'])
    if size > 32767 or size % 8:
        return m[0]
    saved = {}
    offsets = set()
    for line in m['saves'].splitlines(keepends=True):
        reg, off = line.split('\t')[2].split(',')
        offset = int(off.split('(')[0])
        if reg in saved or offset in offsets or offset >= size or offset % 4:
            return m[0]
        offsets.add(offset)
        saved[reg] = line
    if 'low' in m.groupdict():
        low, middle, high = (int(m[key]) + (1 << 32) for key in ('low', 'middle', 'high'))
        if not 0x80023000 <= low < high < 0x80200000 or (middle, high) != (low + 1, low + 2):
            return m[0]
    if 'load' in m.groupdict():
        return m['head'] + m['load'] + m['push'] + m['saves']
    if not 0 < int(m['num'], 16) < 32768 or m['factor'] in (m['src'], m['dst']):
        return m[0]
    prefix = m['head'] + m['div'] + m['push']
    if m['rem']:
        if m['out'] not in saved:
            return m[0]
        prefix += saved.pop(m['out']) + m['rem']
    return prefix + ''.join(saved.values())


# A non-likely beq executes its slot regardless of direction. Move only
# the immediately preceding signed multiply. It touches HI/LO and no GPR,
# so the branch still tests the same mask and both paths see the product.
# Require a completed, reordered branch before it and an immediate low-word
# read on fall-through. No other instruction can enter or leave this slot.
PRODUCT = re.compile(
    r"(?m)^(?P<head>\tbne\t\$2,\$0,(?P<target>\$L\d+)\n"
    r"\tandi\t\$2,\$[4-7],0x0001\n\t\.set\tmacro\n\t\.set\treorder\n\n)"
    r"(?P<mult> #APP\n\tmult \$1[6-9],\$1[6-9]\n #NO_APP\n)"
    r"(?P<branch>\tbeq\t\$2,\$0,(?P=target)\n)"
    r"(?= #APP\n\tmflo \$2\n\tnop\n\tnop\n #NO_APP\n)"
)


def prepare(text):
    text = PRODUCT.sub(r"\g<head>\t.set\tnoreorder\n\g<branch>\g<mult>\t.set\treorder\n", text)
    text = PACKED_ENTRY.sub(schedule_entry, text)
    text = GLOBAL_ENTRY.sub(schedule_entry, text)
    text = DIV_ENTRY.sub(schedule_entry, text)
    text = schedule_back_edges(text)
    text = schedule_spill(text)
    text = UPPER.sub(schedule_bounds, text)
    text = BOUNDS.sub(schedule_bounds, text)
    text = BYTE_ENTRY.sub(schedule_frame, text)
    text = TAIL.sub(schedule_frame, ENTRY.sub(schedule_frame, text))
    for m in reversed(list(BRANCH.finditer(text))):
        reg, target = m['reg'], m['target']
        label = target + ':\n'
        pos = text.find('\n' + label, m.end() - 1) + 1
        if not pos or '\t.end\t' in text[m.end():pos]:
            continue
        load = LOAD.match(text, pos + len(label))
        if not load or load[1] != reg:
            continue
        value = int(load[2], 16)
        if value > 65535 and value & 65535:
            continue
        body = text[m.end():pos]
        if body.startswith(load[0]) and JUMP.search(body):
            # Both paths start with the same load. Only remove the target's
            # copy if it has no fall-through or other incoming reference.
            if len(re.findall(re.escape(target) + r'(?!\w)', text)) != 2:
                continue
            body = body[len(load[0]):] + label
        else:
            # Fall-through writes the tested register before any use.
            # Keep its later load and bypass that load on the taken edge.
            op = re.match(r"\taddu\t(\$\d+),(\$\d+),(\$\d+)\n", body)
            if not op or reg in op.groups():
                continue
            kill = LOAD.match(body, op.end())
            if not kill or kill[1] != reg:
                continue
            after = target + '_slot'
            if after in text:
                continue
            body += label + load[0] + after + ':\n'
            target = after
        branch = m['branch'].replace(m['target'], target)
        text = (text[:m.start('branch')] + "\t.set\tnoreorder\n" + branch +
                load[0] + "\t.set\treorder\n" + body + text[load.end():])
    return text


# Some assemblers encode short local jumps as unconditional branches.
# Leave the original delay instruction intact. Limit the span to nearby
# labels in the same function, with no data or section changes in between.
LOCAL_JUMP = re.compile(r"(?m)^\tj\t(\$L\d+)\n")
SHORT_LINE = re.compile(
    r"(?:\$L\d+:| #(?:NO_)?APP|\t#nop|\t\.set\t(?:no)?(?:reorder|macro)"
    r"|\t(?:addu|addiu|beq|bne|j|jal|la|lbu|li|lui|lw|move|or|ori|sb|sll)"
    r"\t[ \t$\w,().%-]+(?:#[^\n]*)?)?"
)


def short_jumps(text):
    def replace(match):
        for line in text[match.end():].split("\n", 96)[:96]:
            if line == match[1] + ":":
                return "\tbeq\t$0,$0," + match[1] + "\n"
            if not SHORT_LINE.fullmatch(line):
                break
        return match[0]
    return LOCAL_JUMP.sub(replace, text)


if __name__ == '__main__':
    text = prepare(sys.stdin.read())
    if "--short-jumps" in sys.argv:
        text = short_jumps(text)
    sys.stdout.write(space_pairs(text) if "--space-pairs" in sys.argv else text)

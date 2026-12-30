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


def schedule_bounds(m):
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


def prepare(text):
    text = schedule_back_edges(text)
    text = schedule_spill(text)
    text = BOUNDS.sub(schedule_bounds, text)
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


if __name__ == '__main__':
    text = prepare(sys.stdin.read())
    sys.stdout.write(space_pairs(text) if "--space-pairs" in sys.argv else text)

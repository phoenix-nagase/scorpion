"""Schedule independent frame saves and an argument copy before maspsx."""
import re
import sys

# Keep the global load and stack adjustment in place. Restrict the branch
# to a non-likely test of that load, disjoint from the argument copy.
SAVE = r"\tsw\t\$(?:1[6-9]|2[0-3]|31),[0-9]{1,5}\(\$sp\)\n"
ENTRY = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n"
    r"\tlw\t\$(?P<tmp>[23]),[A-Za-z_]\w*\n"
    r"\tsubu\t\$sp,\$sp,(?P<size>\d{1,5})\n)"
    rf"(?P<before>(?:{SAVE})+)"
    r"(?P<copy>\tmove\t\$(?P<dest>1[6-9]|2[0-3]),\$[4-7]\n)"
    rf"(?P<after>(?:{SAVE})*)"
    r"(?P<branch>\t\.set\tnoreorder\n\t\.set\tnomacro\n"
    r"\t(?:b(?:lez|gez|gtz|ltz)\t\$(?P=tmp),|b(?:eq|ne)\t\$(?P=tmp),\$0,)\$L\d+\n)"
    rf"(?P<slot>{SAVE})(?=\t\.set\tmacro\n\t\.set\treorder\n)"
)


# Straight-line frames may also have a copy between register saves.
STRAIGHT = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n"
    r"\tsubu\t\$sp,\$sp,(?P<size>\d{1,5})\n)"
    rf"(?P<before>(?:{SAVE})+)"
    r"(?P<copy>\tmove\t\$(?P<dest>1[6-9]|2[0-3]),\$[4-7]\n)"
    rf"(?P<after>(?:{SAVE})+)"
)


# A count argument can be spilled with the frame saves, before setting
# up pointers in a caller-owned work area. Accept only a base loaded from
# an incoming stack argument and offsets derived from that base. Neither
# the caller's work area nor its arguments can alias a private frame slot.
SAVED = r"(?:1[6-9]|2[0-3]|fp)"
OFFSET = r"(?:0|[1-9][0-9]{0,4})"
SPILL = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n"
    rf"\tsubu\t\$sp,\$sp,(?P<size>{OFFSET})\n"
    rf"\tsw\t\$(?P<base>{SAVED}),{OFFSET}\(\$sp\)\n"
    rf"\tlw\t\$(?P=base),(?P<work>{OFFSET})\(\$sp\)\n"
    rf"(?:\tsw\t\$(?:{SAVED}|31),{OFFSET}\(\$sp\)\n"
    rf"|\tmove\t\${SAVED},\$(?:0|[4-7])\n)+)"
    rf"(?P<setup>(?:\taddu\t\${SAVED},\$(?P=base),{OFFSET}\n)+"
    rf"(?:\tsw\t\${SAVED},{OFFSET}\(\$(?P=base)\)\n)+"
    rf"\t#\.set\tvolatile\n\tlw\t\${SAVED},(?P<arg>{OFFSET})\(\$sp\)\n"
    rf"\t#\.set\tnovolatile\n\taddu\t\$(?:[89]|1[0-5]),\$(?P=base),{OFFSET}\n)"
    rf"(?P<spill>\tsw\t\$(?P<count>[4-7]),(?P<slot>{OFFSET})\(\$sp\)\n)"
    r"(?=\t\.set\tnoreorder\n\t\.set\tnomacro\n"
    r"\tbeq\t\$(?P=count),\$0,\$L\d+\n)"
)


def schedule_spill(match):
    size, work, arg, slot = (int(match[key]) for key in ('size', 'work', 'arg', 'slot'))
    if size % 8 or not 16 <= slot < size <= 32767 or slot % 4:
        return match[0]
    if any(n % 4 or not size + 16 <= n <= 32767 for n in (work, arg)):
        return match[0]
    saves = re.findall(r"\tsw\t\$\w+,(\d+)\(\$sp\)", match['head'])
    if any(int(n) % 4 or not slot < int(n) < size for n in saves):
        return match[0]
    base = match['base']
    if f"\tmove\t${base}," in match['head'] or f"\taddu\t${base}," in match['setup']:
        return match[0]
    return match['head'] + match['spill'] + match['setup']



# The incoming stack word is outside this frame. Only move a scalar
# remainder by a positive immediate, so neither division trap can fire.
REMAINDER = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n"
    rf"\tsubu\t\$sp,\$sp,(?P<size>{OFFSET})\n)"
    rf"(?P<saves>(?:{SAVE})+)"
    rf"(?P<first>\tsw\t\$(?P<reg>1[6-9]|2[0-3]),{OFFSET}\(\$sp\)\n)"
    rf"(?P<math>\tlw\t\$(?P=reg),(?P<arg>{OFFSET})\(\$sp\)\n"
    r"\tli\t\$(?P<div>[23]),0x(?P<literal>[0-9a-fA-F]{8})[ \t]*(?:#[^\n]*)?\n"
    r"(?: #APP\n #NO_APP\n)?"
    r"\trem\t\$(?P=reg),\$(?P=reg),\$(?P=div)\n)"
)


def schedule_remainder(match):
    size, arg = int(match['size']), int(match['arg'])
    if size % 8 or arg % 4 or not size + 16 <= arg <= 32764:
        return match[0]
    if not 0 < int(match['literal'], 16) <= 32767:
        return match[0]
    regs, slots = set(), set()
    for line in (match['saves'] + match['first']).splitlines():
        reg, slot = map(int, re.findall(r'\d+', line))
        if slot >= size or slot % 4 or reg in regs or slot in slots:
            return match[0]
        regs.add(reg)
        slots.add(slot)
    return match['head'] + match['first'] + match['math'] + match['saves']


# A branch comparing an entry flag to an immediate always executes its
# delay slot. Only move a private frame save over an empty constraint
# and a constant load into a different, caller-saved register.
FLAG_TEST = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n"
    r"\tlw\t\$(?P<flag>[23]),[A-Za-z_]\w*\n"
    rf"\tsubu\t\$sp,\$sp,(?P<size>{OFFSET})\n)"
    rf"(?P<saves>(?:{SAVE})+)(?P<slot>{SAVE})"
    r"(?P<setup> #APP\n #NO_APP\n"
    r"\tli\t\$(?P<literal>[23]),0x0000[0-9a-fA-F]{4}[ \t]*(?:#[^\n]*)?\n)"
    r"(?P<branch>\tb(?:eq|ne)\t\$(?P=flag),\$(?P=literal),\$L\d+\n)"
)


def schedule_flag_test(match):
    size = int(match['size'])
    if size > 32767 or size % 8 or match['flag'] == match['literal']:
        return match[0]
    regs, slots = set(), set()
    for line in (match['saves'] + match['slot']).splitlines():
        reg, slot = map(int, re.findall(r'\d+', line))
        if slot % 4 or not 16 <= slot < size or reg in regs or slot in slots:
            return match[0]
        regs.add(reg)
        slots.add(slot)
    return (match['head'] + match['saves'] + match['setup'] +
            "\t.set\tnoreorder\n" + match['branch'] + match['slot'] + "\t.set\treorder\n")


# A scaled argument can index a global table before the remaining saves.
# The address calculation uses caller-saved temps and writes just one
# saved register. A direct global load cannot alias a private save slot.
INDEXED_GLOBAL = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n"
    rf"\tsubu\t\$sp,\$sp,(?P<size>{OFFSET})\n)"
    rf"(?P<saves>(?:{SAVE}){{2,9}})"
    r"(?P<setup>\tsll\t\$2,\$[4-7],[1-9]\n"
    r"(?:\tsubu\t\$[23],\$[23],\$[2-7]\n|\tsll\t\$[23],\$[23],[1-9]\n){1,8}"
    r"\tla\t\$2,[A-Za-z_]\w*\n"
    r"\taddu\t\$(?P<dest>1[6-9]|2[0-3]),\$3,\$2\n"
    r"\tlw\t\$3,[A-Za-z_]\w*\n)"
    r"(?=\tsw\t\$0,[0-9]+\(\$(?P=dest)\)\n)"
)


def schedule_indexed_global(match):
    size = int(match['size'])
    if size > 32767 or size % 8:
        return match[0]
    saves, slots = {}, set()
    for line in match['saves'].splitlines(True):
        reg, offset = re.findall(r'\d+', line)
        slot = int(offset)
        if slot % 4 or not 16 <= slot < size or reg in saves or slot in slots:
            return match[0]
        saves[reg] = line
        slots.add(slot)
    if match['dest'] not in saves:
        return match[0]
    first = saves.pop(match['dest'])
    return match['head'] + first + match['setup'] + ''.join(saves.values())


# A leaf reading a word count from its incoming pointer can use the
# frame adjustment for load latency. Neither instruction reads or writes
# the other's operand, and the next instruction copies the old pointer.
LEAF_COUNT = re.compile(
    r"(?m)^(?P<head>\t\.mask\t0x00000000,0\n\t\.fmask\t0x00000000,0\n)"
    r"(?P<push>\tsubu\t\$sp,\$sp,8\n)"
    r"(?P<load>\tlw\t\$6,0\(\$4\)\n)"
    r"(?=\tmove\t\$7,\$4\n\taddu\t\$4,\$4,4\n"
    r"\t\.set\tnoreorder\n\t\.set\tnomacro\n\tbeq\t\$6,\$0,\$L\d+\n)"
)


# Group the save of the loop counter with the saved incoming parameters.
# Only reorder adjacent, disjoint private stores. The counter is cleared
# in the branch delay slot and the address setup writes another register.
COUNT_SAVE = re.compile(
    r"(?m)^\t\.fmask\t0x00000000,0\n\tlw\t\$3,[A-Za-z_]\w*\n"
    rf"\tsubu\t\$sp,\$sp,(?P<size>{OFFSET})\n"
    rf"{SAVE}\tmove\t\$20,\$4\n{SAVE}\tmove\t\$21,\$5\n"
    rf"(?P<stores>(?:{SAVE}){{3,7}})"
    r"\taddu\t\$2,\$3,\d{1,4}\n #APP\n #NO_APP\n"
    r"\tmove\t\$19,\$2\n #APP\n #NO_APP\n\tsw\t\$19,[A-Za-z_]\w*\n"
    r"\t\.set\tnoreorder\n\t\.set\tnomacro\n\tbeq\t\$21,\$0,\$L\d+\n"
    r"\tmove\t\$(?P<counter>1[6-8]),\$0\n"
)


def schedule_count_save(match):
    size = int(match['size'])
    if size > 32767 or size % 8:
        return match[0]
    regs, slots = set(), set()
    for line in re.findall(SAVE, match[0]):
        reg, offset = re.findall(r'\d+', line)
        slot = int(offset)
        if slot % 4 or not 16 <= slot < size or reg in regs or slot in slots:
            return match[0]
        regs.add(reg)
        slots.add(slot)
    stores = match['stores'].splitlines(True)
    stores.sort(key=lambda line: not line.startswith(f"\tsw\t${match['counter']},"))
    return match[0].replace(match['stores'], ''.join(stores))


def schedule_tape_setup(text):
    # PAL flight HUD uses the second unit conversion load's delay for the
    # frame allocation. Only move the saves over straight-line arithmetic
    # and independent global accesses that leave sp and ra alone.
    if '\ninitFlightHud:\n' not in text:
        return text
    save = '\tsubu\t$sp,$sp,24\n\tsw\t$31,16($sp)\n'
    before, found, body = text.partition(save)
    load = '\tlw\t$4,gAimWarningLimit\n'
    prefix, tail, after = body.partition(load)
    if not found or not tail or not prefix.startswith('\tlw\t$4,gFlightTurnScale\n'):
        return text
    for line in prefix.splitlines():
        if (not re.fullmatch(r'\t(?:#nop|(?:lw|sw|sll|addu|subu)\t[^\n]+)', line)
                or re.search(r'\$(?:sp|ra|29|31)\b', line)):
            return text
    return before + prefix + load + save + after


def prepare(text):
    text = schedule_tape_setup(text)
    text = COUNT_SAVE.sub(schedule_count_save, text)
    text = LEAF_COUNT.sub(r"\g<head>\g<load>\g<push>", text)
    text = INDEXED_GLOBAL.sub(schedule_indexed_global, text)
    text = FLAG_TEST.sub(schedule_flag_test, text)
    text = REMAINDER.sub(schedule_remainder, text)

    def schedule(match):
        size = int(match['size'])
        if size > 32767 or size % 8:
            return match[0]
        saves = {}
        regs = set()
        for group in ('before', 'after', 'slot'):
            if group not in match.re.groupindex:
                continue
            for line in match[group].splitlines(True):
                reg, offset = re.findall(r'\d+', line)
                offset = int(offset)
                if reg in regs or offset in saves or offset % 4 or offset >= size:
                    return match[0]
                regs.add(reg)
                saves[offset] = line
            if match['dest'] not in regs:
                return match[0]
        ordered = ''.join(saves[k] for k in sorted(saves, reverse=True))
        return match['head'] + ordered + match.groupdict().get('branch', '') + match['copy']

    text = SPILL.sub(schedule_spill, text)
    return ENTRY.sub(schedule, STRAIGHT.sub(schedule, text))


if __name__ == "__main__":
    sys.stdout.write(prepare(sys.stdin.read()))

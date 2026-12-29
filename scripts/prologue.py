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


def prepare(text):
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

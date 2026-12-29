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

    return ENTRY.sub(schedule, STRAIGHT.sub(schedule, text))


if __name__ == "__main__":
    sys.stdout.write(prepare(sys.stdin.read()))

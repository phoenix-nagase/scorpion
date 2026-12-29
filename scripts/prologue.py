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
    r"\tb(?:lez|gez|gtz|ltz)\t\$(?P=tmp),\$L\d+\n)"
    rf"(?P<slot>{SAVE})(?=\t\.set\tmacro\n\t\.set\treorder\n)"
)


# A straight-line frame may have the return-address save after a saved
# register and its incoming argument copy. Move only the independent store.
STRAIGHT = re.compile(
    r"(?m)^(?P<head>\t\.fmask\t0x00000000,0\n"
    r"\tsubu\t\$sp,\$sp,(?P<size>\d{1,5})\n)"
    r"(?P<body>\tsw\t\$(?P<reg>1[6-9]|2[0-3]),(?P<low>\d{1,5})\(\$sp\)\n"
    r"\tmove\t\$(?P=reg),\$[4-7]\n)"
    r"(?P<ra>\tsw\t\$31,(?P<high>\d{1,5})\(\$sp\)\n)"
)


def prepare(text):
    def order_saves(match):
        size, low, high = (int(match[k]) for k in ('size', 'low', 'high'))
        if size % 8 or low % 4 or high % 4 or not low < high < size <= 32767:
            return match[0]
        return match['head'] + match['ra'] + match['body']

    def schedule(match):
        size = int(match['size'])
        if size > 32767 or size % 8:
            return match[0]
        saves = {}
        regs = set()
        for group in ('before', 'after', 'slot'):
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
        return match['head'] + ordered + match['branch'] + match['copy']

    return ENTRY.sub(schedule, STRAIGHT.sub(order_saves, text))


if __name__ == "__main__":
    sys.stdout.write(prepare(sys.stdin.read()))

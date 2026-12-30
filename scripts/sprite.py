"""Fill independent load delays in GS sprite and model packet setup."""
import re
import sys


# The packet arena passed to the GS library is distinct from its display
# offset globals. Writing the packet color cannot modify gGsOffsetY. The
# volatile marker is a compiler scheduling aid, not an MMIO access.
# $2 is dead after the last color component, and neither the independent
# length setup nor the store uses it. Both fill the load delay safely.
FAST_PATH = re.compile(
    r"(?m)^(?P<head>\tlhu\t\$7,gGsOffsetX\n"
    r"\tor\t\$3,\$3,\$2\n"
    r"\taddu\t\$8,\$8,\$7\n)"
    r"(?P<store>\tli\t\$7,0x00000005[ \t]*(?:#[^\n]*)?\n"
    r"\t#\.set\tvolatile\n\tsw\t\$3,8\(\$4\)\n\t#\.set\tnovolatile\n)"
    r"(?P<load>\tlhu\t\$2,gGsOffsetY\n)"
    r"(?=\tlh\t\$3,24\(\$16\)\n\taddu\t\$9,\$9,\$2\n)"
)


# On the fall-through from the diagnostic call, the saved counter is
# reloaded just before the loop latch. Start the upper-bound load at
# the latch label, leaving the counter increment in its delay slot.
# Neither instruction modifies the other one's operands.
PACKET_LOOP = re.compile(
    r"(?m)^(?P<head>\tlw\t\$6,32\(\$sp\)\n\$L\d+:\n)"
    r"(?P<step>\taddu\t\$6,\$6,1\n)"
    r"(?P<load>\tlw\t\$7,16\(\$sp\)\n)"
    r"(?=\t#nop\n\tsltu\t\$2,\$6,\$7\n)"
)


def schedule(text, name, pattern, replacement):
    before, entry, body = text.partition(f"\t.ent\t{name}\n")
    code, end, after = body.partition(f"\t.end\t{name}\n")
    if not end or len(pattern.findall(code)) != 1:
        return text
    return before + entry + pattern.sub(replacement, code) + end + after


def prepare(text):
    text = schedule(text, "gsSortRotatedSprite", FAST_PATH, r"\g<head>\g<load>\g<store>")
    return schedule(text, "gsBuildModelPackets", PACKET_LOOP, r"\g<head>\g<load>\g<step>")


if __name__ == '__main__':
    sys.stdout.write(prepare(sys.stdin.read()))

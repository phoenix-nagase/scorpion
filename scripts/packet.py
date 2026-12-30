"""Fill the empty initial branch slot in the geometry packet loops."""
import re
import sys

# The ordering table base loads even for an empty batch. The count test
# reads a separate register and both successors leave a load delay.
ENTRY = re.compile(
    r"(?m)^(?P<load>\tlw\t\$8,4\(\$25\)\n)"
    r"(?P<test>\tbeq\t\$(?:7|24),\$0,(?P<target>\$L\d+)\n)"
    r"(?=(?: #(?:NO_)?APP\n)*\tlw\t\$9,8\(\$25\)\n)"
)


# The original clip loop branches over an unconditional exit. In the
# lighting variant the first normal loads on both paths, either at the
# branch target or in the exit delay slot. It does not affect the CPU test.
CLIP = re.compile(
    r"(?m)^(?P<read>\tmfc2 \$2, \$24\n\tnop\n)"
    r"(?P<normal>\tlwc2 \$0, 0\(\$7\)\n)?"
    r" #NO_APP\n\tblez\t\$2,(?P<exit>\$L\d+)\n #APP\n"
    r"(?=\t(?:swc2 \$12, 0\(\$[78]\)|lwc2 \$1, 4\(\$7\))\n)"
)


def split_clip(match):
    exit_label = match['exit']
    visible = exit_label + '_visible'
    slot = match['normal'] or '\tnop\n'
    if visible in match.string:
        return match[0]
    branch = ("\t.set\tnoreorder\n\tbgtz\t$2," + visible + "\n\tnop\n"
              "\tb\t" + exit_label + "\n")
    if match['normal']:
        branch += visible + ':\n' + slot
    else:
        branch += slot + visible + ':\n'
    return match['read'] + " #NO_APP\n" + branch + "\t.set\treorder\n #APP\n"


# A local jump straight to a leaf return can return directly. The two
# instructions have the same empty delay slot under -fno-delayed-branch.
LEAF = re.compile(r"(?m)^\tj\t(?P<exit>\$L\d+)\n(?=\$L\d+:\n)")


def direct_returns(text):
    def direct(match):
        end = text.find("\t.end\t", match.end())
        target = "\n" + match['exit'] + ":\n\tj\t$31\n"
        if end >= 0 and text[match.end():end].endswith(target):
            return "\tj\t$31\n"
        return match[0]
    return LEAF.sub(direct, text)


def prepare(text):
    def fill(match):
        label = re.escape(match["target"])
        if not re.search(r"^" + label + r":\n(?: #(?:NO_)?APP\n)*\tmove\t\$2,\$[467]\n", text[match.end():], re.M):
            return match[0]
        return "\t.set\tnoreorder\n" + match["test"] + match["load"] + "\t.set\treorder\n"
    return direct_returns(CLIP.sub(split_clip, ENTRY.sub(fill, text)))


if __name__ == "__main__":
    sys.stdout.write(prepare(sys.stdin.read()))

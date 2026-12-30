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


# The two winding tests share a positive edge. Keep the unconditional
# rejection after the second test so both accepted faces branch forward.
PAIR = re.compile(
    r"(?m)^(\tbgtz\t(\$\d+),(\$L\d+)\n)\tblez\t(\$\d+),(\$L\d+)\n(?=\3:\n)"
)


def separate_exit(text):
    return PAIR.sub(r"\1\tbgtz\t\4,\3\n\tbeq\t$0,$0,\5\n", text)


# A taken branch has already calculated the high half in its delay slot.
# Skip the repeated shift for this edge alone, preserving other entries.
SHIFT = re.compile(
    r"(?m)^(\tbgez\t(\$\d+),)(\$L\d+)\n"
    r"(\tsra\t\$\d+,\2,15\n)((?:[^\n]*\n){1,26}\3:\n #APP\n #NO_APP\n)\4"
)


def shorten(text):
    def redirect(m):
        new = m[3] + '_shifted'
        if new in text:
            return m[0]
        return m[1] + new + '\n' + m[4] + m[5] + m[4] + new + ':\n'

    text = SHIFT.sub(redirect, text)
    return re.sub(r"(?m)^\tj\t(\$L\d+)\n(?=\tsubu\t(\$\d+),\$0,\2\n"
                  r"(?:[^\n]*\n){1,10}\1:\n)", r"\tbeq\t$0,$0,\1\n", text)


# The next plane comparison may run in a branch delay slot. All exits
# share a target, and the assembler temporary is dead there.
PLANE = re.compile(
    r"(?m)^(?P<group>(?:\tsltu?\t\$1,\$\d+,\$\d+\n #APP\n #NO_APP\n"
    r"\tbeq\t\$1,\$0,\$L\d+\n){3,4})(?=\tmove\t\$2,\$4\n)"
)


def schedule_plane(match):
    lines = [line for line in match[0].splitlines(True) if line.startswith("\t")]
    dest = lines[1].split(",")[-1]
    if any(branch != lines[1] for branch in lines[3::2]):
        return match[0]
    if dest.rstrip() + ":\n" not in match.string[match.end():]:
        return match[0]
    return ("\t.set noat\n\t.set\tnoreorder\n" + "".join(lines) +
            "\tnop\n\t.set\treorder\n\t.set at\n")


# In the root lookup the right shift uses a constant which the other
# path can safely load too. That path only uses the normalized index.
ROOT_SHIFT = re.compile(
    r"(?m)^(\tsll\t\$12,\$4,\$11\n #APP\n #NO_APP\n)\tj\t(\$L\d+)\n"
    r"(\$L\d+:\n #APP\n)(\taddiu \$11,\$0,24\n)"
    r"(?=\tsub \$11,\$11,\$10\n #NO_APP\n\tsra\t\$12,\$4,\$11\n"
    r" #APP\n #NO_APP\n\2:\n #APP\n\taddi \$12,\$12,-64\n)"
)
ROOT_RETURN = re.compile(
    r"(?m)^(\taddiu \$2,\$0,(?:0|-1)\n) #NO_APP\n\$L\d+:\n"
    r"\tj\t\$31\n(?=\t\.end\tgs(?:LengthRoot|FixedRoot|InverseLength)\n)"
)


def root_slots(text):
    text = ROOT_SHIFT.sub(r"\1\t.set\tnoreorder\n\tbeq\t$0,$0,\2\n"
                          r"\3\4\t.set\treorder\n", text)
    text = re.sub(r"(?m)^(\tsrl\t\$2,\$13,\$9\n)\tj\t\$31\n(?=\$L\d+:\n)",
                  r"\t.set\tnoreorder\n\tj\t$31\n\1\t.set\treorder\n", text)
    return ROOT_RETURN.sub(r"\t.set\tnoreorder\n\tj\t$31\n\1 #NO_APP\n\t.set\treorder\n", text)


# The stack fault call is stackless. The high half of the link address
# may be loaded on either path ($at is scratch), and the low half of the
# diagnostic pointer belongs in the call slot.
FAULT = re.compile(
    r"(?m)^(\t(?:bne\t\$1,\$0|bgtz\t\$14),\$L\d+\n)"
    r" #APP\n(?:\t\.set at\n)?\tsw \$31,(gMatrixLink)\n #NO_APP\n"
    r"\tla\t\$4,(gMatrix(?:Over|Under)flow)\n #APP\n\tjal bootPrintf\n"
    r"(?=\tlw \$31,\2\n\tnop\n #NO_APP\n\tj\t\$31\n)"
)


def fault_slots(m):
    # Uppercase SW passes the explicit low relocation through maspsx
    # without a second expansion of the already split address.
    return ("\t.set noat\n\t.set\tnoreorder\n" + m[1] +
            f"\tlui $1,%hi({m[2]})\n\tSW $31,%lo({m[2]})($1)\n"
            f"\tlui $4,%hi({m[3]})\n\tjal bootPrintf\n\taddiu $4,$4,%lo({m[3]})\n"
            "\t.set\treorder\n\t.set at\n")


# Both paths store the first coordinate. Share that store between the
# reject branch's slot and the start of the accepted path.
BACK = re.compile(
    r"(?m)^(\tbltz\t\$9,)(\$L\d+)\n #APP\n(\taddiu \$2,\$0,-1\n)"
    r"(\tswc2 \$12, 0\(\$7\)\n) #NO_APP\n\tj\t(\$L\d+)\n"
    r"\2:\n #APP\n\4 #NO_APP\n"
)


def share_store(m):
    if m[5] + ":\n\tj\t$31\n\t.end\tgsProjectBack\n" not in m.string[m.end():]:
        return m[0]
    return ("\t.set\tnoreorder\n" + m[1] + m[2] + "\n\tnop\n" + m[3] +
            "\tbeq\t$0,$0," + m[5] + "\n" + m[2] + ":\n" + m[4] + "\t.set\treorder\n")


def prepare(text):
    text = BACK.sub(share_store, text)
    text = PLANE.sub(schedule_plane, text)
    text = re.sub(r"(?m)^(\taddu\t\$6,\$6,-1\n #APP\n #NO_APP\n)\tj\t(\$L\d+)\n"
                  r"(?=\$L\d+:\n(?:[^\n]*\n){1,150}\2:\n)",
                  r"\1\tbeq\t$0,$0,\2\n", text)
    text = shorten(text)
    def fill(match):
        label = re.escape(match["target"])
        if not re.search(r"^" + label + r":\n(?: #(?:NO_)?APP\n)*\tmove\t\$2,\$[467]\n", text[match.end():], re.M):
            return match[0]
        return "\t.set\tnoreorder\n" + match["test"] + match["load"] + "\t.set\treorder\n"
    # The lit batch loop exits past a short rejected-face path.
    text = re.sub(r"(?m)^(\tbne\t\$24,\$0,\$L\d+\n)\tj\t(\$L\d+)\n"
                  r"(?=\$L\d+:\n\taddu\t\$4,\$4,\d+\n(?:[^\n]*\n){1,12}\2:\n)",
                  r"\1\tbeq\t$0,$0,\2\n", text)
    text = separate_exit(direct_returns(CLIP.sub(split_clip, ENTRY.sub(fill, text))))
    return FAULT.sub(fault_slots, root_slots(text))


if __name__ == "__main__":
    sys.stdout.write(prepare(sys.stdin.read()))

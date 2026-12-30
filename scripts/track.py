"""Reuse short-lived registers in the sequence header byte gathers."""
import re
import sys


# These gathers each feed two shifts. Both use the first temporary
# for the cursor increments until all the bytes have been read.
GATHER = re.compile(
    r"(?m)^\tlbu\t\$8,\d+\((\$[34])\)\n"
    r"(?:\taddu\t\$2,\1,\d+\n\tsw\t\$2,4\(\$16\)\n"
    r"\tlbu\t\$[3467],\d+\(\1\)\n){1,3}"
    r"\tsll\t\$2,\$[78],(?:16|24)\n\tsll\t\$[34],\$[68],(?:8|16)\n"
)


def pack(m):
    # A later read of t0, or a branch back to a load, makes its lifetime
    # ambiguous. Only the final two straight-line gathers are eligible.
    block = m[0]
    tail = m.string[m.end():]
    use = re.search(r"(?m)^.*\$8(?!\d).*$", tail)
    if m[1] == "$3":
        if (block.count("lbu") == 2 and "\tlbu\t$3," in block and
                block.endswith("\tsll\t$2,$7,16\n\tsll\t$4,$8,8\n") and
                tail.startswith("\tor\t$2,$2,$4\n\tor\t$2,$2,$3\n") and
                use and re.fullmatch(r"\tlbu\t\$8,\d+\(\$4\)", use[0])):
            return block.replace("$8", "$4")
    elif (not use and re.findall(r"lbu\t(\$\d+)", block) == ["$8", "$6", "$7", "$4"] and
          block.endswith("\tsll\t$2,$8,24\n\tsll\t$3,$6,16\n") and
          tail.startswith("\taddu\t$2,$2,$3\n\tsll\t$3,$7,8\n")):
        # v1 holds byte two until its shift, freeing a2 for byte one.
        return block.replace("$6", "$3").replace("$8", "$6")
    return block


def prepare(text):
    if text.count("\t.end\t") != 1 or "\t.end\tinitSequenceTrack\n" not in text:
        return text
    return GATHER.sub(pack, text)


if __name__ == '__main__':
    sys.stdout.write(prepare(sys.stdin.read()))

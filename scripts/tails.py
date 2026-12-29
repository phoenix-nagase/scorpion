"""Share identical GCC jump tails before maspsx expands pseudo instructions."""
import re
import sys

PREFIX = "\t.set\tnoreorder\n\t.set\tnomacro\n"
SUFFIX = "\t.set\tmacro\n\t.set\treorder\n"
JUMP = re.escape(PREFIX) + r"\tj\t\$L\d+\n"
# Two adjacent paths store the same register and jump to the same label.
STORE = re.compile(
    r"(?m)^(?P<tail>" + JUMP + r"\tsw\t\$\d+,-?\d{1,4}\(\$\d+\)\n"
    + re.escape(SUFFIX) + r")\n(?=\$L\d+:\n(?P=tail))"
)
# The first add remains in place. The second is a single instruction
# which can move into the unconditional jump's delay slot. The existing
# mask then executes in the shared jump's delay slot on either path.
MASK = re.compile(
    r"(?m)^\taddu\t\$\d+,\$\d+,(?:\$\d+|-?\d{1,4})\n"
    r"(?P<add>\taddu\t\$\d+,\$\d+,(?:\$\d+|-?\d{1,4})\n)"
    r"(?P<tail>" + JUMP + r"\tandi\t\$\d+,\$\d+,0x[0-9a-f]{1,4}\n"
    + re.escape(SUFFIX) + r")"
)


# An unconditional jump after a halfword load may execute its target's
# address addition in the delay slot. Keep the original addition for
# fallthrough. Require an independent register-only operation.
LOAD_JUMP = re.compile(
    r"(?m)^\tlhu\t\$(?P<load>\d+),-?\d{1,4}\(\$\d+\)\n"
    r"(?P<jump>\tj\t(?P<label>\$L\d+)\n)(?=\$L\d+:\n)"
)


def schedule_address(text):
    for match in LOAD_JUMP.finditer(text):
        label = match["label"]
        target = re.search(
            r"(?m)^" + re.escape(label) + r":\n(\taddu\t\$\d+,\$\d+,\$\d+\n)",
            text[match.end():])
        new = label + "_store"
        if not target or new in text:
            continue
        add = target[1]
        if match["load"] in re.findall(r"\$(\d+)", add):
            continue
        end = match.end() + target.end()
        if ".end" in text[match.end():end]:
            continue
        return (text[:match.start("jump")] + PREFIX + "\tj\t" + new + "\n"
                + add + SUFFIX + text[match.end():end] + new + ":\n" + text[end:])
    return text


def prepare(text):
    text = schedule_address(text)
    text = STORE.sub("", text)
    seen = {}
    for match in MASK.finditer(text):
        tail = match["tail"]
        if tail in seen:
            first = seen[tail]
            label = "$Lshared" + str(first.start())
            if label in text or ".end" in text[first.end():match.start()]:
                continue
            return (text[:first.start("add")] + PREFIX + "\tj\t" + label + "\n"
                    + first["add"] + SUFFIX + text[first.end():match.start("tail")]
                    + label + ":\n" + text[match.start("tail"):])
        seen[tail] = match
    return text


if __name__ == "__main__":
    sys.stdout.write(prepare(sys.stdin.read()))

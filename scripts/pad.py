"""Schedule split global addresses in the two MOVIE controller setup units."""
import re
import sys

from slot import short_jumps


SYMBOL = r"[A-Za-z_]\w*"
FRAME = "\t.mask\t0x80000000,-8\n\t.fmask\t0x00000000,0\n\tsubu\t$sp,$sp,24\n"
SAVE = "\tsw\t$31,16($sp)\n"
RESTORE = "\tlw\t$31,16($sp)\n"


def high(reg, name):
    return f"\tlui\t${reg},%hi({name})\n"


def low(reg, name, op="addiu"):
    if op == "addiu":
        return f"\taddiu\t${reg},${reg},%lo({name})\n"
    base = reg if op == "lbu" else 1
    return f"\t{op}\t${reg},%lo({name})(${base})\n"


def delay(branch, instruction):
    return "\t.set\tnoreorder\n" + branch + instruction + "\t.set\treorder\n"


def initialize(text):
    # The mode store executes on both paths. Split it around the link
    # save and branch, then complete the store in the delay slot.
    text = re.sub(rf"(\tsw\t\$31,20\(\$sp\)\n)\tsw\t\$5,({SYMBOL})\n"
                  r"(\tbeq\t\$5,\$0,\$L\d+\n)",
                  lambda m: high(1, m[2]) + m[1] + delay(m[3], low(5, m[2], "sw")), text)
    # Independent address pairs issue their upper halves in order and
    # their lower halves in reverse order. Keep the length after both.
    text = re.sub(rf"\tla\t\$4,({SYMBOL})\n(\tli\t\$5,[^\n]+\n)(\tla\t\$6,{SYMBOL}\n)",
                  lambda m: high(4, m[1]) + m[3] + low(4, m[1]) + m[2], text)

    # For consecutive byte stores the next address can start before
    # loading its byte. The last store waits for the loop pointers.
    text = re.sub(rf"\tsb\t\$14,({SYMBOL})\n",
                  lambda m: high(1, m[1]) + low(14, m[1], "sb"), text)
    text = re.sub(rf"(?<=\n)(\tli\t\$(15|24),0x000000ff[^\n]*\n)\tsb\t\$\2,({SYMBOL})\n",
                  lambda m: high(1, m[3]) + m[1] + low(m[2], m[3], "sb"), text)

    def finish(m):
        addresses = [(4, m[3]), (3, m[4]), (5, m[5])]
        return (high(1, m[2]) + m[1] +
                "".join(high(*pair) for pair in addresses) +
                "".join(low(*pair) for pair in reversed(addresses)) +
                m[6] + low(25, m[2], "sb"))

    text = re.sub(rf"(\tli\t\$25,0x000000ff[^\n]*\n\tli\t\$2,[^\n]+\n)\tsb\t\$25,({SYMBOL})\n"
                  rf"\tla\t\$4,({SYMBOL})\n\tla\t\$3,({SYMBOL})\n\tla\t\$5,({SYMBOL})\n"
                  r"(\tli\t\$2,0x000000ff[^\n]*\n)", finish, text)
    # Keep both status reads before the writes and fill the load delays.
    return re.sub(rf"(\tlbu\t\$8,{SYMBOL}\n)(\tlbu\t\$9,{SYMBOL}\n)(\tli\t\$2,[^\n]+\n)"
                  rf"\tsb\t\$8,({SYMBOL})\n\tsb\t\$9,({SYMBOL})\n",
                  lambda m: m[1] + high(1, m[4]) + m[2] + low(8, m[4], "sb") +
                  high(1, m[5]) + m[3] + low(9, m[5], "sb"), text)


def compare(text):
    # Controller state is sampled from ordinary RAM. The two byte
    # loads into distinct temporaries are independent.
    def pair(m):
        first, second = m[1], m[3]
        if (first, second) not in (("14", "15"), ("24", "25")):
            return m[0]
        return high(first, m[2]) + high(second, m[4]) + low(second, m[4], "lbu") + low(first, m[2], "lbu")

    text = re.sub(rf"\tlbu\t\$(\d+),({SYMBOL})\n\tlbu\t\$(\d+),({SYMBOL})\n", pair, text)
    # The original scheduler copies the zero result into the branch
    # slot and retargets the branch past the original assignment.
    return re.sub(r"(\tbeq\t\$24,\$25,)(\$L\d+)\n(\tmove\t\$2,\$0\n)"
                  r"(\t\.set\tmacro\n\t\.set\treorder\n\n\$L\d+:\n"
                  r"\t\.set\tnoreorder\n\t\.set\tnomacro\n\tj\t(\$L\d+)\n"
                  r"\tli\t\$2,[^\n]+\n\t\.set\tmacro\n\t\.set\treorder\n\n\2:\n)(?=\5:\n)",
                  r"\1\5\n\3\4\3", text)


def prepare(text):
    # Both non-leaf frames reserve only the ABI argument area and a
    # link slot. The library puts the link in the top word of the frame.
    if (text.count("\t.end\t") != 1 or FRAME not in text or text.count("($sp)") != 2
            or SAVE not in text or RESTORE not in text):
        return text
    if "\t.end\tinitMoviePad\n" in text:
        schedule = initialize
    elif "\t.end\tmoviePadChanged\n" in text:
        schedule = compare
    else:
        return text
    text = text.replace(FRAME, FRAME.replace(",-8", ",-4")).replace("16($sp)", "20($sp)")
    text = text.replace(" #APP\n #NO_APP\n", "")
    text = re.sub(rf"\tla\t\$4,({SYMBOL})\n(\tjal\t{SYMBOL}\n)",
                  lambda m: high(4, m[1]) + delay(m[2], low(4, m[1])), text)
    return short_jumps(schedule(text))


if __name__ == "__main__":
    sys.stdout.write(prepare(sys.stdin.read()))

"""Schedule the compiler's short stack restore in the MIPS return delay slot.

Run on GCC assembly before maspsx. Only handle the canonical reorder-mode
epilogue immediately before .end. maspsx will still insert the load delay
if the return reads a freshly restored $31.
"""
import re
import sys

RETURN = re.compile(
    r"(?m)^(?P<pop>[ \t]*addu[ \t]+\$sp,\$sp,(?P<size>[0-9]+))[ \t]*\n"
    r"(?P<ret>[ \t]*j[ \t]+\$31)[ \t]*\n(?=[ \t]*\.end\b)"
)

# In a tail of direct global initializers the last store can fill the
# return-address load delay. Require la of a symbol and allow only
# constant loads and stores between that definition and the epilogue.
# The values and base must be separate scratch registers, never $31.
GLOBAL_TAIL = re.compile(
    r"(?m)^([ \t]*la[ \t]+\$(?P<base>[2-9]|1[0-5]),[A-Za-z_]\w*(?:[+-]\d+)?\n"
    r"(?: #APP\n #NO_APP\n)?"  # An empty register constraint after la emits no instructions.
    r"(?:[ \t]*li[ \t]+\$(?!(?P=base),)(?:[2-9]|1[0-5]),[^\n]+\n"
    r"|[ \t]*s[bhw][ \t]+\$(?:[0-9]|1[0-5]),-?\d{1,4}\(\$(?P=base)\)\n)*)"
    r"(?P<store>[ \t]*s[bhw][ \t]+\$(?:[0-9]|1[0-5]),-?\d{1,4}\(\$(?P=base)\)\n)"
    r"(?P<load>[ \t]*lw[ \t]+\$31,\d{1,4}\(\$sp\)\n)"
    r"(?=\t\.set\tnoreorder\n\tj\t\$31\n)"
)


# A single call with only the ABI argument area uses the top word of the
# frame for its link in some library wrappers. Update the unwind mask too.
WRAPPER = re.compile(
    r"(?m)^(\t\.frame\t\$sp,24,\$31[^\n]*\n\t\.mask\t0x80000000,)-8\n"
    r"(\t\.fmask\t0x00000000,0\n\tsubu\t\$sp,\$sp,24\n)"
    r"\tsw\t\$31,16\(\$sp\)\n(\tjal\t[A-Za-z_]\w*\n)\tlw\t\$31,16\(\$sp\)\n"
    r"(?=\taddu\t\$sp,\$sp,24\n\tj\t\$31\n\t\.end\t)"
)


def top_link(text):
    return WRAPPER.sub(r"\g<1>-4\n\2\tsw\t$31,20($sp)\n\3\tlw\t$31,20($sp)\n", text)


def address_return(text):
    """Split a full-width address across a leaf return under -G0."""
    return re.sub(r"(?m)^\tla\t\$2,([A-Za-z_]\w*)\n\tj\t\$31\n(?=\t\.end\t)",
                  r"\tlui\t$2,%hi(\1)\n\t.set\tnoreorder\n\tj\t$31\n"
                  r"\taddiu\t$2,$2,%lo(\1)\n\t.set\treorder\n", text)


def prepare(text):
    def schedule(match):
        # A large pop may expand to multiple instructions.
        if not 0 < int(match['size']) <= 32767:
            return match[0]
        return "\t.set\tnoreorder\n" + match['ret'] + "\n" + match['pop'] + "\n\t.set\treorder\n"

    return GLOBAL_TAIL.sub(r"\1\g<load>\g<store>", RETURN.sub(schedule, text))

if __name__ == "__main__":
    source = sys.stdin.read()
    text = top_link(source) if "--top-link" in sys.argv else prepare(source)
    sys.stdout.write(address_return(text) if "--address" in sys.argv else text)

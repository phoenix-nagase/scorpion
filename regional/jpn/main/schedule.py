"""Apply the boot program's branch and register scheduling to GCC -O0 output."""
import re


def prepare(name, source):
    # The compiler emits a test that jumps over an unconditional exit.
    # Only invert tests with a single incoming edge to the body. The
    # early return at the head of sortFileEntries keeps the long form.
    def invert(m):
        if source.count(m[3] + "\n") > 1 or (name == "disc_sort" and m[3] == "$L7"):
            return m[0]
        opposite = "eq" if m[1] == "ne" else "ne"
        return f"\tb{opposite}\t{m[2]}{m[4]}\n{m[3]}:"

    text = re.sub(r"\tb(eq|ne)\t(.*?,)(\$L\d+)\n\tj\t(\$L\d+)\n\3:", invert, source)
    if name == "disc_queue":
        # The sectors decrement wraps on a 16-bit store. Materializing
        # the 16-bit addend fills the delay of the unsigned load.
        text = text.replace("\tlhu\t$4,6($3)\n\taddu\t$3,$4,-1",
                            "\tlhu\t$4,6($3)\n\tli\t$5,0x0000ffff\n\taddu\t$3,$4,$5")
    if name == "disc_sort":
        # The midpoint uses (sum + ((unsigned)sum >> 31)) >> 1.
        # The shift feeding the sign-bit extraction is redundant.
        text = text.replace(
            "\tlw\t$3,40($fp)\n\taddu\t$2,$2,$3\n\tsra\t$3,$2,31\n"
            "\tsrl\t$4,$3,31\n\taddu\t$3,$2,$4\n\tsra\t$2,$3,1\n",
            "\tlw\t$4,40($fp)\n\taddu\t$3,$2,$4\n\tmove\t$2,$3\n"
            "\tsrl\t$3,$2,31\n\taddu\t$2,$2,$3\n\tsra\t$3,$2,1\n")
        text = text.replace("\tmove\t$6,$2\n\tjal\tswapFileEntries",
                            "\tmove\t$6,$3\n\tjal\tswapFileEntries")
        # Delay the comparator load until both arguments have been
        # fetched. Its destination can now reuse the first base register.
        text = re.sub(r"\tlw\t\$6,44\(\$fp\)\n(\tlw\t\$4,0\(\$2\)\n"
                      r"\tlw\t\$5,0\(\$3\)\n)\tjal\t\$31,\$6\n",
                      r"\1\tlw\t$2,44($fp)\n\tjal\t$31,$2\n", text)
    return text

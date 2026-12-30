import unittest

from text_padding import strip_padding


def zero_word(offset):
    return f"    /* {offset:X} {0x81000000 + offset:08X} {0:08X} */  nop\n"


class TextPaddingTests(unittest.TestCase):
    word = zero_word(0x40)
    block = ("nonmatching func_81000040, 0x4\n\nglabel func_81000040\n" +
             word + "endlabel func_81000040\n")

    def test_label_only(self):
        pending = {0x81000040}
        tail = zero_word(0x44)
        actual = strip_padding(self.block + tail, pending)
        self.assertEqual(actual, ".globl func_81000040\nfunc_81000040:\n" + self.word + tail)
        self.assertFalse(pending)

    def test_require_exact_reviewed_leading_zero(self):
        for other in (self.block.replace("nop", "syscall"),
                      self.block.replace("00000000", "00000001"),
                      self.block.replace("0x4", "0x8"),
                      self.block.replace("81000040", "81000044"),
                      "nonmatching other, 0x10\n" + self.block):
            pending = {0x81000040}
            self.assertEqual(strip_padding(other, pending), other)
            self.assertEqual(pending, {0x81000040})


if __name__ == "__main__":
    unittest.main()

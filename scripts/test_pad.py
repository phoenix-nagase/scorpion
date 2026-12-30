import unittest

from pad import FRAME, RESTORE, SAVE, compare, initialize, prepare


class PadTests(unittest.TestCase):
    def test_link(self):
        text = (FRAME + SAVE + "\tla\t$4,message\n\tjal\tdiagnostic\n" +
                RESTORE + "\t.end\tmoviePadChanged\n")
        scheduled = prepare(text)
        self.assertIn("0x80000000,-4\n", scheduled)
        self.assertEqual(scheduled.count("20($sp)"), 2)
        self.assertIn("\tjal\tdiagnostic\n\taddiu\t$4,$4,%lo(message)\n", scheduled)
        self.assertEqual(prepare(scheduled), scheduled)
        for other in (text * 2, text.replace("24", "32"), text.replace("Changed", "Other"),
                      text.replace(SAVE, ""), "\tsw\t$6,20($sp)\n" + text):
            self.assertEqual(prepare(other), other)

    def test_byte_pair(self):
        pair = "\tlbu\t$14,previous\n\tlbu\t$15,current\n"
        self.assertEqual(compare(pair),
                         "\tlui\t$14,%hi(previous)\n\tlui\t$15,%hi(current)\n"
                         "\tlbu\t$15,%lo(current)($15)\n\tlbu\t$14,%lo(previous)($14)\n")
        for other in (pair.replace("15", "14"), pair.replace("current", "4($14)"),
                      pair.replace("previous", "previous\n$L1:")):
            self.assertEqual(compare(other), other)

    def test_branch_slot(self):
        code = "\tsw\t$31,20($sp)\n\tsw\t$5,mode\n\tbeq\t$5,$0,$L1\n"
        self.assertIn("\tbeq\t$5,$0,$L1\n\tsw\t$5,%lo(mode)($1)\n", initialize(code))
        for other in (code.replace("$5", "$4"), code.replace("beq", "beql"),
                      code.replace("mode", "0($sp)")):
            self.assertEqual(initialize(other), other)

    def test_zero_tail(self):
        tail = ("\tbeq\t$24,$25,$L6\n\tmove\t$2,$0\n\t.set\tmacro\n\t.set\treorder\n\n"
                "$L4:\n\t.set\tnoreorder\n\t.set\tnomacro\n\tj\t$L7\n\tli\t$2,1\n"
                "\t.set\tmacro\n\t.set\treorder\n\n$L6:\n$L7:\n")
        self.assertIn("$L6:\n\tmove\t$2,$0\n$L7:", compare(tail))
        self.assertIn("\tbeq\t$24,$25,$L7\n", compare(tail))
        other = tail.replace("$L7:", "$L8:")
        self.assertEqual(compare(other), other)


if __name__ == "__main__":
    unittest.main()

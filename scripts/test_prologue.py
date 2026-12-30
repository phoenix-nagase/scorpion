import unittest

from prologue import prepare


class PrologueTest(unittest.TestCase):
    head = "\t.fmask\t0x00000000,0\n\tlw\t$2,flag\n\tsubu\t$sp,$sp,32\n"
    save0 = "\tsw\t$16,16($sp)\n"
    save1 = "\tsw\t$17,20($sp)\n"
    ra = "\tsw\t$31,24($sp)\n"
    copy = "\tmove\t$17,$4\n"
    branch = "\t.set\tnoreorder\n\t.set\tnomacro\n\tblez\t$2,$L8\n"
    tail = "\t.set\tmacro\n\t.set\treorder\n"
    source = head + save1 + copy + ra + branch + save0 + tail


    def test_incoming_remainder(self):
        head = self.head.replace("\tlw\t$2,flag\n", "")
        math = ("\tlw\t$16,48($sp)\n\tli\t$2,0x0000000a\t# 10\n"
                " #APP\n #NO_APP\n\trem\t$16,$16,$2\n")
        source = head + self.ra + self.save1 + self.save0 + math
        expected = head + self.save0 + math + self.ra + self.save1
        self.assertEqual(prepare(source), expected)
        self.assertEqual(prepare(expected), expected)
        for old, new in (("48(", "20("), ("48(", "47("), ("20(", "16("),
                         ("20(", "32("), ("20(", "21("), ("$17", "$16"),
                         ("0000000a", "00000000"), ("0000000a", "ffffffff"),
                         ("$16,$16", "$16,$17"), ("rem", "div"),
                         (" #APP\n", " #APP\n\tnop\n")):
            changed = source.replace(old, new)
            self.assertEqual(prepare(changed), changed)

    def test_flag_comparison(self):
        setup = " #APP\n #NO_APP\n\tli\t$3,0x00000001\t# 1\n"
        for op in ("beq", "bne"):
            branch = f"\t{op}\t$2,$3,$L8\n"
            prefix = self.head + self.ra + self.save1
            source = prefix + self.save0 + setup + branch
            expected = (prefix + setup + "\t.set\tnoreorder\n" + branch +
                        self.save0 + "\t.set\treorder\n")
            self.assertEqual(prepare(source), expected)
            self.assertEqual(prepare(expected), expected)
            for old, new in ((op, op + "l"), ("$3", "$2"), ("$3", "$16"),
                             ("$2,$3", "$2,$4"), ("00000001", "00010001"),
                             ("16(", "20("), ("16(", "32("), ("16(", "12("),
                             ("16(", "17("), ("$16,", "$17,"), ("32\n", "32768\n"),
                             (" #APP\n", " #APP\n\tnop\n"), (setup, "$L6:\n" + setup)):
                changed = source.replace(old, new)
                self.assertEqual(prepare(changed), changed)

    def test_move_to_slot(self):
        expected = self.head + self.ra + self.save1 + self.save0 + self.branch + self.copy + self.tail
        self.assertEqual(prepare(self.source), expected)
        self.assertEqual(prepare(expected), expected)

    def test_straight_saves(self):
        head = self.head.replace("\tlw\t$2,flag\n", "")
        source = head + self.save1 + self.copy + self.ra
        self.assertEqual(prepare(source), head + self.ra + self.save1 + self.copy)
        move = self.copy.replace("$17", "$16")
        source2 = head + self.save0 + move + self.ra + self.save1
        self.assertEqual(prepare(source2), head + self.ra + self.save1 + self.save0 + move)
        for extra in (self.save0, self.save1, self.ra):
            self.assertEqual(prepare(source2 + extra), source2 + extra)
        for old, new in (("24(", "20("), ("24(", "32("), ("24(", "23("),
                         ("$17,$4", "$17,$31"), ("$17,$4", "$16,$4"),
                         (self.ra, "$L8:\n" + self.ra)):
            changed = source.replace(old, new)
            self.assertEqual(prepare(changed), changed)

    def test_zero_branch(self):
        expected = self.head + self.ra + self.save1 + self.save0 + self.branch + self.copy + self.tail
        for branch in ("beq", "bne"):
            pattern = branch + "\t$2,$0,"
            source = self.source.replace("blez\t$2,", pattern)
            self.assertEqual(prepare(source), expected.replace("blez\t$2,", pattern))
            for wrong in ("beql\t$2,$0,", "beq\t$2,$17,", "beq\t$3,$0,", "beq\t$17,$0,"):
                changed = source.replace(pattern, wrong)
                self.assertEqual(prepare(changed), changed)

    def test_reject(self):
        for old, new in (("20(", "24("), ("20(", "22("), ("20(", "32("),
                         ("32\n", "32768\n"), ("blez", "blezl"), ("$2,$L", "$17,$L"),
                         ("$17,$4", "$16,$4"), ("$16,", "$17,"), ("$sp)", "$4)"),
                         (self.ra, "$L9:\n" + self.ra), (self.ra, self.copy)):
            changed = self.source.replace(old, new)
            self.assertEqual(prepare(changed), changed)

    def test_private_count_spill(self):
        head = ("\t.fmask\t0x00000000,0\n\tsubu\t$sp,$sp,64\n"
                "\tsw\t$18,48($sp)\n\tlw\t$18,84($sp)\n"
                "\tsw\t$16,40($sp)\n\tmove\t$16,$4\n\tsw\t$17,44($sp)\n")
        setup = ("\taddu\t$17,$18,12\n\tsw\t$17,36($18)\n"
                 "\t#.set\tvolatile\n\tlw\t$16,80($sp)\n\t#.set\tnovolatile\n"
                 "\taddu\t$8,$18,24\n")
        spill = "\tsw\t$6,32($sp)\n"
        branch = "\t.set\tnoreorder\n\t.set\tnomacro\n\tbeq\t$6,$0,$L4\n\tnop\n"
        source = head + setup + spill + branch
        expected = head + spill + setup + branch
        self.assertEqual(prepare(source), expected)
        self.assertEqual(prepare(expected), expected)
        for old, new in (("32(", "40("), ("32(", "30("), ("32(", "12("),
                         ("32(", "64("), ("84(", "68("), ("80(", "32("),
                         ("36($18)", "36($sp)"), ("36($18)", "36($19)"),
                         ("$16,$4", "$18,$4"), ("$17,$18,12", "$18,$18,12"),
                         ("$8,$18,24", "$6,$18,24"), ("beq", "beql"),
                         ("$6,$0", "$7,$0"), (setup, "$L9:\n" + setup)):
            with self.subTest(replacement=new):
                changed = source.replace(old, new)
                self.assertEqual(prepare(changed), changed)


if __name__ == "__main__":
    unittest.main()

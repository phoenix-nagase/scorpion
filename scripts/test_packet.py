import unittest
from packet import prepare

LOAD = "\tlw\t$8,4($25)\n"
TEST = "\tbeq\t$7,$0,$L2\n"
BODY = " #APP\n #NO_APP\n\tlw\t$9,8($25)\n$L2:\n\tmove\t$2,$6\n"
ENTRY = LOAD + TEST + BODY


class PacketSchedule(unittest.TestCase):
    def test_independent_slot(self):
        expected = "\t.set\tnoreorder\n" + TEST + LOAD + "\t.set\treorder\n" + BODY
        self.assertEqual(prepare(ENTRY), expected)
        self.assertEqual(prepare(expected), expected)

    def test_load_delay(self):
        for old in ("$25)\n$L2", "$6\n"):
            changed = ENTRY.replace(old, old.replace("$25", "$8").replace("$6", "$8"))
            self.assertEqual(prepare(changed), changed)

    def test_unsafe_test(self):
        for branch in ("beql", "bne", "bgez"):
            changed = ENTRY.replace("beq", branch)
            self.assertEqual(prepare(changed), changed)
        changed = ENTRY.replace("$7", "$8")
        self.assertEqual(prepare(changed), changed)


    def test_clip(self):
        read = "\tmfc2 $2, $24\n\tnop\n"
        test = " #NO_APP\n\tblez\t$2,$L3\n #APP\n"
        normal = "\tlwc2 $0, 0($7)\n"
        for load, use in (("", "\tswc2 $12, 0($7)\n"), (normal, "\tlwc2 $1, 4($7)\n")):
            source = read + load + test + use
            result = prepare(source)
            self.assertIn("\tbgtz\t$2,$L3_visible\n\tnop\n\tb\t$L3\n", result)
            self.assertIn("$L3_visible:\n" + load, result)
            self.assertEqual(result.count(normal), int(bool(load)))
            self.assertEqual(prepare(result), result)
            for other in (source.replace("blez", "bgez"), source.replace("$24", "$23")):
                self.assertEqual(prepare(other), other)


    def test_winding_pair(self):
        first = "\tbgtz\t$2,$L5\n"
        source = first + "\tblez\t$3,$L4\n$L5:\n"
        self.assertEqual(prepare(source), first + "\tbgtz\t$3,$L5\n\tbeq\t$0,$0,$L4\n$L5:\n")
        other = source.replace("$L5:", "$L6:")
        self.assertEqual(prepare(other), other)

    def test_batch_exit(self):
        source = ("\tbne\t$24,$0,$L11\n\tj\t$L3\n$L7:\n\taddu\t$4,$4,20\n"
                  "\taddu\t$24,$24,-1\n\tbne\t$24,$0,$L4\n$L3:\n")
        self.assertEqual(prepare(source), source.replace("j\t", "beq\t$0,$0,"))
        other = source.replace("$L3:", "$L5:")
        self.assertEqual(prepare(other), other)

    def test_repeated_shift(self):
        shift = "\tsra\t$11,$8,15\n"
        source = "\tbgez\t$8,$L2\n" + shift + "\tnop\n$L2:\n #APP\n #NO_APP\n" + shift
        result = prepare(source)
        self.assertIn("$8,$L2_shifted\n", result)
        self.assertTrue(result.endswith(shift + "$L2_shifted:\n"))
        self.assertEqual(prepare(result), result)
        other = source[:-len(shift)] + shift.replace("$11", "$12")
        self.assertEqual(prepare(other), other)
        jump = "\tj\t$L5\n\tsubu\t$9,$0,$9\n\tnop\n$L5:\n"
        self.assertEqual(prepare(jump), jump.replace("j\t", "beq\t$0,$0,"))

    def test_subdivision(self):
        block = "\tslt\t$1,$12,$24\n #APP\n #NO_APP\n\tbeq\t$1,$0,$L3\n"
        source = block * 3 + "\tmove\t$2,$4\n$L3:\n"
        result = prepare(source)
        self.assertEqual(result.count("\tbeq\t"), 3)
        self.assertEqual(result.count("\tnop\n"), 1)
        self.assertEqual(prepare(result), result)
        for other in (source.replace("$L3", "$L4", 1), source.replace("$L3:", "$L4:")):
            self.assertEqual(prepare(other), other)
        source = "\taddu\t$6,$6,-1\n #APP\n #NO_APP\n\tj\t$L9\n$L8:\n\tnop\n$L9:\n"
        self.assertEqual(prepare(source), source.replace("j\t", "beq\t$0,$0,"))

    def test_root_shift(self):
        left = "\tsll\t$12,$4,$11\n #APP\n #NO_APP\n"
        right = ("$L3:\n #APP\n\taddiu $11,$0,24\n\tsub $11,$11,$10\n #NO_APP\n"
                 "\tsra\t$12,$4,$11\n #APP\n #NO_APP\n$L4:\n #APP\n\taddi $12,$12,-64\n")
        source = left + "\tj\t$L4\n" + right
        result = prepare(source)
        self.assertIn("\tbeq\t$0,$0,$L4\n$L3:\n #APP\n\taddiu $11,$0,24\n", result)
        self.assertEqual(prepare(result), result)
        for changed in (source.replace("$L4:", "$L5:"), source.replace("24", "25")):
            self.assertEqual(prepare(changed), changed)

    def test_root_return(self):
        source = ("\tsrl\t$2,$13,$9\n\tj\t$L6\n$L2:\n #APP\n\taddiu $2,$0,0\n"
                  " #NO_APP\n$L6:\n\tj\t$31\n\t.end\tgsFixedRoot\n")
        result = prepare(source)
        self.assertIn("\tj\t$31\n\tsrl\t$2,$13,$9\n", result)
        self.assertIn("\tj\t$31\n\taddiu $2,$0,0\n", result)
        self.assertEqual(prepare(result), result)

    def test_matrix_diagnostics(self):
        for branch, message in (("bgtz\t$14", "Underflow"), ("bne\t$1,$0", "Overflow")):
            source = (f"\t{branch},$L2\n #APP\n\tsw $31,gMatrixLink\n #NO_APP\n"
                      f"\tla\t$4,gMatrix{message}\n #APP\n\tjal bootPrintf\n"
                      "\tlw $31,gMatrixLink\n\tnop\n #NO_APP\n\tj\t$31\n")
            result = prepare(source)
            self.assertIn(f"{branch},$L2\n\tlui $1,%hi(gMatrixLink)\n", result)
            self.assertIn(f"jal bootPrintf\n\taddiu $4,$4,%lo(gMatrix{message})", result)
            other = source.replace("lw $31", "lw $30")
            self.assertEqual(prepare(other), other)

    def test_shared_projection_store(self):
        store = "\tswc2 $12, 0($7)\n"
        source = ("\tbltz\t$9,$L2\n #APP\n\taddiu $2,$0,-1\n" + store +
                  " #NO_APP\n\tj\t$L3\n$L2:\n #APP\n" + store +
                  " #NO_APP\n$L3:\n\tj\t$31\n\t.end\tgsProjectBack\n")
        result = prepare(source)
        self.assertIn("\tbeq\t$0,$0,$L3\n$L2:\n" + store, result)
        self.assertEqual(result.count(store), 1)
        other = source.replace("$12", "$13", 1)
        self.assertEqual(prepare(other).count("swc2"), 2)

    def test_leaf(self):
        source = "\tj\t$L3\n$L2:\n\tmove\t$2,$0\n$L3:\n\tj\t$31\n\t.end\tleaf\n"
        self.assertEqual(prepare(source), source.replace("j\t$L3", "j\t$31"))
        for invalid in (source.replace("$L3:", "$L4:"), source.replace("$31", "$25"),
                        source.replace("$L3:", "$L3:\n\tmove\t$2,$3")):
            self.assertEqual(prepare(invalid), invalid)


if __name__ == "__main__":
    unittest.main()

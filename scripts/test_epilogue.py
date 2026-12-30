import unittest

from epilogue import prepare


class EpilogueTest(unittest.TestCase):
    tail = "\taddu\t$sp,$sp,48\n\tj\t$31\n\t.end\tf\n"
    load = "\tlw\t$31,40($sp)\n"
    store = "\tsh\t$5,4($3)\n"

    def test_return(self):
        result = prepare(self.load + self.tail)
        self.assertIn("\tj\t$31\n\taddu\t$sp,$sp,48\n", result)
        self.assertEqual(prepare(result), result)

    def test_global_store(self):
        prefix = "\tla\t$3,gHud\n\tli\t$5,9\n"
        result = prepare(prefix + self.store + self.load + self.tail)
        self.assertTrue(result.startswith(prefix + self.load + self.store))

    def test_global_store_after_empty_constraint(self):
        prefix = "\tla\t$3,gHud+8\n #APP\n #NO_APP\n\tli\t$5,9\n"
        result = prepare(prefix + self.store + self.load + self.tail)
        self.assertTrue(result.startswith(prefix + self.load + self.store))

    def test_nonempty_assembly_leaves_store_in_place(self):
        prefix = "\tla\t$3,gHud\n #APP\n\tmove\t$3,$sp\n #NO_APP\n"
        result = prepare(prefix + self.store + self.load + self.tail)
        self.assertTrue(result.startswith(prefix + self.store + self.load))

    def test_unknown_base_and_clobber(self):
        for prefix in ("", "\tla\t$3,gHud\n\tli\t$3,9\n", "\tla\t$4,gHud\n"):
            result = prepare(prefix + self.store + self.load + self.tail)
            self.assertIn(self.store + self.load, result)

    def test_other_returns(self):
        for tail in (self.tail.replace("48", "32768"), self.tail.replace("48", "0"),
                     self.tail.replace("$31", "$4"), self.tail.replace(".end", "nop\n.end")):
            self.assertEqual(prepare(tail), tail)


if __name__ == "__main__":
    unittest.main()

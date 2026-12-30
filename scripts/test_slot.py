import unittest

from slot import prepare


class SlotTest(unittest.TestCase):
    head = "\tsltu\t$3,$3,$2\n\tbne\t$3,$0,$L4\n"
    load = "\tli\t$3,0x0000004d\t# 77\n"
    jump = ("\t.set\tnoreorder\n\t.set\tnomacro\n\tj\t$L5\n"
            "\txori\t$2,$2,0x0001\n\t.set\tmacro\n\t.set\treorder\n\n")
    kill = "\taddu\t$4,$4,$2\n\tli\t$3,0x000fffff\n"
    target = "$L4:\n" + load

    def test_common_constant(self):
        text = self.head + self.load + self.jump + self.target
        result = prepare(text)
        self.assertEqual(result.count(self.load), 1)
        self.assertIn("\tbne\t$3,$0,$L4\n" + self.load + "\t.set\treorder\n", result)
        self.assertTrue(result.endswith("$L4:\n"))
        self.assertEqual(prepare(result), result)

    def test_preserve_other_predecessors(self):
        text = self.head + self.kill + self.target
        text = text.replace("0x0000004d", "0x00020000")
        result = prepare(text)
        self.assertIn("\tbne\t$3,$0,$L4_slot\n\tli\t$3,0x00020000", result)
        self.assertTrue(result.endswith(self.kill + "$L4:\n\tli\t$3,0x00020000\t# 77\n$L4_slot:\n"))
        self.assertEqual(prepare(result), result)

    def test_skip_unsafe_edges(self):
        text = self.head + self.load + self.jump + self.target
        for case in (text + "\tj\t$L4\n", text.replace(self.jump, ""),
                     text.replace("0000004d", "00010001"), text.replace("bne", "bnel"),
                     text.replace("0000004d", "00000011", 1),
                     text.replace(self.load, "\tli\t$2,0x00000011\n")):
            self.assertEqual(prepare(case), case)

    def test_skip_live_register(self):
        text = self.head + self.kill + self.target
        for case in (text.replace("$4,$4,$2", "$4,$4,$3"),
                     text.replace("addu", "jal"), text + "$L4_slot:\n",
                     text.replace("li\t$3", "li\t$2", 1)):
            self.assertEqual(prepare(case), case)


if __name__ == '__main__':
    unittest.main()

import unittest

from slot import prepare


class SlotTest(unittest.TestCase):
    head = "\tsltu\t$3,$3,$2\n\tbne\t$3,$0,$L4\n"
    load = "\tli\t$3,0x0000004d\t# 77\n"
    jump = ("\t.set\tnoreorder\n\t.set\tnomacro\n\tj\t$L5\n"
            "\txori\t$2,$2,0x0001\n\t.set\tmacro\n\t.set\treorder\n\n")
    kill = "\taddu\t$4,$4,$2\n\tli\t$3,0x000fffff\n"
    target = "$L4:\n" + load

    def test_scaled_loop_index(self):
        shift = "\tsll\t$2,$17,2\n"
        entry = "\t.ent\tf\n$L9:\n" + shift
        body = ("\taddu\t$2,$2,$17\n$L8:\n\taddu\t$17,$17,1\n"
                "\tslt\t$2,$17,64\n")
        edge = "\tbne\t$2,$0,$L9\n"
        tail = (" #APP\n #NO_APP\n\tsll\t$3,$19,3\n\tsubu\t$3,$3,$19\n"
                "\tsll\t$2,$3,3\n")
        source = entry + body + edge + tail
        expected = (entry + "$L9_scaled:\n" + body + "\t.set\tnoreorder\n"
                    "\tbne\t$2,$0,$L9_scaled\n" + shift + "\t.set\treorder\n" + tail)
        self.assertEqual(prepare(source), expected)
        self.assertEqual(prepare(expected), expected)
        for old, new in (("bne", "bnel"), ("$17,2", "$16,2"), ("$17,64", "$18,64"),
                         ("$3,$19,3", "$3,$2,3"), ("$2,$3,3", "$4,$3,3"),
                         ("$L8:", "$L9_scaled:"), ("$L8:", "\t.end\tf"),
                         ("$L8:", "\t.set\tnoreorder"), (shift, "\tnop\n" + shift)):
            changed = source.replace(old, new)
            self.assertEqual(prepare(changed), changed)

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

    def test_frame_load(self):
        head = "\t.fmask\t0x00000000,0\n"
        push = "\tsubu\t$sp,$sp,128\n"
        load = "\tlw\t$3,gMode\n"
        tail = "\tli\t$2,0x00000001\n"
        text = head + push + load + tail
        self.assertEqual(prepare(text), head + load + push + tail)
        for case in (text.replace("128", "32768"), text.replace("gMode", "4($sp)"),
                     text.replace("$3", "$sp"), text.replace(head, "")):
            self.assertEqual(prepare(case), case)

    def test_return_load(self):
        op = "\tori\t$2,$2,0x0001\n"
        load = "\tlw\t$31,16($sp)\n"
        pop = "\taddu\t$sp,$sp,24\n"
        ret = "\tj\t$31\n"
        for tail in (pop + ret, "\t.set\tnoreorder\n" + ret + pop + "\t.set\treorder\n"):
            tail += "\t.end\tf\n"
            text = op + load + tail
            self.assertEqual(prepare(text), load + op + tail)
            for case in (text.replace("16", "24"), text.replace("16", "13"),
                         text.replace("$2", "$31"), text.replace("0001", "10000")):
                self.assertEqual(prepare(case), case)


    def test_bounds(self):
        branch = "\tbne\t$2,$0,$L8\n"
        skip = ("\t.set\tnoreorder\n\t.set\tnomacro\n\tj\t$L9\n"
                "\tli\t$16,0x00000002\n\t.set\tmacro\n\t.set\treorder\n\n$L8:\n")
        check = "\tslt\t$2,$5,512\n"
        join = ("\txori\t$16,$2,0x0001\n$L9:\n\t.set\tnoreorder\n"
                "\t.set\tnomacro\n\tbeq\t$18,$0,$L10\n\tsll\t$2,$16,2\n")
        text = branch + skip + check + join
        self.assertEqual(prepare(text), "\t.set\tnoreorder\n" + branch + check +
                         "\t.set\treorder\n" + skip + join)
        for case in (text + "\tj\t$L8\n", text.replace("$18", "$2"),
                     text.replace("sll\t$2", "sll\t$3"), text.replace("512", "123456"),
                     text.replace("$16,2", "$2,2"), "\t.set\tnoreorder\n" + text):
            self.assertEqual(prepare(case), case)


    def test_spill(self):
        mark = "\t# halfword spill 24($sp)\n"
        guard = "\tbeq\t$2,$0,$L4\n #APP\n" + mark + " #NO_APP\n"
        mask = "\tandi\t$3,$22,0x00ff\n"
        text = ("\tsh\t$8,48($sp)\n$L2:\n\tsll\t$16,$17,16\n\tsra\t$16,$16,16\n"
                "\taddu\t$17,$17,1\n\tslt\t$2,$17,$2\n\tbne\t$2,$0,$L2\n" +
                guard + mask + "$L4:\n\tlhu\t$9,48($sp)\n\t.end\ttest\n")
        result = prepare(text)
        self.assertEqual(result.count("24($sp)"), 3)
        self.assertEqual(result.count(mask), 2)
        self.assertIn("$L2_next\n\tsll\t$16,$17,16\n", result)
        self.assertEqual(prepare(result), result)
        for other in (text.replace(mark, ""), text * 2, "\tlw\t$8,24($sp)\n" + text,
                      "\tsh\t$8,44($sp)\n" + text, "\tlw\t$8,48($sp)\n" + text):
            self.assertEqual(prepare(other), other)

    def test_word_pairs(self):
        from slot import space_pairs
        pair = "\tlwl\t$2,7($5)\n\tlwr\t$2,4($5)\n"
        spaced = pair.replace("\tlwr", "\tnop\n\tlwr")
        self.assertEqual(space_pairs(pair), spaced)
        for other in (spaced, pair.replace("7(", "8("), pair.replace("$5", "$3", 1)):
            self.assertEqual(space_pairs(other), other)


if __name__ == '__main__':
    unittest.main()

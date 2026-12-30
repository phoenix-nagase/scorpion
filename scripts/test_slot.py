import unittest

from slot import prepare


class SlotTest(unittest.TestCase):
    head = "\tsltu\t$3,$3,$2\n\tbne\t$3,$0,$L4\n"
    load = "\tli\t$3,0x0000004d\t# 77\n"
    jump = ("\t.set\tnoreorder\n\t.set\tnomacro\n\tj\t$L5\n"
            "\txori\t$2,$2,0x0001\n\t.set\tmacro\n\t.set\treorder\n\n")
    kill = "\taddu\t$4,$4,$2\n\tli\t$3,0x000fffff\n"
    target = "$L4:\n" + load

    def test_short_jumps(self):
        from slot import short_jumps
        jump = "\tj\t$L3\n"
        body = "\tli\t$5,-1\t# 0xffffffff\n$L2:\n\tlbu\t$9,input\n"
        target = "$L3:\n\tj\t$31\n"
        self.assertEqual(short_jumps(jump + body + target),
                         "\tbeq\t$0,$0,$L3\n" + body + target)
        for gap in ("\t.space\t4\n", "\t.end\tf\n", "\t.data\n",
                    "\tmove\t$5,$6\n" * 96, "\tmove\t$5,$6; .space 4\n"):
            text = jump + gap + target
            self.assertEqual(short_jumps(text), text)
        for text in (jump, target + jump, "\tjal\t$L3\n" + target,
                     "\tj\toutside\noutside:\n"):
            self.assertEqual(short_jumps(text), text)

    def test_product_slot(self):
        head = ("\tbne\t$2,$0,$L9\n\tandi\t$2,$4,0x0001\n"
                "\t.set\tmacro\n\t.set\treorder\n\n")
        product = " #APP\n\tmult $19,$16\n #NO_APP\n"
        branch = "\tbeq\t$2,$0,$L9\n"
        tail = " #APP\n\tmflo $2\n\tnop\n\tnop\n #NO_APP\n"
        source = head + product + branch + tail
        expected = head + "\t.set\tnoreorder\n" + branch + product + "\t.set\treorder\n" + tail
        self.assertEqual(prepare(source), expected)
        self.assertEqual(prepare(expected), expected)
        for old, new in (("beq", "beql"), ("mult", "mul"), ("$19", "$2"),
                         ("reorder", "noreorder"), ("mflo", "mfhi"),
                         (branch, "$L1:\n" + branch), (branch, branch + "\tnop\n")):
            changed = source.replace(old, new)
            self.assertEqual(prepare(changed), changed)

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

    def test_stream_entry(self):
        head = "\t.mask\t0x00000000,0\n\t.fmask\t0x00000000,0\n"
        push = "\tsubu\t$sp,$sp,8\n"
        load = "\tlbu\t$10,0($4)\n"
        advance = "\taddu\t$4,$4,1\n"
        text = head + push + load + advance
        moved = head + load + push + advance
        self.assertEqual(prepare(text), moved)
        self.assertEqual(prepare(moved), moved)
        for case in (text.replace("$10", "$4"), text.replace("($4)", "($sp)"),
                     text.replace("0($4)", "1($4)"), text.replace("$sp,8", "$sp,12"),
                     text.replace(advance, ""), text.replace("$sp,8", "$sp,32768"),
                     text.replace("0x00000000", "0x80000000")):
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


    def test_upper(self):
        branch = "\tbne\t$2,$0,$L4\n"
        skip = (" #APP\n #NO_APP\n\t.set\tnoreorder\n\t.set\tnomacro\n"
                "\tj\t$L5\n\tmove\t$4,$3\n\t.set\tmacro\n\t.set\treorder\n\n$L4:\n")
        load = "\tli\t$2,-65536\n"
        tail = ("\tlw\t$3,16($16)\n\tori\t$2,$2,0x8000\n\taddu\t$4,$3,$2\n"
                "$L5:\n\t.set\tnoreorder\n\t.set\tnomacro\n"
                "\tbgez\t$4,$L6\n\tmove\t$2,$4\n")
        text = branch + skip + load + tail
        self.assertEqual(prepare(text), "\t.set\tnoreorder\n" + branch + load +
                         "\t.set\treorder\n" + skip + tail)
        for case in (text.replace("-65536", "-65535"), text + "\tj\t$L4\n",
                     text.replace("-65536", "4294967296"), text.replace("$4,$3", "$4,$2"),
                     text.replace("bgez\t$4", "bgez\t$2"), text.replace("move\t$2", "move\t$3"),
                     text.replace("$L5:", "$L7:")):
            self.assertEqual(prepare(case), case)

    def test_packed_entry(self):
        head = "\t.fmask\t0x00000000,0\n"
        frame = "\tsubu\t$sp,$sp,24\n\tsw\t$31,20($sp)\n\tsw\t$16,16($sp)\n"
        prefix = "\tli\t$2,-1\t# 0xffffffff\n\tsw\t$2,gA\n\tsw\t$2,gB\n"
        tail = "\tla\t$4,gPosition\n"

        def packed(addr):
            base = addr - (1 << 32)
            return (prefix + f"\tlbu\t$2,{base + 1}\n\tlbu\t$3,{base}\n"
                    f"\tsll\t$2,$2,8\n\tor\t$3,$3,$2\n\tlbu\t$2,{base + 2}\n")

        load = packed(0x80100000)
        text = head + frame + load + tail
        self.assertEqual(prepare(text), head + load + frame + tail)
        for case in (text.replace("gA", "4($sp)"), text.replace("lbu\t$2", "lbu\t$16"),
                     text.replace("20(", "28("), text.replace("lbu\t$3,-", "lbu\t$3,-1"),
                     text.replace(load, packed(0x8001fde0)),
                     text.replace(load, packed(0x801ffffe)),
                     text.replace(str(0x80100001 - (1 << 32)), str(0x80100003 - (1 << 32)))):
            self.assertEqual(prepare(case), case)

    def test_saved_global_entry(self):
        head = "\t.fmask\t0x00000000,0\n"
        push = "\tsubu\t$sp,$sp,64\n"
        regs = ["31", "fp"] + [str(i) for i in range(23, 15, -1)]
        saves = "".join(f"\tsw\t${reg},{60 - i * 4}($sp)\n" for i, reg in enumerate(regs))
        load = "\tlw\t$2,gIndex\n"
        address = "\tla\t$17,gView\n"
        text = head + push + saves + load + address
        self.assertEqual(prepare(text), head + load + push + saves + address)
        for case in (text.replace("gIndex", "4($sp)"), text.replace("$2,", "$16,"),
                     text.replace("60(", "64("), text.replace("gView", "gView+4"),
                     text.replace("56(", "60("), text.replace("fp", "3")):
            self.assertEqual(prepare(case), case)

    def test_division_entry(self):
        head = "\t.fmask\t0x00000000,0\n"
        push = "\tsubu\t$sp,$sp,24\n"
        ra = "\tsw\t$31,20($sp)\n"
        save = "\tsw\t$16,16($sp)\n"
        divide = ("\tlw\t$3,gCount\n\tli\t$2,0x0000000a\n"
                  " #APP\n #NO_APP\n\tdiv\t$3,$3,$2\n")
        rem = "\trem\t$16,$3,$2\n"
        big = "\tsubu\t$sp,$sp,88\n"
        regs = ["31", "fp", *map(str, range(23, 15, -1))]
        saves = "".join(f"\tsw\t${reg},{84 - 4 * i}($sp)\n" for i, reg in enumerate(regs))
        self.assertEqual(prepare(head + big + saves + divide), head + divide + big + saves)
        text = head + push + ra + save + divide
        self.assertEqual(prepare(text), head + divide + push + ra + save)
        self.assertEqual(prepare(text + rem), head + divide + push + save + rem + ra)
        text += rem
        for case in (text.replace("$16,16", "$17,16"), text.replace("20(", "16("),
                     text.replace("20(", "24("), text.replace("16(", "15("),
                     text.replace("000a", "0000"), text.replace("000a", "ffff"),
                     text.replace("$2", "$3"), text.replace("gCount", "4($sp)"),
                     text.replace("24", "32768")):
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

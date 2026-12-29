import unittest

from tails import PREFIX, SUFFIX, prepare


class TailsTest(unittest.TestCase):
    add = "\taddu\t$8,$8,$9\n\taddu\t$6,$6,1\n"
    store = PREFIX + "\tj\t$L2\n\tsw\t$3,40($5)\n" + SUFFIX
    mask = PREFIX + "\tj\t$L4\n\tandi\t$8,$8,0xffff\n" + SUFFIX

    def test_fallthrough_store(self):
        second = "$L3:\n" + self.store
        self.assertEqual(prepare(self.store + "\n" + second), second)
        for other in ("$L9", "$6", "48"):
            text = self.store + "\n" + second.replace("40", other)
            self.assertEqual(prepare(text), text)

    def test_address_slot(self):
        first = "\tlhu\t$3,12($4)\n\tj\t$L8\n$L7:\n"
        add = "\taddu\t$2,$2,$7\n"
        text = first + "$L8:\n" + add
        self.assertEqual(prepare(text), first.split("\tj")[0] + PREFIX +
                         "\tj\t$L8_store\n" + add + SUFFIX +
                         "$L7:\n$L8:\n" + add + "$L8_store:\n")
        for bad in (text.replace("$7", "$3"), text.replace("$2", "$3")):
            self.assertEqual(prepare(bad), bad)

    def test_share_mask(self):
        original = self.add + self.mask + "\n$L7:\n" + self.add + self.mask
        expected = ("\taddu\t$8,$8,$9\n" + PREFIX + "\tj\t$Lshared0\n"
                    + "\taddu\t$6,$6,1\n" + SUFFIX + "\n$L7:\n"
                    + self.add + "$Lshared0:\n" + self.mask)
        self.assertEqual(prepare(original), expected)
        self.assertEqual(prepare(expected), expected)

    def test_distinct_targets_and_unsafe_slots(self):
        pair = self.add + self.mask
        for source in (pair.replace(",1\n", ",70000\n"),
                       pair.replace("addu", "lw"), pair + "\t.end\tf\n",
                       pair.replace("$L4", "$L9"), pair.replace("0xffff", "0xff")):
            self.assertEqual(prepare(source + pair), source + pair)


if __name__ == "__main__":
    unittest.main()

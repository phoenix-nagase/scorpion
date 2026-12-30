import unittest

from sprite import prepare


class SpriteTest(unittest.TestCase):
    entry = "\t.ent\tgsSortRotatedSprite\n"
    end = "\t.end\tgsSortRotatedSprite\n"
    head = "\tlhu\t$7,gGsOffsetX\n\tor\t$3,$3,$2\n\taddu\t$8,$8,$7\n"
    store = ("\tli\t$7,0x00000005\t\t# 5\n\t#.set\tvolatile\n"
             "\tsw\t$3,8($4)\n\t#.set\tnovolatile\n")
    load = "\tlhu\t$2,gGsOffsetY\n"
    tail = "\tlh\t$3,24($16)\n\taddu\t$9,$9,$2\n"
    body = head + store + load + tail

    def test_schedule_once(self):
        source = self.entry + self.body + self.end
        expected = self.entry + self.head + self.load + self.store + self.tail + self.end
        self.assertEqual(prepare(source), expected)
        self.assertEqual(prepare(expected), expected)

    def test_model_packet_loop(self):
        head = "\t.ent\tgsBuildModelPackets\n\tlw\t$6,32($sp)\n$L4:\n"
        step = "\taddu\t$6,$6,1\n"
        load = "\tlw\t$7,16($sp)\n"
        tail = "\t#nop\n\tsltu\t$2,$6,$7\n\t.end\tgsBuildModelPackets\n"
        source = head + step + load + tail
        expected = head + load + step + tail
        self.assertEqual(prepare(source), expected)
        for other in (expected, source.replace('$7,16', '$6,16'),
                      source.replace('16($sp)', '16($6)'),
                      source.replace('$L4:', '$L4:\n$L5:'),
                      source.replace('gsBuildModelPackets', 'other')):
            self.assertEqual(prepare(other), other)

    def test_reject_other_contexts(self):
        source = self.entry + self.body + self.end
        for other in (source.replace('gsSortRotatedSprite', 'other'),
                      source.replace('gGsOffsetY', 'other'),
                      source.replace('8($4)', '8($2)'),
                      source.replace('$7,0x', '$2,0x'),
                      source.replace(self.load, '$L9:\n' + self.load),
                      self.entry + 2 * self.body + self.end):
            self.assertEqual(prepare(other), other)


if __name__ == '__main__':
    unittest.main()

import unittest

from track import prepare


def byte(dest, index, base):
    return (f"\taddu\t$2,${base},{index + 1}\n\tsw\t$2,4($16)\n"
            f"\tlbu\t${dest},{index}(${base})\n")


class TrackTests(unittest.TestCase):
    def test_gather(self):
        tempo = (byte(8, 1, 3) + byte(3, 2, 3) + "\tsll\t$2,$7,16\n\tsll\t$4,$8,8\n"
                 "\tor\t$2,$2,$4\n\tor\t$2,$2,$3\n")
        size = ("".join(byte(reg, i, 4) for i, reg in enumerate((8, 6, 7, 4), 2)) +
                "\tsll\t$2,$8,24\n\tsll\t$3,$6,16\n\taddu\t$2,$2,$3\n\tsll\t$3,$7,8\n")
        end = "\t.end\tinitSequenceTrack\n"
        source = tempo + size + end
        expected = tempo.replace("$8", "$4") + size.replace("$6", "$3").replace("$8", "$6") + end
        self.assertEqual(prepare(source), expected)
        self.assertEqual(prepare(expected), expected)
        for other in (source.replace(end, ""), source.replace("$8", "$9"),
                      tempo + "\tsw\t$8,0($4)\n" + end, size + "\tsw\t$8,0($4)\n" + end):
            self.assertEqual(prepare(other), other)


if __name__ == '__main__':
    unittest.main()

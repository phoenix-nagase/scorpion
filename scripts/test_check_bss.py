import unittest

from check_bss import check


class StorageTest(unittest.TestCase):
    def test_pins(self):
        config = "gFlightPackets = 0x81000000;\ngSelectedWingman = 0x81040000;\n"
        listing = "81000000 B gFlightPackets\n81040000 B gSelectedWingman\n"
        self.assertEqual(check("game", config, listing), 2)
        for changed in (listing.replace("81040000", "8103ffff"),
                        listing.replace(" B ", " T "), listing.splitlines()[0]):
            with self.assertRaises(ValueError):
                check("game", config, changed)


if __name__ == "__main__":
    unittest.main()

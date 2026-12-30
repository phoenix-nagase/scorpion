import csv
import json
import unittest

from tracker import INVENTORY, REPORT, project, status_table


class TrackerTests(unittest.TestCase):
    def setUp(self):
        self.raw = json.loads(REPORT.read_text())
        with INVENTORY.open() as stream:
            self.rows = list(csv.DictReader(stream, delimiter="\t"))

    def test_partition(self):
        report = project(self.raw, self.rows)
        categories = {c["id"]: c["measures"] for c in report["categories"]}
        assets = categories["assets"]
        kept = categories["nonasset"]
        self.assertEqual(assets["total_data"], sum(
            int(r["end"], 16) - int(r["start"], 16) for r in self.rows))
        self.assertGreater(assets["total_data"], 0)
        self.assertEqual(assets["total_code"], 0)
        self.assertEqual(assets["matched_data"], 0)
        self.assertEqual(kept["total_data"] + assets["total_data"], self.raw["measures"]["total_data"])
        self.assertEqual(kept["matched_data"], self.raw["measures"]["matched_data"])
        for c in self.raw["categories"]:
            for key in ("total_data", "matched_data", "total_code", "matched_code"):
                self.assertEqual(categories[c["id"]][key], c["measures"][key])
        self.assertEqual(len(report["units"]), len({u["name"] for u in report["units"]}))

    def test_status_table(self):
        raw = {"categories": [{"id": "game", "measures": {
            "matched_functions": 8, "total_functions": 10,
            "matched_code": 1234, "total_code": 1280,
        }}]}
        row = "| game | disc | ✅ | old | 9 / 10 functions |\n"
        expected = row.replace("old", "8 / 10 functions, 1,234 / 1,280 bytes")
        self.assertEqual(status_table(row, raw), expected)
        self.assertEqual(status_table(expected, raw), expected)
        for invalid in ("", row * 2):
            with self.assertRaises(ValueError):
                status_table(invalid, raw)

    def test_invalid_inventory(self):
        for row in ({}, {"unit": "missing"}, {"end": "FFFFFF"}, {"end": "0"}):
            with self.subTest(row=row), self.assertRaises(ValueError):
                project(self.raw, (self.rows[1:] if row else self.rows) + [dict(self.rows[0], **row)])


if __name__ == "__main__":
    unittest.main()

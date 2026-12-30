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

    def test_reviewed_assembly(self):
        # CI has the published function identities but no local disc.
        reviewed = set()
        for path in INVENTORY.parent.glob("hasm.*.tsv"):
            program = path.stem.split(".")[1]
            with path.open() as stream:
                for row in csv.DictReader(stream, delimiter="\t"):
                    key = (program, int(row["address"], 0), row["name"], int(row["size"]))
                    self.assertTrue(row["evidence"].strip())
                    self.assertNotIn(key, reviewed)
                    reviewed.add(key)
        self.assertTrue(reviewed)
        credited = set()
        entries = set()
        for unit in self.raw["units"]:
            program = unit["metadata"]["module_name"]
            for f in unit["functions"]:
                addr = f["metadata"]["virtual_address"]
                entries.add((program, addr))
                if unit["name"] == program + "/asm" and f["fuzzy_match_percent"] == 100:
                    credited.add((program, addr, f["name"], f["size"]))
        self.assertEqual(credited, reviewed)
        with INVENTORY.with_name("text_padding.tsv").open() as stream:
            for row in csv.DictReader(stream, delimiter="\t"):
                self.assertNotIn((row["program"], int(row["address"], 0)), entries)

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

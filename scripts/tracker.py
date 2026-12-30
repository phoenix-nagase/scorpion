"""Split reviewed assets from the US report without needing the disc in CI."""
import csv
import json
import sys
from collections import defaultdict
from functools import reduce
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from objdiff_report import add, measures

REPORT = ROOT / "progress/SLUS_000.01.json"
INVENTORY = ROOT / "config/usa/assets.tsv"


def project(raw, rows):
    """Inventory offsets are relative to the load image, excluding the EXE header."""
    pending = defaultdict(list)
    for row in rows:
        pending[row["unit"]].append((int(row["start"], 16), int(row["end"], 16)))

    units = []
    groups = defaultdict(list)

    def include(unit, kind):
        meta = unit["metadata"]
        names = [meta["module_name"], kind]
        units.append(dict(unit, metadata=dict(meta, progress_categories=names)))
        for name in names:
            groups[name].append(unit["measures"])

    for unit in raw["units"]:
        name = unit["name"]
        if name not in pending:
            include(unit, "nonasset")
            continue

        prog = unit["metadata"]["module_name"]
        offset, section = name.removeprefix(prog + "/data/").split(".")
        base = int(offset, 16)
        part, = unit["sections"]
        if (section not in ("data", "rodata") or part["name"] != "." + section
                or part["fuzzy_match_percent"] or unit["functions"]):
            raise ValueError(f"expected a raw data split in {name}")

        def split(label, size, kind):
            include(dict(unit, name=label, sections=[dict(part, size=size)],
                         measures=measures([], [(part["name"], size, False)])), kind)

        remaining = part["size"]
        last = base
        for start, end in sorted(pending.pop(name)):
            if not last <= start < end <= base + part["size"]:
                raise ValueError(f"overlapping or out-of-bounds range in {name}")
            split(f"{prog}/assets/{start:08X}", end - start, "assets")
            remaining -= end - start
            last = end
        if remaining:
            split(name, remaining, "nonasset")

    if pending or not groups["assets"]:
        raise ValueError(f"missing asset inventory or unmatched units {list(pending)}")
    categories = [(c["id"], c["name"]) for c in raw["categories"]]
    categories.extend([("nonasset", "Code and non-asset data"), ("assets", "Embedded assets")])
    totals = reduce(add, (u["measures"] for u in units))
    for key in ("total_data", "matched_data", "total_code", "matched_code",
                "total_functions", "matched_functions"):
        if totals[key] != raw["measures"][key]:
            raise ValueError(f"report changed {key}")
    return dict(raw, units=units, measures=totals, categories=[
        dict(id=key, name=name, measures=reduce(add, groups[key])) for key, name in categories
    ])


def status_table(text, raw):
    """Count linked functions, including definitions expanded from shared headers."""
    programs = {c["id"]: c["measures"] for c in raw["categories"]}
    lines = text.splitlines(keepends=True)
    for i, line in enumerate(lines):
        cells = line.split("|")
        if len(cells) != 7 or cells[3].strip() != "✅":
            continue
        name = cells[1].strip()
        if name not in programs:
            raise ValueError(f"unexpected or repeated status row {name}")
        m = programs.pop(name)
        cells[4] = (f' {m["matched_functions"]:,} / {m["total_functions"]:,} functions, '
                    f'{m["matched_code"]:,} / {m["total_code"]:,} bytes ')
        lines[i] = "|".join(cells)
    if programs:
        raise ValueError(f"missing status rows {list(programs)}")
    return "".join(lines)


if __name__ == "__main__":
    with INVENTORY.open() as inventory:
        raw = json.loads(REPORT.read_text())
        result = project(raw, csv.DictReader(inventory, delimiter="\t"))
    if "--readme" in sys.argv:
        readme = ROOT / "README.md"
        readme.write_text(status_table(readme.read_text(), raw))
    for category in result["categories"][-2:]:
        data = category["measures"]
        print(f'{category["name"]} {data["matched_data"]:,} / {data["total_data"]:,} bytes')
    output = ROOT / "build" / REPORT.name
    output.parent.mkdir(exist_ok=True)
    output.write_text(json.dumps(result, indent=0) + "\n")

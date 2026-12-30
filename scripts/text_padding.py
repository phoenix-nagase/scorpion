"""Keep reviewed split-leading alignment words in .text without function metadata."""
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LEADING = re.compile(
    r"^nonmatching (func_([0-9A-F]{8})), 0x4\n\nglabel \1\n"
    r"( +/\* [0-9A-F]+ \2 00000000 \*/ +nop\n)endlabel \1\n", re.M
)


def strip_padding(text, pending):
    match = LEADING.search(text)
    if not match or match.start() != text.find("nonmatching "):
        return text
    address = int(match[2], 16)
    if address not in pending:
        return text
    pending.remove(address)
    # Preserve the symbol for references, but give it no type or size.
    return (text[:match.start()] + f".globl {match[1]}\n{match[1]}:\n" +
            match[3] + text[match.end():])


def main():
    pending = {}
    with (ROOT / "config/usa/text_padding.tsv").open() as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            addresses = pending.setdefault(row["program"], set())
            address = int(row["address"], 16)
            if address in addresses:
                raise ValueError(f"duplicate padding entry {row}")
            addresses.add(address)
    changes = {}
    for program, addresses in pending.items():
        for path in (ROOT / "asm/usa" / program).glob("*.s"):
            text = path.read_text()
            updated = strip_padding(text, addresses)
            if text != updated:
                changes[path] = updated
        if addresses:
            raise ValueError(f"stale padding entries in {program}: {sorted(map(hex, addresses))}")
    for path, updated in changes.items():
        path.write_text(updated)


if __name__ == "__main__":
    main()

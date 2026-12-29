"""Build X/ executable headers, including the BSS fields absent from mkexe.py."""
from pathlib import Path
import sys
import tomllib

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import psxexe


def main():
    image, output, region, sp = sys.argv[1:]
    payload = Path(image).read_bytes()
    config = tomllib.loads(Path("stagecoach.toml").read_text())
    program = config["programs"][Path(image).stem]
    bss = program["bss"]
    fields = {
        "pc": program["entry"],
        "text_addr": program["load"],
        "text_size": len(payload),
        "sp_addr": int(sp, 0),
        "bss_addr": bss,
        "bss_size": program["end"] - bss if bss else 0,
    }
    header = psxexe.build(fields, psxexe.REGION_STRINGS[region])
    Path(output).write_bytes(header + payload)


if __name__ == "__main__":
    main()

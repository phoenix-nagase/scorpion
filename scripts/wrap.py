"""Pass each X/ program's configured header fields to Stagecoach."""
from pathlib import Path
import sys
import tomllib

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import mkexe


def main():
    image, output, region, sp = sys.argv[1:]
    config = tomllib.loads(Path("stagecoach.toml").read_text())
    program = config["programs"][Path(image).stem]
    args = [image, output, "--entry", hex(program["entry"]),
            "--addr", hex(program["load"]), "--region", region, "--sp", sp]
    if program["bss"]:
        args.extend(["--bss-addr", hex(program["bss"]),
                     "--bss-size", hex(program["end"] - program["bss"])])
    mkexe.main(args)


if __name__ == "__main__":
    main()

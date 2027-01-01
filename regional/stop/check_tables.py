"""Rebuild STOP's 22 row pointers and 19 handler records for each local disc."""
from pathlib import Path
import struct
import subprocess
import sys

from check_storage import ROOT, read, require, symbols

HERE = Path(__file__).resolve().parent
COMPILER = ROOT / "tools" / "toolchain" / "gcc-2.6.3-psx"
CROSS = "mipsel-linux-gnu-"
# Image offsets of the line pointers, dispatch table, blank string and marker.
LAYOUT = {
    "usa": (0x62444, 0x62698, 0x69F20, 0x69F1C),
    "eur": (0x62468, 0x626BC, 0x69F44, 0x69F40),
    "jpn": (0x5725C, 0x574AC, 0x5DE1C, 0x5DE20),
}


def compile_tables(region, out):
    def run(*cmd, **kwargs):
        subprocess.run(cmd, cwd=out, check=True, **kwargs)

    run(COMPILER / "cpp", "-lang-c", "-undef", f"-DREGION_{region.upper()}",
        HERE / "tables.c", "tables.i")
    run(COMPILER / "cc1", "-quiet", "-O0", "-G0", "tables.i", "-o", "tables.s")
    with (out / "tables.s").open() as src, (out / "tables.masm").open("w") as dst:
        run(sys.executable, ROOT / "tools/maspsx/maspsx.py", "--aspsx-version=2.21",
            "-G0", stdin=src, stdout=dst)
    run(CROSS + "as", "-EL", "-march=r3000", "-mabi=32", "-no-pad-sections",
        "-O0", "-G0", "-o", "tables.o", "tables.masm")
    run(CROSS + "ld", "-EL", "-T", "symbols.ld", "tables.o", "-o", "tables.elf")
    run(CROSS + "objcopy", "-O", "binary", "-j", ".data", "tables.elf", "tables.bin")
    return (out / "tables.bin").read_bytes()


def check(region):
    h, data = read(region, "stop")
    load = h["text_addr"]
    lines, ops, blank, marker = LAYOUT[region]
    out = ROOT / "build/reg-stop" / region
    out.mkdir(parents=True, exist_ok=True)
    if region == "jpn":
        handlers = (HERE / "handlers.jpn.ld").read_text()
    else:
        delta = 0 if region == "usa" else 0x24
        handlers = "".join(f"{name} = {addr + delta:#x};\n"
                           for name, addr in symbols("stop").items()
                           if 0x80025C98 <= addr <= 0x800264C8)
    (out / "symbols.ld").write_text(
        "SECTIONS { .data : { *(.data) } }\n"
        f"gStopScrollText = {load:#x};\n"
        f"gStopBlankLine = {load + blank:#x};\n"
        f"gStopEndMarker = {load + marker:#x};\n" + handlers)
    built = compile_tables(region, out)
    require(built == data[lines:lines + 88] + data[ops:ops + 152], f"{region}: tables differ")

    # Check the full display text extent without saving any strings.
    rows = []
    spans = []
    for ptr in struct.unpack_from("<22I", built):
        start = ptr - load
        end = data.index(0, start)
        rows.append(data[start:end].decode("shift_jis"))
        if start not in (blank, marker):
            spans.append((start, (end + 4) & ~3))
    require(rows.count("") == 4 and rows[-1] == "E", f"{region}: unexpected line markers")
    edge = 0
    for start, end in sorted(spans):
        require(start == edge, f"{region}: gap or overlap between lines")
        edge = end
    require(len(spans) == 17 and edge == 0x20C, f"{region}: scrolling text extent")
    print(f"{region}/stop: 88 row pointer bytes and 152 dispatch bytes match")
    return rows


if __name__ == "__main__":
    lines = [check(r) for r in LAYOUT]
    require(lines[0] == lines[1] == lines[2], "regional line text differs")

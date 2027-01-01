"""Verify additional Japanese menu functions with pinned relocation targets."""
from functools import cache
from pathlib import Path
import re
import subprocess
import sys

import cards

HERE = Path("regional/jpn/menus")
OUT = Path("build/reg-jmenus")
CROSS = "mipsel-linux-gnu-"
LOAD = 0x80023000
FLAGS = {
    "delayed": ["-O1", "-fdelayed-branch"],
    "before": ["-O2", "-fno-schedule-insns2"],
    "after": ["-O2", "-fno-schedule-insns"],
    "early": ["-O1", "-fschedule-insns", "-fdelayed-branch"],
    "late": ["-O1", "-fschedule-insns2", "-fdelayed-branch"],
    "default": ["-O2"],
    "ordered": ["-O2", "-fno-schedule-insns", "-fno-schedule-insns2"],
}


def run(*args, data=None):
    return subprocess.check_output(args, input=data)


@cache
def compile_unit(unit, mode):
    if mode == "usa":
        obj = Path("build/usa/src", unit + ".c.o")
    else:
        obj = OUT / mode / (unit + ".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        gcc = Path("tools/toolchain/gcc-2.6.3-psx")
        run(gcc / "cpp", "-lang-c", "-undef", "-D__GNUC__=2", "-D__GNUC_MINOR__=6",
            "-Iinclude", "-DREGION_JPN", Path("src", unit + ".c"), obj.with_suffix(".i"))
        run(gcc / "cc1", "-quiet", *FLAGS[mode.removesuffix("-return")], "-G0", obj.with_suffix(".i"),
            "-o", obj.with_suffix(".s"))
        source = obj.with_suffix(".s").read_bytes()
        if unit == "shared/card_events" and mode == "default-return":
            source = cards.schedule(source)
        if unit == "shared/save_compare":
            # Fill the second load delay with the first pointer increment.
            source = source.replace(b"\taddu\t$5,$5,4\n\tlw\t$2,0($4)\n\t#nop\n",
                                    b"\tlw\t$2,0($4)\n\taddu\t$5,$5,4\n")
        if mode.endswith("-return"):
            source = run(sys.executable, "scripts/epilogue.py", data=source)
        asm = run(sys.executable, "tools/maspsx/maspsx.py", "--aspsx-version=2.21",
                  "--use-comm-section", "--max-comm-alignment=4", "-G0", data=source)
        run(CROSS + "as", "-EL", "-march=r3000", "-mabi=32", "-I.", "-Iinclude",
            "-no-pad-sections", "-O0", "-G0", "-o", obj, data=asm)
    listing = run(CROSS + "nm", "-S", obj).decode()
    functions = {name: (int(loc, 16), int(n, 16)) for loc, n, name in
                 re.findall(r"^(\w+) (\w+) [Tt] (\w+)$", listing, re.M)}
    return obj, functions


def verify(prog):
    work = OUT / prog
    work.mkdir(parents=True, exist_ok=True)
    mapping = Path("build/regions/jpn") / prog
    image = Path("disc/jpn", prog + ".text").read_bytes()
    layout = (mapping / "layout.ld").read_text()
    pins = dict(re.findall(r"^(\w+) = 0x(\w+);", layout, re.M))
    for line in (HERE / "symbols.tsv").read_text().splitlines():
        program, symbol, addr = line.split()
        if program == prog:
            pins[symbol] = addr
    used = []
    for line in (mapping / "functions.tsv").read_text().splitlines():
        addr, n, _, status, *_ = line.split()
        if status == "exact":
            used.append((int(addr, 16), int(addr, 16) + int(n)))
    for line in Path("build/reg-jsdk/exact.tsv").read_text().splitlines():
        program, addr, n, _ = line.split()
        if program == prog:
            used.append((int(addr, 16), int(addr, 16) + int(n)))

    for line in (HERE / "functions.tsv").read_text().splitlines():
        program, addr, name, mode, unit = line.split()
        if program != prog:
            continue
        pc = int(addr, 16)
        obj, functions = compile_unit(unit, mode)
        offset, n = functions[name]
        # Probe each candidate independently. Sibling functions in the same
        # object can have different lengths in Japan and are never credited here.
        script = [f"SECTIONS {{ .text 0x{pc-offset:X} : SUBALIGN(4) {{ *(.text) }}",
                  ".rodata : { *(.rodata) } /DISCARD/ : { *(*) } }"]
        script.extend(f"{sym} = 0x{value};" for sym, value in pins.items())
        ld, elf, code = [work / (name + ext) for ext in (".ld", ".elf", ".bin")]
        ld.write_text("\n".join(script) + "\n")
        run(CROSS + "ld", "-EL", "-T", ld, obj, "-o", elf)
        run(CROSS + "objcopy", "-O", "binary", "-j", ".text", elf, code)
        got = code.read_bytes()[offset:offset+n]
        want = image[pc-LOAD:pc-LOAD+n]
        if not n or len(got) != n or got != want:
            raise ValueError(f"{prog}/{name} mismatch at {pc:#x}")
        if any(a < pc+n and pc < b for a, b in used):
            raise ValueError(f"{prog}/{name} overlaps previously verified code")
        used.append((pc, pc+n))
        yield prog, addr, n, name


if __name__ == "__main__":
    rows = []
    for prog in ("stop", "tittle", "missel"):
        hits = list(verify(prog))
        print(prog, len(hits), "functions,", sum(x[2] for x in hits), "bytes")
        rows.extend(hits)
    with (OUT / "exact.tsv").open("w") as report:
        for row in rows:
            print(*row, sep="\t", file=report)

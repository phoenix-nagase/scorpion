"""Verify independently placed Japanese LOADER and MOVIE C functions."""

import re
import subprocess
import sys
from functools import lru_cache
from pathlib import Path

sys.path.insert(0, "scripts")
import epilogue

HERE = Path(__file__).parent
BUILD = Path("build/reg-jplayback")
CROSS = "mipsel-linux-gnu-"
GCC = Path("tools/toolchain/gcc-2.6.3-psx")
OPTIONS = {
    "O1": ["-O1"],
    "O2": ["-O2"],
    "early": ["-O2", "-fno-schedule-insns2"],
    "plain": ["-O2", "-fno-schedule-insns", "-fno-schedule-insns2"],
    "sdk": ["-O2"],
}

# Recover the data references independently of the US-derived object layout.
PINS = {
    "movie": dict(
        gMovieRing=0x8004C11C, gMovieStatus=0x8004C0FC, gMovieHeight=0x8004C12C,
        gMovieWidth=0x8004C124, gMovieOffsetY=0x8004C13C, gMovieOffsetX=0x8004C134,
        gMovieFrame=0x8004C144, setMovieBuffers=0x80023E8C, setMovieRects=0x80023EB4,
        initMovieStream=0x80023F28,
    ),
    "loader": dict(
        gLoaderDraw0=0x80068124, gLoaderDraw1=0x80068194,
        gLoaderDisplay0=0x80068180, gLoaderDisplay1=0x800681F0,
        DrawSync=0x8002BE14, InitGeom=0x80031A30, gLoaderFrames=0x80068124, gLoaderFrameCount=0x8007056C,
        gLoaderActiveCount=0x80068244, gLoaderVisibleCount=0x80068204,
        gLoaderActive=0x800675F8, gLoaderFrameIndex=0x800682D0, gLoaderTables=0x80068254,
        gLoaderScreen=0x800682A0, gLoaderComboDisplay=0x80068280,
        gLoaderAppend=0x8005F61C, gFileIndex=0x8005F604, gLoaderBankStep=0x8005F588,
    ),
}


# The Japanese scheduler hoists frame saves ahead of independent argument
# setup and chooses a different order for adjacent independent loads. Use
# only complete instruction groups so branch/delay pairs remain intact.
SCHEDULE = {
    ("stream", "O2"): [
        ("\tla\t$4,gMovieDisplay+8\n", "\tsw\t$31,28($sp)\n\tsw\t$16,24($sp)\n"),
    ],
    ("actor", "early"): [
        ("\tlw\t$6,gLoaderActiveCount\n", "\tla\t$4,gLoaderActive\n"),
        ("\tlw\t$6,gLoaderVisibleCount\n", "\tla\t$4,gLoaderVisible\n"),
    ],
    ("resources", "O2"): [
        ("\tli\t$5,-1\t\t\t# 0xffffffff\n", "\tsw\t$31,16($sp)\n"),
        ("\taddu\t$5,$5,2\n", "\tlw\t$3,gLoaderAppend\n"),
    ],
    ("images", "early"): [
        ("\tmove\t$18,$6\n", "\tlw\t$4,0($4)\n\tlhu\t$20,88($sp)\n"),
    ],
}


def run(*args, **kwargs):
    return subprocess.check_output(args, **kwargs)


@lru_cache(None)
def compile_unit(program, unit, mode):
    directory = BUILD / program / mode
    directory.mkdir(exist_ok=True, parents=True)
    obj = directory / (unit + ".o")
    src = Path("src") / program / (unit + ".c")
    if program == "loader" and unit in ("hex", "devices", "loader_main"):
        src = HERE / (unit + ".c")
    run(GCC / "cpp", "-lang-c", "-undef", "-D__GNUC__=2", "-D__GNUC_MINOR__=6",
        "-Iinclude", "-DREGION_JPN", src, obj.with_suffix(".i"))
    run(GCC / "cc1", "-quiet", *OPTIONS[mode], "-G0", obj.with_suffix(".i"),
        "-o", obj.with_suffix(".s"))
    source = obj.with_suffix(".s").read_text()
    if mode != "sdk":
        source = epilogue.prepare(source)
    for first, second in SCHEDULE.get((unit, mode), []):
        if source.count(first + second) != 1:
            raise ValueError(f"{unit} scheduling pattern changed")
        source = source.replace(first + second, second + first)
    asm = run(sys.executable, "tools/maspsx/maspsx.py", "--aspsx-version=2.21",
              "--use-comm-section", "--max-comm-alignment=4", "-G0", input=source.encode())
    run(CROSS + "as", "-EL", "-march=r3000", "-mabi=32", "-I.", "-Iinclude",
        "-no-pad-sections", "-O0", "-G0", "-o", obj, input=asm)
    listing = run(CROSS + "nm", "-nS", obj, text=True)
    functions = {name: (int(offset, 16), int(size, 16))
                 for offset, size, name in re.findall(r"^(\w+) (\w+) [Tt] (\w+)$", listing, re.M)}
    return obj, functions


def verify(program, name, unit, mode, pc, size):
    obj, functions = compile_unit(program, unit, mode)
    offset, length = functions[name]
    if size != length:
        raise ValueError(f"{name} compiled to {length} bytes, expected {size}")
    layout = (Path("build/regions/jpn") / program / "layout.ld").read_text()
    symbols = {key: int(value, 16)
               for key, value in re.findall(r"^(\w+) = 0x(\w+);", layout, re.M)}
    symbols.update(PINS[program])
    symbols[name] = pc
    script = ["SECTIONS {", f".text 0x{pc - offset:X} : SUBALIGN(4) {{ {obj}(.text) }}",
              ".rodata 0x800230B0 : { *(.rodata) }", "/DISCARD/ : { *(*) }", "}"]
    script += [f"{key} = 0x{value:X};" for key, value in symbols.items()]
    base = obj.parent / name
    ld = base.with_suffix(".ld")
    elf = base.with_suffix(".elf")
    raw = base.with_suffix(".bin")
    ld.write_text("\n".join(script))
    run(CROSS + "ld", "-EL", "-T", ld, "-o", elf)
    run(CROSS + "objcopy", "-O", "binary", "-j", ".text", elf, raw)
    image = Path(f"disc/jpn/{program}.text").read_bytes()
    start = pc - 0x80023000
    return raw.read_bytes()[offset:offset + size] == image[start:start + size]


def main():
    out = BUILD / "exact.tsv"
    out.unlink(missing_ok=True)
    matches, failures = [], []
    for line in (HERE / "functions.tsv").read_text().splitlines():
        program, name, unit, mode, pc, size = line.split()
        if verify(program, name, unit, mode, int(pc, 16), int(size)):
            matches.append(f"{program}\t{pc}\t{size}\t{name}\n")
        else:
            failures.append(name)
    if failures:
        sys.exit("mismatches in " + ", ".join(failures))
    out.write_text("".join(matches))
    print(f"Japanese LOADER/MOVIE verified {len(matches)} functions")


if __name__ == "__main__":
    main()

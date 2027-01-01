"""Link European launcher C at retail addresses and compare each owned section."""
import hashlib
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
SRC = Path(__file__).resolve().parent
OUT = ROOT / "build/reg-launcher"
sys.path.insert(0, str(ROOT / "tools"))
import gpextern
import psxexe

CROSS = "mipsel-linux-gnu-"
GCC = ROOT / "tools/toolchain/gcc-2.6.3-psx"
LOAD = 0x80023000
# Offsets from LOAD, end exclusive. Only direct accesses marked here use GP.
UNITS = [
    ("runtime_hook", 0x04CC, 0x04D4, ""),
    ("launch", 0x0590, 0x05D0, ""),
    ("present", 0x05D0, 0x06A4, "gFrameCount"),
    ("swap", 0x06A4, 0x072C, ""),
    ("draw", 0x072C, 0x0770, ""),
    ("main", 0x0770, 0x07F0, "gFinished"),
    ("load", 0x07F0, 0x08D0, ""),
    ("loadAt", 0x08D0, 0x0A00, ""),
    ("delay", 0x0A00, 0x0A90, "gDelay"),
    ("setup", 0x0A90, 0x0B90, ""),
    ("fade", 0x0B90, 0x0E18, "gFade"),
    ("fadeOut", 0x0E18, 0x10A8, "gFadeOut"),
    ("hold", 0x10A8, 0x10D4, "gHold"),
    ("art", 0x10D4, 0x13F0, ""),
    ("update", 0x13F0, 0x1490, "gPhase"),
    ("reset", 0x1490, 0x14D0, ""),
    ("setupInitial", 0x14D0, 0x15EC, ""),
    ("tables", 0x15EC, 0x16C0, "gActiveBuffer gTable1 gTable0 gHead0 gBufferIndex gOrderingCursor"),
    ("init", 0x16C0, 0x16F8, ""),
    ("unpack", 0x16F8, 0x17D0, ""),
    ("clear", 0x17D0, 0x17DC, "gBlock"),
    ("chunk", 0x17DC, 0x19AC, "gBlock gQuota gStep gSource gOutput gBits gMask gLimit "
     "gMatch gCount gIndex gFlags"),
]


def run(*args, data=None):
    return subprocess.run(args, cwd=OUT, input=data, check=True, stdout=subprocess.PIPE).stdout


def compile_unit(name, symbols):
    src = ROOT / "src/shared" if name == "runtime_hook" else SRC
    limit = 8 if name == "tables" else 4
    small = f"-G{limit}"
    run(GCC / "cpp", "-lang-c", "-undef", "-I" + str(ROOT / "include"), "-I" + str(src),
        src / f"{name}.c", f"{name}.i")
    run(GCC / "cc1", "-quiet", "-O2", small, f"{name}.i", "-o", f"{name}.s")
    asm = run(sys.executable, ROOT / "tools/maspsx/maspsx.py", "--aspsx-version=2.21",
              "--use-comm-section", "--max-comm-alignment=4", small,
              data=(OUT / f"{name}.s").read_bytes())
    if symbols:
        asm = gpextern.prepare(asm.decode(), symbols.split(), limit).encode()
    run(CROSS + "as", "-EL", "-march=r3000", "-mabi=32", "-no-pad-sections", "-O0", "-G0",
        "-o", f"{name}.o", data=asm)


def main():
    disc = (ROOT / "disc/eur/SCES_000.07").read_bytes()
    if hashlib.sha1(disc).hexdigest() != "3d6bb16a022c453b0754501761aecc2582f787ff":
        raise SystemExit("unexpected European launcher")
    header = psxexe.build(dict(pc=0x800234D4, text_addr=LOAD, text_size=0xF800,
                               bss_addr=0x80032144, bss_size=0x1638, sp_addr=0x801FFFF0),
                          psxexe.REGION_STRINGS["SCES"])
    if header != disc[:psxexe.HEADER_SIZE]:
        raise SystemExit("launcher header mismatch")
    image = disc[psxexe.HEADER_SIZE:]
    OUT.mkdir(parents=True, exist_ok=True)
    sections = ["SECTIONS {", ".rodata 0x80023034 : SUBALIGN(4) { *(.rodata) *(.rdata) }"]
    for name, start, end, symbols in UNITS:
        compile_unit(name, symbols)
        sections.append(f".{name} {LOAD+start:#x} : SUBALIGN(4) {{ {name}.o(.text) }}")
    sections.extend(["}", (SRC / "symbols.ld").read_text()])
    (OUT / "launcher.ld").write_text("\n".join(sections))
    run(CROSS + "ld", "-EL", "-T", "launcher.ld", "-o", "launcher.elf",
        *(f"{name}.o" for name, *_ in UNITS))
    total = 0
    for name, start, end, _ in UNITS + [("rodata", 0x34, 0x48, "")]:
        run(CROSS + "objcopy", "-O", "binary", "-j", "." + name, "launcher.elf", name + ".bin")
        if (OUT / (name + ".bin")).read_bytes() != image[start:end]:
            raise SystemExit(f"{name}: mismatch at {LOAD+start:#x}..{LOAD+end:#x}")
        if name != "rodata":
            total += end - start
    print(f"SCES_000.07: {len(UNITS)} C functions, {total:,} code bytes, "
          "20 jump table bytes and the EXE header match")
    return header


if __name__ == "__main__":
    main()

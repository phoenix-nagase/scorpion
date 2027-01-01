"""Link and verify the Japanese boot executable after the US build."""
import re
import struct
import subprocess
import sys
from pathlib import Path

import schedule

HERE = Path("regional/jpn/main")
BUILD = Path("build/reg-jmain")
CROSS = "mipsel-linux-gnu-"
LOAD = 0x80012000
ASFLAGS = ["-EL", "-march=r3000", "-mabi=32", "-I.", "-Iinclude", "-no-pad-sections", "-O0", "-G0"]

# Startup, BIOS/syscall wrappers and their alignment. No C code in these spans.
ASM = [
    (0x800139CC, 0x80013A88), (0x80014C44, 0x80014C94),
    (0x800170A8, 0x800170B8), (0x80017208, 0x80017218),
    (0x80017C20, 0x80017C40), (0x80018D2C, 0x80018D3C),
    (0x80019260, 0x800192A0), (0x80019744, 0x80019754),
]


def run(*args, data=None):
    return subprocess.check_output(args, input=data)


def compile_unit(obj):
    name = obj.stem
    src = HERE / (name + ".c")
    game = not src.exists()
    if game:
        src = Path("src") / src.name
    gcc = Path("tools/toolchain") / ("gcc-2.7.2-psx" if game else "gcc-2.6.3-psx")
    run(gcc / "cpp", "-lang-c", "-undef", "-D__GNUC__=2", "-D__GNUC_MINOR__=6",
        "-Iinclude", "-DREGION_JPN", src, obj.with_suffix(".i"))
    run(gcc / "cc1", "-quiet", "-O0" if game else "-O2", "-G0",
        obj.with_suffix(".i"), "-o", obj.with_suffix(".s"))
    code = obj.with_suffix(".s").read_bytes()
    if game:
        code = run(sys.executable, "scripts/epilogue.py", data=code)
        code = schedule.prepare(name, code.decode()).encode()
    assembly = run(sys.executable, "tools/maspsx/maspsx.py", "--aspsx-version=2.21",
                   "--use-comm-section", "--max-comm-alignment=4", "-G0", data=code)
    run(CROSS + "as", *ASFLAGS, "-o", obj, data=assembly)


def disc_sections():
    sections = [
        ("before_table", LOAD, 0x80013690),
        ("after_table", 0x800136A4, 0x800139C4),
        ("disc_data", 0x80019938, 0x8001AD78),
    ]
    sections += [(f"asm_{start:x}", start, end) for start, end in ASM]
    source = ""
    for name, start, end in sections:
        source += f'.section .{name},"a"\n.incbin "disc/jpn/main.text",{start-LOAD},{end-start}\n'
    obj = BUILD / "disc.o"
    run(CROSS + "as", *ASFLAGS, "-o", obj, data=source.encode())
    return obj


def main():
    sys.path.insert(0, "tools")
    import psxexe

    BUILD.mkdir(parents=True, exist_ok=True)
    script = HERE / "main.ld"
    objects = [Path(p) for p in re.findall(r"^    (build/\S+\.o)\(\.text\)", script.read_text(), re.M)]
    for obj in objects:
        if obj.parent == BUILD:
            compile_unit(obj)
        elif not obj.exists():
            sys.exit(f"Run make verify first (missing {obj})")
    elf = BUILD / "main.elf"
    image = BUILD / "main.text"
    run(CROSS + "ld", "-EL", "-T", script, "-o", elf, *objects, disc_sections())
    run(CROSS + "objcopy", "-O", "binary", elf, image)
    run(sys.executable, "tools/padimage.py", image)
    body = image.read_bytes()
    fields = dict(pc=0x800139CC, text_addr=LOAD, text_size=len(body), sp_addr=0x801FFFF0)
    header = bytearray(psxexe.build(fields, psxexe.REGION_STRINGS["SLPS"]))
    # This release carries six additional halfwords after the area string.
    struct.pack_into("<6H", header, 0x7C, 5, 4028, 5518, 14463, 5, 1284)
    exe = BUILD / "PSX.EXE"
    exe.write_bytes(header + body)
    for output in (image, exe):
        subprocess.run(["cmp", output, Path("disc/jpn") / output.name], check=True)
    print(f"Japan PSX.EXE matches ({exe.stat().st_size:,} bytes)")


if __name__ == "__main__":
    main()

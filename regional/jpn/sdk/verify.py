"""Check the Japanese boot SDK variants in each secondary executable."""
from pathlib import Path
import re
import sys
import subprocess

BASE = Path("build/reg-jmain")
OUT = Path("build/reg-jsdk")
PROGRAMS = ("loader", "movie", "game", "gamevs", "stop", "missel", "tittle")
# First function of each Japanese SDK unit in the verified boot build.
UNITS = {
    "cd_read": "CdMix", "cd_service": "cdServiceInterrupt", "cd_wait": "cdWaitCommand",
    "cd_send": "cdSendCommand", "cd_drive": "cdInitDrive", "cd_request": "cdStartRead",
    "cd_dma": "cdFetchSector", "cd_init": "CdInit", "cd_calls": "installDiscCalls",
    "callback": "ResetCallback", "interrupt": "startInterrupts",
}
CROSS = "mipsel-linux-gnu-"
LOAD = 0x80023000


def relink_data(program, work, base, layout, image):
    """Relink the reference objects using Japanese data addresses."""
    pins = {}
    for line in Path("regional/jpn/sdk/data.tsv").read_text().splitlines():
        prog, name, value = line.split()
        if prog == program:
            pins[name] = int(value, 16)
    if not pins:
        return
    script = re.sub(r"^(\w+) = 0x(\w+);",
                    lambda m: f"{m[1]} = 0x{pins[m[1]]:08X};" if m[1] in pins else m[0],
                    layout, flags=re.M)
    # Some US callers use GP-relative instructions that cannot represent
    # these Japanese addresses. Exclude the entire affected US objects.
    gp = int(re.search(r"_gp = (0x\w+);", layout)[1], 16)
    paths = sorted(set(re.findall(r"\{ (\S+\.o)\(", layout)))
    relocs = subprocess.check_output([CROSS + "objdump", "-r", *paths], text=True)
    skip = set()
    for line in relocs.splitlines():
        if "file format" in line:
            path = line.split(":")[0]
        elif "R_MIPS_GPREL16" in line:
            symbol = line.split()[2]
            if symbol in pins and not -32768 <= pins[symbol] - gp <= 32767:
                skip.add(path)
    script = "\n".join(line for line in script.splitlines()
                       if not (line.startswith(".unit") and line.split("{ ")[1].split("(")[0] in skip))
    ld = work / "data.ld"
    ld.write_text(script)
    elf = work / "data.elf"
    with (work / "link.log").open("w") as log:
        subprocess.run([CROSS + "ld", "-EL", "--no-check-sections", "-T", ld, "-o", elf],
                       stderr=log, check=True)
    sections = subprocess.check_output([CROSS + "readelf", "-SW", elf], text=True)
    offsets = {int(i): (int(a, 16), int(o, 16), int(n, 16)) for i, a, o, n in
               re.findall(r"\.unit(\d+)\s+PROGBITS\s+(\w+)\s+(\w+)\s+(\w+)", sections)}
    objects = {path: offsets[int(i)] for i, path in
               re.findall(r"\.unit(\d+) 0x\w+.*?\{ (\S+\.o)\(\.text\)", script)
               if int(i) in offsets}
    linked = elf.read_bytes()
    for row in (base / "functions.tsv").read_text().splitlines():
        value, size, name, status, path, _ = row.split("\t")
        if status != "diff" or "/shared/" not in path or path not in objects:
            continue
        pc, length = int(value, 16), int(size)
        start, offset, total = objects[path]
        if not (start <= pc and pc + length <= start + total and pc >= LOAD):
            continue
        pos = offset + pc - start
        if linked[pos:pos + length] == image[pc - LOAD:pc - LOAD + length]:
            yield program, pc, length, name


# The US units use GP-relative accesses, unlike the Japanese objects.
G0 = ("gs_active_buffer gs_clear gs_draw_env gs_init_graph gs_init_scale "
      "gs_light_mode gs_set_offset gs_set_scale gs_sort_model_batch "
      "gs_sort_node_batch gs_swap gs_triangles").split()


def compile_g0():
    gcc = Path("tools/toolchain/gcc-2.6.3-psx")
    for name in G0:
        src = Path("src/shared") / f"{name}.c"
        obj = OUT / f"{name}.o"
        subprocess.run([gcc / "cpp", "-lang-c", "-undef", "-D__GNUC__=2", "-D__GNUC_MINOR__=6",
                        "-Iinclude", "-DREGION_JPN", src, obj.with_suffix(".i")], check=True)
        subprocess.run([gcc / "cc1", "-quiet", "-O2", "-G0", obj.with_suffix(".i"),
                        "-o", obj.with_suffix(".s")], check=True)
        asm = subprocess.check_output([sys.executable, "tools/maspsx/maspsx.py",
                                       "--aspsx-version=2.21", "--use-comm-section", "--max-comm-alignment=4", "-G0"], input=obj.with_suffix(".s").read_bytes())
        subprocess.run([CROSS + "as", "-EL", "-march=r3000", "-mabi=32", "-I.", "-Iinclude",
                        "-no-pad-sections", "-O0", "-G0", "-o", obj], input=asm, check=True)


def g0(program, work, layout, image):
    script = []
    candidates = []
    symbols = {n: int(v, 16) for n, v in re.findall(r"^(\w+) = 0x(\w+);", layout, re.M)}
    for line in Path("regional/jpn/sdk/data.tsv").read_text().splitlines():
        prog, name, value = line.split()
        if prog == program:
            symbols[name] = int(value, 16)
    for name in G0:
        obj = OUT / f"{name}.o"
        match = re.search(rf"\.unit\d+ (0x\w+).*?shared/{name}\.c\.o\(\.text\)", layout)
        if not match:
            continue
        start = int(match[1], 16)
        script.append(f".{name} 0x{start:X} : SUBALIGN(4) {{ {obj}(.text) }}")
        match = re.search(rf"\.unit\d+ (0x\w+).*?shared/{name}\.c\.o\(\.rodata\)", layout)
        if match:
            script.append(f".{name}_ro {match[1]} : SUBALIGN(4) {{ {obj}(.rodata) }}")
        listing = subprocess.check_output([CROSS + "nm", "-nS", obj], text=True)
        for addr, size, fn in re.findall(r"^(\w+) (\w+) [Tt] (\w+)$", listing, re.M):
            candidates.append((name, start, int(addr, 16), int(size, 16), fn))
    if not candidates:
        return
    ld = work / "g0.ld"
    elf = work / "g0.elf"
    ld.write_text("\n".join(["SECTIONS {"] + script + ["/DISCARD/ : { *(*) }", "}"] +
                [f"{n} = 0x{v:X};" for n, v in symbols.items()]))
    subprocess.run([CROSS + "ld", "-EL", "--no-check-sections", "-T", ld, "-o", elf], check=True)
    data = elf.read_bytes()
    listing = subprocess.check_output([CROSS + "readelf", "-SW", elf], text=True)
    offsets = {n: int(o, 16) for n, o in re.findall(r"\.(\w+)\s+PROGBITS\s+\w+\s+(\w+)", listing)}
    for n, start, off, size, fn in candidates:
        pos = offsets[n] + off
        pc = start + off
        actual = data[pos:pos + size]
        expected = image[pc - LOAD:pc - LOAD + size]
        if size and len(actual) == size and pc >= LOAD and actual == expected:
            yield program, pc, size, fn


def probe(program):
    work = OUT / program
    work.mkdir(exist_ok=True, parents=True)
    image = Path(f"disc/jpn/{program}.text").read_bytes()
    base = Path("build/regions/jpn") / program
    layout = (base / "layout.ld").read_text()
    yield from g0(program, work, layout, image)
    yield from relink_data(program, work, base, layout, image)
    symbols = {n: int(v, 16) for n, v in re.findall(r"^(\w+) = 0x(\w+);", layout, re.M)}
    # CD call table is adjacent to the cache flush wrapper, unlike the
    # alternate initializer that installs it.
    symbols["installDiscCalls"] = symbols["biosFlushCache"] - 0x150
    symbols["gCdDataMessage"] = symbols["gCdUnknown"] + 8
    # The saved SP sits 0x50 below the pad state, which MOVIE omits.
    symbols["gInterruptStackTop"] = (symbols["gSoundUsesRestart"] - 0x54 if program == "movie"
                                     else symbols["gPadState"] - 0x50)
    table = re.search(r"\.unit\d+ (0x\w+).*?shared/cd_service\.c\.o\(\.rodata\)", layout)[1]
    script = ["SECTIONS {"]
    paths = []
    for name, first in UNITS.items():
        obj = BASE / (name + ".o")
        paths.append(obj)
        script.append(f".{name} 0x{symbols[first]:X} : SUBALIGN(4) {{ {obj}(.text) }}")
    script.append(f".rodata {table} : SUBALIGN(4) {{ *(.rodata) }}")
    script.extend(["/DISCARD/ : { *(*) }", "}"])
    script += [f"PROVIDE({key} = 0x{value:X});" for key, value in symbols.items()]
    ld = work / "sdk.ld"
    ld.write_text("\n".join(script) + "\n")
    elf = work / "sdk.elf"
    subprocess.run([CROSS + "ld", "-EL", "-T", ld, "-o", elf, *paths], check=True)
    listing = subprocess.check_output([CROSS + "nm", "-nS", elf], text=True)
    data = work / "sdk.text"
    subprocess.run([CROSS + "objcopy", "-O", "binary", *[f"--only-section=.{n}" for n in UNITS],
                    elf, data], check=True)
    code = data.read_bytes()
    start = min(symbols[f] for f in UNITS.values())
    for addr, size, name in re.findall(r"^(\w+) (\w+) [Tt] (\w+)$", listing, re.M):
        pc, length = int(addr, 16), int(size, 16)
        expected = image[pc - LOAD:pc - LOAD + length]
        linked = code[pc - start:pc - start + length]
        if pc < LOAD or not length or len(expected) != length or linked != expected:
            raise SystemExit(f"{program}: Japanese SDK mismatch for {name} at {pc:#x}")
        yield program, pc, length, name


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    compile_g0()
    rows = []
    for prog in PROGRAMS:
        # Baseline entries can overlap a function in an alternative build.
        # Credit each range at most once across all three passes.
        used = []
        path = Path("build/regions/jpn") / prog / "functions.tsv"
        for line in path.read_text().splitlines():
            addr, size, _, status, *_ = line.split()
            if status == "exact":
                pc = int(addr, 16)
                used.append((pc, pc + int(size)))
        for row in sorted(probe(prog)):
            _, pc, size, _ = row
            if not any(a < pc + size and pc < b for a, b in used):
                rows.append(row)
                used.append((pc, pc + size))
    (OUT / "exact.tsv").write_text("".join(
        f"{prog}\t{addr:08X}\t{size}\t{name}\n" for prog, addr, size, name in rows))
    print(f"Additional Japanese SDK matches: {len(rows)} functions, {sum(r[2] for r in rows):,} bytes")


if __name__ == "__main__":
    main()

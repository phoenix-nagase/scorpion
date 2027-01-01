"""Build SCES_000.07 from launcher C, shared SDK objects and local disc sections."""
import re
import subprocess

import verify
from verify import CROSS, LOAD, OUT, ROOT, SRC, UNITS, psxexe

PROBE = ROOT / "build/regions/eur/launcher/loader"
DISC = ROOT / "disc/eur/SCES_000.07"
SHARED = "build/usa/src/shared/"

# Image-relative offsets. BIOS table entries occupy 16 bytes including alignment.
VECTORS = (0x19AC, 0x19BC, 0x19CC, 0x19DC, 0x19EC, 0x4700, 0x5EAC, 0x7810,
           0x7820, 0x7830, 0x7850, 0x7860, 0x7870, 0x7F30)
SYSCALLS = (0x7800, 0x7840)
PADDING = {a + 12 for a in VECTORS} | {0x6F18}


def disc_sections():
    # Keep the data and reviewed assembly separate. All unassigned bytes in
    # the final image are zero-filled by the linker, never copied from disc.
    ranges = [(0, 0x34), (0x48, 0x4CC), (0x4D4, 0x580), (0x580, 0x590),
              (0x7F40, 0xDFA0), (0xF004, 0xF0EC)]
    ranges.extend((a, a + 12) for a in VECTORS)
    ranges.extend((a, a + 16) for a in SYSCALLS)
    lines = []
    for start, end in ranges:
        section = f".disc{start:X}"
        lines.extend([f'.section {section},"a"',
                      f'.incbin "disc/eur/SCES_000.07", {psxexe.HEADER_SIZE+start}, {end-start}'])
        yield start, end, f"disc.o({section})"
    subprocess.run([CROSS + "as", "-EL", "-march=r3000", "-mabi=32", "-no-pad-sections",
                    "-o", OUT / "disc.o"], cwd=ROOT, input="\n".join(lines) + "\n",
                   text=True, check=True)


def sdk_sections():
    groups = {}
    for row in (PROBE / "functions.tsv").read_text().splitlines():
        address, size, _, status, obj, _ = row.split()
        if status != "exact":
            continue
        if not re.fullmatch(SHARED + r"\w+\.c\.o", obj):
            raise SystemExit(f"unexpected SDK object: {obj}")
        start = int(address, 16) - LOAD
        groups.setdefault(obj, []).append((start, start + int(size)))
    # InitGeom was displaced by a different math library layout. Its entire
    # text matches the C unit used by the US loader at this address.
    groups[SHARED + "gte_init.c.o"] = [(0x67BC, 0x6824)]
    for obj, spans in groups.items():
        spans.sort()
        for (_, end), (start, _) in zip(spans, spans[1:]):
            if end != start:
                raise SystemExit(f"noncontiguous SDK unit: {obj}")
        yield spans[0][0], spans[-1][1], f"../../{obj}(.text)"
    yield 0xDFA0, 0xF004, f"../../{SHARED}clear_interrupt.c.o(.data)"


def script():
    parts = list(disc_sections()) + list(sdk_sections())
    parts.extend((a, b, f"{name}.o(.text)") for name, a, b, _ in UNITS)
    parts.append((0x34, 0x48, "update.o(.rodata .rdata)"))
    lines = ["SECTIONS {", f".image {LOAD:#x} : SUBALIGN(4) {{"]
    prev = 0
    for start, end, source in sorted(parts):
        expected = prev + 4 if prev in PADDING else prev
        if start != expected or end <= start:
            raise SystemExit(f"unexpected section boundary {prev:#x} -> {start:#x}")
        lines += [f". = {start:#x};", source,
                  f'ASSERT(. == {end:#x}, "bad length for {source}");']
        prev = end
    lines += [". = 0xF800;", "}", "/DISCARD/ : { *(*) }", "}"]
    # Use the probe's symbols only for external references. The link must
    # resolve functions and storage provided by C to their actual definitions.
    symbols = {}
    for path in (PROBE / "layout.ld", SRC / "symbols.ld"):
        symbols.update(re.findall(r"^(\w+) = (0x[\dA-Fa-f]+);", path.read_text(), re.M))
    lines.append(f"_gp = {symbols.pop('_gp')};")
    lines.extend(f"PROVIDE({name} = {value});" for name, value in symbols.items())
    return "\n".join(lines) + "\n"


def main():
    if not all((PROBE / path).is_file() for path in ("functions.tsv", "layout.ld")):
        raise SystemExit("run regional/secondary.py eur loader --launcher first")
    header = verify.main()
    (OUT / "full.ld").write_text(script())
    verify.run(CROSS + "ld", "-EL", "-T", "full.ld", "-Map", "full.map", "-o", "full.elf")
    verify.run(CROSS + "objcopy", "-O", "binary", "-j", ".image", "full.elf", "full.text")
    rebuilt = header + (OUT / "full.text").read_bytes()
    if rebuilt != DISC.read_bytes():
        raise SystemExit("SCES_000.07 full rebuild differs")
    (OUT / "SCES_000.07").write_bytes(rebuilt)
    listing = verify.run(CROSS + "readelf", "-sW", "full.elf").decode()
    sizes = [int(fields[2]) for line in listing.splitlines()
             if len(fields := line.split()) >= 4 and fields[3] == "FUNC"]
    print(f"SCES_000.07: all {len(rebuilt):,} bytes match "
          f"({len(sizes)} C functions, {sum(sizes):,} bytes)")


if __name__ == "__main__":
    main()

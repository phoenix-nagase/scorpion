"""Check the Japanese buffer, clip, reset and primitive variants."""
from pathlib import Path
import re
import subprocess

OUT = Path('build/reg-jgeometry')
HERE = Path('regional/jpn/geometry')
CROSS = 'mipsel-linux-gnu-'
UNITS = ['gs_reset', 'gs_init_graph', 'gs_view_clip', 'gs_draw_offset', 'gs_sort_line',
         'gs_screen_transform', 'gs_world_transform', 'gs_sort_box', 'gs_sort_polygon',
         'gs_sort_sprite', 'gs_rotated_sprite', 'depth_cue', 'model_open', 'gs_combined_transform']


def build():
    shared = OUT/'src/shared'
    shared.mkdir(parents=True, exist_ok=True)
    objects = {}
    for unit in UNITS:
        path = shared/f'{unit}.c'
        if unit.endswith('_transform'):
            mode = '#define SCREEN\n' if unit == 'gs_screen_transform' else ''
            if unit == 'gs_combined_transform':
                mode = '#define BOTH\n'
            source = mode + (HERE/'transform.h').read_text()
        elif (HERE/path.name).exists():
            source = (HERE/path.name).read_text()
        else:
            source = (Path('src/shared')/path.name).read_text()
        if unit == 'model_open':
            # Japanese OpenTMD always opens the first object.
            source = source.replace('readTmdObject(src, index,', 'readTmdObject(src, 0,')
        if unit == 'gs_reset':
            source = source.replace('    gGsOffsetY = 0;\n    gGsOffsetX = 0;\n', '')
        if unit == 'gs_draw_offset':
            source = re.sub(r'^        gGsOffset.*?;\n', '', source, flags=re.M)
        path.write_text(source)
        objects[unit] = str(path) + '.o'
    mk = OUT/'variants.mk'
    mk.write_text(Path('Makefile').read_text().replace('$(BUILD)/%.c.o: %.c',
                                                       '$(BUILD)/%.c.o: $(BUILD)/%.c'))
    # The Japanese depth divisions use the earlier assembler's trap
    # encoding. Keep the C compiler on the R3000 target.
    with mk.open('a') as rules:
        rules.write('''
$(BUILD)/src/shared/depth_cue.c.o $(BUILD)/src/shared/gs_combined_transform.c.o: CC1FLAGS += -O2
$(BUILD)/src/shared/depth_cue.c.o: ASFLAGS := $(filter-out -march=%,$(ASFLAGS)) -march=mips2
$(BUILD)/src/shared/depth_cue.c.o: MASPSXFLAGS := --aspsx-version=2.09 --expand-div -G0
''')
    with (OUT/'compile.log').open('w') as log:
        subprocess.run(['make', '-B', '-j4', '-f', mk, f'BUILD={OUT}', 'SDATA_G=0',
                        'REGION_DEF=-DREGION_JPN -Isrc/shared', *objects.values()],
                       stdout=log, check=True)
    symbols = {}
    for obj in objects.values():
        listing = subprocess.check_output([CROSS+'readelf', '-sW', obj], text=True)
        for line in listing.splitlines():
            fields = line.split()
            if len(fields) >= 8 and fields[3] == 'FUNC' and fields[6] != 'UND':
                symbols[fields[7]] = (obj, int(fields[1], 16), int(fields[2]))
    return symbols


def verify(program, functions, symbols):
    base = Path('build/regions/jpn')/program
    script = '\n'.join(line for line in (base/'layout.ld').read_text().splitlines()
                       if not line.startswith('.unit'))
    for pins in (HERE.parent/'sdk/data.tsv', HERE/'symbols.tsv'):
        for line in pins.read_text().splitlines():
            prog, key, address = line.split()
            if prog == program:
                script = re.sub(rf'^{key} = .*;', f'{key} = 0x{address};', script, flags=re.M)
    units = {}
    for addr, size, name in functions:
        obj, offset, actual = symbols[name]
        _, start = units.setdefault(obj, (len(units), addr-offset))
        if start + offset != addr or size != actual or size <= 0:
            raise ValueError(f'{program} layout differs for {name}')
    sections = [f'.unit{i} {addr:#x} : SUBALIGN(1) {{ {obj}(.text) }}'
                for obj, (i, addr) in units.items()]
    ld = OUT/f'{program}.ld'
    elf = OUT/f'{program}.elf'
    ld.write_text(script.replace('SECTIONS {', 'SECTIONS {\n' + '\n'.join(sections)))
    subprocess.run([CROSS+'ld', '-EL', '--no-check-sections', '-T', ld, '-o', elf], check=True)
    listing = subprocess.check_output([CROSS+'readelf', '-SW', elf], text=True)
    offsets = {int(i): int(o, 16) for i, o in re.findall(
        r'\.unit(\d+)\s+PROGBITS\s+\w+\s+(\w+)', listing)}
    binary = elf.read_bytes()
    image = Path(f'disc/jpn/{program}.text').read_bytes()
    for addr, size, name in functions:
        obj, offset, _ = symbols[name]
        pos = offsets[units[obj][0]] + offset
        target = addr - 0x80023000
        if binary[pos:pos+size] != image[target:target+size]:
            raise ValueError(f'{program} byte mismatch for {name}')


def main():
    symbols = build()
    programs = {}
    manifest = (HERE/'functions.tsv').read_text()
    for line in manifest.splitlines():
        program, addr, size, name = line.split()
        programs.setdefault(program, []).append((int(addr, 16), int(size), name))
    for program, functions in programs.items():
        verify(program, functions, symbols)
    (OUT/'exact.tsv').write_text(manifest)
    print('Japanese geometry verified', len(manifest.splitlines()), 'functions')


if __name__ == '__main__':
    main()

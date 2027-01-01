"""Check Japanese GAMEVS variants after secondary.py jpn gamevs."""
from pathlib import Path
import re
import subprocess

OUT = Path('build/reg-jversus')
BASE = Path('build/regions/jpn/gamevs')
CROSS = 'mipsel-linux-gnu-'
UNITS = ['main', 'select_round', 'versus_frame', 'speed_display', 'altitude_display',
         'threat_display', 'init_speed_display', 'init_altitude_display']
PINS = dict(gRoundConfig=0x8006AB2C, ClearImage=0x800403D4, MoveImage=0x80040494,
            gGsCenter=0x8007FF98)


def variant(unit):
    code = Path(f'src/gamevs/{unit}.c').read_text()
    if unit == 'main':
        # Japan uses PAL shutdown order, retaining NTSC at startup.
        return code.replace('#ifdef REGION_EUR\n    StopCallback();',
                            '#ifdef REGION_JPN\n    StopCallback();')
    if unit == 'threat_display':
        # Japanese radar writes the horizontal position without adding
        # the previous X component from the sprite.
        start = code.index('        if (!p) {\n            b = i * 9;')
        end = code.index('        BLIP(b, 4) = a;', start) + len('        BLIP(b, 4) = a;')
        branch = """            value = gRadarPosition[0];
            temp = *(u16 *)&radius;
            a = i << 3;
            value += temp;
            temp = gAimOffsetX;
            a += i;
            a <<= 2;
            value += temp;
            value += %d;
"""
        return (code[:start] + '        if (!p) {\n' + branch % 60 +
                '        } else {\n' + branch % 164 + '        }\n' +
                '        BLIP(a, 4) = value;' + code[end:])
    if unit.endswith('_display'):
        # Both non-US displays use drawHudNumber. Japan has four slots.
        code = code.replace('REGION_EUR', 'REGION_JPN')
        code = code.replace('++i < 5', '++i < 4')
        if unit == 'altitude_display':
            code = code.replace('value + 35', 'value + 31')
    return code


def build():
    (OUT / 'src/gamevs').mkdir(parents=True, exist_ok=True)
    objects = []
    for unit in UNITS:
        path = OUT / f'src/gamevs/{unit}.c'
        path.write_text(variant(unit))
        objects.append(str(path) + '.o')
    # Neither reset nor the draw offset update writes the offset globals.
    reset = OUT / 'src/shared/gs_reset.c'
    reset.parent.mkdir(exist_ok=True)
    reset.write_text(Path('src/shared/gs_reset.c').read_text().replace(
        '    gGsOffsetY = 0;\n    gGsOffsetX = 0;\n', ''))
    objects.append(str(reset) + '.o')
    draw = OUT / 'src/shared/gs_draw_offset.c'
    draw.write_text(re.sub(r'^        gGsOffset.*?;\n', '',
                           Path('src/shared/gs_draw_offset.c').read_text(), flags=re.M))
    objects.append(str(draw) + '.o')
    for unit in ('gs_init_graph', 'gs_view_clip'):
        path = OUT / f'src/shared/{unit}.c'
        path.write_text(Path(f'src/shared/{unit}.c').read_text())
        objects.append(str(path) + '.o')
    # Preserve per-unit flags while feeding the pattern rule local variants.
    mk = OUT / 'variants.mk'
    mk.write_text(Path('Makefile').read_text().replace('$(BUILD)/%.c.o: %.c',
                                                       '$(BUILD)/%.c.o: $(BUILD)/%.c'))
    with (OUT / 'compile.log').open('w') as log:
        subprocess.run(['make', '-B', '-j4', '-f', mk, f'BUILD={OUT}',
                        'SDATA_G=0', 'REGION_DEF=-DREGION_JPN -Isrc/shared', *objects], stdout=log, check=True)


# Some Japanese library units lose code before or between matched functions.
# Anchor each contiguous group independently and keep only the named spans.
SDK = {
    'SetGraphDebug': 0x80040264, 'GetDrawEnv': 0x8004073C,
    'gpuResetDriver': 0x800422D0, 'gpuSync': 0x8004244C,
    'gpuStartTimeout': 0x80042638, 'gpuCheckTimeout': 0x8004266C,
    'gpuFillBytes': 0x80042804, 'gsInitDimensions': 0x80043708,
    'gsUpdateDrawOffset': 0x800485AC,
    'gsResetGraphics': 0x8004847C, 'gsSetViewClip': 0x80048C8C,
    'gsClearOT': 0x800484B8, 'closeSoundDriver': 0x80062768,
}


def verify():
    script = (BASE / 'layout.ld').read_text()
    script = '\n'.join(line for line in script.splitlines() if not line.startswith('.unit'))
    pins = dict(PINS, gGsClipX1=0x8007F8B6, gGsClipY1=0x8007F8E2, gGsCenterY=0x8007FF9A)
    for line in Path('regional/jpn/sdk/data.tsv').read_text().splitlines():
        prog, key, value = line.split()
        if prog == 'gamevs':
            pins[key] = int(value, 16)
    for name, address in pins.items():
        script = re.sub(rf'^{name} = .*;', f'{name} = {address:#x};', script, flags=re.M)

    objects = {}
    spans = []
    for line in (BASE/'functions.tsv').read_text().splitlines():
        address, _, name, _, obj, _ = line.split()
        if '/gamevs/' in obj and Path(obj).name.removesuffix('.c.o') in UNITS:
            start = int(address, 16)
            obj = obj.replace('build/usa', str(OUT))
        elif name in SDK:
            start = SDK[name]
            if name.startswith('gs'):
                obj = obj.replace('build/usa', str(OUT))
        else:
            continue
        symbols = subprocess.check_output([CROSS+'readelf', '-sW', obj], text=True)
        sym = next(row.split() for row in symbols.splitlines() if row.endswith(' '+name))
        offset, size = int(sym[1], 16), int(sym[2])
        unit, base = objects.setdefault(obj, (len(objects), start-offset))
        if start != base + offset or not size:
            raise ValueError(f'layout mismatch for {name}')
        spans.append((unit, offset, start, size, name))

    sections = [f'.unit{i} {a:#x} : SUBALIGN(1) {{ {obj}(.text) }}'
                for obj, (i, a) in objects.items()]
    ld = OUT / 'layout.ld'
    ld.write_text(script.replace('SECTIONS {', 'SECTIONS {\n' + '\n'.join(sections)))
    elf = OUT / 'probe.elf'
    with (OUT / 'link.log').open('w') as log:
        subprocess.run([CROSS+'ld', '-EL', '--no-check-sections', '-T', ld, '-o', elf],
                       stderr=log, check=True)
    listing = subprocess.check_output([CROSS+'readelf', '-SW', elf], text=True)
    offsets = {int(i): int(o, 16) for i, o in re.findall(
        r'\.unit(\d+)\s+PROGBITS\s+\w+\s+(\w+)', listing)}
    binary = elf.read_bytes()
    retail = Path('disc/jpn/gamevs.text').read_bytes()
    rows = []
    for unit, offset, start, size, name in spans:
        pos = offsets[unit] + offset
        target = start - 0x80023000
        if binary[pos:pos+size] != retail[target:target+size]:
            raise ValueError(f'byte mismatch for {name}')
        rows.append(f'gamevs\t{start:08X}\t{size}\t{name}\n')
    if len(rows) != len(UNITS) + len(SDK):
        raise ValueError('missing GAMEVS objects')
    (OUT/'exact.tsv').write_text(''.join(rows))
    print('GAMEVS', len(rows), 'exact functions,', sum(s[3] for s in spans), 'bytes')


if __name__ == '__main__':
    build()
    verify()

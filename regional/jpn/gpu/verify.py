"""Compare Japanese GPU library units across the secondary programs."""
from pathlib import Path
import re
import subprocess

OUT = Path('build/reg-jgpu')
CROSS = 'mipsel-linux-gnu-'
PROGRAMS = ('gamevs', 'loader', 'movie', 'game', 'stop', 'missel', 'tittle')
# Relative to GetGraphType.
UNITS = {
    'reset': -0x340,
    'reverse': -0x1A0,
    'queue': -0x60,
    'images': 0,
    'forward': 0x1D4,
    'order': 0x228,
    'put': 0x344,
    'display': 0x470,
    'driver': 0x1964,
    'inspect': None,
}


def variant(unit):
    if unit == 'inspect':
        return Path('regional/jpn/gpu/inspect.c').read_text()
    code = Path(f'src/shared/gpu_{unit}.c').read_text()
    code = re.sub(r'    if \(gGpuDebug >= 2\)(?: \{)?\n        gGpuPrintf.*?;\n(?:    \}\n)?', '', code)
    if unit == 'reset':
        code = code.replace(', -1, ', ', 0, ')
    if unit == 'images':
        code = code[:code.index('void checkImageRect')] + code[code.index('int ClearImage'):]
        code = re.sub(r'    checkImageRect.*?;\n', '', code)
    if unit == 'display':
        code = code.replace('        env->pad[0] = GetVideoMode();\n', '')
    if unit == 'driver':
        code = re.sub(r'^ +while \(!\(\*gGpuControlPort & 0x10000000\)\) \{\}\n', '', code, flags=re.M)
    if unit == 'order':
        code = code.replace('void DrawPrim', 'extern int gpuInspectPrim(char *, u32 *);\nextern char gInspectName[];\nvoid DrawPrim')
        code = code.replace('    gGpuDriver->sync(0);', '    if (gGpuDebug) gpuInspectPrim(gInspectName, packet);\n    gGpuDriver->sync(0);')
        code = code.replace('void DrawOTag', 'extern void gpuInspectTable(u32 *);\nvoid DrawOTag')
        code = code.replace('    gGpuDriver->submit', '    if (gGpuDebug) gpuInspectTable(table);\n    else gGpuDriver->submit')
    return code


def build():
    (OUT/'src/shared').mkdir(parents=True, exist_ok=True)
    objects = []
    for unit in UNITS:
        path = OUT/f'src/shared/gpu_{unit}.c'
        path.write_text(variant(unit))
        objects.append(str(path)+'.o')
    mk = OUT / 'variants.mk'
    rules = Path('Makefile').read_text()
    rules = rules.replace('O2_UNITS :=', 'O2_UNITS := shared/gpu_inspect')
    mk.write_text(rules.replace('$(BUILD)/%.c.o: %.c', '$(BUILD)/%.c.o: $(BUILD)/%.c'))
    with (OUT/'compile.log').open('w') as log:
        subprocess.run(['make', '-B', '-j4', '-f',mk,f'BUILD={OUT}',
                        'REGION_DEF=-DREGION_JPN -Isrc/shared',*objects], stdout=log, check=True)


def verify(program):
    script = Path(f'build/regions/jpn/{program}/layout.ld').read_text()
    script = '\n'.join(line for line in script.splitlines() if not line.startswith('.unit'))
    pins = {n: int(v, 16) for n, v in re.findall(r'^(\w+) = 0x(\w+);', script, re.M)}
    anchor = pins['GetGraphType']
    # DrawOTag calls the traversal directly. Debug strings, primitive
    # names and primitive lengths are separate tables addressed by it
    # and its two neighbors. Their relative positions vary by program.
    inspect = dict(loader=0x80030360, movie=0x80028A08, game=0x8005926C, gamevs=0x80042F20,
                   stop=0x8002AE6C, missel=0x8004749C, tittle=0x80039758)[program]
    strings = pins['gGraphDebugFormat'] + dict(loader=0x2dc, movie=0x1a4, game=0xd4,
                 gamevs=0x1a4, stop=0x240, missel=0x2dc, tittle=0x240)[program] - 8
    names = pins['gGpuDriver'] + (0xb08 if program in ('stop', 'tittle') else 0x48)
    script += f"""
gFillName = {strings:#x};
gOtherName = {strings+4:#x};
gFirstFormat = {strings+8:#x};
gDepthFormat = {strings+24:#x};
gDumpLabel = {strings+32:#x};
gItemFormat = {strings+44:#x};
gLastFormat = {strings+48:#x};
gSizeFormat = {strings+56:#x};
gPrimNames = {names:#x};
gPrimSizes = {names+96:#x};
DrawPrim = {anchor+0x264:#x};
gInspectName = {pins['gGraphDebugFormat']+0x2c:#x};
"""
    sections = []
    spans = []
    for i, (unit, delta) in enumerate(UNITS.items()):
        obj = OUT/f'src/shared/gpu_{unit}.c.o'
        pc = anchor+delta if delta is not None else inspect
        sections.append(f'.unit{i} {pc:#x} : SUBALIGN(1) {{ {obj}(.text) }}')
        symbols = subprocess.check_output([CROSS+'readelf', '-sW', obj], text=True)
        for row in symbols.splitlines():
            sym = row.split()
            if len(sym) >= 8 and sym[3] == 'FUNC' and sym[6] != 'UND':
                off, size, name = int(sym[1], 16), int(sym[2]), sym[7]
                spans.append((i, off, pc+off, size, name))
    ld = OUT/f'{program}.ld'
    ld.write_text(script.replace('SECTIONS {', 'SECTIONS {\n'+'\n'.join(sections)))
    elf = OUT/f'{program}.elf'
    subprocess.run([CROSS+'ld', '-EL', '--no-check-sections', '-T', ld, '-o', elf], check=True)
    listing = subprocess.check_output([CROSS+'readelf', '-SW', elf], text=True)
    offsets = {int(i): int(o, 16) for i, o in re.findall(r'\.unit(\d+)\s+PROGBITS\s+\w+\s+(\w+)', listing)}
    raw = elf.read_bytes()
    target = Path(f'disc/jpn/{program}.text').read_bytes()
    if len(spans) != 36:
        raise ValueError(f'{program} incomplete GPU coverage')
    existing = {'GetGraphType', 'GetGraphDebug', 'gpuWriteControl', 'gpuGetControl',
                'gpuSend', 'gpuDrawList', 'gpuReadRegister', 'gpuSubmit'}
    if program == 'gamevs':
        existing.update({'SetGraphDebug', 'GetDrawEnv', 'gpuResetDriver', 'gpuSync',
                         'gpuStartTimeout', 'gpuCheckTimeout', 'gpuFillBytes'})
    for unit, off, pc, size, name in spans:
        pos = offsets[unit]+off
        loc = pc-0x80023000
        a, b = raw[pos:pos+size], target[loc:loc+size]
        if size <= 0 or len(a) != size or a != b:
            raise ValueError(f'{program} byte mismatch at {pc:08X} in {name}')
        if name not in existing:
            yield f'{program}\t{pc:08X}\t{size}\t{name}\n'


if __name__ == '__main__':
    build()
    rows = [row for p in PROGRAMS for row in verify(p)]
    (OUT/'exact.tsv').write_text(''.join(rows))
    print(f'Japanese GPU verified 36 functions in each program, {len(rows)} supplemental rows')

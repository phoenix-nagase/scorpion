"""Check Japanese card and menu functions independently at their linked addresses."""
from pathlib import Path
import re
import subprocess
import sys

import variants

OUT = Path('build/reg-jstorage')
GCC = Path('tools/toolchain/gcc-2.6.3-psx')
CROSS = 'mipsel-linux-gnu-'
ORDERED = ['-fno-schedule-insns', '-fno-schedule-insns2']
OPTIONS = {
    'card_files': ORDERED,
    'card_save': ORDERED + ['-fno-strength-reduce', '-fno-cse-follow-jumps', '-fno-cse-skip-blocks'],
    'menu_tim': [],
    'menu_playlist': [],
}
FUNCTIONS = {
    'card_files': ('formatMenuCard', 'eraseMenuCard', 'readMenuCardFile', 'writeMenuCardFile',
                   'beginMenuCardRead', 'beginMenuCardWrite'),
    'card_save': ('createMenuSave', 'cardRead', 'cardWrite'),
    'menu_tim': ('uploadMenuBlock',),
    'menu_playlist': ('initMenuCdMix', 'seekMenuTrack', 'setMenuCdMode', 'startMenuTrack', 'fadeMenuTrack'),
}


def build(unit):
    path = OUT / unit
    src = path.with_suffix('.c')
    src.write_text(variants.variant(unit))
    run = subprocess.check_output
    run([GCC/'cpp', '-lang-c', '-undef', '-D__GNUC__=2', '-D__GNUC_MINOR__=6',
         '-Iinclude', '-DREGION_JPN', src, path.with_suffix('.i')])
    run([GCC/'cc1', '-quiet', '-O2', *OPTIONS[unit], '-G0', path.with_suffix('.i'),
         '-o', path.with_suffix('.s')])
    source = variants.schedule(unit, path.with_suffix('.s').read_text())
    code = run([sys.executable, 'scripts/epilogue.py'], input=source.encode())
    asm = run([sys.executable, 'tools/maspsx/maspsx.py', '--aspsx-version=2.21', '--expand-div',
               '--use-comm-section', '--max-comm-alignment=4', '-G0'], input=code)
    obj = path.with_suffix('.o')
    run([CROSS+'as', '-EL', '-march=r3000', '-mabi=32', '-I.', '-Iinclude',
         '-no-pad-sections', '-O0', '-G0', '-o', obj], input=asm)
    listing = run([CROSS+'nm', '-S', obj], text=True)
    spans = {n: (int(a, 16), int(s, 16)) for a, s, n in
             re.findall(r'^(\w+) (\w+) T (\w+)$', listing, re.M)}
    return obj, spans


def verify(program, objects):
    image = Path(f'disc/jpn/{program}.text').read_bytes()
    layout = Path(f'build/regions/jpn/{program}/layout.ld').read_text()
    pins = dict(re.findall(r'^(\w+) = 0x(\w+);', layout, re.M))
    for line in Path('regional/jpn/menus/symbols.tsv').read_text().splitlines():
        prog, key, addr = line.split()
        if prog == program:
            pins[key] = addr
    if program != 'stop':
        pins['gTransferPath'] = pins['gSaveCardPath']
    for unit, names in FUNCTIONS.items():
        if (unit.startswith('menu_') and program == 'missel') or (unit.startswith('card_') and program == 'stop'):
            continue
        obj, spans = objects[unit]
        for name in names:
            off, size = spans[name]
            pc = int(pins[name], 16)
            script = [f'SECTIONS {{ .text 0x{pc-off:X} : SUBALIGN(4) {{ *(.text) }}',
                      '.rodata : { *(.rodata) } /DISCARD/ : { *(*) } }']
            script.extend(f'{key} = 0x{value};' for key, value in pins.items())
            ld, elf, code = [OUT / f'{program}-{name}.{ext}' for ext in ('ld', 'elf', 'bin')]
            ld.write_text('\n'.join(script) + '\n')
            subprocess.run([CROSS+'ld', '-EL', '-T', ld, obj, '-o', elf], check=True)
            subprocess.run([CROSS+'objcopy', '-O', 'binary', '-j', '.text', elf, code], check=True)
            start = pc - 0x80023000
            got = code.read_bytes()[off:off+size]
            if start < 0 or not size or len(got) != size or got != image[start:start+size]:
                raise ValueError(f'{program}/{name} mismatch at {pc:#x}')
            yield f'{program}\t{pc:08X}\t{size}\t{name}\n'


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    objects = {unit: build(unit) for unit in FUNCTIONS}
    rows = [r for p in ('missel', 'tittle', 'stop') for r in verify(p, objects)]
    (OUT/'exact.tsv').write_text(''.join(rows))
    print(f'Japanese storage and menus verified {len(rows)} additional functions')

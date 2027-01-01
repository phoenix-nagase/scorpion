"""Build and independently place Japanese MISSEL functions."""
from functools import cache
from pathlib import Path
import re
import subprocess
import sys

import schedule

OUT = Path('build/reg-jselection')
HERE = Path('regional/jpn/selection')
GCC = Path('tools/toolchain/gcc-2.6.3-psx')
CROSS = 'mipsel-linux-gnu-'
FLAGS = {
    'plain': ['-O1'],
    'delayed': ['-O1', '-fdelayed-branch'],
    'early': ['-O1', '-fschedule-insns', '-fdelayed-branch'],
    'late': ['-O1', '-fschedule-insns2', '-fdelayed-branch'],
    'both': ['-O1', '-fschedule-insns', '-fschedule-insns2', '-fdelayed-branch'],
    'default': ['-O2'],
    'ordered': ['-O2', '-fno-schedule-insns', '-fno-schedule-insns2'],
    'before': ['-O2', '-fno-schedule-insns2'],
}


def run(*args, data=None):
    return subprocess.check_output(args, input=data)


@cache
def compile_unit(unit, profile):
    obj = OUT / profile / (unit + '.o')
    obj.parent.mkdir(exist_ok=True, parents=True)
    pp, asm = obj.with_suffix('.i'), obj.with_suffix('.s')
    run(GCC/'cpp', '-lang-c', '-undef', '-D__GNUC__=2', '-D__GNUC_MINOR__=6',
        '-Iinclude', '-DREGION_JPN', Path('src/missel', unit + '.c'), pp)
    run(GCC/'cc1', '-quiet', *FLAGS[profile.removesuffix('-return')], '-G0', pp, '-o', asm)
    text = asm.read_bytes()
    if profile.endswith('-return'):
        text = run(sys.executable, 'scripts/epilogue.py', data=text)
    text = schedule.prepare(unit, text.decode()).encode()
    source = run(sys.executable, 'tools/maspsx/maspsx.py', '--aspsx-version=2.21',
                 '--use-comm-section', '--max-comm-alignment=4', '-G0', data=text)
    run(CROSS+'as', '-EL', '-march=r3000', '-mabi=32', '-I.', '-Iinclude', '-no-pad-sections',
        '-O0', '-G0', '-o', obj, data=source)
    listing = run(CROSS+'nm', '-S', obj).decode()
    return obj, {name: (int(a, 16), int(n, 16)) for a, n, name in
                 re.findall(r'^(\w+) (\w+) [Tt] (\w+)$', listing, re.M)}


def main():
    image = Path('disc/jpn/missel.text').read_bytes()
    layout = Path('build/regions/jpn/missel/layout.ld').read_text()
    pins = dict(re.findall(r'^(\w+) = 0x(\w+);', layout, re.M))
    for line in Path('regional/jpn/menus/symbols.tsv').read_text().splitlines():
        program, name, address = line.split()
        if program == 'missel':
            pins[name] = address
    pins.update(line.split() for line in (HERE/'symbols.tsv').read_text().splitlines())
    symbols = ''.join(f'{name} = 0x{addr};\n' for name, addr in pins.items())
    rows = []
    for line in (HERE/'functions.tsv').read_text().splitlines():
        addr, name, size, profile, unit = line.split()
        obj, functions = compile_unit(unit, profile)
        off, length = functions[name]
        pc = int(addr, 16)
        ro = '0x80023060' if unit == 'text' else ''
        ld, elf, code = [OUT / (name + ext) for ext in ('.ld', '.elf', '.bin')]
        ld.write_text(f'SECTIONS {{ .text {pc-off:#x} : SUBALIGN(4) {{ *(.text) }}\n'
                      f'.rodata {ro} : {{ *(.rodata) }} /DISCARD/ : {{ *(*) }} }}\n' + symbols)
        run(CROSS+'ld', '-EL', '-T', ld, obj, '-o', elf)
        run(CROSS+'objcopy', '-O', 'binary', '-j', '.text', elf, code)
        pos = pc - 0x80023000
        actual = code.read_bytes()[off:off+length]
        if length != int(size) or len(actual) != length or actual != image[pos:pos+length]:
            raise ValueError(f'MISSEL mismatch in {name} at {pc:#x}')
        rows.append(f'missel\t{addr}\t{length}\t{name}\n')
    (OUT/'exact.tsv').write_text(''.join(rows))
    print(f'Japanese MISSEL verified {len(rows)} additional functions')


if __name__ == '__main__':
    main()

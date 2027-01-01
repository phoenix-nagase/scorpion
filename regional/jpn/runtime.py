"""Check reviewed US assembly against the Japanese secondary programs."""
from pathlib import Path
import csv
import struct
import subprocess

# GP setup at the entry point and the jump destination that follows it.
START = {
    'loader': (0x8005F540, 0x8002429C),
    'movie': (0x8004C0EC, 0x800238CC),
    'game': (0x8008B228, 0x80024734),
    'gamevs': (0x80071F6C, 0x80024980),
    'stop': (0x80080E1C, 0x800250F8),
    'missel': (0x8008A250, 0x80026018),
    'tittle': (0x8011CDF0, 0x800253F4),
}


def check(program, out):
    image = Path(f'disc/jpn/{program}.exe').read_bytes()
    entry, _, load = struct.unpack_from('<III', image, 16)
    target = image[2048:]
    gp, main = START[program]
    obj = out/f'{program}.o'
    startup = out/f'{program}.bin'
    subprocess.run(['mipsel-linux-gnu-as', '-EL', '-march=r3000', '-no-pad-sections',
                    '-o', obj, '-'], text=True, check=True, input=f"""
.set noreorder
.text
    lui $gp, %hi({gp})
    addiu $gp, $gp, %lo({gp})
    j {main}
    nop
""")
    subprocess.run(['mipsel-linux-gnu-objcopy', '-O', 'binary', '-j', '.text', obj, startup],
                   check=True)
    if startup.read_bytes() != target[entry-load:entry-load+16]:
        raise ValueError(f'{program} startup differs')
    yield entry, 16, '_start'

    reference = Path(f'build/usa/{program}.text').read_bytes()
    base = int.from_bytes(Path(f'build/usa/{program}.exe').read_bytes()[24:28], 'little')
    mapped = {}
    for line in Path(f'build/regions/jpn/{program}/functions.tsv').read_text().splitlines():
        addr, _, name, status, *_ = line.split()
        if status == 'asm':
            mapped[name] = int(addr, 16)
    with Path(f'config/usa/hasm.{program}.tsv').open() as f:
        for row in csv.DictReader(f, delimiter='\t'):
            name = row['name']
            if name == '_start':
                continue
            pos = int(row['address'], 16) - base
            size = int(row['size'])
            code = reference[pos:pos+size]
            offset = mapped[name] - load
            if target[offset:offset+size] != code:
                # A moved wrapper must have one unambiguous destination.
                if target.count(code) != 1:
                    continue
                offset = target.index(code)
            if offset % 4 == 0 and len(code) == size:
                yield load + offset, size, name

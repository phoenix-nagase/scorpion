"""Build European X executables with the US object order and PAL variants."""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'regional'))
import psxexe

import project
from secondary import placements
OUT = Path('build/eur')
US = Path('build/usa')
CROSS = 'mipsel-linux-gnu-'
LOAD = 0x80023000
# Text start and end, startup, BSS start and length.
PROGRAMS = {
    'loader': (0x80024028, 0x80044E48, 0x80024030, 0x8005F36C, 0xFF0C),
    'movie': (0x80023964, 0x80039050, 0x800245AC, 0x8004D1AC, 0x67FCC),
    'game': (0x80024998, 0x80080FBC, 0x80056454, 0x8008CF60, 0x6D11C),
    'gamevs': (0x800243F4, 0x8006A39C, 0x8003F834, 0x800728B4, 0x748F4),
    'stop': (0x80023EE8, 0x80044158, 0x8002731C, 0, 0),
    'missel': (0x80025BF4, 0x8006DF44, 0x80025BFC, 0x80089EB0, 0x43690),
    'tittle': (0x800241CC, 0x80053DD0, 0x80035804, 0x80122ED0, 0x23328),
}


def compile_variants():
    OUT.mkdir(exist_ok=True, parents=True)
    files = [p for p in Path('src').rglob('*.c') if 'REGION_EUR' in p.read_text()]
    files.extend(Path('src/game') / (name + '.c') for name in
                 ['frame_present', 'pause_frame', 'mission_transition'])
    objects = {str(US / p)+'.o': str(OUT / p)+'.o' for p in sorted(files)}
    with (OUT / 'compile.log').open('w') as log:
        subprocess.run(['make', '-B', '-j6', f'BUILD={OUT}', 'REGION_DEF=-DREGION_EUR',
                        *objects.values()], stdout=log, check=True)
    return objects


def link(prog, variants):
    start, end, entry, bss, size = PROGRAMS[prog]
    # PAL retains the order of every US code unit. Data following the
    # code moves by the net change in code size, including GP and BSS.
    old_end = project.load().program(prog).text[1]
    delta = end - old_end

    def relocate(addr):
        return addr + delta if old_end <= addr < 0x80200000 else addr
    order = re.findall(r'^ \.text +(0x8\w+) +(0x\w+) (build/usa/\S+)', (US/f'{prog}.map').read_text(), re.M)
    objects = [p for a,n,p in order if int(n,16)]
    names = subprocess.check_output([CROSS+'nm','-g','--defined-only',US/f'{prog}.elf'],text=True)
    script = ['SECTIONS {', f'.text {start:#x} : SUBALIGN(4) {{']
    script.extend(f'  {obj}(.text)' for obj in objects)
    script.append('}')
    recovered = []
    for i, (kind, addr, length, obj) in enumerate(placements(prog)):
        if prog == 'stop' and kind == 'data' and addr in (0x80085444, 0x80085698):
            recovered.append((i, relocate(addr)-LOAD, length))
        if kind != 'text':
            script.append(f'.unit{i} {relocate(addr):#x} : SUBALIGN(1) {{ {obj}(.{kind}) }}')
    script.extend(['/DISCARD/ : { *(*) }', '}'])
    for row in names.splitlines():
        value, _, name = row.split()
        addr = int(value, 16)
        if start <= addr < old_end or not re.fullmatch(r'[a-zA-Z_]\w*', name):
            continue
        script.append(f'{name} = {relocate(addr):#x};')
    data = '\n'.join(script)+'\n'
    for src, dest in variants.items():
        data = data.replace(src, dest)
    ld = OUT/f'{prog}.ld'
    ld.write_text(data)
    elf = OUT/f'{prog}.elf'
    text = OUT/f'{prog}.text'
    with (OUT/f'{prog}.log').open('w') as log:
        subprocess.run([CROSS+'ld', '-EL', '--no-check-sections','-T',ld,'-Map',OUT/f'{prog}.map',
                        '-o',elf], stderr=log, check=True)
    subprocess.run([CROSS+'objcopy','-O','binary','-j','.text',elf,text],check=True)
    compiled = text.read_bytes()
    original = Path('disc/eur',prog+'.text').read_bytes()
    target = original[start-LOAD:end-LOAD]
    differences = [i for i in range(0,max(len(compiled),len(target)),4) if compiled[i:i+4]!=target[i:i+4]]
    if differences:
        raise SystemExit(f'{prog}: {len(differences)} differing words from {start+differences[0]:#x}')
    payload = bytearray(original[:start-LOAD]+compiled+original[end-LOAD:])
    if prog == 'stop' and sum(n for _,_,n in recovered) != 240:
        raise SystemExit('missing STOP tables')
    for index, offset, length in recovered:
        path = OUT / f'{prog}.{index}.bin'
        subprocess.run([CROSS+'objcopy','-O','binary','-j',f'.unit{index}',elf,path], check=True)
        table = path.read_bytes()
        if len(table) != length:
            raise SystemExit(f'{prog}: unexpected table size')
        payload[offset:offset+length] = table
    header = psxexe.build(dict(text_addr=LOAD, text_size=len(payload), pc=entry,
                               bss_addr=bss, bss_size=size, sp_addr=0x801FFFF0),
                          psxexe.REGION_STRINGS['SCES'])
    output = OUT/'X'/f'{prog.upper()}.EXE'
    output.parent.mkdir(exist_ok=True)
    output.write_bytes(header + payload)
    if output.read_bytes() != (Path('disc/eur/X')/output.name).read_bytes():
        raise SystemExit(f'{prog}: header or payload mismatch')
    print(prog, len(compiled), 'text bytes, complete executable matches')
    return True


if __name__ == '__main__':
    variants = compile_variants()
    for prog in PROGRAMS:
        link(prog, variants)

"""Build and compare the Japanese SDK timer, register and voice routines."""
from pathlib import Path
import re
import subprocess

OUT = Path('build/reg-jsound')
SRC = Path('regional/jpn/sound')
CROSS = 'mipsel-linux-gnu-'
# BIOS selectors B0:09, B0:0C, B0:0D and B0:08 respectively. Some programs
# already link one or more of these wrappers with the card code.
EVENTS = {
    'loader': (0x80039A40, 0x80039A50, 0x80039A60, 0x80039A70),
    'movie': (0x8002D94C, 0x8002D95C, 0x8002D96C, 0x8002D97C),
    'game': (0x800780AC, 0x800780BC, 0x800780CC, 0x800780DC),
    'gamevs': (0x80062788, 0x80062798, 0x800627A8, 0x800627B8),
    'stop': (0x8003812C, 0x80027100, 0x8003813C, 0x800272B0),
    'missel': (0x80042A58, 0x80042AB8, 0x80062734, 0x80042CA8),
    'tittle': (0x8003587C, 0x800358DC, 0x8004A650, 0x80035ACC),
}
# Correct shifted small-data/BSS estimates using complete address pairs
# in the tick mode and register initialization functions.
DATA = {
    'loader': dict(gSoundTickLocked=0x80067920, gSequenceCallbacks=0x80067924,
                   gSoundTickMode=0x800703D4, gSequenceBusy=0x80068250),
    'stop': dict(gSoundTickLocked=0x80088EE8, gSequenceCallbacks=0x80088EEC,
                 gSequenceBusy=0x800897F0),
}


def build():
    OUT.mkdir(exist_ok=True)
    objects = {p.stem: OUT / p.with_suffix('.c.o') for p in sorted(SRC.glob('*.c'))}
    # Preserve the US assembler settings for division traps.
    extra = f"""
{objects['sound_start']}: MASPSXFLAGS := --aspsx-version=2.09 --expand-div -G0
{objects['sound_start']}: ASFLAGS := $(filter-out -march=%,$(ASFLAGS)) -march=mips2
"""
    with (OUT/'compile.log').open('w') as log:
        subprocess.run(['make', '-B', '-f', 'Makefile', '-f', '-', f'BUILD={OUT}',
                        'REGION_DEF=-DREGION_JPN', 'CC1FLAGS=-quiet -O2 -G0', *objects.values()],
                       input=extra, text=True, stdout=log, check=True)
    return objects


def verify(program, objects, externs):
    layout = Path(f'build/regions/jpn/{program}/layout.ld').read_text()
    symbols = {k: int(v, 16) for k, v in re.findall(r'^(\w+) = 0x(\w+);', layout, re.M)}
    symbols.update(DATA.get(program, {}))
    symbols['gSoundEvent'] = symbols['gSoundTickCounter'] - 8
    symbols['gPreviousTickHandler'] = symbols['gSoundTickCounter'] + 8
    symbols.update(zip(('closeTimerEvent', 'enableTimerEvent', 'disableTimerEvent',
                        'openTimerEvent'), EVENTS[program]))
    start = symbols['initSoundRegisters']
    units = {
        'sound_registers': (start, [('initSoundRegisters', 316)]),
        'sound_tick_mode': (start + 0x324, [('setSoundTickMode', 192)]),
        'sound_start': (start + 0x3E4, [('initializeSound', 780)]),
        'sound_tick': (start + 0x730, [('stopSoundTick', 236), ('closeSoundDriver', 32)]),
        'voice_choose': (symbols['chooseVoice'], [('chooseVoice', 584)]),
    }
    script = ['SECTIONS {']
    for unit, (addr, _) in units.items():
        script.append(f'.{unit} {addr:#x} : SUBALIGN(1) {{ {objects[unit]}(.text) }}')
    script.extend(['/DISCARD/ : { *(*) }', '}'])
    script.extend(f'{name} = {symbols[name]:#x};' for name in sorted(externs))
    ld, elf = OUT/f'{program}.ld', OUT/f'{program}.elf'
    ld.write_text('\n'.join(script) + '\n')
    subprocess.run([CROSS+'ld', '-EL', '-T', ld, '-o', elf], check=True)
    headers = subprocess.check_output([CROSS+'readelf', '-SW', elf], text=True)
    listing = subprocess.check_output([CROSS+'nm', '-S', elf], text=True)
    spans = {name: (int(a, 16), int(n, 16)) for a, n, name in
             re.findall(r'^(\w+) (\w+) T (\w+)$', listing, re.M)}
    code = elf.read_bytes()
    image = Path(f'disc/jpn/{program}.text').read_bytes()
    for unit, (addr, functions) in units.items():
        pattern = rf'\.{unit}\s+PROGBITS\s+(\w+)\s+(\w+)\s+(\w+)'
        pc, offset, length = [int(x, 16) for x in re.search(pattern, headers).groups()]
        if pc != addr or length != sum(size for _, size in functions):
            raise ValueError(f'{program} {unit} layout mismatch')
        for name, size in functions:
            if spans[name] != (pc, size):
                raise ValueError(f'{program} {name} address or size differs')
            i = pc - 0x80023000
            if image[i:i+size] != code[offset:offset+size]:
                raise ValueError(f'{program} {name} differs at {pc:08X}')
            # The GAMEVS check already reports this routine.
            if (program, name) != ('gamevs', 'closeSoundDriver'):
                yield f'{program}\t{pc:08X}\t{size}\t{name}\n'
            pc += size
            offset += size


if __name__ == '__main__':
    objects = build()
    listing = subprocess.check_output([CROSS+'nm', '-u', *objects.values()], text=True)
    externs = set(re.findall(r' U (\w+)$', listing, re.M))
    rows = [row for program in EVENTS for row in verify(program, objects, externs)]
    (OUT/'exact.tsv').write_text(''.join(rows))
    print(f'Japanese sound SDK verified {len(rows)} additional functions')

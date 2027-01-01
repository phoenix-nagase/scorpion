"""Verify complete Japanese GAME variants against the extracted load image."""
from pathlib import Path
import re
import subprocess

OUT = Path('build/reg-jflight')
BASE = Path('build/reg-native/jpn/game')
UNITS = {
    'main': (0x80024734, 296),
    'restoreMissionConfig': (0x8002485C, 524),
    'saveMissionConfig': (0x80024A68, 380),
    'applyMissionBonuses': (0x80024BE4, 324),
    'awardCampaignUnlocks': (0x80024D28, 272),
    'runMission': (0x80024E38, 1044),
    'drawPauseFrame': (0x800255B8, 888),
    'runEndingLoop': (0x800260D8, 236),
    'runAltEnding': (0x80026380, 276),
    'drawHorizon': (0x8002C5F8, 2408),
    'updateEngineSound': (0x8002E1A8, 1072),
    'initFlightHud': (0x800519B4, 428),
    'initSpeedTape': (0x800529F4, 640),
    'initAltitudeTape': (0x80052C74, 612),
}
DATA = dict(D_80093ED8=0x800932F8, gFlightLabel=0x80023000,
            gCaptionOffLabel=0x80023010, gCaptionOnLabel=0x8002301C)


def main():
    OUT.mkdir(exist_ok=True)
    layout = (BASE/'layout.ld').read_text()
    objects = {}
    for line in (BASE/'functions.tsv').read_text().splitlines():
        _, _, name, _, path, _ = line.split()
        if name not in UNITS:
            continue
        dest = OUT / Path(path).relative_to('build/usa')
        pattern = r'^(\.unit\d+) 0x\w+( .*? ' + re.escape(path) + r'\(\.text\))'
        unit, tail = re.findall(pattern, layout, re.M)[0]
        objects[name] = (unit, dest)
        layout = re.sub(pattern, f'{unit} {UNITS[name][0]:#x}{tail}', layout, flags=re.M)
        layout = layout.replace(path, str(dest))
    pins = {name: addr for name, (addr, _) in UNITS.items()}
    layout += ''.join(f'{k} = {v:#x};\n' for k, v in {**pins, **DATA}.items())
    script = OUT/'link.ld'
    script.write_text(layout)
    subprocess.run(['make', '-B', '-j6', f'BUILD={OUT}', 'REGION_DEF=-DREGION_JPN',
                    *(dest for _, dest in objects.values())], stdout=subprocess.DEVNULL, check=True)
    elf = OUT/'flight.elf'
    subprocess.run(['mipsel-linux-gnu-ld', '-EL', '--no-check-sections', '-T', script,
                    '-o', elf], check=True)
    sections = subprocess.check_output(['mipsel-linux-gnu-readelf', '-SW', elf], text=True)
    raw = elf.read_bytes()
    image = Path('disc/jpn/game.text').read_bytes()
    rows = []
    for name, (address, size) in UNITS.items():
        unit, _ = objects[name]
        pattern = re.escape(unit) + r'\s+PROGBITS\s+(\w+)\s+(\w+)\s+(\w+)'
        a, off, n = (int(x, 16) for x in re.search(pattern, sections).groups())
        pos = address - 0x80023000
        if (a, n) != (address, size) or raw[off:off+n] != image[pos:pos+n]:
            raise ValueError(f'Japanese GAME mismatch in {name}')
        rows.append(f'game\t{a:08X}\t{n}\t{name}\n')
    (OUT/'exact.tsv').write_text(''.join(rows))
    print(f'Japanese GAME verified {len(rows)} variants')


if __name__ == '__main__':
    main()

"""Summarize disjoint Japanese matches, US candidates and Japanese image gaps."""
from pathlib import Path

import runtime

PROGRAMS = ('loader', 'movie', 'game', 'gamevs', 'stop', 'missel', 'tittle')
OUT = Path('build/reg-jpn')


def collect():
    matched = {p: set() for p in PROGRAMS}
    references = {p: {} for p in PROGRAMS}
    for p in PROGRAMS:
        for root in ('regions', 'reg-native') if p in ('game', 'stop') else ('regions',):
            path = Path('build') / root / 'jpn' / p / 'functions.tsv'
            for line in path.read_text().splitlines():
                addr, size, name, status, obj, us = line.split()
                if status == 'exact':
                    matched[p].add((int(addr, 16), int(size), name))
                if root == 'regions':
                    references[p][name] = (us, status, obj)
    for group in ('sdk', 'menus', 'playback', 'versus', 'flight', 'gpu', 'sound', 'geometry',
                  'selection', 'title', 'storage'):
        path = Path(f'build/reg-j{group}/exact.tsv')
        for line in path.read_text().splitlines():
            p, addr, size, name = line.split()
            if name == 'DrawSyncCallback':
                # The setters have identical code. The Japanese driver uses
                # the stored address as its completion callback.
                matched[p].discard((int(addr, 16), int(size), 'SetVideoMode'))
                us, _, obj = references[p]['SetVideoMode']
                references[p]['SetVideoMode'] = us, 'alias', obj
            matched[p].add((int(addr, 16), int(size), name))
    return matched, references


def main():
    matched, references = collect()
    OUT.mkdir(exist_ok=True)
    exact, parked, gaps = [], [], []
    for p in PROGRAMS:
        assembly = set(runtime.check(p, OUT))
        matched[p].update(assembly)
        image = Path(f'disc/jpn/{p}.exe').read_bytes()
        cursor = int.from_bytes(image[24:28], 'little')
        end = cursor + len(image) - 2048
        names = set()
        total = 0
        for addr, size, name in sorted(matched[p]):
            if addr < cursor or size <= 0 or addr + size > end or name in names:
                raise ValueError(f'Invalid or duplicate {p} span {addr:08X} {size} {name}')
            if addr > cursor:
                gaps.append(f'{p}\t{cursor:08X}\t{addr:08X}\n')
            kind = 'asm' if (addr, size, name) in assembly else 'code'
            exact.append(f'{p}\t{addr:08X}\t{size}\t{name}\t{kind}\n')
            cursor = addr + size
            names.add(name)
            total += size
        if cursor < end:
            gaps.append(f'{p}\t{cursor:08X}\t{end:08X}\n')
        remaining = references[p].keys() - names
        for name in sorted(remaining, key=references[p].get):
            us, status, obj = references[p][name]
            parked.append(f'{p}\t{us}\t{name}\t{status}\t{obj}\n')
        print(f'{p:8} {len(names):4} matches {total:7,} bytes {len(remaining):4} open US references')
    for filename, rows in [('exact', exact), ('parked', parked), ('uncovered', gaps)]:
        (OUT/f'{filename}.tsv').write_text(''.join(rows))
    print(f'{len(exact)} matches, {len(parked)} open US references, {len(gaps)} gaps')


if __name__ == '__main__':
    main()

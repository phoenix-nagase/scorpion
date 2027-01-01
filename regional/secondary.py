"""Relink US C objects at candidate regional addresses and compare whole functions."""
import argparse
from collections import Counter
from bisect import bisect_right
from functools import cache
from pathlib import Path
import re
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from regionmap import Mapping, regions, CROSS, call_targets, function_offsets

BASE = Path('build/usa')
PROGRAMS = regions.PROGRAMS[1:]


def placements(prog):
    # The US link map identifies the input section owning each function.
    pattern = r'^ \.(text|rodata|data|sdata|bss|sbss)\s+(0x8\w+)\s+(0x\w+) (build/usa/src/\S+\.c\.o)$'
    for kind, addr, size, path in re.findall(pattern, (BASE / f'{prog}.map').read_text(), re.M):
        if int(size, 16):
            yield kind, int(addr, 16), int(size, 16), path


def resolver(mp, pins, small=None):
    calls, conflicts = call_targets(mp.calls)
    anchors = {mp.ustarts[i]: mp.other.pieces[j][0] for i, (j, k) in mp.code.items()}
    keys = sorted(anchors)

    @cache
    def resolve(a):
        if a in pins:
            return pins[a]
        if not mp.usa.load <= a < 0x80200000:
            return a
        b = mp.addr(a)[0]
        if a in calls and (b is None or mp.calls[a][calls[a]] >= 1000):
            b = calls[a]
        if b is None and mp.in_code(a):
            near = keys[max(0, bisect_right(keys, a) - 1)]
            b = a + anchors[near] - near
        if (small is None or a in small) and abs(a - mp.usa.gp) < 0x8000 and (b is None or abs(b - mp.other.gp) >= 0x8000):
            b = a + mp.other.gp - mp.usa.gp
        return b if b is not None else a
    return resolve, conflicts


def prepare(region, prog, start=None, end=None):
    build = regions.Build(region, prog)
    if start is not None:
        build.code_start = start
        build.code_end = end
        first = (start - build.load) // 4
        last = (end - build.load) // 4
        build.pieces = [(build.load + 4*a, 4*(b-a)) for a,b in regions.split(build.words, first, last)]
    return build


def run(region, prog, launcher=False, wide=False):
    out = Path('build/reg-native' if wide else 'build/regions') / region / prog
    out.mkdir(exist_ok=True, parents=True)
    source = prepare('usa', prog, *regions.P.program(prog).text)
    if launcher:
        out = out.parent / 'launcher' / prog
        out.mkdir(exist_ok=True, parents=True)
        other = prepare('eur','main',0x800249ac,0x8002af3c)
    else:
        other = prepare(region, prog)
        if prog == 'stop':
            source.end = 0x800970cc
            other.end = {'eur':0x800970f0,'jpn':0x8008c010}[region]
    mp = Mapping.from_builds(source, other)
    target = mp.other
    listing = subprocess.check_output([CROSS+'nm','-g','--defined-only', BASE/f'{prog}.elf'], text=True)
    objects = list(placements(prog))
    pins = {}
    if region == 'jpn':
        names = {name: int(value, 16) for value, _, name in
                 (line.split() for line in listing.splitlines())}
        # The Japanese wait routine calls the shared printf vector.
        # The GPU verifier independently checks LoadImage within gpu_images.
        pins[names['biosVSyncPrintf']] = mp.addr(names['bootPrintf'])[0]
        gpu = mp.addr(names['GetGraphType'])[0]
        for name, offset in [('SetDispMask', 0x38), ('DrawSync', 0x78), ('LoadImage', 0xF8)]:
            pins[names[name]] = gpu + offset
        if prog == 'game':
            # Both ending loops call this entry between the two loops.
            pins[names['drawEndingText']] = 0x800261C4
    # InitGeom has no address fields. In LOADER, aligned calls also
    # suggest ResetGraph at this address. Require the complete US body.
    if (region, prog) == ('jpn', 'loader'):
        start, size = next((a, n) for kind, a, n, obj in objects
                           if kind == 'text' and obj.endswith('/gte_init.c.o'))
        offset = start - source.load
        pos, = function_offsets(target.image, source.image[offset:offset+size], {})
        pins[start] = target.load + pos
    small = None
    if wide:
        # Preserve distant Japanese globals unless an actual GP load needs them.
        paths = sorted({path for *_, path in objects})
        relocs = subprocess.check_output([CROSS+'objdump', '-r', *paths], text=True)
        names = set(re.findall(r'R_MIPS_GPREL16\s+(\w+)', relocs))
        small = {int(a, 16) for a, _, n in (row.split() for row in listing.splitlines()) if n in names}
    resolve, conflicts = resolver(mp, pins, small)
    with (out/'conflicts.tsv').open('w') as report:
        for source_pc, targets in sorted(conflicts.items()):
            for dest, weight in sorted(targets.items()):
                print(f'{source_pc:08X}\t{dest:08X}\t{weight}', file=report)
    script = [f'_gp = 0x{target.gp:X};', 'SECTIONS {']
    text = {}
    for i, (kind, start, length, path) in enumerate(objects):
        addr = resolve(start)
        script.append(f'.unit{i} 0x{addr:X} : SUBALIGN(1) {{ {path}(.{kind}) }}')
        if kind == 'text':
            text[start] = (i, addr)
    script += ['/DISCARD/ : { *(*) }', '}']
    for line in listing.splitlines():
        value, kind, name = line.split()
        if name == '_gp' or not re.fullmatch(r'[a-zA-Z_]\w*', name):
            continue
        a = int(value, 16)
        b = resolve(a)
        script.append(f'{name} = 0x{b:X};')
    ld = out / 'layout.ld'
    ld.write_text('\n'.join(script)+'\n')
    elf = out / 'probe.elf'
    with (out/'link.log').open('w') as log:
        subprocess.run([CROSS+'ld','-EL','--no-check-sections','-T',ld,'-o',elf],stderr=log,check=True)
    sections = subprocess.check_output([CROSS+'readelf', '-SW', elf], text=True)
    offsets = {int(i): (int(a,16), int(o,16), int(n,16)) for i,a,o,n in
               re.findall(r'\.unit(\d+)\s+PROGBITS\s+(\w+)\s+(\w+)\s+(\w+)', sections)}
    raw = elf.read_bytes()
    counts = Counter()
    starts = sorted(text)
    end = 0
    lines = []
    for a,(n,name) in sorted(regions.usa_functions(prog).items()):
        u = starts[bisect_right(starts,a)-1]
        i,addr = text[u]
        b = addr+a-u
        o = b-target.load
        section,offset,length = offsets[i]
        if section != addr or length != objects[i][2]:
            raise ValueError(f'{prog}: section mismatch for {objects[i][3]}')
        pos = offset+a-u
        if not u <= a or a+n > u+objects[i][2]:
            status = 'asm'
        elif launcher and not (0x800249ac <= b and b+n <= 0x8002af3c):
            continue
        elif b < target.load or o+n > len(target.image) or b%4:
            status = 'layout'
        elif raw[pos:pos+n] != target.image[o:o+n]:
            status = 'diff'
        else:
            status = 'exact'
        lines.append((b,n,name,status,objects[i][3],a))
    with (out/'functions.tsv').open('w') as f:
        for b,n,name,status,path,a in sorted(lines):
            if status == 'exact':
                if b < end:
                    status = 'overlap'
                else:
                    end = b+n
            counts[status] += n
            print(f'{b:08X}\t{n}\t{name}\t{status}\t{path}\t{a:08X}', file=f)
    print(region, prog, 'candidate bytes by US function', dict(counts))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('region', choices=['eur','jpn'])
    parser.add_argument('program', choices=PROGRAMS)
    parser.add_argument('--launcher', action='store_true', help='map the US loader SDK to SCES_000.07')
    parser.add_argument('--wide', action='store_true', help='only constrain GP-relative symbols')
    args = parser.parse_args()
    if args.wide and (args.region != 'jpn' or args.program not in ('game', 'stop')):
        parser.error('--wide requires Japanese GAME or STOP')
    if args.launcher and (args.region, args.program) != ('eur', 'loader'):
        parser.error('--launcher requires eur loader')
    run(args.region, args.program, args.launcher, args.wide)

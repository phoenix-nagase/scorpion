"""Build Japanese title script, setup, and save handlers independently."""
from pathlib import Path
import re
import subprocess
import sys

OUT = Path('build/reg-jtitle')
CROSS = 'mipsel-linux-gnu-'
GROUPS = {
    ('script', 'late'): 'menuResetState menuSetObjectFlags menuSetFlags menuClearFlags menuEndLoop menuSetVector menuSetPosition menuSetPartPosition',
    ('ops', 'late'): 'menuAdoptObject',
    ('animation', 'late'): 'menuSetValue menuWait menuYield menuSetLevel menuWaitForYMin menuWaitForYMax menuWaitForValueMin menuWaitForValueMax',
    ('animation', 'late27'): 'menuRunResource',
    ('binding_defaults', 'plain'): 'resetControllerBindings',
    ('startup', 'plain'): 'initTitleAudio',
    ('score_script', 'late27'): 'loadTitleScores saveTitleScores',
    ('score_script', 'plain'): 'loadTitleNames',
    ('campaign', 'late'): 'restoreCampaign',
    ('save', 'plain'): 'prepareSaveFile readSaveFile writeSaveFile validateSaveSlots',
}


def schedule(unit, mode, source):
    # Commit the new script PC before the jump, then set its return value
    # in the delay slot. The same sequence occurs on menuEndLoop's exit.
    if mode == 'late':
        source = re.sub(
            r'(\tli\t\$2,0x00000001[^\n]*\n)(\t.set\tnoreorder\n\t.set\tnomacro\n\tj\t\$\w+\n)(\tsw\t\$3,8\(\$5\)\n)',
            r'\3\2\1', source)
    if unit == 'script':
        source = source.replace('subu\t$3,$3,$5\n\tlw\t$2,52($4)',
                                'lw\t$2,52($4)\n\tsubu\t$3,$3,$5')
        # Each vector component is scaled immediately before its store.
        source = source.replace('\tsll\t$6,$6,8\n\tsll\t$2,$2,3', '\tsll\t$2,$2,3')
        source = source.replace('sll\t$7,$7,8\n\tsw\t$6,gMenuVectorY',
                                'sll\t$6,$6,8\n\tsw\t$6,gMenuVectorY\n\tsll\t$7,$7,8')
    if unit == 'animation':
        source = source.replace('lw\t$4,4($5)\n\tsw\t$0,12($5)',
                                'sw\t$0,12($5)\n\tlw\t$4,4($5)')
        if mode == 'late27':
            source = source.replace('sll\t$5,$5,2\n\tsw\t$31,16($sp)',
                                    'sw\t$31,16($sp)\n\tsll\t$5,$5,2')
            source = re.sub(r'(\tli\t\$2,0x00000001[^\n]*\n)(\t.set\tnoreorder\n\tlw\t\$31,16\(\$sp\)\n)(\tsw\t\$3,8\(\$5\)\n)',
                            r'\3\2\1', source)
    if unit == 'score_script':
        source = re.sub(r'(\tsubu\t\$sp,\$sp,24\n)(\tlw\t\$3,gTitleTransition\w*\n)', r'\2\1', source)
        source = source.replace('addu\t$16,$16,1\n\tlhu\t$2,16($sp)',
                                'lhu\t$2,16($sp)\n\taddu\t$16,$16,1')
    if unit == 'campaign':
        # Compute the controller base once before the inner binding loop.
        source = source.replace('addu\t$11,$10,$12\n$L9:\n\tmove\t$5,$0\n\taddu\t$2,$11,32',
                                'addu\t$2,$10,$12\n\taddu\t$11,$2,32\n$L9:\n\tmove\t$5,$0')
        source = source.replace('addu\t$9,$3,$2', 'addu\t$9,$3,$11', 1)
        source = re.sub(r'(\taddu\t\$6,\$6,1\n)(\tsb\t\$3,\d+\(\$2\)\n)', r'\2\1', source)
    if unit == 'binding_defaults':
        source = source.replace('lw\t$3,gSharedState\n\tsll\t$2,$4,3',
                                'sll\t$2,$4,3\n\tlw\t$3,gSharedState')
    if unit == 'startup':
        source = source.replace('sw\t$0,gMenuCdState\n\tsw\t$0,gMenuCdSync\n\tlw\t$2,gSharedState\n\t#nop\n\tlw\t$3,28($2)',
                                'lw\t$2,gSharedState\n\t#nop\n\tlw\t$3,28($2)\n\tsw\t$0,gMenuCdState\n\tsw\t$0,gMenuCdSync')
    if unit == 'save':
        source = source.replace('move\t$5,$17\n\tlh\t$6,394($16)',
                                'lh\t$6,394($16)\n\tmove\t$5,$17')
    return source


def run(*args, data=None):
    return subprocess.check_output(args, input=data)


def build(unit, mode):
    gcc = Path('tools/toolchain', 'gcc-2.7.2-psx' if mode == 'late27' else 'gcc-2.6.3-psx')
    target = OUT / f'{unit}-{mode}'
    run(gcc/'cpp', '-lang-c', '-undef', '-D__GNUC__=2', '-D__GNUC_MINOR__=6', '-Iinclude',
        '-DREGION_JPN', f'src/tittle/{unit}.c', target.with_suffix('.i'))
    flags = [] if mode == 'plain' else ['-fschedule-insns2', '-fdelayed-branch']
    run(gcc/'cc1', '-quiet', '-G0', '-O1', *flags, target.with_suffix('.i'), '-o', target.with_suffix('.s'))
    source = schedule(unit, mode, target.with_suffix('.s').read_text()).encode()
    if mode == 'plain':
        source = run(sys.executable, 'scripts/epilogue.py', data=source)
    asm = run(sys.executable, 'tools/maspsx/maspsx.py', '--aspsx-version=2.21',
              '--use-comm-section', '--max-comm-alignment=4', '-G0', data=source)
    obj = target.with_suffix('.o')
    run(CROSS+'as', '-EL', '-march=r3000', '-mabi=32', '-I.', '-Iinclude',
        '-no-pad-sections', '-O0', '-G0', '-o', obj, data=asm)
    functions = {name: (int(off, 16), int(n, 16)) for off, n, name in
                 re.findall(r'^(\w+) (\w+) [Tt] (\w+)$', run(CROSS+'nm', '-S', obj).decode(), re.M)}
    return obj, functions


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    layout = Path('build/regions/jpn/tittle/layout.ld').read_text()
    pins = {name: int(v, 16) for name, v in re.findall(r'^(\w+) = 0x(\w+);', layout, re.M)}
    for line in Path('regional/jpn/menus/symbols.tsv').read_text().splitlines():
        program, name, addr = line.split()
        if program == 'tittle':
            pins[name] = int(addr, 16)
    pins['gTitlePlaylist'] = 0x80131664
    image = Path('disc/jpn/tittle.text').read_bytes()
    rows = []
    for (unit, mode), names in GROUPS.items():
        obj, funcs = build(unit, mode)
        for name in names.split():
            pc = pins[name]
            offset, n = funcs[name]
            script = [f'SECTIONS {{ .text 0x{pc-offset:X} : SUBALIGN(4) {{ *(.text) }}',
                      '.rodata : { *(.rodata) } /DISCARD/ : { *(*) } }']
            script.extend(f'{sym} = 0x{value:X};' for sym, value in pins.items())
            ld, elf, code = [OUT / (name + ext) for ext in ('.ld', '.elf', '.bin')]
            ld.write_text('\n'.join(script) + '\n')
            run(CROSS+'ld', '-EL', '-T', ld, obj, '-o', elf)
            run(CROSS+'objcopy', '-O', 'binary', '-j', '.text', elf, code)
            got = code.read_bytes()[offset:offset+n]
            want = image[pc-0x80023000:pc-0x80023000+n]
            if pc < 0x80023000 or not n or len(got) != n or got != want:
                raise ValueError(f'Japanese TITTLE mismatch at {pc:08X} in {name}')
            rows.append(f'tittle\t{pc:08X}\t{n}\t{name}\n')
    (OUT/'exact.tsv').write_text(''.join(sorted(rows)))
    print('Japanese TITTLE verified', len(rows), 'additional functions')


if __name__ == '__main__':
    main()

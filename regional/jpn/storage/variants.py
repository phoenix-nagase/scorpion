"""Japanese card and menu variants compiled from shared sources."""
from pathlib import Path


def variant(unit):
    code = Path(f'src/shared/{unit}.c').read_text()
    if unit == 'card_files':
        # Both slots are indexed from the first halfword. The fifth
        # argument stays in its incoming stack slot across file calls.
        return code.replace('&gCardLoaded2', '(gCardLoaded + 1)').replace(
            'void *buffer) {', 'void *volatile buffer) {')
    if unit == 'card_save':
        code = code.replace('extern char gSaveCardPattern[]', 'extern char gTransferPath[], gSaveCardPattern[]')
        # FAKE(pad): keep the original 48-byte frame.
        code = code.replace("int i, used, result;", "volatile int padding[2]; int i, used, result;")
        code = code.replace('for (i = 0; i < result; i++) used += gSaveCardEntries[i].size;', '''
    if (result > 0) {
        i = 0;
        result *= 40;
        do {
            int size = *(int *)((char *)&gSaveCardEntries[0].size + i);
            i += 40;
            used += size;
        } while (i < result);
    }''')
        return code.replace('gSaveCardWrite(port, gSaveCardPath', 'gSaveCardWrite(port, gTransferPath')
    if unit == 'menu_playlist':
        code = code.replace('extern u8 gMenuCdMix0,', 'extern u8 gMenuCdMix0[4],')
        mix = code.index('void initMenuCdMix')
        end = code.index('int seekMenuTrack')
        part = Path('regional/jpn/storage/mix.h').read_text()
        return code[:mix] + part + code[end:code.index('int startMenuTrack')] + Path('regional/jpn/storage/track.h').read_text()
    return code


def schedule(unit, source):
    if unit == 'card_files':
        return source.replace('\tandi\t$4,$4,0x00ff\n\tla\t$5,gCardPath1\n',
                              '\tla\t$5,gCardPath1\n\tandi\t$4,$4,0x00ff\n')
    if unit == 'menu_tim':
        source = source.replace('\tmove\t$5,$4\n\tsw\t$31,28($sp)\n\tsw\t$16,24($sp)',
                                '\tsw\t$31,28($sp)\n\tsw\t$16,24($sp)\n\tmove\t$5,$4')
        return source.replace('\taddu\t$4,$sp,16\n\tsh\t$2,20($sp)\n\tlhu\t$2,10($5)',
                              '\tsh\t$2,20($sp)\n\tlhu\t$2,10($5)\n\taddu\t$4,$sp,16')
    if unit == 'card_save':
        source = source.replace('\tlbu\t$4,gSaveCardPort\n\tsw\t$16,16($sp)\n\tlw\t$2,gSaveCardRead\n\tla\t$5,gSaveCardPath',
                                '\tsw\t$16,16($sp)\n\tla\t$5,gSaveCardPath\n\tlbu\t$4,gSaveCardPort\n\tlw\t$2,gSaveCardRead')
        for reg, path in [('$0', 'gSaveCardPath'), ('$16', 'gTransferPath')]:
            args = f'\tmove\t$4,{reg}\n\tla\t$5,{path}\n'
            load = '\tlw\t$2,gSaveCardWrite\n'
            source = source.replace(load + args, args + load)
    if unit == 'menu_playlist':
        # The mono volume load fills the branch delay slot. The stereo
        # path immediately reuses that register as a pointer.
        lines = source.splitlines(keepends=True)
        i = lines.index('\tla\t$2,gMenuCdMix0\n') - 1
        volume = lines.pop(next(j for j in range(i, len(lines))
                                if lines[j].startswith('\tli\t$2,0x0000007f')))
        lines[i:i+1] = ['\t.set\tnoreorder\n', lines[i], volume, '\t.set\treorder\n']
        source = ''.join(lines)
        # Prepare arguments while waiting for the track and table pointer loads.
        start = source.index('seekMenuTrack:\n')
        head, tail = source[:start], source[start:]
        lines = tail.splitlines(keepends=True)
        i = lines.index('\tsubu\t$sp,$sp,24\n')
        frame, command, index, zero, save, scale, track, table = lines[i:i+8]
        lines[i:i+8] = [index, frame, save, scale, track, command, table, zero]
        # Use the address passed to CdControl for the mode write as well.
        i = lines.index('\tla\t$4,gMenuCdMuted\n')
        muted, save, mix, mode, command, addr, store = lines[i:i+7]
        lines[i:i+7] = [save, muted, mix, addr, mode, store.replace('gMenuCdMode', '0($5)'), command]
        # Fill the index load delay with the divisor initialization.
        i = lines.index('\tlbu\t$4,gMenuCdIndex\n')
        lines[i-1], lines[i] = lines[i], lines[i-1]
        i = lines.index('\tremu\t$2,$4,$2\n')
        lines[i+2], lines[i+3] = lines[i+3], lines[i+2]
        return head + ''.join(lines)
    return source

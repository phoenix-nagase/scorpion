"""Schedule independent card callback and event setup instructions."""


def schedule(source):
    lines = source.decode().splitlines(keepends=True)
    # Start the event load before reserving stack space. A nonzero error
    # code is materialized immediately before its store.
    for name in ('cardOnError', 'cardOnTimeout', 'cardOnChanged'):
        start = lines.index(name + ':\n')
        i = lines.index('\tsubu\t$sp,$sp,24\n', start)
        frame, event, code, save, clear = lines[i:i+5]
        if (event.strip() != 'lw\t$4,gCardDoneEvent' or not code.startswith('\tli\t$2,-')
                or save.strip() != 'sw\t$31,16($sp)' or clear.strip() != 'sw\t$0,gCardPending'):
            raise ValueError(f'Unexpected callback prologue in {name}')
        lines[i:i+5] = [event, frame, save, clear, code]
    # Save the event handle before setting up the next call's arguments.
    for i in range(lines.index('openCardCallbacks:\n'), lines.index('disableCardEvents:\n')):
        if (lines[i].startswith('\tsw\t$2,gCard') and lines[i-4].startswith('\tli\t$4,')
                and lines[i-3].startswith('\tori\t$4,') and lines[i-2].startswith('\tli\t$5,')
                and lines[i-1].startswith(('\tla\t$7,', '\tli\t$6,'))):
            lines.insert(i-4, lines.pop(i))
    return ''.join(lines).encode()

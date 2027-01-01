"""Reorder independent GCC instructions in the Japanese menu units."""
import re


def prepare(unit, text):
    # Start the state load before reserving the frame.
    if unit in ('map_labels', 'shop_close', 'stock_model', 'hangar_move', 'shop_overlay'):
        text = re.sub(r'(\tsubu\t\$sp,\$sp,24\n)(\tlw\t\$3,g\w+\n)', r'\2\1', text)
    if unit == 'shop_overlay':
        text = re.sub(r'(\tli\t\$2,0x00000003.*\n)(\tlw\t\$3,gShopPhase\n)(\tlw\t\$5,52\(\$4\)\n)',
                      r'\3\2\1', text)
    if unit == 'stock_apply':
        text = re.sub(r'(\tsubu\t\$sp,\$sp,8\n)([^\t]*\t?\n #NO_APP\n\tlw\t\$2,gSelectionState\n\tlw\t\$3,gStockLength\n)',
                      r'\2\1', text)
    if unit == 'relocate':
        text = text.replace('\tsubu\t$sp,$sp,8\n\tmove\t$7,$4\n\tlw\t$6,0($4)',
                            '\tlw\t$6,0($4)\n\tsubu\t$sp,$sp,8\n\tmove\t$7,$4')
    if unit == 'reset_campaign':
        text = re.sub(r'(\tli\t\$5,.*\n)(\tlw\t\$2,gSelectionState\n)', r'\2\1', text)
    if unit == 'file_sprites':
        text = text.replace('\tsll\t$2,$2,1\n', '\taddu\t$2,$2,$2\n')
    if unit == 'task_queue' or unit == 'task_sort':
        # Set the list pointer before loading the item count.
        text = re.sub(r'(\tlw\t\$6,gSelection\w+Count\n\t#.set\tnovolatile\n)(\tla\t\$4,gSelection\w+List\n)',
                      r'\2\1', text)
    if unit == 'map_pointer':
        text = re.sub(r'(\tlw\t\$6,52\(\$4\)\n)(\tlw\t\$5,52\(\$2\)\n\tlbu\t\$3,14\(\$2\)\n)', r'\2\1', text)
    if unit == 'vectors':
        text = re.sub(r'(\tla\t\$3,gMissionWords\n)(\tsll\t\$2,\$4,2\n\taddu\t\$2,\$2,\$4\n)', r'\2\1', text)
    if unit == 'shop_reveal':
        text = re.sub(r'(\tsll\t\$2,\$4,3\n)(\tlbu\t\$3,14\(\$5\)\n)(\tsubu.*\n)(\taddu\t\$3,\$3,1\n)(\taddu.*\n\tsw.*\n)',
                      r'\2\1\3\5\4', text)
    if unit == 'text':
        text = text.replace('\tsll\t$5,$5,16\n\tsra\t$4,$4,16', '\tsra\t$4,$4,16\n\tsll\t$5,$5,16')
    if unit == 'bar_init':
        text = re.sub(r'(\tli\t\$9,0x0000fec0.*\n)( #APP\n #NO_APP\n\tli\t\$5,.*\n)', r'\2\1', text)
    if unit == 'task_queue':
        text = re.sub(r'(?ms)^queueSelection\w+:\n.*?\t\.end\tqueueSelection\w+\n',
                      schedule_queue, text)
    return text


def schedule_queue(match):
    """Keep the layer in a3 until both key components are ready."""
    lines = match[0].splitlines(keepends=True)
    first = lines.index('\tsll\t$6,$6,8\n')
    end = lines.index('\tsw\t$5,gSelectionItems+4($2)\n')
    ops = [line for line in lines[first:end] if not line.lstrip().startswith('#')]
    group, layer, load, combine, finish, count, *tail = ops
    if not load.startswith('\tlbu\t') or not count.endswith(',gSelectionObjectCount\n'):
        raise ValueError('Unexpected item queue code')
    kind = [tail.pop(0)] if tail[0].startswith('\tli\t') else []
    # The three volatile count loads stay in order. The group and layer
    # shifts fill the slots following the node's layer and object loads.
    load = re.sub(r'\$[23],', '$7,', load)
    finish = re.sub(r'\$[23]$', '$7', finish)
    tail.insert(4, layer)
    body = kind + [count, load, group] + tail[:-1] + [combine, finish, tail[-1]]
    return ''.join(lines[:first] + body + lines[end:])

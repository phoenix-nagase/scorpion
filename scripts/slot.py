"""Fill a comparison's branch slot with a one-instruction constant."""
import re
import sys

# Restrict to an unscheduled, non-likely branch on a fresh comparison.
BRANCH = re.compile(
    r"(?m)^\tsltu?\t(?P<reg>\$[23]),\$\d+,\$\d+\n"
    r"(?P<branch>\tb(?:eq|ne)\t(?P=reg),\$0,(?P<target>\$L\d+)\n)"
)
LOAD = re.compile(r"\tli\t(\$[23]),(0x[0-9a-fA-F]{8})[ \t]*(?:#[^\n]*)?\n")
JUMP = re.compile(
    r"\t\.set\tnoreorder\n\t\.set\tnomacro\n\tj\t\$L\d+\n"
    r"\txori\t\$\d+,\$\d+,0x[0-9a-fA-F]{1,4}\n"
    r"\t\.set\tmacro\n\t\.set\treorder\n\n\Z"
)


def prepare(text):
    for m in reversed(list(BRANCH.finditer(text))):
        reg, target = m['reg'], m['target']
        label = target + ':\n'
        pos = text.find('\n' + label, m.end() - 1) + 1
        if not pos or '\t.end\t' in text[m.end():pos]:
            continue
        load = LOAD.match(text, pos + len(label))
        if not load or load[1] != reg:
            continue
        value = int(load[2], 16)
        if value > 65535 and value & 65535:
            continue
        body = text[m.end():pos]
        if body.startswith(load[0]) and JUMP.search(body):
            # Both paths start with the same load. Only remove the target's
            # copy if it has no fall-through or other incoming reference.
            if len(re.findall(re.escape(target) + r'(?!\w)', text)) != 2:
                continue
            body = body[len(load[0]):] + label
        else:
            # Fall-through writes the tested register before any use.
            # Keep its later load and bypass that load on the taken edge.
            op = re.match(r"\taddu\t(\$\d+),(\$\d+),(\$\d+)\n", body)
            if not op or reg in op.groups():
                continue
            kill = LOAD.match(body, op.end())
            if not kill or kill[1] != reg:
                continue
            after = target + '_slot'
            if after in text:
                continue
            body += label + load[0] + after + ':\n'
            target = after
        branch = m['branch'].replace(m['target'], target)
        text = (text[:m.start('branch')] + "\t.set\tnoreorder\n" + branch +
                load[0] + "\t.set\treorder\n" + body + text[load.end():])
    return text


if __name__ == '__main__':
    sys.stdout.write(prepare(sys.stdin.read()))

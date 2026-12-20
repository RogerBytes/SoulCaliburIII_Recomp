"""Apply one SC3 runtime diff to a build-tree copy, including in the offline kit without git or patch."""

from pathlib import Path
import re
import sys


def apply(source, patch):
    lines = source.splitlines(keepends=True)
    chunks = re.split(r'^@@ -(\d+)(?:,\d+)? \+\d+(?:,\d+)? @@.*\n', patch, flags=re.MULTILINE)
    if len(chunks) < 3:
        raise ValueError('missing runtime patch hunks')
    for start, chunk in reversed(list(zip(chunks[1::2], chunks[2::2]))):
        at = int(start) - 1
        hunk = chunk.splitlines(keepends=True)
        before = [line[1:] or '\n' for line in hunk if not line.startswith('+')]
        after = [line[1:] or '\n' for line in hunk if not line.startswith('-')]
        if lines[at:at + len(before)] != before:
            raise ValueError(f'BozoEngine changed at line {start}, check the SC3 runtime patch')
        lines[at:at + len(before)] = after
    return ''.join(lines)


def write(source, output):
    patch = Path(__file__).resolve().parents[1] / 'cmake/runtime' / (source.name + '.patch')
    data = apply(source.read_text(encoding='utf-8'), patch.read_text(encoding='utf-8')).encode('utf-8')
    if not output.exists() or output.read_bytes() != data:
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_bytes(data)


if __name__ == '__main__':
    write(Path(sys.argv[1]), Path(sys.argv[2]))

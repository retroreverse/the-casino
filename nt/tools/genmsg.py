"""Write src/SFACASM.H: the message and option numbers of SFACAS.MSG.

    python3 -I tools/genmsg.py

A number is the position of the option or message in the .MSG file, as MSGCOMP assigns them.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def entries(path):
    """(name, text) of every NAME {text} of a .MSG file; ~} is a brace within the text."""
    text = path.read_bytes().decode('latin1')
    out, pos = [], 0
    while (start := text.find('{', pos)) >= 0:
        end = start + 1
        while True:
            end = text.index('}', end)
            if text[end - 1] != '~':
                break
            end += 1
        name = re.search(r'([A-Z][A-Z0-9]*)\s*$', text[pos:start])
        assert name, text[pos:start]
        out.append((name[1], text[start + 1:end]))
        pos = end + 1
    return out


def main():
    rows = entries(ROOT / 'ref/SFACAS.MSG')
    out = ['/* SFACASM.H: message and option numbers of SFACAS.MSG.',
           '   Written by tools/genmsg.py; the position in the file is the number. */', '']
    out += [f'#define {name:<8} {n}' for n, (name, _) in enumerate(rows)]
    (ROOT / 'src/SFACASM.H').write_bytes('\r\n'.join(out + ['']).encode())
    print(f'{len(rows)} numbers')


if __name__ == '__main__':
    main()

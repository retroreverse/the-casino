"""Function by function, compare a code segment of SFACAS.DLL with the released one.

    fdiff.py SEG            table of functions that differ
    fdiff.py SEG NAME ...   side by side listing of those functions

Functions of the built DLL come from SFACAS.MAP; the reference is aligned to them in order, by
the prologues.  Addresses, branch targets and relocated fields are normalised."""
import difflib, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from dis import listing
HERE = Path(__file__).resolve().parents[1]


def publics(seg):
    out = {}
    for line in (HERE / 'SFACAS.MAP').read_text('cp437').splitlines():
        m = re.match(r'\s*([0-9A-F]{4}):([0-9A-F]{4})\s+(?:idle\s+|res\s+)?(\S+)\s*$', line)
        if m and int(m[1], 16) == seg: out[int(m[2], 16)] = m[3]
    return out


def split(rows, starts):
    funcs, cur = [], None
    for r in rows:
        if r[0] in starts: cur = []; funcs.append(cur)
        if cur is not None: cur.append(r)
    return funcs


def norm(f):
    base, out = f[0][0], []
    for off, n, text, note in f:
        m = re.fullmatch(r'(j\w+|call|loop\w*|dw) 0x([0-9a-f]+)', text)
        if m:
            t = int(m[2], 16)
            inside = base <= t <= f[-1][0]
            text = f'{m[1]} +{t - base:04x}' if inside and m[1] != 'call' else f'{m[1]} far'
        text = re.sub(r'(ds:|push |,|cs:\[bx[+-])0x([0-9a-f]{3,4})\b(?=\]?$|,)', r'\1#\2', text)
        out.append(text + (' ; ' + note if note else ''))
    return out


def locals_map(a, b):
    """{offset in b: offset in a} when the functions differ in the places of local variables only."""
    if len(a) != len(b): return None
    pair = {}
    for x, y in zip(a, b):
        p, q = (re.findall(r'\[bp(?:\+si|\+di)?-0x([0-9a-f]+)\]', l) for l in (x, y))
        blank = lambda l: re.sub(r'(\[bp(?:\+si|\+di)?)-0x[0-9a-f]+\]', r'\1-]', l)
        if blank(x) != blank(y) or len(p) != len(q): return None
        for m, n in zip(p, q):
            if pair.setdefault(n, m) != m: return None
    return {int(k, 16): int(v, 16) for k, v in sorted(pair.items(), key=lambda t: int(t[0], 16))}


def shape(lines):
    return [re.sub(r'\+[0-9a-f]{4}$', '+', re.sub(r'#[0-9a-f]+|S\d+:[0-9A-F]+', '#', l)) for l in lines]


def main():
    seg = int(sys.argv[1])
    ref, own = listing(HERE / 'ref/SFACAS.DLL', seg), listing(HERE / 'SFACAS.DLL', seg)
    names = publics(seg)
    fo = split(own, set(names))
    # a function of the reference starts after a retf, at a prologue
    starts = {0}
    for a, b in zip(ref, ref[1:]):
        if b[2] in ('push bp', 'push si', 'push di', 'push ds') or b[2].startswith('enter'):
            if a[2].startswith('retf'): starts.add(b[0])
    for i, r in enumerate(ref):       # after a jump table: decoded data ends anywhere, resynchronise by enter/push bp
        if r[2].startswith('enter') or r[2] == 'push bp' and i + 1 < len(ref) and ref[i + 1][2] == 'mov bp,sp': starts.add(r[0])
    for i, r in enumerate(ref):
        if i and ref[i - 1][2].startswith('dw') and not r[2].startswith('dw'): starts.add(r[0])
    fr = split(ref, starts)
    size = lambda f: f[-1][0] + f[-1][1] - f[0][0]
    i = 0
    while i < min(len(fo), len(fr)) - 1:          # a retf within a function, or a missed start: join
        if size(fr[i]) + size(fr[i + 1]) == size(fo[i]): fr[i:i + 2] = [fr[i] + fr[i + 1]]
        elif size(fo[i]) + size(fo[i + 1]) == size(fr[i]): fo[i:i + 2] = [fo[i] + fo[i + 1]]
        i += 1
    order = [names[f[0][0]] for f in fo]
    print(f'{len(fo)} functions built, {len(fr)} found in the reference')
    for i in range(max(len(fo), len(fr))):
        if i >= len(fo) or i >= len(fr): print('extra', i); continue
        a, b = norm(fr[i]), norm(fo[i])
        if order[i] in sys.argv[2:]:
            print(f'=== {order[i]}  ref {fr[i][0][0]:04x}  built {fo[i][0][0]:04x}')
            for l in difflib.unified_diff(a, b, 'ref', 'built', lineterm='', n=4): print(l)
        elif len(sys.argv) == 2 and shape(a) != shape(b):
            m = locals_map(shape(a), shape(b))
            print(f'{order[i]:20} ref {fr[i][0][0]:04x} size {size(fr[i])}, built {fo[i][0][0]:04x} size {size(fo[i])}'
                  + (' locals (built:ref) ' + ' '.join(f'{k:x}:{v:x}' for k, v in m.items()) if m else ''))


if __name__ == '__main__':
    main()

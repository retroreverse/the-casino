"""Compare SFACAS.DLL with the released one, NE segment by segment; exit 0 only if byte-identical.

"blanked" ignores relocated fields: their stored bytes are link-chain values."""
import subprocess, sys
from hashlib import sha256
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'tools'))
from ne import NE


def relset(ne, n): return {(r['off'], r['type'], r['add'], r['target']) for r in ne.rels if r['seg'] == n}


def blank(seg, ne):
    d = bytearray(seg['data'])
    for r in ne.rels:
        if r['seg'] == seg['n']:
            for i in range(NE.WIDTH[r['type']]):
                if r['off'] + i < len(d): d[r['off'] + i] = 0
    return d


def main():
    A, B = NE(HERE / 'ref/SFACAS.DLL'), NE(HERE / 'SFACAS.DLL')
    for n, x in (('reference', A), ('built', B)):
        print(f'{n:9} {len(x.b):6} bytes  sha256 {sha256(x.b).hexdigest()}')
    first = min(A.segs[0]['start'], B.segs[0]['start'])
    print(f'header and tables: {sum(x != y for x, y in zip(A.b[:first], B.b[:first]))} bytes differ; '
          f'names {A.names == B.names}, modules {A.mods == B.mods}, entries {A.entries == B.entries}')
    print('seg kind    ref  built  differ  blanked  relocations(ref/built)')
    for i in range(max(len(A.segs), len(B.segs))):
        if i >= len(A.segs) or i >= len(B.segs): print(i + 1, 'in one only'); continue
        a, b = A.segs[i], B.segs[i]; short = abs(a['size'] - b['size'])
        raw = sum(x != y for x, y in zip(a['data'], b['data'])) + short
        bl = sum(x != y for x, y in zip(blank(a, A), blank(b, B))) + short
        same = 'equal' if relset(A, i + 1) == relset(B, i + 1) else 'differ'
        print(f'{i + 1:3} {"code" if a["code"] else "data"} {a["size"]:6} {b["size"]:6} {raw:7} {bl:8}  '
              f'{a["nrel"]}/{b["nrel"]} {same}')
    status = subprocess.run(['cmp', '-s', HERE / 'SFACAS.DLL', HERE / 'ref/SFACAS.DLL']).returncode
    print(f'cmp -s exit {status}')
    return status


if __name__ == '__main__':
    sys.exit(main())

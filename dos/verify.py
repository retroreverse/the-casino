"""Audit generated source style and whole-file identity, without exposing data values."""
import hashlib
import json
import re
import subprocess
from pathlib import Path
import humanize

HERE = Path(__file__).resolve().parent
PATTERNS = {'sub_':r'\bsub_\w*', 'dNN_':r'\bd\d\d_\w*',
            's_':r'\bs_\w*', 'g_':r'\bg_\w*', 'loc_':r'\bloc_\w*',
            'argN':r'\barg\d+\b'}


def source_audit():
    paths=[*(HERE.glob('L[234].C')),*(HERE.glob('L[234].H')),
           *(HERE.glob('D[578].C')),HERE/'PAD.C']
    assert len(paths)==10, 'Regenerate all source and header units first'
    source='\n'.join(p.read_text('latin1') for p in paths)
    for label, pattern in PATTERNS.items():
        count=len(re.findall(pattern,source))
        assert not count, f'{label}: {count} placeholders remain'
    # Never match a forbidden word in a string or comment as if it were code.
    words=[m[0] for m in humanize.LEX.finditer(source)
           if re.fullmatch(r'[A-Za-z_]\w*',m[0])]
    assert not {'asm','__asm','_asm','__emit__'} & set(words)
    assert not re.search(r'0x[\da-fA-F]{2}\s*,\s*0x[\da-fA-F]{2}\s*,\s*0x[\da-fA-F]{2}',source)
    expected=json.loads((HERE/'FUNCTIONS.JSON').read_text())
    comments=re.findall(r'Original address: ([\dA-F]{4}):([\dA-F]{4})\.',source)
    actual=[(int(s,16),int(o,16)) for s,o in comments]
    assert len(actual)==len(expected)==260 and len(set(actual))==260
    assert set(actual)=={tuple(v) for v in expected.values()}
    for path in paths:
        for line in path.read_text('latin1').splitlines():
            if re.search(r'\bgoto\b',line):
                assert '(sic)' in line, f'Unexplained branch in {path.name}'
    checks=len(re.findall(r'typedef char layout_\d+_\d+\[',source))
    offsets=len(re.findall(r'/\* \+0x[\dA-F]+ \*/',source))
    assert checks==offsets and checks>300, 'Every field needs a compiler-checked offset'
    counts={label:len(re.findall(pattern,source)) for label,pattern in PATTERNS.items()}
    counts['goto']=len(re.findall(r'\bgoto\b',source))
    print('source audit:',json.dumps(counts,sort_keys=True))
    print(f'{len(actual)} addressed function comments; {checks} compiler-checked member offsets')
    return counts


def binary_audit():
    import prepare
    result=subprocess.run(['cmp','-s',str(prepare.DLL),str(HERE/'LOGCAS.DLL')])
    digest=hashlib.sha256((HERE/'LOGCAS.DLL').read_bytes()).hexdigest()
    print(f'cmp -s exit {result.returncode}; SHA-256 {digest}')
    assert result.returncode==0 and digest==prepare.SHA, 'Whole-DLL identity failed'

if __name__=='__main__':
    source_audit()
    binary_audit()
    subprocess.run(['python3',str(HERE/'fdiff.py')],check=True)

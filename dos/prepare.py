"""Generate the whole-DLL build inputs for LOGCAS.DLL in build/whole-dll/.

    python3 build/whole-dll/prepare.py

Writes L2.C, L3.C, L4.C (one per original object: its functions in address order, from the
verified shards), D5.C, D7.C, D8.C (the three module data segments as typed C initialisers),
L2.H/L3.H/L4.H, LOGCAS.DEF, BUILD.LNK and RUN.BAT. The local humanize.py pass
applies human_names.json and .clang-format. src/ and build/partNN are only read.
"""
import json, re, sys
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path.home().joinpath('agent/dedos')
sys.path.insert(0, str(HERE / 'gen'))
import wholedll, implib

DEDOS = Path.home().joinpath('agent/dedos')
SDK = DEDOS / 'research/wg200-patches/work/base200/src'
BC31 = DEDOS / 'research/mbbs-62-td/toolchain/BC31'
WGLIB = DEDOS / 'research/etele-wg2/toolchain/WG20DLIB'
DLL = DEDOS / 'research/nextgen-bbs/linux-live/byo-all/casino/LOGCAS.DLL'      # read only
SHA = '9e0ce54a31eff537beedd4284404b45995426140bf6211920b6806c66eb845af'
FLAGS = '-c -ml -2 -O -W- -K'


class Project:
    src = ROOT / 'src'
    dll = DLL
    out = HERE
    shards = [f'part{n:02}' for n in range(1, 12)]
    sdk_headers = {'gcomm.h', 'majorbbs.h'}
    optional_includes = {'context.h'}
    source_edits = {
        # the one floating constant of the module is an object of its data segment (5:0418)
        'part01': [('wins/total*100.0F;', 'wins/total*cas_hundred;'),
                   ('void far _loadds cas_update_percentage(void)\n{', 'extern float cas_hundred;\nvoid far _loadds cas_update_percentage(void)\n{')],
        'part06': [
        (' extern int p6_msg_card[2][6],p6_msg_hidden[2][6],p6_msg_last[2][6],p6_msg_hidden_last[2][6];\n', ''),
        ('void far _loadds p6_6b02(int line,int count,int hidden,int show)\n',
         'extern int p6_msg_card[2][6],p6_msg_hidden[2][6],p6_msg_last[2][6],p6_msg_hidden_last[2][6];\n'
         'void far _loadds p6_6b02(int line,int count,int hidden,int show)\n')]}
    # types of data the shards reach only by an offset from another name: (shard whose types the
    # declaration is read with, (segment, offset), declaration)
    data_hints = [
        ('part11', (8, 0x0000), 'extern int cumulative_days[14];'),
        ('part11', (8, 0x0027), 'extern char far *month_names[13];'),
        ('part11', (8, 0x005b), 'extern char far *weekday_names[7];'),
        ('part11', (8, 0x0077), 'extern char date_buffers[10][20];'),
        ('part11', (8, 0x013f), 'extern int date_buffer_index;'),
        ('part10', (7, 0x0002), 'extern long serial;'),
        ('part06', (5, 0x06d4), 'extern char suit_heart[2];'),
        ('part06', (5, 0x06d6), 'extern char suit_club[2];'),
        ('part06', (5, 0x06d8), 'extern char suit_diamond[2];'),
        ('part06', (5, 0x06da), 'extern char suit_spade[2];'),
    ]
    extra_symbols = {'part01': {'cas_hundred': ('int', 5, 0x418)}}
    extra_functions = {}
    # block-scope declarations of the shards differ from the SDK prototype
    always_rename = ['setmbk']
    pre_include = ['#define TSC_C 1']
    reset_pragmas = ['#pragma option -a- -Od -O -Z- -G- -k -r', '#pragma pack()']
    reset_align = ['#pragma option -a-', '#pragma pack()']
    functions_unaligned = False
    # data segment 7 is one array to the shard that stores into it by offset: declared as an
    # integer (another shard's view of its first word), the optimiser drops one of those stores
    owner_shard = {'d07_0000': 'part10'}
    # original objects in link order: code (segment, start, end) and the data segment each loads
    objects = [
        dict(name='L2', code=(2, 0, 0x8773), data=5, dname='D5'),
        # the vendor's licence and date routines come from a library: their data segments follow
        # the far data of the run-time library modules, which only a library module's does
        dict(name='L3', code=(3, 0, 0x1F6C), data=7, dname='D7', library=True),
        dict(name='L4', code=(4, 0, 0x0737), data=8, dname='D8', library=True),
    ]

    def __init__(self):
        assert sha256(DLL.read_bytes()).hexdigest() == SHA
        sh = json.loads((ROOT / 'shards.json').read_text())
        self.ranges = [(s['name'], r['segment'], r['start'], r['end_exclusive']) for s in sh['shards'] for r in s['ranges']]
        self.functions = []; self.symbol = {}
        for sid in self.shards:
            m = json.loads((self.src / f'{sid}_map.json').read_text())
            for f in m['functions']:
                a = m['symbols'][f['symbol']]
                self.functions.append((a['segment'], a['offset'], f['size'], sid))
                self.symbol[(a['segment'], a['offset'])] = f['symbol'].lstrip('_')
        self.functions.sort()
        for o in self.objects:
            seg, at, end = o['code']
            for s, off, n, sid in self.functions:
                if s == seg: assert off == at, (s, hex(off), hex(at)); at += n
            assert at == end, (seg, hex(at))
        self.imports = implib.read(WGLIB / 'GALIMP.LIB'); self.imports.update(implib.read(WGLIB / 'GSBLIMP.LIB'))
        self.header_text = '\n'.join(p.read_text(encoding='latin1') for d in (SDK, BC31 / 'INCLUDE') for p in sorted(d.glob('*.[hH]')))
        self.header_words = set(re.findall(r'[A-Za-z_]\w*', self.header_text))
        self.sdk_typenames = set(re.findall(r'\b([A-Z][A-Z0-9_]{2,})\b', self.header_text)) | {'FILE', 'size_t', 'va_list'}

    def include_dirs(self, sid):
        return [self.src, ROOT / 'build' / sid]

    def owner(self, seg, off):
        for sid, s, a, b in self.ranges:
            if s == seg and a <= off < b: return sid
        return None

    def owned_name(self, addr, name):
        return self.symbol.get((addr[1], addr[2])) == name

    def in_object(self, obj, seg, off):
        c = obj['code']
        return c is not None and c[0] == seg and c[1] <= off < c[2]

    def defines(self, sid, obj):
        d = {'__BORLANDC__': 0x410, 'TSC_C': 1}
        if obj['code'][0] == 3 and sid in ('part08', 'part11'): d[sid.upper() + '_SEG3'] = 1
        return d

    def import_name(self, module, ordinal):
        name = self.imports[(module, ordinal)]
        assert name.startswith('_')
        return name[1:].lower()

    def known_sdk(self, name):
        return name in self.header_words


def segopts(o):
    n = o['name']
    return (f'-zC{n}_TEXT -zR{n}_DATA -zTFAR_DATA -zS{n}_GRP -zD{n}_DATA -zG{n}_GRP -zBFAR_DATA\n'
            f'-zE{n}_DATA -zFFAR_DATA -zH{n}_GRP')


def main():
    p = Project()
    for stale in list(HERE.glob('L[0-9].C')) + list(HERE.glob('D[0-9].C')): stale.unlink()
    g = wholedll.Generator(p)
    report = g.run()
    for r in report: print(r)
    print(f'{len(g.log)} notes in GENERATE.LOG')
    rep = getattr(g, 'data_report', [])
    if rep:
        at = next(i for i, l in enumerate(rep) if l.startswith('all data units'))
        for l in rep[at:]:
            if not l: break
            print(l)
    crlf = lambda s: s.replace('\n', '\r\n')
    (HERE / 'LOGCAS.DEF').write_bytes(crlf(
        "LIBRARY LOGCAS\nPROTMODE\nDESCRIPTION 'LOGCAS.DLL'\nEXPORTS\n"
        "     BCC286_EXE\n     _INIT__CASINO=_%s\n" % g.fn_name[(2, 0)].upper()).encode())
    # import libraries for the two kernel DLLs under the module names the original records
    # (MAJORBBS, GALGSBL): IMPLIB from module definitions listing the SDK libraries' ordinals
    by_mod = {}
    for (mod, ordinal), name in sorted(p.imports.items()): by_mod.setdefault(mod, []).append((ordinal, name))
    implibs = []
    for mod, stem in (('MAJORBBS', 'GALIMP'), ('GALGSBL', 'GSBLIMP')):
        d = [f'LIBRARY {mod}', 'EXPORTS'] + [f'    {name} @{ordinal}' for ordinal, name in by_mod[mod]]
        for (m, ordinal), names in sorted(g.import_alias.items()):
            if m == mod: d += [f'    _{n.upper()} @{ordinal}' for n in sorted(names)]
        (HERE / f'{mod}.DEF').write_bytes(crlf('\n'.join(d) + '\n').encode())
        implibs.append((stem, mod))
    # the original's first code segment starts with 16 zero bytes in front of the start-up
    # code: an object linked ahead of c0phdll that puts one 16-byte array in _TEXT
    (HERE / 'PAD.C').write_bytes(crlf('/* PAD.C: the 16 zero bytes at 0001:0000, in front of the start-up code. */\n'
                                      'char pad[16] = { 0 };\n').encode())
    (HERE / 'PAD.CFG').write_bytes(crlf('-c -ml\n-zC_TEXT -zR_TEXT -zTCODE -zD_TEXT -zBCODE -zSPAD_GRP -zGPAD_GRP\n').encode())
    bat = ['@echo off', 'b:\\bin\\bcc @PAD.CFG PAD.C > PAD.LOG']
    objs = []; libobjs = []
    for o in p.objects:
        (HERE / f'{o["name"]}.CFG').write_bytes(crlf(f'{FLAGS}\n{segopts(o)}\n-Ib:\\include -Is:\\\n').encode())
        bat.append(f'b:\\bin\\bcc @{o["name"]}.CFG {o["name"]}.C > {o["name"]}.LOG')
        bat.append(f'b:\\bin\\bcc @{o["name"]}.CFG {o["dname"]}.C > {o["dname"]}.LOG')
        (libobjs if o.get('library') else objs).extend([o['name'], o['dname']])
    bat += [f'b:\\bin\\implib {stem}.LIB {mod}.DEF > {stem}.LOG' for stem, mod in implibs]
    bat += ['if exist LOGLIB.LIB del LOGLIB.LIB', 'b:\\bin\\tlib LOGLIB.LIB ' + ' '.join('+' + n for n in libobjs) + ' > TLIB.LOG']
    bat += ['b:\\bin\\tlink @BUILD.LNK > LINK.LOG',
            'if errorlevel 1 goto failed', 'echo 0 > LINK.RC', 'goto done',
            ':failed', 'echo 1 > LINK.RC', ':done', 'exit']
    (HERE / 'RUN.BAT').write_bytes(crlf('\n'.join(bat) + '\n').encode())
    lnk = 'PAD p:\\c0phdll p:\\fpdmy +\n' + ' +\n'.join(objs) + '\nLOGCAS.DLL\nLOGCAS.MAP /m\n' \
          'p:\\phapi b:\\lib\\mathh LOGLIB GALIMP GSBLIMP /Twd /s /n\nLOGCAS.DEF\n'
    (HERE / 'BUILD.LNK').write_bytes(crlf(lnk).encode())
    import humanize
    humanize.apply()


if __name__ == '__main__':
    main()

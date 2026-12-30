"""Typed C for the data units (D*.C) of a whole-DLL build.

The code units name every data address they use with a C type taken from the verified
shards.  This module turns those declarations, the relocation records and the bytes of each
data segment into definitions a programmer would write:

    char d05_a589[] = "\r\n";                      NUL-terminated text
    char d11_0450[4][40] = { "north", ... };       tables of fixed-width text
    int d05_0004 = 12;   long d05_192a = 86400L;   scalars with the type the code gives them
    char far *d11_0100[] = { d11_0010, ... };      pointers and pointer tables, by target
    P13_ENCOUNTER d13_0200[] = { { ... }, ... };   tables of structures, member by member
    unsigned char d05_0268[300] = {0};             zero runs

Only bytes with no such reading stay `unsigned char` arrays of hexadecimal numbers.  Every
object keeps its address: nothing here may change a byte of the linked image.
"""
import bisect, collections, copy, math, re, struct
from functools import reduce
import cdecl
from cdecl import Decl, sig


class Unsupported(Exception):
    pass


PRINT = set(range(0x20, 0x7f))
TEXT = PRINT | {7, 8, 9, 10, 12, 13, 27}
ESC = {9: '\\t', 10: '\\n', 13: '\\r', 0x22: '\\"', 0x5c: '\\\\'}
WIDTH = 100


def ctokens(bs):
    """One C source token per byte of a string literal."""
    out = []
    for i, c in enumerate(bs):
        if c in ESC: out.append(ESC[c])
        elif c == 0x3f and i + 1 < len(bs) and bs[i + 1] == 0x3f: out.append('\\?')     # no trigraph
        elif c in PRINT: out.append(chr(c))
        else: out.append('\\%03o' % c)
    return out


def literal(bs):
    """Adjacent string literals for bs (without its terminator): one per text line."""
    lines = []; cur = ''; toks = ctokens(bs)
    for i, t in enumerate(toks):
        cur += t
        if (t == '\\n' and i + 1 < len(toks)) or len(cur) >= WIDTH - 8: lines.append(cur); cur = ''
    if cur or not lines: lines.append(cur)
    return ['"' + l + '"' for l in lines]


def is_text(bs, mode):
    """Does bs (no NUL in it) read as text?
    strict   bytes nothing declares: printable characters, line ends, escapes, and CP437
             line-drawing characters when the string also has as many ordinary ones
    loose    the code declares a char array: the control characters a terminal draws (hearts,
             arrows) count too, among other text
    among    a short run between strings of an object's string literals: mostly ordinary
             characters"""
    if not bs: return False
    high = sum(c >= 0x80 for c in bs); plain = sum(c in PRINT for c in bs)
    space = sum(c in (9, 10, 13, 27) for c in bs); other = len(bs) - high - plain - space
    if mode == 'loose':
        # (the four card suits of code page 437 are text on their own)
        return other <= plain + space + high or all(3 <= c <= 6 for c in bs)
    if mode == 'among': return plain >= 2 * (other + high) and plain + space > 0
    if any(c < 0x80 and c not in TEXT for c in bs): return False
    return plain > 0 and plain >= high


def text_of(chunk, hinted, soft=False, runs_on=False):
    """The text of a chunk that is one string (NUL-terminated and padded with zeros, or cut
    short by the next object), else None.  hinted: the code declares a char array here; soft:
    a pointer points here; runs_on: the byte after the chunk is text."""
    n = chunk.find(b'\0')
    mode = 'loose' if hinted else 'strict'
    if n < 0:
        if not is_text(chunk, mode): return None
        return chunk if hinted or (runs_on and (soft or len(chunk) >= 2)) else None
    if n == 0 or any(chunk[n:]): return None
    if not is_text(chunk[:n], mode): return None
    if not (hinted or soft) and n < 2 and len(chunk) in (2, 4): return None      # more likely a number
    return chunk[:n]


def cint(v, size, unsigned):
    if size == 1: return str(v if unsigned or v < 0x80 else v - 0x100)
    if size == 2:
        if unsigned: return str(v) + ('U' if v > 0x7fff else '')
        if v == 0x8000: return '0x8000'
        return str(v if v < 0x8000 else v - 0x10000)
    if unsigned: return f'{v}UL' if v > 0x7fffffff else f'{v}L' if v > 0x7fff else str(v)
    if v == 0x80000000: return '0x80000000L'
    s = v if v < 0x80000000 else v - 0x100000000
    return str(s) if -0x8000 < s <= 0x7fff else f'{s}L'


def cfloat(b):
    """Shortest decimal constant that gives back exactly these bytes."""
    fmt = '<f' if len(b) == 4 else '<d'
    v = struct.unpack(fmt, b)[0]
    if math.isnan(v) or math.isinf(v): raise Unsupported('not a number')
    for prec in range(1, 18):
        s = '%.*g' % (prec, v)
        try:
            if struct.pack(fmt, float(s)) == bytes(b): break
        except OverflowError: pass
    else: raise Unsupported('no decimal form')
    r = repr(float(s))                      # 100.0 rather than 1e+02
    if struct.pack(fmt, float(r)) == bytes(b) and len(r) <= len(s) + 4: s = r
    if not re.search(r'[.e]', s): s += '.0'
    return s


def is_char(n):
    return n['k'] == 'int' and n['size'] == 1


def bytes_only(n):
    """A char or (an array of ...) an array of char."""
    while n['k'] == 'array': n = n['elem']
    return is_char(n)


def flat(n, base=0):
    k = n['k']
    if k == 'int': return [(base, n['size'], 'int')]
    if k == 'ptr': return [(base, 4, 'ptr')]
    if k == 'flt': return [(base, n['size'], 'flt')]
    if k == 'array':
        one = flat(n['elem']); s = n['elem']['size']
        return [(base + i * s + o, sz, kd) for i in range(n['n']) for o, sz, kd in one]
    out = []
    for name, off, m in n['members']:
        if not m.get('pad'): out += flat(m, base + off)
    return out


def wrap(vals, indent='  ', each=False):
    one = '{ ' + ', '.join(vals) + ' }'
    if not each and len(one) <= WIDTH and '\n' not in one: return one
    if each: return '{\n' + ',\n'.join(indent + v.replace('\n', '\n' + indent) for v in vals) + '\n}'
    lines = []; cur = ''
    for v in vals:
        if cur and len(cur) + len(v) + 2 > WIDTH - len(indent): lines.append(cur + ','); cur = v
        else: cur = cur + ', ' + v if cur else v
    lines.append(cur)
    return '{\n' + '\n'.join(indent + l for l in lines) + '\n}'


class DataUnits:
    def __init__(self, gen):
        self.g = gen
        self.users = collections.defaultdict(list)    # (segment, offset) -> the shards' declarations
        self.items = {}                               # segment -> planned objects, in address order
        self.kind = {}                                # (segment, offset) -> 'chars' | 'array' | 'object'
        self.stats = {}
        self.trees = {}
        self.log = []

    # ---- what the code units declare
    def collect(self, used):
        for users in used.values():
            for u in users:
                if u.get('kind') != 'data' or u.get('sh') is None or 'd' not in u or u['addr'][0] != 'int': continue
                key = (u['addr'][1], u['addr'][2])
                if not any(x is u for x in self.users[key]): self.users[key].append(u)

    def spec_node(self, sh, head):
        for w in head:
            if w in sh.typedef_decl:
                d2, dd2, aligned = sh.typedef_decl[w]
                n, unsized = self.tree(sh, d2, dd2, aligned)
                if unsized: raise Unsupported('unsized typedef')
                n = dict(n)
                if n['k'] == 'struct': n['tname'] = w
                return n
        if len(head) == 2 and head[0] == 'struct': return self.tag_node(sh, head[1])
        if any(w not in cdecl.TYPEKW for w in head): raise Unsupported('type ' + ' '.join(head))
        unsigned = 'unsigned' in head
        if 'char' in head: return dict(k='int', size=1, unsigned=unsigned)
        if 'double' in head:
            if 'long' in head: raise Unsupported('long double')
            return dict(k='flt', size=8)
        if 'float' in head: return dict(k='flt', size=4)
        if 'void' in head: raise Unsupported('void object')
        return dict(k='int', size=4 if 'long' in head else 2, unsigned=unsigned)

    def tag_node(self, sh, tag):
        """struct tag: the shard's own definition (with the alignment in force there), else the
        SDK headers' (byte-packed, as the code units compile them)."""
        strip = lambda t: re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
        pat = re.compile(r'\bstruct\s+%s\s*\{' % re.escape(tag))
        aligned = False; found = None
        for kind, text in sh.declstream:
            if kind == 'pp':
                m = re.match(r'#\s*pragma\s+option\b(.*)', text)
                if m:
                    for fl in m.group(1).split():
                        if fl == '-a': aligned = True
                        elif fl == '-a-': aligned = False
                elif 'pack' in text: raise Unsupported('struct %s under #pragma pack' % tag)
            elif kind == 'decl' and pat.search(strip(text)): found = strip(text); break
        if found is None:
            found = strip(getattr(self.g.p, 'header_text', '')); aligned = False
            if not pat.search(found): raise Unsupported('type struct ' + tag)
        at = pat.search(found).start(); i = found.index('{', at); depth = 0
        for j in range(i, len(found)):
            if found[j] == '{': depth += 1
            elif found[j] == '}':
                depth -= 1
                if depth == 0: break
        body = found[i + 1:j]

        def const(m):
            d = re.search(r'^[ \t]*#[ \t]*define[ \t]+%s[ \t]+(\d+)\b' % m.group(1), getattr(self.g.p, 'header_text', ''), flags=re.M)
            return '[' + (d.group(1) if d else m.group(1)) + ']'
        body = re.sub(r'\[\s*([A-Za-z_]\w*)\s*\]', const, body)
        d = Decl('struct %s {%s} wd_object;' % (tag, body))
        n, unsized = self.tree(sh, d, d.decls[0], aligned)
        n = dict(n); n['tname'] = tag; n['tag'] = True
        return n

    def tree(self, sh, d, dd, aligned=False):
        """The layout of one declared object as a tree (the generator's `fields`, with the
        member names kept), and whether its first dimension is left open."""
        text = d.text
        before = [t[3] for t in sig(text[dd['a']:dd['na']])]
        after = text[dd['nb']:dd['b']]
        toks = d.spec_toks
        brace = next((i for i, t in enumerate(toks) if t[3] == '{'), None)
        head = [t[3] for t in (toks if brace is None else toks[:brace])
                if t[3] not in cdecl.STORAGE and t[3] not in cdecl.QUALS and t[3] not in cdecl.MODS]
        if '*' in before or after.strip().startswith(')'):
            plain = before.count('*') == 1 and '(' not in before and not after.strip().startswith(')') and brace is None
            pointee = 'void'
            if plain and 'char' in head: pointee = 'unsigned char' if 'unsigned' in head else 'char'
            node = dict(k='ptr', size=4, pointee=pointee)
            if '(' in before and after.strip().startswith(')'): node['fn'] = True
        elif brace is not None:
            if 'union' in head: raise Unsupported('union')
            depth = 0; body = None
            for j in range(brace, len(toks)):
                if toks[j][3] == '{': depth += 1
                elif toks[j][3] == '}':
                    depth -= 1
                    if depth == 0: body = text[toks[brace][2]:toks[j][1]]; break
            members = []; size = 0
            pad = lambda at: (f'pad_{at:x}', at, dict(k='int', size=1, unsigned=False, pad=True))
            for member in body.split(';'):
                if not member.strip(): continue
                if re.search(r'[:{}]', member): raise Unsupported('member ' + member.strip())
                md = Decl(member + ';')
                for mdd in md.decls:
                    n, unsized = self.tree(sh, md, mdd, aligned)
                    if unsized: raise Unsupported('open member')
                    if aligned and size % 2 and not bytes_only(n): members.append(pad(size)); size += 1
                    members.append((mdd['name'], size, n)); size += n['size']
            if aligned and size % 2: members.append(pad(size)); size += 1
            node = dict(k='struct', size=size, members=members, tname=None)
        else:
            node = self.spec_node(sh, head)
        unsized = False
        dims = re.findall(r'\[([^\]]*)\]', after)
        for i, dim in reversed(list(enumerate(dims))):
            if not dim.strip():
                if i: raise Unsupported('open inner dimension')
                unsized = True; continue
            n = int(eval(dim, {'__builtins__': {}}))
            node = dict(k='array', n=n, elem=node, size=n * node['size'])
        return node, unsized

    def hint_tree(self, u):
        if id(u) in self.trees: return self.trees[id(u)]
        sh, d, dd = u['sh'], u['d'], u['dd']
        res = None
        try:
            node, unsized = self.tree(sh, d, dd)
            if node['size'] <= 0: raise Unsupported('empty')
            try:
                el, size = self.g.fields(sh, d, dd)
            except ValueError as e:
                if 'floating' not in str(e) and 'untyped struct' not in str(e): raise
                el = None
            if el is not None and (size != node['size'] or el != flat(node)): raise Unsupported('layout differs from the generator\'s')
            res = (node, unsized)
        except Exception as e:      # an unreadable declaration only means the bytes stay untyped
            self.log.append(f'{u.get("name")}: declaration not used for the data unit ({type(e).__name__}: {e})')
        self.trees[id(u)] = res
        return res

    # ---- one segment
    def ctx(self, obj):
        g = self.g; segn = obj['data']; seg = g.ne.segs[segn - 1]
        rel = {r['off']: r for r in g.ne.rels if r['seg'] == segn}
        aimed = {r['target'][2] for r in g.ne.rels if r['target'][0] == 'int' and r['target'][1] == segn}
        return dict(obj=obj, segn=segn, data=seg['data'], size=seg['size'], first=obj.get('own_end', 0),
                    rel=rel, relofs=sorted(rel), ext=set(), aimed=aimed)

    def rel_in(self, S, lo, hi):
        """A relocated field that overlaps [lo, hi)?"""
        i = bisect.bisect_left(S['relofs'], lo - 3)
        return i < len(S['relofs']) and S['relofs'][i] < hi

    def zero(self, S, lo, hi):
        return not any(S['data'][lo:hi]) and not self.rel_in(S, lo, hi)

    def valid(self, S, n, at):
        k = n['k']
        if k == 'array':
            s = n['elem']['size']
            if bytes_only(n): return not self.rel_in(S, at, at + n['size'])
            return all(self.valid(S, n['elem'], at + i * s) for i in range(n['n']))
        if k == 'struct': return all(self.valid(S, m, at + off) for _, off, m in n['members'])
        if k == 'ptr':
            if at in S['rel']: return S['rel'][at]['type'] == 3 and not S['rel'][at]['add']
            return self.zero(S, at, at + 4)
        if k == 'flt':
            if self.rel_in(S, at, at + n['size']): return False
            try: cfloat(S['data'][at:at + n['size']])
            except Unsupported: return False
            return True
        return not self.rel_in(S, at, at + n['size'])

    def mark_fn(self, S, n, at):
        """A pointer member is a function pointer if any of its values points into code."""
        k = n['k']
        if k == 'array':
            if bytes_only(n): return
            for i in range(n['n']): self.mark_fn(S, n['elem'], at + i * n['elem']['size'])
        elif k == 'struct':
            for _, off, m in n['members']: self.mark_fn(S, m, at + off)
        elif k == 'ptr' and at in S['rel']:
            t = S['rel'][at]['target']
            if t[0] != 'int' or self.g.ne.segs[t[1] - 1]['code']: n['fn'] = True

    def typed(self, S, pos, nxt, pts, ptset, hard, named):
        """The best typed reading of the object at pos, or (None, char_hint)."""
        g = self.g; segn = S['segn']; size = S['size']
        aligned = getattr(g.p, 'word_aligned_objects', False)
        hints = [h for h in (self.hint_tree(u) for u in self.users.get((segn, pos), ())) if h]
        charhint = any(is_char(n) and unsized or n['k'] == 'array' and is_char(n['elem']) for n, unsized in hints)
        best = None
        for node, unsized in hints:
            plain = bytes_only(node)
            if unsized:
                if is_char(node): continue                       # char x[]: read from the bytes
                i = bisect.bisect_right(named, pos)
                stop = named[i] if i < len(named) else size
                k = 0
                while (k + 1) * node['size'] <= stop - pos and self.valid(S, node, pos + k * node['size']): k += 1
                if not k: continue
                full = dict(k='array', n=k, elem=node, size=k * node['size'])
            else:
                if is_char(node) and charhint: continue          # a char that others see as text
                full = node
            end = pos + full['size']
            if end > size or (not unsized and not self.valid(S, full, pos)): continue
            i = bisect.bisect_right(hard, pos)
            if i < len(hard) and hard[i] < end: continue         # the code names an address inside
            if aligned and pos % 2 and not (full['k'] == 'array' and bytes_only(full)): continue
            score = (not plain, end in ptset or end == size, end == nxt, full['size'])
            if best is None or score > best[0]: best = (score, full)
        if best is None: return None, charhint
        full = copy.deepcopy(best[1])
        self.mark_fn(S, full, pos)
        return full, charhint

    def infer_table(self, S, pos, lim):
        """A table nothing declares, shown by its relocation records: pointers at the same
        offsets of equal records (a command name, its handler and a flag; an item's name, its
        numbers and its routine).  Returns the array, or None."""
        rel = S['rel']; relofs = S['relofs']; data = S['data']
        i = bisect.bisect_left(relofs, pos)
        if i >= len(relofs) or relofs[i] >= lim: return None
        r0 = relofs[i]; best = None
        for P in sorted({relofs[x] - r0 for x in range(i + 1, min(i + 9, len(relofs)))}):
            if r0 - pos >= P: continue
            O = [r - pos for r in relofs[i:bisect.bisect_left(relofs, pos + P)]]
            if any(rel[pos + o]['type'] != 3 or rel[pos + o]['add'] for o in O): continue
            if any(O[x + 1] - O[x] < 4 for x in range(len(O) - 1)) or O[-1] + 4 > P: continue
            Oset = set(O); k = 0; real = 0
            while pos + (k + 1) * P <= lim:
                base = pos + k * P
                rs = relofs[bisect.bisect_left(relofs, base):bisect.bisect_left(relofs, base + P)]
                if any(r - base not in Oset for r in rs): break
                if any(base + o not in rel and any(data[base + o:base + o + 4]) for o in O): break
                k += 1
                if rs: real = k
            if pos + k * P != lim:
                # records with no pointer at all only up to the next object, or one of zeros: the terminator
                k = real + 1 if k > real and not any(data[pos + real * P:pos + (real + 1) * P]) else real
            if real < 3 and not (real == 2 and P >= 8): continue
            if best is None or k * P > best[0] * best[1]: best = (k, P, O)
        if best is None: return None
        k, P, O = best
        members = []; at = 0
        ptr = lambda o: (f'p{o:02x}', o, dict(k='ptr', size=4, pointee='void', infer=True))
        for o in O + [P]:
            if o > at: members += self.gap_members(S, pos, P, k, at, o)
            if o < P: members.append(ptr(o)); at = o + 4
        if len(members) == 1: return dict(k='array', n=k, elem=members[0][2], size=k * P, inferred=True)
        st = dict(k='struct', size=P, members=members, tname=None)
        return dict(k='array', n=k, elem=st, size=k * P, inferred=True)

    def gap_members(self, S, pos, P, k, lo, hi):
        """Members for the bytes between two pointers of a record: text fields every record
        agrees on, then 16-bit numbers."""
        data = S['data']; out = []; at = lo
        while at < hi:
            n = hi - at
            rows = [bytes(data[pos + i * P + at:pos + i * P + hi]) for i in range(k)]
            wlo, whi = 1, n; texts = []
            for c in rows:
                if not any(c): continue
                e = c.find(b'\0')
                if e <= 0 or not is_text(c[:e], 'strict'): wlo = n + 1; break
                z = e
                while z < n and c[z] == 0: z += 1
                wlo = max(wlo, e + 1); whi = min(whi, z); texts.append(e)
            if not (texts and wlo <= whi and n >= 4 and sum(texts) >= 3 * len(texts)): break
            out.append((f'text{at:02x}', at, dict(k='array', n=whi, elem=dict(k='int', size=1, unsigned=False), size=whi)))
            at += whi
        rest = hi - at
        if rest and rest % 2 == 0 and rest <= 16:
            for q in range(at, hi, 2): out.append((f'n{q:02x}', q, dict(k='int', size=2, unsigned=False)))
        elif rest:
            out.append((f'b{at:02x}', at, dict(k='array', n=rest, elem=dict(k='int', size=1, unsigned=True), size=rest)))
        return out

    def target_kind(self, S, t):
        g = self.g
        if t[0] != 'int' or g.ne.segs[t[1] - 1]['code']: return 'code'
        b = g.swallow.get((t[1], t[2]), t[2])
        if b != t[2]: return 'inside'
        own_end = next((o.get('own_end', 0) for o in g.p.objects if o.get('data') == t[1]), 0)
        if t[1] != S['segn'] or b < S['first'] or (S['first'] == 0 and b < own_end): return 'other'
        return self.kind[(t[1], b)]

    def set_pointees(self, S, n, at):
        """An undeclared pointer is a char pointer if all it ever points to is text."""
        k = n['k']
        if k == 'array':
            if bytes_only(n): return
            for i in range(n['n']): self.set_pointees(S, n['elem'], at + i * n['elem']['size'])
        elif k == 'struct':
            for _, off, m in n['members']: self.set_pointees(S, m, at + off)
        elif k == 'ptr' and n.get('infer') and at in S['rel']:
            kind = self.target_kind(S, S['rel'][at]['target'])
            n['pointee'] = 'char' if kind == 'chars' and n.get('seen', 'chars') == 'chars' else 'void'
            n['seen'] = kind if n['pointee'] == 'char' else 'mixed'

    def byte_items(self, S, a, b, hinted, whole=False):
        """Objects for a run of bytes with no pointer in it: text, tables of text, zeros, or numbers."""
        segn = S['segn']; chunk = bytes(S['data'][a:b]); n = b - a
        name = lambda at: f'd{segn:02}_{at:04x}'
        soft = hinted or a in S['aimed']
        runs_on = b < S['size'] and S['data'][b] in TEXT and not self.rel_in(S, b, b + 1)
        if not any(chunk):
            if n == 1 and soft: return [dict(a=a, b=b, name=name(a), kind='str', text=b'')]      # ""
            return [dict(a=a, b=b, name=name(a), kind='zero', chars=hinted)]
        t = text_of(chunk, hinted, soft, runs_on)
        if t is not None: return [dict(a=a, b=b, name=name(a), kind='str', text=t)]
        # several strings one after another: [zeros] (text NUL zeros*)*
        # (the last may be cut short by the next object, which then continues its text)
        pieces = []; i = 0; ok = True
        while ok and i < n:
            j = i
            while j < n and chunk[j] == 0: j += 1
            if j > i and not pieces: pieces.append(('zero', i, j)); i = j; continue
            e = chunk.find(b'\0', i)
            if e < 0: e = n
            if not is_text(chunk[i:e], 'loose' if hinted else 'strict'): ok = False; break
            j = e
            while j < n and chunk[j] == 0: j += 1
            pieces.append(('str', i, j, chunk[i:e])); i = j
        strs = [p for p in pieces if p[0] == 'str']
        open_end = chunk[-1] != 0
        if ok and strs and not hinted:
            # unnamed bytes: short runs of printable values are more likely numbers
            if not soft and sum(len(p[3]) for p in strs) < 2 * len(strs): ok = False
            if open_end and not (runs_on and (soft or len(strs[-1][3]) >= 2)): ok = False
        if ok and len(strs) >= 2:
            w = reduce(math.gcd, [p[1] for p in strs if p[1]] + [n])
            longest = max(len(p[3]) for p in strs)
            if not open_end and w >= 2 and longest < w and n // w >= 2 and any(len(p[3]) < w - 1 for p in strs):
                return [dict(a=a, b=b, name=name(a), kind='strtab', w=w, rows=n // w)]
            if not whole:
                out = []
                for p in pieces:
                    if p[0] == 'zero': out.append(dict(a=a + p[1], b=a + p[2], name=name(a + p[1]), kind='zero', chars=True))
                    else: out.append(dict(a=a + p[1], b=a + p[2], name=name(a + p[1]), kind='str', text=p[3]))
                return out
        if not whole and not hinted:
            out = self.mixed(S, a, b)
            if out: return out
        return [dict(a=a, b=b, name=name(a), kind='raw')]

    def mixed(self, S, a, b):
        """Numbers with text among them (an object's string literals between its constants): cut
        at every NUL-terminated run of at least four characters of plain text, then read what
        lies between two of those as shorter strings if all of it is."""
        segn = S['segn']; chunk = bytes(S['data'][a:b]); n = b - a
        name = lambda at: f'd{segn:02}_{at:04x}'
        cuts = []; i = 0
        while i < n:
            if chunk[i] and (i == 0 or chunk[i - 1] == 0):
                e = chunk.find(b'\0', i)
                if e < 0:
                    if n - i >= 4 and is_text(chunk[i:], 'strict'): cuts.append((i, n, chunk[i:]))
                    break
                if e - i >= 4 and is_text(chunk[i:e], 'strict'): cuts.append((i, e + 1, chunk[i:e])); i = e + 1; continue
            i += 1
        if not cuts or sum(len(c[2]) for c in cuts) * 2 < sum(1 for c in chunk if c): return None
        out = []; at = 0

        def between(lo, hi):
            g = chunk[lo:hi]; res = []; i = 0
            while i < len(g):
                e = g.find(b'\0', i)
                if e <= i or not is_text(g[i:e], 'among'): return self.plain(S, a + lo, a + hi)
                j = e
                while j < len(g) and g[j] == 0: j += 1
                res.append(dict(a=a + lo + i, b=a + lo + j, name=name(a + lo + i), kind='str', text=g[i:e])); i = j
            return res
        for k, (s, e, t) in enumerate(cuts):
            stop = cuts[k + 1][0] if k + 1 < len(cuts) else n
            # zeros after a string are its padding; anything else is the next object
            z = e
            while z < stop and chunk[z] == 0: z += 1
            if s > at: out += between(at, s)
            out.append(dict(a=a + s, b=a + z, name=name(a + s), kind='str', text=t)); at = z
        if at < n: out += between(at, n)
        return out

    def plain(self, S, a, b):
        segn = S['segn']
        kind = 'raw' if any(S['data'][a:b]) else 'zero'
        return [dict(a=a, b=b, name=f'd{segn:02}_{a:04x}', kind=kind, chars=False)]

    def plan(self):
        g = self.g; p = g.p
        used = set()
        for obj in p.objects:
            f = p.out / f'{obj["name"]}.C'
            if obj.get('code') is not None and f.exists():
                used |= set(re.findall(r'\bd\d\d_[0-9a-f]{4}\b', f.read_text(encoding='latin1')))
        for obj in p.objects:
            if obj.get('data') is not None: self.plan_seg(obj, used)

    def plan_seg(self, obj, used):
        g = self.g; S = self.ctx(obj); segn = S['segn']; size = S['size']; first = S['first']; rel = S['rel']
        structs = dict(getattr(g, 'ptr_structs', {}).get(segn, ()))
        pts = sorted(x for x in g.data_points[segn] | {0, first} if first <= x < size and (segn, x) not in g.swallow)
        ptset = set(pts)
        aliases = getattr(g, 'alias_syms', {}); dss = getattr(g, 'ds_syms', {}).get(segn, {})
        hard = sorted(x for x in pts if f'd{segn:02}_{x:04x}' in used or aliases.get((segn, x)) or x in dss or x in structs or x == first)
        relpts = set(rel) | {r + 4 for r in rel}
        hardset = set(hard)
        named = sorted(x for x in pts if x in hardset or x not in relpts)
        # where an undeclared table must end: an address the code names, or one only the shards'
        # maps name (not a pointer's own bounds, not just the target of another pointer)
        aimed = S['aimed']
        ends = sorted(x for x in pts if x in hardset or x not in relpts | aimed)
        aligned = getattr(g.p, 'word_aligned_objects', False)
        items = []; pos = first
        while pos < size:
            i = bisect.bisect_right(pts, pos)
            nxt = pts[i] if i < len(pts) else size
            name = f'd{segn:02}_{pos:04x}'
            if pos in structs:
                assert nxt == structs[pos], (segn, hex(pos), hex(nxt))
                items.append(dict(a=pos, b=nxt, name=name, kind='pstruct')); pos = nxt; continue
            node, charhint = self.typed(S, pos, nxt, pts, ptset, hard, named)
            if (node is None or not any(kd == 'ptr' for _, _, kd in flat(node))) and not (aligned and pos % 2):
                e = bisect.bisect_right(ends, pos)
                tab = self.infer_table(S, pos, ends[e] if e < len(ends) else size)
                if tab is not None and (node is None or tab['size'] > node['size']):
                    node = tab; self.mark_fn(S, node, pos)
            if node is None and pos in rel:
                assert nxt == pos + 4, (segn, hex(pos), nxt - pos)
                node = dict(k='ptr', size=4, pointee='void', bare=True, infer=True)
                self.mark_fn(S, node, pos)
            if node is not None and node['k'] == 'array' and is_char(node['elem']):
                # char x[n]: n bytes read as text
                end = pos + node['size']
                items += self.byte_items(S, pos, end, True, whole=True)
            elif node is not None:
                end = pos + node['size']
                items.append(dict(a=pos, b=end, name=name, kind='typed', node=node))
            else:
                assert not self.rel_in(S, pos, nxt), (segn, hex(pos))
                end = nxt
                items += self.byte_items(S, pos, nxt, charhint)
            for x in pts[i:]:
                if x >= end: break
                g.swallow[(segn, x)] = pos
            pos = end
        for it in items:
            k = it['kind']
            if k == 'typed':
                n = it['node']
                self.kind[(segn, it['a'])] = ('chars' if is_char(n['elem']) and not n['elem'].get('unsigned') else 'array') if n['k'] == 'array' else 'object'
            elif k == 'str': self.kind[(segn, it['a'])] = 'chars'
            elif k == 'zero': self.kind[(segn, it['a'])] = 'chars' if it.get('chars') else 'array'
            elif k == 'pstruct': self.kind[(segn, it['a'])] = 'object'
            else: self.kind[(segn, it['a'])] = 'array'
        self.items[segn] = items

    # ---- C text
    def ctype(self, n, name, T):
        k = n['k']
        if k == 'array': return self.ctype(n['elem'], f'{name}[{n["n"]}]', T)
        if k == 'int':
            base = {1: 'char', 2: 'int', 4: 'long'}[n['size']]
            return ('unsigned ' if n.get('unsigned') else '') + base + ' ' + name
        if k == 'flt': return ('float ' if n['size'] == 4 else 'double ') + name
        if k == 'ptr':
            if n.get('fn'): return f'void (far *{name})()'
            return f'{n["pointee"]} far *{name}'
        members = [self.ctype(m, mname, T) + ';' for mname, off, m in n['members']]
        want = n.get('tname') or T['item'] + '_t'; tn = want; k = 1
        while True:
            if n.get('tag'):
                one = f'struct {tn} {{ ' + ' '.join(members) + ' }'
                body = one if len(one) <= WIDTH else f'struct {tn} {{\n' + '\n'.join('    ' + m for m in members) + '\n}'
                key = 'struct ' + tn
            else:
                one = 'typedef struct { ' + ' '.join(members) + ' } ' + tn
                body = one if len(one) <= WIDTH else 'typedef struct {\n' + '\n'.join('    ' + m for m in members) + '\n} ' + tn
                key = tn
            if T['defs'].get(key, body) == body: break
            k += 1; tn = f'{want}_{k}'
        T['defs'][key] = body
        return f'{key} {name}'

    def target(self, S, t, n):
        """C expression for the address a relocation record names."""
        g = self.g; segn = S['segn']
        if t[0] != 'int' or g.ne.segs[t[1] - 1]['code']:
            if t[0] == 'int':
                fn = g.fn_name.get((t[1], t[2]))
                if fn is None: raise ValueError(f'data segment {segn} points into code {t[1]}:{t[2]:04x}, not a function start')
            else:
                fn = g.p.import_name(t[1], t[2])
            S['ext'].add(f'extern void far {fn}();')
            return fn
        b = g.swallow.get((t[1], t[2]), t[2]); delta = t[2] - b
        tn = f'd{t[1]:02}_{b:04x}'
        own_end = next((o.get('own_end', 0) for o in g.p.objects if o.get('data') == t[1]), 0)
        if t[1] != segn or b < S['first'] or (S['first'] == 0 and b < own_end):
            S['ext'].add(f'extern char far {tn}[];'); kind = 'chars'
        else:
            kind = self.kind[(t[1], b)]
        want = 'void' if n.get('fn') else n['pointee']
        ref = tn if kind != 'object' else '&' + tn
        if delta:
            e = f'{tn} + {delta}' if kind == 'chars' else f'(char far *){ref} + {delta}'
            e = e if want == 'char' else f'({want} far *)({e})'
        elif want == 'void' or (want == 'char' and kind == 'chars'): e = ref
        else: e = f'({want} far *){ref}'
        return f'(void (far *)()){e}' if n.get('fn') else e

    def chars(self, S, at, size, top=False):
        """Initialiser of a char array."""
        chunk = bytes(S['data'][at:at + size])
        if not any(chunk): return '""' if not top else '{0}'
        n = chunk.find(b'\0')
        if n > 0 and not any(chunk[n:]) and is_text(chunk[:n], 'loose'):
            lit = literal(chunk[:n])
            return lit[0] if len(lit) == 1 else '\n    ' + '\n    '.join(lit)
        return wrap([cint(v, 1, False) for v in chunk.rstrip(b'\0')])

    def value(self, S, n, at, top=False):
        k = n['k']; data = S['data']
        if k == 'int': return cint(int.from_bytes(data[at:at + n['size']], 'little'), n['size'], n.get('unsigned'))
        if k == 'flt': return cfloat(data[at:at + n['size']])
        if k == 'ptr':
            if at in S['rel']: return self.target(S, S['rel'][at]['target'], n)
            return '0'
        if k == 'struct':
            if self.zero(S, at, at + n['size']): return '{0}'
            return wrap([self.value(S, m, at + off) for _, off, m in n['members']])
        el = n['elem']
        if is_char(el): return self.chars(S, at, n['size'], top)
        if self.zero(S, at, at + n['size']): return '{0}'
        count = n['n']
        while count > 1 and self.zero(S, at + (count - 1) * el['size'], at + count * el['size']): count -= 1
        vals = [self.value(S, el, at + i * el['size']) for i in range(count)]
        return wrap(vals, each=top and el['k'] in ('struct', 'array'))

    def pstruct(self, S, it):
        """Pointers at odd offsets among other bytes: one packed structure."""
        g = self.g; ne = g.ne; a, b, name = it['a'], it['b'], it['name']; rel = S['rel']; data = S['data']
        members = []; vals = []; pos = a

        def gap(lo, hi):
            chunk = bytes(data[lo:hi]); n = chunk.find(b'\0')
            if not any(chunk) and (hi - lo) % 4 == 0 and members:
                # no value where the neighbours are pointers: null pointers
                for q in range(lo, hi, 4): members.append(f'void (far *p{q:04x})();'); vals.append('0')
            elif n > 0 and not any(chunk[n:]) and is_text(chunk[:n], 'strict'):
                members.append(f'char s{lo:04x}[{hi - lo}];'); vals.append(''.join(literal(chunk[:n])))
            else:
                members.append(f'unsigned char b{lo:04x}[{hi - lo}];')
                vals.append('{0}' if not any(chunk) else '{ ' + ', '.join(f'0x{v:02x}' for v in chunk) + ' }')
        for r in sorted(x for x in rel if a <= x < b):
            if r > pos: gap(pos, r)
            t = rel[r]['target']
            if t[0] == 'int' and not ne.segs[t[1] - 1]['code']:
                members.append(f'void far *p{r:04x};'); vals.append(g.data_target(S['segn'], t, S['ext'], S['first']))
            else:
                members.append(f'void (far *p{r:04x})();'); vals.append(self.target(S, t, dict(fn=True)))
            pos = r + 4
        if b > pos: gap(pos, b)
        return (f'struct {name}_t {{\n    ' + '\n    '.join(members) + '\n};', f'struct {name}_t {name}',
                '{\n  ' + ',\n  '.join(vals) + '\n}')

    def emit(self, obj):
        g = self.g; p = g.p; S = self.ctx(obj); segn = S['segn']; data = S['data']; first = S['first']
        aliases = getattr(g, 'alias_syms', {}); dss = getattr(g, 'ds_syms', {}).get(segn, {})
        T = dict(defs={}, item=None)
        decl = []; body = []; pre = []; have_alias = False
        st = collections.Counter(); sb = collections.Counter()

        def count(cat, it): st[cat] += 1; sb[cat] += it['b'] - it['a']
        for it in self.items[segn]:
            a, b, name, k = it['a'], it['b'], it['name'], it['kind']; n = b - a
            for alias in ([dss[a]] if a in dss else []) + sorted(aliases.get((segn, a), ())):
                # further names of this address: objects of no size
                assert a % 2 == 0
                if not have_alias: body.append('struct wd_alias { int :0; };'); have_alias = True
                body.append(f'struct wd_alias {alias} = {{0}};')
            if k == 'pstruct':
                sdef, d, v = self.pstruct(S, it)
                body.append('/* pointers at odd offsets: one packed structure */\n' + sdef); decl.append(None)
                body.append(f'{d} = {v};'); count('packed structures with pointers', it); continue
            if k == 'typed':
                node = it['node']; T['item'] = name
                self.set_pointees(S, node, a)
                d = self.ctype(node, name, T); v = self.value(S, node, a, top=True)
                if node.get('inferred'):
                    body.append(f'/* {node["n"]} records of {node["elem"]["size"]} bytes: a table the relocation records show'
                                ' (pointers at the same offsets\n * of every record); its members are named for their offsets */')
                if node['k'] == 'ptr': count('pointers', it)
                elif node['k'] in ('int', 'flt'): count('scalars', it)
                elif node['k'] == 'array' and bytes_only(node): count('text tables', it)
                elif any(kd == 'ptr' for _, _, kd in flat(node)): count('pointer tables', it)
                else: count('typed tables and structures', it)
            elif k == 'str':
                t = it['text']; lit = literal(t)
                d = f'char {name}[{n}]'
                v = ' ' + lit[0] if len(lit) == 1 else '\n' + '\n'.join('    ' + l for l in lit)
                decl.append(f'extern {d};')
                more = '      /* no terminator: the text runs on into the next object */' if len(t) == n else ''
                body.append(f'char {name}[{"" if len(t) + 1 == n else n}] ={v};{more}'); count('strings', it); continue
            elif k == 'strtab':
                w, rows = it['w'], it['rows']
                d = f'char {name}[{rows}][{w}]'
                last = max(i for i in range(rows) if any(data[a + i * w:a + (i + 1) * w]))
                v = wrap([self.chars(S, a + i * w, w) for i in range(last + 1)], each=True); count('text tables', it)
            elif k == 'zero':
                d = f'{"char" if it.get("chars") else "unsigned char"} {name}[{n}]'; v = '{0}'; count('zero runs', it)
            else:
                d = f'unsigned char {name}[{n}]'
                chunk = bytes(data[a:b]); kept = chunk.rstrip(b'\0')
                if len(chunk) - len(kept) < 8: kept = chunk
                rows = [', '.join(f'0x{x:02x}' for x in kept[j:j + 16]) for j in range(0, len(kept), 16)]
                v = '{\n  ' + ',\n  '.join(rows) + '\n}'; count('opaque bytes', it)
                if n in (4, 8) and (a % 2 or it.get('fp')):
                    try:
                        c = cfloat(chunk)
                        if len(c) <= 8 and c not in ('0.0',):
                            body.append(f'/* the {"float" if n == 4 else "double"} constant {c} of the code'
                                        + (', at an odd address (a typed object would be moved to an even one)' if a % 2 else '') + ' */')
                    except Unsupported: pass
            decl.append(f'extern {d};'); body.append(f'{d} ={v if v.startswith(chr(10)) else " " + v};')
        size = S['size']; rel = S['rel']
        L = [f'/* {obj["dname"]}.C: generated by gen/wholedll.py (gen/datafmt.py).  Do not edit.',
             f' * Data segment {segn} of the original ({size} bytes, {len(rel)} pointers), as typed C definitions:',
             ' * text as string literals, numbers and tables with the types the code units give them,',
             ' * pointers by the name of their target.  Each object is named for its offset. */']
        if first: L.insert(2, f' * Offsets 0000-{first:04X} are defined by {obj["name"]}.C, which names them before it defines them.')
        types = [text + ';' for text in T['defs'].values()]
        L += sorted(S['ext']) + types + [d for d in decl if d] + [''] + body
        (p.out / f'{obj["dname"]}.C').write_text('\n'.join(L) + '\n', encoding='latin1')
        self.stats[obj['dname']] = dict(size=size - first, items=dict(st), bytes=dict(sb))

    def report(self):
        """DATA.LOG: what each data unit is made of."""
        cats = ['strings', 'text tables', 'scalars', 'pointers', 'pointer tables', 'typed tables and structures',
                'zero runs', 'packed structures with pointers', 'opaque bytes']
        L = []; ti = collections.Counter(); tb = collections.Counter()
        for unit, s in self.stats.items():
            L.append(f'{unit}: {s["size"]} bytes')
            for c in cats:
                if s['items'].get(c): L.append(f'    {c:32} {s["items"][c]:6} objects {s["bytes"][c]:7} bytes')
                ti[c] += s['items'].get(c, 0); tb[c] += s['bytes'].get(c, 0)
        L.append(f'all data units: {sum(s["size"] for s in self.stats.values())} bytes')
        for c in cats:
            if ti[c]: L.append(f'    {c:32} {ti[c]:6} objects {tb[c]:7} bytes')
        L += [''] + self.log
        (self.g.p.out / 'DATA.LOG').write_text('\n'.join(L) + '\n')
        return L

"""Apply the Casino naming/style catalog before compilation, without changing literals.

The catalog is local and versioned with the generator.  No sibling source or private
registration data is needed to rebuild.  Names are changed as C tokens, never strings.
"""
import json
import re
from pathlib import Path
import sys
import subprocess

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'gen'))
from cdecl import Decl
from csplit import tokens

# Quoted text and comments are indivisible; preprocessor identifiers are still words.
LEX = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|/\*.*?\*/|//[^\n]*|\b[A-Za-z_]\w*\b', re.S)
SCOPES = {'01a':'core','02a':'commands','03a':'cards','04a':'house','05a':'betting',
          '06a':'display','07a':'ranking','08a':'scheduler','08b':'digest',
          '09a':'text','10a':'library','11a':'dates','11b':'users'}


def snake(name):
    name = re.sub(r'^(?:Cas|P\d+)', '', name)
    name = re.sub(r'([a-z0-9])([A-Z])', r'\1_\2', name).lower()
    return name


def annotate_records(text):
    """Measure packed BC31 members, including arrays and far function pointers.

    Fail closed on a new declaration shape rather than publishing a guessed offset.
    Multi-declarator fields are split without reordering their declarations.
    """
    sizes = {'int':2, 'short':2, 'unsigned':2, 'signed':2, 'long':4,
             'float':4, 'double':8, 'char':1}
    for m in re.finditer(r'typedef (?:signed |unsigned )?(short|long) (\w+);',text):
        sizes[m[2]] = sizes[m[1]]
    pattern = r'((?:typedef )?struct\s+(\w+)\s*\{)([^{}]*)(\}[^;]*;)'
    record_index = [0]
    def record(m):
        record_index[0] += 1
        offset=0; fields=[]; checks=[]
        for raw in m[3].split(';'):
            raw=raw.strip()
            if not raw: continue
            d=Decl(raw+';')
            for item in d.decls:
                field=d.single(item)
                if '*' in item['text']: size=4
                else:
                    typ=re.sub(r'\b(?:const|volatile|unsigned|signed|struct)\b','',d.spec).strip()
                    size=sizes.get(typ or 'int')
                    if size is None: raise ValueError('Unknown packed field type: '+field)
                for expr in re.findall(r'\[([^]]+)\]',item['text']):
                    if not re.fullmatch(r'[0-9a-fA-FxX+*() /-]+',expr): raise ValueError(expr)
                    size *= int(eval(expr, {'__builtins__':{}}, {}))
                fields.append(f'    {field:<48} /* +0x{offset:02X} */')
                checks.append(f'typedef char layout_{record_index[0]}_{len(checks)}[(offsetof(struct {m[2]}, {item["name"]})==0x{offset:X})?1:-1];')
                offset+=size
        sizes[m[2]]=offset
        tail=re.match(r'\}\s*(\w+)\s*;',m[4])
        if tail:sizes[tail[1]]=offset
        checks.append(f'typedef char layout_{record_index[0]}_size[(sizeof(struct {m[2]})==0x{offset:X})?1:-1];')
        return m[1]+'\n'+'\n'.join(fields)+'\n'+m[4]+'\n'+'\n'.join(checks)
    return '#include <stddef.h>\n'+re.sub(pattern,record,text)


def apply():
    catalog=json.loads((HERE/'human_names.json').read_text())
    names=catalog['identifiers'].copy(); addresses=catalog['addresses']
    # Per-shard declarations are typed views, not additional objects.  Their readable
    # scope suffix keeps intentionally different prototypes distinct (sic).
    maps={}
    for tag in SCOPES:
        sid='part'+tag[:2]
        raw=json.loads((HERE/'../../src'/f'{sid}_map.json').read_text())['symbols']
        maps[tag]={k.lstrip('_'):v for k,v in raw.items()}
    texts={p:p.read_text('latin1') for p in [*(HERE.glob('L[234].C')),*(HERE.glob('D[578].C'))]}
    words=set()
    for text in texts.values():
        words.update(m[0] for m in LEX.finditer(text) if re.fullmatch(r'[A-Za-z_]\w*',m[0]))
    used=set(names.values())
    for word in sorted(words):
        if word in names:continue
        match=re.fullmatch(r'(.*?)__p(\d\d[a-z])',word)
        if match:
            stem,tag=match.groups(); addr=maps[tag].get(stem)
            key=f'{addr["segment"]}:{addr["offset"]:04x}' if addr and 'segment' in addr else ''
            base=addresses.get(key,names.get(stem,stem))
            base=re.sub(r'^(?:p\d+_|cas_)','',base)
            if re.search(r'^(?:sub_|[0-9a-f]{4}$|s[0-9a-f]{3,4}$)',base):
                raise ValueError('Unresolved typed view '+word)
            suffix='__'+SCOPES[tag]
            name=base[:31-len(suffix)]+suffix; n=2
            while name in used:
                suffix='__'+SCOPES[tag]+f'_view{n}'
                name=base[:31-len(suffix)]+suffix; n+=1
            names[word]=name;used.add(name)
        else:
            match=re.fullmatch(r'p(\d\d[a-z])_(\w+)',word)
            if match:names[word]=SCOPES[match[1]]+'_'+snake(match[2])
    def rename(text):
        return LEX.sub(lambda m:names.get(m[0],m[0]),text)
    # Preserve a readable audit trail for every surviving branch and every function.
    for path,text in texts.items():
        text=rename(text)
        # The ranking view stores table roles; the two hand views store a user/table.
        text=text.replace('int state, a, b, c;', 'int state, dealer_user, opener, turn;')
        text=re.sub(r'(\.room->)([abc])\b', lambda m:m[1]+{'a':'dealer_user','b':'opener','c':'turn'}[m[2]],text)
        text=text.replace('int a,b,index,count;', 'int user,table,cur,count;')
        text=re.sub(r'->(a|b|index)\b', lambda m:'->'+{'a':'user','b':'table','index':'cur'}[m[1]],text)
        text=text.replace('int state,first,opener,current;', 'int state,dealer_user,opener,current;')
        text=text.replace('((tbl__betting)tbl)->first', '((tbl__betting)tbl)->dealer_user')
        # BC31 normally shares these command exits even when written as returns.
        def command_returns(m):
            body=m[0]
            address=re.match(r'/\* 2:([0-9A-F]{4}) ',body)[1]
            retained=address in ('1AD6','1BBD','1F0F','20DA','24AC')
            def branch(m):
                if not retained and m[1]=='done':
                    return 'return 1;'
                return m[0]
            body=re.sub(r'\bgoto (done|handled);',branch,body)
            for label in ('done','handled'):
                if not re.search(r'\bgoto '+label+r'\b',body):
                    body=re.sub(r'\b'+label+r':\s*','',body)
            return body
        text=re.sub(r'/\* 2:[0-9A-F]{4}  [^\n]*\*/.*?(?=/\* [234]:[0-9A-F]{4}  |\Z)',
                    command_returns, text, flags=re.S)
        def block(m):
            seg,off=int(m[1]),int(m[2],16)
            name=addresses[f'{seg}:{off:04x}']
            if name.startswith('cmd_'): description='Handle the '+name[4:].upper()+' command.'
            elif name.startswith('is_'):
                description='Test '+name[3:].replace('_',' ')+'.'
            elif name.startswith('may_'):
                description='Test whether the player may '+name[4:].replace('_',' ')+'.'
            elif name.startswith('in_'):
                description='Test membership in the '+name[3:].replace('_',' ')+'.'
            else: description=name.replace('__',' ').replace('_',' ').capitalize()+'.'
            description={
                'init__casino':'Open the Casino, load its options, and start the table timers.',
                'cas_sttrou':'Dispatch input for the current Casino state.',
                'load_actions':'Load the action words and their two audience messages.',
                'load_dealers':'Load the names, genders, and skill levels of the house players.',
                'run_tables':'Advance each table whose house player is ready to act.',
                'tick_every_second':'Advance player timers and send delayed prompts.',
                'rank_hand':'Find the best poker category and its tie-breaking cards.',
                'settle_round':'Compare the remaining hands and pay out the pot.',
                'house_discards':'Choose which cards the artificial player will replace.',
                'house_bets':'Choose an opening bet, call, raise, or fold for the house.',
                'integer_sqrt':'Return the integer square root, using the original search order.',
                'show_product_line':'Show the Casino version and product status at start-up.',
                "user_location":"Describe the user's module or menu location.",
                "spr2":"Format text into the library's rotating buffer.",
                'vspr2':'Format an argument list into the next rotating buffer.',
                'rotr16':"Keep the vendor's 32-bit carry mask on a 16-bit value (sic).",
                'rotl16':"Test the vendor's bit-31 carry mask before shifting a 16-bit value (sic).",
                'rotr8':"Keep the vendor's 32-bit carry mask on an 8-bit value (sic).",
                'rotl8':"Keep the vendor's truncated carry mask on an 8-bit value (sic).",
            }.get(name,description)
            return f'/*\n * {description}\n * Original address: {seg:04X}:{off:04X}.\n */'
        text=re.sub(r'/\* ([234]):([0-9A-F]{4})  \([^\n]*\) \*/',block,text)
        text=text.replace('/* Discarded expressions preserve Borland register-use scoring. */',
                          '/* Keep the discarded reads: BC31 register-use scoring changes otherwise (sic). */')
        text=text.replace('no terminator: the text runs on into the next object',
                          'The text continues in the following object; omit the terminator (sic)')
        text=re.sub(r'\bgoto\s+(\w+)\s*;',r'goto \1; /* Keep BC31 shared-tail layout (sic). */',text)
        text=annotate_records(text)
        if path.name.startswith('L'):
            start=text.index('/*\n * ')
            header=path.with_suffix('.H')
            header.write_text(text[:start],encoding='latin1')
            text=f'/* Casino: generated from the local naming catalog. */\n#include "{header.name}"\n\n'+text[start:]
        path.write_text(text,encoding='latin1')
    functions=json.loads((HERE/'FUNCTIONS.JSON').read_text())
    renamed_functions={names.get(k,k):v for k,v in functions.items()}
    assert len(renamed_functions)==len(functions)==260, 'Function names must remain unique'
    (HERE/'FUNCTIONS.JSON').write_text(json.dumps(renamed_functions,indent=2)+'\n')
    path=HERE/'LOGCAS.DEF'
    text=path.read_text()
    for old,new in catalog['identifiers'].items():
        text=text.replace('=_'+old.upper()+'\n','=_'+new.upper()+'\n')
    path.write_bytes(text.replace('\n','\r\n').encode())
    format_sources()

def format_sources():
    lexer=re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|/\*.*?\*/|//[^\n]*|[^\s]',re.S)
    def significant(text):
        return [m[0] for m in lexer.finditer(text) if not m[0].startswith(('/*','//'))]
    for path in [*(HERE.glob('L[234].C')),*(HERE.glob('L[234].H')),*(HERE.glob('D[578].C'))]:
        text=path.read_text('latin1')
        protected=text
        for kind,a,b in reversed(list(tokens(text))):
            if kind=='pp': protected=protected[:a]+'// clang-format off\n'+protected[a:b]+'\n// clang-format on\n'+protected[b:]
        formatted=subprocess.run(['clang-format','--style=file',f'--assume-filename={path}'],
                                 input=protected.encode('latin1'),stdout=subprocess.PIPE,check=True).stdout.decode('latin1')
        formatted=re.sub(r'(?m)^// clang-format (?:off|on)\n','',formatted)
        assert [text[a:b] for k,a,b in tokens(text) if k=='pp']==[formatted[a:b] for k,a,b in tokens(formatted) if k=='pp'], 'Formatter changed a preprocessor directive'
        assert significant(text)==significant(formatted), 'Formatter changed C tokens'
        path.write_text(formatted,encoding='latin1')

if __name__=='__main__': apply()

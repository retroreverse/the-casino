"""Build SFACAS.DLL (The Casino for Worldgroup NT, 1.00) from src/.

    python3 -I tools/build.py            clean rebuild and comparison with ref/SFACAS.DLL
    python3 -I tools/build.py compile    only compile src/*.C to obj/

Borland C++ 5.0 (BCC32, TLINK32) and its run-time library under Wine, in private prefixes of
this folder.  TLINK32 runs under libfaketime, for the date it writes in the PE header.
"""
import datetime
import hashlib
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC, OBJ, OUT = ROOT.parent / 'src', ROOT / 'obj', ROOT / 'out'
PREFIX = ROOT / 'wineprefix'
DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC = DEDOS / 'research/nt-gsbl/toolchain/BC50'
TLIB = DEDOS / 'research/nt-gsbl/toolchain/BC5/BIN/TLIB.EXE'
SDK = DEDOS / 'research/elwynor-rebuilds/ezeglobs/build/nt-sdk'
FAKETIME = DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'
TOOLS = {  # the February 1996 compiler
    BC / 'BIN/bcc32.exe': '30740914bef525244166b5920cb404f27b3f7ef875c091f1088d8b47ac491ee5',
}
REF = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'reconstructions/casino-decomp/build/whole-dll-nt/ref/SFACAS.DLL'
REFSHA = 'a91917ea94382409511fdcd7a536ecc13b1c70a77493d26682740a4711c3d251'
LINKED = datetime.datetime(1998, 1, 22, 12, 15, 26)     # the TimeDateStamp of SFACAS.DLL

FLAGS = ['-DGCWINNT'] + '-w- -c -3 -Od -k- -K -d'.split()
MODULE = ['SFACAS']
RUNTIME = ['xxa', 'xxv', 'matherr', 'matherrl', 'libmain']      # members of CW32MTI.LIB
LIBRARY = ['DATETIME', 'ROTATE', 'REPROMPT', 'ERRMSG', 'SHA', 'PRODUCT', 'SHOWFILE', 'PROMPT', 'RANDOM',
           'REGCHECK', 'ANSIRSTR', 'REGLABEL', 'MSGUTIL', 'SPR2']


def win(path):
    return 'Z:' + str(path).replace('/', '\\')


def environment(**more):
    env = dict(os.environ, DISPLAY='', WINEDEBUG='-all', WINEPREFIX=str(PREFIX), TZ='UTC')
    env.update(more)
    return env


def run(command, log, env=None, cwd=ROOT):
    with log.open('wb') as out:     # a file: Wine's services would keep a pipe open for good
        done = subprocess.run([str(c) for c in command], cwd=cwd, env=env or environment(),
                              stdout=out, stderr=subprocess.STDOUT, timeout=300)
    text = log.read_bytes().decode('latin1')
    if done.returncode or 'Error' in text or 'Fatal' in text:
        raise SystemExit(f'{log.name}:\n{text[-3000:]}')
    return text


def prepare():
    for path, digest in TOOLS.items():
        assert hashlib.sha256(path.read_bytes()).hexdigest() == digest, path
    if not (PREFIX / 'system.reg').exists():
        OUT.mkdir(exist_ok=True)
        run(['wineboot', '-u'], OUT / 'WINEBOOT.LOG')


def server(env, *options):
    """wineserver of WINEPREFIX, which is this folder's: -p keeps it running, -k ends it."""
    if '-k' in options:
        subprocess.run(['wineserver', '-k'], env=env, stderr=subprocess.DEVNULL)
        return
    subprocess.Popen(['wineserver', *options], env=env, stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1)


def compile_units(names):
    OBJ.mkdir(exist_ok=True)
    for name in names:
        run(['wine', BC / 'BIN/bcc32.exe', *FLAGS, '-I' + win(SRC),
             '-o' + win(OBJ / f'{name}.OBJ'), win(SRC / f'{name}.C')], OBJ / f'{name}.LOG')


def runtime_members():
    library = OBJ / 'CW32MTI.LIB'
    shutil.copyfile(BC / 'LIB/cw32mti.lib', library)
    for name in RUNTIME:
        run(['wine', TLIB, 'CW32MTI.LIB', '*' + name], OBJ / f'{name}.LOG', cwd=OBJ)
        assert list(OBJ.glob(name + '.[oO][bB][jJ]')), name
    return library


def member(name):
    return next(iter(OBJ.glob(name + '.[oO][bB][jJ]')))


def link():
    OUT.mkdir(exist_ok=True)
    library = runtime_members()
    objects = [BC / 'LIB/C0D32.OBJ'] + [member(n) for n in MODULE + RUNTIME + LIBRARY]
    libraries = [library, BC / 'LIB/IMPORT32.LIB', SDK / 'wgserver.lib', SDK / 'galgsbl.lib']
    response = OUT / 'LINK.RSP'
    response.write_text(' '.join([
        '-V3.10 -Tpd -ap -m', '-L' + win(BC / 'LIB'), ' '.join(map(win, objects))])
        + f",{win(OUT / 'SFACAS.DLL')},{win(OUT / 'SFACAS.MAP')},"
        + ' '.join(map(win, libraries)) + f",{win(ROOT / 'src/SFACAS.DEF')}\n")
    server(environment(), '-k')
    fake = environment(LD_PRELOAD=str(FAKETIME), FAKETIME=LINKED.strftime('%Y-%m-%d %H:%M:%S'),
                       FAKETIME_DONT_FAKE_MONOTONIC='1')
    server(fake, '-p')
    try:
        run(['wine', BC / 'BIN/tlink32.exe', '@' + win(response)], OUT / 'LINK.LOG', fake)
    finally:
        server(fake, '-k')


def compare():
    ours, ref = (OUT / 'SFACAS.DLL').read_bytes(), REF.read_bytes()
    assert hashlib.sha256(ref).hexdigest() == REFSHA
    print(f'size {len(ours)}  sha256 {hashlib.sha256(ours).hexdigest()}')
    status = subprocess.run(['cmp', '-s', str(OUT / 'SFACAS.DLL'), str(REF)]).returncode
    print(f'cmp -s exit {status}')
    return status


def main():
    prepare()
    if sys.argv[1:2] == ['compile']:
        compile_units(sys.argv[2:] or MODULE + LIBRARY)
        return 0
    server(environment(), '-p')
    shutil.rmtree(OBJ, ignore_errors=True)
    for path in OUT.glob('*'):
        path.unlink()
    compile_units(MODULE + LIBRARY)
    link()
    return compare()


if __name__ == '__main__':
    sys.exit(main())

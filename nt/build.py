#!/usr/bin/env python3
"""Build SFACAS.DLL (The Casino 1.00, Worldgroup 3.x NT) from ../src/.

Usage:
    python3 build.py            clean rebuild, link, and SHA-256 / cmp verification
    python3 build.py compile    only compile ../src/*.C to obj/

Uses Borland C++ 5.0 (BCC32, TLINK32) under Wine in a private .wine prefix.
When libfaketime is available, TLINK32 pins the PE TimeDateStamp to match the
original shipping SFACAS.DLL (1998-01-22 12:15:26 UTC) for byte-exact verification.
"""
import datetime
import hashlib
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT.parent / 'src'
OBJ = ROOT / 'obj'
OUT = ROOT / 'out'
PREFIX = ROOT / '.wine'

WORKSPACE = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC50 = Path(os.environ.get('BC50', WORKSPACE / 'research/nt-gsbl/toolchain/BC50'))
BC5 = Path(os.environ.get('BC5', WORKSPACE / 'research/nt-gsbl/toolchain/BC5'))
TLIB = Path(os.environ.get('TLIB', BC5 / 'BIN/TLIB.EXE'))
WG3_LIB = Path(os.environ.get('WG3_LIB', WORKSPACE / 'research/elwynor-rebuilds/ezeglobs/build/nt-sdk'))
FAKETIME = Path(os.environ.get(
    'FAKETIME_LIB',
    WORKSPACE / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1',
))
REF_DLL = Path(os.environ.get(
    'REF_DLL',
    WORKSPACE / 'reconstructions/casino-decomp/build/whole-dll-nt/ref/SFACAS.DLL',
))

REF_SHA256 = 'a91917ea94382409511fdcd7a536ecc13b1c70a77493d26682740a4711c3d251'
LINKED = datetime.datetime(1998, 1, 22, 12, 15, 26)

FLAGS = ['-DGCWINNT', '-w-', '-c', '-3', '-Od', '-k-', '-K', '-d']
MODULE = ['SFACAS']
RUNTIME = ['xxa', 'xxv', 'matherr', 'matherrl', 'libmain']
LIBRARY = [
    'DATETIME', 'ROTATE', 'REPROMPT', 'ERRMSG', 'SHA', 'PRODUCT', 'SHOWFILE',
    'PROMPT', 'RANDOM', 'REGCHECK', 'ANSIRSTR', 'REGLABEL', 'MSGUTIL', 'SPR2',
]


def win(path: Path) -> str:
    return 'Z:' + str(path.resolve()).replace('/', '\\')


def wine_env(**more) -> dict:
    env = dict(
        os.environ,
        DISPLAY='',
        SDL_VIDEODRIVER='dummy',
        SDL_AUDIODRIVER='dummy',
        WINEDEBUG='-all',
        WINEDLLOVERRIDES='winemenubuilder.exe=d;winedbg.exe=d',
        WINEPREFIX=str(PREFIX),
        TZ='UTC',
    )
    env.update(more)
    return env


def run_wine(cmd, log_path: Path, env=None, cwd: Path = ROOT) -> str:
    with log_path.open('wb') as out:
        proc = subprocess.run(
            ['timeout', '60'] + [str(c) for c in cmd],
            cwd=cwd,
            env=env or wine_env(),
            stdin=subprocess.DEVNULL,
            stdout=out,
            stderr=subprocess.STDOUT,
            timeout=90,
        )
    text = log_path.read_bytes().decode('latin1', errors='replace')
    if proc.returncode != 0 or re.search(r'^\s*(Error|Fatal)\b', text, re.M):
        raise SystemExit(f'{log_path.name}: exit {proc.returncode}\n{text[-3000:]}')
    return text


def wineserver(env: dict, *options):
    if '-k' in options:
        subprocess.run(['wineserver', '-k'], env=env, stderr=subprocess.DEVNULL)
        return
    subprocess.Popen(
        ['wineserver', *options],
        env=env,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        start_new_session=True,
    )
    time.sleep(1)


def select_bc() -> Path:
    if (BC50 / 'BIN/bcc32.exe').exists():
        return BC50
    return BC5


def ensure_prefix():
    PREFIX.mkdir(parents=True, exist_ok=True)
    if not (PREFIX / 'system.reg').exists():
        OUT.mkdir(parents=True, exist_ok=True)
        run_wine(['wineboot', '-u'], OUT / 'WINEBOOT.LOG')


def compile_units(bc: Path, names):
    OBJ.mkdir(parents=True, exist_ok=True)
    bcc32 = bc / 'BIN/bcc32.exe'
    if not bcc32.exists():
        bcc32 = bc / 'BIN/BCC32.EXE'
    for name in names:
        run_wine(
            ['wine', bcc32, *FLAGS, '-I' + win(SRC),
             '-o' + win(OBJ / f'{name}.OBJ'), win(SRC / f'{name}.C')],
            OBJ / f'{name}.LOG',
        )


def runtime_members(bc: Path) -> Path:
    library = OBJ / 'CW32MTI.LIB'
    src_lib = bc / 'LIB/cw32mti.lib'
    if not src_lib.exists():
        src_lib = bc / 'LIB/CW32MTI.LIB'
    shutil.copyfile(src_lib, library)
    for name in RUNTIME:
        run_wine(['wine', TLIB, 'CW32MTI.LIB', '*' + name], OBJ / f'{name}.LOG', cwd=OBJ)
        assert list(OBJ.glob(name + '.[oO][bB][jJ]')), name
    return library


def member(name: str) -> Path:
    return next(iter(OBJ.glob(name + '.[oO][bB][jJ]')))


def link(bc: Path):
    OUT.mkdir(parents=True, exist_ok=True)
    library = runtime_members(bc)
    c0d32 = bc / 'LIB/C0D32.OBJ'
    if not c0d32.exists():
        c0d32 = bc / 'LIB/c0d32.obj'
    import32 = bc / 'LIB/IMPORT32.LIB'
    if not import32.exists():
        import32 = bc / 'LIB/import32.lib'
    tlink32 = bc / 'BIN/tlink32.exe'
    if not tlink32.exists():
        tlink32 = bc / 'BIN/TLINK32.EXE'

    objects = [c0d32] + [member(n) for n in MODULE + RUNTIME + LIBRARY]
    libraries = [library, import32, WG3_LIB / 'wgserver.lib', WG3_LIB / 'galgsbl.lib']
    response = OUT / 'LINK.RSP'
    response.write_text(
        ' '.join(['-V3.10 -Tpd -ap -m', '-L' + win(bc / 'LIB'), ' '.join(map(win, objects))])
        + f",{win(OUT / 'SFACAS.DLL')},{win(OUT / 'SFACAS.MAP')},"
        + ' '.join(map(win, libraries))
        + f",{win(ROOT / 'src/SFACAS.DEF')}\n"
    )

    wineserver(wine_env(), '-k')
    if FAKETIME.exists():
        env = wine_env(
            LD_PRELOAD=str(FAKETIME),
            FAKETIME=LINKED.strftime('%Y-%m-%d %H:%M:%S'),
            FAKETIME_DONT_FAKE_MONOTONIC='1',
        )
    else:
        env = wine_env()
    wineserver(env, '-p')
    try:
        run_wine(['wine', tlink32, '@' + win(response)], OUT / 'LINK.LOG', env=env)
    finally:
        wineserver(env, '-k')


def verify() -> int:
    dll = OUT / 'SFACAS.DLL'
    if not dll.exists():
        raise SystemExit(f'Expected output DLL not found: {dll}')
    ours = dll.read_bytes()
    digest = hashlib.sha256(ours).hexdigest()
    print(f'BUILT NT DLL: {dll} ({len(ours)} bytes, sha256={digest})')
    if REF_DLL.exists():
        ref_bytes = REF_DLL.read_bytes()
        assert hashlib.sha256(ref_bytes).hexdigest() == REF_SHA256, f'Unexpected ref SHA256: {REF_DLL}'
        rc = subprocess.run(['cmp', '-s', str(dll), str(REF_DLL)]).returncode
        print(f'cmp -s exit {rc}')
        return rc
    if FAKETIME.exists() and (BC50 / 'BIN/bcc32.exe').exists():
        if digest != REF_SHA256:
            print(f'ERROR: SHA-256 mismatch (expected {REF_SHA256})', file=sys.stderr)
            return 1
        print('SHA-256 matches original SFACAS.DLL (byte-exact)')
    return 0


def main() -> int:
    bc = select_bc()
    ensure_prefix()
    if sys.argv[1:2] == ['compile']:
        compile_units(bc, sys.argv[2:] or MODULE + LIBRARY)
        return 0
    wineserver(wine_env(), '-p')
    try:
        shutil.rmtree(OBJ, ignore_errors=True)
        for path in OUT.glob('*'):
            if path.is_file():
                path.unlink()
        compile_units(bc, MODULE + LIBRARY)
        link(bc)
    finally:
        wineserver(wine_env(), '-k')
    return verify()


if __name__ == '__main__':
    sys.exit(main())

"""Build SFACAS.DLL (The Casino 1.05, Worldgroup 3 DOS) from SRC/, headless.

    python3 build.py            clean rebuild, link, cmp with the released DLL; exit 0 only if identical
    python3 build.py compile    only compile SRC/*.C (or: compile NAME ...)

Borland C++ 5.0 BCC, TASM 4.0, IMPLIB and TLINK 7.1 under dosbox-staging.  Everything is made in
work/, which is deleted first; the DLL is exactly what TLINK wrote.
"""
import io, os, shutil, subprocess, sys, time, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, WORK, REF = HERE.parent / 'src', HERE / 'work', HERE / 'ref'
RESEARCH = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research'
SDK = Path.home().joinpath('agent/wgmod/wg312-recovery/older-cd/dos/unpacked/GALSRC')  # WG 3.00 DOS source CD
MOUNTS = {
    'b': RESEARCH / 'dos-ico/toolchain/BC50',           # Borland C++ 5.0: BCC, headers; TASM 4.0
    'i': RESEARCH / 'elwynor-rebuilds/toolchains/borland-5.0-jan96-dod/BC5',   # IMPLIB, TLINK 7.1
    'm': RESEARCH / 'wg313-dos/toolchain/BC5',          # Borland C++ 5.0x: MATHH.LIB
    'p': RESEARCH / 'dos-ico/toolchain/PHAR312',        # Phar Lap 286|DOS-Extender SDK 3.1
    's': SDK / 'SRC__INCDOS.ZIP/INC',                   # Worldgroup 3.00 SDK headers
    'w': WORK,
}
MODULE = ['SFACAS']
LIBRARY = ['DATETIME', 'ROTATE', 'REPROMPT', 'ERRMSG', 'SHA', 'PRODUCT', 'SHOWFILE', 'PROMPT', 'RANDOM',
           'REGCHECK', 'ANSIRSTR', 'SPR2', 'UPTEXT', 'REGLABEL', 'MSGUTIL', 'VSPR2']
UNITS = MODULE + LIBRARY
# GCRULES.MAK, OS=DOS MODEL=P; -g0 lifts its limit on warnings
OPTIONS = ('-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op '
           '-weas -wpin -wamb -wamp -wdef -wnod -w-pro -wstv -wuse -wcln -wsig -wucp -g0').split()

ZIP = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/The Casino'
           '/The Casino - SFACAS 1.05 DOS.zip')
REFSHA = 'e6b8bde23900eac6337f0e0785288f1195f7f7ac3cebfd94111e7f5c6781d6f1'

# The start-up object: TLINK 7.1 needs one with an entry point, and Galacticomm's bc5\lib\c0phdll.obj
# is lost.  This is the reconstruction that the Fazuul and Kyrandia WG 3.00 builds use (see HANDOFF.md).
C0ASM = RESEARCH / 'dos-gsbl-wg3/src96/c0wgdll.asm'
C0ASM_SHA = 'c587051caa0e38f11fb90a87581c01d3baf27420454e570415761a2f93fed540'
C0OBJ_SHA = '3c836cff99db1fd23afefc594c88eae9de8d76b9bb9a150fbab7d2d541deecb9'
FARORDER = ("FARORDER segment word public 'FAR_DATA' ; LLM-RESTORED\n"
            'FARORDER ends                   ; LLM-RESTORED\n')
# Phar Lap's C0PHDLL.OBJ has a public BCC286_EXE in its data; the reference exports it at DGROUP:002C.
C0DATA = "                dw      0,0,0,0,0,0     ; 2Ch\n"
C0NAMED = "        public  BCC286_EXE              ; LLM-RESTORED\nBCC286_EXE      dw      0,0,0,0,0,0     ; 2Ch\n"
C0ASM_TIME = (2026, 12, 11, 8, 38, 56, 0, 0, -1)        # TASM stores it in the object


def put(name, lines):
    (WORK / name).write_text('\r\n'.join(lines) + '\r\n', newline='')


def reference():
    with zipfile.ZipFile(ZIP) as outer, zipfile.ZipFile(io.BytesIO(outer.read('SFACAS.ZIP'))) as inner:
        data = inner.read('SFACAS.DLL')
    assert sha256(data).hexdigest() == REFSHA, 'reference DLL changed'
    REF.mkdir(exist_ok=True)
    (REF / 'SFACAS.DLL').write_bytes(data)
    return data


def put_startup():
    raw = C0ASM.read_bytes()
    assert sha256(raw).hexdigest() == C0ASM_SHA, f'{C0ASM} changed'
    text = raw.decode('ascii').replace('\r\n', '\n')
    assert text.count('_TEXT   ends\n') == 2 and text.count(C0DATA) == 1
    text = text.replace(C0DATA, C0NAMED)
    put('C0WGDLL.ASM', text.replace('_TEXT   ends\n', '_TEXT   ends\n' + FARORDER, 1).removesuffix('\n').split('\n'))
    os.utime(WORK / 'C0WGDLL.ASM', (time.mktime(C0ASM_TIME),) * 2)


def put_def(name):
    """An SDK .DEF with its #ifdef blocks resolved for GCDOS; IMPLIB does not know them."""
    live = [True]; out = []
    for line in (SDK / 'SRC__DLIBDOS.ZIP/DLIB' / name).read_text('cp437').splitlines():
        w = line.split()
        if w[:1] == ['#ifdef']: live.append(live[-1] and w[1] == 'GCDOS')
        elif w[:1] == ['#ifndef']: live.append(live[-1] and w[1] != 'GCDOS')
        elif w[:1] == ['#else']: live[-1] = live[-2] and not live[-1]
        elif w[:1] == ['#endif']: live.pop()
        elif live[-1]: out.append(line.rstrip())
    put(name, out)


def dosbox(lines):
    put('RUN.BAT', ['@echo off', r'path b:\bin;i:\bin'] + lines)
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    env.pop('DISPLAY', None); env.pop('WAYLAND_DISPLAY', None)
    args = ['timeout', '900', 'dosbox-staging', '--noprimaryconf', '--nolocalconf']
    for s in ('output=surface', 'nosound=true', 'cpu_cycles=max', 'memsize=32'): args += ['-set', s]
    for d, p in MOUNTS.items(): args += ['-c', f'mount {d} {p}' + (' -ro' if d != 'w' else '')]
    args += ['-c', 'w:', '-c', 'call RUN.BAT', '-c', 'exit']
    with (WORK / 'dosbox.log').open('w') as f:
        return subprocess.run(args, env=env, stdout=f, stderr=subprocess.STDOUT).returncode


def report(names):
    ok = True
    for n in names:
        p = WORK / (n + '.LOG')
        text = p.read_text('cp437').splitlines() if p.exists() else ['Error: not run']
        bad = [l for l in text if l.lstrip('* ').startswith(('Error', 'Fatal', 'Undefined')) and 'None' not in l]
        warn = [l for l in text if l.startswith('Warning') and 'None' not in l]
        print(f'{n}: {len(bad)} errors, {len(warn)} warnings')
        for l in (bad + warn)[:25]: print('    ' + l)
        ok = ok and not bad
    return ok


def main():
    only = sys.argv[1:2] == ['compile']
    names = (sys.argv[2:] or UNITS) if only else UNITS
    if not only:
        if WORK.exists(): shutil.rmtree(WORK)
        for n in ('SFACAS.DLL', 'SFACAS.MAP'): (HERE / n).unlink(missing_ok=True)
    WORK.mkdir(exist_ok=True)
    shutil.copyfile(HERE / 'SRC/SFACAS.DEF', WORK / 'SFACAS.DEF')
    for p in SRC.iterdir(): shutil.copyfile(p, WORK / p.name)
    put('COMPILE.CFG', OPTIONS + [r'-IW:\;S:\;B:\INCLUDE;P:\INC'])
    put('TURBOC.CFG', []); put('TLINK.CFG', [])
    bat = [f'bcc @COMPILE.CFG {u}.C > {u}.LOG' for u in names]
    if only:
        dosbox(bat)
        return 0 if report(names) else 1
    ref = reference()
    put_startup(); put_def('WGSERVER.DEF'); put_def('GALGSBL.DEF')
    put('BUILD.LNK', [r'C0WGDLL P:\BC4\LIB\FPDMY +'] + [u + ' +' for u in UNITS[:-1]]
        + [UNITS[-1], 'SFACAS.DLL', 'SFACAS.MAP',
           r'P:\BC4\LIB\PHAPI M:\LIB\MATHH WGSERVER GALGSBL /m /n /s /Twd', 'SFACAS.DEF'])
    bat += [f'implib {n}.LIB {n}.DEF > {n}.LOG' for n in ('WGSERVER', 'GALGSBL')]
    bat += ['tasm /m2 C0WGDLL.ASM > TASM.LOG', r'i:\bin\tlink @BUILD.LNK > LINK.LOG',
            'if errorlevel 1 goto end', 'echo ok > LINK.OK', ':end']
    rc = dosbox(bat)
    ok = report(UNITS + ['WGSERVER', 'GALGSBL', 'TASM', 'LINK'])
    c0 = WORK / 'C0WGDLL.OBJ'
    c0ok = c0.exists() and sha256(c0.read_bytes()).hexdigest() == C0OBJ_SHA
    linked = (WORK / 'LINK.OK').exists()
    print(f'dosbox exit {rc}; C0WGDLL.OBJ {"as expected" if c0ok else "NOT as expected"}; '
          f'TLINK {"ok" if linked else "FAILED"}')
    if not (ok and rc == 0 and linked and c0ok): return 1
    for n in ('SFACAS.DLL', 'SFACAS.MAP'): shutil.copyfile(WORK / n, HERE / n)
    built = (HERE / 'SFACAS.DLL').read_bytes()
    print(f'reference {len(ref)} bytes  sha256 {sha256(ref).hexdigest()}')
    print(f'built     {len(built)} bytes  sha256 {sha256(built).hexdigest()}')
    status = subprocess.run(['cmp', '-s', HERE / 'SFACAS.DLL', REF / 'SFACAS.DLL']).returncode
    print(f'cmp -s exit {status}')
    return status


if __name__ == '__main__':
    sys.exit(main())

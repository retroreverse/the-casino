# casino-decomp / build/whole-dll-sfacas-wg3 — HANDOFF (2026-12-22)

The Casino for Worldgroup 3 DOS, SFACAS 1.05 (`SFACAS.DLL`, Soft Arts).

**Status: COMPLETE. Byte-identical.**

"1.05" is the version in the archive's `FILE_ID.DIZ` ("Ver 1.05-WG 3 DOS"). The DLL itself says
`1.00`, and the source therefore does too.

## Build

    cd reconstructions/casino-decomp/build/whole-dll-sfacas-wg3
    python3 build.py             # clean rebuild, link, cmp -s; exit 0 only if identical (about 14 s)
    python3 build.py compile     # only compile SRC/*.C (or: compile NAME ...)
    python3 compare.py           # the two DLLs segment by segment
    cmp -s SFACAS.DLL ref/SFACAS.DLL

`build.py` deletes `work/` and the old DLL first and extracts the reference from the archive again.

## Result (verified on the last clean rebuild)

| Check | Result |
|---|---|
| Size | 73,220 bytes (reference and built) |
| SHA-256 | `e6b8bde23900eac6337f0e0785288f1195f7f7ac3cebfd94111e7f5c6781d6f1` (both) |
| `cmp -s` | exit 0 |
| Against a DLL extracted from the zip a second time, by hand | `cmp -s` exit 0 |
| Segments | all 16 equal, relocations included |
| `asm`, `__emit__`, `#pragma` in `SRC/` | none |
| Runs of 3 or more raw hex bytes in `SRC/` | none |
| Patching after the link | none; `SFACAS.DLL` is a copy of TLINK's `work/SFACAS.DLL` |

**Not tested:** the DLL was not run on a Worldgroup server.

## Toolchain

All of it runs headless in dosbox-staging; the tool folders are mounted read-only.

| Tool | From |
|---|---|
| BCC 5.0, TASM 4.0 | `research/dos-ico/toolchain/BC50` |
| IMPLIB, TLINK 7.1.28.1 | `research/elwynor-rebuilds/toolchains/borland-5.0-jan96-dod/BC5` |
| `MATHH.LIB` | `research/wg313-dos/toolchain/BC5` |
| `FPDMY.OBJ`, `PHAPI.LIB` (Phar Lap 286 SDK 3.1) | `research/dos-ico/toolchain/PHAR312/BC4/LIB` |
| Headers, `WGSERVER.DEF`, `GALGSBL.DEF` | Worldgroup 3.00 DOS source CD, `wgmod/wg312-recovery/older-cd/dos/unpacked/GALSRC` |

Compiler options are those of Galacticomm's `GCRULES.MAK` for OS=DOS, MODEL=P, plus `-g0` (no limit on
warnings). Linker: `/m /n /s /Twd`.

### The start-up object is a reconstruction

`C0WGDLL.OBJ` is **not** a genuine vendor object. Galacticomm's `bc5\lib\c0phdll.obj` is lost, so the
start-up is assembled from `research/dos-gsbl-wg3/src96/c0wgdll.asm`, the 2026 reconstruction that the
Fazuul, Kyrandia and BladeMaster WG 3 builds also use. This is the only assembly in the build; the game
and its library are all C.

- Phar Lap's genuine 3.1 `C0PHDLL.OBJ` was tried in its place: TLINK 7.1 stops with "No program entry point".
- `build.py` makes two changes to a copy of that file, marked `LLM-RESTORED`: an empty `FARORDER`
  segment (as in Fazuul and Kyrandia), and a public label `BCC286_EXE` on the 12 zero bytes at
  DGROUP:002C. The reference exports that name there, and Phar Lap's own object has the same public.
  The label adds no bytes.
- The SHA-256 of the source and of the assembled object are both checked.

## Layout

- `SRC/SFACAS.C` — the module in one unit; `SFACAS.H` has the records, flags and phases.
- `SRC/SFACASM.H` — message and option numbers; same as in the NT build.
- Soft Arts library, linked in this order: `DATETIME ROTATE REPROMPT ERRMSG SHA PRODUCT SHOWFILE PROMPT
  RANDOM REGCHECK ANSIRSTR SPR2 UPTEXT REGLABEL MSGUTIL VSPR2`. Most of it comes from the BladeMaster
  SFA100 WG 3 build. `DATETIME.C` is from the NT build.
- `SRC/SFACAS.DEF` — exports `BCC286_EXE` @1 and `_INIT__SFACAS` @2.
- `ref/` — the reference DLL and the unpacked archive. `work/` — everything the last build made.
- `tools/` — `ne.py` (NE reader), `dis.py` (disassembler), `fdiff.py` (function-by-function diff).

Names of functions, structures and variables are ours. The binary only gives the export names.

## Differences from SFACAS 1.00 for NT

The game logic is that of the NT build. `SFACAS.MSG`, `SFACAS.MDF` and `SFACAS.INS` are identical in the
two releases. What the source has different:

- **Platform name** in the registration text: `WG3D`, not `WG3NT`. So the text a key is made from
  differs between the two versions.
- **Records.** `int` is 16 bits, pointers are far, and members are not aligned. A record of `SFACAS.DAT`
  is 252 bytes (248 for NT), so the two versions cannot share a player file.
- **Host interface.** The 3.00 DOS SDK names: `dfa*` macros for the Btrieve calls, `INJOIP`, `ABOIP`,
  `INVISB`, `NOHDWE` and `CRDXMT` for the flags.
- **Types and names.** `exclbj` is a `long`. `rsptim` became `rspsec`, because the SDK has a `rsptim`.
- **House with a pair, last round.** Same condition, written the other way round.

The other edits only change the order of declarations, `break`s and where a value is assigned.
For the changes since LOGCAS 5.10 see `../whole-dll-nt/HANDOFF.md`.

## What made the bytes match

- **Stack order.** Locals take slots in the order they are declared, first one nearest BP. Register
  variables take none.
- **`break` decides how equal tails are merged.** With a `break;` after the last case of a `switch`,
  BCC 5.0 keeps the first copy and jumps back to it; without it, the last copy is kept. The same
  happens at `if`/`else` arms: `bet_command` and `run_tables` only match with a `break;` inside the arm.
- **Assignment in a call.** `f(x=expr)` pushes the registers; `x=expr; f(x);` pushes the variable.
- **Data order.** Uninitialised data follows initialised data, in order of first declaration, `extern`s
  in headers included. Strings come last.
- **`char a[10]={0}`, not `=""`.** The second form moved the data after it by a byte.
- **Library order.** Unlike NT, `SPR2` and `UPTEXT` come before `REGLABEL`, and `VSPR2` is last.

## Remaining

Nothing. Not committed (by instruction). Only this folder was written: `src/`, `build/whole-dll/`,
`build/whole-dll-nt/`, the archives and the toolchains were only read.

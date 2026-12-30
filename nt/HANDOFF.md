# casino-decomp / build/whole-dll-nt — HANDOFF (2026-12-22)

The Casino for Worldgroup NT, SFACAS 1.00 (`SFACAS.DLL`, Soft Arts).

**Status: COMPLETE. Byte-identical.**

## Build

    cd reconstructions/casino-decomp/build/whole-dll-nt
    python3 -I tools/build.py            # clean rebuild, link, cmp -s; exit 0 only if identical
    python3 -I tools/build.py compile    # only src/*.C -> obj/ (or: compile NAME ...)
    cmp -s out/SFACAS.DLL ref/SFACAS.DLL

- Compiler: Borland BCC32 of February 1996 (`research/nt-gsbl/toolchain/BC50`; build.py checks its
  SHA-256), `-w- -c -3 -Od -k- -K -d`, with `#pragma option -a4` in the sources.
- Linker: TLINK32 1.6.71, `-V3.10 -Tpd -ap -m`, under libfaketime at 1998-01-22 12:15:26. That is
  the TimeDateStamp of the reference (Borland writes it as a packed DOS date and time).
- Libraries, in this order: `CW32MTI`, `IMPORT32`, `wgserver`, `galgsbl`.
- Wine runs in `wineprefix/` of this folder only; build.py makes it if it is missing, and its
  `wineserver -k` always carries that WINEPREFIX.

## Result (verified on the last build)

| Check | Result |
|---|---|
| Size | 53,248 bytes (reference and built) |
| SHA-256 | `a91917ea94382409511fdcd7a536ecc13b1c70a77493d26682740a4711c3d251` (both) |
| `cmp -s` | exit 0 |
| Rebuild with `obj/`, `out/` and `wineprefix/` deleted first | exit 0, same SHA-256 |
| `SFACAS.DLL` extracted again from `SFACAS.Z` of the NT zip, against the built one | identical |
| `asm` / `__emit__` in `src/` | none |
| Runs of 3 or more raw hex bytes in `src/` | none |
| Patching after the link | none; `out/SFACAS.DLL` is TLINK32's output |

## Layout

- `src/SFACAS.C` — the whole module in one unit; `SFACAS.H` structures, flags and phases.
- `src/SFACASM.H` — option and message numbers, written by `tools/genmsg.py` from `ref/SFACAS.MSG`.
- `src/WGNT.H` — the part of the Worldgroup NT API that is used.
- Soft Arts library, one object each, linked in this order: `DATETIME ROTATE REPROMPT ERRMSG SHA
  PRODUCT SHOWFILE PROMPT RANDOM REGCHECK ANSIRSTR REGLABEL MSGUTIL SPR2` (`SFALIB.H` is public,
  `SFALIBI.H` internal).
- Between the module and that library go five CW32MTI members, extracted with TLIB:
  `xxa xxv matherr matherrl libmain`.
- `src/SFACAS.DEF` — exports `_init__sfacas` @1 and `__DebuggerHookData` @2.
- `ref/` — contents of the NT zip, and the DLL, MSG, MDF and INS extracted from `SFACAS.Z` with
  `research/nt-gsbl/tools/is3/is3x.py`.

Function, structure and variable names are ours. The binary only gives the export names.

## Changes from LOGCAS 5.10 (DOS)

The game follows the DOS version function by function. Differences found, each checked in both
sources:

- **Records.** `int` is 32 bits, so tables, hands and players are larger. Btrieve calls became
  `dfa*` calls on `SFACAS.DAT`.
- **New option `PPVSAP`** ("Allow multi-player vs. artificial player games"). With NO, the new
  `check_ppvsap` takes the house out of a poker game once two or more players play for credits. It
  runs between rounds and before an ante.
- **New `check_serial`**, every 600 seconds: if the BBS registration number no longer is the one at
  start-up, it does one lookup in the player file. The result is not used.
- **Options and messages.** `KEY1`/`KEY2` became `TALKKEY`/`PLAYKEY`; `FILE01` and `LEVEL0` are gone.
  A number is DOS - 2 before `PPVSAP` (16) and DOS - 1 after it.
- **Count of users in the Casino** leaves out users with the host's NOGLOB flag (8). DOS counts all.
- **Showing one's own hand** returns whether there were cards; the CARDS command answers `NOCRDS`
  if not. The DOS function returns nothing.
- **Date and time** come from the host's `today()` and `now()`, not from DOS calls 2Ah and 2Ch.
- **Registration.** The hash now also covers the version and the platform name `WG3NT`. The DOS
  exception for one built-in BBS number is gone.
- **Library.** Two new date routines, `date_and_time` and `seconds_since`, which this module does not
  call. `seconds_since` counts 216,000 seconds a day (60 x 3600), not 86,400: a bug of the vendor,
  kept because the bytes require it.

## What made the bytes match

- `-d` (merge duplicate strings) is required.
- Strings follow the named data in the order they appear in the source, so tables are declared where
  their literals occur.
- `if (x) return(1); return(0);` and `return(x ? 1 : 0);` compile differently, and so do nested `if`s
  and `&&`.
- `show_prompt` must take an `int`: with a `short` it is 9 bytes instead of 8, and everything after
  it moves by 4.
- build.py writes tool output to files. With a pipe, Wine's services keep it open and the first
  command of a cold build never returns.

## Remaining

Nothing. Not committed (by instruction). `src/`, `build/whole-dll/`, the BladeMaster folder, the
archives and the toolchains were only read. The DLL was not run on a Worldgroup server.

# The Casino (`LOGCAS.DLL` / `SFACAS.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + Worldgroup 3.x NT).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | The Casino |
| **DLL / Binary ID(s)** | `LOGCAS.DLL` (v5.10 DOS), `SFACAS.DLL` (v1.05 WG3 DOS / v1.00 WG3 NT) |
| **Version(s)** | MBBS 6.x / Worldgroup 3.x DOS & NT |
| **DOS Platform** | Yes (BC++ 3.1 / 5.0 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32, `nt/build.py` + `nt/BUILD.BAT`) |
| **DOS Byte-Exact** | Tier 1 — Whole-DLL Exact (`cmp -s` exit 0, `73,220` bytes) |
| **NT Byte-Exact** | Tier 1 — Whole-DLL Exact (`SFACAS.DLL`, `cmp -s` exit 0, `53,248` bytes) |
| **Humanization** | Full (Paladine-polished) |
| **Source Unification** | Unified `src/` tree with `#ifdef GCWINNT` (`dos/` + `nt/`) |
| **Support Utilities** | None |

## Build & Verification

```bash
RETRO_WORKSPACE=/path/to/workspace python3 build.py                 # build & verify all targets (DOS + NT)
RETRO_WORKSPACE=/path/to/workspace python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
RETRO_WORKSPACE=/path/to/workspace python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
```

On native DOS/Windows, run `BUILD.BAT` (or `BUILD.BAT DOS` / `BUILD.BAT NT`, or `nt\BUILD.BAT` directly for Borland C++ 5.0 Win32).

Original per-target handoff and recovery notes are preserved in `dos/` and `nt/`. See `RELEASE_NOTES.md` for the Worldgroup 3.x NT drop-in release manifest and sysop installation steps.

## Known Original Bugs & DOS/NT Notes

> Preserved verbatim to maintain byte-exactness (`cmp -s` exit 0) against the original binary.

- **Preserved original bugs / `(sic)` quirks:**
  - `L2.C`: /* Keep BC31 shared-tail layout (sic). */
  - `L2.C`: /* Keep BC31 shared-tail layout (sic). */
  - `L2.C`: /* Keep BC31 shared-tail layout (sic). */
  - `L2.C`: /* Keep BC31 shared-tail layout (sic). */
  - `L2.C`: /* Keep BC31 shared-tail layout (sic). */
  - `L2.C`: /* Keep BC31 shared-tail layout (sic). */
- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Build:*
    - Host interface: `setbtv()`, `acqbtv()`, `qgtbtv()`, `getmsg()`, `user[]`, `FILE *` and `BTVFILE *` for the
    - `date_today()` and `time_now()` ask DOS through `intdos()`; the WG 3 ones call `today()` and `now()`.
    - `cmd_players()` starts at `user`, not at `usroff(0)`.
  - *Build:*
    - Assignment in a call.** `f(x=expr)` pushes the registers; `x=expr; f(x);` pushes the variable.
    - Data order.** Uninitialised data follows initialised data, in order of first declaration, `extern`s
    - `char a[10]={0}`, not `=""`.** The second form moved the data after it by a byte.
  - *Build:*
    - `show_prompt` must take an `int`: with a `short` it is 9 bytes instead of 8, and everything after
    - build.py writes tool output to files. With a pipe, Wine's services keep it open and the first

## Version History (Git Tags)

- **`v1.0-logcas`:** The Casino v1.0 (LOGCAS.DLL DOS byte-exact)
- **`v2.0-sfacas`:** The Casino v2.0 (Unified DOS + NT #ifdef GCWINNT SFACAS.DLL byte-exact)

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.

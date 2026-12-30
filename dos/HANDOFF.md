# casino-decomp / build/whole-dll — HANDOFF (2026-12-19)

**Status: COMPLETE. Byte-identical.**

## Build

    cd reconstructions/casino-decomp/build/whole-dll
    python3 build.py        # prepare.py (generate) -> RUN.BAT under headless dosbox-staging -> LOGCAS.DLL
    python3 compare.py      # NE segment diff; exit 0 only if identical
    cmp -s ../../../../research/nextgen-bbs/linux-live/byo-all/casino/LOGCAS.DLL LOGCAS.DLL

Toolchain: Borland C++ 3.1 (`research/mbbs-62-td/toolchain/BC31`: BCC, TLIB, IMPLIB, TLINK 5.1),
Phar Lap `c0phdll` + `fpdmy` + `phapi` (`research/mbbs-62-td/toolchain/RUN286/BC3/LIB`), `mathh`.
Flags `-c -ml -2 -O -W- -K`.

## Result (verified on the last build)

- `cmp -s` exit 0; 71834 bytes;
  SHA-256 `9e0ce54a31eff537beedd4284404b45995426140bf6211920b6806c66eb845af` (reference and built).
- All 10 NE segments 0 diff, relocation sets equal, header equal.
- No `asm` / `__emit__` in `L*.C`, `D*.C`, `PAD.C`; no post-link patching (the DLL is TLINK's output).
- Data units (D5, D7, D8), 3548 bytes: 211 strings (1586 B), 1 text table (200), 41 scalars (94),
  19 pointers (76), 11 pointer tables (621), 9 typed tables/structs (372), 5 zero runs (599),
  **0 opaque bytes**.

## Layout

- `prepare.py` — project description (shards part01–11, objects L2/L3/L4 + D5/D7/D8, source edits,
  data hints); writes the units, DEFs, `BUILD.LNK`, `RUN.BAT`.
- `gen/` — generator (copied from lunatix, patched; see comments in `gen/wholedll.py`).
- Link: `PAD c0phdll fpdmy L2 D5` + `LOGLIB.LIB` (L3 D7 L4 D8 via TLIB, so their data follows
  mathh's far data) + own import libs (IMPLIB from generated `MAJORBBS.DEF` / `GALGSBL.DEF`).

## Remaining

Nothing. Not committed (by instruction). `src/`, the reference DLL and the toolchains were only read.


## Paladine-blended source pass (2026-12-22)

The full baseline rebuild was byte-identical before edits: `python3 build.py` exit 0,
`cmp -s` exit 0, 71,834 bytes, SHA-256
`9e0ce54a31eff537beedd4284404b45995426140bf6211920b6806c66eb845af`.

### Persistent generation and vocabulary

`prepare.py` now finishes with `humanize.py`. `human_names.json` is the local address/name
catalog; builds do not depend on either sibling tree. Game names were cross-checked against
`whole-dll-nt/src/SFACAS.C`, its headers and message catalog, and the WG3 DOS sibling's
source/layout notes. Shared names include `cmd_ante`, `rank_hand`, `settle_round`, `plr`,
`hnd`, `tbl`, `dealers`, and the message option mnemonics. `casino_version` avoids the DOS
SDK's `version`; `rspsec` follows the WG3 DOS spelling because that SDK also owns `rsptim`.
The earlier DOS library has additional functions absent from the later NT library; those
are named from their own behavior rather than assigned an unrelated NT function name.

The generated `L2.H`, `L3.H`, and `L4.H` contain the shard-specific declaration views.
They intentionally remain separate types: collapsing differently typed views can change
BC31 alias analysis and generated instructions (sic). All 361 record fields have `+0xNN`
comments and compiler-checked `offsetof` assertions; every measured record also has a
`sizeof` assertion. No `unk_0xNN` fields remain. Reserved gaps retain their original widths.
Every one of the 260 functions has an author-voice comment ending with its original
`SS:OOOO` address. `.clang-format` expands compact functions and branches. The formatter
must preserve all C tokens and every preprocessor directive exactly: separating `-G-`
into `-G -` is invalid for BC31 despite having the same punctuation tokens (sic).
`clang-format` 23.1.5 was used for this rebuild and is now a generation dependency.

### Before -> after (identifier occurrences in active units)

The baseline counts cover `L2.C`, `L3.C`, `L4.C`, `D5.C`, `D7.C`, `D8.C`, and `PAD.C`.
The final counts include the generated headers as well, so moving declarations does not
hide remaining placeholders. `HUMANIZE_BASELINE.json` preserves the original counts.

| Pattern | Before | After |
|---|---:|---:|
| `sub_*` | 1,294 | 0 |
| `dNN_*` | 1,931 | 0 |
| `s_*` | 0 | 0 |
| `g_*` | 46 | 0 |
| `loc_*` | 0 | 0 |
| `argN` (including `arg1`, `arg2`) | 0 | 0 |
| `goto` | 38 | 26 |

Twelve common-return jumps became ordinary returns without changing a byte. The common
exits in CALL, CARDS, FOLD, PASS, and SHUFFLE must retain their layout: replacing them as
whole groups changed lengths or branches. Each of the 17 remaining direct-return
candidates was also rebuilt separately; none matched. `control_flow_review.json` records
those outcomes. Rewriting ANTE's error branch as a positive enclosing `if` kept its length
but changed seven bytes. Remaining cross-case and shared-message jumps retain their
original targets. Each retained jump carries a short `(sic)` explanation. Discarded
register-scoring reads and unterminated adjacent string slices also carry `(sic)` notes.

### Verification and maintenance

The previous build runner checked compiler/linker success but did not itself enforce the
handoff's binary identity claim. It now runs a source audit and an actual `cmp -s`, checks
the target SHA-256, and fails on mismatch. `verify.py` additionally runs `fdiff.py`, whose
exit status now fails when a function differs. The audit checks all generated code AND
headers, addressed function coverage, forbidden constructs, explained jumps, and checked
field offsets. Five generator regressions cover lexical safety, packed arrays/pointers/
embedded records, unknown types, exact preservation of Borland directives, and all active
translation units. These are source-only changes; no clean-room behavior or specs changed.

Final verification after deleting generated C, generated headers, OBJ, DLL, and MAP files:

- `python3 build.py`: exit 0; DOSBox exit 0; TLINK exit 0; no linker errors.
- Reference and built DLL: 71,834 bytes; `cmp -s` exit 0; SHA-256
  `9e0ce54a31eff537beedd4284404b45995426140bf6211920b6806c66eb845af`.
- `python3 compare.py`: exit 0; all 10 NE segments and relocation sets equal.
- `python3 fdiff.py`: exit 0; 0 of 260 functions differ in size or bytes.
- `python3 -m unittest -v test_humanize.py`: all five tests pass.
- No inline assembly, emission intrinsics, runs of raw hex bytes, or post-link patching.

No pre-existing stale backup/snapshot files were present, so none were pruned. Temporary
helpers created for this pass (`catalog_names.py`, `review_returns.py`, `return_trial.txt`,
`control_flow.json`) were removed after checking their references; no retained build or
verification script depends on them. The compact branch-review evidence was retained.
All writes remained in this folder. Upstream sources, sibling trees, reference assets,
and archives were only read. No commits or pushes were made.

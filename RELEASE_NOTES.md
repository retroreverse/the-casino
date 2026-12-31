# Release Notes — The Casino (`SFACAS.DLL`) — Worldgroup 3.x NT Release

## What's Fixed / New in This Release

- **Worldgroup 3.x NT Build Entry Points Wired:** Added portable `nt/build.py` (with `RETRO_WORKSPACE` env var support and private `.wine` prefix) and native Windows `nt/BUILD.BAT`, wired into top-level `build.py --target nt` and `BUILD.BAT NT`.
- **Byte-Exact Worldgroup 3.x NT Binary:** Rebuilt `SFACAS.DLL` (53,248 bytes, SHA-256 `a91917ea94382409511fdcd7a536ecc13b1c70a77493d26682740a4711c3d251`, exporting `_init__sfacas` @1 and `__DebuggerHookData` @2) from the unified `#ifdef GCWINNT` source tree in `src/` using Borland C++ 5.0 (`BCC32` + `TLINK32`), verified `cmp -s` exit 0 against the original shipping `SFACAS.DLL` 1.00 NT binary.
- **Freshly Compiled Message Catalog:** Built `SFACAS.MCV` (34,454 bytes) from the original `SFACAS.MSG` using `WGSMSX.EXE`.
- **DOS Build Preserved:** `python3 build.py --target dos` continues to rebuild `SFACAS.DLL` (73,220 bytes, SHA-256 `e6b8bde23900eac6337f0e0785288f1195f7f7ac3cebfd94111e7f5c6781d6f1`) byte-identically (`cmp -s` exit 0).

## DOS vs NT Behavioral & Compatibility Notes

- **Btrieve / DFA Records:** On Worldgroup 3.x NT, `int` is 32 bits and Btrieve calls use the Worldgroup 3.x `dfa*` API on `SFACAS.DAT`. The included `SFACAS.VIR` (4,096 bytes) is the original NT virgin database template matching the 32-bit record layout.
- **256-Line+ Safety & Host APIs:** Uses `usroff()` / `uacoff()`, excludes users with the host `NOGLOB` flag from the Casino user count, and retrieves date/time via Worldgroup's `today()` and `now()`.
- **NT Options & Features:** Includes the NT `PPVSAP` option ("Allow multi-player vs. artificial player games") and `WG3NT` platform registration hashing.

## Built-vs-Copied Asset Manifest (`the-casino-nt-port-nt.zip`)

### Built from Source
| File | Size (bytes) | Origin |
|---|---:|---|
| `SFACAS.DLL` | 53,248 | Freshly compiled from `src/` (Borland C++ 5.0 `BCC32` + `TLINK32`, byte-exact `cmp -s` exit 0) |
| `SFACAS.MCV` | 34,454 | Freshly compiled from `SFACAS.MSG` via `WGSMSX.EXE` |

### Copied Unaltered from Original `The Casino - SFACAS 1.00 NT.zip` (`SFACAS.Z`)
| File | Size (bytes) | Purpose |
|---|---:|---|
| `SFACAS.MDF` | 258 | Worldgroup module definition file |
| `SFACAS.MSG` | 103,529 | Message & configuration catalog source |
| `SFACAS.VIR` | 4,096 | Virgin NT Btrieve player database template (`SFACAS.DAT`) |
| `SFACAS.INS` | 7,615 | Original installation instructions |
| `SFACAS.MAN` | 16,675 | Original Casino manual |
| `SFACAS.RLN` | 18,360 | Original Soft Arts release notes |

### Documentation
| File | Purpose |
|---|---|
| `RELEASE_NOTES.md` | This changelog, compatibility notes, manifest, and install guide |

## Sysop Installation

1. Back up any existing `SFACAS.*` files in your Worldgroup 3.x NT server directory.
2. Unzip `the-casino-nt-port-nt.zip` into your Worldgroup 3.x NT server directory (do not overwrite an existing `SFACAS.DAT` if upgrading an active installation; on a fresh install, place `SFACAS.VIR` in your virgin data directory or copy it to `SFACAS.DAT` as required by your setup).
3. Run Worldgroup Configuration (`WGSETUP` / `CNF`) to verify module options and registration settings, add The Casino to your menu tree, and restart the BBS.
4. To reproduce the original DOS (`SFACAS.DLL` 1.05 / `LOGCAS.DLL` 5.10) or NT (`SFACAS.DLL` 1.00) shipping binaries, run `python3 build.py --target dos` or `python3 build.py --target nt` (or check out the `byte-exact-1.0-logcas` / `v2.0-sfacas` tags in this Git repository).

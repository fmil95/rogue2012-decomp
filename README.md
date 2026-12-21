# Rogue Trip: Vacation 2012 (US) decompilation

Targets: every `config/<file>.yaml` is built and compared with `disk/us/<file>`:

| file | what | load address |
|---|---|---|
| `SLUS_006.43` | main executable | `0x800EFA20` |
| `MOVIE.BIN` | PsyQ libpress (FMV decoding) | `0x800201D0` |
| `SHELL.BIN` | front end (menus) | `0x801F5410` |
| `MEMC.BIN` | memory card screens | `0x801F5410` |
| `A51`, `AIRPORT`, `DC`, `FUN`, `GHOST`, `GREEK`, `NUKE`, `PARK`, `SANFRAN`, `SOCAL`, `VEGAS` `.BIN` | level overlays | `0x801F5410` |

The game overlays (all but `MOVIE.BIN`) share one load address: their calls to their own functions land on function
starts only there. Each is one object: an overlay id word (read by the main executable at `0x801F5410`) and `.rodata`,
then `.text`, then `.data` to the end of the file (no `.bss`). The text is split as C (`src/<name>/<name>.c`, one
`INCLUDE_ASM` per function); `.rodata` and `.data` stay in their own asm files, so a function that uses a jump table or
other `.rodata` (string literals, constant tables) needs that rodata moved into the C file when it is matched.
`tools/gen_overlay_config.py` writes these configs. None of these overlays contains PsyQ library code.
Function names `func_801F....` repeat across overlays; pick the binary with `diff.py -t NAME.BIN`.

**Level overlays are C++ builds.** `FUN`, `GHOST`, `GREEK`, `PARK` and `SANFRAN` match only with the PsyQ 4.4 C++ front end
(`cc1plpsx.exe`, gcc 2.8.1 "SN32 BUILD 4.0.0010") and `-O2 -fvolatile`; the other level overlays most likely too.
The code is plain C-style code in `src/<name>/<name>.cpp` wrapped in `extern "C"` so symbols keep their
names; shared types are in `include/game.h`. C++ features are used only where the codegen requires them: objects
handed to `func_8012A0B8` derive from a 4-byte `Listener` base, which produces the null-checked base conversions. Signs of the C++ front end: base pointers are reloaded in program order
(`a->b->c`) where gcc's C front end hoists them, and `p ? &p->member : 0` null checks that come from base-class
conversions. Signs of `-fvolatile`: every access through a pointer is volatile (reloaded each time, s16 read as
`lhu`+`sll`/`sra`, stores never fill a `jr ra` delay slot). Matched overlays keep their `.rodata`/`.data` in the C++
file (splat subsegments `.rodata`/`cpp`/`.data`); calls to main-executable C library stubs (`rand`, `printf`,
`memset`, which gcc emits for zeroed local aggregates) are named in `config/<NAME>.extern_syms.txt`.

| overlay | matched | left as asm |
|---|---|---|
| `GHOST.BIN` | 13/13 | |
| `GREEK.BIN` | 8/8 | |
| `FUN.BIN` | 6/7 | `func_801F57C8` (C draft under `NON_MATCHING`) |
| `PARK.BIN` | 19/19 | |
| `SANFRAN.BIN` | 19/19 | |
| `SHELL.BIN` | 18/19 | `func_801F5A0C` (C draft under `NON_MATCHING`) |
| `A51.BIN` | 27/28 | `func_801F82E4` (C draft under `NON_MATCHING`) |
| `VEGAS.BIN` | 27/28 | `func_801F740C` (C draft under `NON_MATCHING`) |
| `AIRPORT.BIN` | 29/29 | |
| `SOCAL.BIN` | 37/38 | `func_801F8234` (C draft under `NON_MATCHING`) |
| `MEMC.BIN` | 25/29 | `func_801F5864`, `func_801F725C` (save and load screens, still asm); `func_801F9518`, `func_801F9958` (C drafts under `NON_MATCHING`) |
| `DC.BIN` | 51/54 | `func_801F55C8`, `func_801F5F44`, `func_801F7104` (C drafts under `NON_MATCHING`) |
| `NUKE.BIN` | 35/42 | `func_801F6C0C`, `func_801F7210`, `func_801F99A0`, `func_801FA148`, `func_801FA318`, `func_801FA4EC`, `func_801FADFC` (C drafts under `NON_MATCHING`) |

`MOVIE.BIN` holds no game code: it is entirely PsyQ **libpress** (`LIBPRESS.OBJ`: `DecDCTReset` ... `DecDCToutCallback`
and their `MDEC_*` helpers; `VLC.OBJ`: `DecDCTvlcSize`, `DecDCTvlc`; `TABLE.OBJ`: the VLC tables), an older build than
the copies in the 4.0/4.1 SDK. Its load address is the one at which the main executable's calls into it land on these
functions. Being library code, it stays as asm (`asm/movie/`) and has nothing to decompile in `src/movie/`.

## One-time setup (manual)

1. Clone with submodules (splat, maspsx, asm-differ, decomp-permuter go to `tools/`):
   ```
   git submodule update --init --recursive
   ```
2. Python environment:
   ```
   python3 -m venv .venv
   .venv/bin/pip install -e "tools/splat[mips]" -r requirements.txt
   ```
3. Packages: `build-essential make binutils-mipsel-linux-gnu gcc-mipsel-linux-gnu wine`
4. Put your own game files in `disk/us/` (they are not distributed):

   | file | sha1 |
   |---|---|
   | `SLUS_006.43` | `0575c9258f54757a4c4f386bec4f379a8af965c5` |
   | `MOVIE.BIN` | `8eef3bf2c16dfcfab330c3ed45bbdef06f7dfa67` |
   | `A51.BIN` | `244322fbafcb3e9871783b14c6293c81961a185f` |
   | `AIRPORT.BIN` | `484ce6507677b946d24ad166f01b7d485aff7222` |
   | `DC.BIN` | `4d6377f15358754ee39856acd1895ff4aa8e445a` |
   | `FUN.BIN` | `c90280bd2e071e67a18bf7c0fe3899cb14339ec8` |
   | `GHOST.BIN` | `2a723706758b87dd8a79b55e41922296c536d3c5` |
   | `GREEK.BIN` | `0c718dbcc8f0c117baf135037fbeb15f10a4786b` |
   | `MEMC.BIN` | `6cfb2937477b630c4c295f97b78f754760f95d61` |
   | `NUKE.BIN` | `1ff48efd2e4253e7d8e79f0a8fd1e855e34ed053` |
   | `PARK.BIN` | `88870c19e363b7729e2b1bb06031b63e51167f0e` |
   | `SANFRAN.BIN` | `c8bdb9e3d357ebd22bb4b3a09261e62d1a4ca745` |
   | `SHELL.BIN` | `9094125370d6324e23aa450873f3ed6c6112685d` |
   | `SOCAL.BIN` | `5f8227ceab038cb619fd9208e51328e5437aaab3` |
   | `VEGAS.BIN` | `9851ad853e8d86c4b8110cd4afc274a36cfb19a6` |
5. Provide the PsyQ SDK yourself (not distributed), copied to `include/psyq/` (so `include/psyq/GNU/CC1PSX.EXE` exists),
   or run `make PSYQ=/path/to/psyq`. `make` checks the md5 of `CC1PSX.EXE` against `tools/psyq_cc1psx.md5`.
   The game was built with **PsyQ 4.2**: PRINTVER on `SLUS_006.43` reports libmcrd 4.2.1.0 (newer than anything in 4.1),
   libapi 4.1.2.0, libpad 4.1.1.0 and the rest 4.1.0.0 (unchanged libs keep their old stamp). `MOVIE.BIN`: libpress 3.6.1.0.
   **Currently the 4.1 SDK is used as the closest available** (its CC1PSX.EXE md5 is in `tools/psyq_cc1psx.md5`, ASPSX 2.67);
   replace it with a 4.2 SDK when available and update the md5 file.
6. The level overlays also need the **PsyQ 4.4** SDK's `bin/cc1plpsx.exe` (md5 in `tools/psyq44_cc1plpsx.md5`):
   copy or link that SDK to `include/psyq44/`, or run `make PSYQ44=/path/to/psyq_4.4`.

`asm/`, `linker/` and the `config/*.undefined_*_auto.txt` files are generated by `make setup` and are git-ignored.

## Everyday use

```
make setup     # split the ROM files into asm/ and linker/ (re-run after editing config/*.yaml)
make           # build and compare every binary against disk/us (prints "<file>: OK")
.venv/bin/python tools/asm-differ/diff.py -mw func_800F0180   # diff and watch a function
.venv/bin/python tools/asm-differ/diff.py -mw -t SHELL.BIN func_801F6BCC   # an overlay function
```

Matching: replace an `INCLUDE_ASM` in `src/<main|shell|memc|a51|...>/*.c` with C (in `src/<overlay>/*.cpp` for the
level overlays); `make` must keep printing `OK`.
Each overlay `.cpp` includes its own header (`src/<overlay>/<overlay>.h`) holding the overlay's structs,
prototypes and `extern` declarations; the `.cpp` keeps the global definitions (their order sets the `.data`/`.bss`
layout), static inlines, macros and functions.
Permuter: `tools/permuter_cc.sh` is the compile command (`compiler_type = "gcc"`); for a level-overlay function use
`tools/permuter_cc.sh --cxx`, which compiles the permuter's plain-C `base.c` with the PsyQ 4.4 C++ front end
(`-O2 -fvolatile`) inside `extern "C"`, so write `base.c` without the `extern "C"` wrapper of the `.cpp` file.

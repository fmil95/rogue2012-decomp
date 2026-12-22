# Rogue Trip: Vacation 2012 (US) decompilation

## Progress

[![Build Status]][actions] [![Code Progress]][progress] [![Functions Progress]][progress] [![Data Progress]][progress]

[Build Status]: https://github.com/fmil95/roguetrip-decomp/actions/workflows/progress_report.yml/badge.svg?branch=master
[actions]: https://github.com/fmil95/roguetrip-decomp/actions/workflows/progress_report.yml
[Code Progress]: https://fmil95.github.io/roguetrip-decomp/badges/all_code.svg
[Functions Progress]: https://fmil95.github.io/roguetrip-decomp/badges/all_functions.svg
[Data Progress]: https://fmil95.github.io/roguetrip-decomp/badges/all_data.svg
[progress]: https://fmil95.github.io/roguetrip-decomp/

The game code spans 14 binaries (the main executable and 13 overlays):

| Binary | Purpose | Status |
|---|---|---|
| `SLUS_006.43` | Main executable: game code and engine | ![code](https://fmil95.github.io/roguetrip-decomp/badges/slus_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/slus_functions.svg) |
| `SHELL.BIN` | Front end (menus) | ![code](https://fmil95.github.io/roguetrip-decomp/badges/shell_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/shell_functions.svg) |
| `MEMC.BIN` | Memory card screens | ![code](https://fmil95.github.io/roguetrip-decomp/badges/memc_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/memc_functions.svg) |
| `A51.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/a51_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/a51_functions.svg) |
| `AIRPORT.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/airport_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/airport_functions.svg) |
| `DC.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/dc_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/dc_functions.svg) |
| `FUN.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/fun_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/fun_functions.svg) |
| `GHOST.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/ghost_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/ghost_functions.svg) |
| `GREEK.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/greek_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/greek_functions.svg) |
| `NUKE.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/nuke_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/nuke_functions.svg) |
| `PARK.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/park_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/park_functions.svg) |
| `SANFRAN.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/sanfran_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/sanfran_functions.svg) |
| `SOCAL.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/socal_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/socal_functions.svg) |
| `VEGAS.BIN` | Level overlay | ![code](https://fmil95.github.io/roguetrip-decomp/badges/vegas_code.svg) ![functions](https://fmil95.github.io/roguetrip-decomp/badges/vegas_functions.svg) |

PsyQ library code (including all of `MOVIE.BIN`) and hand-written assembly are not counted. `tools/progress.py` prints
the same numbers after a build; on every push, `.github/workflows/progress_report.yml` builds the game, with its
files taken from a private image (`tools/build_image.sh`), and publishes the [progress page][progress].

## Binaries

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
`INCLUDE_ASM` per function); a new config leaves `.rodata` and `.data` in their own asm files, so a function that uses a
jump table or other `.rodata` (string literals, constant tables) needs that rodata moved into the C file when it is matched.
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
| `SHELL.BIN` | 19/19 | |
| `A51.BIN` | 28/28 | |
| `VEGAS.BIN` | 28/28 | |
| `AIRPORT.BIN` | 29/29 | |
| `SOCAL.BIN` | 38/38 | |
| `MEMC.BIN` | 27/29 | `func_801F5864`, `func_801F725C` (save and load screens; C drafts under `NON_MATCHING`) |
| `DC.BIN` | 53/54 | `func_801F7104` (C draft under `NON_MATCHING`) |
| `NUKE.BIN` | 39/42 | `func_801F6C0C`, `func_801F99A0`, `func_801FADFC` (C drafts under `NON_MATCHING`) |

**`SLUS_006.43`** is split per function (`src/main/*.cpp`; `INCLUDE_ASM` for the ones that do not match) along the layout found by the
Tokatta007 Rogue Trip decomp: two words at `800EFA20`, code to `800F27B0`, a rodata island (jump tables, then strings)
to `800F56B0`, code to `801806C0`, then `.data`, `.sdata` (from `$gp` `801C3240`), `.sbss` and `.bss`. Each run is its own
splat segment so the link keeps file order. Function starts and sizes (1,755) are in `config/SLUS_006.43.symbol_addrs.txt`.
Like the overlays, its game and engine code is **C++** (`cc1plpsx`). The files group it by what it does (`game_*`,
`link_*`, `engine_*`, `view`, `vram`, `movie`, `cd_audio`...); the list with a note on each is in
`config/SLUS_006.43.yaml`. Sony's library code and data (`sdk_*`) are plain asm segments, not source.

**All the data of the game code is in the C++ files**, `.bss` included; only the jump tables of functions that do not
match yet come from asm. The order of a file's data shows where its original began and ended, which is what the file
edges now follow. When you add or move a variable:
- initialised variables and string literals are laid out in the order the compiler reads them; variables of 8 bytes or
  less go to `.sdata` (reached through `$gp`), the rest to `.data`;
- variables without an initial value come after those, in the order they are first *declared*, so the order of the
  `extern` lines in the file's header (and in `include/game.h`) matters (they are sorted by address);
- `static` variables without an initial value go to `.sbss` (8 bytes or less) or `.bss`.

**Hand-written assembly is kept as asm in `src/`.** The near-polygon pass (`renderNearPolys`, `renderNearSplitTri`,
`renderNearLinkPrims`, `renderNearSplitQuad`) was written in assembly by SingleTrac; TM2-Decomp keeps the same four as
asm. The three walkers over a model tree (`src/main/hdp_walk.s`, `hdp_walk2.s`, `hdp_walk3.s`) are the same case.
They are splat `hasm` segments, which splat writes once and never overwrites. Such files
carry no `nonmatching` markers and are not counted as decompiled: completion counts C functions against the asm left
in `asm/*/nonmatchings/`.

**`NON_MATCHING`: C for everything else.** Every function that does not match has C that does the same, under
`#ifdef NON_MATCHING` next to its `INCLUDE_ASM`, with a comment on what differs. The hand-written assembly has it too:
`src/main/model_walk.cpp` (the three walkers) and `src/main/near_split.cpp` (the near-polygon pass). A port can compile
all of it with `-DNON_MATCHING` and leave out the `.s` files. This C was checked by running it and the original side by
side on random inputs in an emulator, not in the game. Things to know:
- the polygon renderers (`main_a`, `main_b`) use the SDK's `gte_*` macros, which need DMPSX to run on a PlayStation and
  replacements anywhere else; the walkers and the near-polygon pass are plain C;
- the walkers do not use the tables of node handlers, so `hdpInitKindTable`, `hdpInitKindTable2` and
  `hdpInitKindTable3` (which store addresses of labels in the `.s` files) can go;
- pointers are kept in 32-bit fields in many places, and the scratchpad is used by its address (`0x1F800000`).

**PsyQ library code in `SLUS_006.43` is not decompiled.** `tools/psyq_libmatch.py` reads the PsyQ 4.3/4.4/4.5 `.LIB`
archives and finds their objects in the executable (immediates and jump targets masked, whole objects first, then
single exported functions, then opcode similarity for older builds). The result is `config/SLUS_006.43.sdk.tsv`:
481 functions **confirmed** (libgpu 75, libgte 61, libcd 64, libsnd 61, libapi 50, libspu 47, libetc 28, libpad 33,
libc 18, libcard 17, libcomb 16, libgs 6, libmcrd 2, libsn 1, `8mbyte.obj` 2) and 22 **likely** (a short object found
in several places, or another build of an SDK function). Three more look like library code only because they are so
short, and are marked `game`: `func_80147724` calls the game's own `func_80147764`, and `func_80178A00` and
`func_80178A70` return variables of `timer.cpp`. The 20 rows with `layout` in the match column were added by
hand: an older build of an object whose functions follow each other in the same order as in the SDK (`PADPORTD` and
`PADSEQD` of libpad, `EVENT` of libcd, `CRES`, `DECRES`), or a short object next to one that is confirmed. Regenerating
the table drops them and the `game` marks, so put them back. Nearly all are identical to the 4.3 build. Confirmed functions
with a unique SDK name carry it (`SetRCnt`, `CdGetToc2`, `SsSeqCalledTbyT`, ...). Library objects also sit between
the engine's own files (it was linked with the libraries it uses next to it): each run of them is an `sdk_*` segment. `make` runs `tools/check_sdk.py`, which fails if a confirmed library function is written as C.
To regenerate the table:
`tools/psyq_libmatch.py --game docs/tm2_carryover.tsv disk/us/SLUS_006.43 config/SLUS_006.43.funcs.tsv config/SLUS_006.43.sdk.tsv <psyq_4.3>/lib <psyq_4.4>/lib <psyq_4.5>/lib`
(`--game` keeps functions that TM2's C compiles to exactly out of the similarity tier).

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
5. Provide the **PsyQ 4.4** SDK yourself (not distributed): copy or link it to `include/psyq44/` (so
   `include/psyq44/bin/cc1plpsx.exe` exists), or run `make PSYQ44=/path/to/psyq_4.4`.
   `make` checks its md5 against `tools/psyq44_cc1plpsx.md5`.
   Everything is built with `cc1plpsx.exe -O2 -fvolatile`: the level overlays with ASPSX 2.67, `SLUS_006.43` with
   `-G8 -fno-builtin` and ASPSX 2.56 (`funcs_a` without `-fvolatile`; `timer`, `ctors` and `overlay` with `-G0`).
   PRINTVER on `SLUS_006.43` reports libmcrd 4.2.1.0, libapi 4.1.2.0, libpad 4.1.1.0 and the rest 4.1.0.0 for the
   linked Sony libraries (unchanged libs keep their old stamp); `MOVIE.BIN`: libpress 3.6.1.0.

`asm/`, `linker/` and the `config/*.undefined_*_auto.txt` files are generated by `make setup` and are git-ignored.

## Everyday use

```
make setup     # split the ROM files into asm/ and linker/ (re-run after editing config/*.yaml)
make           # build and compare every binary against disk/us (prints "<file>: OK")
make format    # Allman braces and indentation for all the sources
.venv/bin/python tools/asm-differ/diff.py -mw func_800F0180   # diff and watch a function
.venv/bin/python tools/asm-differ/diff.py -mw -t SHELL.BIN func_801F6BCC   # an overlay function
```

Matching: replace an `INCLUDE_ASM` in `src/<main|shell|memc|a51|...>/*.cpp` with C-style C++; `make` must keep printing `OK`.
Each overlay `.cpp` includes its own header (`src/<overlay>/<overlay>.h`) holding the overlay's structs,
prototypes and `extern` declarations; the `.cpp` keeps the global definitions (their order sets the `.data`/`.bss`
layout), static inlines, macros and functions.
In `src/main` each `.cpp` has a header of the same name with what it defines: its prototypes, its variables, and the
types and macros nothing else uses. A `.cpp` includes its own header and those of the files it calls. What several
files share is in `main.h` (or `include/game.h`, if the overlays use it too). Besides: `overlay.h` also
has the functions the game calls in the loaded overlay, `sdk.h` the Sony functions
that the SDK's headers leave out, `render.h` the helpers of the C renderers.
The code builds without warnings, with and without `NON_MATCHING`; call a function through its real prototype and cast
where the types differ.
Style: Allman braces, four spaces. `make format` applies it to all of `src/` (clang-format with `.clang-format`; it is
in `requirements.txt`).
Permuter: `tools/permuter_cc.sh` is the compile command (`compiler_type = "gcc"`) for `SLUS_006.43`; add `--overlay`
for a level overlay. It compiles the permuter's plain-C `base.c` with the PsyQ 4.4 C++ front end inside `extern "C"`,
so write `base.c` without the `extern "C"` wrapper of the `.cpp` file.
After pulling the change from `src/main/*.c` to `*.cpp`, run `make clean` once: the old dependency files name the `.c`.

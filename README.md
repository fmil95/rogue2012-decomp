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

# What carries over from Twisted Metal 2 to the main executable

Rogue Trip (`SLUS_006.43`) runs on SingleTrac's Twisted Metal 2 engine. This note measures how much of
[TM2-Decomp](https://github.com/Tokatta007/TM2-Decomp) (1,946 of 1,948 functions matching, checked out at
`2797e7a`) applies to the Rogue Trip main executable, and how to use it.

## How it was measured

1. `tools/tm2_build.sh` compiles TM2-Decomp's units with **our** compiler, PsyQ 4.4 (`cc1psx -O2 -G8`,
   plus `-fvolatile` where TM2's manifest asks for it; C++ units through `cc1plpsx`). 305 of 309 units
   compile; four small C++ menu units do not parse with this front end. That gives 1,929 TM2 functions as
   Rogue Trip's compiler would emit them.
2. `tools/tm2_match.py` takes the 1,755 function boundaries in `config/SLUS_006.43.funcs.tsv` and, for
   every Rogue Trip function of 8 words or more, finds the TM2 function of similar length with the
   closest opcode sequence (registers, immediates and targets ignored). It then compares the actual words
   with only immediates, branch offsets and jump targets masked.
3. The result is `docs/tm2_carryover.tsv` (every pair scoring 0.70 or more), columns:
   - `kind`: `sdk` when the TM2 unit is Sony library code, otherwise `game`;
   - `opcode_ratio`: similarity of the opcode sequences;
   - `masked_exact`: share of identical words after masking. **1.000 means TM2's C, compiled with our
     compiler, already produces this Rogue Trip function, registers included**; only the addresses of
     globals and callees differ.

To regenerate: `tools/tm2_build.sh $PWD <TM2-Decomp checkout> <objdir>`, then
`tools/tm2_match.py disk/us/SLUS_006.43 config/SLUS_006.43.funcs.tsv <objdir> docs/tm2_carryover.tsv`.

## Results

| | Rogue Trip functions scored | masked-exact | opcode ≥ 0.95 | 0.85–0.95 | 0.70–0.85 |
|---|---:|---:|---:|---:|---:|
| SingleTrac code | 1,045 | 49 | 79 | 82 | 172 |
| Sony SDK code | 403 | 69 | 105 | 64 | 94 |

(Functions under 8 words are left out: they match too many things to mean anything.)

**What carries over is the engine layer, not the game.** The strong matches sit in TM2's
`engine_math_near_pass`, `engine_hit_detection`, `engine_clut_anim`, `engine_fileio_debris`,
`engine_anim_hit_volumes`, `movie_stream`, `view_system`, `controls`, the bitmap/VRAM units and the CD
audio lists. Car physics, weapons, AI, the HUD and the screens mostly score under 0.70: that is where
Rogue Trip was rewritten. The object record is laid out differently too (TM2's `TM2Object` has `rot` at
`+0xA0` and `pos` at `+0xA8`; our `Car` has them at `+0x14` and `+0x1C`), so TM2's structs give field
meanings, not offsets.

### Tier 1: masked-exact SingleTrac functions (49)

TM2's C should match once its globals are pointed at Rogue Trip's. Among them:

- math: `mathBoundVector` `80163E3C`, `mathBoundSVector` `80163F4C`, `mathBoundAngle` `8016408C`,
  `mathBoundSAngle` `801640EC`, `mathMulMatVec2` (`8016F60C`, `8016F740`, `8016F874`),
  `mathMulTransVecShort` `8016F9A8`, `mathNormalizeVec` `8016FB24`;
- hit detection: `hdpSetPlane` `80168640`, `hdpTestPlane` `801686C8`, `hdpIsPtInSphere` `80177CC4`;
- file I/O: `fileioSeek` `80166B40`, `fileioSeekToFile` `80166BB8`, `fileioReadFileAsync` `80166CD0`,
  `fileioAsyncReadCompleted` `80166D00`, `fileioFormatName` `80166E00`, `fileioWaitCdSync` `80166E5C`;
- VRAM and textures: `bitmapRegisterTim` `80131E58`, `bitmapParseContainer` `80131F64`,
  `timIntoVRAM` (`80136A1C`, `8016827C`), `Load4BitClut` `80167A94`, `gpuLoadImageLine` (`80167B00`,
  `80167B44`), `clutAnimStepCycle` `80163BD0`;
- movie streaming: `movieStrNextVlc` `8012DE04`, `movieStrSync` `8012DFD8`, `movieStrKickCd` `8012E080`;
- also `dbInitCsForAModel` `80114368`, `animPickPeriod` `8016D5A0`, `renderNearSplitTri` `80177830`,
  `renderNearSplitQuad` `80177A98`, `GetCurTics` `801788E4`.

The full list is the `game` rows with `masked_exact` 1.000. Rogue Trip keeps several copies of some
routines (three `mathMulMatVec2`, two `timIntoVRAM`): one C function per copy.

### Tier 2: close SingleTrac functions (opcode 0.85 and up, not masked-exact: 112)

Done. Of the 112, 100 are written in C++ and match; 9 are hand-written assembly in TM2 and here
(`renderNearPolys` in `src/main/near_pass.s`; three `hdpWalkPush`, three `hdpRotVecSplit`, `hdpRotTransSVector` and
`hdpApplyParentTransforms` in `src/main/hdp_walk*.s`); 3 turned out to be Sony library code that only looks alike
(`DrawOTag`, `_card_clear`, `_spu_setInTransfer`) and stay asm.

TM2's C is a near-complete draft: the logic is the same and a field or a branch moved. The largest are
`renderNearPolys` `801770C8` (474 words, 0.944), `moviePlay` `8012E0C8` (0.930), `viewCreate`
`80178D44` (0.920), `animControl` `8016D750` (0.911), `vramUploadClut` `80131240` (0.986), the `anim*`
step functions `8016D0A8`–`8016D378`, and `hdpRotVecSplit` (`8016939C`, `8016ABC4`, `8016E62C`).

### Names for calls the overlays already make

Overlay code calls these main-executable functions under `func_` names:

| Address | TM2 name | masked-exact |
|---|---|---|
| `80114368` | `dbInitCsForAModel` | yes |
| `80163F4C` | `mathBoundSVector` | yes |
| `8016408C` | `mathBoundAngle` | yes |
| `801640EC` | `mathBoundSAngle` | yes |
| `8016F740` | `mathMulMatVec2` | yes |
| `80167088` | `fontSetColor` | 0.909 |
| `8016C0A4` | `carPairHeadingDelta` | 0.800 |

### Sony SDK code

The `sdk` rows (403) say which addresses are PsyQ library code: libgte, libgpu, libcd, libsnd, libc.
That list is useful for **leaving them out**: they belong to the SDK, not to the game, and are not to be
matched as game code. Some known ones: `8015A05C` is `RotMatrixYXZ`, `80159DDC` `SetRotMatrix`,
`8015B6D8` `AddPrim`. TM2's SDK units are adapted from MIT sources (see its `THIRD_PARTY.md`).

## Cautions

- **Opcode similarity is evidence, not proof.** `func_80179B68` and `func_80179C1C` both score 0.927
  against TM2's `soundSortInstances`, but NUKE's code shows they are animation-player calls taking an
  `Anim *`. Distrust a pair where two Rogue Trip functions map to one TM2 function, and any pair under
  0.95 that is not masked-exact, until its globals and callees are checked.
- TM2 was built with GCC 2.7.2 (PsyQ 3.x); Rogue Trip with PsyQ 4.4 `cc1psx` (GCC 2.8.1). The comparison
  compiled TM2's C with Rogue Trip's compiler, so the scores reflect the source, not compiler drift.
- **License.** Neither TM2-Decomp nor the Rogue Trip project below carries a license file, so their own
  C is all rights reserved by default (only the MIT-derived SDK files in TM2 are licensed). Names,
  addresses and layout facts are safe to use; copying their C into this repository should wait for the
  author's permission.

## The sister project: Tokatta007/Rogue-Trip-Vacation-2012-Decomp

TM2-Decomp's README links a partial decompilation of **this same executable** (SHA-1
`0575c925…` = ours). It has 202 functions matching byte for byte: the whole PS-Link cable stack
(libcomb, session, packets, lobby, every function that reads link state), `main` (`80133EC0`), 60 BIOS
stubs, GPU/GTE setters and vector math. Facts it established that apply here:

- **Compiler** (see also the C++ note below): game code matches PsyQ 4.4 `CC1PSX.EXE` (GCC 2.8.1) with `-O2 -G8`, maspsx
  `--aspsx-version=2.56`. Flags vary per original file: some units need `-fvolatile`, `game_main.c`
  (the file with `main`) must not use it, and some need `-mno-split-addresses`.
- **Layout:** code `800EFA28`–`800F27B0` and `800F56B0`–`801806C0` with a rodata island
  `800F27B0`–`800F56B0` (jump tables, then strings) between them; data `801806C0`–`801C3240`, sdata from
  `$gp` `801C3240`, bss `801C3720`–`801F5410`.
- **Boundaries:** 1,755 functions (`config/SLUS_006.43.funcs.tsv` here comes from its
  `config/US/funcs.tsv`).
- Its `config/US/tm2_matches.tsv` (285 pairs) compares the two retail binaries; this note's table
  compiles TM2's C with Rogue Trip's compiler instead, which finds more and checks registers.

## The executable is C++ too

Compiled as C, many functions only match with a hand-made flag (`f = 0; if (a) f = b; if (f)`). Compiled with
`cc1plpsx -O2 -fvolatile -G8`, the C++ front end, a plain `if (a && b)` gives that same code. So `src/main` is built
as C++. A model-tree handler table also needed one label per node kind (`hdpKind0`...), as in TM2, even where several
kinds share an address.

## Suggested order for the PS-EXE

1. Split `SLUS_006.43` into functions following the layout above (done).
2. Mark the SDK addresses as library code and leave them in asm (done: `config/SLUS_006.43.sdk.tsv`, checked by `make`).
3. Port the 49 tier-1 functions, renaming globals to Rogue Trip's; rename the overlay prototypes in the
   table above at the same time (done: 47 are C, and every one matched at once with `-O2 -fvolatile`. The
   two left, renderNearSplitTri and renderNearSplitQuad, are hand-written asm in TM2 as well; with
   renderNearPolys and renderNearLinkPrims they are now `src/main/near_pass.s`, kept as asm. Functions that only share TM2's shape keep their address names. The five engine functions the
   overlays call are declared in `include/game.h`).
4. Tier 2 is done (see above). For the rewritten game code, use TM2's `docs/` (car record blocks, game events,
   main loop) for meaning only.

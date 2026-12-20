#!/usr/bin/env python3
"""Write config/<NAME>.BIN.yaml (splat) for a game overlay in disk/us.

usage: tools/gen_overlay_config.py <NAME.BIN> <vram> <text_start> <text_end>
  e.g. tools/gen_overlay_config.py SHELL.BIN 0x801F5410 0x5E8 0x3DF0

The game overlays are one object each, linked as: overlay id word + .rodata, .text, .data
(up to the end of the file, no .bss). The text is split as C (src/<name>/<name>.c, INCLUDE_ASM
per function), so functions can be matched one by one. .rodata and .data stay in their own asm
files (no rodata migration): a function that uses a jump table or other .rodata needs that
rodata moved into the C file when it is matched.
"""
import hashlib
import sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
fname, vram, text_start, text_end = sys.argv[1], int(sys.argv[2], 0), int(sys.argv[3], 0), int(sys.argv[4], 0)
stem = fname[: -len(".BIN")]
low = stem.lower()
data = (root / "disk/us" / fname).read_bytes()
size = len(data)
assert 0 < text_start < text_end <= size, "bad text bounds"

tpl = f"""name: {fname} overlay
sha1: {hashlib.sha1(data).hexdigest()}
options:
  basename: {stem}
  target_path: disk/us/{fname}
  elf_path: build/{stem}.elf
  base_path: ..
  platform: psx
  compiler: PSYQ

  asm_path: asm/{low}
  src_path: src/{low}
  build_path: build

  ld_script_path: linker/{stem}.ld
  ld_dependencies: False

  find_file_boundaries: False
  gp_value: 0x801C3240

  o_as_suffix: True
  use_legacy_include_asm: False

  section_order: [".rodata", ".text", ".data", ".bss"]
  # sections follow each other without padding
  ld_align_section_vram_end: False
  ld_align_segment_vram_end: False

  symbol_addrs_path:
    - config/{stem}.symbol_addrs.txt
  reloc_addrs_path:
    - config/{stem}.reloc_addrs.txt

  undefined_funcs_auto_path: config/{stem}.undefined_funcs_auto.txt
  undefined_syms_auto_path: config/{stem}.undefined_syms_auto.txt

  subalign: 2

  string_encoding: ASCII
  data_string_encoding: ASCII
  rodata_string_guesser_level: 2
  data_string_guesser_level: 2

  include_asm_macro_style: maspsx_hack
segments:
  - name: {low}
    type: code
    start: 0x0
    vram: 0x{vram:08X}
    subsegments:
      - [0x0, rodata, {low}_rodata]   # overlay id word, then .rodata
      - [0x{text_start:X}, c, {low}]
      - [0x{text_end:X}, data, {low}_data]
  - [0x{size:X}]
"""
(root / f"config/{fname}.yaml").write_text(tpl)
sym = root / f"config/{stem}.symbol_addrs.txt"
if not sym.exists():
    sym.write_text(f"// {fname}: the word at 0x{vram:08X} is the overlay id, read by the main executable\n")
print(f"config/{fname}.yaml  size {size:#x}  vram {vram:#x}  text [{text_start:#x}, {text_end:#x})")

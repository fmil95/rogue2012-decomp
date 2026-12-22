#!/usr/bin/env bash
# PsyQ-style compile: cpp -> cc1psx/cc1plpsx (wine) -> maspsx -> GNU as
# usage: cc.sh <in.c|in.cpp> <out.o> <cc1psx.exe|cc1plpsx.exe> <aspsx-version> <G> -- <cflags...>
set -euo pipefail
in=$1 out=$2 cc1=$3 aspsx=$4 g=$5; shift 5; [[ ${1-} == -- ]] && shift
here=$(cd "$(dirname "$0")" && pwd)
python=${PYTHON:-python3}
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
# a .cpp file goes to the C++ front end: preprocess it as C (there is no host cc1plus) with __cplusplus set
lang=(-lang-c); [[ $in == *.cpp ]] && lang=(-x c -D__cplusplus)
# the SDK's own headers (libgpu.h, abs.h, ...) sit next to its bin/ folder
sdk_include=$(cd "$(dirname "$cc1")/../include" && pwd)

mipsel-linux-gnu-cpp -Iinclude -I"$sdk_include" -undef -Wall -Wno-endif-labels "${lang[@]}" -fno-builtin \
    -D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx \
    -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C -DINCLUDE_ASM_USE_MACRO_INC=1 \
    -MMD -MF "$out.d" -MT "$out" "$in" > "$tmp/in.i"
# the object also depends on the asm files that INCLUDE_ASM/INCLUDE_RODATA pull in, so a re-split rebuilds it
sed -nE 's/^[[:space:]]*(INCLUDE_ASM|(LATE_)?INCLUDE_RODATA)\("([^"]+)", *([A-Za-z0-9_]+)\);.*/\3\/\4.s/p' "$in" | sort -u > "$tmp/asm.txt" || true
if [[ -s $tmp/asm.txt ]]; then
    { printf '%s:' "$out"; printf ' %s' $(cat "$tmp/asm.txt"); printf '\n'; sed 's/$/:/' "$tmp/asm.txt"; } >> "$out.d"
fi
WINEDEBUG=-all wine "$cc1" -quiet -mcpu=3000 -mgas -msoft-float -fgnu-linker -G"$g" "$@" "$tmp/in.i" -o "$tmp/out.s"
# gcc puts jump tables under `.align 3`, but ASPSX left them word aligned (8 of the
# overlays' 11 jump tables sit at 4 mod 8), so cap the alignment at a word. In the EXE the tables
# are 8 byte aligned from the start of each original file: KEEP_TABLE_ALIGN=1 for a source that is one
[[ ${KEEP_TABLE_ALIGN-} == 1 ]] || sed -i 's/^\t\.align\t3\r\?$/\t.align\t2/' "$tmp/out.s"
# statics become commons as well, so that the linker puts them at their retail address (the data segment is still asm)
"$python" "$here/maspsx/maspsx.py" --aspsx-version="$aspsx" --expand-div --use-comm-section --use-comm-for-lcomm -G"$g" < "$tmp/out.s" \
  | mipsel-linux-gnu-as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o "$out"

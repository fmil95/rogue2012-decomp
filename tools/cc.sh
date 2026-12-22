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
# maspsx makes the statics commons. The linker then puts them where config/ says they are in retail; with
# BSS_ALIGN set (the EXE) they become the real .sbss and .bss of the file instead, laid out like ASPSX did:
# in order, .sbss aligned to the size up to a word, .bss to BSS_ALIGN. Every section ends on a word
layout=(cat)
[[ -n ${BSS_ALIGN-} ]] && layout=(awk -v align="$BSS_ALIGN" '
    /^\.section \.s?bss/ { sect = $2 }
    /^\t\.comm / {
        split($2, a, ","); n = a[2]
        al = n == 1 ? 1 : n == 2 ? 2 : n <= 4 || sect == ".sbss" ? 4 : align
        printf "\t.balign %d\n%s:\n\t.space %d\n", al, a[1], n; used[sect] = 1; next
    }
    /^\t?\.(data|sdata|rdata|rodata)$|^\t?\.section \.(data|sdata|rodata|rdata)/ { seen[$0] = 1 }
    { print }
    END { for (s in seen) print s "\n\t.balign 4"; if (used[".sbss"]) print ".section .sbss\n\t.balign 4"; if (used[".bss"]) print ".section .bss\n\t.balign 8" }')
"$python" "$here/maspsx/maspsx.py" --aspsx-version="$aspsx" --expand-div --use-comm-section --use-comm-for-lcomm -G"$g" < "$tmp/out.s" \
  | "${layout[@]}" | mipsel-linux-gnu-as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o "$out"

#!/usr/bin/env bash
# Compile every TM2-Decomp unit with PsyQ 4.4 (cc1psx for .c, cc1plpsx for .cpp), the compiler of the
# Rogue Trip main executable, so tools/tm2_match.py can compare the results with SLUS_006.43.
# usage: tm2_build.sh <roguetrip-decomp root> <TM2-Decomp checkout> <out dir>
# A few TM2 C++ menu units do not parse with this front end; they are reported and skipped.
set -uo pipefail
root=$1 tm2=$2 out=$3
mkdir -p "$out"
cc1=$root/include/psyq44/bin/cc1psx.exe
python3 - "$tm2" > "$out/units.txt" <<'EOF'
import json, sys
m = json.load(open(sys.argv[1] + "/BUILD_MANIFEST.json"))
for u in m["units"]:
    print(u["source"], "1" if u.get("fvolatile") else "0")
EOF
build_one() {
  src=$1 vol=$2
  name=$(basename "$src"); name=${name%.*}
  flags=(-O2)
  lang=(-lang-c) cc=$cc1
  [[ $src == *.cpp ]] && lang=(-x c -D__cplusplus) cc=$root/include/psyq44/bin/cc1plpsx.exe
  [[ $vol == 1 ]] && flags+=(-fvolatile)
  mipsel-linux-gnu-cpp -I"$tm2/include" -I"$tm2/include/semantic" -I"$root/include/psyq44/include" \
      -undef "${lang[@]}" -fno-builtin -D__GNUC__=2 -Dmips -D__mips__ -Dpsx -D__psx__ -D_MIPSEL \
      -D_LANGUAGE_C -DLANGUAGE_C "$tm2/$src" > "$out/$name.i" 2> "$out/$name.cpp.err" || return 1
  WINEDEBUG=-all wine "$cc" -quiet -mcpu=3000 -mgas -msoft-float -G8 "${flags[@]}" "$out/$name.i" \
      -o "$out/$name.s" 2> "$out/$name.cc.err" || return 1
  python3 "$root/tools/maspsx/maspsx.py" --aspsx-version=2.56 --expand-div -G8 < "$out/$name.s" 2>/dev/null \
    | mipsel-linux-gnu-as -EL -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o "$out/$name.o" 2> "$out/$name.as.err" \
    || return 1
}
export -f build_one
export root tm2 out cc1
ok=0 fail=0
while read -r src vol; do
  if build_one "$src" "$vol"; then ok=$((ok+1)); else fail=$((fail+1)); echo "FAIL $src"; fi
done < "$out/units.txt"
echo "built $ok, failed $fail"

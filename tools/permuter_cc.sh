#!/usr/bin/env bash
# Compile script for decomp-permuter: permuter_cc.sh [--overlay] <input.c> -o <output.o>
#   default:   main executable (PsyQ 4.4 cc1plpsx, -O2 -fvolatile -fno-builtin -G8, ASPSX 2.56)
#   --overlay: level overlays (same compiler, -G0, ASPSX 2.67); --cxx is the old name
# The permuter works on plain C (pycparser), so the input is compiled as C++ inside an
# extern "C" block: symbols keep their unmangled names, as in src/*/*.cpp.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
aspsx=2.56; g=8; flags=(-O2 -fvolatile -fconserve-space -fno-builtin)
[[ ${1-} == --overlay || ${1-} == --cxx ]] && { aspsx=2.67; g=0; flags=(-O2 -fvolatile); shift; }
in=$(realpath "$1"); shift; [[ $1 == -o ]] && out=$(realpath -m "$2")
cd "$root"
export PYTHON="$root/.venv/bin/python"
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
printf 'extern "C" {\n#include "%s"\n}\n' "$in" > "$tmp/in.cpp"
tools/cc.sh "$tmp/in.cpp" "$out" "${PSYQ44:-include/psyq44}/bin/cc1plpsx.exe" "$aspsx" "$g" -- "${flags[@]}"

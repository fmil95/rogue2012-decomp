#!/usr/bin/env bash
# Compile script for decomp-permuter: permuter_cc.sh [--cxx] <input.c> -o <output.o>
#   default: main executable / SHELL / MEMC style C (PsyQ 4.1 cc1psx, -O2)
#   --cxx:   level overlays (PsyQ 4.4 C++ front end cc1plpsx, -O2 -fvolatile). The permuter
#            works on plain C (pycparser), so the input is compiled as C++ inside an
#            extern "C" block: symbols keep their unmangled names, as in src/<overlay>/*.cpp.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
cxx=0; [[ ${1-} == --cxx ]] && { cxx=1; shift; }
in=$(realpath "$1"); shift; [[ $1 == -o ]] && out=$(realpath -m "$2")
cd "$root"
export PYTHON="$root/.venv/bin/python"
if (( cxx )); then
    tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
    printf 'extern "C" {\n#include "%s"\n}\n' "$in" > "$tmp/in.cpp"
    tools/cc.sh "$tmp/in.cpp" "$out" "${PSYQ44:-include/psyq44}/bin/cc1plpsx.exe" 2.67 0 -- -O2 -fvolatile
else
    tools/cc.sh "$in" "$out" "${PSYQ:-include/psyq}/GNU/CC1PSX.EXE" 2.67 0 -- -O2
fi

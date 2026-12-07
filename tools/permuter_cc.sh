#!/usr/bin/env bash
# Compile script for decomp-permuter: permuter_cc.sh <input.c> -o <output.o>
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
in=$1; shift; [[ $1 == -o ]] && out=$2
PYTHON="$root/.venv/bin/python" tools/cc.sh "$in" "$out" "${PSYQ:-include/psyq}/GNU/CC1PSX.EXE" 2.67 0 -- -O2

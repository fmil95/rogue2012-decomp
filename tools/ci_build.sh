#!/usr/bin/env bash
# CI build, run as root in a clean ubuntu:24.04 container by .github/workflows/progress_report.yml:
# install the tools, split, build, check the match and write build/progress.json.
set -euo pipefail
cd "$(dirname "$0")/.."

if [[ ${SKIP_APT:-} != 1 ]]; then
    export DEBIAN_FRONTEND=noninteractive
    dpkg --add-architecture i386  # cc1plpsx.exe is a 32-bit program
    apt-get -o Acquire::Retries=5 update -q
    apt-get -o Acquire::Retries=5 install -q -y --no-install-recommends \
        ca-certificates git make python3 python3-venv \
        binutils-mipsel-linux-gnu cpp-mipsel-linux-gnu wine wine32:i386
fi

# set wine up once, before the parallel build starts it many times
export WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml="
wineboot --init
wineserver --wait

python3 -m venv .venv
.venv/bin/pip install -q -e "tools/splat[mips]" -r requirements.txt
make setup
make -j"${JOBS:-$(nproc)}"
.venv/bin/python tools/progress.py --report build/progress.json

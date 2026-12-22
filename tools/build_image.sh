#!/usr/bin/env bash
# Build the CI image: the game's files from disk/us and the PsyQ 4.4 compiler and headers, nothing else
# (tools/ci_build.sh installs the public tools).
#
# The package keeps the old name of the repository (packages are not renamed with it).
# It contains copyrighted files: push it ONLY as a private package.
#   tools/build_image.sh
#   docker login ghcr.io -u fmil95      # password: a token (classic) with the write:packages scope
#   docker push ghcr.io/fmil95/rogue2012-decomp:latest
# Then, on the package's settings page on GitHub, check that it is Private and give the
# roguetrip-decomp repository read access (Manage Actions access).
set -euo pipefail
cd "$(dirname "$0")/.."
image=ghcr.io/fmil95/rogue2012-decomp:latest
psyq=${PSYQ44:-include/psyq44}

# only these files are sent to docker
context=$(mktemp -d); trap 'rm -rf "$context"' EXIT
mkdir -p "$context/game" "$context/psyq44/bin"
for config in config/*.yaml; do
    file=$(basename "$config" .yaml)
    [[ -f disk/us/$file ]] || { echo "missing disk/us/$file (see README.md)"; exit 1; }
    cp -L "disk/us/$file" "$context/game/"
done
make -s check-psyq44 PSYQ44="$psyq"
cp -L "$psyq/bin/cc1plpsx.exe" "$context/psyq44/bin/"
cp -rL "$psyq/include" "$context/psyq44/"
find "$context" -name '*:Zone.Identifier' -delete

docker build --platform linux/amd64 -f tools/Dockerfile -t "$image" "$context"
echo "built $image"

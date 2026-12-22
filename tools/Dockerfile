# The files CI needs and that can't be in the repository, built by tools/build_image.sh: the game's files
# and part of the PsyQ SDK. It must only ever be pushed as a PRIVATE package.
FROM scratch

# Links the package to the repository on ghcr.io
LABEL org.opencontainers.image.source=https://github.com/fmil95/roguetrip-decomp

COPY . /

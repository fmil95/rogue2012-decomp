#!/usr/bin/env python3
"""Fail if a PsyQ library function of SLUS_006.43 has been written as C.

usage: check_sdk.py <sdk.tsv> <src dir>
Library code is not decompiled here: every function that config/SLUS_006.43.sdk.tsv marks
confirmed must stay an INCLUDE_ASM in src/main/*.c. Functions marked likely are reported too
(as a note) when they are C, so a match there is a choice made knowingly.
"""
import glob
import os
import re
import sys

sdk_tsv, src = sys.argv[1:]
asm = set()
for path in glob.glob(os.path.join(src, "*.c")):
    asm.update(re.findall(r'INCLUDE_ASM\("[^"]*", (\w+)\)', open(path).read()))
bad, notes = [], []
for line in open(sdk_tsv).readlines()[1:]:
    p = line.rstrip("\n").split("\t")
    va, name, lib, obj, sdk_name, status = p[0], p[2], p[3], p[4], p[5], p[9]
    if name in asm:
        continue
    what = f"{name} ({va}): {lib} {obj} {sdk_name}".rstrip()
    (bad if status == "confirmed" else notes).append(what)
for n in notes:
    print(f"note: likely PsyQ library code written as C: {n}")
for b in bad:
    print(f"error: PsyQ library function written as C: {b}")
if bad:
    print("Library code stays asm (see README.md). Put it back as INCLUDE_ASM.")
    sys.exit(1)

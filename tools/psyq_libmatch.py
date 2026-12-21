#!/usr/bin/env python3
"""Find PsyQ library objects linked into a PS-X EXE.

usage: psyq_libmatch.py [--game tm2_carryover.tsv] <exe> <funcs.tsv> <out.tsv> <psyq lib dir>...

Reads every .LIB archive (and loose .OBJ) in the given PsyQ lib folders (SN Systems LNK objects),
takes each object's .text and searches the executable's code for it. Words are compared with
immediates, branch offsets and jump targets masked, since those change with where things link.
An object matches as a whole first (libraries link whole objects), which keeps short functions
from matching by chance. Objects whose code changed between SDK builds are then matched function
by function: each exported function of 8 words or more, found exactly (masked) in the code.
Last, every other function of 8 words or more is compared by opcode sequence with every SDK
function, for code from an older SDK build than the ones given.

match column:
  object    in a whole object found exactly (masked)
  function  that exported function found exactly (masked)
  weak      an object under 8 words found in several places, or whose fixed words are all
            relocated: not enough on its own
  similar   opcode similarity >= 0.90 with that SDK function (another build of it); dropped
            where --game gives game code that compiles to exactly this function (a
            docs/tm2_carryover.tsv row of kind game with masked_exact 1.000), and weak when
            under 20 words and found more than once
status: confirmed (object, function) or likely (weak, similar)
score: for object/function/weak, the share of words outside relocations that are identical
unmasked (1.000: the same build); for similar, the opcode similarity.

The output lists, for each function start in funcs.tsv that falls in a matched object, the
library, object, the object's exported name at that offset (if any) and the SDK version.
"""
import difflib
import glob
import os
import struct
import sys

CODE_RANGES = [(0x808, 0x3590), (0x6490, 0x914A0)]  # SLUS_006.43 file offsets of code
VRAM, FILE_OFF = 0x800EFA20, 0x800
IMM_OPS = {1, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 32, 33, 34, 35, 36, 37, 38, 40, 41, 42, 43, 46, 50, 58}


SIMILAR = 0.90  # opcode similarity that counts as the same SDK function in another build


def tok(w):
    """an instruction without its registers and immediates"""
    op = w >> 26
    if op == 0:
        return w & 63 if w else -1
    if op == 1:
        return 100 + ((w >> 16) & 31)
    if 16 <= op <= 19:
        return 200 + op * 32 + ((w >> 21) & 31) + (w & 63 if op == 18 and (w >> 25) & 1 else 0) * 1000
    return 64 + op


def mask(w):
    op = w >> 26
    if op in (2, 3):
        return w & 0xFC000000
    if op in IMM_OPS:
        return w & 0xFFFF0000
    return w


class ObjError(Exception):
    pass


def parse_expr(d, i):
    t = d[i]
    i += 1
    if t == 0x00:
        return i + 4
    if t in (0x02, 0x04, 0x06, 0x08, 0x0C, 0x16):
        return i + 2
    if t >= 0x20:
        return parse_expr(d, parse_expr(d, i))
    raise ObjError(f"expression type {t:#x}")


def parse_obj(d):
    """-> {section name: bytes}, [(name, section name, offset)], {section name: set(patched word offsets)}"""
    if d[:4] != b"LNK\x02":
        raise ObjError("not an LNK object")
    i = 4
    secname, data, patches, xdefs = {}, {}, {}, []
    cur = None
    while i < len(d):
        op = d[i]
        i += 1
        if op == 0:
            break
        elif op == 2:  # code
            n, = struct.unpack_from("<H", d, i)
            data.setdefault(cur, bytearray()).extend(d[i + 2:i + 2 + n])
            i += 2 + n
        elif op == 6:  # switch section
            cur, = struct.unpack_from("<H", d, i)
            i += 2
        elif op == 8:  # uninitialised bytes
            n, = struct.unpack_from("<I", d, i)
            data.setdefault(cur, bytearray()).extend(bytes(n))
            i += 4
        elif op == 10:  # patch
            off, = struct.unpack_from("<H", d, i + 1)
            patches.setdefault(cur, set()).add(off & ~3)
            i = parse_expr(d, i + 3)
        elif op == 12:  # XDEF
            _, sec, off, n = struct.unpack_from("<HHIB", d, i)
            xdefs.append((d[i + 9:i + 9 + n].decode("latin-1"), sec, off))
            i += 9 + n
        elif op == 14:  # XREF
            i += 3 + d[i + 2]
        elif op == 16:  # section
            sec, = struct.unpack_from("<H", d, i)
            n = d[i + 5]
            secname[sec] = d[i + 6:i + 6 + n].decode("latin-1")
            i += 6 + n
        elif op == 18:  # local symbol
            i += 7 + d[i + 6]
        elif op == 28:  # file name
            i += 3 + d[i + 2]
        elif op == 46:  # cpu
            i += 1
        elif op == 48:  # XBSS
            i += 9 + d[i + 8]
        elif op in (50, 60):
            i += 2
        elif op == 52:
            i += 3
        elif op == 54:
            i += 4
        elif op == 56:
            i += 6
        elif op == 58:
            i += 8
        elif op == 74:  # function start
            i += 28 + d[i + 28] + 1
        elif op in (76, 78, 80):
            i += 10
        elif op == 82:  # def
            i += 16 + d[i + 16] + 1
        elif op == 84:  # def2
            dims, = struct.unpack_from("<H", d, i + 16)
            j = i + 18 + 4 * dims
            j += 1 + d[j]
            i = j + 1 + d[j]
        else:
            raise ObjError(f"record {op} at {i - 1:#x}")
    named = lambda s: secname.get(s, str(s))
    return ({named(k): bytes(v) for k, v in data.items()},
            [(n, named(s), o) for n, s, o in xdefs],
            {named(k): v for k, v in patches.items()})


def lib_objects(path):
    d = open(path, "rb").read()
    if d[:4] == b"LNK\x02":
        yield os.path.basename(path), d
        return
    if d[:4] != b"LIB\x01":
        return
    i = 4
    while i + 20 <= len(d):
        name = d[i:i + 8].decode("latin-1").strip()
        hdr, size = struct.unpack_from("<II", d, i + 12)
        if size == 0:
            break
        yield name, d[i + hdr:i + size]
        i += size


def main():
    args = sys.argv[1:]
    game = set()
    if args[0] == "--game":
        for line in open(args[1]).readlines()[1:]:
            p = line.rstrip("\n").split("\t")
            if p[0] == "game" and p[8] == "1.000":
                game.add(int(p[1], 16))
        args = args[2:]
    exe_path, funcs_path, out_path, *lib_dirs = args
    exe = open(exe_path, "rb").read()
    words = {}
    for lo, hi in CODE_RANGES:
        for off in range(lo, hi, 4):
            words[off] = struct.unpack_from("<I", exe, off)[0]
    masked = {o: mask(w) for o, w in words.items()}
    index = {}
    for lo, hi in CODE_RANGES:
        for off in range(lo, hi - 12, 4):
            index.setdefault((masked[off], masked[off + 4], masked[off + 8]), []).append(off)

    found = {}  # exe offset -> best (rank, exact, version, lib, obj, length, xdefs, kind, distinct words)
    sdk_funcs = []  # every exported SDK function: (opcode tokens, lib, obj, name, version)
    bad = 0
    for lib_dir in lib_dirs:
        version = os.path.basename(os.path.dirname(os.path.abspath(lib_dir)))
        for path in sorted(glob.glob(os.path.join(lib_dir, "*.lib")) + glob.glob(os.path.join(lib_dir, "*.LIB"))
                           + glob.glob(os.path.join(lib_dir, "*.obj")) + glob.glob(os.path.join(lib_dir, "*.OBJ"))):
            lib = os.path.basename(path).lower()
            for obj, d in lib_objects(path):
                try:
                    secs, xdefs, patches = parse_obj(d)
                except (ObjError, struct.error, IndexError):
                    bad += 1
                    continue
                text = secs.get(".text", b"")
                n = len(text) // 4
                if n < 3:
                    continue
                tw = struct.unpack(f"<{n}I", text[:n * 4])
                tm = [mask(w) for w in tw]
                pset = patches.get(".text", set())
                names = {o: name for name, s, o in xdefs if s == ".text"}
                starts = sorted(o // 4 for o in names) + [n]
                for a, b in zip(starts, starts[1:]):
                    if b - a >= 8:
                        sdk_funcs.append(([tok(w) for w in tw[a:b]], lib, obj, names[4 * a], version))
                pieces = [("object", 0, n)]
                pieces += [("function", a, b) for a, b in zip(starts, starts[1:]) if b - a >= 8]
                for kind, a, b in pieces:
                    m = b - a
                    for off in index.get((tm[a], tm[a + 1], tm[a + 2]), []):
                        if all(masked.get(off + 4 * k) == tm[a + k] for k in range(m)):
                            clean = [k for k in range(a, b) if 4 * k not in pset]
                            same = [k for k in clean if words[off + 4 * (k - a)] == tw[k]]
                            exact = len(same) / len(clean) if clean else 1.0
                            distinct = sum(1 for k in same if tw[k] not in (0, 0x03E00008))  # not nop / jr ra
                            prev = found.get(off)
                            rank = (kind == "object", m, exact)
                            if prev is None or rank > prev[0]:
                                found[off] = (rank, exact, version, lib, obj, m,
                                              {o - 4 * a: nm for o, nm in names.items()}, kind, distinct)
    # drop matches covered by a longer match
    spans = sorted(found.items(), key=lambda kv: kv[1][0], reverse=True)
    taken, keep = set(), {}
    for off, m in spans:
        cells = range(off, off + 4 * m[5], 4)
        if any(c in taken for c in cells):
            continue
        taken.update(cells)
        keep[off] = m
    # a short object that matches in several places, or whose only fixed words are relocated,
    # says little on its own
    copies = {}
    for m in keep.values():
        copies[(m[3], m[4])] = copies.get((m[3], m[4]), 0) + 1
    kinds = [m[7] for m in keep.values()]
    print(f"{kinds.count('object')} whole objects and {kinds.count('function')} single functions matched, "
          f"{bad} objects unreadable", file=sys.stderr)

    funcs = []
    for line in open(funcs_path).readlines()[1:]:
        va, w, name = line.rstrip("\n").split("\t")[:3]
        funcs.append((int(va, 16), int(w), name))
    rows = {}
    for off, (_, exact, version, lib, obj, n, xd, kind, distinct) in sorted(keep.items()):
        start, end = off - FILE_OFF + VRAM, off - FILE_OFF + VRAM + 4 * n
        if n < 8 and (copies[(lib, obj)] > 1 or distinct < 2 or exact < 1.0):
            kind = "weak"
        for va, w, name in funcs:
            if start <= va < end:
                rows[va] = (va, w, name, lib, obj, xd.get(va - start, ""), version, f"{exact:.3f}", kind)

    # older or newer builds of an SDK function: closest SDK function by opcode sequence
    similar = {}
    for va, w, name in funcs:
        if va in rows or va in game or w < 8:
            continue
        off = va - VRAM + FILE_OFF
        rt = [tok(x) for x in struct.unpack_from(f"<{w}I", exe, off)]
        sm = difflib.SequenceMatcher(autojunk=False)
        sm.set_seq2(rt)
        best = (0.0, None)
        for ts, lib, obj, nm, version in sdk_funcs:
            if not 0.8 * w <= len(ts) <= 1.25 * w:
                continue
            sm.set_seq1(ts)
            if sm.real_quick_ratio() <= best[0] or sm.quick_ratio() <= best[0]:
                continue
            r = sm.ratio()
            if r > best[0]:
                best = (r, (lib, obj, nm, version))
        if best[0] >= SIMILAR:
            lib, obj, nm, version = best[1]
            similar[va] = (va, w, name, lib, obj, nm, version, f"{best[0]:.3f}", "similar")
    seen = {}
    for r in similar.values():
        seen[(r[3], r[4], r[5])] = seen.get((r[3], r[4], r[5]), 0) + 1
    for va, r in similar.items():
        rows[va] = r[:8] + ("weak",) if r[1] < 20 and seen[(r[3], r[4], r[5])] > 1 else r

    with open(out_path, "w") as f:
        f.write("va\twords\tname\tlib\tobject\tsdk_name\tsdk\tscore\tmatch\tstatus\n")
        for va in sorted(rows):
            status = "confirmed" if rows[va][8] in ("object", "function") else "likely"
            f.write("\t".join([f"{va:08X}"] + [str(x) for x in rows[va][1:]] + [status]) + "\n")
    c = {}
    for r in rows.values():
        c[r[8]] = c.get(r[8], 0) + 1
    print(f"{len(rows)} functions: " + ", ".join(f"{v} {k}" for k, v in sorted(c.items())), file=sys.stderr)


if __name__ == "__main__":
    main()

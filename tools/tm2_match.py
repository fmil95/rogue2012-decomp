#!/usr/bin/env python3
"""Score Rogue Trip main-exe functions against TM2-Decomp functions compiled with the same compiler.

usage: tm2_match.py <SLUS_006.43> <funcs.tsv> <tm2 obj dir> <out.tsv>
  funcs.tsv: va, words, name per function (tab separated, header line first)
  tm2 obj dir: TM2-Decomp units compiled with PsyQ 4.4 cc1psx (tools/tm2_build.sh)
For each RT function of 8+ words, the best TM2 function of similar length by opcode sequence
(registers, immediates and targets ignored) is reported with:
  opcode_ratio  difflib similarity of the opcode sequences
  masked_exact  share of words identical once immediates, branch offsets and jump targets
                are masked (1.000: TM2's C already gives RT's code, registers included)
  kind          sdk when the TM2 unit is Sony library code, game otherwise
"""
import difflib
import glob
import os
import struct
import sys

exe_path, funcs_path, objdir, out_path = sys.argv[1:]

SPECIAL = {0: "sll", 2: "srl", 3: "sra", 4: "sllv", 6: "srlv", 7: "srav", 8: "jr", 9: "jalr", 12: "syscall",
           13: "break", 16: "mfhi", 17: "mthi", 18: "mflo", 19: "mtlo", 24: "mult", 25: "multu", 26: "div",
           27: "divu", 32: "add", 33: "addu", 34: "sub", 35: "subu", 36: "and", 37: "or", 38: "xor", 39: "nor",
           42: "slt", 43: "sltu"}
OPS = {2: "j", 3: "jal", 4: "beq", 5: "bne", 6: "blez", 7: "bgtz", 8: "addi", 9: "addiu", 10: "slti",
       11: "sltiu", 12: "andi", 13: "ori", 14: "xori", 15: "lui", 32: "lb", 33: "lh", 34: "lwl", 35: "lw",
       36: "lbu", 37: "lhu", 38: "lwr", 40: "sb", 41: "sh", 42: "swl", 43: "sw", 46: "swr", 50: "lwc2", 58: "swc2"}


def tok(w):
    if w == 0:
        return "nop"
    op = w >> 26
    if op == 0:
        f = w & 63
        if f == 33 and ((w >> 16) & 31) == 0:
            return "move"
        return SPECIAL.get(f, f"sp{f}")
    if op == 1:
        return {0: "bltz", 1: "bgez", 16: "bltzal", 17: "bgezal"}.get((w >> 16) & 31, "regimm")
    if 16 <= op <= 19:
        rs = (w >> 21) & 31
        if op == 18 and rs >= 16:
            return "cop2op"
        return f"cop{op - 16}.{rs}"
    if op == 9 and ((w >> 21) & 31) == 0:
        return "li"
    return OPS.get(op, f"op{op}")


IMM_OPS = {1, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 32, 33, 34, 35, 36, 37, 38, 40, 41, 42, 43, 46, 50, 58}
SDK_UNITS = ("sdk_", "lib_r", "gte_", "gpu_", "bios", "cd_", "GetDispEnv", "check_rect")


def mask(w):
    """Drop what relocation or layout changes: jump targets, immediates, branch offsets."""
    op = w >> 26
    if op in (2, 3):
        return w & 0xFC000000
    if op in IMM_OPS:
        return w & 0xFFFF0000
    return w


def kind(unit):
    return "sdk" if unit.startswith(SDK_UNITS) else "game"


def toks(data):
    return [tok(w) for w in struct.unpack(f"<{len(data) // 4}I", data)]


# Rogue Trip side
exe = open(exe_path, "rb").read()
rt = []
for line in open(funcs_path):
    if line.startswith("va") or not line.strip():
        continue
    va, words, name = line.split("\t")[:3]
    va, words = int(va, 16), int(words)
    off = va - 0x800EFA20 + 0x800
    rt.append((va, name.strip(), toks(exe[off:off + words * 4])))


# TM2 side: read FUNC symbols out of each relocatable object
def elf_funcs(path):
    d = open(path, "rb").read()
    if d[:4] != b"\x7fELF":
        return []
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    secs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    out = []
    for s in secs:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = secs[s[6]]
        for i in range(s[5] // 16):
            nm, val, size, info, other, shndx = struct.unpack_from("<IIIBBH", d, s[4] + i * 16)
            if info & 15 != 2 or size == 0 or shndx >= len(secs):
                continue
            name = d[strtab[4] + nm:d.index(b"\0", strtab[4] + nm)].decode()
            sec = secs[shndx]
            out.append((name, d[sec[4] + val:sec[4] + val + size]))
    return out


tm2 = []
for o in sorted(glob.glob(os.path.join(objdir, "*.o"))):
    unit = os.path.basename(o)[:-2]
    for name, data in elf_funcs(o):
        tm2.append((name, unit, toks(data), data))
print(f"RT functions: {len(rt)}, TM2 compiled functions: {len(tm2)}", file=sys.stderr)

rows = []
for va, rname, rs in rt:
    n = len(rs)
    if n < 8:
        continue  # tiny functions match everything
    best = (0.0, None)
    sm = difflib.SequenceMatcher(autojunk=False)
    sm.set_seq2(rs)
    for name, unit, ts, data in tm2:
        m = len(ts)
        if m < n * 0.6 or m > n / 0.6:
            continue
        sm.set_seq1(ts)
        if sm.real_quick_ratio() <= best[0] or sm.quick_ratio() <= best[0]:
            continue
        r = sm.ratio()
        if r > best[0]:
            best = (r, (name, unit, m, data))
    if best[1]:
        name, unit, m, data = best[1]
        off = va - 0x800EFA20 + 0x800
        exact = 0.0
        if m == n:
            a = struct.unpack(f"<{n}I", exe[off:off + n * 4])
            b = struct.unpack(f"<{n}I", data)
            exact = sum(1 for x, y in zip(a, b) if mask(x) == mask(y)) / n
        rows.append((kind(unit), va, rname, n, name, unit, m, best[0], exact))

with open(out_path, "w") as f:
    f.write("kind\trt_va\trt_name\trt_words\ttm2_name\ttm2_unit\ttm2_words\topcode_ratio\tmasked_exact\n")
    for k, va, rname, n, name, unit, m, r, e in sorted(rows, key=lambda x: (x[0], -x[8], -x[7], x[1])):
        f.write(f"{k}\t{va:08X}\t{rname}\t{n}\t{name}\t{unit}\t{m}\t{r:.3f}\t{e:.3f}\n")
for k in ("game", "sdk"):
    rs = [x for x in rows if x[0] == k]
    print(f"{k}: {len(rs)} scored, {sum(1 for x in rs if x[8] == 1.0)} masked-exact, "
          f"{sum(1 for x in rs if x[7] >= 0.95)} >= 0.95, {sum(1 for x in rs if 0.85 <= x[7] < 0.95)} 0.85-0.95",
          file=sys.stderr)

#!/usr/bin/env python3
"""Decompilation progress of the game code (PsyQ library code excluded).

    .venv/bin/python tools/progress.py                 # table for every binary
    .venv/bin/python tools/progress.py --files         # ... with the source files of each
    .venv/bin/python tools/progress.py SHELL.BIN       # only these binaries
    .venv/bin/python tools/progress.py --report build/progress.json
                                                       # report for tools/progress_site.py

Run `make` first: the numbers are read from the built .elf files, and only a build that matches the
original (sha1 in config/<file>.yaml) is counted.

* Game code = the functions of the `cpp` subsegments of config/<file>.yaml. Left out, as they are not
  meant to be decompiled:
    - PsyQ library code: `asm` subsegments, the functions config/SLUS_006.43.sdk.tsv marks confirmed,
      and MOVIE.BIN (all libpress);
    - hand-written assembly (`hasm` subsegments, kept as asm in src/main/*.s).
* A function is decompiled when it is compiled from C++. One that is still asm (INCLUDE_ASM) carries a
  `<name>.NON_MATCHING` symbol; a C draft under `#ifdef NON_MATCHING` does not count.
* Data = the rodata, data and sdata subsegments, in bytes. It counts as decompiled when it comes from the
  C++ file (`.rodata`, `.data`), except for what INCLUDE_RODATA still takes from asm. The data
  of the PsyQ libraries (the `sdk_*` subsegments of SLUS_006.43) is not counted, like their code.
"""
import argparse
import hashlib
import json
import sys
from pathlib import Path

import yaml
from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
SECTIONS = ("rodata", "data", "sdata")
LIBRARY_ONLY = {"MOVIE.BIN"}


def subsegments(config):
    """(type, name, vram start, vram end) of every subsegment of the config's code segments."""
    segments = config["segments"]
    starts = [s["start"] if isinstance(s, dict) else s[0] for s in segments]
    for i, seg in enumerate(segments):
        if not isinstance(seg, dict) or seg.get("type") != "code":
            continue
        base = seg["vram"] - seg["start"]
        subs = [s for s in seg["subsegments"] if isinstance(s, list)]  # .sbss and .bss have no bytes in the file
        ends = [s[0] for s in subs[1:]] + [starts[i + 1]]
        for (start, kind, name), end in zip(subs, ends):
            yield kind, name, start + base, end + base


def library_functions(target):
    """Addresses of the functions known to be PsyQ library code."""
    table = ROOT / "config" / f"{target}.sdk.tsv"
    if not table.is_file():
        return set()
    rows = [line.split("\t") for line in table.read_text().splitlines()[1:]]
    return {int(r[0], 16) for r in rows if r[-1] == "confirmed"}


def measure(target):
    """Counts of one binary, or None when its build does not match the original."""
    config = yaml.safe_load((ROOT / "config" / f"{target}.yaml").read_text())
    built = ROOT / "build" / target
    if not built.is_file() or hashlib.sha1(built.read_bytes()).hexdigest() != config["sha1"]:
        return None

    functions, asm, sizes = {}, set(), {}
    with open(ROOT / config["options"]["elf_path"], "rb") as f:
        for sym in ELFFile(f).get_section_by_name(".symtab").iter_symbols():
            addr = sym["st_value"]
            if sym.name.endswith(".NON_MATCHING"):
                asm.add(addr)
            elif sym["st_size"]:
                sizes[addr] = sym["st_size"]
                if sym["st_info"]["type"] == "STT_FUNC":
                    functions[addr] = sym.name

    library = library_functions(target)
    files, data = {}, {s: [0, 0] for s in SECTIONS}
    for kind, name, lo, hi in subsegments(config):
        section = kind.lstrip(".")
        if kind == "cpp":
            row = files.setdefault(name, [0, 0, 0, 0])  # functions done, total, bytes done, total
            starts = sorted(a for a in functions if lo <= a < hi)
            for addr, end in zip(starts, starts[1:] + [hi]):
                if addr in library:
                    continue
                done = addr not in asm
                row[0] += done
                row[1] += 1
                row[2] += (end - addr) * done
                row[3] += end - addr
        elif section in data and not name.startswith("sdk_"):
            still_asm = sum(sizes.get(a, 0) for a in asm if lo <= a < hi) if kind.startswith(".") else hi - lo
            data[section][0] += hi - lo - still_asm
            data[section][1] += hi - lo

    totals = [sum(col) for col in zip(*files.values())]
    measures = dict(zip(("matched_functions", "total_functions", "matched_code", "total_code"), totals))
    measures["matched_data"], measures["total_data"] = (sum(col) for col in zip(*data.values()))
    for section, (done, total) in data.items():
        measures[f"matched_data_{section}"], measures[f"total_data_{section}"] = done, total
    return {"id": target.removesuffix(".BIN").lower().replace("_006.43", ""), "name": target,
            "measures": measures, "files": files}


def percent(done, total):
    return f"{100 * done / total:6.2f}%" if total else "     - "


def row_text(name, m):
    return (f"{name:<14}{m['matched_functions']:>5} / {m['total_functions']:<5}"
            f"{percent(m['matched_functions'], m['total_functions'])}"
            f"{m['matched_code']:>9,} / {m['total_code']:<9,}{percent(m['matched_code'], m['total_code'])}"
            f"{m['matched_data']:>9,} / {m['total_data']:<9,}{percent(m['matched_data'], m['total_data'])}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("targets", nargs="*", help="binaries (default: all)")
    ap.add_argument("--files", action="store_true", help="also list the source files")
    ap.add_argument("--report", metavar="JSON", help="write the report for tools/progress_site.py")
    args = ap.parse_args()

    known = [p.name.removesuffix(".yaml") for p in (ROOT / "config").glob("*.yaml")]
    known = sorted(set(known) - LIBRARY_ONLY, key=lambda t: (t.endswith(".BIN"), t))  # SLUS_006.43 first
    if unknown := set(args.targets) - set(known):
        sys.exit(f"progress: not a binary with game code: {', '.join(sorted(unknown))}")

    results, bad = [], []
    for target in args.targets or known:
        result = measure(target)
        results.append(result) if result else bad.append(target)
    if bad:
        sys.exit(f"progress: these builds do not match the original, run `make`: {', '.join(bad)}")

    total = {k: sum(r["measures"][k] for r in results) for k in results[0]["measures"]}
    if args.report:
        out = Path(args.report)
        out.parent.mkdir(parents=True, exist_ok=True)
        categories = [{k: r[k] for k in ("id", "name", "measures")} for r in results]
        out.write_text(json.dumps({"measures": total, "categories": categories}, indent=1) + "\n")
        print(f"progress: wrote {out}")
        return

    print(f"{'file':<14}{'functions':>13}{'':>7}{'code bytes':>21}{'':>7}{'data bytes':>21}")
    for r in results:
        print(row_text(r["name"], r["measures"]))
        if args.files:
            for name, (fd, ft, cd, ct) in r["files"].items():
                print(f"  {name:<12}{fd:>5} / {ft:<5}{percent(fd, ft)}{cd:>9,} / {ct:<9,}{percent(cd, ct)}")
    print(row_text("total", total))


if __name__ == "__main__":
    main()

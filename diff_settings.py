import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
# every config/<file>.yaml is a target: SLUS_006.43 and the <NAME>.BIN overlays
TARGETS = sorted(p.name[: -len(".yaml")] for p in (ROOT / "config").glob("*.yaml"))


def map_file(target):
    return f"{target[: -len('.BIN')] if target.endswith('.BIN') else target}.map"


def add_custom_arguments(parser):
    parser.add_argument("-t", "--target", choices=TARGETS,
                        help="binary to diff (default: the one whose map has the function)")


def find_target(name):
    # the overlays share one load address, so a func_<addr> name can exist in several of them
    hits = []
    for t in TARGETS:
        p = ROOT / "build" / map_file(t)
        if p.is_file() and re.search(rf"\s{re.escape(name)}\s*$", p.read_text(errors="replace"), re.M):
            hits.append(t)
    if len(hits) == 1:
        return hits[0]
    if not hits:
        raise SystemExit(f"diff_settings: {name} is in no build/*.map; run make first, or pass -t")
    raise SystemExit(f"diff_settings: {name} is in {', '.join(hits)}; pick one with -t")


def apply(config, args):
    t = getattr(args, "target", None) or find_target(args.start)
    config["arch"] = "mipsel"
    config["baseimg"] = f"disk/us/{t}"
    config["myimg"] = f"build/{t}"
    config["mapfile"] = f"build/{map_file(t)}"
    config["map_format"] = "gnu"
    config["source_directories"] = ["src", "include"]
    config["build_system"] = "make"
    config["make_command"] = ["make"]
    config["objdump_executable"] = "mipsel-linux-gnu-objdump"

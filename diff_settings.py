import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
TARGETS = {"main": "SLUS_006.43", "movie": "MOVIE.BIN"}
MAPS = {"SLUS_006.43": "SLUS_006.43.map", "MOVIE.BIN": "MOVIE.map"}


def add_custom_arguments(parser):
    parser.add_argument("-t", "--target", choices=list(TARGETS.values()),
                        help="binary to diff (default: the one whose map has the function)")


def find_target(name):
    for t, m in MAPS.items():
        p = ROOT / "build" / m
        if p.is_file() and re.search(rf"\s{re.escape(name)}\s*$", p.read_text(errors="replace"), re.M):
            return t
    return "SLUS_006.43"


def apply(config, args):
    t = getattr(args, "target", None) or find_target(args.start)
    config["arch"] = "mipsel"
    config["baseimg"] = f"disk/us/{t}"
    config["myimg"] = f"build/{t}"
    config["mapfile"] = f"build/{MAPS[t]}"
    config["map_format"] = "gnu"
    config["source_directories"] = ["src", "include"]
    config["build_system"] = "make"
    config["make_command"] = ["make"]
    config["objdump_executable"] = "mipsel-linux-gnu-objdump"

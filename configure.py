#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration, such as the tool
# versions and the base compiler flags. The source files are in objects.py.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from datetime import datetime
from pathlib import Path
from typing import List

from objects import LIB_INCLUDE_FLAGS, add_new_sources, game_libs
from tools.project import (
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
# In build date order, so that #if VERSION >= works. include/BuildSettings.h
# has the same list.
VERSIONS = [
    "US_DEMO",  # 0, 2005-06-07 21:39, the USA and Europe demo
    "JP_DEMO",  # 1, 2005-06-07 22:12
    "GYQJ01",   # 2, 2005-06-22, Japan
    "GYQE01",   # 3, 2005-07-23, USA
    "GYQP01",   # 4, 2005-09-23, Europe
]
DEFAULT_VERSION = VERSIONS.index("GYQE01")

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--build-file",
    metavar="FILE",
    type=Path,
    default=Path("build.ninja"),
    help="ninja file to write (default: build.ninja)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)"
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--build-date",
    metavar="DATE",
    help="date stamp for a mod, as Ver.yy/mm/dd-HH:MM:SS, or 'now' for the time "
    "configure.py runs (default: the original date; needs --non-matching)",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.build_file = args.build_file
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20250812"
config.dtk_tag = "v1.7.1"
config.objdiff_tag = "v3.7.3"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.0-beta.5"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = [Path("objects.py")]

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Generated headers go here. The compiler warns about an include folder that doesn't exist.
Path(f"build/{config.version}/include").mkdir(parents=True, exist_ok=True)

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-proc gekko",
    "-nodefaults",
    "-Cpp_exceptions off",
    "-RTTI off",
    "-fp hard",
    "-fp_contract on",
    "-O4,p",
    "-maxerrors 1",
    "-enum int",
    "-inline auto",
    "-str reuse,readonly",
    "-nosyspath",
    "-use_lmw_stmw on",
    "-sdata 8",
    "-sdata2 8",
    f"-DVERSION={version_num}",
    "-i include",
    f"-i build/{config.version}/include",
    *LIB_INCLUDE_FLAGS,
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

config.linker_version = "GC/1.3.2"


def custom_build_date_flags(date: str) -> List[str]:
    """Writes a mod's date stamp to a header. Returns the flags that make build_date.c use it."""
    date_format = "Ver.%y/%m/%d-%H:%M:%S"
    if date == "now":
        date = datetime.now().strftime(date_format)
    try:
        valid = datetime.strptime(date, date_format).strftime(date_format) == date
    except ValueError:
        valid = False
    if not valid:
        parser.error(f"--build-date: {date!r} isn't 'now' or a date like Ver.05/07/23-11:48:04")
    if not config.non_matching:
        parser.error("--build-date needs --non-matching: the original has its own date")

    include_dir = config.build_dir / config.version / "include"
    header = include_dir / "custom_build_date.h"
    text = f'#define CUSTOM_BUILD_DATE "{date}"\n'
    # Written only when it changes, so that the same date doesn't rebuild build_date.c.
    if not header.is_file() or header.read_text(encoding="utf-8") != text:
        include_dir.mkdir(parents=True, exist_ok=True)
        header.write_text(text, encoding="utf-8")
    return ["-DUSE_CUSTOM_BUILD_DATE", f"-i {include_dir.as_posix()}"]


build_date_flags = custom_build_date_flags(args.build_date) if args.build_date is not None else []

config.warn_missing_config = True
config.warn_missing_source = False
config.libs = game_libs(config, version_num, cflags_base, build_date_flags)
new_sources = add_new_sources(config)

# Links a mod's new files after their module's own files. Called once per module.
MODULE_IDS = {"main": 0, "debug": 1, "menus": 2, "game": 3}


def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    for module, names in new_sources.items():
        if MODULE_IDS[module] == module_id:
            return objects + names
    return objects


config.link_order_callback = link_order_callback

# the rels don't strip their unused functions/data
config.rel_strip_partial = False

# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    # ProgressCategory("game", "Game Code"),
    # ProgressCategory("sdk", "SDK Code"),
]
# config.progress_each_module = args.verbose
config.progress_each_module = True
config.progress_modules = False
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)

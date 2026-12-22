#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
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
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# The libraries Nintendo and Metrowerks supplied live in libs/, one folder per
# library, each with its own src/ and include/. The game's own code is in src/
# and include/. The C library headers (stl) come last, as before.
LIB_INCLUDE_FLAGS = [
    "-i libs/Dolphin/include",
    "-i libs/PowerPC_EABI_Support/include",
    "-i libs/Musyx/include",
    "-i libs/C3/include",
    "-i libs/HVQM4/include",
    "-i libs/PowerPC_EABI_Support/include/stl",
]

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

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
    "-O4,p",
    "-sym on",
    "-inline deferred",
    # "-pool off",
    "-requireprotos",
    "-fp_contract on",
]

config.linker_version = "GC/1.3.2"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object], flags: list[str] = cflags_base, extra_cflags: list[str] = []) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": flags + extra_cflags,
        "host": False,
        "objects": objects,
    }

def RuntimeLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.6",
        "cflags": flags + extra_cflags,
        "host": False,
        "objects": objects,
    }
def MusyxLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": flags + extra_cflags,
        "host": False,
        "objects": objects,
    }
def DebuggerLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5",
        "cflags": flags + extra_cflags,
        "host": False,
        "objects": objects,
    }
def TRKLib(lib_name:str, objects:List[object], flags :list[str]= cflags_base, extra_cflags:list[str]=[]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.6",
        "cflags": flags + extra_cflags,
        "host": False,
        "objects": objects,
    }

# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        # "progress_category": lib_name,
        "mw_version": "GC/2.6",
        "cflags": cflags_rel,
        "host": True,
        "objects": objects,
    }



def MatchingFor(*versions):
    """The object matches, and is linked, in these versions only."""
    return config.version in versions


# Matches in every version checked so far. An object that doesn't yet match in
# GYQJ01 is MatchingFor("GYQE01"). docs/versions.md lists what differs.
Matching = MatchingFor("GYQE01", "GYQJ01")
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching

config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    RuntimeLib(
        "Runtime",
        [
            Object(Matching, "Dolphin/Runtime/__va_arg.c"),
            Object(Matching, "Dolphin/Runtime/global_destructor_chain.c"),
            Object(Matching, "Dolphin/Runtime/runtime.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/Runtime/__init_cpp_exceptions.cpp"),
            Object(Matching, "Dolphin/Runtime/Gecko_ExceptionPPC.cp",
                extra_cflags=["-inline deferred", "-Cpp_exceptions on"],
            ),
            Object(Matching, "Dolphin/Runtime/GCN_mem_alloc.c"),
            Object(Matching, "Dolphin/Runtime/__mem.c", 
                   extra_cflags=["-inline deferred"]),
        ],
    ),
    RuntimeLib(
        "MSL_C",
        [
            Object(Matching, "Dolphin/MSL_C/PPC_EABI/abort_exit.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/MSL_C/MSL_Common/alloc.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/ansi_files.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/MSL_C/MSL_Common_Embedded/ansi_fp.c",
                   extra_cflags=["-inline deferred", "-str pool"],
            ),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/buffer_io.c"),
            Object(Matching, "Dolphin/MSL_C/PPC_EABI/critical_regions.gamecube.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/ctype.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/direct_io.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/errno.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/file_io.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/FILE_POS.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/mbstring.c",
                   extra_cflags=["-inline noauto,deferred"],
            ),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/mem.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/mem_funcs.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/misc_io.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/printf.c",
                   extra_cflags=["-inline deferred", "-str pool"],
            ),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/rand.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/string.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/wchar_io.c"),
            Object(Matching, "Dolphin/MSL_C/PPC_EABI/uart_console_io_gcn.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common/float.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_acos.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_asin.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_atan2.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_fmod.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_pow.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_rem_pio2.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_cos.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_rem_pio2.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_sin.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_tan.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_atan.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_copysign.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_cos.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_floor.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_frexp.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ldexp.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_modf.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_sin.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_tan.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_acos.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_asin.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_atan2.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_exp.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_fmod.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_pow.c"),
            Object(Matching, "Dolphin/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_sqrt.c"),
            Object(Matching, "Dolphin/MSL_C/PPC_EABI/math_ppc.c"),
        ],
        extra_cflags=["-inline deferred"]
    ),
    DolphinLib(
        "base",
        [
            Object(Matching, "Dolphin/base/PPCArch.c"),
        ],
    ),
    DolphinLib(
        "OS",
        [
            Object(Matching, "Dolphin/os/OS.c"),
            Object(Matching, "Dolphin/os/OSAlarm.c"),
            Object(Matching, "Dolphin/os/OSAlloc.c"),
            Object(Matching, "Dolphin/os/OSArena.c"),
            Object(Matching, "Dolphin/os/OSAudioSystem.c"),
            Object(Matching, "Dolphin/os/OSCache.c"),
            Object(Matching, "Dolphin/os/OSContext.c"),
            Object(Matching, "Dolphin/os/OSError.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/os/OSExec.c"),
            Object(Matching, "Dolphin/os/OSFont.c"),
            Object(Matching, "Dolphin/os/OSInterrupt.c"),
            Object(Matching, "Dolphin/os/OSLink.c"),
            Object(Matching, "Dolphin/os/OSMemory.c"),
            Object(Matching, "Dolphin/os/OSMessage.c"),
            Object(Matching, "Dolphin/os/OSMutex.c"),
            Object(Matching, "Dolphin/os/OSReboot.c"),
            Object(Matching, "Dolphin/os/OSReset.c"),
            Object(Matching, "Dolphin/os/OSResetSW.c"),
            Object(Matching, "Dolphin/os/OSRtc.c"),
            Object(Matching, "Dolphin/os/OSSemaphore.c"),
            Object(Matching, "Dolphin/os/OSSync.c"),
            Object(Matching, "Dolphin/os/OSThread.c"),
            Object(Matching, "Dolphin/os/OSTime.c"),
            Object(Matching, "Dolphin/os/__start.c"),
            Object(Matching, "Dolphin/os/__ppc_eabi_init.cpp"),
        ],
        extra_cflags=["-str noreadonly", "-sym on"]
    ),
    DolphinLib(
        "db",
        [
            Object(Matching, "Dolphin/db/db.c")
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "mtx",
        [
            Object(MatchingFor("GYQE01"), "Dolphin/mtx/mtx.c"),
            Object(Matching, "Dolphin/mtx/mtxvec.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/mtx/mtx44.c"),
            Object(Matching, "Dolphin/mtx/mtx44vec.c"),
            Object(Matching, "Dolphin/mtx/vec.c"),
            Object(Matching, "Dolphin/mtx/quat.c"),
            Object(Matching, "Dolphin/mtx/psmtx.c"),
        ],
        extra_cflags=["-fp_contract off"]
    ),
    DolphinLib(
        "dvd",
        [
            Object(Matching, "Dolphin/dvd/dvdlow.c"),
            Object(Matching, "Dolphin/dvd/dvdfs.c"),
            Object(Matching, "Dolphin/dvd/dvd.c"),
            Object(Matching, "Dolphin/dvd/dvdqueue.c"),
            Object(Matching, "Dolphin/dvd/dvderror.c"),
            Object(Matching, "Dolphin/dvd/dvdidutils.c"),
            Object(Matching, "Dolphin/dvd/dvdfatal.c"),
            Object(Matching, "Dolphin/dvd/fstload.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "vi",
        [
            Object(Matching, "Dolphin/vi/vi.c")
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "pad",
        [
            Object(Matching, "Dolphin/pad/Padclamp.c"),
            Object(Matching, "Dolphin/pad/Pad.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "ai",
        [
            Object(Matching, "Dolphin/ai/ai.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "ar",
        [
            Object(Matching, "Dolphin/ar/ar.c"),
            Object(Matching, "Dolphin/ar/arq.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "dsp",
        [
            Object(Matching, "Dolphin/dsp/dsp.c"),
            Object(Matching, "Dolphin/dsp/dsp_debug.c"),
            Object(Matching, "Dolphin/dsp/dsp_task.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "card",
        [
            Object(Matching, "Dolphin/card/CARDBios.c"),
            Object(Matching, "Dolphin/card/CARDUnlock.c"),
            Object(Matching, "Dolphin/card/CARDRdwr.c"),
            Object(Matching, "Dolphin/card/CARDBlock.c"),
            Object(Matching, "Dolphin/card/CARDDir.c"),
            Object(Matching, "Dolphin/card/CARDCheck.c"),
            Object(Matching, "Dolphin/card/CARDMount.c"),
            Object(Matching, "Dolphin/card/CARDFormat.c"),
            Object(Matching, "Dolphin/card/CARDOpen.c"),
            Object(Matching, "Dolphin/card/CARDCreate.c"),
            Object(Matching, "Dolphin/card/CARDRead.c"),
            Object(Matching, "Dolphin/card/CARDWrite.c"),
            Object(Matching, "Dolphin/card/CARDDelete.c"),
            Object(Matching, "Dolphin/card/CARDStat.c"),
            Object(Matching, "Dolphin/card/CARDStatEx.c"),
            Object(Matching, "Dolphin/card/CARDNet.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    
    DolphinLib(
        "gx",
        [
            Object(Matching, "Dolphin/gx/GXInit.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/gx/GXFifo.c"),
            Object(Matching, "Dolphin/gx/GXAttr.c"),
            Object(Matching, "Dolphin/gx/GXMisc.c"),
            Object(Matching, "Dolphin/gx/GXGeometry.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/gx/GXFrameBuf.c"),
            Object(Matching, "Dolphin/gx/GXLight.c"),
            Object(Matching, "Dolphin/gx/GXTexture.c"),
            Object(Matching, "Dolphin/gx/GXBump.c"),
            Object(Matching, "Dolphin/gx/GXTev.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/gx/GXPixel.c"),
            Object(Matching, "Dolphin/gx/GXDraw.c"),
            Object(Matching, "Dolphin/gx/GXDisplayList.c"),
            Object(Matching, "Dolphin/gx/GXTransform.c"),
            Object(Matching, "Dolphin/gx/GXPerf.c"),
        ],
        extra_cflags=["-common off", "-str noreadonly", "-fp_contract off"]
    ),
    TRKLib(
        "TRK",
        [
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/mainloop.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/nubevent.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/nubinit.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/msg.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/msgbuf.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/serpoll.c",
                   extra_cflags=["-inline deferred", "-sdata 8"]),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/usr_put.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/dispatch.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/msghndlr.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/support.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/mutex_TRK.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/notify.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/flush_cache.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/mem_TRK.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/targimpl.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/targsupp.s"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/mpc_7xx_603e.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/TRK_MINNOW_DOLPHIN/__exception.s"),
            Object(MatchingFor("GYQE01"), "Dolphin/TRK_MINNOW_DOLPHIN/dolphin_trk.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/main_TRK.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/dolphin_trk_glue.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/targcont.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/target_options.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/mslsupp.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/UDP_stubs.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/ddh/main.c",
                   extra_cflags=["-inline deferred", "-sdata 8"]),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/CircleBuffer.c"),
            Object(MatchingFor("GYQE01"), "Dolphin/TRK_MINNOW_DOLPHIN/gdev/main.c",
                   extra_cflags=["-inline deferred", "-sdata 8"]),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/MWTRACE.c"),
            Object(Matching, "Dolphin/TRK_MINNOW_DOLPHIN/MWCriticalSection_gc.cpp"),
        ],
        extra_cflags=["-inline deferred", "-sdata 0", "-sdata2 0"]
    ),
    DolphinLib(
        "amcstubs",
        [
            Object(Matching, "Dolphin/amcstubs/AmcExi2Stubs.c"),
        ]
    ),
    DolphinLib(
        "odenotstub",
        [
            Object(Matching, "Dolphin/odenotstub/odenotstub.c"),
        ]
    ),
    DebuggerLib(
        "OdemuExi2",
        [
            Object(Matching, "Dolphin/OdemuExi2/DebuggerDriver.c"),
        ]
    ),
    DolphinLib(
        "exi",
        [
            Object(Matching, "Dolphin/exi/EXIBios.c"),
            Object(Matching, "Dolphin/exi/EXIUart.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    DolphinLib(
        "si",
        [
            Object(Matching, "Dolphin/si/SIBios.c"),
            Object(Matching, "Dolphin/si/SISamplingRate.c"),
        ],
        extra_cflags=["-str noreadonly"]
    ),
    {
        "lib": "unk",
        "mw_version": "GC/2.6",
        "cflags": cflags_base + ["-O4,p", "-sym on"],
        "host": False,
        "objects": [
            Object(Matching, "main/file/File_0x800a6304.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/file/disk_read.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/system/main.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/system/build_date.c"),
            Object(MatchingFor("GYQE01"), "main/system/loader_files.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/system/rel_loader.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/ui/bezier.c"),
            Object(Matching, "main/ui/ui_keyframe.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/ui/ui_draw.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/text/text.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/text/text_draw_conditional.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/text/text_init.c"),
            Object(Matching, "main/model/y_scale.c"),
            Object(MatchingFor("GYQE01"), "main/model/model.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/ui/transition_portrait_draw.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/ui/match_transition.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/ui/scene_transition.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/sound/sound_setup.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/file/character_files.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/model/objinit.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/actor_array.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/character_lighting.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/system/progressive_mode.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/system/sub.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/actor_util.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/bone_look_at.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/effects/particle_effects.c", extra_cflags=["-cpp_exceptions on", "-inline deferred"]),
            Object(Matching, "main/ui/spani_default.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/team_management/team_state.c"),
            Object(Matching, "main/team_management/roster_data.c"),
            Object(MatchingFor("GYQE01"), "main/team_management/character_tables.c"),
            Object(Matching, "main/mcard/save_state.c"),
            Object(Matching, "main/model/stadium_lights.c"),
            Object(Matching, "main/ui/ui_pools.c", extra_cflags=["-common on"]),
            Object(Matching, "main/model/body_physics.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/graphics/screen_capture.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/graphics/shadow_blob.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/mcard/mcard_scene.c",
                   extra_cflags=["-cpp_exceptions on", f"-i build/{config.version}/include"]),
            Object(MatchingFor("GYQE01"), "main/mcard/save_data.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/challenge/cap_application.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/team_management/orderchange.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/team_management/team_management.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/team_management/create_team_management_ingame.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/team_management/create_team_management_pregame.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/graphics/gx_perf_overlay.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/start_game.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/frontend/control_options_screen.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/game_settings_input.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/File_0x80049878.c", extra_cflags=["-common on"]),
            Object(Matching, "main/frontend/stadium_select_dol.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/game_settings_values.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/game_settings_related.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/game_settings_screen.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/mcard/mcard_message_box.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/effects/hand_foot_effects.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/effects/foot_effect.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/hand_items.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/effects/dust_window_effect.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/effects/dust.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/effects/slide_effect.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/character_select.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/model/actor_fade.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/graphics/camera_projection.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/menu_header.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/menu_state.c"),
            Object(MatchingFor("GYQE01"), "main/frontend/game_setup_screen.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/menu_numbers.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/team_management/star_progression_menu.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/team_management/challenge_star_menu1.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/team_management/challenge_star_menu2.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/team_management/check_stars_menu.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/team_management/star_menu.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/team_management/scout_flag_menu.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/team_management/z_menu.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/team_management/menu_layouts.c"),
            Object(MatchingFor("GYQE01"), "main/team_management/team_management_screens.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/team_management/team_management_load.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/set_menu_number.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/process_code.c"),
            Object(Matching, "main/frontend/process_code_update.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/cursor_lock.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "main/sound/menu_sound.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/sound/menu_music.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/effects/terrain_effects.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/bone_matrix.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/bone_callbacks.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/effects/ball_water.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/mb_subfunc.c", extra_cflags=["-cpp_exceptions on", "-inline deferred", "-common on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/end_demo.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/boot_scenes.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/frontend/stat_rating.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/effects/frame_effect_hooks.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "Dolphin/gd/GDTexture.c", mw_version="GC/1.2.5n"),
            Object(Matching, "main/model/actor_draw_table.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "HVQM4/hvqm4dec.c", mw_version="GC/1.2.5"),
            Object(MatchingFor("GYQE01"), "main/challenge/challenge_progress.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/frontend/menu_graphics_load.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/file/dvdsys.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/graphics/debug_font.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/graphics/graphic.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/sound/jukebox.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/system/controller.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/system/controller_init.c", extra_cflags=["-cpp_exceptions on"]),
            Object(MatchingFor("GYQE01"), "main/mcard/mcard.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/system/memory_stack.c", extra_cflags=["-common on"]),
            Object(Matching, "main/movie/movie.c", extra_cflags=["-cpp_exceptions on", "-inline deferred", "-common on"]),
            Object(Matching, "main/movie/movie_stream.c", extra_cflags=["-cpp_exceptions on", "-common on"]),
            Object(Matching, "main/sound/sound.c", extra_cflags=["-cpp_exceptions on", "-inline deferred"]),
            Object(MatchingFor("GYQE01"), "main/graphics/sprt.c", extra_cflags=["-cpp_exceptions on", "-inline deferred", "-common on"]),
            Object(Matching, "main/graphics/shadow_map.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/graphics/texture_header.c"),
            Object(Matching, "main/system/merge_sort.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/graphics/look_at.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/system/scene_task_list.c", extra_cflags=["-common on"]),
            Object(Matching, "main/system/scene_task_run.c", extra_cflags=["-cpp_exceptions on"]),
            Object(Matching, "main/model/actor_object.c", extra_cflags=["-cpp_exceptions on"]),
        ],
    },
    {
        "lib": "C3",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base + ["-O4,p", "-sym on", "-cpp_exceptions on"],
        "host": False,
        "objects": [
            Object(Matching, "C3/texPalette/texPalette.c", mw_version="GC/1.2.5n"),
            Object(Matching, "C3/structures/List.c", mw_version="GC/1.2.5n"),
            Object(Matching, "C3/structures/dolphinString.c", mw_version="GC/1.2.5n"),
            Object(Matching, "C3/structures/Tree.c", mw_version="GC/1.2.5n"),
            Object(Matching, "C3/actor/act.c"),
            Object(Matching, "C3/actor/actorAnim.c"),
            Object(Matching, "C3/anim/animBank.c"),
            Object(Matching, "C3/anim/animPipe.c"),
            Object(Matching, "C3/actor/boneAnim.c"),
            Object(Matching, "C3/control/frustum.c", extra_cflags=["-common on"]),
            Object(Matching, "C3/control/control.c", extra_cflags=["-inline deferred"]),
            Object(Matching, "C3/geoPalette/DisplayObject.c", mw_version="GC/2.6", extra_cflags=["-common on"]),
            Object(Matching, "C3/geoPalette/normalTable.c"),
            Object(Matching, "C3/geoPalette/geoPalette.c"),
            Object(Matching, "C3/skinning/GQRSetup.c"),
            Object(Matching, "C3/light/light.c"),
            Object(Matching, "C3/skinning/SKNControl.c", extra_cflags=["-common on"]),
            Object(Matching, "C3/skinning/SKNAsm.c"),
        ],
    },
    MusyxLib(
        "musyx",
        [
            Object(Matching, "Musyx/seq.c"),
            Object(Matching, "Musyx/synth.c"),
            Object(Matching, "Musyx/seq_api.c"),
            Object(Matching, "Musyx/snd_synthapi.c"),
            Object(Matching, "Musyx/stream.c"),
            Object(Matching, "Musyx/synthdata.c"),
            Object(Matching, "Musyx/synthmacros.c"),
            Object(Matching, "Musyx/synthvoice.c"),
            Object(Matching, "Musyx/synth_ac.c"),
            Object(Matching, "Musyx/synth_adsr.c"),
            Object(Matching, "Musyx/synth_vsamples.c"),
            Object(Matching, "Musyx/synth_dbtab.c"),
            Object(Matching, "Musyx/s_data.c"),
            Object(Matching, "Musyx/hw_dspctrl.c"),
            Object(Matching, "Musyx/hw_volconv.c"),
            Object(Matching, "Musyx/snd3d.c"),
            Object(Matching, "Musyx/snd_init.c"),
            Object(Matching, "Musyx/snd_math.c"),
            Object(Matching, "Musyx/snd_midictrl.c"),
            Object(MatchingFor("GYQE01"), "Musyx/snd_service.c"),
            Object(Matching, "Musyx/hardware.c"),
            Object(Matching, "Musyx/hw_aramdma.c"),
            Object(Matching, "Musyx/dsp_import.c"),
            Object(Matching, "Musyx/hw_dolphin.c"),
            Object(Matching, "Musyx/hw_memory.c"),
            Object(Matching, "Musyx/reverb_fx.c"),
            Object(Matching, "Musyx/reverb.c"),
            Object(Matching, "Musyx/chorus_fx.c"),
        ],
        flags=[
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
            "-str reuse",
            "-nosyspath",
            "-i include",
            *LIB_INCLUDE_FLAGS,
            f"-i build/{config.version}/include",
            f"-DVERSION={version_num}",
            "-DNONMATCHING=0",],
        extra_cflags=["-str reuse,pool,readonly",
                      "-fp_contract off", 
                      "-use_lmw_stmw off"]
    ),
    Rel(
        "game",
        [
            Object(MatchingFor("GYQE01"), "game/match_setup/game_rel_entry.c"),
            Object(Matching, "game/match_setup/loading_state.c"),
            Object(Matching, "game/ball/collision_primitives.c"),
            Object(Matching, "game/math/spline.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/stadium_draw.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/ball/ball_physics.c"),
            Object(MatchingFor("GYQE01"), "game/batting/batter.c"),
            Object(Matching, "game/camera/camera.c", extra_cflags=["-common on"]),
            Object(Matching, "game/match_setup/ai_tables.c"),
            Object(MatchingFor("GYQE01"), "game/pitching/pitcher_stamina.c"),
            Object(Matching, "game/match_setup/ai_defaults.c"),
            Object(Matching, "game/match_setup/at_bat_setup.c"),
            Object(Matching, "game/batting/batter_ai.c"),
            Object(Matching, "game/pitching/pitcher_ai.c"),
            Object(Matching, "game/hud/runner_items.c"),
            Object(Matching, "game/match_setup/versus_screens.c"),
            Object(Matching, "game/animation/animation_init.c"),
            Object(MatchingFor("GYQE01"), "game/fielding/fielder.c"),
            Object(MatchingFor("GYQE01"), "game/match_setup/match_loading.c"),
            Object(MatchingFor("GYQE01"), "game/data_only/gameplay_tables.c"),
            Object(MatchingFor("GYQE01"), "game/match_setup/match_main.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/match_setup/match_end.c"),
            Object(MatchingFor("GYQE01"), "game/match_setup/match_flow.c"),
            Object(MatchingFor("GYQE01"), "game/animation/animation_dispatch.c"),
            Object(MatchingFor("GYQE01"), "game/ball/ball_visuals.c"),
            Object(MatchingFor("GYQE01"), "game/match_setup/character_constants.c"),
            Object(MatchingFor("GYQE01"), "game/batting/star_hit_sprites.c"),
            Object(MatchingFor("GYQE01"), "game/animation/defence_animation.c"),
            Object(Matching, "game/match_setup/match_transitions.c"),
            Object(Matching, "game/match_setup/transition_init.c"),
            Object(Matching, "game/animation/offence_animation.c"),
            Object(MatchingFor("GYQE01"), "game/match_setup/scene_skip.c"),
            Object(Matching, "game/match_setup/controller_input.c"),
            Object(Matching, "game/stats/stat_lookups.c"),
            Object(Matching, "game/match_setup/roster_init.c"),
            Object(MatchingFor("GYQE01"), "game/pitching/pitcher.c"),
            Object(Matching, "game/stats/result_stats.c"),
            Object(MatchingFor("GYQE01"), "game/baserunning/play_result_tracking.c"),
            Object(Matching, "game/stats/stat_tracking.c"),
            Object(Matching, "game/replay/replay_inputs.c", extra_cflags=["-common on"]),
            Object(Matching, "game/replay/replay_state.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/baserunning/runner.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/sound/m_sound.c", extra_cflags=["-common on"]),
            Object(Matching, "game/sound/sound_bank_loading.c"),
            Object(MatchingFor("GYQE01"), "game/hud/outs_indicator.c"),
            Object(Matching, "game/hud/toyfield_score_update.c"),
            Object(MatchingFor("GYQE01"), "game/hud/hud_scoreboard.c"),
            Object(MatchingFor("GYQE01"), "game/match_setup/match_scene.c"),
            Object(MatchingFor("GYQE01"), "game/hud/hud_gauges.c"),
            Object(Matching, "game/stats/run_scoring.c"),
            Object(Matching, "game/ball/ball_trajectory.c"),
            Object(Matching, "game/batting/at_bat_results.c"),
            Object(Matching, "game/math/game_math.c", extra_cflags=["-inline deferred,auto", "-fp_contract on"]),
            Object(MatchingFor("GYQE01"), "game/fielding/fielder_ai.c"),
            Object(MatchingFor("GYQE01"), "game/match_setup/pause_menu.c", extra_cflags=["-common on"]),
            Object(Matching, "game/practice/batting_fielding_practice.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/practice/guided_practice.c"),
            Object(Matching, "game/practice/player_control_transition.c"),
            Object(MatchingFor("GYQE01"), "game/practice/practice_simulation.c"),
            Object(MatchingFor("GYQE01"), "game/practice/practice_menu.c"),
            Object(Matching, "game/practice/pitching_practice.c"),
            Object(Matching, "game/practice/baserunning_practice.c"),
            Object(Matching, "game/ball/foul_detection.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/stadium_framework.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/animation/scene_effects.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/batting/charge_effects.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/sta_c1.c"),
            Object(Matching, "game/animation/keyframed_sprite_effect.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/sta_c0.c"),
            Object(MatchingFor("GYQE01"), "game/pitching/perfect_pitch_gfx.c"),
            Object(MatchingFor("GYQE01"), "game/pitching/pitcher_fire_effect.c"),
            Object(Matching, "game/stadium/stadium_star.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/sta_c2.c"),
            Object(Matching, "game/minigame/toy_field.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/minigame_fielder_anim.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/sta_c3.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/sta_c6.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/toy_field_hud.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/sta_c5.c"),
            Object(Matching, "game/stadium/sta_c4.c"),
            Object(MatchingFor("GYQE01"), "game/camera/camera_script.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/minigame_framework.c", extra_cflags=["-common on"]),
            Object(Matching, "game/minigame/bobomb_derby.c"),
            Object(Matching, "game/minigame/wall_ball.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/minigame_models.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/minigame_hud.c"),
            Object(Matching, "game/minigame/barrel_batter.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/star_dash.c"),
            Object(Matching, "game/minigame/chain_chomp_sprint.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/piranha_panic.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/minigame_effects.c"),
            Object(MatchingFor("GYQE01"), "game/practice/practice_scene.c"),
            Object(Matching, "game/practice/free_fielding_practice.c"),
            Object(Matching, "game/batting/star_swing_peach_daisy.c"),
            Object(Matching, "game/batting/star_effect_glow.c"),
            Object(MatchingFor("GYQE01"), "game/stats/stat_book.c"),
            Object(MatchingFor("GYQE01"), "game/batting/star_swing_bowser.c"),
            Object(Matching, "game/ball/ball_collision_burst.c"),
            Object(Matching, "game/minigame/minigame_winner_spotlight.c"),
            Object(MatchingFor("GYQE01"), "game/batting/star_swing_wario_waluigi.c"),
            Object(MatchingFor("GYQE01"), "game/challenge/star_missions.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "game/practice/practice_model_load.c"),
            Object(MatchingFor("GYQE01"), "game/animation/star_sparks.c"),
            Object(MatchingFor("GYQE01"), "game/animation/actor_transform.c"),
            Object(MatchingFor("GYQE01"), "game/minigame/kinoko.c"),
            Object(Matching, "game/ball/ball_fielder_collision.c"),
            Object(MatchingFor("GYQE01"), "game/stadium/stadium_scoreboard_digits.c"),
        ]
    ),
     Rel(
        "menus",
        [
            Object(Matching, "menus/system/menu_rel.c"),
            Object(Matching, "menus/data_only/rep_0060.c"),
            Object(Matching, "menus/data_only/rep_00B0.c"),
            Object(Matching, "menus/data_only/rep_0100.c"),
            Object(MatchingFor("GYQE01"), "menus/system/menu_boot.c", extra_cflags=["-common on"]),
            Object(Matching, "menus/system/menu_music.c", extra_cflags=["-common on"]),
            Object(Matching, "menus/system/yd_step.c"),
            Object(Matching, "menus/system/menu_utils.c"),
            Object(MatchingFor("GYQE01"), "menus/main_menu/main_menu.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "menus/character_select/character_select.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "menus/stadium_select/stadium_select.c", extra_cflags=["-common on"]),
            Object(Matching, "menus/character_select/position_labels.c"),
            Object(Matching, "menus/data_only/rep_0398.c"),
            Object(MatchingFor("GYQE01"), "menus/captain_select/teamselect.c", extra_cflags=["-common on"]),
            Object(Matching, "menus/captain_select/debug_unlocks.c"),
            Object(MatchingFor("GYQE01"), "menus/captain_select/captain_select.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "menus/captain_select/captain_model_load.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "menus/options/options_screen.c", extra_cflags=["-common on"]),
            Object(Matching, "menus/system/model_state_reset.c"),
            Object(MatchingFor("GYQE01"), "menus/system/after_match.c"),
            Object(Matching, "menus/system/menu_tables_init.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_screen.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_board.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_movie.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/text_33E70.c"),
            Object(Matching, "menus/challenge/challenge_window_ui.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_windows.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_player_growth.c"),
            Object(Matching, "menus/challenge/rep_0840.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_shop.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_map_events.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_script.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_star_missions.c"),
            Object(Matching, "menus/challenge/challenge_character_progress.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/rep_08E8.c"),
            Object(Matching, "menus/challenge/challenge_results.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_message.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_save_select.c"),
            Object(MatchingFor("GYQE01"), "menus/system/menu_tables.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "menus/dictionary/dictionary.c"),
            Object(MatchingFor("GYQE01"), "menus/records/text_579B4.c"),
            Object(Matching, "menus/records/records_screen.c"),
            Object(Matching, "menus/challenge/challenge_map_actors.c"),
            Object(MatchingFor("GYQE01"), "menus/main_menu/progressive_scan.c"),
            Object(Matching, "menus/data_only/rep_0D40.c"),
            Object(Matching, "menus/data_only/rep_0D90.c"),
            Object(MatchingFor("GYQE01"), "menus/character_select/character_select_overlay.c"),
            Object(MatchingFor("GYQE01"), "menus/captain_select/captain_select_overlay.c"),
            Object(MatchingFor("GYQE01"), "menus/character_select/text_744C8.c"),
            Object(MatchingFor("GYQE01"), "menus/character_select/text_76874.c"),
            Object(MatchingFor("GYQE01"), "menus/character_select/text_78F78.c"),
            Object(MatchingFor("GYQE01"), "menus/character_select/text_7BFF8.c"),
            Object(MatchingFor("GYQE01"), "menus/character_select/text_7E380.c"),
            Object(MatchingFor("GYQE01"), "menus/character_select/team_panels.c"),
            Object(MatchingFor("GYQE01"), "menus/stadium_select/stadium_select_ui.c"),
            Object(MatchingFor("GYQE01"), "menus/records/rep_0DE0.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_save_select_ui.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_map_models.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "menus/main_menu/title_screen.c", extra_cflags=["-common on"]),
            Object(Matching, "menus/challenge/challenge_map_objects.c"),
            Object(Matching, "menus/challenge/text_92394.c"),
            Object(Matching, "menus/system/menu_camera.c"),
            Object(MatchingFor("GYQE01"), "menus/challenge/challenge_tables.c"),
            Object(MatchingFor("GYQE01"), "menus/options/options_ui.c"),
            Object(Matching, "menus/records/records_flags.c", extra_cflags=["-common on"]),
            Object(Matching, "menus/system/menu_work_buffer.c", extra_cflags=["-common on"]),
        ]
    ),
    Rel(
        "debug",
        [
            Object(MatchingFor("GYQE01"), "debug/debug_menu.c"),
            Object(Matching, "debug/stadium_viewer/collision_draw.c"),
            Object(MatchingFor("GYQE01"), "debug/stadium_viewer/stadium_viewer.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "debug/viewer_2d.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "debug/sound_test.c", extra_cflags=["-common on"]),
            Object(MatchingFor("GYQE01"), "debug/character_viewer.c"),
            Object(MatchingFor("GYQE01"), "debug/skin_test.c"),
            Object(MatchingFor("GYQE01"), "debug/test_scenes.c"),
            Object(Matching, "debug/rep_7920.c", extra_cflags=["-common on"]),
            Object(Matching, "debug/debug_camera.c"),
            Object(MatchingFor("GYQE01"), "debug/particle_editor.c"),
            Object(MatchingFor("GYQE01"), "debug/movie_player.c"),
            Object(Matching, "debug/bat_sim.c"),
        ]
    )
]

# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects

# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback

# the rels don't strip their unused functions/data
config.rel_strip_partial = False

# Library sources: an object whose name starts with one of these prefixes is
# built from that library's src/ folder. Object names don't change, so unit
# names don't depend on which folder a file is in. The longest prefix wins.
LIB_SOURCE_DIRS = {
    "Dolphin/MSL_C/": "libs/PowerPC_EABI_Support/src/MSL_C",
    "Dolphin/Runtime/": "libs/PowerPC_EABI_Support/src/Runtime",
    "Dolphin/TRK_MINNOW_DOLPHIN/": "libs/TRK_MINNOW_DOLPHIN/src",
    "Dolphin/": "libs/Dolphin/src",
    "Musyx/": "libs/Musyx/src",
    "C3/": "libs/C3/src",
    "HVQM4/": "libs/HVQM4/src",
}
for lib in config.libs:
    for obj in lib["objects"]:
        for prefix in sorted(LIB_SOURCE_DIRS, key=len, reverse=True):
            if obj.name.startswith(prefix):
                obj.options["src_dir"] = LIB_SOURCE_DIRS[prefix]
                obj.options["source"] = obj.name[len(prefix):]
                break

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

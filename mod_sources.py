"""New source files for a mod.

To add a file, put it in src/ and list it here under the module it belongs to,
as a path relative to src/ ("mymod/hud.c"). It gets the compiler settings of
that module's game code and is linked after the module's own files. The decomp
keeps these lists empty, so merging its updates into a fork doesn't conflict
with yours.

A build with files listed here is not checked against the original game.
"""

from typing import Dict, List

MOD_SOURCES: Dict[str, List[str]] = {
    "main": [],  # main.dol, always loaded
    "game": [],  # game.rel, loaded during a match
    "menus": [],  # menus.rel, loaded in the menus
    "debug": [],  # debug.rel, the unused developer menu
}

#!/usr/bin/env python3
"""Make the linker script for a main.dol that may have changed.

    python tools/dol_ldscript.py NM LDSCRIPT OUT PREPLF...

The linker drops functions and data that nothing in main.dol uses, unless the
linker script's FORCEACTIVE list names them. dtk's script (LDSCRIPT) names those
the original RELs use. This adds the ones that the RELs just linked (PREPLF)
use too, and writes OUT.

It also starts every section on a 32-byte boundary. The game's loader reads each
section from the disc straight to its address, and the disc drive ignores the
address's low 5 bits, so any other address loads the section in the wrong place.
The original's sections are all on one already, so an unchanged build still
matches. Dolphin's own loader hides the fault until the game is reset.
"""

import re
import subprocess
import sys
from pathlib import Path
from typing import Set


def symbols(nm: str, option: str, preplf: str) -> Set[str]:
    out = subprocess.run([nm, "-P", option, preplf], capture_output=True, text=True, check=True).stdout
    return {line.split()[0] for line in out.splitlines() if line.strip()}


def main() -> None:
    nm, ldscript, out, *preplfs = sys.argv[1:]
    script = Path(ldscript).read_text(encoding="utf-8")
    block = re.search(r"^FORCEACTIVE\s*\{(.*?)^\}", script, re.M | re.S)
    if not block:
        sys.exit(f"{ldscript}: no FORCEACTIVE block")
    used: Set[str] = set()
    in_rels: Set[str] = set()
    for preplf in preplfs:
        used |= symbols(nm, "--undefined-only", preplf)
        in_rels |= symbols(nm, "--defined-only", preplf)
    new = sorted(used - in_rels - set(block[1].split()))
    script = script[: block.end(1)] + "".join(f"    {name}\n" for name in new) + script[block.end(1) :]
    script = re.sub(r"\bALIGN\((0x[0-9A-Fa-f]+)\)", lambda m: f"ALIGN(0x{max(int(m[1], 16), 0x20):X})", script)
    path = Path(out)
    # Left alone when it wouldn't change, so main.dol isn't linked again.
    if not path.is_file() or path.read_text(encoding="utf-8") != script:
        path.write_text(script, encoding="utf-8")


if __name__ == "__main__":
    main()

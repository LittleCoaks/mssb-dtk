#!/usr/bin/env python3
"""Keep the parts of main.dol that only new code in the RELs uses.

    python tools/dol_ldscript.py NM LDSCRIPT OUT PREPLF...

The linker drops functions and data that nothing in main.dol uses, unless the
linker script's FORCEACTIVE list names them. dtk's script (LDSCRIPT) names those
the original RELs use. This adds the ones that the RELs just linked (PREPLF)
use too, and writes OUT. Without new code, OUT is the same as LDSCRIPT.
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
    path = Path(out)
    # Left alone when it wouldn't change, so main.dol isn't linked again.
    if not path.is_file() or path.read_text(encoding="utf-8") != script:
        path.write_text(script, encoding="utf-8")


if __name__ == "__main__":
    main()

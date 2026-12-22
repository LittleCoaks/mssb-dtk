#!/usr/bin/env python3
"""Apply a list of whole-word renames to src/, include/, docs/ and GYQE01's symbols.txt files at once.

    python tools/rename_symbols.py names.txt [--dry]

Each line is `old new`, with an optional `# note`. For a struct field, `ctx:REGEX old new` renames only
where REGEX (fixed width) comes right before the old name, for example `ctx:g_Batter\\. _95 swingIndex`.
The other versions' symbols.txt files are left alone: a placeholder holds an address, so the same
placeholder is a different symbol there.

A field's declaration has no such prefix: change it by hand. Renames nothing if a new name is already in use.
"""
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
IDENT = re.compile(r"[A-Za-z_]\w*\Z")


def load(path):
    out = []
    for l in Path(path).read_text(encoding="utf-8").splitlines():
        w = l.split("#")[0].split()
        if not w:
            continue
        ctx = w.pop(0)[4:] if w[0].startswith("ctx:") else ""
        if len(w) != 2 or not IDENT.match(w[1]):
            sys.exit(f"bad line: {l}")
        out.append((re.compile((f"(?<={ctx})" if ctx else r"\b") + re.escape(w[0]) + r"\b"), *w, bool(ctx)))
    return out


def main():
    args = [a for a in sys.argv[1:] if a != "--dry"]
    if len(args) != 1:
        sys.exit(__doc__)
    names = load(args[0])
    files = [p for r in ("src", "include") for p in (ROOT / r).rglob("*") if p.suffix in (".c", ".h", ".inc")]
    files += list((ROOT / "docs").rglob("*.md")) + list((ROOT / "config" / "GYQE01").rglob("symbols.txt"))
    text = {p: p.read_bytes().decode("utf-8", "surrogateescape") for p in files}
    everything = set(re.findall(r"\w+", "\n".join(text.values())))
    new = [n for _, _, n, ctx in names if not ctx]
    clash = sorted({n for n in new if n in everything or new.count(n) > 1})
    if clash:
        sys.exit("already in use: " + ", ".join(clash))
    count = {o: [0, 0] for _, o, _, _ in names}
    for p, t in text.items():
        was = t
        for rx, o, n, _ in names:
            t, k = rx.subn(n, t)
            count[o][0] += k
            count[o][1] += k > 0
        if t != was and "--dry" not in sys.argv:
            p.write_bytes(t.encode("utf-8", "surrogateescape"))
    for _, o, n, _ in names:
        print(f"{o} -> {n}: {count[o][0]} in {count[o][1]} files")
    if any(not c[0] for c in count.values()):
        sys.exit("some names were not found")


if __name__ == "__main__":
    main()

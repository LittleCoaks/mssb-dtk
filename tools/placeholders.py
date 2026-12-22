#!/usr/bin/env python3
"""List the placeholder names in a source folder or file, with the evidence for naming them.

    python tools/placeholders.py src/game/pitching            # every placeholder defined in the folder
    python tools/placeholders.py src/game/pitching --used     # also those it uses but others define
    python tools/placeholders.py include/game/foo.h --fields  # _XX fields: which functions read and write each
    python tools/placeholders.py src/game/pitching --count    # totals only

For each symbol: where it is defined, the functions that write, read or call it, and Ghidra's name when
.ghidra_cache/ has one that isn't automatic. Reads and writes come from the text of the source, so treat them
as pointers to code to read. A field is matched by name only: two structs with the same `_XX` share a list.
"""
import argparse, bisect, re, subprocess, sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYM = re.compile(r"\b(?:fn|lbl|jumptable)_[0-9A-Za-z_]+\b")
FIELD = re.compile(r"\b_(?:[0-9A-Fa-f]{2,4}|pad_?[0-9A-Fa-f]{1,4})\b")
FUNC = re.compile(r"^(?!\s|#|typedef|struct|enum|union|/|\*)[^;={}()]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)
WRITE = re.compile(r"\s*(?:\[[^\]]*\]|\.\w+|->\w+)*\s*(?:[-+*/|&^%]|<<|>>)?=(?!=)|\s*(?:\[[^\]]*\]|\.\w+|->\w+)*\s*(?:\+\+|--)")
AUTO = re.compile(r"^(?:FUN|DAT|SUB|LAB|PTR|FLOAT|DOUBLE|INT|BYTE|SHORT|UNK|s|fn|lbl|zz|switchD|caseD|thunk)_|^(?:FUN|DAT|PTR|UNK)", re.I)


def sources():
    for r in ("src", "include"):
        yield from sorted(p for p in (ROOT / r).rglob("*") if p.suffix in (".c", ".h", ".inc"))


def blank_comments(t):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group()), t, flags=re.S)


class File:
    def __init__(self, path):
        self.path = path
        self.rel = path.relative_to(ROOT).as_posix()
        self.text = blank_comments(path.read_text(encoding="utf-8", errors="replace"))
        self.funcs = [(m.start(), m.group(1)) for m in FUNC.finditer(self.text)]
        self.starts = [s for s, _ in self.funcs]

    def where(self, pos):
        i = bisect.bisect_right(self.starts, pos) - 1
        if i < 0:
            return None
        close = self.text.find("\n}", self.starts[i])
        return self.funcs[i][1] if close < 0 or pos <= close else None

    def line(self, pos):
        return self.text.count("\n", 0, pos) + 1


def ghidra_names(names):
    """names -> Ghidra's name, for those where it has a real one."""
    if not (ROOT / ".ghidra_cache").is_dir():
        return {}
    out = {}
    names = sorted(names)
    for i in range(0, len(names), 150):
        r = subprocess.run([sys.executable, str(ROOT / "tools/ghidra_query.py"), "name", *names[i:i + 150]],
                           capture_output=True, text=True, errors="replace", cwd=ROOT)
        for l in r.stdout.splitlines():
            hit = next((n for n in SYM.findall(l) if n in names), None)
            name = l.split("->")[-1].split("(")[0].strip()
            if hit and name and not AUTO.match(name) and name not in ("unused", "unreferenced"):
                out[hit] = name
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("scope", nargs="+")
    ap.add_argument("--used", action="store_true", help="include placeholders defined outside the scope")
    ap.add_argument("--fields", action="store_true", help="list _XX struct fields declared in the scope instead")
    ap.add_argument("--count", action="store_true")
    ap.add_argument("--no-ghidra", action="store_true")
    ap.add_argument("--max", type=int, default=8, help="most functions to list per kind (default 8)")
    a = ap.parse_args()

    files = [File(p) for p in sources()]
    scope = [(ROOT / s).resolve() for s in a.scope]
    inside = {f.rel for f in files if any(f.path == s or s in f.path.parents for s in scope)}
    if not inside:
        ap.error("no source files in " + " ".join(a.scope))
    rx = FIELD if a.fields else SYM

    defs, uses = {}, defaultdict(lambda: defaultdict(list))
    for f in files:
        for m in rx.finditer(f.text):
            n, fn, after = m.group(), f.where(m.start()), f.text[m.end():m.end() + 160]
            before = f.text[max(0, m.start() - 2):m.start()]
            if a.fields:
                if before.endswith((".", "->")):
                    uses[n]["writes" if WRITE.match(after) else "reads"].append((f, fn))
                elif f.rel in inside and fn is None:
                    defs.setdefault(n, []).append(f"{f.rel}:{f.line(m.start())}")
                continue
            if fn == n and any(s <= m.start() <= s + 400 and g == n for s, g in f.funcs) and \
                    "(" in after[:2] and f.text[f.text.rfind("\n", 0, m.start()) + 1:m.start()].strip() and \
                    not f.text[f.text.rfind("\n", 0, m.start()) + 1].isspace():
                defs[n] = [f"{f.rel}:{f.line(m.start())}"]
            elif fn is None:
                head = f.text[f.text.rfind("\n", 0, m.start()) + 1:m.start()]
                body = re.match(r"\s*(?:\[[^\]]*\]\s*)*(?:ATTRIBUTE_\w+\([^)]*\)\s*)?[=;]", after)
                if body and not re.match(r"\s*extern\b", head) and f.rel.endswith(".c") and head.strip():
                    defs[n] = [f"{f.rel}:{f.line(m.start())}"]
                elif "=" not in head and not re.match(r"\s*extern\b", head) and re.search(r"[{,&]\s*$", head):
                    uses[n]["in table"].append((f, None))
            elif fn != n:
                k = "writes" if WRITE.match(after) else "calls" if after[:1] == "(" else "reads"
                uses[n][k].append((f, fn))

    if a.fields:
        want = list(defs)
    else:
        want = [n for n, d in defs.items() if d[0].rsplit(":", 1)[0] in inside]
        if a.used:
            want += [n for n in uses if n not in want and
                     any(f.rel in inside for k in uses[n].values() for f, _ in k)]
    fns = sum(n.startswith("fn_") for n in want)
    print(f"{len(want)} placeholders" + ("" if a.fields else f": {fns} functions, {len(want) - fns} data"))
    if a.count:
        return
    gh = {} if a.fields or a.no_ghidra else ghidra_names(want)
    for n in want:
        print(f"\n{n}  {', '.join(defs.get(n, ['defined elsewhere'])[:4])}")
        if n in gh:
            print("  ghidra:", gh[n])
        for kind, label in (("writes", "written by"), ("reads", "read by"), ("calls", "called by"), ("in table", "in tables of")):
            by = list(dict.fromkeys((fn or f.rel) + ("" if fn is None else f" ({f.path.name})") for f, fn in uses[n][kind]))
            if by:
                print(f"  {label}: " + ", ".join(by[:a.max]) + (f", +{len(by) - a.max} more" if len(by) > a.max else ""))
        if not uses[n]:
            print("  no uses in source")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    try:
        main()
    except OSError:  # the reader (head, less) closed the pipe
        sys.stderr.close()

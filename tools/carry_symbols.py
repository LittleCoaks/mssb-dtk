#!/usr/bin/env python3
"""Write another version's symbols.txt, splits.txt and config.yml from GYQE01's, by pairing the two games.

    python tools/carry_symbols.py GYQJ01 [--dry] [--addr MODULE:0xADDR ...]

Rerun it whenever GYQE01's names or splits change. It reads nothing from the target's old symbols.txt or
splits.txt: it analyses the target from scratch with dtk, so hand edits belong in
config/<VERSION>/carry.txt, which has one fix per line ('#' starts a comment):

    pair   MODULE USA_NAME 0xADDR    this symbol is at this address (section taken from USA)
    nopair MODULE USA_NAME           this symbol has no counterpart
    size   MODULE USA_NAME 0xSIZE    the counterpart has another size
    split  MODULE FILE SECTION[#N] 0xSTART 0xEND    this file's Nth range of the section, or its only one
                                     if it has none in USA
    nocommon MODULE                  leave the common .bss in one ordinary object, until every file that
                                     has some is linked from source (docs/common_bss.md)
    symbol MODULE NAME = ...         a line for symbols.txt, for a symbol only this version has
    asset PATH OFFSET DISC_SIZE FLAGS_SIZE LOOKBACK REPEAT    a line for assets.txt, for a file only this version has,
                                     or in place of the record that the tables give
    extract SYMBOL HEADER            an extract entry for config.yml (a raw header), for data in the DOL that USA has in its source
    block 0xSTART 0xEND              a block_relocations range of the DOL, for data whose words read as pointers only in this version

How it pairs, in order: functions with the same code (addresses, load and store offsets and other values
that move with data masked), functions between two pairs by similarity, then data by the references from
paired code and data, then what lies between two paired pieces of data by its contents. Every pair gets a
confidence, written with its reason to build/carry/<VERSION>/pairs.tsv:

    high    the code or contents agree, or several references agree
    medium  one reference, or lies between two high pairs that moved by the same amount
    low     similar code only, or placed by its neighbours with different contents

docs/symbols.md explains how placeholder names work across versions.
"""
import argparse, bisect, collections, difflib, re, shutil, struct, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = "GYQE01"
MODS = ["main", "game", "menus", "debug"]
CODE = (".init", ".text")
R_NAMES = {1: "ADDR32", 4: "LO", 5: "HI", 6: "HA", 10: "REL24", 11: "REL14", 109: "SDA21"}
# Names that dtk or the compiler made. `$` names are statics inside functions.
PLACEHOLDER = re.compile(r"(?:fn|lbl|gap|pad|jumptable|switch|data|bss|rodata|sbss|sdata2?)_(?:\d+_)?(?:[a-z0-9]+_)?[0-9A-F]+(?:_\w+)?$")
SYM = re.compile(r"(\S+) = (\S+):(0x[0-9A-Fa-f]+);\s*(?://\s*(.*))?$")


class Sym:
    __slots__ = ("name", "sec", "addr", "size", "type", "attrs")

    def __init__(self, name, sec, addr, attrs):
        self.name, self.sec, self.addr = name, sec, addr
        self.attrs = collections.OrderedDict((a.split(":", 1) + [None])[:2] for a in (attrs or "").split())
        self.size = int(self.attrs.get("size") or "0", 0)
        self.type = self.attrs.get("type") or "object"

    def line(self, name=None, addr=None, size=None):
        a = collections.OrderedDict(self.attrs)
        if size is not None and "size" in a:
            a["size"] = f"0x{size:X}"
        body = " ".join(k if v is None else f"{k}:{v}" for k, v in a.items())
        return f"{name or self.name} = {self.sec}:0x{self.addr if addr is None else addr:08X}; // {body}"


class Module:
    def __init__(self, name):
        self.name, self.syms, self.units = name, [], []
        self.data, self.ref, self.start = {}, {}, {}  # section bytes, (section, address) -> reference, section start

    def index(self):
        self.syms.sort(key=lambda s: (s.sec, s.addr))
        self.by_sec = collections.defaultdict(list)
        for s in self.syms:
            self.by_sec[s.sec].append(s)
        self.addrs = {k: [s.addr for s in v] for k, v in self.by_sec.items()}

    def at(self, sec, addr):
        """The symbol that holds this address."""
        v = self.by_sec.get(sec, [])
        i = bisect.bisect_right(self.addrs.get(sec, []), addr) - 1
        while i >= 0:
            s = v[i]
            if s.type != "label" and s.addr <= addr < s.addr + max(s.size, 1):
                return s
            if s.type != "label":
                return None
            i -= 1
        return None


def read_symbols(path):
    out = []
    for l in path.read_text(encoding="utf-8").splitlines():
        m = SYM.match(l.strip())
        if m:
            s = Sym(m[1], m[2], int(m[3], 16), m[4])
            out.append(s)
    return out


def read_splits(path):
    head, units, cur = [], [], None
    for l in path.read_text(encoding="utf-8").splitlines():
        if not l.strip():
            continue
        if not l[0].isspace():
            cur = None if l.startswith("Sections:") else (l.rstrip(), [])
            if cur:
                units.append(cur)
            continue
        if cur is None:
            head.append(l)
            continue
        w = l.split()
        kv = dict((x.split(":", 1) + [None])[:2] for x in w[1:])
        cur[1].append([w[0], int(kv.pop("start"), 16), int(kv.pop("end"), 16), kv])
    return head, units


def rename_sections(m, head):
    """dtk numbers the sections it doesn't know. The versions have the same ones, so take USA's names."""
    old = [l.split()[0] for l in m.head]
    new = dict(zip(old, [l.split()[0] for l in head]))
    if len(old) != len(head):
        sys.exit(f"{m.name}: other sections than {BASE}: {old}")
    for s in m.syms:
        s.sec = new.get(s.sec, s.sec)
    m.data = {new.get(k, k): v for k, v in m.data.items()}
    m.start = {new.get(k, k): v for k, v in m.start.items()}
    m.ref = {(new.get(k[0], k[0]), k[1]): (r, (t[0], new.get(t[1], t[1]) if t[0] == m.name else t[1], t[2])) for k, (r, t) in m.ref.items()}
    # USA's section types, this version's alignments.
    m.head = [re.sub(r"align:\d+", re.search(r"align:\d+", l)[0], h) for l, h in zip(m.head, head)]
    m.index()


def read_elf(path):
    b = path.read_bytes()
    shoff, shnum, shstr = struct.unpack(">I", b[32:36])[0], *struct.unpack(">HH", b[48:52])
    sh = [struct.unpack(">10I", b[shoff + i * 40:shoff + i * 40 + 40]) for i in range(shnum)]

    def cstr(tab, o):
        o += sh[tab][4]
        return b[o:b.index(b"\0", o)].decode("latin-1")
    names = [cstr(shstr, s[0]) for s in sh]
    syms, rel = [], []
    for i, s in enumerate(sh):
        if s[1] == 2:
            for o in range(s[4], s[4] + s[5], 16):
                n, v, z, info, _, shn = struct.unpack(">IIIBBH", b[o:o + 16])
                syms.append((cstr(s[6], n), v, info & 15, info >> 4, shn))
    for i, s in enumerate(sh):
        if s[1] == 4:
            for o in range(s[4], s[4] + s[5], 12):
                off, info, add = struct.unpack(">IIi", b[o:o + 12])
                rel.append((s[7], off, info & 255, info >> 8, add))
    secs = {i: (names[i], b[s[4]:s[4] + s[5]] if s[1] != 8 else None, s[5]) for i, s in enumerate(sh) if s[2] & 2}
    return secs, syms, rel


def load(version, conf, out):
    """Every module of a version: symbols, splits, section contents, and what each reference points at."""
    mods = {}
    for name in MODS:
        m = Module(name)
        d = conf if name == "main" else conf / name
        m.syms, (m.head, m.units) = read_symbols(d / "symbols.txt"), read_splits(d / "splits.txt")
        m.index()
        mods[name] = m
    names = {n: {} for n in MODS}
    for n, m in mods.items():
        for s in m.syms:
            names[n].setdefault(s.name, []).append(s)
    unresolved = collections.Counter()
    for n, m in mods.items():
        units = {u[0].split(":")[0]: u[1] for u in m.units}
        stem = {re.sub(r"\.\w+$", "", k): v for k, v in units.items()}
        images = collections.defaultdict(dict)
        d = out / "obj" if n == "main" else out / n / "obj"
        for p in d.rglob("*.o"):
            secs, syms, rel = read_elf(p)
            key = p.relative_to(d).with_suffix("").as_posix()
            base = {}
            ranges = collections.defaultdict(list)
            for r in stem.get(key, []):
                if "common" not in r[3]:
                    ranges[r[3].get("rename") or r[0]].append(r)
            for i, (sn, data, size) in secs.items():
                if ranges.get(sn):
                    r = ranges[sn].pop(0)
                    base[i] = (r[0], r[1])
                    continue
                for sym in syms:
                    c = names[n].get(sym[0], [])
                    if sym[4] == i and len(c) == 1:
                        base[i] = (c[0].sec, c[0].addr - sym[1])
                        break
                a = re.match(r"auto_\d+_([0-9A-F]+)_(\w+)$", p.stem)
                if i not in base and a:
                    base[i] = ("." + a[2], int(a[1], 16))
            for i, (sn, data, size) in secs.items():
                if i in base and data is not None:
                    images[base[i][0]][base[i][1]] = data
            for sec, off, typ, sy, add in rel:
                if sec not in base:
                    continue
                name, val, _, _, shn = syms[sy]
                if shn in base:
                    t = (n, base[shn][0], base[shn][1] + val + add)
                else:
                    c = [(k, s) for k in [n] + MODS for s in names[k].get(name, [])]
                    a = re.search(r"_([0-9A-F]{8})$", name)
                    if not c and a:  # a local that another file uses: dtk adds its address
                        c = [(k, s) for k in MODS for s in mods[k].syms if s.addr == int(a[1], 16) and name == f"{s.name}_{a[1]}"]
                    if not c:
                        unresolved[name] += 1
                        continue
                    g = [x for x in c if x[1].attrs.get("scope") != "local"] or c
                    t = (g[0][0], g[0][1].sec, g[0][1].addr + add)
                m.ref[base[sec][0], base[sec][1] + off] = (R_NAMES.get(typ, typ), t)
        for sec, parts in images.items():
            lo, hi = min(parts), max(a + len(x) for a, x in parts.items())
            img = bytearray(hi - lo)
            for a, x in parts.items():
                img[a - lo:a - lo + len(x)] = x
            m.start[sec], m.data[sec] = lo, bytes(img)
    if unresolved:
        print(f"{version}: {sum(unresolved.values())} references to unknown names, {dict(unresolved.most_common(8))}")
    return mods


def dtk_split(cfg, out, update):
    dtk = next(p for p in (ROOT / "build/tools/dtk.exe", ROOT / "build/tools/dtk") if p.exists())
    cmd = [str(dtk), "dol", "split", "-j", "5", *([] if update else ["--no-update"]),
           cfg.relative_to(ROOT).as_posix(), out.relative_to(ROOT).as_posix()]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode:
        sys.exit(r.stdout + r.stderr)


def split_game(version, conf, work, fresh):
    """Run dtk on a version, into work/. With fresh, ignore the version's symbols.txt and splits.txt."""
    if (work / "out").exists():
        shutil.rmtree(work / "out")
    for n in MODS:
        (work if n == "main" else work / n).mkdir(parents=True, exist_ok=True)
    y = (conf / "config.yml").read_text(encoding="utf-8")
    if fresh:
        # Only the paths and hashes: everything else in it holds addresses this script works out.
        y = "\n".join(l for l in y.splitlines() if re.match(r"(\s*-? *(object|hash|symbols|splits|mw_comment_version)|modules):", l)) + "\n"
        for n in MODS:
            for f in ("symbols.txt", "splits.txt"):
                (work / ("" if n == "main" else n) / f).unlink(missing_ok=True)
        rel = work.relative_to(ROOT).as_posix()
        y = y.replace(f"config/{version}/", rel + "/")
    cfg = work / "config.yml"
    cfg.write_text(y, encoding="utf-8")
    dtk_split(cfg, work / "out", fresh)
    return load(version, work if fresh else conf, work / "out")


def words(m, s):
    """A function as masked instructions, one list strict (only references masked), one loose."""
    lo, img = m.start[s.sec], m.data[s.sec]
    strict, loose = [], []
    for a in range(s.addr, s.addr + (s.size & ~3), 4):
        w = struct.unpack(">I", img[a - lo:a - lo + 4].ljust(4, b"\0"))[0]
        r = m.ref.get((s.sec, a)) or m.ref.get((s.sec, a + 2))
        op = w >> 26
        if r:
            w &= {"REL24": 0xFC000003, "REL14": 0xFFFF0003, "SDA21": 0xFFE00000}.get(r[0], 0xFFFF0000)
            w |= {"REL24": 4, "SDA21": 8}.get(r[0], 0)
        strict.append(w)
        # D-form immediates can move with data: addi, loads and stores. Keep the registers.
        loose.append(w & 0xFFFF0000 if r is None and (op in (12, 13, 14, 15) or 32 <= op <= 55) and w >> 16 & 31 != 1 else w)
    return strict, loose


def pair_functions(us, jp, fixed, banned):
    """[(usa, target, confidence, reason)] in address order, never crossing."""
    out = []
    for sec in CODE:
        A = [s for s in us.by_sec.get(sec, []) if s.type == "function"]
        B = [s for s in jp.by_sec.get(sec, []) if s.type == "function"]
        if not A or not B:
            continue
        ka, kb = [words(us, s) for s in A], [words(jp, s) for s in B]
        got = {}

        def anchor(kind, alo, ahi, blo, bhi):
            """Pair runs of functions whose code agrees, longest runs first."""
            x = [hash(tuple(k[kind])) for k in ka[alo:ahi]]
            y = [hash(tuple(k[kind])) for k in kb[blo:bhi]]
            for i, j, n in difflib.SequenceMatcher(None, x, y, autojunk=False).get_matching_blocks():
                for k in range(n):
                    if A[alo + i + k].name not in banned:
                        got[alo + i + k] = (blo + j + k, "high" if kind == 0 else "medium", "same code" if kind == 0 else "same code, other offsets")

        def gaps():
            ks = sorted(got)
            prev = (-1, -1)
            for a in ks + [len(A)]:
                b = got[a][0] if a < len(A) else len(B)
                if a - prev[0] > 1 and b - prev[1] > 1:
                    yield prev[0] + 1, a, prev[1] + 1, b
                prev = (a, b)
        baddr = {s.addr: i for i, s in enumerate(B)}
        for i, s in enumerate(A):
            if s.name in fixed and fixed[s.name] in baddr:
                got[i] = (baddr[fixed[s.name]], "high", "carry.txt")
        for g in list(gaps()):
            anchor(0, *g)
        for g in list(gaps()):
            anchor(1, *g)
        for alo, ahi, blo, bhi in list(gaps()):
            # What is left between two pairs: the alignment with the most code in common.
            n, m = ahi - alo, bhi - blo
            sim = [[0.0] * m for _ in range(n)]
            for i in range(n):
                for j in range(m):
                    x, y = ka[alo + i][1], kb[blo + j][1]
                    if x and y and min(len(x), len(y)) * 3 >= max(len(x), len(y)) and n * m < 4000:
                        ops = lambda v: [w >> 16 for w in v]
                        sim[i][j] = difflib.SequenceMatcher(None, ops(x), ops(y), autojunk=False).ratio()
            best = [[0.0] * (m + 1) for _ in range(n + 1)]
            for i in range(n - 1, -1, -1):
                for j in range(m - 1, -1, -1):
                    s = sim[i][j] if sim[i][j] >= 0.45 else -1
                    best[i][j] = max(best[i + 1][j], best[i][j + 1], best[i + 1][j + 1] + s * (len(ka[alo + i][1]) ** 0.5) if s > 0 else 0)
            i = j = 0
            if n == m == 1 and best[0][0] == 0 and A[alo].name not in banned:
                got[alo] = (blo, "low", f"the only one left between two pairs, similar {sim[0][0]:.2f}")
                continue
            while i < n and j < m:
                if best[i][j] == best[i + 1][j]:
                    i += 1
                elif best[i][j] == best[i][j + 1]:
                    j += 1
                else:
                    if A[alo + i].name not in banned:
                        got[alo + i] = (blo + j, "medium" if sim[i][j] >= 0.8 else "low", f"similar code {sim[i][j]:.2f}")
                    i, j = i + 1, j + 1
        # dtk makes a function of its own from a last blr that only a jump table reaches.
        taken = {j for j, _, _ in got.values()}
        for i, (j, _, _) in got.items():
            if j + 1 < len(B) and j + 1 not in taken and A[i].size == B[j].size + 4 and B[j + 1].size == 4 and B[j + 1].addr == B[j].addr + B[j].size:
                B[j].size += 4
        out += [(A[i], B[j], c, r, ka[i][1], kb[j][1]) for i, (j, c, r) in sorted(got.items())]
    return out


def votes_from_code(us, jp, pairs, votes):
    for a, b, _, _, x, y in pairs:
        if x == y:
            blocks = [(0, 0, len(x))]
        else:
            # Changed code: runs that agree, once with registers and once by operation only.
            blocks = []
            for f in (lambda w: w, lambda w: w >> 26):
                m = difflib.SequenceMatcher(None, [f(w) for w in x], [f(w) for w in y], autojunk=False)
                blocks += [t for t in m.get_matching_blocks() if t[2] >= 4]
        for i, j, n in blocks:
            for k in range(n):
                for h in (0, 2):
                    p = us.ref.get((a.sec, a.addr + 4 * (i + k) + h))
                    q = jp.ref.get((b.sec, b.addr + 4 * (j + k) + h))
                    if p and q and p[0] == q[0] and p[1][:2] == q[1][:2]:
                        votes[p[1][:2]][p[1][2]][q[1][2]] += 1


def chain(points):
    """The heaviest set of (usa, target, weight) that keeps the order."""
    points.sort()
    ys = sorted({p[1] for p in points})
    pos = {y: i + 1 for i, y in enumerate(ys)}
    tree = [(0, -1)] * (len(ys) + 1)
    back = []
    i = 0
    while i < len(points):
        j = i
        new = []
        while j < len(points) and points[j][0] == points[i][0]:
            k, best = pos[points[j][1]] - 1, (0, -1)
            while k > 0:
                best = max(best, tree[k])
                k &= k - 1
            back.append(best[1])
            new.append((best[0] + points[j][2], j))
            j += 1
        for w, idx in new:
            k = pos[points[idx][1]]
            while k < len(tree):
                tree[k] = max(tree[k], (w, idx))
                k += k & -k
        i = j
    idx = max(tree)[1] if len(tree) > 1 else -1
    out = []
    while idx >= 0:
        out.append(points[idx])
        idx = back[idx]
    return out[::-1]


def cells(m, sec, lo, hi):
    """Contents of a data range by word, with each reference as (section, None)."""
    if sec not in m.data:
        return None
    b, st = m.data[sec], m.start[sec]
    out = []
    for a in range(lo, hi, 4):
        r = m.ref.get((sec, a))
        out.append(("ref", r[1][0], r[1][1]) if r else b[max(a - st, 0):min(a, hi - 4) - st + 4])
    return out


def pair_data(us, jp, votes, fixed, banned, sizes):
    """{usa symbol: (address, size, confidence, reason)} for one module's data."""
    out = {}
    for sec, syms in us.by_sec.items():
        if sec in CODE or sec in ("extab", "extabindex") or sec not in jp.by_sec and sec not in jp.data:
            continue
        syms = [s for s in syms if s.type != "label"]
        if not syms:
            continue
        if sec in jp.data:
            jlo, jend = jp.start[sec], jp.start[sec] + len(jp.data[sec])
        else:
            jlo, jend = min(s.addr for s in jp.by_sec[sec]) if us.name == "main" else 0, max(s.addr + s.size for s in jp.by_sec[sec])
        v = votes.get((us.name, sec), {})
        pts = []
        for a, c in v.items():
            for b, n in c.items():
                pts.append((a, b, n))
        # The order in a section is mostly the same in both. carry.txt can name symbols that moved: those stay out of it.
        order = {p[0] for p in chain([(s.addr, fixed[s.name], max(s.size, 1)) for s in syms if s.name in fixed])}
        moved = [s for s in syms if s.name in fixed and s.addr not in order]
        syms = [s for s in syms if s not in moved]
        taken = {a for s in moved for a in range(fixed[s.name], fixed[s.name] + max(sizes.get(s.name, s.size), 1))}
        for s in moved:
            pts = [p for p in pts if p[0] != s.addr]
        pts = [p for p in pts if p[1] not in taken]
        for s in syms:
            if s.name in fixed:
                pts = [p for p in pts if p[0] != s.addr] + [(s.addr, fixed[s.name], 10 ** 6)]
        ulo, uend = us.start.get(sec, syms[0].addr if us.name == "main" else 0), max(s.addr + s.size for s in syms)
        line = chain(pts)
        known = {p[0]: (p[1], p[2]) for p in line}
        ax = [ulo - 1] + [p[0] for p in line] + [uend]
        ay = [jlo - 1] + [p[1] for p in line] + [jend]
        placed = []
        # Jump tables: the analysis finds these exactly, so one only pairs with another, and has its size.
        jump = {s.addr: s.size for s in jp.by_sec.get(sec, []) if s.name.startswith("jumptable_")}
        inside = {a for y, z in jump.items() for a in range(y, y + z, 4)}

        def fits(s, y):
            return y in jump if s.name.startswith("jumptable_") else y & ~3 not in inside and y not in taken
        for s in syms:
            if s.name in banned:
                continue
            if s.addr in known and (known[s.addr][1] >= 10 ** 6 or fits(s, known[s.addr][0])):
                y, n = known[s.addr]
                same = cells(us, sec, s.addr, s.addr + s.size) == cells(jp, sec, y, y + s.size)
                if n >= 10 ** 6:
                    r = ("high", "carry.txt")
                elif same and sec not in (".bss", ".sbss", ".sbss2"):
                    r = ("high", f"{n} references, same contents")
                elif n >= 3:
                    r = ("high", f"{n} references")
                else:
                    r = ("medium", f"{n} references")
                placed.append((s, y, *r))
                continue
            i = bisect.bisect_right(ax, s.addr) - 1
            d0, d1 = ay[i] - ax[i], ay[i + 1] - ax[i + 1]
            size = max(s.size, 1)
            best = None
            for d, side in ((d0, 0), (d1, 1)):
                y = s.addr + d
                if not fits(s, y) or y < ay[i] or y + size > ay[i + 1] and d0 != d1 or y % 4 != s.addr % 4 and size >= 4:
                    continue
                w = cells(us, sec, s.addr, s.addr + s.size)
                same = w is not None and w == cells(jp, sec, y, y + s.size)
                if d0 == d1:
                    best = (y, "high" if same else "medium", "between pairs that moved alike" + (", same contents" if same else ""))
                    break
                if same:
                    best = (y, "medium", "same contents next to a pair")
                    break
            if best is None and d0 != d1 and sec in jp.data and size >= 8:
                # Search the target's side of the gap for the same contents.
                w = cells(us, sec, s.addr, s.addr + s.size)
                hits = [y for y in range((ay[i] + 3) & ~3, ay[i + 1] - size + 1, 4) if cells(jp, sec, y, y + s.size) == w] \
                    if ay[i + 1] - ay[i] < 0x8000 else []
                if len(hits) == 1 and any(w) and any(isinstance(c, tuple) or c.strip(b"\0") for c in w):
                    best = (hits[0], "medium", "same contents, found nowhere else nearby")
            if best is None and d0 != d1:
                for d, side in ((d0, 0), (d1, 1)):
                    y = s.addr + d
                    if fits(s, y) and ay[i] <= y and y + size <= ay[i + 1] and (s.size < 4 or y % 4 == s.addr % 4):
                        best = (y, "low", "next to a pair, other contents")
                        break
            if best:
                placed.append((s, *best))
        # Keep the order, and never use an address twice.
        rank = {"high": 100, "medium": 10, "low": 1}
        keep = {(a, b) for a, b, _ in chain([(p[0].addr, p[1], 10 ** 6 if p[3] == "carry.txt" else rank[p[2]]) for p in placed])}
        placed = [p for p in placed if (p[0].addr, p[1]) in keep]
        nxt = [p[1] for p in placed[1:]] + [jend]
        at = sorted(fixed[s.name] for s in moved)
        nxt = [min([b] + [a for a in at if a > p[1]]) for p, b in zip(placed, nxt)]
        tables = sorted(jump)
        for (s, y, c, r), end in zip(placed, nxt):
            size = sizes.get(s.name, s.size)
            if s.name.startswith("jumptable_"):
                size = jump.get(y, size)
            else:
                k = bisect.bisect_right(tables, y)
                end = min(end, tables[k]) if k < len(tables) else end
            if y + size > end:
                size, c, r = end - y, "low" if c == "low" else "medium", r + ", smaller"
            out[s] = (y, size, c, r)
        for s in moved:
            out[s] = (fixed[s.name], sizes.get(s.name, s.size), "high", "carry.txt, moved")
    return out


def read_fixes(path):
    fix = {k: collections.defaultdict(dict) for k in ("pair", "size", "split", "nocommon", "extract", "block")}
    ban, extra = collections.defaultdict(set), collections.defaultdict(list)
    for l in path.read_text(encoding="utf-8").splitlines() if path.exists() else []:
        l = l.split("#")[0].strip() if not l.startswith("symbol") else l.strip()
        if not l:
            continue
        w = l.split()
        if w[0] == "nocommon":
            fix["nocommon"][w[1]] = True
        elif w[0] == "nopair":
            ban[w[1]].add(w[2])
        elif w[0] == "asset":
            extra["asset"].append(" ".join(w[1:]))
        elif w[0] == "symbol":
            extra[w[1]].append(l.split(None, 2)[2])
        elif w[0] == "extract":
            fix["extract"][w[1]] = w[2]
        elif w[0] == "block":
            fix["block"][int(w[1], 0)] = int(w[2], 0)
        elif w[0] == "split":
            fix["split"][w[1]][w[2], w[3]] = (int(w[4], 0), int(w[5], 0))
        elif w[0] in fix:
            fix[w[0]][w[1]][w[2]] = int(w[3], 0)
        else:
            sys.exit(f"{path}: {l}")
    return fix, ban, extra


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("version")
    ap.add_argument("--dry", action="store_true", help="write only build/carry/<VERSION>")
    ap.add_argument("--addr", nargs="*", default=[], help="print where these USA addresses went")
    args = ap.parse_args()
    version = args.version
    if version == BASE:
        sys.exit(f"{BASE} is the version the others are carried from")
    conf = ROOT / "config" / version
    work = ROOT / "build/carry" / version
    us = split_game(BASE, ROOT / "config" / BASE, ROOT / "build/carry" / BASE, False)
    jp = split_game(version, conf, work, True)
    for n in MODS:
        rename_sections(jp[n], us[n].head)
    fix, ban, extra = read_fixes(conf / "carry.txt")

    funcs, votes = {}, collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
    for n in MODS:
        funcs[n] = pair_functions(us[n], jp[n], fix["pair"][n], ban[n])
        votes_from_code(us[n], jp[n], funcs[n], votes)
    data = {}
    for again in range(3):
        for n in MODS:
            data[n] = pair_data(us[n], jp[n], votes, fix["pair"][n], ban[n], fix["size"][n])
        # Paired tables point at more data. Count each of their references once.
        more = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
        for n in MODS:
            for s, (y, size, c, _) in data[n].items():
                for a in range(s.addr, s.addr + min(s.size, size), 4) if c != "low" else ():
                    p, q = us[n].ref.get((s.sec, a)), jp[n].ref.get((s.sec, a - s.addr + y))
                    if p and q and p[1][:2] == q[1][:2] and p[1][1] not in CODE:
                        more[p[1][:2]][p[1][2]][q[1][2]] += 1
        votes = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
        for n in MODS:
            votes_from_code(us[n], jp[n], funcs[n], votes)
        for k, v in more.items():
            for a, c in v.items():
                votes[k][a].update(c)

    write(version, conf, work, us, jp, funcs, data, fix, extra, args)


def splits(n, u, j, pairs, fixed, nocommon):
    """USA's splits.txt with this version's addresses. A range starts at its first paired symbol, and ends where
    the next one starts if they touch in USA."""
    place = {(s.sec, s.addr): y for s, (y, *_) in sorted(pairs.items(), key=lambda p: p[0].type != "label")}
    # Exception tables: follow each function's entry in extabindex to its counterpart.
    fn = {a: y for (sec, a), y in place.items() if sec in CODE}
    entry = {}
    for (sec, a), (_, t) in j.ref.items():
        if sec == "extabindex" and t[1] in CODE:
            entry[t[2]] = a
    for (sec, a), (_, t) in list(u.ref.items()):
        if sec == "extabindex" and t[1] in CODE and fn.get(t[2]) in entry:
            y = entry[fn[t[2]]]
            place[sec, a] = y
            if (sec, a + 8) in u.ref and (sec, y + 8) in j.ref:
                place["extab", u.ref[sec, a + 8][1][2]] = j.ref[sec, y + 8][1][2]
    ranges = collections.defaultdict(list)
    for file, rs in u.units:
        seen = collections.Counter()
        for r in rs:
            seen[r[0]] += 1
            if "common" in r[3] and nocommon:
                continue
            f = file.split(":")[0]
            fx = fixed.get((f, r[0] if seen[r[0]] == 1 else f"{r[0]}#{seen[r[0]]}"))
            ranges[r[0]].append([r[1], r[2], fx[0] if fx else None, fx[1] if fx else None, f, r])
    new, align = {}, {}
    for sec, rs in ranges.items():
        rs.sort(key=lambda r: r[0])
        keys = sorted(a for s, a in place if s == sec)
        for r in rs:
            if r[2] is None:
                i = bisect.bisect_left(keys, r[0])
                if i < len(keys) and keys[i] < r[1]:
                    first = keys[i]
                    near = [s for s in u.by_sec[sec] if r[0] <= s.addr < first and s.type != "label"]
                    r[2] = place[sec, first] - (first - r[0] if not near else 0)
                elif i and not any(r[0] <= s.addr < r[1] for s in u.by_sec[sec]):
                    # Holds no symbol, only padding or a value dtk skips: it moves with what is before it.
                    r[2] = place[sec, keys[i - 1]] + r[0] - keys[i - 1]
                    r[3] = r[2] + r[1] - r[0]
        nxt = None
        for k in range(len(rs) - 1, -1, -1):
            r = rs[k]
            if r[2] is None:
                print(f"{n}: {r[4]} has nothing paired in {sec} 0x{r[0]:X}-0x{r[1]:X}: left out")
                continue
            if r[3] is None:
                if nxt and r[1] == nxt[0]:
                    r[3] = nxt[2]
                else:
                    last = max((s for s in u.by_sec[sec] if r[0] <= s.addr < r[1] and (sec, s.addr) in place), key=lambda s: s.addr + s.size)
                    size = pairs[last][1] if last in pairs else last.size
                    y = place[sec, last.addr] + size
                    pad = r[1] - last.addr - last.size
                    al = next((a for a in (1, 4, 8, 16, 32) if r[1] % a == 0 and pad < a), 1)
                    r[3] = (y + al - 1) // al * al
                    if nxt:
                        r[3] = min(r[3], nxt[2])
                    else:
                        r[3] = min(r[3], j.start[sec] + len(j.data[sec]) if sec in j.data else max(s.addr + s.size for s in j.by_sec[sec]))
            # A gap in front of a file that wants a coarse alignment, which USA hides if its own address fits.
            before = [pairs[x] for x in u.by_sec[sec] if x.addr < r[0] and x in pairs][-1:] if sec not in CODE else []
            hole = r[2] - before[0][0] - before[0][1] if before else 0
            if k and rs[k - 1][1] == r[0] and 8 <= hole < 32 and "align" not in r[5][3]:
                al = 16 if hole < 16 and r[2] % 32 else 32
                if r[2] % al == 0:
                    align[id(r[5])] = al
            nxt = r
            new[id(r[5])] = (r[2], r[3])
    # Ranges for a section that the file has only in this version: what USA's files left there gives way.
    here = {(file.split(":")[0], r[0]) for file, rs in u.units for r in rs}
    extra = collections.defaultdict(list)
    for (f, sec), (a, b) in fixed.items():
        if (f, sec.split("#")[0]) not in here:
            extra[f].append(f"\t{sec:11} start:0x{a:08X} end:0x{b:08X}")
            for r in ranges[sec]:
                x, y = new.get(id(r[5]), (0, 0))
                if x < b and y > a:
                    new[id(r[5])] = (x, a) if x < a else (b, y)
    out = ["Sections:"] + j.head
    for file, rs in u.units:
        if not any(id(r) in new and new[id(r)][0] < new[id(r)][1] for r in rs):
            continue
        out += ["", file]
        for r in rs:
            if id(r) in new and new[id(r)][0] < new[id(r)][1]:
                a, b = new[id(r)]
                more = "".join(f" {k}" if v is None else f" {k}:{v}" for k, v in r[3].items())
                more += f" align:{align[id(r)]}" if id(r) in align else ""
                out.append(f"\t{r[0]:11} start:0x{a:08X} end:0x{b:08X}{more}")
        out += extra[file.split(":")[0]]
    return "\n".join(out) + "\n"


def config(version, conf, us, where, nocommon, extra, extract, block):
    """USA's config.yml with this version's hashes and addresses, less the extracts of symbols it does not have."""
    names = {s.name for v in where.values() for s in v} | {l.split()[0] for v in extra.values() for l in v}
    own = iter(re.findall(r"hash: (\w+)", (conf / "config.yml").read_text(encoding="utf-8")))
    mod, out = "main", []

    def move(sec, a, end):
        s = us[mod].at(sec, a - end) if sec else next((x for k in us[mod].by_sec for x in [us[mod].at(k, a - end)] if x), None)
        if s not in where[mod]:
            sys.exit(f"config.yml: nothing paired at {mod} 0x{a:X}")
        y, size = where[mod][s][:2]
        return y + size if end and a - s.addr >= s.size else y + a - s.addr

    skip = False
    for l in (ROOT / "config" / BASE / "config.yml").read_text(encoding="utf-8").splitlines():
        m = re.match(r"\s*- symbol: (\S+)", l)
        skip = m[1] not in names if m else skip and l.startswith(" ")
        if skip:
            continue
        m = re.search(r"object: .*/(\w+)\.rel", l)
        mod = m[1] if m else mod
        l = l.replace(BASE, version)
        if l.startswith("common_start") and "main" in nocommon:
            l = "# No common_start: see nocommon in carry.txt."
        if "hash:" in l:
            l = re.sub(r"hash: \w+", "hash: " + next(own), l)
        elif not l.lstrip().startswith("#"):
            l = re.sub(r"(?:(\.\w+):)?0x([0-9A-Fa-f]{8})", lambda t: (t[1] + ":" if t[1] else "") + f"0x{move(t[1], int(t[2], 16), 'end:' in l):08X}", l)
        out.append(l)
        if l == "block_relocations:":
            out += [x for a, b in block.items() for x in (f"- source: 0x{a:08X}", f"  end: 0x{b:08X}")]
        if l == "extract:":
            out += [x for s, h in extract.items() for x in (f"- symbol: {s}", f"  header: {h}", "  header_type: raw")]
    return "\n".join(out) + "\n"


def asset_line(path, off, disc, flags, look, rept):
    rel = path.startswith("aram/")
    unit = 0x20 if rel else 0x800
    slot = (disc + unit - 1) // unit * unit
    return f"{path} 0x{off:08X} 0x{disc:X} {flags} {look} {rept} 0x{slot:X} {int(rel)}"


def assets(version, us, jp, where, own):
    """The records of ZZZZ.dat's files (docs/file_descriptor_tables.md) in this version, read from the tables that
    hold them. gen_assets_h.py turns the list into macros. A file that no table names is left out."""
    base = [l.split() for l in (ROOT / "config" / BASE / "assets.txt").read_text(encoding="utf-8").splitlines() if l and l[0] != "#"]
    chunk = int(next(l[1] for l in base if l[0] == "aram_chunk"), 16)
    record, order = {}, []
    for path, off, disc, flags, look, rept, _, rel, _ in sorted((l for l in base if len(l) == 9), key=lambda l: (int(l[1], 16), l[0])):
        off = int(off, 16) - (chunk if rel == "1" else 0)
        record.setdefault(struct.pack(">HBBIII", 0, int(rept), int(look), int(flags, 16), off, int(disc, 16)), (path, rel == "1"))
        order.append(path)
    found, there = collections.defaultdict(collections.Counter), None
    for n in MODS:
        u, j = us[n], jp[n]
        for s, (y, size, *_) in where[n].items():
            if s.sec not in (".data", ".rodata") or s.type != "object":
                continue
            a, b = u.data[s.sec][s.addr - u.start[s.sec]:][:s.size], j.data[s.sec][y - j.start[s.sec]:][:size]
            for i in range(0, min(len(a), len(b)) - 15, 4):
                w = struct.unpack(">4I", a[i : i + 16])
                if w[0] == 0 and w[1] == w[3] and w[2] == chunk:
                    there = struct.unpack(">4I", b[i : i + 16])[2]
                if a[i : i + 16] in record:
                    found[record[a[i : i + 16]]][b[i : i + 16]] += 1
    out = [
        f"# ZZZZ.dat's files in {version}, written by tools/carry_symbols.py from the tables that name them.",
        f"# Paths come from config/{BASE}/assets.txt. Then run python tools/gen_assets_h.py.",
        "# Columns: path offset disc_size flags_size lookback repeat slot rel",
        "# slot: the room the file has: disc_size rounded up to 0x800, or to 0x20 in the ARAM chunk.",
        "# rel 1: the file is inside the ARAM chunk; its path starts with aram/.",
        f"aram_chunk 0x{there:08X}",
    ]
    for l in own:
        found.pop((l.split()[0], l.startswith("aram/")), None)
    for (path, rel), c in sorted(found.items(), key=lambda x: order.index(x[0][0])):
        if len(c) > 1:
            print(f"assets: {path} has {len(c)} different records; took the most common")
        w0, rept, look, flags, off, disc = struct.unpack(">HBBIII", c.most_common(1)[0][0])
        out.append(asset_line(path, off + (there if rel else 0), disc, f"0x{flags:08X}", look, rept))
    for path, off, disc, flags, look, rept in (l.split() for l in own):
        out.append(asset_line(path, int(off, 16), int(disc, 16), flags, look, rept))
    print(f"assets    {len(found)} of {len(order)} files")
    return "\n".join(out) + "\n"


def write(version, conf, work, us, jp, funcs, data, fix, extra, args):
    usnames = {s.name for n in MODS for s in us[n].syms}
    tsv = ["module\tsection\tusa_address\ttarget_address\tname\tconfidence\treason"]
    where = {}
    for n in MODS:
        u, j = us[n], jp[n]
        pairs = {a: (b.addr, fix["size"][n].get(a.name, b.size), c, r) for a, b, c, r, _, _ in funcs[n]}
        pairs.update(data[n])
        for s in u.syms:
            # A label moves with the function it is in. Startup code and section marks keep their names.
            if s in pairs or s.sec in ("extab", "extabindex"):
                continue
            t = [x for x in j.by_sec.get(s.sec, []) if x.name == s.name] if s.sec in (".ctors", ".dtors", ".init") else []
            if t:
                pairs[s] = (t[0].addr, t[0].size, "high", "same name")
            elif s.type == "label" and s.sec == ".text":
                f = u.at(s.sec, s.addr)
                if f in pairs and pairs[f][1] == f.size:
                    pairs[s] = (pairs[f][0] + s.addr - f.addr, s.size, pairs[f][2], "in " + f.name)
        where[n] = pairs
        ends = splits(n, u, j, pairs, fix["split"][n], n in fix["nocommon"])
        spans = collections.defaultdict(list)
        lines = collections.defaultdict(list)
        labels = set()
        for s, (y, size, c, r) in pairs.items():
            if s.type == "label":
                labels.add((s.sec, y))
            else:
                spans[s.sec].append((y, y + max(size, 1)))
            lines[s.sec].append((y, s.line(addr=y, size=size)))
            tsv.append(f"{n}\t{s.sec}\t0x{s.addr:08X}\t0x{y:08X}\t{s.name}\t{c}\t{r}")
        for l in extra[n]:
            m = SYM.match(l)
            x = Sym(m[1], m[2], int(m[3], 16), m[4])
            spans[x.sec].append((x.addr, x.addr + max(x.size, 1)))
            lines[x.sec].append((x.addr, x.line()))
        kept = 0
        for sec, v in j.by_sec.items():
            sp = sorted(spans[sec])
            starts = [a for a, _ in sp]
            for x in v:
                i = bisect.bisect_right(starts, x.addr) - 1
                if (sec, x.addr) in labels if x.type == "label" else i >= 0 and x.addr < sp[i][1]:
                    continue
                if x.type != "label" and i + 1 < len(sp) and x.size and x.addr + x.size > sp[i + 1][0]:
                    x.size = sp[i + 1][0] - x.addr
                name = x.name
                if name in usnames and sec not in ("extab", "extabindex"):
                    name = f"{name}_{version}"
                lines[sec].append((x.addr, x.line(name=name, size=x.size)))
                kept += sec not in ("extab", "extabindex") and x.type != "label"
        order = {l.split()[0]: i for i, l in enumerate(j.head)}
        text = [t for sec in sorted(lines, key=lambda s: order.get(s, 99)) for _, t in sorted(lines[sec], key=lambda t: t[0])]
        d = conf if n == "main" else conf / n
        d = work / "new" / d.relative_to(conf)
        d.mkdir(parents=True, exist_ok=True)
        (d / "splits.txt").write_text(ends, encoding="utf-8", newline="\n")
        (d / "symbols.txt").write_text("\n".join(text) + "\n", encoding="utf-8", newline="\n")
        for kind, sel in (("functions", lambda s: s.type == "function"), ("data", lambda s: s.type == "object" and s.sec not in ("extab", "extabindex"))):
            t = [s for s in u.syms if sel(s)]
            c = collections.Counter(pairs[s][2] for s in t if s in pairs)
            print(f"{n:6}{kind:10}{sum(c.values()):5} of {len(t):5} paired: {c['high']} high, {c['medium']} medium, {c['low']} low")
        print(f"{n:6}{'only here':10}{kept:5} symbols keep their automatic names")
        names = collections.Counter(re.match(r"\S+", t)[0] for t in text if "scope:local" not in t)
        dup = [k for k, v in names.items() if v > 1]
        if dup:
            sys.exit(f"{n}: names used twice: {dup[:10]}")
    (work / "new/config.yml").write_text(config(version, conf, us, where, fix["nocommon"], extra, fix["extract"], fix["block"]), encoding="utf-8", newline="\n")
    (work / "new/assets.txt").write_text(assets(version, us, jp, where, extra["asset"]), encoding="utf-8", newline="\n")
    (work / "pairs.tsv").write_text("\n".join(tsv) + "\n", encoding="utf-8", newline="\n")
    for a in args.addr:
        n, a = a.split(":")
        a = int(a, 16)
        for s, (y, size, c, r) in where[n].items():
            if s.addr <= a < s.addr + max(s.size, 1):
                print(f"{n}:0x{a:X} {s.name}+0x{a - s.addr:X} -> 0x{y + a - s.addr:X} ({c}, {r})")
    if not args.dry:
        shutil.copytree(work / "new", conf, dirs_exist_ok=True)
        # dtk adds a symbol for anything left uncovered. Let it, so that the build changes nothing later.
        dtk_split(conf / "config.yml", work / "out", True)
        print(f"wrote {conf.relative_to(ROOT).as_posix()}")


if __name__ == "__main__":
    main()

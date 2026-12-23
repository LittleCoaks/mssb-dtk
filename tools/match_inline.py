#!/usr/bin/env python3
"""Show why MWCC inlines a call or keeps it.

    python tools/match_inline.py src/game/batting/batter.c                 # callers whose calls differ from the target
    python tools/match_inline.py src/game/batting/batter.c ifSwing         # every same-file call in one caller
    python tools/match_inline.py src/game/batting/batter.c ifSwing --total # also its expanded size (about 20 compiles)
    python tools/match_inline.py src/game/batting/batter.c --statements calculateIfHitBall
                                                                          # its statement count as the 30 limit sees it

The rule is in docs/matching/inlining.md, "How MWCC decides". For each callee the second form prints its cost, our
decision and the target's. `limit` is the largest cost that is inlined: 512, halved until the
caller's expanded size is at most 7000. The indented rows are calls inside the callee above them. They add to its cost
even when they are over the limit themselves. A callee without a cost is no candidate: it has over 30 statements, or
its body is in another file.

Run configure.py first, and build once so there is a target object. --variant FILE measures an edited copy of the
source. --drop-pragmas leaves out the file's own dont_inline pragmas. The source file is never changed.

Only the cost table needs the tracer, mwcc-tools (https://github.com/PrimeDecomp/mwcc-tools). Give its executable with
--tracer or in the MWCC_TOOLS environment variable, or have it on PATH. It reads its own settings (MWCC_ORACLE_ROOT,
MWCC_WASM_DOWNLOAD) from the environment. ninja is taken from NINJA or PATH.
"""
import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match_classify import REPO
from match_variants import find_ninja

R_PPC_REL24 = 10


def compile_command(build_file, version, src):
    """The compiler call for src, split into (program and flags), without its -c and -o."""
    out = subprocess.run([find_ninja(), "-f", build_file, "-t", "commands", "all_source"], cwd=REPO,
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        m = re.search(r" -c (\S+) -o \S+", line)
        if m and "mwcceppc" in line and m[1].replace("\\", "/") == src and f"build\\{version}\\" in line.replace("/", "\\"):
            return re.sub(r"^cmd /c ", "", line[:m.start()]).replace(" -MMD", "").split()
    raise SystemExit(f"no compile command for {src} ({version}) in {build_file}: run configure.py --version {version}")


def functions(path):
    """{function: (code, [called symbol, ...])} of an object; a call inside the section counts too."""
    d = Path(path).read_bytes()
    shoff, = struct.unpack_from(">I", d, 32)
    count, = struct.unpack_from(">H", d, 48)
    sections = [struct.unpack_from(">10I", d, shoff + 40 * i) for i in range(count)]
    symbols, relocs = [], {}
    for s in sections:
        if s[1] == 2:
            strings = d[sections[s[6]][4]:]
            for o in range(s[4], s[4] + s[5], 16):
                name, value, size, info, _, index = struct.unpack_from(">IIIBBH", d, o)
                symbols.append((strings[name:strings.index(b"\0", name)].decode(), value, size, info & 15, index))
    for s in sections:
        if s[1] == 4:
            for o in range(s[4], s[4] + s[5], 12):
                offset, info = struct.unpack_from(">II", d, o)
                relocs[s[7], offset] = (info & 255, symbols[info >> 8][0])
    starts = {(x[4], x[1]): x[0] for x in symbols if x[3] == 2}
    result = {}
    for name, value, size, kind, index in symbols:
        if kind != 2 or not size:
            continue
        base, calls = sections[index][4], []
        code = d[base + value:base + value + size]
        for o in range(0, size, 4):
            word, = struct.unpack_from(">I", code, o)
            if word & 0xFC000001 != 0x48000001:
                continue
            if (index, value + o) in relocs:
                calls.append(relocs[index, value + o][1])
            else:
                delta = (word & 0x3FFFFFC) - ((word & 0x2000000) << 1)
                calls.append(starts.get((index, value + o + delta), "?"))
        result[name] = (code, calls)
    return result


def compile_text(command, text, folder):
    src, obj = folder / "unit.c", folder / "unit.o"
    src.write_bytes(text)
    obj.unlink(missing_ok=True)
    r = subprocess.run([*command, "-c", str(src), "-o", str(obj)], cwd=REPO, capture_output=True, text=True,
                       errors="replace")
    if not obj.exists():
        raise SystemExit("does not compile:\n" + (r.stdout + r.stderr)[-1500:])
    return functions(obj)


def expanded_size(command, text, caller, folder):
    """The size the compiler compares with inline_max_total_size at the first limit, or None if it never matters."""
    def code(total):
        return compile_text(command, b"#pragma inline_max_total_size(%d)\n" % total + text, folder)[caller][0]
    low, high = 1, 1 << 17
    free = code(high)
    if code(low) == free:
        return None
    while low < high:
        middle = (low + high) // 2
        if code(middle) == free:
            high = middle
        else:
            low = middle + 1
    return low


def counted_statements(command, text, name, folder):
    """The statements of function `name` that count towards 30, found by adding more until it is no candidate."""
    unix = text.replace(b"\r\n", b"\n")
    m = re.search(rb"(?ms)^[A-Za-z][^\n;{}]*\b" + name.encode() + rb"\([^;{}]*?\)[ \t]*\n?\{(.*?)^\}", unix)
    if not m:
        raise SystemExit(f"no definition of {name} found")
    prototype = re.sub(rb"\s+", b" ", unix[m.start():m.start(1)]).rstrip(b" {")
    if prototype.startswith(b"static") or b"inline" in prototype.split(b"(")[0]:
        raise SystemExit(f"{name} is static or inline: the limit is for plain functions")
    parameters = prototype[prototype.index(b"(") + 1:prototype.rindex(b")")]
    parameters = re.sub(rb"\([^()]*\)", b"", parameters)
    count = 0 if parameters.strip() in (b"", b"void") else parameters.count(b",") + 1
    probe = b"\nvoid match_inline_probe(void) { %s(%s); }\n" % (name.encode(), b", ".join([b"0"] * count))

    def candidate(extra):
        # The probe raises the cost limit, so only the statements decide.
        body = b"extern int match_inline_x; " + b"match_inline_x = 0; " * extra + b"{" + m[1] + b"}"
        text = b"".join([unix[:m.start(1)], body, unix[m.end(1):], b"\n#pragma inline_max_size(100000)\n", probe])
        code = compile_text(command, text, folder)
        return name not in code["match_inline_probe"][1]
    if not candidate(0):
        return None
    low, high = 0, 30
    while low < high:
        middle = (low + high + 1) // 2
        if candidate(middle):
            low = middle
        else:
            high = middle - 1
    return 30 - low


def decisions(tracer, command, text, caller, folder):
    """The tracer's inline records for caller: (callee, depth, chain, cost, inlined), and the limit."""
    src = folder / "unit.c"
    src.write_bytes(text)
    compiler = next(i for i, x in enumerate(command) if x.lower().endswith("mwcceppc.exe"))
    m = re.search(r"GC[\\/](\d)\.(\d)(?:\.(\d))?", command[compiler])
    version = "GC_" + "_".join(x for x in m.groups() if x)
    call = {"source": str(src), "version": version, "flags": json.dumps(command[compiler + 1:]), "directory": str(REPO),
            "function": caller, "check": "false", "streams": '{"full_cost":true}', "views": '{"text":true,"raw":true}'}
    r = subprocess.run([tracer, "call", "oracle.trace", *(f"{k}={v}" for k, v in call.items())], cwd=REPO,
                       capture_output=True, text=True, encoding="utf-8", errors="replace")
    try:
        data = json.loads(r.stdout)
    except ValueError:
        raise SystemExit("the tracer failed:\n" + (r.stderr or r.stdout)[-1500:])
    rows, limit, cost = [], None, None
    for line in data.get("result", data).get("raw", []):
        if line.startswith("inl.cost") and " nest=0" in line:
            cost = int(re.search(r"full=(\d+)", line)[1])
            limit = int(re.search(r"threshold=(\d+)", line)[1])
        elif line.startswith("inl.can"):
            f = dict(re.findall(r"(\w+)=(\S*)", line))
            body = f["body"] == "1"
            rows.append((f["link"], int(f["depth"]), f["chain"], cost if body else None, f["result"] == "1"))
            cost = None
    return rows, limit


def target_object(args):
    if args.target:
        return Path(args.target)
    config = REPO / "objdiff.json"
    if config.exists():
        for unit in json.loads(config.read_text(encoding="utf-8")).get("units", []):
            if unit.get("metadata", {}).get("source_path", "").replace("\\", "/") == args.src and unit.get("target_path"):
                path = REPO / unit["target_path"]
                if path.exists() and args.version in unit["target_path"]:
                    return path
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", help="source file, e.g. src/game/batting/batter.c")
    ap.add_argument("caller", nargs="?", help="the function whose calls to explain")
    ap.add_argument("--version", default="GYQE01")
    ap.add_argument("--build-file", default="build.ninja")
    ap.add_argument("--tracer", default=os.environ.get("MWCC_TOOLS") or shutil.which("mwcc-tools"))
    ap.add_argument("--target", help="object to compare with (default: the unit's target object in objdiff.json)")
    ap.add_argument("--total", action="store_true", help="measure the caller's expanded size")
    ap.add_argument("--statements", metavar="FUNCTION", help="count the statements of this function")
    ap.add_argument("--variant", metavar="FILE", help="use this edited copy of src")
    ap.add_argument("--drop-pragmas", action="store_true", help="ignore the file's own #pragma dont_inline")
    args = ap.parse_args()
    args.src = args.src.replace("\\", "/")

    text = (Path(args.variant) if args.variant else REPO / args.src).read_bytes()
    if args.drop_pragmas:
        text = re.sub(rb"(?m)^[ \t]*#pragma dont_inline\b[^\r\n]*", b"", text)
    command = compile_command(args.build_file, args.version, args.src)
    path = target_object(args)
    target = functions(path) if path else {}
    with tempfile.TemporaryDirectory() as name:
        folder = Path(name)
        if args.statements:
            count = counted_statements(command, text, args.statements, folder)
            print(args.statements, "has over 30 statements" if count is None else f"has {count} statements, limit 30")
            return
        ours = compile_text(command, text, folder)
        if not args.caller:
            if not target:
                raise SystemExit("no target object: build once, or give --target")
            for function, (_, calls) in ours.items():
                a, b = Counter(calls), Counter(target.get(function, (b"", calls))[1])
                if a != b:
                    print(f"{function}: we inline {sorted((b - a).elements())}, we call {sorted((a - b).elements())}")
            return
        if args.caller not in ours:
            raise SystemExit(f"{args.caller} is not in the object")
        if not args.tracer:
            raise SystemExit("the tracer was not found: use --tracer or MWCC_TOOLS")
        rows, limit = decisions(args.tracer, command, text, args.caller, folder)
        wanted = set(target[args.caller][1]) if args.caller in target else None
        seen = set()
        print(f"{'callee':<48}  cost  ours    target")
        for link, depth, chain, cost, inlined in rows:
            if (link, chain) in seen or (link not in ours and cost is None):
                continue
            seen.add((link, chain))
            mine = "inline" if inlined else "call"
            theirs = "" if wanted is None or link not in ours else "call" if link in wanted else "inline"
            note = "  <-- differs" if theirs and theirs != mine else ""
            cost = "-" if cost is None else cost
            print(f"{'  ' * depth + link:<48} {cost:>5}  {mine:<7} {theirs}{note}")
        print(f"limit {limit}")
        if args.total:
            size = expanded_size(command, text, args.caller, folder)
            print("expanded size", "does not matter here" if size is None else f"{size} (the limit halves above 7000)")


if __name__ == "__main__":
    main()

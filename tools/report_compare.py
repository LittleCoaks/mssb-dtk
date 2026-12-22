#!/usr/bin/env python3
"""
Compare two objdiff report.json files function by function.

Functions are keyed by module and address, so a rename or a file move is
followed rather than reported as one function missing and another new.

Usage:
    python tools/report_compare.py BEFORE.json AFTER.json            # matching work
    python tools/report_compare.py BEFORE.json AFTER.json --same     # renames, moves

Default: prints improvements and regressions, exits 1 on any regression.
         A function that is gone because the function before it now covers
         its address (a false split folded back in) is listed as "absorbed"
         and is not an error; the function that took it in is still checked.
         A function that is gone with nothing covering its address is.
         It also fails if the share of linked code drops (a file went back to
         the original's code), or the share of data that matches in the built
         game.
--same: any score change at all, or a function missing or added, is an error
        (a rename or file move changes no code); also lists every name change.

Make a report with:
    ninja all_source progress build/GYQE01/report.json
then copy build/GYQE01/report.json somewhere before you change anything.
"""
import argparse
import json
import sys

from progress_badges import data_percent

EPS = 1e-6
SHARE_EPS = 1e-4  # percent; objdiff stores its percentages as 32-bit floats
TOTALS = ("fuzzy_match_percent", "matched_code", "matched_data", "matched_functions",
          "complete_code", "complete_data")


def load(path):
    with open(path, encoding="utf-8") as f:
        report = json.load(f)
    funcs = {}
    for unit in report.get("units", []):
        module = unit.get("metadata", {}).get("module_name", unit["name"].split("/")[0])
        for fn in unit.get("functions", []):
            addr = fn.get("metadata", {}).get("virtual_address", fn.get("address"))
            key = (module, int(addr)) if addr is not None else (unit["name"], fn["name"])
            funcs[key] = (unit["name"], fn["name"], float(fn.get("fuzzy_match_percent", 0)),
                          int(fn.get("size", 0)))
    measures = report.get("measures", {})
    shares = {
        "linked code": float(measures.get("complete_code_percent", 0) or 0),
        "matching data": data_percent(report),
    }
    return measures, funcs, shares


def covering(funcs, key):
    """The function in funcs whose address range holds key's address, if any."""
    module, addr = key
    if not isinstance(addr, int):
        return None
    for (m, start), value in funcs.items():
        if m == module and isinstance(start, int) and start < addr < start + value[3]:
            return value
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("before")
    ap.add_argument("after")
    ap.add_argument("--same", action="store_true", help="expect zero score change (renames, moves)")
    args = ap.parse_args()

    mb, before, shares_b = load(args.before)
    ma, after, shares_a = load(args.after)
    errors = 0
    improved = regressed = renamed = 0

    absorbed = 0
    for key, (unit_b, name_b, pct_b, _) in sorted(before.items(), key=lambda kv: str(kv[0])):
        if key not in after:
            host = covering(after, key)
            if host:
                print(f"absorbed {unit_b} {name_b} -> {host[0]} {host[1]}")
                absorbed += 1
                if args.same:
                    errors += 1
            else:
                print(f"MISSING  {unit_b} {name_b}")
                errors += 1
            continue
        unit_a, name_a, pct_a, _ = after[key]
        if (unit_a, name_a) != (unit_b, name_b):
            renamed += 1
            if args.same:
                print(f"rename   {unit_b} {name_b} -> {unit_a} {name_a}")
        if pct_a < pct_b - EPS:
            print(f"REGRESS  {unit_a} {name_a} {pct_b:.4f} -> {pct_a:.4f}")
            regressed += 1
            errors += 1
        elif pct_a > pct_b + EPS:
            print(f"{'CHANGED ' if args.same else 'improve '} {unit_a} {name_a} {pct_b:.4f} -> {pct_a:.4f}")
            improved += 1
            if args.same:
                errors += 1

    added = [v for k, v in after.items() if k not in before]
    for unit_a, name_a, pct_a, _ in added:
        print(f"NEW      {unit_a} {name_a} {pct_a:.4f}")
    if args.same:
        errors += len(added)

    for field in TOTALS:
        if field in mb or field in ma:
            vb, va = mb.get(field), ma.get(field)
            if str(vb) != str(va):
                print(f"total    {field}: {vb} -> {va}")
                if args.same:
                    errors += 1

    for name, share_b in shares_b.items():
        share_a = shares_a[name]
        if share_a < share_b - SHARE_EPS:
            print(f"DROPPED  {name}: {share_b:.4f}% -> {share_a:.4f}%")
            errors += 1

    print(f"\n{len(before)} functions: {improved} improved, {regressed} regressed, "
          f"{renamed} renamed or moved, {len(added)} new"
          + (f", {absorbed} absorbed" if absorbed else ""))
    if errors:
        print("FAIL" + (" (expected no score change)" if args.same else ""))
        return 1
    print("OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())

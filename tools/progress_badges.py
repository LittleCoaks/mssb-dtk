#!/usr/bin/env python3
"""Write shields.io endpoint badges from an objdiff report.json.

CI publishes the output directory to the `badges` branch; the README reads
the files through https://img.shields.io/endpoint.

    python tools/progress_badges.py build/GYQE01/report.json badges
    python tools/progress_badges.py --version GYQJ01 build/GYQJ01/report.json badges

With --version it writes one badge, version_<VERSION>.json: the share of that
version's code that is linked from source.
"""

import argparse
import json
import re
from pathlib import Path
from typing import Any, Dict, Tuple

# Units decomp-toolkit makes for data that no source file owns yet: gaps in
# splits.txt (auto_*) and common .bss runs with no known owner (common_bss_*).
# The original game had no such files, so they are left out of the file count.
# There are none left; a new one lowers the Data badge and fails
# report_compare.py.
PLACEHOLDER_UNIT = re.compile(r"(^|/)(auto_|common_bss_)")


VERSION_LABELS = {
    "GYQE01": "USA",
    "GYQJ01": "Japan",
    "GYQP01": "Europe",
    "US_DEMO": "USA demo",
    "JP_DEMO": "Japan demo",
}


def is_placeholder(unit: Dict[str, Any]) -> bool:
    return bool(PLACEHOLDER_UNIT.search(unit.get("name", "")))


def file_counts(report: Dict[str, Any]) -> Tuple[int, int]:
    """Complete and total source files, leaving out placeholder units."""
    files = [u for u in report.get("units", []) if not is_placeholder(u)]
    complete = sum(1 for u in files if u.get("metadata", {}).get("complete"))
    return complete, len(files)


def data_percent(report: Dict[str, Any]) -> float:
    """Share of data bytes that match in the linked game.

    objdiff compares objects before linking, so its matched_data misses a
    section when our object also holds an unused constant, table or extab
    entry that mwld strips. A complete unit is linked from our object, and the
    build's sha1 check proves the result is identical, so all its data counts.
    Other units count what objdiff matched.
    """
    matched = total = 0
    for unit in report.get("units", []):
        measures = unit.get("measures", {})
        unit_total = int(measures.get("total_data", 0) or 0)
        total += unit_total
        if unit.get("metadata", {}).get("complete"):
            matched += unit_total
        else:
            matched += int(measures.get("matched_data", 0) or 0)
    return 100.0 * matched / total if total else 0.0


def percent(measures: Dict[str, Any], key: str) -> float:
    return float(measures.get(key, 0) or 0)


def color(value: float) -> str:
    if value >= 100.0:
        return "brightgreen"
    if value >= 50.0:
        return "green"
    if value >= 10.0:
        return "yellow"
    return "orange"


def label_name(name: str) -> str:
    return name[:1].upper() + name[1:]


def write_badge(
    out_dir: Path, name: str, label: str, value: float, detail: str = ""
) -> None:
    message = f"{value:.2f}%"
    if detail:
        message += f" ({detail})"
    badge = {
        "schemaVersion": 1,
        "label": label,
        "message": message,
        "color": color(round(value, 2)),  # as displayed: objdiff's average can come out at 99.99998
    }
    with open(out_dir / f"{name}.json", "w", encoding="utf-8") as f:
        json.dump(badge, f)
        f.write("\n")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("report", type=Path, help="objdiff report.json")
    parser.add_argument("out_dir", type=Path, help="directory to write badges to")
    parser.add_argument("--version", choices=VERSION_LABELS, help="write only this version's badge")
    args = parser.parse_args()

    with open(args.report, "r", encoding="utf-8") as f:
        report = json.load(f)

    args.out_dir.mkdir(parents=True, exist_ok=True)

    measures = report["measures"]
    if args.version:
        write_badge(
            args.out_dir,
            f"version_{args.version}",
            VERSION_LABELS[args.version],
            percent(measures, "complete_code_percent"),
        )
        return

    # Share of code bytes that sit in fully matched functions.
    write_badge(args.out_dir, "code", "Code bytes", percent(measures, "matched_code_percent"))
    # Share of functions that match, counted by function rather than by size.
    functions = int(measures.get("matched_functions", 0) or 0)
    total_functions = int(measures.get("total_functions", 0) or 0)
    write_badge(
        args.out_dir,
        "functions",
        "Functions",
        percent(measures, "matched_functions_percent"),
        f"{functions} / {total_functions}",
    )
    # Share of source files that match completely, without placeholder units.
    files, total_files = file_counts(report)
    write_badge(
        args.out_dir,
        "files",
        "Files",
        100.0 * files / total_files if total_files else 0.0,
        f"{files} / {total_files}",
    )
    # Average match of all code, weighted by size, with partial credit for
    # functions that are close but not exact.
    write_badge(args.out_dir, "fuzzy", "Fuzzy match", percent(measures, "fuzzy_match_percent"))
    write_badge(args.out_dir, "data", "Data", data_percent(report))
    write_badge(args.out_dir, "linked", "Linked", percent(measures, "complete_code_percent"))
    # One code badge per category: "dol" and one per module ("game", "menus", "debug").
    for category in report.get("categories", []):
        cid = category["id"]
        write_badge(
            args.out_dir,
            f"code_{cid}",
            f"{label_name(category.get('name', cid))} Code",
            percent(category["measures"], "matched_code_percent"),
        )


if __name__ == "__main__":
    main()

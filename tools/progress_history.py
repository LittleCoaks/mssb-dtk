#!/usr/bin/env python3
"""Keep a progress history from objdiff reports and draw it as SVG charts.

CI keeps history.json on the `badges` branch. On each push to main it appends
the new report and redraws the charts, which docs/progress.md shows.

    # Add one report to the history
    python tools/progress_history.py append build/GYQE01/report.json history.json \
        --commit <sha> --date <ISO 8601 commit date>

    # Draw progress.svg and progress_dark.svg
    python tools/progress_history.py chart history.json out_dir

    # Fill the history from past commits (slow: builds each one)
    python tools/progress_history.py backfill history.json --since 2025-08-01
"""

import argparse
import datetime as dt
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
from progress_badges import file_counts  # noqa: E402

# Measures kept per entry: name -> (matched key, total key) in report["measures"].
MEASURES = {
    "functions": ("matched_functions", "total_functions"),
    "files": ("complete_units", "total_units"),
    "code": ("matched_code", "total_code"),
    "data": ("matched_data", "total_data"),
}

# Lines drawn on the chart, in categorical order.
SERIES = [
    ("code", "Code bytes"),
    ("functions", "Functions"),
    ("files", "Files"),
]

THEMES = {
    "light": {
        "surface": "#ffffff",
        "text": "#191919",
        "muted": "#666666",
        "grid": "#e5e5e5",
        "axis": "#bdbdbd",
        "series": ["#257de0", "#f47230", "#00b894"],
    },
    "dark": {
        "surface": "#0d1117",
        "text": "#efefef",
        "muted": "#9c9c9c",
        "grid": "#2a2f36",
        "axis": "#4a4f57",
        "series": ["#338ced", "#e76624", "#00a888"],
    },
}


# ---------------------------------------------------------------- history


def entry_from_report(report: Dict[str, Any], commit: str, date: str) -> Dict[str, Any]:
    measures = report["measures"]
    entry: Dict[str, Any] = {"date": date, "commit": commit}
    for name, (matched, total) in MEASURES.items():
        entry[name] = [int(measures.get(matched, 0) or 0), int(measures.get(total, 0) or 0)]
    # Files leave out placeholder units, as the Files badge does.
    entry["files"] = list(file_counts(report))
    return entry


def load_history(path: Path) -> List[Dict[str, Any]]:
    if not path.exists() or path.stat().st_size == 0:
        return []
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)


def save_history(path: Path, history: List[Dict[str, Any]]) -> None:
    history.sort(key=lambda e: parse_date(e["date"]))
    with open(path, "w", encoding="utf-8") as f:
        f.write("[\n")
        f.write(",\n".join(json.dumps(e) for e in history))
        f.write("\n]\n")


def add_entry(history: List[Dict[str, Any]], entry: Dict[str, Any]) -> List[Dict[str, Any]]:
    history = [e for e in history if e["commit"] != entry["commit"]]
    history.append(entry)
    return history


def parse_date(value: str) -> dt.datetime:
    d = dt.datetime.fromisoformat(value.replace("Z", "+00:00"))
    if d.tzinfo is None:
        d = d.replace(tzinfo=dt.timezone.utc)
    return d


def percent(pair: List[int]) -> float:
    matched, total = pair
    return 100.0 * matched / total if total else 0.0


# ---------------------------------------------------------------- chart

WIDTH = 760
HEIGHT = 320
LEFT = 48
RIGHT = 150
TOP = 58
BOTTOM = 40


def esc(text: str) -> str:
    return text.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def month_ticks(start: dt.datetime, end: dt.datetime, max_ticks: int = 7) -> List[dt.datetime]:
    months = []
    y, m = start.year, start.month
    while True:
        m += 1
        if m > 12:
            y, m = y + 1, 1
        tick = dt.datetime(y, m, 1, tzinfo=dt.timezone.utc)
        if tick > end:
            break
        months.append(tick)
    if not months:
        return []
    step = max(1, -(-len(months) // max_ticks))
    return months[::step]


def spread_labels(ys: List[float], gap: float, low: float, high: float) -> List[float]:
    """Move label positions apart by at least `gap`, keeping order and bounds."""
    order = sorted(range(len(ys)), key=lambda i: ys[i])
    placed = [ys[i] for i in order]
    for i in range(1, len(placed)):
        placed[i] = max(placed[i], placed[i - 1] + gap)
    overflow = placed[-1] - high if placed else 0
    if overflow > 0:
        placed = [p - overflow for p in placed]
        for i in range(len(placed) - 2, -1, -1):
            placed[i] = min(placed[i], placed[i + 1] - gap)
    placed = [max(p, low) for p in placed]
    out = [0.0] * len(ys)
    for slot, i in enumerate(order):
        out[i] = placed[slot]
    return out


def render_chart(history: List[Dict[str, Any]], theme_name: str) -> str:
    theme = THEMES[theme_name]
    points = sorted(history, key=lambda e: parse_date(e["date"]))
    plot_w = WIDTH - LEFT - RIGHT
    plot_h = HEIGHT - TOP - BOTTOM
    x0, y0 = LEFT, TOP + plot_h

    dates = [parse_date(e["date"]) for e in points]
    t_min = dates[0].timestamp() if dates else 0.0
    t_max = dates[-1].timestamp() if dates else 1.0
    if t_max - t_min < 86400:
        t_min -= 86400
        t_max += 86400

    def sx(d: dt.datetime) -> float:
        return x0 + (d.timestamp() - t_min) / (t_max - t_min) * plot_w

    def sy(p: float) -> float:
        return y0 - p / 100.0 * plot_h

    font = "font-family=\"-apple-system,BlinkMacSystemFont,'Segoe UI',Helvetica,Arial,sans-serif\""
    out = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH}" height="{HEIGHT}" '
        f'viewBox="0 0 {WIDTH} {HEIGHT}" {font}>',
        f'<rect width="{WIDTH}" height="{HEIGHT}" rx="6" fill="{theme["surface"]}"/>',
        f'<text x="{LEFT}" y="24" font-size="15" font-weight="600" fill="{theme["text"]}">'
        "Matched share of GYQE01 over time</text>",
    ]

    # Legend, one row under the title.
    lx = LEFT
    for i, (_, label) in enumerate(SERIES):
        color = theme["series"][i]
        out.append(
            f'<line x1="{lx}" y1="42" x2="{lx + 16}" y2="42" stroke="{color}" '
            f'stroke-width="2" stroke-linecap="round"/>'
        )
        out.append(
            f'<text x="{lx + 22}" y="46" font-size="12" fill="{theme["muted"]}">{label}</text>'
        )
        lx += 22 + 8 * len(label) + 24

    # Grid and y labels.
    for p in (0, 25, 50, 75, 100):
        y = sy(p)
        stroke = theme["axis"] if p == 0 else theme["grid"]
        out.append(
            f'<line x1="{x0}" y1="{y:.1f}" x2="{x0 + plot_w}" y2="{y:.1f}" '
            f'stroke="{stroke}" stroke-width="1"/>'
        )
        out.append(
            f'<text x="{x0 - 8}" y="{y + 4:.1f}" font-size="11" text-anchor="end" '
            f'fill="{theme["muted"]}">{p}%</text>'
        )

    # X ticks: first of each month, thinned.
    if dates:
        for tick in month_ticks(dates[0], dates[-1]):
            x = sx(tick)
            label = tick.strftime("%b %Y")
            out.append(
                f'<line x1="{x:.1f}" y1="{y0}" x2="{x:.1f}" y2="{y0 + 4}" '
                f'stroke="{theme["axis"]}" stroke-width="1"/>'
            )
            out.append(
                f'<text x="{x:.1f}" y="{y0 + 18}" font-size="11" text-anchor="middle" '
                f'fill="{theme["muted"]}">{label}</text>'
            )

    if not points:
        out.append(
            f'<text x="{x0 + plot_w / 2}" y="{TOP + plot_h / 2}" font-size="13" '
            f'text-anchor="middle" fill="{theme["muted"]}">No history yet</text>'
        )
        out.append("</svg>")
        return "\n".join(out) + "\n"

    # Lines, drawn so the first series sits on top.
    end_ys = []
    for i in reversed(range(len(SERIES))):
        key, _ = SERIES[i]
        color = theme["series"][i]
        coords = [(sx(d), sy(percent(e[key]))) for d, e in zip(dates, points)]
        if len(coords) > 1:
            path = " ".join(f"{x:.1f},{y:.1f}" for x, y in coords)
            out.append(
                f'<polyline points="{path}" fill="none" stroke="{color}" stroke-width="2" '
                f'stroke-linejoin="round" stroke-linecap="round"/>'
            )
        x, y = coords[-1]
        out.append(
            f'<circle cx="{x:.1f}" cy="{y:.1f}" r="4" fill="{color}" '
            f'stroke="{theme["surface"]}" stroke-width="2"/>'
        )
    for key, _ in SERIES:
        end_ys.append(sy(percent(points[-1][key])))

    # Direct labels at the line ends, moved apart so they never overlap.
    label_ys = spread_labels(end_ys, 30, TOP + 6, y0 - 4)
    last = points[-1]
    for i, (key, label) in enumerate(SERIES):
        color = theme["series"][i]
        matched, total = last[key]
        ly = label_ys[i]
        lx = x0 + plot_w + 12
        out.append(
            f'<line x1="{lx - 2}" y1="{ly - 5:.1f}" x2="{lx - 2}" y2="{ly + 9:.1f}" '
            f'stroke="{color}" stroke-width="3" stroke-linecap="round"/>'
        )
        out.append(
            f'<text x="{lx + 6}" y="{ly:.1f}" font-size="12" fill="{theme["text"]}">'
            f'<tspan font-weight="600">{percent(last[key]):.1f}%</tspan> {esc(label)}</text>'
        )
        detail = f"{matched:,} / {total:,}" if key != "code" else f"{matched / 1024:,.0f} / {total / 1024:,.0f} KiB"
        out.append(
            f'<text x="{lx + 6}" y="{ly + 13:.1f}" font-size="10.5" fill="{theme["muted"]}">'
            f"{detail}</text>"
        )

    updated = dates[-1].strftime("%Y-%m-%d")
    out.append(
        f'<text x="{WIDTH - 12}" y="24" font-size="11" text-anchor="end" '
        f'fill="{theme["muted"]}">Updated {updated} ({esc(last["commit"][:8])})</text>'
    )
    out.append("</svg>")
    return "\n".join(out) + "\n"


def write_charts(history: List[Dict[str, Any]], out_dir: Path) -> None:
    out_dir.mkdir(parents=True, exist_ok=True)
    for theme, name in (("light", "progress.svg"), ("dark", "progress_dark.svg")):
        with open(out_dir / name, "w", encoding="utf-8") as f:
            f.write(render_chart(history, theme))


# ---------------------------------------------------------------- backfill


def git(*args: str, cwd: Optional[Path] = None) -> str:
    return subprocess.run(
        ["git", *args], cwd=cwd, check=True, capture_output=True, text=True
    ).stdout.strip()


def pick_commits(ref: str, since: str, per: str) -> List[Tuple[str, str]]:
    """Last first-parent commit of each day or week on `ref` since `since`."""
    log = git("log", ref, "--first-parent", f"--since={since}", "--format=%H %cI")
    chosen: Dict[str, Tuple[str, str]] = {}
    for line in reversed(log.splitlines()):  # oldest first, later ones overwrite
        sha, date = line.split()
        d = parse_date(date)
        if per == "day":
            bucket = d.strftime("%Y-%m-%d")
        else:
            iso = d.isocalendar()
            bucket = f"{iso[0]}-W{iso[1]:02d}"
        chosen[bucket] = (sha, date)
    return [chosen[k] for k in sorted(chosen)]


def backfill(args: argparse.Namespace) -> None:
    repo = Path(git("rev-parse", "--show-toplevel"))
    history = load_history(args.history)
    done = {e["commit"] for e in history}
    commits = [c for c in pick_commits(args.ref, args.since, args.per) if c[0] not in done]
    print(f"{len(commits)} commits to build", flush=True)

    work = args.worktree.resolve()
    if not work.exists():
        git("worktree", "add", "--detach", str(work), commits[0][0] if commits else "HEAD", cwd=repo)
    orig_src = repo / "orig" / args.version
    orig_dst = work / "orig" / args.version
    # Copy only what the build reads: main.dol, aaaa.dat and the extracted RELs.
    for src in [orig_src / "sys" / "main.dol", orig_src / "files" / "aaaa.dat",
                *sorted((orig_src / "files").glob("*.rel"))]:
        dst = orig_dst / src.relative_to(orig_src)
        if src.exists() and not dst.exists():
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(src, dst)
    # Commits before 2026-08-27 call debug.rel "challenge.rel".
    old_name = orig_dst / "files" / "challenge.rel"
    if (orig_dst / "files" / "debug.rel").exists() and not old_name.exists():
        shutil.copy2(orig_dst / "files" / "debug.rel", old_name)

    report = work / "build" / args.version / "report.json"
    for sha, date in commits:
        print(f"== {sha[:8]} {date}", flush=True)
        git("checkout", "-q", "--force", "--detach", sha, cwd=work)
        if report.exists():
            report.unlink()
        configure = [sys.executable, "configure.py", "--version", args.version]
        if args.compilers:
            configure += ["--compilers", str(args.compilers)]
        if args.binutils:
            configure += ["--binutils", str(args.binutils)]
        # Compile everything first, as CI does: the report target alone does
        # not depend on the compiled objects. -k 0 keeps going past files that
        # fail to compile; they count as unmatched.
        log = ""
        try:
            subprocess.run(configure, cwd=work, check=True, capture_output=True)
            for target in ("all_source", f"build/{args.version}/report.json"):
                result = subprocess.run(
                    ["ninja", "-k", "0", target], cwd=work, check=False,
                    capture_output=True, text=True, errors="replace", timeout=args.timeout,
                )
                log += result.stdout + result.stderr
        except (subprocess.CalledProcessError, subprocess.TimeoutExpired) as e:
            print(f"   failed: {e}", flush=True)
            continue
        if not report.exists():
            print("   no report; ninja said:", flush=True)
            for line in log.strip().splitlines()[-8:]:
                print(f"   | {line}", flush=True)
            continue
        with open(report, "r", encoding="utf-8") as f:
            entry = entry_from_report(json.load(f), sha, date)
        history = add_entry(history, entry)
        save_history(args.history, history)
        print(
            "   " + ", ".join(f"{k} {percent(entry[k]):.1f}%" for k, _ in SERIES), flush=True
        )


# ---------------------------------------------------------------- main


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = parser.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("append", help="add a report.json to the history")
    p.add_argument("report", type=Path)
    p.add_argument("history", type=Path)
    p.add_argument("--commit", required=True)
    p.add_argument("--date", required=True, help="ISO 8601 commit date")

    p = sub.add_parser("chart", help="draw progress.svg and progress_dark.svg")
    p.add_argument("history", type=Path)
    p.add_argument("out_dir", type=Path)

    p = sub.add_parser("backfill", help="build past commits and add them to the history")
    p.add_argument("history", type=Path)
    p.add_argument("--since", default="2025-08-01")
    p.add_argument("--ref", default="origin/main")
    p.add_argument("--per", choices=["day", "week"], default="week")
    p.add_argument("--version", default="GYQE01")
    p.add_argument("--worktree", type=Path, default=Path("build_history_wt"))
    p.add_argument("--compilers", type=Path)
    p.add_argument("--binutils", type=Path)
    p.add_argument("--timeout", type=int, default=1800)

    args = parser.parse_args()
    if args.cmd == "append":
        with open(args.report, "r", encoding="utf-8") as f:
            entry = entry_from_report(json.load(f), args.commit, args.date)
        history = add_entry(load_history(args.history), entry)
        save_history(args.history, history)
    elif args.cmd == "chart":
        write_charts(load_history(args.history), args.out_dir)
    elif args.cmd == "backfill":
        backfill(args)


if __name__ == "__main__":
    main()

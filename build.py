#!/usr/bin/env python3
"""Build the game from source and pack it into an ISO.

    python build.py --disc IMAGE    the first time, or when your disc image moves
    python build.py                 after that

IMAGE is your own copy of the game (ISO, RVZ, CISO, GCZ, WIA). Its code files
are extracted to orig/<version>/ and its assets to assets/, and its path is
remembered: the ISO takes every file the build doesn't make from that image.

The build says whether the code matches the original game. Any .c file you add
under src/main, src/game, src/menus or src/debug is built too.

Options build.py doesn't know go to configure.py, such as --map.
"""

import argparse
import hashlib
import os
import shutil
import subprocess
import sys
from pathlib import Path
from typing import List, NoReturn, Optional

ROOT = Path(__file__).resolve().parent
EXE = ".exe" if os.name == "nt" else ""
VERSIONS = ["GYQE01", "GYQJ01"]
# The versions whose assets mssbtool can extract and pack.
ISO_VERSIONS = ["GYQE01"]
# The MSSB-Editor release to download mssbtool from. None until a release has
# it: until then, give build.py a copy with --mssbtool.
MSSBTOOL_TAG: Optional[str] = None


def fail(message: str) -> NoReturn:
    sys.exit(f"build: {message}")


def run(*cmd: object) -> None:
    """Run a build step. If it fails, stop with its exit code."""
    sys.stdout.flush()
    code = subprocess.run([str(arg) for arg in cmd], stdin=subprocess.DEVNULL).returncode
    if code:
        sys.exit(code)


def sha1(path: Path) -> str:
    return hashlib.sha1(path.read_bytes()).hexdigest()


def ninja_cmd() -> List[str]:
    if shutil.which("ninja"):
        return ["ninja"]
    try:
        import ninja  # noqa: F401  (pip install ninja)
    except ImportError:
        fail("ninja not found. Install it with `pip install ninja`.")
    return [sys.executable, "-m", "ninja"]


def find_mssbtool(given: Optional[Path]) -> Path:
    """The tool that reads the disc and packs the assets, the RELs and the ISO."""
    tool = Path("build/tools") / f"mssbtool-{MSSBTOOL_TAG or 'local'}{EXE}"
    if given:
        tool.parent.mkdir(parents=True, exist_ok=True)
        if not (tool.is_file() and sha1(tool) == sha1(given)):
            shutil.copy2(given, tool)
    elif not tool.is_file():
        if MSSBTOOL_TAG is None:
            fail(
                "mssbtool is needed to read the disc and write the ISO, and no MSSB-Editor release has it yet.\n"
                "Build it from https://github.com/ProjectRio/MSSB-Editor with `cargo build --release -p mssbtool`,\n"
                "then run build.py once with --mssbtool PATH."
            )
        tool.parent.mkdir(parents=True, exist_ok=True)
        run(sys.executable, "tools/download_tool.py", "mssbtool", tool, "--tag", MSSBTOOL_TAG)
    return tool


class Game:
    """The paths of one version of the game."""

    def __init__(self, version: str) -> None:
        self.version = version
        self.config = Path("config") / version
        self.orig = Path("orig") / version
        self.out = Path("build") / version
        self.manifest = self.config / "assets.txt"
        self.assets = Path("assets" if version == "GYQE01" else f"assets_{version}")
        self.asset_hashes = self.orig / "assets.sha1"
        self.disc_path_file = self.orig / "disc_path.txt"
        self.iso = self.out / "mssb.iso"
        self.dol = self.out / "main.dol"
        self.rels = {name: self.out / name / f"{name}.rel" for name in ("menus", "game", "debug")}
        # The SHA-1 of the original of each built file.
        lines = (self.config / "build.sha1").read_text(encoding="utf-8").splitlines()
        self.sha1s = {Path(path): sha for sha, path in (line.split() for line in lines if line.strip())}

    def original_files(self, folder: Path) -> List[Path]:
        """Where an extracted disc has the original of each file in sha1s."""
        return [
            folder / ("sys" if path.suffix == ".dol" else "files") / path.name
            for path in self.sha1s
        ]

    def extract(self, disc: Path, mssbtool: Path) -> None:
        # Extracted to a temporary folder first, so that another version's disc
        # doesn't end up in orig/.
        temp = self.out / "disc"
        shutil.rmtree(temp, ignore_errors=True)
        temp.mkdir(parents=True)
        print(f"Extracting the code files of {disc} to {self.orig} ...")
        run(mssbtool, "extract", "--code-only", disc, temp)
        for path, sha in zip(self.original_files(temp), self.sha1s.values()):
            if not path.is_file() or sha1(path) != sha:
                shutil.rmtree(temp)
                fail(f"{disc} is not an unmodified copy of {self.version} ({path.name} differs).")
        shutil.copytree(temp, self.orig, dirs_exist_ok=True)
        shutil.rmtree(temp)

        print(f"Extracting its assets to {self.assets} ...")
        run(mssbtool, "assets", "extract", disc, "--manifest", self.manifest,
            "--out", self.assets, "--hashes", self.asset_hashes)
        self.disc_path_file.write_text(f"{disc}\n", encoding="utf-8")

    def disc(self) -> Path:
        """The disc image of an earlier --disc."""
        needs = "Run `python build.py --disc <image>` with your disc image."
        if not (self.disc_path_file.is_file() and self.asset_hashes.is_file() and self.assets.is_dir()):
            fail(f"the game's files aren't extracted. {needs}")
        disc = Path(self.disc_path_file.read_text(encoding="utf-8").strip())
        if not disc.exists():
            fail(f"your disc image isn't at {disc} any more. {needs}")
        return disc

    def compile(self, configure_args: List[str]) -> None:
        # A ninja file of its own, so that a plain `ninja` keeps checking the
        # build against the original.
        build_file = self.out / "build.ninja"
        ninja = ninja_cmd()
        run(sys.executable, "configure.py", "--version", self.version, "--non-matching",
            "--build-file", build_file, *configure_args)
        run(*ninja, "-f", build_file)

    def differing(self) -> List[Path]:
        return [path for path, sha in self.sha1s.items() if sha1(path) != sha]

    def write_iso(self, disc: Path, mssbtool: Path) -> None:
        packed_assets, packed = self.out / "assets", self.out / "packed"
        run(mssbtool, "assets", "pack", disc, "--manifest", self.manifest, "--assets", self.assets,
            "--hashes", self.asset_hashes, "--out", packed_assets)
        rels = [arg for name, path in self.rels.items() for arg in ("--rel", f"{name}={path.as_posix()}")]
        run(mssbtool, "pack", "--dol", self.dol, "--elf", self.out / "main.elf", *rels,
            "--records", packed_assets / "records.txt", "--out", packed)
        # Renamed when it is complete, so a failed build leaves the last ISO.
        temp = self.out / "mssb.tmp.iso"
        run(mssbtool, "build-disc", disc, temp,
            "--file", f"sys/main.dol={(packed / 'main.dol').as_posix()}",
            "--file", f"files/aaaa.dat={(packed / 'aaaa.dat').as_posix()}",
            "--patch", f"files/ZZZZ.dat={(packed_assets / 'zzzz.patch').as_posix()}",
            "--file-list", packed_assets / "disc_files.txt")
        try:
            os.replace(temp, self.iso)
        except PermissionError:
            temp.unlink()
            fail(f"can't replace {self.iso}. Close the game if it is running, then build again.")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Build the game from source and pack it into an ISO.",
        epilog="Other options go to configure.py, such as --map.",
        allow_abbrev=False,
    )
    parser.add_argument("--disc", metavar="IMAGE", type=Path,
                        help="your disc image (needed the first time, or when it moves)")
    parser.add_argument("--extract-only", action="store_true", help="extract the disc (needs --disc) and stop")
    parser.add_argument("--version", choices=VERSIONS, type=str.upper, default="GYQE01",
                        help="version to build (default: GYQE01)")
    parser.add_argument("--no-iso", action="store_true", help="build the code only")
    parser.add_argument("--check", action="store_true", help="fail if the code differs from the original game")
    parser.add_argument("--mssbtool", metavar="PATH", type=Path,
                        help="use this copy of mssbtool, now and in later builds")
    args, configure_args = parser.parse_known_args()
    if args.extract_only and not args.disc:
        parser.error("--extract-only needs --disc IMAGE")
    for name in ("disc", "mssbtool"):
        path = getattr(args, name)
        if path:
            if not path.exists():
                parser.error(f"--{name} {path}: not found")
            setattr(args, name, path.resolve())

    os.chdir(ROOT)
    game = Game(args.version)
    if (args.disc or not args.no_iso) and args.version not in ISO_VERSIONS:
        fail(f"{args.version} can only be built with --no-iso for now, from files you extracted to {game.orig}.")

    mssbtool = disc = None
    if not args.disc and not args.no_iso:
        disc = game.disc()
    if args.disc or args.mssbtool or not args.no_iso:
        mssbtool = find_mssbtool(args.mssbtool)
    if args.disc:
        assert mssbtool
        game.extract(args.disc, mssbtool)
        if args.extract_only:
            return
        disc = args.disc

    missing = [path for path in game.original_files(game.orig) if not path.is_file()]
    if missing:
        fail(f"{missing[0]} is missing. " + (
            "Run `python build.py --disc <image>` with your disc image."
            if args.version in ISO_VERSIONS
            else f"Extract the disc to {game.orig} with Dolphin, then run `python decompress.py {args.version}`."
        ))
    game.compile(configure_args)

    differing = game.differing()
    print()
    if differing:
        print("Differs from the original game: " + ", ".join(path.name for path in differing))
        if args.check:
            sys.exit(1)
    else:
        print("The code matches the original game.")

    if not args.no_iso:
        assert disc and mssbtool
        game.write_iso(disc, mssbtool)
        print(f"\nBuilt {ROOT / game.iso}")


if __name__ == "__main__":
    main()

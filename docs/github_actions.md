# GitHub Actions

`.github/workflows/build.yml` builds `GYQE01` on every push and every pull
request, forks included.

- **Build container:** `ghcr.io/projectrio/mssb-dtk-build:main`, built by a
  private `ProjectRio/mssb-dtk-build` repository made from
  `encounter/dtk-template-build` ([how to set one up](https://github.com/encounter/dtk-template/blob/main/docs/github_actions.md)).
  Its `orig/GYQE01` needs `sys/main.dol` and `files/aaaa.dat`; the workflow runs
  `decompress.py` to extract the RELs. The package must give this repository
  Read access under "Manage Actions access". If the pull still fails with
  `403 Forbidden`, add a classic personal access token with only the
  `read:packages` scope as the Actions secret `GHCR_TOKEN`; the workflow uses
  it in place of the job token when it is set.
- **Other versions:** the `versions` job splits and rebuilds `GYQJ01`,
  `GYQP01`, `US_DEMO` and `JP_DEMO`, and runs each one's sha1 check. The build
  container has the files of all four. The job skips a version, with a notice,
  if the container is missing its `orig/<VERSION>/sys/main.dol` or
  `orig/<VERSION>/files/aaaa.dat`. To add one, a maintainer commits those two
  files to the private build repository.
- **Compile check on every pull request:** `compile.yml` runs on every PR,
  forks included, with no secrets and no game files.
  `tools/compile_check.py` writes a stand-in `config.json` listing every
  object in `objects.py`, so `configure.py` emits the normal compile rules
  without splitting the DOL, then compiles every C/C++ source with the public
  compilers. Headers the split extracts from the game (`extract:` in
  `config.yml`) become one-byte placeholders, and assembly sources are
  skipped. It checks that the code compiles, not that it matches. Run it
  locally in a clean checkout: `python tools/compile_check.py`.
- **No regressions:** on a pull request, `build.yml` builds the pull request
  (the merge commit GitHub makes), then the base branch, and runs the base
  branch's `tools/report_compare.py`. It fails if any function's score went
  down, a function disappeared, or the share of linked code or matching data
  dropped, and writes the changed functions to the job
  summary. Improvements, renames and new functions pass, and so does a function
  absorbed by the one before it (its address now falls inside that function). The ruleset for `main` requires the
  `build (GYQE01)` and `compile` checks to pass before merging. Repository
  admins can bypass it.
- **Fork pull requests** get the full build too, as in other dtk projects
  (tww, melee, bfbb). A fork's code (`configure.py`, `tools/`, scripts) runs in
  the container next to the game files, so the repository requires a
  maintainer to approve workflow runs for outside contributors (Settings >
  Actions > General > "Require approval for all external contributors").
  Before approving, read what the pull request changes outside `src/`,
  `include/` and `config/`: `gh pr diff <n> --name-only`. Fork runs get no
  secrets, so the container pull relies on the package's "Manage Actions
  access" Read grant for this repository; `GHCR_TOKEN` is not available to
  them.
- **Progress badges and chart:** on pushes to `main`, the `badges` job waits for
  the `build` and `versions` jobs. `tools/progress_badges.py` turns the USA
  `report.json` into shields.io endpoint files and writes one badge for each
  version (`--version`): the share of its code linked from source. A version
  with no report keeps its last badge.
  `tools/progress_history.py` adds the USA report to `history.json` and redraws
  `progress.svg` and `progress_dark.svg`. All of these are force-pushed to the
  `badges` branch, which holds one commit; `history.json` is read back from it
  on the next run. The first run starts from `tools/progress_history_seed.json`,
  which was made with `python tools/progress_history.py backfill`. The README's
  badges and the chart in docs/progress.md read from the `badges` branch.

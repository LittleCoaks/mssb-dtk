# GitHub Actions

## This repository

`.github/workflows/build.yml` builds `GYQE01` on every push and every pull
request, forks included.

- **Build container:** `ghcr.io/projectrio/mssb-dtk-build:main`, built by a
  private `ProjectRio/mssb-dtk-build` repository made from
  `encounter/dtk-template-build` (see [Build Repository](#build-repository)).
  Its `orig/GYQE01` needs `sys/main.dol` and `files/aaaa.dat`; the workflow runs
  `decompress.py` to extract the RELs. The package must give this repository
  Read access under "Manage Actions access". If the pull still fails with
  `403 Forbidden`, add a classic personal access token with only the
  `read:packages` scope as the Actions secret `GHCR_TOKEN`; the workflow uses
  it in place of the job token when it is set.
- **Other versions:** the `versions` job splits and rebuilds `GYQJ01`,
  `GYQP01`, `US_DEMO` and `JP_DEMO`, and runs each one's sha1 check. It skips a
  version, with a notice, until the build container has its
  `orig/<VERSION>/sys/main.dol` and `orig/<VERSION>/files/aaaa.dat`. To add
  one, a maintainer commits those two files to the private build repository.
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
  badges and the chart in docs/progress.md read from the `badges` branch. decomp.dev and the
  `PROGRESS_API_KEY` upload described below are not used.

The rest of this page is the upstream template's general setup guide.

This repository includes [.github.example/workflows/build.yml](/.github.example/workflows/build.yml) as an example CI workflow. To use it for your project, follow the setup instructions below.

- [Build Repository](#build-repository)
- [Progress](#progress)
- [Workflow](#workflow)

## Build Repository

This repository will be used to build and store the CI build container.

> [!CAUTION]
> This repository should be **private** to avoid exposing the game's assets.

1. [Create a **private** repository from `encounter/dtk-template-build`](https://github.com/new?template_name=dtk-template-build&template_owner=encounter). A common name is your project's repository name with `-build` appended. For example, `tww-build`.

2. Once the repository is created, add your game's assets to the `orig/GAMEID` directory. (Replace `GAMEID` with your game's ID, matching the `orig` layout in your main repository.)  
    **Only include game files necessary for the build**, such as `sys/main.dol` and any `.rel` or `.sel` files.

3. Once the build container action completes, visit the package settings:  
    ![GitHub repository packages](images/github_build_repo_packages.png)  
    ![GitHub package settings](images/github_package_settings.png)

4. Under "Manage Actions access", add your project's main repository with the "Read" role:  
    ![GitHub package Actions access](images/github_package_settings_access.png)

## Progress

1. In the [GC/Wii Decompilation Discord](https://discord.gg/hKx3FJJgrV), visit `#frogress` and request an API key for your project.  
    Please provide the following:
    - Project name
    - Repository URL
    - Game ID(s)
    - Whether the game has RELs

2. On GitHub, visit your repo's `/settings/secrets/actions/new` and add a new secret with the name `PROGRESS_API_KEY`:  
    ![GitHub Actions secrets](images/github_actions_secrets.png)

## Workflow

1. Rename `.github.example` to `.github`.

2. In `build.yml`, update the `container:` to point to the new [build image](#build-repository).

3. In `build.yml`, replace `GAMEID` with your game's ID. (Or list of IDs, for multi-version support.)

4. In `build.yml`, update `PROGRESS_SLUG` to match the project name on [frogress](#progress).

5. Commit and push the changes to your repository.

If everything is set up correctly, the workflow will build all versions on every push or pull request, and upload progress on pushes the `main` branch.

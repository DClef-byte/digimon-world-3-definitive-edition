# Releases

**One Linux x86_64 AppImage**, **one Windows x86_64 zip**, **one PortMaster zip (`dw3.zip`, armhf and aarch64)** and
**one Android arm64 APK** for players
(each the launcher/menu, the game and the mods' manifests; the player supplies the disc and never compiles anything),
all built on CI's `ubuntu-24.04` runner (the AppImage against glibc 2.39, the Windows programs cross-compiled with
llvm-mingw and linked statically, `dw3.zip` cross-compiled in Debian 10 Docker images via
`.ci-cd/portmaster/Dockerfile.armhf` and `Dockerfile.aarch64`, the APK in `.ci-cd/android/`'s image), for a pushed tag `vX.Y.Z` or a manual run given a tag, and **published** as a
GitHub Release. (With the repository variable `RELEASE_DRAFT` = `true` it is a draft.) No release file ever holds game
data: `.ci-cd/common/check_release_contents.py` holds every package to the list of files a release has (programs, the
mods' `mod.json`, licences, READMEs), before it is kept and again before it is published. The Windows build is tested
on Linux under Wine by CI and on Windows 11 by hand, from a draft pre-release's files.

[`.ci-cd/portmaster/PUBLISHING.md`](../.ci-cd/portmaster/PUBLISHING.md) documents the PortMaster catalogue details; when the secret
`PORTMASTER_REPO_TOKEN` is set, `release.yml` also updates `ports/dw3/` in `al4xdev/PortMaster-MV-New` and dispatches
its `release.yaml` workflow automatically.

## What the repository needs

- **psxstack** (`.gitmodules`: `al4xdev/dw3-psxstack`): the pinned commit pushed there. Public, nothing else; private, a
  repository secret `PSXSTACK_TOKEN` holding a token that can read it (a fine-grained token, Contents: read on that
  repository), which every checkout then uses.
- **Optional secrets and variables:**
  - `GAMEDATA_DEPLOY_KEY`: read-only deploy key of `<owner>/dw2003-gamedata` for the Release replay test and the disc smoke tests.
  - `PORTMASTER_REPO_TOKEN`: PAT with `Contents: write` + `Actions: write` on `al4xdev/PortMaster-MV-New` so tagged
    releases (or `workflow_dispatch` with `sync_portmaster=true`) automatically update `ports/dw3/` there and trigger
    its release workflow.
  - `ANDROID_KEYSTORE_B64` (the release keystore in base64), `ANDROID_KEYSTORE_PASSWORD`, `ANDROID_KEY_ALIAS`,
    `ANDROID_KEY_PASSWORD`: the APK's release key. Without it the APK is signed with a throwaway debug key, which does
    not install over a release-signed one.
  - Repository variables `RELEASE_RUN_CI` = `true` and `RELEASE_DRAFT` = `true`.

## Making a release

1. Merge what goes into it to `main`; CI is green there.
2. Tag the commit and push the tag (the maintainer only):
   ```sh
   git tag -a v0.1.0 -m "dw2003recomp 0.1.0" && git push origin v0.1.0
   ```
   The pattern is `v[0-9]+.[0-9]+.[0-9]+*` (`v0.1.0`, `v0.2.0-rc1`); the decomp's milestone tags such as
   `v0.1-matching-closed` do not match it and start nothing.
3. `.github/workflows/release.yml` runs (`gh run watch`): with `RELEASE_RUN_CI` the whole of `ci.yml` first, then the
   package jobs side by side: `appimage` (with the disc the game's Release build through the port's replay test; the AppImage
   build, its smoke test and the contents check) and `windows` (the Windows package cross-built and tested unzipped
   under Wine, "The Windows package" below), `portmaster` (`dw3.zip`) and `android` (the APK), then a release named `Digimon World 3: Definitive Edition v0.1.0` with
   `dw2003-0.1.0-x86_64.AppImage`, `dw2003-0.1.0-x86_64.debug` (the game's debug info, for crash reports; below),
   `dw2003-0.1.0-windows-x86_64.zip`, `dw2003-0.1.0-windows-x86_64-symbols.zip` (the PDBs), `SHA256SUMS`,
   `SHA256SUMS-windows`, `dw3.zip`, the APK and notes generated from the merged pull requests: published, a pre-release when the tag has a
   suffix (`v0.2.0-rc1`), a draft with `RELEASE_DRAFT`.
4. Or by hand, for a tag that does not exist yet: Actions > Release > Run workflow with `tag` (`gh workflow run
   release.yml --ref main -f tag=v0.1.0`; `-f draft=true` for a draft): the tag is created on the run's commit.

A failed run publishes nothing. To retry after a fix, rerun the workflow (a rerun for a tag whose release exists
replaces its files and keeps any other), or delete the tag (`git push --delete
origin v0.1.0; git tag -d v0.1.0`), tag the fixed commit and push again.

## Release candidates

Three stages: **`main`** is development (everything lands there, CI green); a **release candidate** `vX.Y.Z-rcN` is
the test build, a pre-release for testers; **`vX.Y.Z`** is the release players get, the repository's Latest. The
launcher's update check reads `releases/latest` (`launcher/update.h`), which never returns a pre-release or a draft, so
nobody is moved onto a candidate.

- **One candidate on the releases page.** Once `rcN` is published, the releases of the version's older candidates are
  deleted (`gh release delete vX.Y.Z-rcM --yes`, without `--cleanup-tag`): their tags, notes files and banners stay.
- **Cumulative notes.** `docs/releases/vX.Y.Z-rcN.md` starts as a copy of the previous candidate's file: everything it
  says stays, the version, file names and compare link move to `rcN`, and what is new is added and marked "new in
  rcN" (the intro, "What I need from you", a section at the top of "What's new", "Thanks"). The banner
  `docs/images/definitive/rc-X.Y.Z-rcN-warning.svg` is the previous one with the version changed. The notes link the
  banner from `main`, so the notes commit is pushed before the tag. The release's text is that file (`gh release edit
  vX.Y.Z-rcN --notes-file docs/releases/vX.Y.Z-rcN.md`).
- **The final's notes** (`docs/releases/vX.Y.Z.md`) are the maintainer's reviewed rewrite of the last candidate's.
- **Issues fixed in a candidate** are closed with a comment that names the candidate carrying the fix, with a
  before/after picture when the fix is visible.

## Hotfixes

From 0.9.5 the 0.9.x line is the final stretch of fixes (README "Release cadence"): balance, bugs and translations,
no structural change (no new system, nothing that breaks a save). Such a fix is the next **patch number**, tagged
straight from `main` as the Latest, without a candidate: `vX.Y.(Z+1)`, its notes a short `docs/releases/vX.Y.Z.md`
(what changed and why, a few lines; no rollup). A larger or riskier change (the sound engine, a new AI, a format) still
goes through `vX.Y.Z-rc1` first.

The version always has three numbers: the launcher's update check (`launcher/update.c` `parse_semver`) reads
`X.Y.Z` and takes anything after it ("0.9.5.1") for a build of its own, which is never offered an update, and the
Android `versionCode` is `MAJOR*10000 + MINOR*100 + PATCH` (`android/app/build.gradle`), so a fourth number would not
install over the third.

## The port stack in a release

The port's runtime comes from the `psxstack` submodule at its pin (`.gitmodules`); the launcher is `launcher/`. release.yml's checkouts
fetch it (`submodules: recursive`, with `PSXSTACK_TOKEN` when it is set); `release_local.sh` fetches it on the host.
The release's tag is the input in one place, `DW3_VERSION` (release.yml, `release_local.sh`); `package_appimage.sh` and
`package_windows.sh` export it as `PSXSTACK_VERSION`, which psxstack's `cmake/version.cmake` stamps into both programs
(over `git describe` of this repository: `-DPSXSTACK_VERSION_ROOT`). A new runtime reaches a release by bumping the pin.

## A local release

release.yml takes about half an hour; `.ci-cd/common/release_local.sh` makes the same draft in about 6 minutes (cold) on
the maintainer's machine:

```sh
.ci-cd/common/release_local.sh v0.2.0                 # origin/main; --commit REF for another pushed commit
.ci-cd/common/release_local.sh v0.2.0 --build-only    # the packages only: no tag, no release
```

It builds in a Docker `ubuntu:24.04` container (the runner's base, so the same glibc floor; with `wine64` for the
Windows package's test) with the appimage and windows jobs' own steps: the tools, the disc, the game's Release build
through the port's replay test, `package_appimage.sh --test`, `package_windows.sh --test`. Then it pushes the tag,
cancels the release.yml run the tag starts and creates the same draft with the local files. It does **not** run the
whole CI: check that `main`'s CI is green for that commit first. Needs `docker`, `gh` and the disc (`iso/dw2003.bin`
or `DW3_DISC_BIN`); the container's tools stay in `build/release-local/`. Step 4 above (test, then Publish) is
unchanged.

## Trying a branch's packages

```sh
gh workflow run release.yml --ref <branch>     # the AppImage + the Windows zip; no release (no tag given)
gh run download <run-id> -n dw2003-appimage     # the AppImage, the .debug file and SHA256SUMS (kept 30 days)
gh run download <run-id> -n dw2003-windows      # the Windows zip, its symbols zip and SHA256SUMS-windows
```

Locally (Linux x86_64):

```sh
sudo apt-get install $(scripts/setup.sh --sdl3-desktop-apt)   # Ubuntu; once (Fedora: the same libraries' -devel)
scripts/setup.sh venv sdl3-desktop appimage
.ci-cd/linux/package_appimage.sh --test             # build/release/dw2003-<version>-x86_64.AppImage + SHA256SUMS
```

`--test` runs the smoke test (below) with `iso/dw2003.cue` when it exists. `--version V` names the file; the default is the tag being built, else
`git describe` over the release tags, else `dev-<commit>`.

## What the AppImage holds

```
AppRun                                   the launcher, for a double-click and RecompLauncher alike (--play: PLAY at once)
recomplauncher.json                      how RecompLauncher sets the game up (at the AppImage root)
usr/bin/dw2003-launcher                  the launcher (launcher/, SDL3)
usr/bin/dw2003-updater                   the program that replaces the AppImage when the launcher updates itself (launcher/updater.c)
usr/bin/dw2003                           the game (the SDL build), found by the launcher beside itself
usr/bin/mods/<id>/mod.json               the mods' manifests (port/mods/), listed by the launcher
dw2003recomp.desktop, dw2003recomp.svg   .ci-cd/linux/appimage/ (the icon is our own drawing)
LICENSES/                                ours, SDL3, the launcher's font, stb_truetype, miniz, cJSON, the AppImage runtime (README.txt)
```

Both programs are stripped, link SDL3 statically (`tools/sdl3-desktop`: X11, Wayland, PipeWire, PulseAudio and ALSA
compiled in, each opened with `dlopen` at run time), and need only the C library (`libc`, `libm`, the loader). `package_appimage.sh` fails when
`ldd` shows anything else. The runtime is AppImage's static type-2 runtime: no `libfuse2` is needed (it mounts with
`fusermount`/`fusermount3`; without FUSE, `--appimage-extract-and-run` or `APPIMAGE_EXTRACT_AND_RUN=1` works).

Settings live in the per-user directory `~/.local/share/dw2003/` (`docs/LAUNCHER.md`: the one rule; the AppImage is
read-only, so a `portable.txt` cannot be placed beside its launcher). Known limit: the game runs from the AppImage's
mount, so ending the launcher's process while the game runs (its window is closed then; it waits for the game) can
end the mount under the game.

## The Windows package

```sh
scripts/setup.sh venv llvm-mingw sdl3-windows
.ci-cd/windows/package_windows.sh --test              # build/release/dw2003-<version>-windows-x86_64.zip, -symbols.zip, SHA256SUMS-windows
```

`package_windows.sh` cross-builds the game (the SDL build) and the launcher in Release through
`.ci-cd/windows/build_windows.sh` (llvm-mingw's clang and lld, everything static, a PDB beside each executable), checks
both executables (GUI subsystem, the application manifest, no DLL of the toolchain's or SDL's imported: only Windows'
own), and zips one folder:

```
dw2003-<version>-windows-x86_64/
  dw2003-launcher.exe        the launcher (run this)
  dw2003-updater.exe         replaces the files when the launcher updates itself (launcher/updater.c; the launcher runs a copy of it)
  dw2003.exe                 the game, found by the launcher beside itself
  recomplauncher.json        how RecompLauncher sets the game up
  mods/<id>/mod.json         the mods' manifests (port/mods/)
  README.txt                 .ci-cd/windows/package/README.txt: the disc, SmartScreen, where settings and crash reports live
  LICENSES/                  ours, SDL3, the launcher's font, stb_truetype, miniz, cJSON, LLVM's runtime, the mingw-w64 runtime, winpthreads
                             (.ci-cd/windows/package/LICENSES/README.txt)
dw2003-<version>-windows-x86_64-symbols/
  dw2003.pdb, dw2003-launcher.pdb   the symbols of crash reports and minidumps (not needed to play)
```

`--test` unzips both and, under Wine (`wine` on PATH, the prefix in `build/wine-prefix/`): the launcher's self-test
from the unzipped folder with `DW3_SELFTEST_GAME=beside` (the bundled game and mods found by its own lookup; with
`iso/dw2003.cue` the game runs 300 frames from PLAY), then a forced crash of the bundled game
(`tests/port/crash.py --wine`) whose report must symbolize with the symbols zip's PDB. Settings, memory cards, logs
and crash reports go to `%APPDATA%\dw2003\` (`C:\Users\<name>\AppData\Roaming\dw2003\`), or beside the launcher with
a `portable.txt` there (`docs/LAUNCHER.md`). The programs are not signed: SmartScreen warns the first time.

## Crash reports from a release

A player's crash report (`docs/LAUNCHER.md` "Crash report": the launcher's Copy text, pasted into an issue) names its
build on the `build:` line and its code addresses as `exe+0x...`. The release's `.debug` file is the game's debug info
(`objcopy --only-keep-debug` of the Release build, which keeps `-g`; the AppImage's game is stripped):

```sh
gh release download v0.2.2 -p '*.debug'
scripts/symbolize.py report.txt --binary dw2003-0.2.2-x86_64.debug   # each pc/stack line with its function and line
```

A Windows report (its `platform:` line) resolves through the symbols zip's PDB, and its `crash-<date>.dmp` opens in
WinDbg or Visual Studio with the same PDB (`docs/PORT.md` "Crash report"):

```sh
gh release download v0.2.2 -p '*-windows-x86_64.zip' -p '*-symbols.zip' && unzip -q '*.zip'
scripts/symbolize.py report.txt --binary dw2003-0.2.2-windows-x86_64/dw2003.exe --pdb dw2003-0.2.2-windows-x86_64-symbols/dw2003.pdb
```

## The AppImage's smoke test

`.ci-cd/linux/package_appimage.sh --test` runs the AppImage itself (extract-and-run, SDL's offscreen video and dummy
audio) with `--self-test` and `DW3_SELFTEST_GAME=beside`: the launcher's whole self-test, then the game **the launcher
finds by its own lookup beside its executable** (it must be `usr/bin/dw2003` inside the AppImage) with at least one
mod manifest beside it; with `DW3_SELFTEST_DISC` (the disc) the bundled game runs 300 frames from the launcher's command
and must end normally with the disc checked. release.yml has the disc only with `GAMEDATA_DEPLOY_KEY`.

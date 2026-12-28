# Updating CrossRetro from its upstreams

What to do when CrossPlay, CrossPoint, the SDK or anything else CrossRetro is
built from releases something, and what this fork keeps, drops and changes
when it does. Read it before any merge.

The mechanics (branches, `scripts_local/sync.sh`, the submodule, the vendored
emulator cores) are in [docs/crossretro/upstreams.md](docs/crossretro/upstreams.md).
This file is the policy: **what must survive a merge**.

## Where the code comes from

| Upstream | How it arrives | Merge it? |
| --- | --- | --- |
| [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader) | remote `crosspoint`, branch `develop` | Yes, merged straight into `crossretro/main` (since 2026-12-19) |
| [CrossPlay](https://github.com/ma-r-s/crossplay) (ma-r-s) | remote `upstream`, branch `xteink` | Picked, not merged (since 2026-12-19): read each release, cherry-pick what we want |
| [freeink-sdk](https://github.com/Free-Ink/freeink-sdk) | submodule; our fork `hakarune/freeink-sdk`, branch `gb/main`. Its upstream is `Free-Ink/freeink-sdk` `main`, the one CrossPoint pins. CrossPlay's fork `ma-r-s/freeink-sdk` is picked from the same way CrossPlay is | Yes, `Free-Ink` `main` into `gb/main` |
| [Peanut-GB](https://github.com/deltabeard/Peanut-GB), [Walnut-CGB](https://github.com/Mr-PauI) | single headers copied into `lib/PeanutGB`, `lib/WalnutCGB`, unmodified | Copy the new header in |
| [Ink-boy](https://github.com/hellominecraft913-dev/Ink-boy) | `reference/inkboy`, gitignored | Never. Read and rewrite |
| [CrossNext](https://github.com/manuelx900/CrossNext) | ported by hand: Flashcards, Reading Quest, 2048, Othello, The Intercept, the Home styles, Study's long-card paging | Never merged. Port a fix by hand, credit it in THIRD-PARTY-NOTICES.md |

## Why CrossPlay is picked from, not merged

Until 2026-12-19 CrossPoint reached us only through CrossPlay, and CrossPlay
was merged whole. That stopped working for three reasons: CrossRetro has
changed or removed so much of CrossPlay (the counts below) that a whole merge
is mostly conflicts and re-removals; CrossPlay takes CrossPoint `develop` in
large batches weeks apart, so CrossPoint's fixes waited on it; and much of what
CrossPlay now ships (its board servers, Instapaper, xkcd, its site and release
tooling) is Rule 1 or Rule 3 material we drop anyway.

CrossPlay still matters. About half the tree came from it and is unchanged
(the Shelf, the Toybox UI, Link, most of the games and apps), and 89 core files
match CrossPlay's version rather than CrossPoint's. So its fixes to that code
apply to us directly. The working rule:

1. **CrossPoint `develop`**: merge it into `crossretro/main` directly.
2. **CrossPlay**: for each new release, `git log HEAD..upstream/xteink` and
   sort every commit into *take* (fixes to code we ship, new apps we want),
   *skip* (Rule 1 and Rule 3 paths, release notes, version bumps) or
   *already have* (CrossPoint backports, which arrive through step 1). Take
   with `git cherry-pick -x`, so the commit names its CrossPlay original.
3. **CrossPlay's CrossPoint merges** are a guide, not a source. When a
   CrossPoint merge conflicts in CrossPlay's code (the Shelf, `apps_local/ui`,
   the reader hooks), look at how CrossPlay resolved the same commits in its
   own merge before deciding.
4. Record every look in the merge log below, including "looked, took nothing".

## How much of the tree is whose

Counted on 2026-12-13 against the newest commits each upstream shares with
`crossretro/main` (CrossPoint `b6b7a6c1`, CrossPlay `c3ea2419`), working tree
included, line endings ignored. CrossRetro's own share has grown since (the
Bible, Shogi, Mancala, Artillery, Ballerburg, the kids games, the X4 edition); recount before
quoting it:

| Origin | Files | Lines |
| --- | ---: | ---: |
| CrossPoint, untouched | 855 (30%) | 272k (31%) |
| CrossPoint, changed by CrossPlay only | 133 (5%) | 58k (7%) |
| CrossPoint, changed by CrossRetro | 88 (3%) | 31k (4%) |
| CrossPlay, untouched | 1,328 (47%) | 356k (41%) |
| CrossPlay, changed by CrossRetro | 104 (4%) | 73k (8%) |
| **CrossRetro's own** | 336 (12%) | 77k (9%) |
| *Removed from CrossPlay by CrossRetro* | *162* | |

So about 77% of the tree is taken from upstream as it is, and updates should
keep flowing into it. The 192 changed files and 162 removals are the ones a
merge can break, and this file lists them by group.

**The rename.** This fork was called CrossBoy until 2026-12-13. Every
`CrossBoy`/`crossboy` in the tree became `CrossRetro`/`crossretro`, including
the branch (`crossretro/main`), the `[crossretro]` version section, the
website (`hakarune.github.io/CrossRetro`) and Reading Quest's art file on the
card (`crossretro-art.bin`). Commit messages before that date still say
CrossBoy; nothing else should. Upstream never used the name, so merges are
unaffected.

**The titles.** Nineteen games and apps were renamed on 2026-12-21 away from
trademarks (Battleship is FLEET HUNT, Wordle is FIVE LETTERS, and so on; the
table is in [changes.md](docs/crossretro/changes.md)). Only the text on screen
changed: folders, classes and save paths are upstream's. When a merge conflicts
on a title, keep ours; when upstream adds an app named after a product, give it
a name of its own, and look that name up at
[tmsearch.uspto.gov](https://tmsearch.uspto.gov) first.

## Merge log

| Date | Merged | What happened |
| --- | --- | --- |
| 2026-12-13 | CrossPlay `xteink` at 1.16.3 (`ca367cb8`, 10 commits) | Train Tracks, Pomodoro, Sign and the EEGO A4 board accepted (no network code). 13 conflicts: xkcd `git rm`'d (Rule 1), `site/` theirs (Rule 3), Shelf rows, icons and docs kept both sides, `main.cpp` took the wolfSSL-in-PSRAM fix without the device report include. |
| checked 2026-12-18 | CrossPlay `xteink` | Nothing new: `upstream/xteink` is still `ca367cb8`, the commit merged on 2026-12-13. |
| 2026-12-19 | Policy change | CrossPoint `develop` is merged directly from now on and CrossPlay is picked from; see "Why CrossPlay is picked from, not merged". |
| 2026-12-19 | CrossPlay `xteink` at 1.16.5 (`4e5e93b5`, 8 commits), picked | Took: Sketchpad (`cc45ebf3`, X4 Pro only: it draws by touch), Wikipedia CLEAR (`5bef3ef8`, without its xkcd half). Already have through CrossPoint: the EEGO VCOM work in 1.16.4 (`9b083e85`). Skipped: board row-level security (`93a7f2cb`, `server/board`), Instapaper (`75e64d29`, Rule 1), release-notes tooling and notes. |
| 2026-12-19 | CrossPoint `develop` (120 commits past what CrossPlay had taken) and its SDK, `Free-Ink/freeink-sdk` `main` (197 commits past ours) | See the commit for conflicts and how each was resolved. |
| 2026-12-28 | CrossPlay `xteink` at 1.16.8 (`806b55b8`, 7 commits since 1.16.5), took nothing | Instapaper (`e9b29881`, `288e69e1`) and xkcd (`806b55b8`) are Rule 1; the rest of `806b55b8` is a display driver fix for the EEGO A4 only; the others are version bumps and notes. |
| 2026-12-28 | CrossPoint `develop` at `82bb8a3c` (36 commits) and the SDK at the commit it pins (`4aee76c9`) | Took everything except the Dessen runtime (`a7821a29`): merged up to the commit before it, recorded that one with `git merge -s ours`, merged the rest. See "CrossPoint features left out". |

### CrossPoint features left out

- **Dessen, CrossPoint's runtime for custom home launchers** (`a7821a29`,
  2026-12-25). `Free-Ink/dessen` has no licence, so a GPL-3.0-or-later firmware
  cannot ship it, and it needs about 30 KB of flash. Git counts the commit as
  merged, so it does not come back by itself, but later commits that touch its
  files will conflict: `git rm` those files (`dessen`,
  `src/activities/plugins/Dessen*`, `src/activities/plugins/CrosspointServices.*`,
  `src/util/HomeApps.*`), and keep our side where shared code calls them. If
  the project gains a licence, `git cherry-pick a7821a29` brings it in.

Recount any time:

```bash
git rev-list --count HEAD..upstream/xteink         # CrossPlay commits not taken
git rev-list --count HEAD..crosspoint/develop      # CrossPoint commits not taken
git diff --stat $(git merge-base HEAD upstream/xteink)   # everything we changed vs CrossPlay
```

## Rule 1: removed on purpose. Keep them removed

Listed exactly in `host-tests/forkguard/removed.txt`; the `forkguard` suite
fails if any of them comes back. When a merge reports a **modify/delete
conflict** on one of these, resolve it with `git rm <path>`, never by taking
upstream's side.

| What | Why it went | If upstream changes it |
| --- | --- | --- |
| Hacker News app (`src/apps_local/hackernews/`, its tests and docs) | RSS covers it. Its article reader and saved shelf were **kept**, renamed to `src/apps_local/article/` (namespaces `hn`, `hnui` unchanged), because RSS uses them | `git rm` the app. If upstream fixes `HackerNews{Core,Library,Saved,Screens}`, port the fix by hand into `src/apps_local/article/Article*` |
| xkcd app, its pack tools and the emulator's xkcd card data | Not wanted; a web comic can be followed in RSS, whose PICTURES button shows the strip | `git rm` |
| Wallpapers app, its phone upload page (`WallpaperPage.html`, `wallconvert.js`), its pack tools | Sleep-screen pictures come from SD plugins and the image viewer's "set as sleep cover"; the web server's wallpaper routes were removed with it | `git rm`. If upstream adds wallpaper routes to `CrossPointWebServer`, leave them out |
| Instapaper app | A third-party service; SEND A LINK (RSS > Saved) replaces it | `git rm` |
| Live app | Talked to the upstream author's servers | `git rm` |
| Device reports (`src/network/DeviceReport*`) and every caller | Sent a report home to the upstream author | `git rm`. Also see Rule 2: the callers live in shared files |
| `server/read-bridge`, `server/fridge-bridge` | The servers behind Instapaper and the fridge feature, run by the upstream author | `git rm` |
| `site/wikipedia/` (the hosted Wikipedia installer) | Downloaded packs from the upstream author's server. Replaced by `pages/wikipedia/` (Kiwix ZIM, built at home) | `git rm` |
| Trivia's report sync | Sent reports to the upstream author's site | keep our `TriviaActivity.cpp` (Rule 2) |

## Rule 2: changed on purpose. Keep our side

These files exist upstream and carry CrossRetro edits. In a conflict, start from
**ours** and take upstream's unrelated fixes by hand. After the merge, check
the line in the right-hand column.

### Privacy: no upstream servers, nothing reports home

| File | Our change | Check after a merge |
| --- | --- | --- |
| `src/network/ReleaseSources.h` | update check asks `hakarune/CrossRetro` releases only | forkguard checks it. If this reverts, "check for update" offers a stock CrossPlay build that **overwrites the firmware** |
| `src/network/HttpDownloader.cpp`, `src/main.cpp`, `OtaUpdateActivity.cpp`, `SdFirmwareUpdateActivity.cpp` | device-report calls removed; user agent `CrossRetro-ESP32-` | `grep -rn DeviceReport src` finds nothing |
| `src/CrossPointSettings.h`, `src/SettingsList.{h,cpp}`, `SettingsActivity.cpp` | the `deviceReport` setting removed | the build fails if a caller came back, which is the point |
| `lib/KOReaderSync/KOReaderCredentialStore.cpp`, `KOReaderSettingsActivity.cpp`, `english.yaml` (`STR_SET_CREDENTIALS_FIRST`) | no default sync server; empty means off | `getBaseUrl()` returns "" with no URL set |
| `src/apps_local/study/StudySync.{h,cpp}`, `StudyActivity.cpp`, `StudyScreens.cpp` | sync only to the owner's bridge in `/study/bridge.txt` | no host in `StudySync.cpp` |
| `src/apps_local/trivia/TriviaActivity.{h,cpp}` + new `TriviaBuild.*` | no report sync; packs from your file, `/trivia/source.txt`, or Open Trivia DB | no `ma-r-s` in the file (forkguard) |
| `src/apps_local/rss/*` + new `src/apps_local/ReaderService.*` | articles read on the device; outside reader service opt-in only | `reader_service::prefix()` is "" with no file |
| `src/apps_local/bridge/BridgeHttp.cpp` | report header and author hosts removed | forkguard |
| `src/network/html/shared/Footer.html.inc` | the device web UI says CrossRetro, links to our site | forkguard |
| `src/util/DeviceHostname.h` | comment about the removed device report dropped | |
| `src/apps_local/wikipedia/WikipediaActivity.cpp`, `WikipediaScreens.cpp` + new `src/apps_local/SiteUrls.h` | QR codes and text point at `hakarune.github.io/CrossRetro` | forkguard checks `SiteUrls.h` |

### Features changed

| File | Our change |
| --- | --- |
| `src/apps_local/rss/*`, `src/apps_local/article/ArticleScreens.{h,cpp}` | RSS: pictures (PICTURES button), SEND A LINK, Saved-tab button; reader's `swapLabel` |
| `src/activities/util/BmpViewerActivity.{h,cpp}` | `returnOnBack`, so RSS can open its pictures and get Back |
| `platformio.ini` `[ble_page_turner]` | NimBLE **peripheral role on** (the two `..._DISABLED` flags removed) for SEND A LINK. A merge that restores them compiles SEND A LINK to "no Bluetooth" silently: check `src/apps_local/sendlink/BleLinkReceiver.cpp.o` has NimBLE symbols |
| `src/apps_local/Shelf.cpp`, `src/apps_local/ui/ToyboxIcons.h`, `tools_local/toybox/icons.txt` | our apps added, the removed ones taken out. Upstream adds rows here for every new app; keep both, minus the removed apps |
| `src/util/TapZones.h`, `src/CrossPointSettings.cpp` (the tap-zone migration) | taps turn pages by default: left column back, center menu, the rest forward. CrossPoint's default leaves every cell but the center empty. `test/tap_zones` checks ours |
| `src/SettingsList.cpp` | our rows in `SETTINGS_TABLE` (Developer Mode, Trivia's US questions), the Note sleep screen, and the CrossNext themes at the end of `UI_THEME_IDS` |
| `src/activities/home/*`, `src/components/CoverGridHomeUi.*`, `src/components/UITheme.*` | CrossNext Home styles |
| `lib/BlePageTurner/*` | the gamepad radio lease ([docs/crossretro/changes.md](docs/crossretro/changes.md)) |
| `lib/hal/HalDisplay.{h,cpp}` | Turbo passthroughs |
| `lib/PngToBmpConverter/PngToBmpConverter.cpp` | a PNG's alpha blended onto white (`onWhite`), not dropped; covers and Wallpaper Finder pictures with transparency otherwise come out black |
| `src/network/OtaUpdater.cpp`, `platformio.ini` `[crossretro] version` | the fork's version and tag shape |
| `.gitmodules` | SDK from `hakarune/freeink-sdk`, branch `gb/main` |
| `LICENSE`, `licenses/README.md`, `scripts/build_release_license.py` | CrossRetro is GPL-3.0-or-later since 2026-12-13: root `LICENSE` is the GPL text, upstream's MIT notice moved to `licenses/MIT-CrossPoint-CrossPlay.txt`. If upstream edits its MIT `LICENSE`, apply the edit to that file and keep ours at the root. Never drop the MIT notice |
| `src/network/CrossPointWebServer.{h,cpp}` | the Wallpapers surface and its routes removed |
| `src/activities/network/CrossPointWebServerActivity.*` | the LocalSend receiver in File Transfer |
| `test/*.py`, a few `test/*/` C++ tests, `scripts/*.py` | read and write files as UTF-8 and build paths portably, so they run on Windows. Upstream's versions fail there; prefer ours, or redo the same change |
| `README.md`, `USER_GUIDE.md`, `AGENTS.md`, `LOCAL_SCOPE.md`, `SECURITY.md`, `THIRD-PARTY-NOTICES.md`, `docs/buttons.md`, `docs/apps/*` | the fork's own words. Take upstream's new facts, keep our text |

### Changed since the 2026-12-13 merge

What CrossRetro has changed in CrossPlay's files since that merge, by group.
`git log --oneline ca367cb8..HEAD -- <path>` shows the commits for any one of
them.

| Files | Our change | Check after a merge |
| --- | --- | --- |
| `src/apps_local/ui/ToyboxScreen.h` (`bandFitted`, `headerBand`, `headerLabelRect`) | every header band gets a tappable back chevron unless it fills its leading slot, is centred, or passes `chevron` false (a screen that takes no input, such as the Notes sleep-screen note); `headerLabelRect` is the right half of the band, for a label an app draws there itself | `host-tests/ui` stays at 0 failed; its header-row and band-text checks catch a band that lost the chevron or a label drawn across it |
| The screens of Checkers, Connect Four, Jaipur, Knucklebones, Minesweeper, Sea Salt, Sudoku, Train Tracks, Yahtzee, Insider, Forehead, Trivia, Underhand, Toy Battle, Wavelength, Notes, the shelf (`ShelfScreen.cpp`) | header labels and counters moved clear of the chevron; how-to counters as `N/M` | the same suite |
| The brains and activities of Chess, Checkers, Connect Four, Hex and others (commit `5f19a97d`) | difficulty levels fixed, two-player modes added | each game's own `host-tests/<game>` suite |
| `src/apps_local/battleship/` (`BattleshipCore`, `BattleshipScreens`, `BattleshipActivity`) | `bship::Level` and a LEVEL row on the start menu; `chooseShot` takes the level, defaulting to HARD so upstream's callers are unchanged | `host-tests/battleship` (the three strengths) and `host-tests/ui` (the menu row) |
| `src/apps_local/ui/ToyboxIcons.h`, `tools_local/toybox/icons.txt`, a few screens (`c10916e7`) | redrawn game and piece icons | the icons regenerate from `icons.txt`; keep ours, add upstream's new ones |
| `platformio.ini` (`x4_*`, `gh_release_x4_*`), `src/apps_local/Shelf.cpp` (`CROSSRETRO_EDITION_X4`), `src/network/FirmwareBoardTag.h`, `src/main.cpp` | the X4 edition: four ESP32-C3 images without the emulators, their own update files, memory notices | `pio run -e x4_quest` builds; the CrossRetro build's X4 jobs pass |
| `src/apps_local/readingstats/ReadingStatsLog.*` | `SessionCursor`, for apps that earn from reading (PET, Reading Quest) | `host-tests/readingstats` |
| `src/main.cpp`, `lib/hal/HalSystem.cpp`, `src/network/WebDAVHandler.cpp`, `src/util/PluginHttp.cpp` | hooks the Apple II emulator needs | the X4 Pro build links; `host-tests/apple2` |
| `src/images/Logo120.*`, `src/images/logo.svg`, `scripts/generate_logo.py` | CrossRetro's mark; the generator's `--check` compares the PNG by its pixels, since zlib builds compress differently | `host-tests/brand` |
| `tools_local/wikipedia/pack_format.py`, `build_pack.py` | the pack tools fall back to Python 3.14's built-in zstd, and print safely on a Windows console | `python3 -m unittest discover -s tools_local/wikipedia/tests` |
| `.github/workflows/crossretro-build.yml` | the host-test list now includes `ui` and `bible` | the build's host-test job |

The complete list is always `git diff --name-only $(git merge-base HEAD upstream/xteink)`.

## Rule 3: what we take but do not use

Merge these as upstream ships them. Conflicts here: take theirs.

- **`site/`**, CrossPlay's own website (Vercel, its emulator, its install page,
  "Word of mouth"). Not published by CrossRetro. Two parts are read: the Study
  page's large files (`site/study/` fonts, `ft.*`, `tools.zip`, the sample deck)
  and `site/pyodide/`, copied into our GitHub Pages site at publish time by
  `tools_local/pages/assemble.py`. If upstream changes `site/study/study.js` or
  `worker.js`, compare it with our copies in `pages/study/` and port what
  matters. Their copies use absolute `/study/` paths and a CDN; ours must not.
- **`.github/workflows/crossplay-*.yml`, `ci.yml`, `pr-*.yml`, `release*.yml`**:
  the ones with a `FORK CHANGE:` header are disabled or changed here; keep the
  header. Ours is `pages.yml`.
- **`docs/workflow/`, `tools_local/board/`**: CrossPlay's own process
  (its board, its dispatcher). Not used here.
- **`server/study-bridge/`**: kept, because Study sync needs a bridge, but
  CrossRetro runs none. Each owner hosts their own.

## Rule 4: new things upstream adds

Upstream keeps adding apps (Train Tracks, Pomodoro and Sign came in on 2026-12-13).
They are welcome, and most are pure games. Before accepting a new app:

1. Check that it builds for the X4 edition too (`pio run -e x4_quest`), or
   leave it out of that edition in `Shelf.cpp` the way the Game Boy is. An app
   that needs PSRAM cannot run on the X4.

2. `grep -rn "http\|ma-r-s\|BridgeHttp\|HttpDownloader\|fetchUrl" src/apps_local/<new>/`.
   Anything that talks to the network must use a host the user chooses, an
   opt-in third party with a clear notice, or nothing. A default host of the
   upstream author's is a no: CrossRetro is local and private first.
3. Add its row to `Shelf.cpp` next to theirs (the merge usually does), and
   its icon.
4. Update the counts the docs gate checks: README "games and apps",
   `docs/buttons.md` census (`host-tests/docsclaims` says which numbers).
5. Run its host tests and the full gate, `host-tests/ui` included: the new
   app's screens are drawn there, and a header that does not leave room for
   the back chevron fails it.
6. Add its own suite to the host-test list in
   `.github/workflows/crossretro-build.yml`, or nothing runs it on a push.

A new app that only makes sense with the upstream author's servers (a "Live"
or a hosted pack): add its paths to `host-tests/forkguard/removed.txt` and to
Rule 1, then `git rm` it.

## Merge, do not rebase

`crossretro/main` is published: tags, releases and every clone point at its
commits. Bring upstream in with a merge (below), never by rebasing
`crossretro/main` onto upstream, and never force-push it. A rebase rewrites
every CrossRetro commit, orphans the release tags and leaves anyone who pulled
with a history that no longer exists.

Rebasing is fine for a private branch nobody else has: `git rebase
crossretro/main` on a feature branch before merging it, to replay your
commits on the latest tree. Once a branch is pushed and shared, merge it
instead.

## The fork's build and release pieces: keep ours

A merge from CrossPlay can touch these; keep CrossRetro's side.

| Path | What it is |
| --- | --- |
| `.github/workflows/crossretro-build.yml` | CrossRetro's tests, the four images, releases on `v` tags |
| `.github/workflows/pages.yml` | CrossRetro's website |
| `src/network/FirmwareBoardTag.h` (the `CROSSRETRO_ASSET_*` block) | the update file each image asks for |
| `src/network/ReleaseSources.h` | updates come from `hakarune/CrossRetro` only |
| `platformio.ini` `[crossretro]`, `x4pro_*` and `gh_release_x4pro_*` envs | version and the four images |
| `src/apps_local/Shelf.cpp` `CROSSRETRO_APP_*` | which apps each image carries |
| `sim-stubs/NetworkServer.h` | lets the simulator build with LocalSend |

## The merge, step by step

1. `scripts_local/merge_state.sh` (refuses to start mid-conflict).
2. Fetch: `git fetch upstream crosspoint`.
3. Merge the SDK first (step 8 has the submodule rules), then CrossPoint:
   `git merge crosspoint/develop`. Then pick from CrossPlay:
   `git log --oneline HEAD..upstream/xteink`, sort each commit as "Why
   CrossPlay is picked from" says, `git cherry-pick -x` the ones taken.
4. Resolve with the rules above. Modify/delete on a Rule 1 path: `git rm`.
5. `bash host-tests/forkguard/run.sh`: nothing removed came back, no upstream
   host in code.
6. Build: `pio run -e x4pro`.
7. The full gate: `./scripts_local/check.sh --tests`, and
   `bash host-tests/ui/run.sh`, which must end `0 failed`.
   Build the X4 edition too: `pio run -e x4_quest`.
8. The SDK submodule, if it moved: merge into `gb/main`, push the submodule
   **before** the superproject.
9. The two checks with no test: `platformio.ini` still has `[crossretro] version`,
   and the BLE peripheral flags stayed removed.
10. Push. **CrossRetro build** on the Actions tab runs the tests and builds all
    eight images (four X4 Pro, four X4); the nightly **CrossPlay** run adds cppcheck, clang-format 21
    and the simulator. Fix anything either finds before tagging a release.

### A known local wrinkle

In this checkout the `freeink-sdk` submodule's `origin` remote still points at
`ma-r-s/freeink-sdk`, from before `.gitmodules` moved to
`hakarune/freeink-sdk`. `git submodule sync` makes it follow `.gitmodules`.
Check that the pinned SDK commit exists on `hakarune/freeink-sdk` before
pushing the superproject.

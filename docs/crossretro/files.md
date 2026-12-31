# CrossRetro's files

What CrossRetro changes in and adds to CrossDeck, besides what is in CrossDeck's own
[upstream.md](../crossdeck/upstream.md). `python scripts/check_upstream.py` reads both.
Why, is in [README.md](README.md).

## Changed

| File | What CrossRetro changes |
| --- | --- |
| `lib/hal/HalStorage.cpp`, `lib/hal/HalStorage.h` | `openFileForUpdate`, `readFileToBuffer` |
| `lib/BlePageTurner/test/RadioVerdictTest.cpp` | the gamepad's part of the radio rules |
| `partitions.csv` | CrossRetro's layout |
| `.github/ISSUE_TEMPLATE/bug_report.yml` | its readers, and where to find the version |
| `src/images/Logo120.h`, `src/images/Logo120.png` | CrossRetro's logo |

## Added

| Place | What |
| --- | --- |
| `src/apps_local/` | the emulators, their screens and the list of built-in games |
| `src/games/`, `src/components/GameViews.cpp`, `src/components/GameViews.h` | the play history, its medals and how they are drawn |
| `src/activities/home/GameHomeActivity.cpp`, `src/activities/home/GameHomeActivity.h`, `src/activities/home/GameStatsActivity.cpp`, `src/activities/home/GameStatsActivity.h` | the gaming home and the play stats |
| `test/games/`, `test/reading_views/GameViewsTest.cpp` | their tests |
| `lib/PeanutGB/`, `lib/WalnutCGB/` | the Game Boy cores |
| `lib/GfxRenderer/PaintClock.h`, `lib/GfxRenderer/RevealedInteractions.h` | taps count only for the screen that is showing |
| `host-tests/`, `tools_local/` | the emulators' tests and tools |
| `lib/BlePageTurner/test/RadioOwnershipTest.cpp` | tests who holds the radio |
| `docs/crossretro/` | these pages |
| `licenses/emulators.txt`, `licenses/OFL-InstrumentSerif.txt`, `licenses/OFL-Jersey25.txt` | notices |
| `pages/`, `.github/workflows/pages.yml` | the website, https://hakarune.github.io/CrossRetro/ |

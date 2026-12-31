# CrossRetro 2

CrossRetro is [CrossDeck](https://github.com/hakarune/CrossDeck) with emulators built in, for
readers with a touchscreen or Bluetooth. Everything not named here is CrossDeck's, and its
documentation applies. The version of CrossDeck this is built on is `[crossdeck] version` in
`platformio.ini`; CrossRetro's own is `[crossretro] version`.

## What it adds

| | Needs | Folder on the card |
| --- | --- | --- |
| Text Adventure (Z-machine) | any reader | `/Games/ZMachine` |
| GB Emulator (Game Boy, Game Boy Color) | touch and PSRAM: the X4 Pro and its like | `/Games/GB` |
| A2 Emulator (Apple II) | touch and PSRAM | `/Games/Apple2` |

They come first on the Games shelf. The X4 and X3 have too little memory for the Game Boy and the
Apple II. No games come with the firmware.

**Turbo** is offered at the first Game Boy game, with a warning, and from then on goes on and off
with the game. The Turbo setting of CrossDeck, for the whole reader, is left as it was. It works on
one of the X4 Pro's panels, the UC8279 of variant 68.

## Play history, the gaming home and medals

`src/games/PlayHistory.*` keeps `/.crosspoint/play_history.bin`: the games played (the last 60),
for how long, and the medals. It is written when a game starts, so that Resume works after a crash
too, and when it ends. Nothing of it leaves the reader. Deleting the file starts afresh.

- An emulator records each game, disk or story. Apps with the `game` tag are recorded by the
  screen that opens them; the runtime (`src/activities/deck/`) knows nothing of it.
- `ActivityManager` ends the game at Home and sleep. `playhistory::end()` does nothing when no
  game is on, so whoever may end one can call it.
- `src/games/PlayStats.*` holds the rules, without card or clock. A game counts as played after a
  minute, a day too. New medals go at the end of `MEDALS`: they are saved by position.
- `src/games/GameLauncher.*` opens a game again: the emulators ask it on their way in.
- `src/components/GameViews.*` draws the home (`GameHomeActivity`), the pages
  (`GameStatsActivity`) and the insides of the three widgets.

**Numbers that can clash with a later CrossDeck:** `HOME_GAMES` in `CrossPointSettings.h` and
`ResumeGame`, `TopGames` and `GameMedals` in `SleepWidgets.h` are saved as numbers in the settings.
When CrossDeck adds a home or a widget, keep these where they are and put its own after them.

Tests: `test/games/` and `test/reading_views/GameViewsTest.cpp`.

## Where it differs from CrossDeck

| File | What |
| --- | --- |
| `src/apps_local/`, `lib/PeanutGB/`, `lib/WalnutCGB/`, `lib/GfxRenderer/RevealedInteractions.h`, `lib/GfxRenderer/PaintClock.h` | the emulators and their screens, from CrossRetro 1 |
| `src/activities/store/StoreActivities.*`, `src/activities/home/HomeMenu.cpp` | the built-in games on the Games shelf |
| `lib/BlePageTurner/` | the Game Boy borrows the radio for a gamepad (`takeRadioForGamepad`) |
| `lib/GfxRenderer/GfxRenderer.*` | counts the screens that reached the panel, so that a tap meant for the screen before is not taken |
| `lib/hal/HalStorage.*` | `openFileForUpdate` and `readFileToBuffer` |
| `src/activities/Activity.h`, `src/activities/ActivityManager.*`, `src/main.cpp` | `showsMotion`: a running game refreshes fast whatever the Refresh setting says |
| `src/activities/home/Widget*`, `src/components/SleepWidgets.*`, `src/activities/settings/WidgetSettingsActivity.cpp`, `src/CrossPointSettings.*`, `src/SettingsList.cpp`, `src/activities/ActivityManager.cpp` | the game widgets and the gaming home |
| `src/components/MedalArt.*` | the shapes of the medals can be drawn with another face |
| `partitions.csv` | CrossRetro's layout: two places of 7.94 MB for the firmware, no spiffs |
| `src/network/OtaUpdater.cpp`, `.github/workflows/release.yml` | updates come from CrossRetro's releases, also for readers with 1.x |
| boot and sleep screen, About, names on the network, `platformio.ini` | CrossRetro's name, logo and version |
| `licenses/` | the emulators' notices |

Tests of the emulators: `bash host-tests/gameboy/run.sh`, and `apple2` and `zmachine`.

## Taking a new CrossDeck

`python scripts/check_upstream.py` checks [files.md](files.md) as well as CrossDeck's own list.

Fetch CrossDeck and merge its release tag into this branch. Conflicts should only be in the files above.

## Releases

The tag is the version without a `v` (`2.0.0`), as the file names readers ask for are made from it.
Raise the last of the three numbers for every release: readers compare nothing else.

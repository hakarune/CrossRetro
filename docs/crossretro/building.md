# Building CrossRetro

[Back to the documents](../README.md)

## What you need

- Python 3.10 to 3.13; the release build uses 3.13
- [pioarduino Core](https://github.com/pioarduino/platformio-core), the PlatformIO
  that knows these boards. Without a virtual environment:
  `pip install https://github.com/pioarduino/platformio-core/archive/refs/tags/v6.1.19.zip`.
  [Getting started](../contributing/getting-started.md#first-time-toolchain-setup)
  shows how to keep it apart from your other tools.
- For the tests: Bash, CMake, and a C and C++ compiler for your computer
- `clang-format` 21, to format what you change with `bin/clang-format-fix`

```sh
git clone --recurse-submodules https://github.com/hakarune/CrossRetro.git
cd CrossRetro
```

If you cloned without submodules: `git submodule update --init --recursive`. The one
submodule is the hardware SDK, [our fork](https://github.com/hakarune/freeink-sdk) of
FreeInk's, on its branch `crossdeck`, which CrossDeck uses too.

The first build downloads the compilers and takes a long time. Later ones take a few
minutes.

**On Windows**, set `PYTHONUTF8=1` first, as some build scripts and tests use Unicode:
`$env:PYTHONUTF8 = 1` in PowerShell. Run one build at a time on any system: they
share generated files.

## Firmware

| Reader | Build | Release file |
| --- | --- | --- |
| Xteink X4 Pro | `pio run -e x4pro` | `crossretro-<version>-x4pro.bin` |
| Xteink X4 and X3 | `pio run -e default` | `crossretro-<version>-x3-x4.bin` |
| Metalio E-Ink 4 | `pio run -e metalio_eink4` | `crossretro-<version>-metalio_eink4.bin` |

The file is `.pio/build/<environment>/firmware.bin`. To put it on a reader:

- **By USB:** `pio run -e x4pro -t upload`.
- **By SD card:** copy the file to the card, then Settings, System, SD Card Firmware
  Update.

CrossPoint's other boards build too (see the environments in `platformio.ini`) and
are attached to releases, but nobody has tried CrossRetro on them. `BOARD_HAS_PSRAM`
decides whether a board gets the Game Boy and the Apple II.

The firmware may be at most 7.94 MB, the size of each of its two places in
`partitions.csv`. 2.0.0 takes 6.2 MB.

Your own settings go in `platformio.local.ini`, which git ignores.

## Flags

CrossDeck's: `CROSSDECK_RUNTIME`, `CROSSDECK_TURBO` and `CROSSDECK_TIMING`, described in
[its building page](../crossdeck/building.md#flags). The emulators have none.

## Where things are

| Folder | What |
| --- | --- |
| `src/apps_local/` | the emulators: `gameboy/`, `apple2/`, `zmachine/`, and `ui/` for their screens |
| `lib/PeanutGB/`, `lib/WalnutCGB/` | the Game Boy cores, unchanged |
| `src/games/`, `src/components/GameViews.*` | the play history, the medals and how they look |
| `src/activities/home/GameHomeActivity.*`, `GameStatsActivity.*` | the gaming home and the play stats |
| everything else | CrossDeck's; see [its table](../crossdeck/building.md#where-things-are) |

[files.md](files.md) lists every file CrossRetro adds or changes.

## Tests

The emulators, on the computer. They make their own test games, so none are needed:

```sh
bash host-tests/gameboy/run.sh
bash host-tests/apple2/run.sh
bash host-tests/zmachine/run.sh
```

The firmware's unit tests, with the play history and the drawn game screens among them:

```sh
cmake -S test -B build/test
cmake --build build/test
ctest --test-dir build/test
```

They are made for Linux. With MinGW on Windows a few of CrossPoint's do not build or
pass: at 2.0.0, 20 of 1,383. One test alone: `ctest --test-dir build/test -R GameViews`.
With `READING_VIEWS_OUT` set to a folder, `GameViewsTest`, `SleepWidgetsTest` and
`ReadingViewsTest` save what they draw there as pictures.

The app runtime has tests of its own; see
[CrossDeck's page](../crossdeck/building.md#tests).

And whether the lists of changed files are complete:

```sh
python scripts/check_upstream.py
```

What only a reader can show is in [status.md](status.md).

### In an emulator

[eink-qemu](https://github.com/serialx/eink-qemu) runs the real firmware file of the
X4 Pro, X4 or X3 on a computer, also [in a browser](https://serialx.github.io/eink-qemu/).
Choose the `.bin` file, copy games and books into its SD card, and press Start. The
[screenshots](../screenshots/README.md) were made with it. It has no Bluetooth, and how fast
its screen is says nothing about a real one.

## Releasing

1. `python scripts/check_upstream.py` says 0 problems, the firmware of all three readers
   builds and the tests pass.
2. Raise `version` under `[crossretro]` in `platformio.ini` and in [status.md](status.md).
   Every release needs a higher number: readers compare nothing else.
3. Put what changed at the top of [CHANGELOG.md](../../CHANGELOG.md), with the date.
4. Commit and push `crossretro/main`. If the SDK changed, push its branch first.
5. Make a GitHub release whose tag is `v` and that version:

   ```sh
   gh release create v2.0.0 --target crossretro/main --latest=false --title "CrossRetro 2.0.0" --notes-file notes.md
   ```

6. The **Compile Release** workflow builds ten boards, attaches the files in about 20
   minutes, and only then marks the release as the latest. `--latest=false` matters:
   without it readers are offered a release that has no files yet.
7. Check that all ten `crossretro-*.bin` files and `LICENSE` are there. The eight
   `firmware*.bin` files are copies under the names that readers with CrossRetro 1 ask
   for. From then on readers find the version under Settings, System, Check for updates.

A test version is numbered like `2.1.0-rc1` and released as a pre-release from its own
branch. Readers are not offered it; it is installed by hand, and is then offered the
finished 2.1.0.

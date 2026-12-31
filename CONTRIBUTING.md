# Contributing to CrossRetro

Bug reports, ideas and changes are welcome.

- **Something is wrong:** [open an issue](https://github.com/hakarune/CrossRetro/issues)
  with your reader, the version from Settings, System, About, and what you did. After
  a crash there is a crash report at the top of the SD card; attach it.
- **An app or a game from the store:** those live in
  [CrossDeck-apps](https://github.com/hakarune/CrossDeck-apps).
  [Writing apps](docs/runtime/writing-apps.md) shows how to make one.
- **You have a reader:** [what has been tried](docs/crossretro/status.md) lists what
  nobody has yet, above all the emulators on a real reader.

## Changing the firmware

1. Build it first: [Building CrossRetro](docs/crossretro/building.md).
2. Work on a branch from `crossretro/main`, and keep a change to one thing.
3. **Before touching the app runtime** (`runtime/`, `src/activities/deck/`), read
   [the clean-room rule](docs/crossdeck/clean-room.md). It names projects whose code
   must not be opened.
4. Most of the code is CrossDeck's and CrossPoint's, and is
   [taken from there](docs/crossretro/updating.md) again and again. Keep edits in their
   files small and put larger work in files of its own. When you change one of their
   files for the first time, add it to [files.md](docs/crossretro/files.md).
5. Something that has nothing to do with the emulators or the gaming home is better sent
   [to CrossDeck](https://github.com/hakarune/CrossDeck), or
   [to CrossPoint](https://github.com/crosspoint-reader/crosspoint-reader) when it would
   help every reader there; it arrives here with the next update.
6. No games, ROMs or other copyrighted data, not even for tests: those make their own.
7. Add a line to [CHANGELOG.md](CHANGELOG.md), and update the page in `docs/` that
   describes what you changed.

How the code is laid out and how screens are built is in
[docs/contributing/](docs/contributing/README.md).

What you send is distributed under CrossRetro's licence, GPL-3.0-or-later.

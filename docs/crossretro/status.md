# What has been tried

[Back to the documents](../README.md)

Version 2.1.0, 2026-12-31, built on CrossDeck 1.15.0. What is new is in the
[changelog](../../CHANGELOG.md).

| Reader | |
| --- | --- |
| Xteink X4 Pro | run in an emulator of the whole reader, the release build: start, the Simple, Widgets and Games homes, the Games shelf, Tools and Settings, the game widgets, play stats and medals, a book, a store game, the GB Emulator with Turbo, the A2 Emulator, and Text Adventure left and resumed. In 2.1.0 the Book Pass, as a preview, and a GB game. Not yet on a real one; Bluetooth gamepads and updating from version 1 neither |
| Xteink X4 and X3 | the X3 run in the same emulator: start, Home, Games, a book, and Text Adventure by its keys, with stories needing up to 24 KB; one needing 49 KB is refused. Not yet on a real one |
| Metalio E-Ink 4 | built; not tried |
| CrossPoint's other boards | built by the release; not tried |

CrossDeck's own list of what it tried is in [its status page](../crossdeck/status.md), and the
steps for a real reader are in [device-tests.md](../crossdeck/device-tests.md).

## To try on a real reader

Nobody has done these with version 2 yet. If you have, an
[issue](https://github.com/hakarune/CrossRetro/issues) saying so helps, also when it worked.

- [ ] Updating from 1.25.0 over Wi-Fi: it is offered, installs and starts.
- [ ] After that update: the books, reading positions and settings are still there, and so are
  the games and their saves.
- [ ] A Game Boy game with Turbo on an X4 Pro, and that the screen is as slow and clean as
  before after leaving it.
- [ ] Putting the reader to sleep in the middle of a game, and going on with **Resume** after it
  wakes.
- [ ] A Bluetooth LE gamepad.
- [ ] An Apple II disk with real ROM files, and a save after leaving it.
- [ ] A long story in Text Adventure on an X4 or X3, which have little memory.
- [ ] The Game Boy and Apple II on a Metalio E-Ink 4, whose screen has another size.
- [ ] The game widgets on the sleep screen.

## Known limits

- An e-ink screen shows a few pictures a second. Fast games are hard to play, with Turbo too.
- Turbo works with one of the X4 Pro's two kinds of screen, the UC8279 of variant 68.
- No sound.
- Copy-protected Apple II disks do not work.
- Text Adventure plays versions 3, 5 and 8 of the Z-machine, and no pictures.
- Gamepads need Bluetooth LE.

<p align="center">
  <img src="docs/images/logo/crossretro.svg" alt="CrossRetro logo: a monitor with a game pad" width="120">
</p>

<h1 align="center">CrossRetro</h1>

<p align="center">
  <strong>Retro games and old computers, on an e-reader.</strong>
</p>

<p align="center">
  <a href="https://github.com/hakarune/CrossRetro/releases/latest">Download</a> ·
  <a href="USER_GUIDE.md">User guide</a> ·
  <a href="docs/screenshots/README.md">Screenshots</a> ·
  <a href="CHANGELOG.md">What is new</a>
</p>

<table align="center">
  <tr>
    <td align="center"><img src="docs/screenshots/home-games.png" width="195" alt="The home screen for games: the last game with a Resume button, a shelf of the five most played, and medals"><br><sub>A home for games</sub></td>
    <td align="center"><img src="docs/screenshots/gb-playing.png" width="195" alt="A Game Boy game in the GB Emulator, with touch buttons below the picture"><br><sub>GB Emulator</sub></td>
    <td align="center"><img src="docs/screenshots/a2-playing.png" width="195" alt="An Apple II program in the A2 Emulator, with a keyboard below the picture"><br><sub>A2 Emulator</sub></td>
    <td align="center"><img src="docs/screenshots/story-playing.png" width="195" alt="A story in Text Adventure, with buttons for the usual commands"><br><sub>Text Adventure</sub></td>
  </tr>
</table>

CrossRetro is firmware for e-readers with a touchscreen or Bluetooth. It is
[CrossDeck](https://github.com/hakarune/CrossDeck), a full book reader with a
bookshelf, reading stats, widgets and a store of apps and games, with emulators
built in:

- **GB Emulator**, for Game Boy and Game Boy Color games, with a Bluetooth gamepad
  if you have one, and **Turbo**, a faster screen mode, on while you play.
- **A2 Emulator**, an Apple II+ with a disk drive.
- **Text Adventure**, a Z-machine for Infocom-style stories.
- **A home screen for games**, if you want it: go on with the last game, your five
  most played, and medals to earn. As widgets too, next to your books.

And it is still a book reader first: EPUB, MOBI, AZW3, TXT and XTC, notes, a
dictionary, books over Wi-Fi, Bluetooth and LocalSend. More than sixty other games and
apps are in the store.

**You bring your own games; none are included.** What you play is kept on the reader and
sent nowhere.

## Which readers

| Reader | File in the release | Emulators |
| --- | --- | --- |
| Xteink X4 Pro | `crossretro-<version>-x4pro.bin` | all three |
| Xteink X4 and X3 | `crossretro-<version>-x3-x4.bin` | Text Adventure; the others need more memory than these have |
| Metalio E-Ink 4 | `crossretro-<version>-metalio_eink4.bin` | all three, without Turbo; not yet tried on a real one |
| CrossPoint's other boards | the file with the board's name | built, not tried |

Turbo works on X4 Pros with one of the two kinds of screen; on the others the
question about it does not come up. What has been tried, and what has not, is in the
[status](docs/crossretro/status.md).

## Installing

Get the file for your reader from the
[latest release](https://github.com/hakarune/CrossRetro/releases/latest).

- **From the SD card:** copy the file to the card, then Settings, System, SD Card
  Firmware Update.
- **Over Wi-Fi**, from an earlier CrossRetro: Settings, System, Check for updates. Read
  [Coming from CrossRetro 1](USER_GUIDE.md#313-coming-from-crossretro-1) first.
- The first install over the stock firmware is done over USB; see
  [CrossPoint's instructions](docs/crosspoint/README.md#install-firmware).

The files called `firmware*.bin` in a release are for readers that update from version 1.
You never need to download them yourself.

## Your games on the card

| | Folder | Files |
| --- | --- | --- |
| Game Boy and Game Boy Color | `/Games/GB` | `.gb`, `.gbc` |
| Apple II | `/Games/Apple2` | `.dsk`, `.do`, `.po`, `.nib`, `.d13`, and [two ROM files of your own](USER_GUIDE.md#a2-emulator) |
| Text adventures | `/Games/ZMachine` | `.z3`, `.z5`, `.z8`, `.dat` |

Then open **Games**: the emulators come first. The [user guide](USER_GUIDE.md#311-the-emulators)
has the controls, saves, gamepads and Turbo.

## Documents

| | |
| --- | --- |
| [User guide](USER_GUIDE.md) | everything on the reader |
| [Screenshots](docs/screenshots/README.md) | every screen, in pictures |
| [Changelog](CHANGELOG.md) | what is new in each version |
| [Building](docs/crossretro/building.md) | building, testing and releasing |
| [Taking updates](docs/crossretro/updating.md) | how a new CrossDeck gets in |
| [How it differs from CrossDeck](docs/crossretro/README.md) | for developers |
| [All documents](docs/README.md) | the index |

Something wrong, or an idea? [Open an issue](https://github.com/hakarune/CrossRetro/issues), or see
[CONTRIBUTING.md](CONTRIBUTING.md).

## Building

```sh
git clone --recurse-submodules https://github.com/hakarune/CrossRetro.git
cd CrossRetro
pio run -e x4pro            # X4 Pro
pio run -e default          # X4 and X3
pio run -e metalio_eink4    # Metalio E-Ink 4
```

[Building CrossRetro](docs/crossretro/building.md) has the tools you need, the tests and the
steps of a release.

## Licence and thanks

CrossRetro is distributed under the GNU General Public License, version 3 or
later; see [LICENSE](LICENSE). It is built on CrossDeck, on
[CrossPoint Reader](docs/crosspoint/README.md) (MIT) and on the FreeInk SDK (MIT).
The GB Emulator is a port of Ink-boy's and runs on Peanut-GB and Walnut-CGB; their
notices are in [licenses/emulators.txt](licenses/emulators.txt), and everyone
else's in [licenses/README.md](licenses/README.md).

CrossRetro is not connected with, or endorsed by, the makers of the machines it emulates.
Their names belong to them and are used here only to say which files it plays.

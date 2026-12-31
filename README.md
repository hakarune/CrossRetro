<p align="center">
  <img src="docs/images/logo/crossretro.svg" alt="CrossRetro logo: a monitor with a game pad" width="120">
</p>

<h1 align="center">CrossRetro</h1>

<p align="center">
  <strong>Retro games and old computers, on an e-reader.</strong>
</p>

CrossRetro is firmware for e-readers with a touchscreen or Bluetooth. It is
[CrossDeck](https://github.com/hakarune/CrossDeck), a full book reader with a
bookshelf, reading stats, widgets and a store of apps and games, with emulators
built in:

- **GB Emulator**, for Game Boy and Game Boy Color games, with a Bluetooth gamepad
  if you have one, and **Turbo**, a faster screen mode, on while you play.
- **A2 Emulator**, an Apple II+ with a disk drive.
- **Text Adventure**, a Z-machine for Infocom-style stories.
- **A home screen for games**, if you want it: go on with the last game, your five
  most played, and medals to earn. As widgets too, next to your books. All of it is
  kept on the reader only.

They come first on the Games shelf. You bring your own games; none are included.

## Which readers

| Reader | File in the release | Emulators |
| --- | --- | --- |
| Xteink X4 Pro | the one ending in `x4pro.bin` | all three |
| Xteink X4 and X3 | the one ending in `x3-x4.bin` | Text Adventure; the others need more memory than these have |
| Metalio E-Ink 4 | the one ending in `metalio_eink4.bin` | all three, without Turbo; not yet tried on a real one |
| CrossPoint's other boards | the file with the board's name | built, not tried |

Turbo works on X4 Pros with one of the two kinds of screen; on the others the
question about it does not come up.

## Your games on the card

| | Folder |
| --- | --- |
| Game Boy and Game Boy Color | `/Games/GB` |
| Apple II disks | `/Games/Apple2` |
| Text adventures | `/Games/ZMachine` |

## Installing

Get the file for your reader from the
[latest release](https://github.com/hakarune/CrossRetro/releases/latest).

- **From the SD card:** copy the file to the card, then Settings, System, SD Card
  Firmware Update.
- **Over Wi-Fi**, from an earlier CrossRetro: Settings, Check for Updates.
- The first install over the stock firmware is done over USB; see
  [CrossPoint's instructions](docs/crosspoint/README.md#install-firmware).

## Documents

| | |
| --- | --- |
| [User guide](USER_GUIDE.md) | CrossDeck's, for everything but the emulators |
| [Screenshots](docs/screenshots/README.md) | CrossDeck's screens |
| [Changelog](CHANGELOG.md) | what is new in each version |
| [How CrossRetro differs from CrossDeck](docs/crossretro/README.md) | for developers |
| [All documents](docs/README.md) | the index |

## Building

```sh
git clone --recurse-submodules https://github.com/hakarune/CrossRetro.git
cd CrossRetro
pio run -e x4pro            # X4 Pro
pio run -e default          # X4 and X3
pio run -e metalio_eink4    # Metalio E-Ink 4
```

## Licence and thanks

CrossRetro is distributed under the GNU General Public License, version 3 or
later; see [LICENSE](LICENSE). It is built on CrossDeck, on
[CrossPoint Reader](docs/crosspoint/README.md) (MIT) and on the FreeInk SDK (MIT).
The Game Boy is a port of Ink-boy's and runs on Peanut-GB and Walnut-CGB; their
notices are in [licenses/emulators.txt](licenses/emulators.txt), and everyone
else's in [licenses/README.md](licenses/README.md).

<p align="center">
  <img src="docs/images/crossretro-logo.svg" alt="CrossRetro logo: a monitor with a game pad" width="120">
</p>

<h1 align="center">CrossRetro</h1>

<p align="center">
  <strong>Retro games and old computers, on an e-reader.</strong><br>
  Firmware for the Xteink X4 Pro and X4.
</p>

<p align="center">
  <a href="#install-it">Install</a> &middot;
  <a href="#the-whole-shelf">Everything on it</a> &middot;
  <a href="#the-details">Details</a> &middot;
  <a href="#build-it">Build it</a> &middot;
  <a href="docs/crossretro/README.md">Developer docs</a>
</p>

## What it is

CrossRetro turns an **Xteink X4 Pro** or **X4** e-reader into a reader that
also plays games. It keeps everything [CrossPoint](https://crosspointreader.com/)
does for reading (EPUBs, sync, the file browser) and everything
[CrossPlay](https://github.com/ma-r-s/crossplay) added (a shelf of games and
apps, flashcards, two devices playing together), and adds:

- **Three emulators:** a **Game Boy** (and Game Boy Color), an **Apple II+**
  with a disk drive, and a **Z-machine** for Infocom-style text adventures.
  You bring your own games and ROMs; none are shipped.
- **Twenty-four more games**, twelve of them for young children: big pictures,
  few words, three levels each.
- **A Bible reader** for the SWORD modules other Bible apps use.
- **LocalSend**, to send books and games from a phone without a cable.
- **Bluetooth LE gamepads** and **Turbo**, a faster screen mode, for the Game Boy.
- **An X4 edition**, for the original X4 without touch.
- **Privacy:** nothing talks to a server of CrossRetro's or its upstreams';
  every network feature is one you turn on.

In all, the shelf holds **51 games and 15 apps**.

<p align="center">
  <img src="docs/images/screens/chess.png" alt="Chess" width="200">
  <img src="docs/images/screens/sudoku.png" alt="Sudoku" width="200">
  <img src="docs/images/screens/checkers.png" alt="Checkers" width="200">
  <img src="docs/images/screens/minesweeper.png" alt="Minesweeper" width="200">
</p>
<p align="center"><sub>Chess, Sudoku, Checkers and Minesweeper, from the desktop simulator.</sub></p>

## Install it

1. Download an image from
   [**Releases**](https://github.com/hakarune/CrossRetro/releases). Each device
   has four, which differ only in the reading companions they carry:

   | Image | Carries | X4 Pro file | X4 file |
   | --- | --- | --- | --- |
   | quest | Reading Quest (and the Game Boy on the X4 Pro) | `firmware.bin` | `firmware-x4.bin` |
   | pet | PET (and the Game Boy on the X4 Pro) | `firmware-pet.bin` | `firmware-x4-pet.bin` |
   | plain | neither (and the Game Boy on the X4 Pro) | `firmware-plain.bin` | `firmware-x4-plain.bin` |
   | both | Reading Quest and PET, without the Game Boy | `firmware-both.bin` | `firmware-x4-both.bin` |

2. Open [**crosspointreader.com/install**](https://crosspointreader.com/install)
   in Chrome or Edge, choose **X4 Pro** or **X4**, then **Advanced options** and
   **Custom .bin**, and pick the file.
3. After that, **Settings** finds new releases and updates over the air.

**The X4 Pro and the X4 are different chips**, and an image for one does not
run on the other; the installer checks before it writes anything. The Game
Boy and Apple II need the X4 Pro's memory, so the X4 never has them. Flashing
leaves your SD card alone, and installing CrossPoint or CrossPlay over the top
puts the device back.

[docs/install.md](docs/install.md) has the rest: a first install with esptool
(`crossretro-<version>-x4pro-<image>-full.bin` at `0x0`), a USB-locked X4 Pro,
reflashing over Wi-Fi, and the other boards CrossPlay supports.
[docs/fix-bricked-xteink.md](docs/fix-bricked-xteink.md) is the way back if a
flash goes wrong, and [USER_GUIDE.md](USER_GUIDE.md) is the guide to the device
itself.

## The whole shelf

Most of the shelf comes from CrossPlay; the last column says where each came
from. On the X4 the Game Boy and Apple II are left out, and the X4 image with
both reading companions (x4-both) also leaves out the twelve kids games to fit.
Tap GAMES or APPS at the top of the list on the device to hide what you don't
play.

### Games

|                  |                                                                              | From |
| ---------------- | ---------------------------------------------------------------------------- | --- |
| **Chess**        | A full engine on the device, or a board between two of them.                 | CrossPlay |
| **Fleet Hunt**   | Lay out a fleet, then hunt someone else's. The computer plays at three levels; EASY is one a young child can beat. | CrossPlay |
| **Four Groups**  | The daily word grid, with an archive of past boards.                         | CrossPlay |
| **Solitaire**    | Klondike, turned sideways because that is the shape of a tableau.            | CrossPlay |
| **Hearts**       | Duck the tricks. Every heart costs one and the queen of spades costs 13.     | CrossPlay |
| **Dungeon Grid** | A nonogram whose clues are a dungeon. 64 of them.                            | CrossPlay |
| **Insider**      | A party game for a table and one device.                                     | CrossPlay |
| **Camel Market** | The two-player trading game, solo or nearby.                                 | CrossPlay |
| **Whodunit**     | A logic grid built through the solver, so you never have to guess.           | CrossPlay |
| **Checkers**     | Draughts with flying kings; taking is your choice, a jump chain is one move. | CrossPlay |
| **Four in a Row** | Drop a disc, get four in a line. Seven columns, one tap each.                | CrossPlay |
| **Five Dice**    | Thirteen boxes, three rolls a turn, and the Joker rules in full.             | CrossPlay |
| **Knucklebones** | Cult of the Lamb's dice game. Matching dice multiply; yours destroy theirs.  | CrossPlay |
| **Minesweeper**  | Tap to dig, hold to flag, tap a finished number to chord its neighbours.     | CrossPlay |
| **Sudoku**       | Generated on the device and graded by the technique it needs, not the clues. | CrossPlay |
| **Nonograms**   | Fill the grid from the clues and a picture appears. Wrong fills lock in.     | CrossPlay |
| **Seashore**     | A two-player card game: collect duos, bet on STOP or LAST CHANCE.                  | CrossPlay |
| **Forehead**     | Screen against your forehead, the room shouts clues, sixty seconds.          | CrossPlay |
| **Trivia**       | 50,000 questions off 42 years of Jeopardy. Read them out, or play alone.     | CrossPlay |
| **Spectrum Guess** | A hidden point on a spectrum, one clue, and the whole table arguing.         | CrossPlay |
| **Go**           | 9x9, 13x13 or 19x19, against the device or someone next to you. It counts.   | CrossPlay |
| **Hex**          | Join your two edges before they join theirs. No captures, and no draws.      | CrossPlay |
| **Five Letters** | Six guesses for the day's word, with every past day in an archive.           | CrossPlay |
| **Tic Tac Toe**  | Against the device at two strengths, or two of you passing it across.        | CrossRetro |
| **Hangman**      | Twelve lives and a word, from your own lists on the card or the built-in one.| CrossRetro |
| **GB Emulator**  | Plays your own Game Boy .gb and .gbc dumps from `/Games/GB/`, saves beside them.            | CrossRetro |
| **A2 Emulator**  | Apple II+ disk images from `/Games/Apple2/`, with your own ROMs.             | CrossRetro |
| **Doubling Tiles** | 2048: slide the tiles, merge the pairs, by swipe or by arrow.                      | CrossNext |
| **Flip Discs**   | Othello, also called Reversi: flip the line you outflank, against the device at two strengths.             | CrossNext |
| **The Intercept** | inkle's short interrogation story: what you say decides how it ends.       | CrossNext |
| **Mahjong**      | Four sets and a pair, against three device players. Hong Kong scoring.       | CrossRetro |
| **Mahjong Solitaire** | Match free pairs off a stacked layout. Every deal can be cleared.       | CrossRetro |
| **FreeCell**     | The Windows patience, with its numbered deals: deal 1 is deal 1.             | CrossRetro |
| **Train Tracks** | Connect the two stations with a single continuous set of train tracks that matches every edge count. | CrossPlay |
| **Artillery** | A turn-based cannon duel: set angle and powder, mind the wind, and take three hits to topple the enemy castle. | CrossRetro |
| **Ballerburg** | Arc over the central mountain and break the enemy castle: hit the king or powder magazine, or knock out both cannons. | CrossRetro |
| **Shogi**        | Japanese chess, 9x9: captured pieces join your side. Three levels, or two players. | CrossRetro |
| **Mancala**      | Sow the seeds round the board and fill your store. Three levels, or two players. | CrossRetro |
| **Text Adventure** | Infocom-style Z-machine stories from `/Games/ZMachine/`: .z3, .z5, .z8 and .dat, with saves beside them. | CrossRetro |
| **Matching Pairs** | Turn two cards, find the pairs. 6, 8 or 15 pairs; the device remembers more at each level. | CrossRetro |
| **Go Fish**      | Ask for a picture you hold; no luck, go fish. Pairs go down as they are made. | CrossRetro |
| **Old Maid**     | Take a card from the other hand and pair it off. Do not be left with the Old Maid. | CrossRetro |
| **War**          | Turn a card, the bigger number wins both. Each card has spots to count.     | CrossRetro |
| **Snakes & Ladders** | Roll and race to the top: up the ladders, down the snakes. Three boards. | CrossRetro |
| **Dots & Boxes** | Draw a line between dots; close a box to keep it and go again.             | CrossRetro |
| **Nim**          | Take apples from one row; whoever takes the last one wins.                  | CrossRetro |
| **Mazes**        | A new maze every time: walk your friend to the star.                        | CrossRetro |
| **Dot to Dot**   | Join the numbers and see what the picture is. 10, 20 or 40 dots.            | CrossRetro |
| **Colouring**    | Pick a shade, tap a space to fill it. Pictures with big or small spaces.    | CrossRetro |
| **Jigsaw**       | Real jigsaw pieces cut from your own picture or a wallpaper. 6, 12 or 24. | CrossRetro |
| **Night Lights** | Each tap switches a window and its neighbours. Put every light out.         | CrossRetro |

### Apps

|                 |                                                                          | From |
| --------------- | ------------------------------------------------------------------------ | --- |
| **Study**       | Anki decks with the FSRS scheduler, offline.                             | CrossPlay |
| **Encyclopedia** | Wikipedia, from a Kiwix ZIM you convert and copy to the card, read like a book, offline.  | CrossPlay |
| **Calculator**  | A calculator with keys the size of a thumb, and the sums you already did. | CrossPlay |
| **Notes**       | Lists you tick with one hand, kept as plain text files on the card.      | CrossPlay |
| **RSS**         | The sites you read, newest first, with their pictures. Feeds are added from a phone; links are sent over Bluetooth to read later. | CrossPlay |
| **Weather**     | Today and the next six days for your city, read only when you open it.   | CrossPlay |
| **Reading Stats** | Minutes read a day, this week's total, your streak, and the books you finished this year. | CrossPlay |
| **Flashcards**  | Anki and CSV decks imported from the card, reviewed with Study's scheduler. | CrossNext |
| **Reading Quest** | A role-playing campaign you advance by reading. Art and text live on the card; see [Art for Reading Quest and PET](#art-for-reading-quest-and-pet). | CrossNext |
| **Timer** | A focus timer: 15, 25 or 60 minutes, or type your own. Counts down inside a ring that empties as time passes, and rings the buzzer where the device has one. | CrossPlay |
| **Sign** | A sign for your desk or door: BUSY, MEETING, ON CALL, OPEN TO TALK, AWAY, a BACK AT time, or your own words, full screen, turnable to landscape, and stamped with when you put it up. It stays on the screen while the device sleeps when the sleep screen is Quick Resume. | CrossPlay |
| **Drawing** | A freehand drawing pad with three pen and eraser sizes, undo and redo, and a gallery of your sketches, kept as 1-bit BMPs in `/sketches/` on the card. X4 Pro only: it draws by touch. | CrossPlay |
| **PET**         | A companion that grows with the minutes you read, with care, games, decorations and past generations. From CrossNext. Only in the pet and both images, and it needs its art on the card; see [Art for Reading Quest and PET](#art-for-reading-quest-and-pet). | CrossNext |
| **Wallpaper Finder** | A random e-ink wallpaper from a few free wallpaper sites you can turn on or off. SAVE keeps it in `/sleep/` for the Custom sleep screen; NEXT shows another. See [docs/apps/wallfind.md](docs/apps/wallfind.md). | CrossRetro |
| **Bible** | SWORD Bible modules you copy to `/Bible/` on the card, read a chapter at a time. Books, chapters and verses as big tiles, so John 3:16 is three taps; it reopens where you stopped, and BIBLES switches translation at the same verse. Nothing is downloaded. See [docs/apps/bible.md](docs/apps/bible.md). | CrossRetro |

Eleven of the games play over **PLAY NEARBY**: Chess, Checkers, Four in a
Row, Five Dice, Knucklebones, Fleet Hunt, Camel Market, Seashore, Go, Hex and Mahjong. Put
two devices next to each other and they find one another: no pairing, no room
code, no internet. Seven of the kids games play nearby too: Memory, Go Fish,
Old Maid, War, Snakes & Ladders, Dots & Boxes and Nim.

## The details

### GB Emulator (Game Boy)

Put your own `.gb` and `.gbc` files in **`/Games/GB/`** on the SD card (the web
portal and LocalSend can put them there). The picture is 160x144 at 3x in
portrait with a touch D-pad and A/B below; the side keys are A and B. Colour
games are dithered.

Each game keeps two saves beside the ROM: **SAVE** (`.sav`, the file other
emulators read), written when you save, quit or the device sleeps, and
**AUTO-SAVE** (`.auto.sav`), written every minute and on a crash. If they
differ, opening the game asks which to continue. A save cut off by a power
loss is recovered from its `.tmp` or `.bak`.

The panel takes about 680 ms a refresh, so the emulator runs at full speed and
the screen shows what it can. **Turbo** drives the panel harder for roughly two
to three times the pictures a second:

> **Turbo drives the screen outside its normal limits. It may shorten the
> screen's life. Use it for games only.**

It is off by default, warns once, works only on the panel it was validated on
(UC8279 variant 0x68), applies only on the game screen, and is reset at every
way out, including sleep, a crash and every boot.

Emulation is **Peanut-GB** and **Walnut-CGB** (Game Boy Color), unmodified; the
app is ported from **Ink-boy**.

### A2 Emulator (Apple II)

An Apple II+ with 64KB and a Disk II, for the turn-based games of the late 70s
and 80s: text adventures, strategy, simulations, BASIC. Put `.dsk`, `.do`,
`.po`, `.nib` or `.d13` disk images in **`/Games/Apple2/`** (one folder level
deep is read too, up to 512 disks).

**It needs your own ROM dumps** in the same folder, since Apple's are
copyrighted: any 12KB (or 16KB) `.rom` is the Apple II+ ROM, any 256-byte `.rom`
the Disk II boot ROM, names don't matter. With only the 12KB ROM, **APPLESOFT
BASIC** still works at the `]` prompt.

The picture fills the width with a touch keyboard below (SYM for punctuation,
ESC, CTRL, the arrows, RETURN); the side keys are SPACE and RETURN. The screen
refreshes only when the picture changes, and a disk loads at full speed.
Quitting or sleeping saves the whole machine beside the disk (`OREGON.a2s`), and
the menu has SWAP DISK, RESET, RESTART and END GAME. Copy-protected originals
are not supported.

Flux captures (`.a2r`) are converted on a computer first:
`python3 tools_local/apple2/a2r2disk.py "Oregon Trail.zip"`.

The emulator is CrossRetro's own.

### Text adventures (Z-machine)

**Text Adventure** plays Infocom-style stories (`.z3`, `.z5`, `.z8` and `.dat`)
from **`/Games/ZMachine/`**. The transcript scrolls in the reader font, a tap
opens the keyboard, and chips run LOOK, INV, the directions, WAIT and AGAIN.
SAVE and RESTORE write Quetzal files beside the story, and it autosaves when you
leave. [docs/apps/zmachine.md](docs/apps/zmachine.md) has the details.

### Games for young children

**Matching Pairs**, **Go Fish**, **Old Maid**, **War**, **Snakes & Ladders**, **Dots &
Boxes**, **Nim**, **Mazes**, **Dot to Dot**, **Colouring**, a **Jigsaw** of any
picture and **Night Lights**. Each has three levels; the two-player ones play
against the device, by passing it across, or on two devices.
[docs/apps/kids.md](docs/apps/kids.md).

### Bible

Reads SWORD modules (the format AndBible, Xiphos and BibleTime use) copied into
**`/Bible/`**: every versification, compressed and locked modules. Books,
chapters and verses are big tiles, so John 3:16 is three taps, and BIBLES
switches translation at the same verse. Nothing is downloaded.
[docs/apps/bible.md](docs/apps/bible.md).

### LocalSend

**File Transfer** also receives from the free [LocalSend](https://localsend.org)
app. Open File Transfer, join a network, and the device shows up in LocalSend's
Send tab; it asks before accepting. `.gb` and `.gbc` files go to `/Games/GB/`,
everything else to the root of the card. It listens only while that screen is
open, over plain HTTP, so use a network you trust. Not yet tried on a device
against the app.

### Gamepads

**Bluetooth LE pads only**: the ESP32-S3 has no Bluetooth Classic, so pads like
the 8BitDo Zero 2 can never be found. The Stadia controller (hold Y + Stadia
for two seconds) and Xbox Wireless controllers on firmware 5.x are BLE. Any pad
is read from its own HID descriptor, and a "press the button for A" screen maps
the rest. Not yet tried with a real pad.

### Reading Quest and PET

Two reading companions from CrossNext: a role-playing campaign you advance by
reading, and a pet that grows with the minutes you read. Their art lives on the
SD card. The first time you open one, **DOWNLOAD** fetches it from this
repository's [art release](https://github.com/hakarune/CrossRetro/releases/tag/art-2)
(about 8 MB and 2 MB), or copy it yourself into `/apps/reading-adventure-v2/`
and `/apps/pet-v2/` ([docs/apps/reading-quest.md](docs/apps/reading-quest.md)).

### Hidden games

**Toy Battle** and **Underhand** are in the source but off the shelf to save
flash. Each comes back by restoring its row and `#include` in
`src/apps_local/Shelf.cpp`.

## What it does over the network

Most of the shelf never touches the network. Of the parts that do:

- **Nothing reports home.** There is no device report, heartbeat or usage
  counting. Requests carry only the firmware version as their user agent.
- **Reading-position sync has no default server.** It stays off until you type
  a KOSync server's address. Whoever runs that server sees your username, which
  books you read and how far, and your IP address, so a self-hosted one is the
  private choice.
- **Study sync has no default server either.** Put the address of your own
  `server/study-bridge` in `/study/bridge.txt` to turn it on.
- **Four Groups, Five Letters and Trivia**
  fetch what you ask them for, when you ask. Four Groups downloads the
  published puzzle archive in one go when you press the button for it, from a
  GitHub mirror rather than from the New York Times, and no build here ships
  any of the puzzles. Five Letters does the same from another mirror, and asks the New
  York Times itself only for the day or two that mirror has not caught up with,
  never for a day after today. Trivia asks
  [Open Trivia DB](https://opentdb.com) for about a thousand questions and
  keeps them on the card, unless you copy your own `pack.dat` into `/trivia`
  or name your own pack folder in `/trivia/source.txt`.
- **Articles linked from RSS are read on the device.** The
  page is fetched from its own site and the article pulled out of it, so no
  one in the middle learns what you read. If you want a stronger extractor
  you can opt in by putting its URL prefix (for example `https://r.jina.ai/`)
  in `/.crosspoint/reader-service.txt`. Jina AI / Elastic sees your real
  public IP address alongside the exact URL of every article you open.
- **SEND A LINK uses Bluetooth, not a server.** The
  [send-a-link page](https://hakarune.github.io/CrossRetro/link/) is a plain
  file on GitHub Pages; the address you type goes from your browser straight
  to the reader, which listens only while its SEND A LINK screen is open.
- **Pictures in RSS posts** are fetched from wherever the post points, only
  when you tap PICTURES.
- **File Transfer answers LocalSend on the local network** while its screen
  is open: it announces the device's player name by multicast on
  224.0.0.167:53317 and accepts files only after you press Accept. Nothing
  leaves the device, and nothing listens once you close the screen.
- **Reading Quest's and PET's art** is downloaded from this repository's
  GitHub release only when you tap DOWNLOAD on the app's art-missing screen.
  GitHub sees your IP address and which files you fetch; nothing else is sent.
- **Developer Mode is off** until you turn it on. While it is on the device
  will not deep-sleep, and the panel says so.

## What has been tested

Every logic layer (the emulator cores, the games' rules, the HID parser, the
panel-driver register writes) is host-tested on every push, and every screen is
drawn and measured by the screen tests. The X4 Pro images run on a real device
and update over the air. Not yet checked on hardware: Turbo, gamepads,
LocalSend against the app, and the X4 edition, which builds but has not run on
an X4. [CHECKPOINTS.md](CHECKPOINTS.md) is the hardware test plan and
[docs/crossretro/changes.md](docs/crossretro/changes.md) the record of every
change.

## Build it

```bash
git clone --recursive https://github.com/hakarune/CrossRetro.git
cd CrossRetro
git submodule update --init --recursive   # freeink-sdk, and nothing builds without it
pio run -e x4pro                          # the X4 Pro firmware (Reading Quest image)
pio run -e x4pro_pet                      # or x4pro_plain, x4pro_both: the other images
pio run -e x4_quest                       # the X4 edition (or x4_pet, x4_plain, x4_both)
./scripts_local/check.sh                  # host tests and the device builds
```

You don't have to build to get an image: GitHub builds all eight on every push,
and a `v` tag publishes them as a release
([docs/crossretro/releasing.md](docs/crossretro/releasing.md)). Always name an
environment: a bare `pio run` builds upstream's `[env:default]`, not the X4
edition.

- [docs/crossretro/building.md](docs/crossretro/building.md): toolchains, and
  which test suites run where.
- [docs/contributing/](docs/contributing/): prerequisites, hooks, what CI checks.
- [docs/building-apps.md](docs/building-apps.md) and [docs/shelf.md](docs/shelf.md):
  how an app is put together. The apps live in `src/apps_local/`, which keeps
  upstream merges close to conflict-free.
- [docs/README.md](docs/README.md): the index of the rest.

## Upstreams

CrossRetro is a fork of [**CrossPlay**](https://github.com/ma-r-s/crossplay),
itself a fork of
[**CrossPoint Reader**](https://github.com/crosspoint-reader/crosspoint-reader),
on the [FreeInk SDK](https://freeink.org/). It merges from both. Issues about
the reader and CrossPlay's games belong upstream; CrossRetro's own are the
emulators, the gamepad, Turbo, the games and apps it added, the X4 edition and
the privacy changes. If GitHub offers to open a pull request to CrossPlay after
you push to this fork, dismiss it.

Before merging from an upstream, read [UPDATING.md](UPDATING.md) (what must
stay removed or changed) and
[docs/crossretro/upstreams.md](docs/crossretro/upstreams.md) (the commands).
`host-tests/forkguard` fails if a merge brings a removed app or server back.
CrossPlay's own site, [crossplay.ma-r-s.com](https://crossplay.ma-r-s.com),
runs CrossPlay (not CrossRetro) in the browser.

## Credit and licence

**CrossRetro is free software under the GNU GPL, version 3 or later**
([LICENSE](LICENSE)): you may use, study, change and share it, and anything
you distribute that is built from it must be shared under the same terms, with
its source. The code it builds on from CrossPoint and CrossPlay stays under
their MIT licence, whose notice is kept in
[licenses/MIT-CrossPoint-CrossPlay.txt](licenses/MIT-CrossPoint-CrossPlay.txt);
[licenses/README.md](licenses/README.md) has the full picture, library by
library. The built firmware was already GPLv3 before the switch, because it
links wolfSSL.

This repository is a GitHub fork
of [ma-r-s/crossplay](https://github.com/ma-r-s/crossplay), which is itself a
fork of
[crosspoint-reader/crosspoint-reader](https://github.com/crosspoint-reader/crosspoint-reader);
it shares both their commit histories and merges from them rather than
re-implementing anything. It stands on CrossPlay (by ma-r-s), CrossPoint
(Dave Allie and its contributors) and the [FreeInk SDK](https://freeink.org/).
CrossRetro is an independent fork: none of those projects runs or endorses it,
and CrossRetro uses none of their servers.

Flashcards, Reading Quest, Doubling Tiles, Flip Discs, The Intercept, Home's Carousel,
Framed and Bookshelf styles and Study's long-card paging are ported from
**CrossNext** by manuelx900
([manuelx900/CrossNext](https://github.com/manuelx900/CrossNext), MIT). CrossPoint's own README is kept at
[docs/crosspoint-readme.md](docs/crosspoint-readme.md).

The Game Boy app is a port of **Ink-boy** by thebitsworld
([hellominecraft913-dev/Ink-boy](https://github.com/hellominecraft913-dev/Ink-boy),
MIT): its activity, its game library and its CGB dithering are adapted from it,
and the two emulator cores it vendors came into this tree through it.
Those cores are **Peanut-GB** by Mahyar Koshkouei
([deltabeard/Peanut-GB](https://github.com/deltabeard/Peanut-GB), MIT) and
**Walnut-CGB** by Mr. Paul ([Mr-PauI](https://github.com/Mr-PauI), MIT), both
vendored unmodified. CrossRetro ships no ROMs; the app plays your own dumps from
`/Games/GB/` on the card.

The Bible app reads [SWORD](https://www.crosswire.org/sword/) modules
(CrossWire's format) with CrossRetro's own code; its verse-numbering tables are
generated from [PySword](https://gitlab.com/tgc-dk/pysword)'s (MIT). No Bible
text is in the firmware: the modules are your own, from CrossWire, eBible.org
or the Bible app you already use.

The Apple II emulator is CrossRetro's own (GPL-3.0-or-later): the 6502, the
memory map, the Disk II and the 5x7 text font were written for it, and no
Apple code or character ROM is in the firmware. It needs your own ROM dumps in
`/Games/Apple2/`.

Trivia questions fetched on the device come from
[Open Trivia DB](https://opentdb.com), [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
Four Groups plays the New York Times' Connections puzzles, which are
the Times'; no build here ships any of them, and the archive is
fetched, when you ask for it, from the community mirror at
[Eyefyre/NYT-Connections-Answers](https://github.com/Eyefyre/NYT-Connections-Answers).
Five Letters uses Wordle's answers and list of accepted guesses, the New York Times' too;
again none are shipped, and they are fetched, when you ask, from
[mfilej/wrdl](https://github.com/mfilej/wrdl) and, for the newest days, from
the Times' own daily answer.
Trivia's full pack, when you build it yourself, comes from the community
[Jeopardy! clue dataset](https://github.com/jwolle1/jeopardy_clue_dataset).
Wikipedia articles are the Wikipedia contributors' (CC BY-SA 4.0), from a
[Kiwix](https://www.kiwix.org/) ZIM file you download.
Mahjong's tile faces are reduced from
[FluffyStuff/riichi-mahjong-tiles](https://github.com/FluffyStuff/riichi-mahjong-tiles)
(public domain, CC0). File Transfer speaks the
[LocalSend](https://localsend.org) protocol (MIT) with CrossRetro's own code.
Underhand's cards are the text of Underhand (Spoopy Squad, Cornell GDIAC, 2017),
used with its authors' permission; none of its art or sound is.
Type is Jersey 25 and Instrument Serif, both SIL OFL. The Calculator's
arithmetic is IBM's [decNumber](https://speleotrove.com/decimal/decnumber.html),
under the ICU License (ICU 1.8.1 and later), vendored at `lib/decNumber` with
its notice; it is there so the calculator answers 0.1 + 0.2 - 0.3 with zero,
which a binary one cannot.

The games and apps have names of their own. Where this README or the source
names a published game or a machine (Game Boy, Apple II), that name is its
owner's trademark, used only to say what a thing plays or grew out of; game
mechanics are not copyrightable. Seashore follows Sea Salt & Paper, designed by
Bruno Cathala and Theo Riviere and published by Bombyx. Toy Battle, in the
source but not on the shelf, was designed by Paolo Mori and Alessandro Zucchini
and is published by Repos Production. CrossRetro is not affiliated with,
endorsed by or sponsored by any of their owners.

Every third-party notice in one place, including what is knowingly outstanding:
[THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md). To report a security problem,
[SECURITY.md](SECURITY.md).

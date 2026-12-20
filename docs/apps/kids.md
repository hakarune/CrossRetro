# The kids games

Twelve games for young children, written for a six-year-old who said the shelf
did not have enough fun games on it. Big pictures, few words, and every one
with three levels.

| Game | Level changes | Players |
| --- | --- | --- |
| **Memory** | 6, 8 or 15 pairs; the device remembers 15%, 50% or 85% of what it sees | device, pass and play, nearby |
| **Go Fish** | how much the device remembers of what you asked for | device, pass and play (hands hidden), nearby |
| **Old Maid** | 6, 9 or 12 pairs, so the game is short or long | device, pass and play (hands hidden), nearby |
| **War** | 20, 30 or 40 cards, and 30, 60 or 100 turns before whoever has more wins | device, pass and play, nearby |
| **Snakes & Ladders** | a 6x6, 8x8 or 10x10 board, each with fixed snakes and ladders | device, pass and play, nearby |
| **Dots & Boxes** | 3x3, 4x4 or 5x5 boxes, and how careful the device is | device, pass and play, nearby |
| **Nim** | the size of the rows, and how often the device plays perfectly (never, half the time, always) | device, pass and play, nearby |
| **Mazes** | 5x7, 8x11 or 11x15 squares | one player |
| **Dot to Dot** | 10, 20 or 40 dots | one player |
| **Colouring** | pictures with a few big spaces, or many small ones | one player |
| **Jigsaw** | 6, 12 or 24 pieces; a faint picture to help on the first two | one player |
| **Night Lights** | 3x3, 4x4 or 5x5 windows, and how jumbled they start | one player |

The level is remembered per game in `/.crosspoint/kids.lvl`.

They are in every image except the X4's `x4-both` (Reading Quest and PET
together), which has no flash left for them; `CROSSRETRO_APP_KIDS=0` takes
them off the shelf there. Like every game on the X4 they need touch, which
the X4 does not have yet.

## How the levels were checked

`host-tests/kids` plays the device against itself thousands of times and
fails if a level stops being a different strength. Against a middling
player the device wins:

- **Memory**: 5%, 41% and 77% of games.
- **Dots & Boxes**: 0% on EASY and 74% on HARD.
- **Nim**: HARD wins every game it starts. The rows are always dealt so the
  first player can win, so a child who finds the trick can always beat it.
- **Go Fish** is mostly luck. Remembering what you asked for is worth only a
  few games in a hundred (35% on EASY, 39% on HARD), and EASY also forgets
  what you just said you did not have.

Old Maid, War and Snakes & Ladders have no decisions to make, so their level
is how long the game lasts.

## Playing together

The seven two-player games have the same menu: **PLAY** against the device,
**PASS AND PLAY** for two children on one device, and **PLAY NEARBY** for two
devices side by side. In Go Fish and Old Maid, pass and play shows a "pass the
device, no peeking" screen between turns, so neither child sees the other's
hand. Over the link, whoever goes first deals, and the whole game travels from
one device to the other at the end of each turn.

## The pictures

The card faces, card backs and colouring pages are the owner's own art, from
two of their projects: **card-corner** (MIT), a children's card game app, and
**childsplay-modern** (GPL-3.0), a set of matching games. Each picture was
tested at 1 bit. A plain threshold read better than dithering at every size,
and the hand-drawn outlines read far better than the old Childsplay PNGs,
which were left out.

`tools_local/kids/gen_kids_art.py --prepare` renders the chosen SVGs into
`assets_local/kids/` with Inkscape; a plain run turns those into
`src/apps_local/kids/KidsArtData.h`:

- 40 card pictures at 80x80;
- three card backs and the Old Maid card;
- twelve 200x200 outline pictures for Dot to Dot, Colouring and the Jigsaw,
  run-length coded, each with 40 points traced round its outline for
  the dots.

That is about 51 KB of flash in all. Colouring stores each fill as the point
tapped and a shade, and finds the space again by flood fill whenever the page
is drawn, so a page costs a few bytes per fill instead of a second copy of
the picture.

## The jigsaw's pictures

Before each puzzle the jigsaw asks for a picture: first the BMPs in
`/puzzles` on the card (the folder is made the first time the game is
opened), then the wallpapers in `/sleep`, then the twelve built-in pictures,
so there is always something to play. Any size of BMP works. The picture is
cropped to no taller than 3 by 4 (a 480x800 wallpaper loses 80 pixels off
the top and the bottom), scaled to the board as it is read, one row at a
time, and dithered to black and white; only the board-sized copy is kept, a
little over 20 KB. Bold pictures with big shapes make the best puzzles.

Every inside edge gets one round tab, poking into one piece or the other at
random, so no two puzzles cut alike. Tap a piece in the tray under the board,
then tap where it goes; a piece only goes in its own place. The tray shows 6,
8 or 10 pieces; **MORE PIECES** (or the side keys) shows the rest.

## Source

`src/apps_local/kids/`: `KidsActivity` holds the menu, levels, pass and play,
the link and the result screen for all twelve games. Each game has a
`<Name>Core.h` with its rules (freestanding, tested on the host) and a
`<Name>Activity` that only draws its board and reads its taps.

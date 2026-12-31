# Taking updates

[Back to the documents](../README.md)

CrossRetro is CrossDeck plus emulators, and CrossDeck is CrossPoint plus its own work. So
updates come **from CrossDeck**, which has already taken what it wants from CrossPoint and
the SDK. Nothing is merged from CrossPoint directly.

| From | How | How often |
| --- | --- | --- |
| [CrossDeck](https://github.com/hakarune/CrossDeck) | merge the tag of a release | each CrossDeck release worth having |
| [CrossPoint](https://github.com/crosspoint-reader/crosspoint-reader) | not directly: through CrossDeck | |
| [the SDK](https://github.com/hakarune/freeink-sdk), branch `crossdeck` | the commit CrossDeck's release names | with it |
| [Peanut-GB](https://github.com/deltabeard/Peanut-GB), Walnut-CGB | copy the new header over the old one | when a fix matters |
| CrossRetro 1 | what 2 kept is in `src/apps_local/`; the rest is at tag `v1.25.0` | never |

## A new CrossDeck

Once, to add it: `git remote add crossdeck https://github.com/hakarune/CrossDeck.git`

1. Look at what is new. `[crossdeck] version` in `platformio.ini` says which one is in:

   ```sh
   git fetch crossdeck --tags
   git log --oneline 1.14.0..1.15.0
   ```

2. Merge the release on a branch of its own:

   ```sh
   git switch -c update/crossdeck-1.15.0 crossretro/main
   git merge 1.15.0
   git submodule update --init --recursive
   ```

3. Solve the conflicts. They should only be in files that [files.md](files.md) or
   [README.md](README.md#where-it-differs-from-crossdeck) name; those pages say what
   CrossRetro needs there. In these, always the same side wins:

   | File | Keep |
   | --- | --- |
   | `README.md`, `docs/README.md`, `CONTRIBUTING.md`, `docs/screenshots/README.md`, `.github/ISSUE_TEMPLATE/`, `partitions.csv` | CrossRetro's |
   | `docs/crossdeck/`, `docs/runtime/`, `runtime/`, `src/activities/deck/` | CrossDeck's |
   | `CHANGELOG.md` | both: CrossDeck's new part goes below the line that says so |
   | `USER_GUIDE.md` | both: CrossDeck's new text, with CrossRetro's name |
   | `platformio.ini` | CrossDeck's new `[crossdeck] version`, CrossRetro's `[crossretro] version` |
   | `freeink-sdk` | CrossDeck's commit |

4. **Numbers that are saved.** `HOME_GAMES` in `src/CrossPointSettings.h`, and `ResumeGame`,
   `TopGames` and `GameMedals` in `src/components/SleepWidgets.h`, are saved as numbers in the
   settings. If CrossDeck added a home screen or a widget, it took the same number. Leave
   CrossRetro's where they are and put CrossDeck's after them.
5. Check it: `python scripts/check_upstream.py` says 0 problems, all three readers build, and
   the [tests](building.md#tests) pass. Then try a game, a book and an app from the store.
6. Merge the branch into `crossretro/main` and [release it](building.md#releasing).

**The clean-room rule comes along.** CrossDeck's app runtime is written without Dessen's
code. Read [the rule](../crossdeck/clean-room.md) before you touch `runtime/` or
`src/activities/deck/`, and never merge CrossPoint's `develop`: since its commit `a7821a29`
it contains Dessen, which has no licence.

### If CrossDeck ever merges all of CrossPoint

CrossRetro 1 had merged CrossPoint up to `82bb8a3c`, ten commits further than CrossDeck. Its
history is part of `crossretro/main`, but its files are not. Git therefore believes those ten
commits are here already, and would leave their changes out without a word. As long as
CrossDeck takes CrossPoint's fixes one by one, as it does now, this does not matter. Should it
merge past `82bb8a3c` one day, compare afterwards:

```sh
git diff <the CrossDeck release> -- lib src
```

Whatever shows there and is not CrossRetro's own has to be taken from CrossDeck by hand.

## The Game Boy cores

`lib/PeanutGB/src/peanut_gb.h` and `lib/WalnutCGB/src/walnut_cgb.h` are the originals,
unchanged, and stay so: what CrossRetro needs is in `src/apps_local/gameboy/core/`. Copy the new
header over the old one, keep the licence at its top, run
`bash host-tests/gameboy/run.sh`, and play a game of each kind.

## The SDK

CrossRetro uses the commit CrossDeck does. A change it needs for itself goes to the branch
`crossdeck` of [the fork](https://github.com/hakarune/freeink-sdk) first, so that both have it.
Push that before the commit here that points at it.

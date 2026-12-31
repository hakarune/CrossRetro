# Documents

[Back to CrossRetro](../README.md)

CrossRetro is [CrossDeck](https://github.com/hakarune/CrossDeck) with emulators built in.
Pages in `crossdeck/` and `runtime/` are CrossDeck's: they say CrossDeck and are true here
too, unless a page in `crossretro/` says otherwise.

## Using it

| Page | What |
| --- | --- |
| [User guide](../USER_GUIDE.md) | everything on the reader: controls, screens, settings, reading, emulators |
| [Every screen, in pictures](screenshots/README.md) | the emulators, the gaming home and everything else |
| [Emulators, gamepads and Turbo](../USER_GUIDE.md#311-the-emulators) | which files they play, and where to put them |
| [Play stats and medals](../USER_GUIDE.md#312-play-stats-and-medals) | what counts, and where it is kept |
| [Coming from CrossRetro 1](../USER_GUIDE.md#313-coming-from-crossretro-1) | what stays and what moved |
| [Home screens, stats and medals](crossdeck/home-screens.md) | Simple, Reading and Bookshelf |
| [Guide to the apps](https://hakarune.github.io/CrossDeck-apps/guide.html) | how each app and game works |
| [Wallpapers](crossdeck/wallpapers.md) | which picture the sleep screen shows |
| [Widgets](crossdeck/widgets.md) | the sleep screen of reading numbers, a clock or a note |
| [Refresh modes](crossdeck/refresh-modes.md) | Super, Fast, Normal, Pristine, and Turbo |
| [Controls](controls.md) | buttons, taps and gestures |
| [Fonts](sd-card-fonts.md), [dictionaries](dictionary.md), [focus reading](focus-reading.md) | reading extras |

## Getting books onto the reader

| Page | What |
| --- | --- |
| [In a browser, over Wi-Fi](webserver.md) | the reader's own web page, WebDAV, and Calibre |
| [LocalSend](crossdeck/localsend.md) | from the LocalSend app on a phone or computer |
| [Bluetooth](crossdeck/bluetooth-transfer.md) | without Wi-Fi |
| [Where books go](../USER_GUIDE.md#354-where-books-go) | which folder each way uses |

## When something is wrong

| Page | What |
| --- | --- |
| [Troubleshooting](../USER_GUIDE.md#7-troubleshooting-issues--escaping-bootloop) | crashes, and a reader that keeps restarting |
| [Wi-Fi troubleshooting](troubleshooting.md) | the web page does not open, uploads fail |
| [Known limits](crossretro/status.md#known-limits) | of the emulators |
| [Known issues](crossdeck/status.md#known-issues) | of the rest |
| [Reviving a bricked reader](fix-bricked-xteink.md) | the last resort, with a flash programmer |

## Making apps and plugins

| Page | What |
| --- | --- |
| [Writing apps](runtime/writing-apps.md) | start here |
| [The app runtime](runtime/spec.md) | the contract between an app and the reader |
| [The store](crossdeck/app-store.md) | catalogs, packages and icons; host your own |
| [SD card plugins](sd-plugins.md), [plugin events](plugin-events.md) | CrossPoint's plugins |

## Working on CrossRetro

| Page | What |
| --- | --- |
| [Contributing](../CONTRIBUTING.md) | where to begin |
| [Building](crossretro/building.md) | building, testing, and making a release |
| [Taking updates](crossretro/updating.md) | a new CrossDeck, SDK or emulator core |
| [How it differs from CrossDeck](crossretro/README.md) | the emulators, the play history, the changes |
| [Every file that differs](crossretro/files.md) | the list `scripts/check_upstream.py` checks |
| [What has been tried](crossretro/status.md) | and what nobody has tried on a real reader |
| [Changelog](../CHANGELOG.md) | what changed in each version |

## CrossDeck's pages for developers

| Page | What |
| --- | --- |
| [The clean-room rule](crossdeck/clean-room.md) | **before you work on the app runtime** |
| [Building CrossDeck](crossdeck/building.md) | its flags, folders and runtime tests |
| [What it changes in CrossPoint](crossdeck/upstream.md) | every file that differs |
| [Status](crossdeck/status.md), [roadmap](crossdeck/roadmap.md) | where CrossDeck stands, and what may come |
| [Tests on a reader](crossdeck/device-tests.md) | what nobody has tried on a real one |
| [Speed](crossdeck/speed.md) | how it is measured |
| [Runtime build log](runtime/build-log.md) | the record behind the clean-room rule |

## CrossPoint's own pages

These come from CrossPoint and are still true here. Where one says CrossPoint, read
CrossRetro, except for its website, its services and its rules.

| Page | What |
| --- | --- |
| [Architecture and code](contributing/README.md) | how the code is laid out, touch screens, debugging |
| [Activities](activity-manager.md) | how screens open, close and return results |
| [Web endpoints](webserver-endpoints.md) | the web server's addresses, for scripts |
| [File formats](file-formats.md) | what is in `.crosspoint` on the card |
| [Languages](i18n.md), [translators](translators.md), [hyphenation](hyphenation-trie-format.md) | texts |
| [CrossPoint's README, scope, roadmap and governance](crosspoint/README.md) | about CrossPoint, not CrossRetro: [scope](crosspoint/SCOPE.md), [roadmap](crosspoint/ROADMAP.md), [governance](crosspoint/GOVERNANCE.md), [comparison with the stock firmware](crosspoint/comparison.md) |

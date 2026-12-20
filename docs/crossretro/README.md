# CrossRetro

Game Boy and Apple II emulators, a Z-machine, a SWORD Bible reader, more
games, BLE gamepad support and a Turbo refresh mode for the Xteink X4 Pro, and
an edition for the original X4, on top of CrossPlay, on top of CrossPoint
Reader.

These files are CrossRetro's own documentation. Everything else in `docs/`
is inherited and describes the reader.

| File | Read it when |
| --- | --- |
| [building.md](building.md) | setting up a machine, running the gate, flashing |
| [releasing.md](releasing.md) | the eight images (four per device), versions, what GitHub builds, publishing a release or the art |
| [x4-plan.md](x4-plan.md) | the X4 edition: what it leaves out and its memory budget |
| [../../UPDATING.md](../../UPDATING.md) | **before any upstream merge**: what was removed, changed and kept |
| [upstreams.md](upstreams.md) | the merge mechanics, or asking who wrote something |
| [changes.md](changes.md) | finding out what this fork did and did not do |
| [agents.md](agents.md) | before letting an AI assistant edit this tree |

And at the tree root:

| File | What |
| --- | --- |
| [PLAN.md](../../PLAN.md) | the original brief, kept as written |
| [PROGRESS.md](../../PROGRESS.md) | per-item status and everything deferred to a build machine |
| [CHECKPOINTS.md](../../CHECKPOINTS.md) | the hardware checklist, in flashing order |
| [THIRD-PARTY-NOTICES.md](../../THIRD-PARTY-NOTICES.md) | licences and attribution |
| [LOCAL_SCOPE.md](../../LOCAL_SCOPE.md) | what this fork owns, overriding `SCOPE.md` |

## Four things worth knowing immediately

1. **CrossRetro is finished:** since 1.24.0 it gets only important fixes and
   upstream merges, no new apps, because both images are nearly full. The X4
   Pro images run on the author's device; the X4 edition has never run on
   hardware. It builds on Windows (see building.md). Everything freestanding
   is host-tested, and every screen is drawn and measured by `host-tests/ui`
   on every push; CHECKPOINTS.md lists the hardware checks still to do.
2. **Turbo drives the panel outside its rated limits** and may shorten the
   screen's life. It is off by default, resets to off at every boot, arms only
   on the emulator screen, and refuses any panel but the one it was validated
   against.
3. **Ink-boy did not write the emulation.** Peanut-GB (Mahyar Koshkouei) is the
   origin, with Walnut-CGB (Mr. Paul) adding colour and parts from SameBoy
   (Lior Halphon). Ink-boy is where they reached this tree from.
   See [upstreams.md](upstreams.md).
4. **CrossRetro is local and private first.** It removed CrossPlay's apps and
   hooks that talked to its author's servers and every default server address.
   [UPDATING.md](../../UPDATING.md) lists them; `host-tests/forkguard` keeps
   them out.

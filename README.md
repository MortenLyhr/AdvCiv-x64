# AdvCiv 1.13 for OpenCiv4 (64-bit game core)

An unofficial 64-bit port of the game core (`CvGameCoreDLL`) of [Advanced Civ](https://forums.civfanatics.com/resources/advanced-civ.26111/) for [OpenCiv4](https://github.com/bssth/openciv4), the open-source engine that runs Civilization IV: Beyond the Sword from your own copy of the game.

**This is not the mod.** Only the core's source and builds are here. AdvCiv's own files (Python, XML, art, manual) come from [its author's repository](https://github.com/f1rpo/AdvCiv).

## Credits

- **AdvCiv** is by **f1rpo**, who has no objection to this port ([forum thread, post 1,792](https://forums.civfanatics.com/threads/advanced-civ.614217/)).
- It builds on **K-Mod** by **karadoc**, **BBAI** (Better BtS AI) by **jdog5000** and others, and the **BUG Mod** by the **BUG modders**. AdvCiv's manual names more people.
- The game core itself is based on the Beyond the Sword SDK that Firaxis Games published for modders.

Please report faults of this port here, not to AdvCiv's author.

## Licence

AdvCiv as a whole has no stated licence, and this repository does not add one: the rights stay with the people above. If you are one of them and want something changed or taken down, please open an issue.

## What was changed

The first commit is the source of AdvCiv 1.13 (`f1rpo/AdvCiv` at `1951051b5`), without `SelfMod.cpp` and `SelfMod.h`, which are for the original program and have no use here. A script also left out some comments and a few lines of code that dealt with the original program, unread, to keep OpenCiv4's clean-room rule; the gaps are marked `// openciv4`. So comments are missing here that the author wrote: read AdvCiv's own source for those. The commits after it are the port:

- 64-bit builds with clang and MSVC, and the function names the engine calls (`OC4Exports.cpp`, `CvGameCoreDLL-x64.def`).
- The same game on every system: order among equals, overflow, two reads past the end of an array.
- Counts in saves are 4 bytes, as in the 32-bit core.
- f1rpo's fix for network games with Random Events, from AdvCiv's 1.14 branch (`2227e5108`).
- AdvCiv's shortcut that skips the checksum in single-player is off, so that games can be compared.

The rules and the AI are meant to be AdvCiv's, unchanged. Where AdvCiv leaves the order of equals to the compiler, this port may choose otherwise than the 32-bit core.

## State

| System | State |
|---|---|
| macOS (Apple Silicon) | 200 turns played by themselves, two-player network game of 90 turns, saves |
| Windows x64 | The same checksum as macOS every turn for 200 turns, saves both ways |
| Linux x64 | The same checksum as macOS every turn for 100 turns; saves and network games not tried |

Not compared with a save from the 32-bit AdvCiv.

## Building

```bash
tools/package.sh <openciv4-dll checkout> <Python 2.7 folder> <pybind11 2.9.2 folder> dist
```

This is for macOS and Linux. `.github/workflows/release.yml` has the Windows steps, and names the commit of [openciv4-dll](https://github.com/bssth/openciv4-dll) to use. It builds and checks each push to `x64`; a tag `v*` also makes a draft release.

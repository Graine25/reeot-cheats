# Cheats

A mod for EdgeOfTimeRecomp's 2.0 update. Each cheat has its own switch in **Options > Mods**, and
all are off at first.

- Infinite Health
- Endless Ability
- One-Hit Kills
- No QTE Fails
- Free Upgrades
- All Suits
- Pick-Up Magnet
- Quick Paradox
- Game Speed

## Install

Put the folder `reeot_cheats` from the [latest release](../../releases/latest) into the folder `mods` of the game.

## Build

```powershell
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

To learn how it works, or to add a cheat, begin with [src/cheats.h](src/cheats.h).

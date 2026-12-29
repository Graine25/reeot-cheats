# Cheats

A mod for EdgeOfTimeRecomp's 2.0 update. Each cheat has its own setting in **Options > Mods**, and all are off at first.

- Infinite Health
- Endless Ability
- One-Hit Kills
- Combo Time
- No QTE Fails
- No Keys Needed
- Free Upgrades
- All Suits
- Pick-Up Magnet
- Quick Paradox
- Game Speed

## Install

Put the folder `reeot_cheats` from the [latest release](../../releases/latest) into the folder `mods` of the game.

## Build

```powershell
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DREEOT_DIR=<source of the game>
cmake --build build
```

The mod is then in `build/mods/reeot_cheats`. [src/main.cpp](src/main.cpp) makes the pak from the code of
the mod, and the other files in [src](src) are the cheats.
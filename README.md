# Cheats

A mod for reeot, the PC version of *Spider-Man: Edge of Time*. Each cheat has its own switch in **Options > Mods**, and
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

Needs CMake, Ninja, a C++ compiler, LLVM and the source of reeot-ssse beside this folder, which is not public yet.

```powershell
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

To learn how it works, or to add a cheat, begin with [src/cheats.h](src/cheats.h).

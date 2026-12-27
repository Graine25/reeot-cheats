#---------------------------------------------------------------------------------------
# CMakeLists.txt
#
# Builds Cheats into the folder <build>/mods/reeot_cheats.
#
# WHAT HAPPENS IN A BUILD
#      src/*.cpp     clang makes one WebAssembly file of them: reeot_cheats.wasm
#      content/      mod.toml, and whatever else you put there
#      all together  reeot_pack writes reeot_cheats.pkz, with mod.toml beside it
#
#      reeot_pack stands on PKZLib, which knows the packages of the game.
#
# HOW TO USE IT
#      cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
#      cmake --build build
#
#      -DREEOT_DIR=<folder>       The source of the game with its modding kit
#      -DREEOT_MODS_DIR=<folder>  The folder `mods` of your game. Every build then copies
#                                 the mod there
#
# Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
#---------------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.25)
project(reeot_cheats LANGUAGES C CXX)

set(REEOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../reeot-ssse" CACHE PATH
    "The source of the game")
if (NOT EXISTS "${REEOT_DIR}/modding/CMakeLists.txt")
  message(FATAL_ERROR "Set REEOT_DIR to the source of the game, which has the modding kit")
endif ()
if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif ()

# The modding kit: its tools, the headers <reeot/...> and reeot_add_mod()
add_subdirectory("${REEOT_DIR}/modding" modding)

#---------------------------------------------------------------------------------------
# Name: reeot_add_mod()
# Desc: Makes a mod. The first word is its id, the same as in content/mod.toml. SOURCES
#       are all .cpp files, which are compiled as one. More options are at the top of
#       modding/cmake/ReeotMod.cmake.
#---------------------------------------------------------------------------------------
reeot_add_mod(
  reeot_cheats
  SOURCES
    src/settings.cpp
    src/hero.cpp
    src/upgrades.cpp
    src/enemies.cpp
    src/suits.cpp
    src/buttons.cpp
)

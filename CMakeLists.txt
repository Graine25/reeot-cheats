cmake_minimum_required(VERSION 3.25)
project(reeot_cheats LANGUAGES C CXX)

set(REEOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../reeot-ssse" CACHE PATH "The source of the game")

add_subdirectory("${REEOT_DIR}/modding" modding)

# The mod.toml of the finished mod has no comments
set(manifest "${CMAKE_BINARY_DIR}/mod.toml")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS content/mod.toml)
file(READ content/mod.toml text)
string(REGEX REPLACE "\n[ \t]*#[^\n]*" "" text "\n${text}")
string(STRIP "${text}" text)
file(CONFIGURE OUTPUT "${manifest}" CONTENT "@text@\n" @ONLY)

# The code of the mod -> reeot_cheats.pkz
add_executable(cheats src/main.cpp)
target_link_libraries(cheats PRIVATE reeot_mod_chunks)

reeot_add_mod(
  reeot_cheats
  SOURCES
    src/hero.cpp
    src/enemies.cpp
    src/combo.cpp
    src/doors.cpp
    src/buttons.cpp
    src/upgrades.cpp
    src/suits.cpp
    src/pick_ups.cpp
  EXTRA "${manifest}" .
  PACK cheats
)
# Cheats, a code mod for reeot.

cmake_minimum_required(VERSION 3.25)
project(reeot_cheats LANGUAGES C CXX)

set(REEOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../reeot-ssse" CACHE PATH "Folder of reeot-ssse")
if (NOT EXISTS "${REEOT_DIR}/modding/CMakeLists.txt")
  message(FATAL_ERROR "Set REEOT_DIR to the folder of reeot-ssse")
endif ()
if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif ()

add_subdirectory("${REEOT_DIR}/modding" modding)

reeot_add_mod(reeot_cheats SOURCES src/cheats.cpp)

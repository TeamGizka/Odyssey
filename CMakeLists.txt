cmake_minimum_required(VERSION 3.25)

# The game uses the static single-threaded C runtime (/ML); it is passed explicitly with the other compiler options.
set(CMAKE_MSVC_RUNTIME_LIBRARY "")
project(JadeEmpire LANGUAGES C CXX)

# Every compiler and linker option is spelled out by the platform settings; CMake's defaults are cleared.
foreach(lang C CXX)
  set(CMAKE_${lang}_FLAGS "")
  set(CMAKE_${lang}_FLAGS_RELEASE "")
  set(CMAKE_${lang}_STANDARD_LIBRARIES "")
endforeach()
set(CMAKE_EXE_LINKER_FLAGS "")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "")

find_package(Python3 REQUIRED COMPONENTS Interpreter)

include(cmake/platform/pc.cmake)

# How the functions of JadeEmpire.exe are laid out (README.md, "Build"):
#   JADE_LINK_ORDER   the linker places them in the order listed in cmake/order/jadeempire.txt (/ORDER)
#   JADE_KEEPER_FILL  the generated filler units decide which copy of identical functions is kept (scripts/keeperfill)
option(JADE_LINK_ORDER "Link the functions of JadeEmpire.exe in the order of cmake/order/jadeempire.txt" OFF)
option(JADE_KEEPER_FILL "Compile the generated filler units into JadeEmpire" ON)

include(cmake/JadeTargets.cmake)
include(cmake/KeeperFill.cmake)

add_subdirectory(dev)

include(cmake/release/Release.cmake)

cmake_minimum_required(VERSION 3.25)

# The game uses the single-threaded static C runtime (/ML); it is passed explicitly with the other compiler options.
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

include(cmake/ThirdParty.cmake)
message(STATUS "DbgHelp: ${DBGHELP_DIR} (${DBGHELP_ROUTE})")
include(cmake/platform/pc.cmake)
include(cmake/JadeTargets.cmake)
include(cmake/KeeperFill.cmake)

add_subdirectory(dev)

include(cmake/release/Release.cmake)

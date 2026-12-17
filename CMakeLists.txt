cmake_minimum_required(VERSION 3.25)

# The game uses the multi-threaded static C runtime (/MT); it is passed explicitly with the other compiler options.
set(CMAKE_MSVC_RUNTIME_LIBRARY "")
project(DragonAge LANGUAGES C CXX)

# Every compiler and linker option is spelled out by the platform settings; CMake's defaults are cleared.
foreach(lang C CXX)
  set(CMAKE_${lang}_FLAGS "")
  set(CMAKE_${lang}_FLAGS_RELEASE "")
  set(CMAKE_${lang}_STANDARD_LIBRARIES "")
endforeach()
set(CMAKE_EXE_LINKER_FLAGS "")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "")

include(cmake/platform/pc.cmake)
include(cmake/PrecompiledHeaders.cmake)
include(cmake/DragonAgeTargets.cmake)

add_subdirectory(3rdparty)
add_subdirectory(dev)

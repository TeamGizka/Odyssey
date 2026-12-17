# Toolchain: Visual C++ 2005 Service Pack 1 (cl 14.00.50727.762, link 8.00.50727.762), 32-bit.
#
# VC80_ROOT names the "VC" directory of the compiler (the one holding bin, include and lib).
# WINSDK_ROOT names the Windows SDK directory (the one holding Include and Lib).
# CMakePresets.json takes PATH, INCLUDE and LIB from them.

foreach(var VC80_ROOT WINSDK_ROOT)
  if("$ENV{${var}}" STREQUAL "")
    message(FATAL_ERROR "Set the environment variable ${var}. See README.md.")
  endif()
  file(TO_CMAKE_PATH "$ENV{${var}}" ${var})
endforeach()

set(VC80_BIN "${VC80_ROOT}/bin")
if(NOT EXISTS "${VC80_BIN}/cl.exe")
  message(FATAL_ERROR "VC80_ROOT is '${VC80_ROOT}', but ${VC80_BIN}/cl.exe does not exist.")
endif()

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

set(CMAKE_C_COMPILER   "${VC80_BIN}/cl.exe")
set(CMAKE_CXX_COMPILER "${VC80_BIN}/cl.exe")
set(CMAKE_LINKER       "${VC80_BIN}/link.exe")
set(CMAKE_AR           "${VC80_BIN}/lib.exe")
set(CMAKE_MT           "")

set(VC80_INCLUDES "${VC80_ROOT}/include" "${WINSDK_ROOT}/Include")
set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES   ${VC80_INCLUDES})
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${VC80_INCLUDES})

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

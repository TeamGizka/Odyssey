# Toolchain: Visual Studio .NET 2003 (Visual C++ 7.1: cl 13.10.3077, link 7.10.3077) with its Platform SDK.
#
# The environment variable VS2003_ROOT names the "Microsoft Visual Studio .NET 2003" directory of the install (the one
# that holds Vc7 and Common7). CMakePresets.json takes PATH, INCLUDE and LIB from it.

if("$ENV{VS2003_ROOT}" STREQUAL "")
  message(FATAL_ERROR "Set the environment variable VS2003_ROOT to the \"Microsoft Visual Studio .NET 2003\" "
                      "directory of the install (the one that holds Vc7 and Common7).")
endif()
file(TO_CMAKE_PATH "$ENV{VS2003_ROOT}" VS2003_ROOT)

set(VC71_ROOT "${VS2003_ROOT}/Vc7")
set(VC71_BIN "${VC71_ROOT}/bin")
if(NOT EXISTS "${VC71_BIN}/cl.exe")
  message(FATAL_ERROR "VS2003_ROOT is '${VS2003_ROOT}', but ${VC71_BIN}/cl.exe does not exist.")
endif()

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

set(CMAKE_C_COMPILER   "${VC71_BIN}/cl.exe")
set(CMAKE_CXX_COMPILER "${VC71_BIN}/cl.exe")
set(CMAKE_RC_COMPILER  "${VC71_BIN}/rc.exe")
set(CMAKE_LINKER       "${VC71_BIN}/link.exe")
set(CMAKE_AR           "${VC71_BIN}/lib.exe")
set(CMAKE_MT           "")

# Headers: the Visual C++ 7.1 CRT and STL, then the Platform SDK. The SDKs of 3rdparty/ stand between and around them
# (dev/CMakeLists.txt). Libraries are found through LIB (CMakePresets.json).
set(VC71_INCLUDE "${VC71_ROOT}/include")
set(PSDK71_INCLUDE "${VC71_ROOT}/PlatformSDK/Include")
set(VC71_INCLUDES "${VC71_INCLUDE}" "${PSDK71_INCLUDE}")
set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES   ${VC71_INCLUDES})
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${VC71_INCLUDES})
set(CMAKE_RC_STANDARD_INCLUDE_DIRECTORIES  ${VC71_INCLUDES})

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

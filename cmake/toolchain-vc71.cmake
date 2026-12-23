# Toolchain: Visual Studio .NET 2003 (Visual C++ 7.1: cl 13.10.3077, link 7.10.3077).
#
# The environment variable VS2003_ROOT names the "Microsoft Visual Studio .NET 2003" directory of the install
# (the one holding Vc7 and Common7). CMakePresets.json takes PATH, INCLUDE and LIB from it.

if("$ENV{VS2003_ROOT}" STREQUAL "")
  message(FATAL_ERROR "Set the environment variable VS2003_ROOT to the \"Microsoft Visual Studio .NET 2003\" directory.")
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

# The DirectX SDK comes first, as in the include directories of the original Visual Studio setup.
if("$ENV{DXSDK_DIR}" STREQUAL "")
  message(FATAL_ERROR "Set the environment variable DXSDK_DIR to the DirectX SDK (February 2006) directory.")
endif()
file(TO_CMAKE_PATH "$ENV{DXSDK_DIR}" DXSDK_DIR)
if(NOT EXISTS "${DXSDK_DIR}/Include/d3dx9.h")
  message(FATAL_ERROR "DXSDK_DIR is '${DXSDK_DIR}', but ${DXSDK_DIR}/Include/d3dx9.h does not exist.")
endif()
# The image's dbghelp.h and dbghelp.lib are those of Debugging Tools for Windows 6.5.3.8 (2005): IMAGEHLP_MODULE64 is
# 0x688 bytes in LtiDebug_DumpStack and the seven dbghelp.dll import hints equal that library's. The toolchain root holds
# them in Vc7/DbgSdk, ahead of the Platform SDK of Visual C++ 7.1 (an older dbghelp.h, API version 9).
if(NOT EXISTS "${VC71_ROOT}/DbgSdk/Include/dbghelp.h")
  message(FATAL_ERROR "${VC71_ROOT}/DbgSdk/Include/dbghelp.h does not exist (Debugging Tools for Windows 6.5.3.8, sdk/inc).")
endif()
set(VC71_INCLUDES "${DXSDK_DIR}/Include" "${VC71_ROOT}/include" "${VC71_ROOT}/DbgSdk/Include" "${VC71_ROOT}/PlatformSDK/Include")
set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES   ${VC71_INCLUDES})
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${VC71_INCLUDES})
set(CMAKE_RC_STANDARD_INCLUDE_DIRECTORIES  ${VC71_INCLUDES})

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

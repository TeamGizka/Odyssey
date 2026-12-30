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
include("${CMAKE_CURRENT_LIST_DIR}/ThirdParty.cmake")
if(NOT EXISTS "${DIRECTX_DIR}/Include/d3dx9.h")
  message(FATAL_ERROR "${DIRECTX_DIR}/Include/d3dx9.h does not exist: copy the DirectX SDK (February 2006) to "
                      "3rdparty/DirectX/9.0c-feb2006 (see its README.md) or set the environment variable DXSDK_DIR.")
endif()
# The image's dbghelp.h and dbghelp.lib are those of Debugging Tools for Windows 6.5.3.8 (2005): IMAGEHLP_MODULE64 is
# 0x688 bytes in LtiDebug_DumpStack and the seven dbghelp.dll import hints equal that library's. They stand ahead of the
# Platform SDK of Visual C++ 7.1 (an older dbghelp.h, API version 9).
if(NOT EXISTS "${DBGHELP_DIR}/include/dbghelp.h")
  message(FATAL_ERROR "${DBGHELP_DIR}/include/dbghelp.h does not exist (Debugging Tools for Windows 6.5.3.8, see "
                      "3rdparty/DbgHelp/6.5.3.8/README.md).")
endif()
foreach(header bink.h radbase.h)
  if(NOT EXISTS "${BINK_INCLUDE_DIR}/${header}")
    message(FATAL_ERROR "${BINK_INCLUDE_DIR}/${header} does not exist: copy bink.h and radbase.h to 3rdparty/Bink/1.6c/include "
                        "(see its README.md) or beside binkw32.lib in the directory BINKSDK_DIR names.")
  endif()
endforeach()
set(VC71_INCLUDES "${DIRECTX_DIR}/Include" "${VC71_ROOT}/include" "${DBGHELP_DIR}/Include" "${VC71_ROOT}/PlatformSDK/Include"
  "${BINK_INCLUDE_DIR}")
set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES   ${VC71_INCLUDES})
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${VC71_INCLUDES})
set(CMAKE_RC_STANDARD_INCLUDE_DIRECTORIES  ${VC71_INCLUDES})

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

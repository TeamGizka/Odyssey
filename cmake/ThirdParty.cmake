# Where the third-party SDKs are: 3rdparty/<SDK>/<version>/ (see 3rdparty/README.md). An environment variable names a
# directory outside the tree to use instead: DXSDK_DIR, BINKSDK_DIR, VORBIS_DIR.
get_filename_component(THIRDPARTY "${CMAKE_CURRENT_LIST_DIR}/../3rdparty" ABSOLUTE)

# jade_sdk_directory(<result> <environment variable> <directory in 3rdparty>)
function(jade_sdk_directory result variable directory)
  if("$ENV{${variable}}" STREQUAL "")
    set(${result} "${THIRDPARTY}/${directory}" PARENT_SCOPE)
  else()
    file(TO_CMAKE_PATH "$ENV{${variable}}" chosen)
    set(${result} "${chosen}" PARENT_SCOPE)
  endif()
endfunction()

jade_sdk_directory(DIRECTX_DIR DXSDK_DIR "DirectX/9.0c-feb2006")
jade_sdk_directory(BINK_LIB_DIR BINKSDK_DIR "Bink/1.6c/lib")
# bink.h and radbase.h stand in include/ of 3rdparty/Bink/1.6c; a directory named by BINKSDK_DIR may hold them beside
# binkw32.lib. One that holds the library alone takes them from 3rdparty.
set(BINK_INCLUDE_DIR "${THIRDPARTY}/Bink/1.6c/include")
if(EXISTS "${BINK_LIB_DIR}/bink.h" AND EXISTS "${BINK_LIB_DIR}/radbase.h")
  set(BINK_INCLUDE_DIR "${BINK_LIB_DIR}")
endif()
jade_sdk_directory(VORBIS_LIB_DIR VORBIS_DIR "Vorbis/1.1/lib")

# dbghelp.h and dbghelp.lib belong in 3rdparty/DbgHelp/6.5.3.8. Without them there, a compiler folder that someone gave a
# Vc7/DbgSdk with the two files is used; a stock install does not bring them. DBGHELP_ROUTE says which was taken
# (CMakeLists.txt prints it).
set(DBGHELP_DIR "${THIRDPARTY}/DbgHelp/6.5.3.8")
set(DBGHELP_ROUTE "3rdparty/DbgHelp/6.5.3.8")
if(NOT EXISTS "${DBGHELP_DIR}/include/dbghelp.h" AND EXISTS "$ENV{VS2003_ROOT}/Vc7/DbgSdk/Include/dbghelp.h")
  file(TO_CMAKE_PATH "$ENV{VS2003_ROOT}/Vc7/DbgSdk" DBGHELP_DIR)
  set(DBGHELP_ROUTE "Vc7/DbgSdk of the compiler install, because 3rdparty/DbgHelp/6.5.3.8 has no dbghelp.h")
endif()

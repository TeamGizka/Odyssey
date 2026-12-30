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

# jade_sdk_headers(<result> <environment variable> <library directory> <directory in 3rdparty> <header>...): the headers may
# stand beside the library in the directory the variable names; if they do not, they are those of 3rdparty.
function(jade_sdk_headers result variable library_directory directory)
  set(chosen "${library_directory}")
  foreach(header IN LISTS ARGN)
    if(NOT EXISTS "${library_directory}/${header}")
      set(chosen "${THIRDPARTY}/${directory}")
    endif()
  endforeach()
  foreach(header IN LISTS ARGN)
    if(NOT EXISTS "${chosen}/${header}")
      message(FATAL_ERROR "${chosen}/${header} does not exist: copy the headers to 3rdparty/${directory} (see the README.md "
                          "of that SDK) or into the directory the environment variable ${variable} names.")
    endif()
  endforeach()
  set(${result} "${chosen}" PARENT_SCOPE)
endfunction()

jade_sdk_directory(DIRECTX_DIR DXSDK_DIR "DirectX/9.0c-feb2006")
jade_sdk_directory(BINK_LIB_DIR BINKSDK_DIR "Bink/1.6c/lib")
jade_sdk_headers(BINK_INCLUDE_DIR BINKSDK_DIR "${BINK_LIB_DIR}" "Bink/1.6c/include" bink.h radbase.h)
jade_sdk_directory(VORBIS_LIB_DIR VORBIS_DIR "Vorbis/1.1/lib")
jade_sdk_headers(VORBIS_INCLUDE_DIR VORBIS_DIR "${VORBIS_LIB_DIR}" "Vorbis/1.1/include"
  ogg/ogg.h ogg/os_types.h vorbis/codec.h vorbis/vorbisfile.h)

# dbghelp.h and dbghelp.lib belong in 3rdparty/DbgHelp/6.5.3.8. Without them there, a compiler folder that someone gave a
# Vc7/DbgSdk with the two files is used; a stock install does not bring them. DBGHELP_ROUTE says which was taken
# (CMakeLists.txt prints it).
set(DBGHELP_DIR "${THIRDPARTY}/DbgHelp/6.5.3.8")
set(DBGHELP_ROUTE "3rdparty/DbgHelp/6.5.3.8")
if(NOT EXISTS "${DBGHELP_DIR}/include/dbghelp.h" AND EXISTS "$ENV{VS2003_ROOT}/Vc7/DbgSdk/Include/dbghelp.h")
  file(TO_CMAKE_PATH "$ENV{VS2003_ROOT}/Vc7/DbgSdk" DBGHELP_DIR)
  set(DBGHELP_ROUTE "Vc7/DbgSdk of the compiler install, because 3rdparty/DbgHelp/6.5.3.8 has no dbghelp.h")
endif()

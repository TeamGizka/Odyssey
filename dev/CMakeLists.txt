# The game tree. Each folder is one project of the original build; CommonInclude holds the headers they share.
set(JADE_DEV "${CMAKE_CURRENT_SOURCE_DIR}")

# SDK files the game is built against.
set(THIRDPARTY "${CMAKE_SOURCE_DIR}/3rdparty")
set(DIRECTX_DIR "${THIRDPARTY}/DirectX/9.0c-feb2006")
set(DBGHELP_DIR "${THIRDPARTY}/DbgHelp/6.5.3.8")
set(BINK_DIR "${THIRDPARTY}/Bink/1.6c")
set(VORBIS_DIR "${THIRDPARTY}/Vorbis/1.1")

# The files the repository does not hold.
set(missing "")
foreach(file IN ITEMS
    "${DIRECTX_DIR}/Include/d3dx9.h" "${DIRECTX_DIR}/Lib/x86/d3dx9.lib"
    "${DBGHELP_DIR}/include/dbghelp.h" "${DBGHELP_DIR}/lib/dbghelp.lib"
    "${BINK_DIR}/include/bink.h" "${BINK_DIR}/include/radbase.h" "${BINK_DIR}/lib/binkw32.lib"
    "${VORBIS_DIR}/include/ogg/ogg.h" "${VORBIS_DIR}/include/vorbis/vorbisfile.h" "${VORBIS_DIR}/lib/vorbisfile.lib"
    "${JADE_DEV}/Warriors/res/icon101.ico" "${JADE_DEV}/Warriors/res/JadeEmpire.cert")
  if(NOT EXISTS "${file}")
    string(APPEND missing "\n  ${file}")
  endif()
endforeach()
if(missing)
  message(FATAL_ERROR "These files are missing (README.md, \"Prerequisites\"; 3rdparty/README.md):${missing}")
endif()

# Include directories shared by every project. Their order matters: DirectX stands ahead of the compiler's headers, and
# the DbgHelp of the Debugging Tools ahead of the Platform SDK, which has an older dbghelp.h. CMake puts the toolchain's
# directories behind those of a target, so the whole list is set in their place.
foreach(lang C CXX RC)
  set(CMAKE_${lang}_STANDARD_INCLUDE_DIRECTORIES
    "${DIRECTX_DIR}/Include"
    "${VC71_INCLUDE}"
    "${DBGHELP_DIR}/include"
    "${PSDK71_INCLUDE}"
    "${BINK_DIR}/include"
    "${VORBIS_DIR}/include")
endforeach()

add_subdirectory(Warriors)
add_subdirectory(script)
add_subdirectory(Aurora)
add_subdirectory(exobase)
add_subdirectory(AuroraInterface)
add_subdirectory(Math3D)
add_subdirectory(exoinput)
add_subdirectory(exosound)
add_subdirectory(exomovieplayer)
add_subdirectory(namegen)
add_subdirectory(minigame)

# JadeEmpire: the game executable, linked from the objects of Warriors and the libraries of the other projects, in the
# order the linker searched them. The original project wrote it to a folder named Ship as well.
enable_language(RC)
jade_executable(JadeEmpire $<TARGET_OBJECTS:warriors> Warriors/Warriors.rc)
target_link_libraries(JadeEmpire PRIVATE
  aurora aurorainterface exobase exoinput exosound exomovieplayer namegen minigame script ${JADE_LINK_LIBRARIES})
target_link_directories(JadeEmpire PRIVATE
  "${DIRECTX_DIR}/Lib/x86" "${DBGHELP_DIR}/lib" "${BINK_DIR}/lib" "${VORBIS_DIR}/lib")
set(JADE_SHIP_DIR "${CMAKE_BINARY_DIR}/Ship")
set_target_properties(JadeEmpire PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${JADE_SHIP_DIR}")
target_link_options(JadeEmpire PRIVATE "/MAP:${JADE_SHIP_DIR}/JadeEmpire.map")
if(JADE_LINK_ORDER)
  # The functions in the order of the original executable (cmake/order/order_file.py): before the link, the names in
  # anonymous namespaces get the numbers of this build.
  set(order_file "${CMAKE_SOURCE_DIR}/cmake/order/jadeempire.txt")
  add_custom_command(TARGET JadeEmpire PRE_LINK
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/order/order_file.py" resolve "${order_file}"
            "${JADE_SHIP_DIR}/JadeEmpire.order" "${CMAKE_CURRENT_BINARY_DIR}"
    VERBATIM)
  target_link_options(JadeEmpire PRIVATE "/ORDER:@${JADE_SHIP_DIR}/JadeEmpire.order")
  set_property(TARGET JadeEmpire APPEND PROPERTY LINK_DEPENDS
    "${order_file}" "${CMAKE_SOURCE_DIR}/cmake/order/order_file.py")
endif()

# Precompiled headers, as the Visual C++ 2005 project settings spell them. PC only: the function does nothing elsewhere.
#
# da_project_pch(<target> HEADER <header> SOURCE <source>)
#   "Create precompiled header through <header>" (/Yc) for SOURCE, which is added to the target and creates
#   <target>.pch in the target's build folder; every other source of the target "Uses precompiled header through
#   <header>" (/Yu) with the header as a forced include (/FI), so the text of a source does not change.
#
# da_library calls it for a project folder that holds stdafx.cpp (the wizard's default: one precompiled header per
# project, stdafx.h the region, stdafx.cpp its creator).

function(da_project_pch target)
  cmake_parse_arguments(ARG "" "HEADER;SOURCE" "" ${ARGN})
  if(NOT MSVC)
    return()
  endif()
  set(pch "${CMAKE_CURRENT_BINARY_DIR}/${target}.pch")
  get_filename_component(creator "${ARG_SOURCE}" ABSOLUTE)
  get_target_property(sources ${target} SOURCES)
  foreach(source IN LISTS sources)
    get_filename_component(full "${source}" ABSOLUTE)
    if(full STREQUAL creator OR NOT source MATCHES "[.]cpp$")
      continue()
    endif()
    set_property(SOURCE "${source}" APPEND PROPERTY COMPILE_OPTIONS "/FI${ARG_HEADER}" "/Yu${ARG_HEADER}" "/Fp${pch}")
    set_property(SOURCE "${source}" APPEND PROPERTY OBJECT_DEPENDS "${pch}")
  endforeach()
  target_sources(${target} PRIVATE "${creator}")
  set_source_files_properties("${creator}" PROPERTIES
    COMPILE_OPTIONS "/Yc${ARG_HEADER};/Fp${pch}"
    OBJECT_OUTPUTS "${pch}")
endfunction()

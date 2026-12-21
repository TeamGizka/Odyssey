# Target helpers for the project directories under dev/.

# jade_library(<name> <include text> <processor option> <source>...): an engine or game library, compiled with the
# platform settings.
# <include text> is the include option of the original project, as text relative to the project directory
# ("..\\commoninclude" or "../commoninclude"): the compiler writes it into the __FILE__ of every header found through it.
# <processor option> is "/G7" for a project optimized for the Pentium 4, "" for one left at the default.
# The sources are all the files of the original project in the order of their objects in the executable; a file
# that has not been carried over yet is skipped.
function(jade_library name include_text processor_option)
  set(sources "")
  foreach(source IN LISTS ARGN)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${source}")
      list(APPEND sources "${source}")
    endif()
  endforeach()
  if(NOT sources)
    return()
  endif()
  add_library(${name} STATIC ${sources})
  target_compile_options(${name} PRIVATE ${JADE_COMPILE_OPTIONS} ${processor_option} "/I${include_text}")
  target_compile_definitions(${name} PRIVATE ${JADE_COMPILE_DEFINITIONS})
endfunction()

# jade_program(<name> <project> <resource script> <library project>...): the executable, linked from the objects of its own
# project and the libraries of the others, in the order of their objects in the executable. As in the original project it
# is written to the project's Ship directory. It needs the extracted resources and the import libraries of Bink
# (BINKSDK_DIR) and Vorbis (VORBIS_DIR); without them only the libraries are built.
function(jade_program name project resource_script)
  file(TO_CMAKE_PATH "$ENV{BINKSDK_DIR}" BINKSDK_DIR)
  file(TO_CMAKE_PATH "$ENV{VORBIS_DIR}" VORBIS_DIR)
  foreach(needed "${CMAKE_CURRENT_SOURCE_DIR}/${project}/res" "${BINKSDK_DIR}/binkw32.lib" "${VORBIS_DIR}/vorbisfile.lib")
    if(NOT EXISTS "${needed}")
      message(STATUS "${name}.exe is not linked: ${needed} does not exist (see README.md)")
      return()
    endif()
  endforeach()
  enable_language(RC)
  string(TOLOWER "${project}" objects)
  add_executable(${name} ${JADE_EXECUTABLE_KIND} "$<TARGET_OBJECTS:${objects}>" "${project}/${resource_script}")
  target_link_options(${name} PRIVATE ${JADE_LINK_OPTIONS})
  target_link_libraries(${name} PRIVATE ${ARGN} ${JADE_LINK_LIBRARIES})
  target_link_directories(${name} PRIVATE "${BINKSDK_DIR}" "${VORBIS_DIR}")
  set_target_properties(${name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${project}/Ship")
endfunction()

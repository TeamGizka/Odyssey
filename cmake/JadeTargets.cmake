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

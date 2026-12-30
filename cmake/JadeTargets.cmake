# Target helpers for the project directories under dev/.

# jade_library(<name> <include text> <processor option> <source>...)
#   An engine or game library, compiled with the platform settings. The sources are listed in the order of their
#   objects in the executable.
#   <include text> is the include option of the original project, relative to the project directory
#   ("..\\commoninclude" or "../commoninclude"): the compiler writes it into the __FILE__ of every header it finds there.
#   <processor option> is "/G7" for a project optimized for the Pentium 4, "" for one left at the default.
function(jade_library name include_text processor_option)
  add_library(${name} STATIC ${ARGN})
  target_compile_options(${name} PRIVATE ${JADE_COMPILE_OPTIONS} ${processor_option} "/I${include_text}")
  target_compile_definitions(${name} PRIVATE ${JADE_COMPILE_DEFINITIONS})
endfunction()

# jade_executable(<name> <object or resource script>...)
function(jade_executable name)
  add_executable(${name} ${JADE_EXECUTABLE_KIND} ${ARGN})
  target_link_options(${name} PRIVATE ${JADE_LINK_OPTIONS})
endfunction()

# Target helpers for the project directories under dev/.

# jade_library(<name> <include text> <source>...): an engine or game library, compiled with the platform settings.
# <include text> is the include option of the original project, as text relative to the project directory
# ("..\\commoninclude" or "../commoninclude"): the compiler writes it into the __FILE__ of every header found through it.
function(jade_library name include_text)
  add_library(${name} STATIC ${ARGN})
  target_compile_options(${name} PRIVATE ${JADE_COMPILE_OPTIONS} "/I${include_text}")
  target_compile_definitions(${name} PRIVATE ${JADE_COMPILE_DEFINITIONS})
endfunction()

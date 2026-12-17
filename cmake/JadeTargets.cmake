# Target helpers for the project directories under dev/.

# jade_library(<name> <source>...): an engine or game library, compiled with the platform settings.
function(jade_library name)
  add_library(${name} STATIC ${ARGN})
  target_compile_options(${name} PRIVATE ${JADE_COMPILE_OPTIONS})
  target_compile_definitions(${name} PRIVATE ${JADE_COMPILE_DEFINITIONS})
  target_link_libraries(${name} PUBLIC jade_includes)
endfunction()

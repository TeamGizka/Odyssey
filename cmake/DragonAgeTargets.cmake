# Target helpers.

# da_library(<name> <source>...): an engine or game library under dev/, compiled with the platform settings.
function(da_library name)
  add_library(${name} STATIC ${ARGN})
  target_compile_options(${name} PRIVATE ${DA_COMPILE_OPTIONS})
  target_compile_definitions(${name} PRIVATE ${DA_COMPILE_DEFINITIONS})
endfunction()

# da_c_library(<name> <source>...): a C library under 3rdparty/, compiled with the platform's C settings.
function(da_c_library name)
  add_library(${name} STATIC ${ARGN})
  target_compile_options(${name} PRIVATE ${DA_C_COMPILE_OPTIONS})
endfunction()

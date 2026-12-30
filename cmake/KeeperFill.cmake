# jade_keeper_fill(<library>): the generated filler units of scripts/keeperfill (debt: keeper-election-dead-filler).
# scripts/keeperfill/generate.py writes them from levers.json into <binary directory>/keeperfill when CMake configures:
# functions that nothing references and the linker discards. Their only effect is that every group of identical
# functions the linker folds keeps the same copy as the original. Each unit is put in front of the source that its
# "before" names in levers.json, which is its place on the link line, and compiled with the options of <library>.
# Without units in levers.json, or with JADE_KEEPER_FILL=OFF, the library stays as it is.
# Call it in the directory that made the library. The names of the units are inferred: no build names them.
option(JADE_KEEPER_FILL "Compile the generated filler units of scripts/keeperfill" ON)

function(jade_keeper_fill library)
  set(script "${CMAKE_SOURCE_DIR}/scripts/keeperfill/generate.py")
  set(levers "${CMAKE_SOURCE_DIR}/scripts/keeperfill/levers.json")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${script}" "${levers}")
  if(NOT JADE_KEEPER_FILL)
    return()
  endif()
  set(directory "${CMAKE_CURRENT_BINARY_DIR}/keeperfill")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -B "${script}" "${directory}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "${library}: generation of the filler units failed (${result}): ${output} ${error}")
  endif()
  file(READ "${levers}" text)
  string(JSON count LENGTH "${text}" units)
  if(count EQUAL 0)
    return()
  endif()

  get_target_property(sources ${library} SOURCES)
  math(EXPR last "${count} - 1")
  foreach(i RANGE ${last})
    string(JSON name GET "${text}" units ${i} name)
    string(JSON before GET "${text}" units ${i} before)
    list(FIND sources "${before}" at)
    if(at EQUAL -1)
      message(FATAL_ERROR "levers.json: ${name} stands in front of ${before}, which is not a source of ${library}")
    endif()
    list(INSERT sources ${at} "${directory}/${name}.cpp")
    # The units lie outside the project directory, so the library's relative include option does not reach the headers.
    set_source_files_properties("${directory}/${name}.cpp" PROPERTIES
      COMPILE_OPTIONS "/I${CMAKE_SOURCE_DIR}/dev/CommonInclude")
  endforeach()
  set_property(TARGET ${library} PROPERTY SOURCES ${sources})
  message(STATUS "${library}: ${count} generated filler units (scripts/keeperfill)")
endfunction()

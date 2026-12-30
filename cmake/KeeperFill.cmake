# jade_keeper_fill(<library>)
#   With JADE_KEEPER_FILL, adds the filler units that scripts/keeperfill/generate.py writes from levers.json into the
#   build tree: functions that nothing references and the linker discards. Their only effect is that every group of
#   identical functions the linker folds keeps the same copy as the original. Each unit is put in front of the source
#   that its "before" names in levers.json, which is its place on the link line, and compiled with the options of
#   <library>. Call it in the directory that made the library.
function(jade_keeper_fill library)
  if(NOT JADE_KEEPER_FILL)
    return()
  endif()
  set(script "${CMAKE_SOURCE_DIR}/scripts/keeperfill/generate.py")
  set(levers "${CMAKE_SOURCE_DIR}/scripts/keeperfill/levers.json")
  set(directory "${CMAKE_CURRENT_BINARY_DIR}/keeperfill")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -B "${script}" "${directory}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "${library}: filler unit generation failed (${result}): ${output} ${error}")
  endif()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${script}" "${levers}")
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
    set_source_files_properties("${directory}/${name}.cpp" PROPERTIES COMPILE_OPTIONS "/I${JADE_DEV}/CommonInclude")
  endforeach()
  set_property(TARGET ${library} PROPERTY SOURCES ${sources})
endfunction()

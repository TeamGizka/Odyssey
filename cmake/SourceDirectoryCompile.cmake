# Compiler launcher (CMAKE_<LANG>_COMPILER_LAUNCHER) for Visual C++: compiles a source from its project folder under
# its path relative to that folder, the way the original build named it. The compiler's __FILE__ is the source name
# as written on the command line, and the game keeps ".\ECWinApp.cpp" (its wide __FILE__ strings, backslash) and, for
# a file in a subfolder of its project, ".\Builders\PrimitiveBuilder.cpp", as the IDE passes them: so that is what
# the compiler is given, instead of the absolute path a CMake build passes. A file of a sister folder that the project
# compiles keeps its relative name ("..\FMOD\FMODInterface.cpp"). The project folder is the source folder of the target being built.
#
#   cmake -DDA_SOURCE_DIR=<tree> -DDA_BINARY_DIR=<build> -P SourceDirectoryCompile.cmake -- <compiler> <argument>...
#
# Arguments may come in response files (@file, the NMake generator's inline files). The outputs the build names
# relative to its own directory (/Fo, /Fd) keep their places.

set(build_dir "${CMAKE_CURRENT_BINARY_DIR}")
set(compiler "")
set(text "")
set(seen_separator FALSE)
math(EXPR last "${CMAKE_ARGC} - 1")
foreach(i RANGE ${last})
  set(arg "${CMAKE_ARGV${i}}")
  if(NOT seen_separator)
    if(arg STREQUAL "--")
      set(seen_separator TRUE)
    endif()
  elseif(compiler STREQUAL "")
    set(compiler "${arg}")
  elseif(arg MATCHES "^@(.+)$")
    file(READ "${CMAKE_MATCH_1}" contents)
    string(APPEND text " ${contents}")
  elseif(arg MATCHES "[ \t]")
    string(APPEND text " \"${arg}\"")
  else()
    string(APPEND text " ${arg}")
  endif()
endforeach()
string(REGEX REPLACE "[\r\n]+" " " text "${text}")

if(NOT text MATCHES "[ \t]-c[ \t]+(\"[^\"]+\"|[^ \t\"]+)[ \t]*$")
  message(FATAL_ERROR "SourceDirectoryCompile: no source file at the end of the command line:${text}")
endif()
set(source_arg "${CMAKE_MATCH_1}")
string(REPLACE "\"" "" source "${source_arg}")
file(TO_CMAKE_PATH "${source}" source)
get_filename_component(source_dir "${source}" DIRECTORY)
get_filename_component(source_name "${source}" NAME)
# The project folder: the source folder that this build directory mirrors.
file(RELATIVE_PATH project_rel "${DA_BINARY_DIR}" "${build_dir}")
set(project_dir "${DA_SOURCE_DIR}/${project_rel}")
if(NOT EXISTS "${project_dir}/CMakeLists.txt")
  message(FATAL_ERROR "SourceDirectoryCompile: no project folder for ${build_dir}")
endif()
file(RELATIVE_PATH source_rel "${project_dir}" "${source}")
if(NOT source_rel MATCHES "^\\.\\./")
  set(source_rel "./${source_rel}")
endif()
string(REPLACE "/" "\\" source_rel "${source_rel}")
string(FIND "${text}" "${source_arg}" at REVERSE)
string(SUBSTRING "${text}" 0 ${at} text)
string(APPEND text "${source_rel}")

# Outputs named relative to the build directory.
string(REGEX MATCHALL "[ \t]/F[od][^ \t\"]+" outputs "${text}")
foreach(option IN LISTS outputs)
  string(REGEX REPLACE "^[ \t]/F[od]" "" path "${option}")
  if(NOT IS_ABSOLUTE "${path}")
    string(SUBSTRING "${option}" 0 4 switch)
    file(TO_NATIVE_PATH "${build_dir}/${path}" native)
    string(REPLACE "${option}" "${switch}${native}" text "${text}")
  endif()
endforeach()
if(NOT text MATCHES "[ \t]/Fo([^ \t\"]+)")
  message(FATAL_ERROR "SourceDirectoryCompile: no /Fo on the command line:${text}")
endif()
set(response "${CMAKE_MATCH_1}")
if(response MATCHES "[\\/]$")
  string(APPEND response "${source_name}")
endif()
file(TO_CMAKE_PATH "${response}.rsp" response)
file(WRITE "${response}" "${text}\n")
execute_process(COMMAND "${compiler}" "@${response}" WORKING_DIRECTORY "${project_dir}" RESULT_VARIABLE result)
if(NOT result EQUAL 0)
  cmake_language(EXIT 1)
endif()

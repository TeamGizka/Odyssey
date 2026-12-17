# The game tree, in the folders of the original source. Each top-level folder is one library of every source file
# under it; a folder without source files (dev/include) builds nothing. Headers are included by their path below
# dev (#include "Graphics/Renderer/Renderer.h"), by name from dev/include, or by name from their own folder.

file(GLOB projects LIST_DIRECTORIES true RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*)
foreach(project ${projects})
  if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${project})
    file(GLOB_RECURSE sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${project}/*.cpp)
    if(sources)
      list(SORT sources)
      da_library(${project} ${sources})
      target_include_directories(${project} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/include)
    endif()
  endif()
endforeach()

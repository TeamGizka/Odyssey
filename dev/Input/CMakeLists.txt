# Input: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(Input
  GameMessageMap.cpp
  RawInputWin32.cpp
  RawInputItems.cpp
  ContextManager.cpp
  GameStateMap.cpp
  GroupedInputMappings.cpp
  # not located in the executable yet
  InputManager.cpp    # inferred
  InputState.cpp)    # inferred

# Headers of this folder that the builds name:
#   include/TypeStringMap.h

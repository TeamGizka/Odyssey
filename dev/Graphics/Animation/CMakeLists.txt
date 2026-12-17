# Animation: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(Animation
  AnimationManager.cpp
  AnimSceneManager.cpp    # inferred
  AnimationSource.cpp
  AnimationTree.cpp
  ModelAnimationTree.cpp
  AnimationWeight.cpp
  ModelAnimation.cpp
  Builders/ModelAnimationTreeBuilder.cpp
  KeyframeSource.cpp
  # not located in the executable yet
  Builders/AnimationXMLParser.cpp)

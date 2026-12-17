# TextureManager: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(TextureManager
  TextureManager.cpp
  TextureInternalCache.cpp
  TextureStreamer.cpp
  DDSLoader.cpp
  TGALoader.cpp)

# Audio: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset or from its neighbours, not from a path that a build keeps.
da_library(Audio
  FMOD/FMODInterface.cpp)

# The builds name this file ../FMOD/FMODInterface.cpp: the original project folder was a sister of FMOD. No build
# keeps its name, so the file is compiled from here for now.

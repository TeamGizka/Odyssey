# exosound: a library project of the original build. The files are listed in the order of their objects in the executable.
jade_library(exosound "..\\commoninclude" "/G7"
  exosound.cpp
  soundcue.cpp
  soundsource.cpp
  exosoundlmiter.cpp
  exovosoundbank.cpp
  exosoundset.cpp
  exosoundbank.cpp)

# soundapi: the layer over DirectSound. No function of it checks the stack in the executable, so its project had no /GS.
list(REMOVE_ITEM JADE_COMPILE_OPTIONS /GS)
jade_library(soundapi "..\\commoninclude" "/G7"
  SoundAPI.cpp
  dsounderror.cpp)

# exosound.lib also holds the objects of soundapi (inferred): SoundAPI stands between exosound and soundcue in the executable.
target_sources(exosound PRIVATE $<TARGET_OBJECTS:soundapi>)

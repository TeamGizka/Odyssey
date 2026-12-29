# exoinput: a library project of the original build. The files are listed in the order of their objects in the executable.
jade_library(exoinput "..\\commoninclude" "/G7"
  xbinput.cpp
  xbgamepad.cpp)
# The import library of XInput is part of this library: its jump stands behind the code of xbgamepad.cpp.
set_property(TARGET exoinput PROPERTY STATIC_LIBRARY_OPTIONS "${DIRECTX_DIR}/Lib/x86/xinput.lib")

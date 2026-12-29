# exoinput: a library project of the original build. The files are listed in the order of their objects in the executable.
jade_library(exoinput "..\\commoninclude" "/G7"
  xbinput.cpp
  xbgamepad.cpp)
# The import library of XInput is packed into this library: in the executable its jump stands behind the code of
# xbgamepad.cpp, and its members come in the order of a repacked library.
set_property(TARGET exoinput PROPERTY STATIC_LIBRARY_OPTIONS "${DIRECTX_DIR}/Lib/x86/xinput.lib")

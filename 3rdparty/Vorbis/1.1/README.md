# Ogg Vorbis 1.1

`lib/vorbisfile.lib` is the import library the game links for `vorbisfile.dll`. It is made from `vorbisfile.def`, the
names the DLL beside the game exports, with the library tool of Visual C++ 7.1. Run in this directory; the tool does not
create `lib`, and it needs `Vc7\bin` and `Common7\IDE` of the compiler install on `PATH` (the build preset sets them for
CMake only):

```
mkdir lib
set PATH=%VS2003_ROOT%\Vc7\bin;%VS2003_ROOT%\Common7\IDE;%PATH%
lib /NOLOGO /MACHINE:X86 /DEF:vorbisfile.def /OUT:lib\vorbisfile.lib
```

The library records the time it was made, so it has no fixed SHA-256; the manifest lists the DLL the names come from
(`redist/vorbisfile.dll`, only for reference) and `vorbisfile.def`. All six import hints of JadeEmpire.exe equal those of
this library.

The version: `vorbis.dll` beside the game carries the text `Xiph.Org libVorbis I 20050304`, which is libvorbis 1.1.1
(2005-06-27) and 1.1.2 (2005-11-27) alike. Open: which of the two it is, and the import library the original build used.

`include/` holds the headers `dev/exosound/SoundAPI.cpp` compiles against (`#include <vorbis/vorbisfile.h>`): `ogg/ogg.h`
and `ogg/os_types.h` of libogg, `vorbis/codec.h` and `vorbis/vorbisfile.h` of libvorbis, from the source releases of
Xiph.Org (https://downloads.xiph.org/releases/). Which release does not matter here: the two Vorbis headers are the same
files in libvorbis 1.1.0, 1.1.1 and 1.1.2, and the two Ogg headers in libogg 1.1.2 and 1.1.3.

With the environment variable `VORBIS_DIR` set, the build takes `vorbisfile.lib` from that directory instead, and
the headers too if `ogg/` and `vorbis/` stand in it; otherwise they come from `include/` here.

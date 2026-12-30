# DbgHelp 6.5.3.8

`include/dbghelp.h` (2005-05-24) and `lib/dbghelp.lib` (2005-07-13) of the Debugging Tools for Windows 6.5.3.8, x86
(`dbg_x86_6.5.3.8.exe`, SHA-256 `0f7b3228fe43fd4e2cb6ed04e438e869ddd9fafd1895ff9b6155b57296f49dd7`); there they are
`sdk/inc/dbghelp.h` and `sdk/lib/i386/dbghelp.lib`.

The version is the one the game was built with: the hints of its seven dbghelp.dll imports equal those of this library
and of none of the releases before and after it that were compared (6.3 to 6.6), and `IMAGEHLP_MODULE64` has the 0x688
bytes this header gives it. The Platform SDK of Visual C++ 7.1 has an older `dbghelp.h`, so this directory is searched
ahead of it.

This directory is the supported place. Without the files here the build looks for them in `Vc7/DbgSdk/Include` and
`Vc7/DbgSdk/Lib` of the compiler's install; a stock install does not bring them (the files are two years younger than
the compiler), so that route only helps where someone prepared the compiler folder with them. CMake prints the place it took
(`DbgHelp: ...`). The files must have the SHA-256 of `MANIFEST.txt` on either route.

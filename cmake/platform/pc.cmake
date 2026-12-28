# PC: JadeEmpire.exe (Win32, Direct3D 9). Toolchain: cmake/toolchain-vc71.cmake.
# /O2 /GS with C++ exceptions and the single-threaded static runtime (/ML), no link-time code generation.
# The processor option differs by project (Pentium 4 or the default blend); each project directory names its own.
set(JADE_COMPILE_OPTIONS /nologo /W3 /ML /O2 /GS /EHsc /YX)
set(JADE_COMPILE_DEFINITIONS WIN32 NDEBUG _WINDOWS)
# /DEBUG alone turns folding off, so /OPT:REF /OPT:ICF are written out.
# The sections of the executable are aligned to 512 bytes in the file, which is /OPT:NOWIN98.
set(JADE_LINK_OPTIONS /nologo /DEBUG /OPT:REF /OPT:ICF /OPT:NOWIN98 /SUBSYSTEM:WINDOWS /MACHINE:X86 /VERSION:0.90
  /RELEASE)
set(JADE_EXECUTABLE_KIND WIN32)
# In the order of the DLLs in the import table. dxerr9 stands before dinput8 in the tool list of the Rich header.
set(JADE_LINK_LIBRARIES
  xinput binkw32 d3d9 d3dx9 dsound dxerr9 dinput8 dxguid winmm kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32
  ole32 oleaut32 uuid odbc32 odbccp32 vorbisfile dbghelp)

# Each source is compiled from its project directory as ".\file.cpp", the way the Visual C++ 7.1 project build names
# it: __FILE__ is ".\file.cpp".
foreach(lang C CXX)
  set(CMAKE_${lang}_COMPILER_LAUNCHER "${CMAKE_COMMAND}" -P "${CMAKE_SOURCE_DIR}/cmake/SourceDirectoryCompile.cmake" --)
endforeach()

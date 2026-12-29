# PC: JadeEmpire.exe (Win32, Direct3D 9). Toolchain: cmake/toolchain-vc71.cmake.
# /O2 /GS with C++ exceptions and the single-threaded static runtime (/ML), no link-time code generation.
# The processor option differs by project (Pentium 4 or the default blend); each project directory names its own.
set(JADE_COMPILE_OPTIONS /nologo /W3 /ML /O2 /GS /EHsc)
set(JADE_COMPILE_DEFINITIONS WIN32 NDEBUG _WINDOWS)
# /DEBUG alone turns folding off, so /OPT:REF /OPT:ICF are written out.
# The sections of the executable are aligned to 512 bytes in the file, which is /OPT:NOWIN98.
set(JADE_LINK_OPTIONS /nologo /DEBUG /OPT:REF /OPT:ICF /OPT:NOWIN98 /SUBSYSTEM:WINDOWS /MACHINE:X86 /VERSION:0.90
  /RELEASE)
set(JADE_EXECUTABLE_KIND WIN32)
# In the order in which their code and data stand in the executable (dxguid, dinput8, dxerr9). Two libraries are missing
# here: xinput is part of the exoinput library, and dbghelp is named in lti_debug.cpp.
set(JADE_LINK_LIBRARIES
  binkw32 d3d9 d3dx9 dsound dxguid dinput8 dxerr9 winmm kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32
  ole32 oleaut32 uuid odbc32 odbccp32 vorbisfile)

# Each source is compiled from its project directory as ".\file.cpp", the way the Visual C++ 7.1 project build names
# it: __FILE__ is ".\file.cpp".
foreach(lang C CXX)
  set(CMAKE_${lang}_COMPILER_LAUNCHER "${CMAKE_COMMAND}" -P "${CMAKE_SOURCE_DIR}/cmake/SourceDirectoryCompile.cmake" --)
endforeach()

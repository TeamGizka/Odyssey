# PC: JadeEmpire.exe (Win32, Direct3D 9). Toolchain: cmake/toolchain-vc71.cmake.
# /O2 /G7 /GS with C++ exceptions and the single-threaded static runtime (/ML), no link-time code generation.
set(JADE_COMPILE_OPTIONS /nologo /W3 /ML /O2 /G7 /GS /EHsc)
set(JADE_COMPILE_DEFINITIONS WIN32 NDEBUG _WINDOWS)
set(JADE_LINK_OPTIONS /nologo /RELEASE /OPT:REF /SUBSYSTEM:WINDOWS /MACHINE:X86)
set(JADE_EXECUTABLE_KIND WIN32)

# Each source is compiled in its own directory as ".\file.cpp", the way the Visual C++ 7.1 project build names it:
# __FILE__ is ".\file.cpp".
foreach(lang C CXX)
  set(CMAKE_${lang}_COMPILER_LAUNCHER "${CMAKE_COMMAND}" -P "${CMAKE_SOURCE_DIR}/cmake/SourceDirectoryCompile.cmake" --)
endforeach()

# PC: DAOrigins.exe (Win32, Direct3D 9). Toolchain: cmake/toolchain-vc80.cmake.
# /O2 with inlining of functions marked inline only (/Ob1), no frame pointers (/Oy), buffer checks (/GS),
# function-level linking (/Gy), string pooling (/GF) and the multi-threaded static runtime (/MT).
set(DA_C_COMPILE_OPTIONS /nologo /W3 /MT /O2 /Ob1 /Oy /GS /Gy /GF)
set(DA_COMPILE_OPTIONS ${DA_C_COMPILE_OPTIONS} /EHsc /GR)
set(DA_COMPILE_DEFINITIONS WIN32 NDEBUG _WINDOWS)
set(DA_LINK_OPTIONS /nologo /RELEASE /OPT:REF /OPT:ICF /SUBSYSTEM:WINDOWS /MACHINE:X86)
set(DA_EXECUTABLE_KIND WIN32)

# Each source is compiled from its project folder under the name the original build gave it: __FILE__ is "./File.cpp".
foreach(lang C CXX)
  set(CMAKE_${lang}_COMPILER_LAUNCHER "${CMAKE_COMMAND}" "-DDA_SOURCE_DIR=${CMAKE_SOURCE_DIR}" "-DDA_BINARY_DIR=${CMAKE_BINARY_DIR}"
    -P "${CMAKE_SOURCE_DIR}/cmake/SourceDirectoryCompile.cmake" --)
endforeach()

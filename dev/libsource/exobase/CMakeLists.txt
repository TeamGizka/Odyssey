# exobase library.
set(sources
  exostring.cpp
  exobase.cpp
  exoini.cpp
  exofile.cpp
  exobaseinternal.cpp
  exotimers.cpp
  exocritsect.cpp
  exodebug.cpp
  exostringlist.cpp
  exolinkedlistinternal.cpp
  exolocstring.cpp
  exorand.cpp
  exoiniinternal.cpp
  exofileinternal.cpp
  exodebuginternal.cpp
  exolocstringinternal.cpp
  exorandinternal.cpp
  exocritsectinternal.cpp
  exotimersinternal.cpp)
kotor_library(exobase ${sources})

target_compile_options(exobase PRIVATE /YX)
set_source_files_properties(exoiniinternal.cpp PROPERTIES COMPILE_OPTIONS "/Ob1")

kotor_automatic_pch_order(exobase)

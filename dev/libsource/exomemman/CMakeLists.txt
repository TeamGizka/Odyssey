# exomemman library.
set(sources
  exomemman.cpp)
kotor_library(exomemman ${sources})

target_compile_options(exomemman PRIVATE /YX)

kotor_automatic_pch_order(exomemman)

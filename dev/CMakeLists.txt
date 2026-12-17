# The game tree. The folders of the Jade Empire source are added here as their files are carried over.
set(JADE_DEV "${CMAKE_CURRENT_SOURCE_DIR}")

add_library(jade_includes INTERFACE)
target_include_directories(jade_includes INTERFACE "${JADE_DEV}/CommonInclude")

add_subdirectory(exobase)

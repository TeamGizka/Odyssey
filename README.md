# Odyssey
A reconstruction of the Odyssey game engine

# Jade Empire: Special Edition

Source tree and build of the PC game executable, `JadeEmpire.exe` (linked 2007-01-23,
SHA-256 `38224cc99f054f04f83190a369b82b2bc3ca65de114d780909a8ae2d09dc03c1`). The goal is a tree that compiles to
the same bytes with the original compiler. The tree started from the sources of the first game (branch `k1`); the
work has just started: see the count in the latest commit.

```
dev/              the game
  CommonInclude/  \
  exobase/         > the folders of the Jade Empire source; everything the build compiles is here
  ...             /
  include/  libsource/  game/    files of the first game that have not been carried over yet (not compiled)
cmake/            toolchain file, platform settings and build helpers
```

A file of the first game moves to its Jade Empire folder and name when it is carried over.

## Prerequisites

- Windows, CMake 3.25 or later.
- Visual Studio .NET 2003 (Visual C++ 7.1, `cl` 13.10.3077) with its Platform SDK. Set the environment variable
  `VS2003_ROOT` to the `Microsoft Visual Studio .NET 2003` directory of that install (the one that holds `Vc7`
  and `Common7`); the preset takes the compiler, `nmake`, headers and libraries from there.
- DirectX SDK, February 2006 (the release whose D3DX library is `d3dx9_29`). Set the environment variable
  `DXSDK_DIR` to its directory (the one that holds `Include` and `Lib`), as the SDK's own installer does.
- Python 3 and your own copy of `JadeEmpire.exe` (file version 1.0.0.0), for its icon and cursors, extracted once:

  ```
  python scripts/extract_res.py "C:\path\to\JadeEmpire.exe"
  ```

  This writes `dev/Warriors/res/`, which `dev/Warriors/Warriors.rc` compiles, and checks each file against
  `scripts/extract_res.sha256`. These files are not part of the repository.

## Build

```
set VS2003_ROOT=C:\path\to\Microsoft Visual Studio .NET 2003
set DXSDK_DIR=C:\path\to\Microsoft DirectX SDK (February 2006)
cmake --preset vc71
cmake --build --preset vc71
```

Each source is compiled in its own directory as `.\file.cpp`, the way the original project build named it, with
`/O2 /GS /EHsc /ML`; projects built for the Pentium 4 add `/G7`.

## Source comments

A comment above a function gives its address in the original executable (`// PC 0x...`). In files not carried
over yet the addresses are those of the first game.

# AI Disclaimer

LLMs were used heavily during the development of this source tree reconstruction. Despite this it has been handled
with care and follows strict exactness rules where plausible

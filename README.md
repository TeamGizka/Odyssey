# Odyssey
A reconstruction of the Odyssey game engine

# Jade Empire: Special Edition

Source tree and build of the PC game executable, `JadeEmpire.exe` (linked 2007-01-23,
SHA-256 `38224cc99f054f04f83190a369b82b2bc3ca65de114d780909a8ae2d09dc03c1`). The goal is a tree that compiles to
the same bytes with the original compiler; the latest commits give the count.

```
dev/              the game
  Warriors/         the game itself: rules, creatures, combat, camera, interface
    Lti/            the PC version: display, input, settings
  minigame/         the flying mini-games
  Aurora/           renderer
  AuroraInterface/  the engine's interface to the game, resource types
  exobase/          strings, containers, files, resource manager
  exoinput/  exosound/  exomovieplayer/  Math3D/  namegen/  script/
  CommonInclude/    headers the projects share
cmake/            toolchain file, platform settings and build helpers
```

The folders and file names are those the executable records for its sources (`..\commoninclude`,
`.\Lti\...` of the Warriors project, ...).

## Prerequisites

- Windows, CMake 3.25 or later.
- Visual Studio .NET 2003 (Visual C++ 7.1, `cl` 13.10.3077) with its Platform SDK. Set the environment variable
  `VS2003_ROOT` to the `Microsoft Visual Studio .NET 2003` directory of that install (the one that holds `Vc7`
  and `Common7`); the preset takes the compiler, `nmake`, headers and libraries from there.
- DirectX SDK, February 2006 (the release whose D3DX library is `d3dx9_29`). Set the environment variable
  `DXSDK_DIR` to its directory (the one that holds `Include` and `Lib`), as the SDK's own installer does.
- To link the executable: the import library of Bink 1.6 (`binkw32.lib`) and of the Vorbis file library
  (`vorbisfile.lib`). Set `BINKSDK_DIR` and `VORBIS_DIR` to the directories that hold them.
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
set BINKSDK_DIR=C:\path\to\Bink SDK
set VORBIS_DIR=C:\path\to\Vorbis
cmake --preset vc71
cmake --build --preset vc71
```

The result is `build/dev/Warriors/Ship/JadeEmpire.exe`: the original project wrote to `Warriors\Ship` as well. Without the
extracted resources or one of the two import libraries the build ends with the libraries of the projects.

Each source is compiled in its own directory as `.\file.cpp`, the way the original project build named it, with
`/O2 /GS /EHsc /ML`; projects built for the Pentium 4 add `/G7`.

## Source comments

A comment above a function gives its address in the original executable (`// PC 0x...`).

# AI Disclaimer

LLMs were used heavily during the development of this source tree reconstruction. Despite this it has been handled
with care and follows strict exactness rules where plausible

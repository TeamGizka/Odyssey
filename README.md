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
3rdparty/         where the DirectX, DbgHelp, Bink and Vorbis SDKs go (not distributed, see below)
cmake/            toolchain file, platform settings and build helpers
scripts/          extract_res.py: copies the icon, cursors and signature out of your JadeEmpire.exe; keeperfill/: generated filler units
```

The folders and file names are those the executable records for its sources (`..\commoninclude`,
`.\Lti\...` of the Warriors project, ...).

## Prerequisites

- Windows, CMake 3.25 or later.
- Visual Studio .NET 2003 (Visual C++ 7.1, `cl` 13.10.3077) with its Platform SDK. Set the environment variable
  `VS2003_ROOT` to the `Microsoft Visual Studio .NET 2003` directory of that install (the one that holds `Vc7`
  and `Common7`); the preset takes the compiler, `nmake`, headers and libraries from there.
- The third-party SDKs (DirectX SDK of February 2006, DbgHelp 6.5.3.8, the Bink and Vorbis import libraries), copied into
  `3rdparty/` as listed in each `MANIFEST.txt` (see `3rdparty/README.md`). To use an SDK from another place, set
  `DXSDK_DIR` to the DirectX SDK directory (the one that holds `Include` and `Lib`), `BINKSDK_DIR` to the directory
  of `binkw32.lib` or `VORBIS_DIR` to that of `vorbisfile.lib`.
- Python 3 (used by small build steps) and your own copy of `JadeEmpire.exe` (file version 1.0.0.0), for its icon,
  its cursors and its signature, extracted once:

  ```
  python scripts/extract_res.py "C:\path\to\JadeEmpire.exe"
  ```

  This writes `dev/Warriors/res/` and checks each file against `scripts/extract_res.sha256`. `dev/Warriors/Warriors.rc`
  compiles the icon and the cursors. These files are not part of the repository.

## Build

```
set VS2003_ROOT=C:\path\to\Microsoft Visual Studio .NET 2003
cmake --preset vc71
cmake --build --preset vc71
```

The result is `build/dev/Warriors/Ship/JadeEmpire.exe`: the original project wrote to `Warriors\Ship` as well. Without the
extracted resources or one of the two import libraries the build ends with the libraries of the projects.

Each source is compiled in its own directory as `.\file.cpp`, the way the original project build named it, with
`/O2 /GS /EHsc /ML`; projects built for the Pentium 4 add `/G7`.

The linker folds identical functions into one copy and keeps one of them. Which copy it keeps depends on every function
in the link, including unreferenced ones that it discards afterwards; those of the original build are not known.
`scripts/keeperfill/generate.py` therefore writes filler units into the build tree when CMake configures: functions that
nothing references and that leave no byte in the executable, listed by size in `scripts/keeperfill/levers.json` (debt
`keeper-election-dead-filler`). They are not game code. The list is solved for one state of the tree: any function
added, removed or resized needs a new solve. While `levers.json` lists no units nothing is generated;
`-DJADE_KEEPER_FILL=OFF` leaves them out.

`JadeEmpire_release` (part of the default build) writes `build/release/JadeEmpire.exe`: the linked executable with what the
original recorded about its build and no source can produce: the build folder in the `__FILE__` texts, compile date and
time, link time stamps, checksum and PDB record (`cmake/release`). They are written in place, so the path of `dev/` must be
as long as the original one, 24 characters (`G:/Odyssey/wt/jade_p/dev`, for example); elsewhere this step is left out. The
publisher's Authenticode signature cannot be made anew: the step appends the one extracted from your own copy, so it needs
`dev/Warriors/res/JadeEmpire.cert`.

## Source comments

A comment above a function gives its address in the original executable (`// PC 0x...`).

# AI Disclaimer

LLMs were used heavily during the development of this source tree reconstruction. Despite this it has been handled
with care and follows strict exactness rules where plausible

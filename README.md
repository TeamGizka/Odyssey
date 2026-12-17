# Odyssey
A reconstruction of the Odyssey game engine

# Dragon Age: Origins

Source tree and build of the PC game executable, `DAOrigins.exe` (version 1.05, build 13263, linked 2011-11-02,
SHA-256 `7e719cac4b6c138ec9114a6089e651c5409c77cffcf0bc58b8ef633c1289859c`). The goal is a tree that compiles to
the same bytes with the original compiler. The work has just started: so far the tree builds the public libraries
that are linked into the executable.

```
dev/          the game, in the folders of the original source
3rdparty/     libraries linked into the executable, from their public sources: zlib 1.2.3, libjpeg 6b, expat 1.95.7
cmake/        toolchain file, platform settings and build helpers
```

## Prerequisites

- Windows, CMake 3.25 or later.
- Visual C++ 2005 Service Pack 1 (`cl` 14.00.50727.762), 32-bit, and a Windows SDK. The compilers of the Windows
  SDK for Windows Vista (February 2007 update) are this build. Set two environment variables:
  - `VC80_ROOT`: the `VC` directory of the compiler (the one that holds `bin`, `include` and `lib`);
  - `WINSDK_ROOT`: the Windows SDK directory (the one that holds `Include` and `Lib`).

## Build

```
set VC80_ROOT=C:\path\to\VC
set WINSDK_ROOT=C:\path\to\Windows SDK
cmake --preset vc80
cmake --build --preset vc80
```

The options are `/O2 /Ob1 /Oy /GS /Gy /GF /MT`, with `/EHsc /GR` for C++.

## Source comments

A comment above a function gives its address in the original executable (`// PC 0x...`).

# AI Disclaimer

LLMs were used heavily during the development of this source tree reconstruction. Despite this it has been handled
with care and follows strict exactness rules where plausible

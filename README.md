# Odyssey
A reconstruction of the Odyssey game engine

# Jade Empire: Special Edition

Source tree and build of the PC game executable, `JadeEmpire.exe` (file version 1.0.0.0, linked 2007-01-23). The
`tier-a` build reproduces `JadeEmpire.exe` byte for byte (see Build).

```
dev/          the game, one folder for each project of the original build: the game itself (Warriors/), the flying
              mini-games (minigame/), the engine libraries (Aurora/, AuroraInterface/, exobase/, script/, ...) and the
              headers they share (CommonInclude/)
3rdparty/     where the DirectX, DbgHelp, Bink and Vorbis SDKs go (not distributed, see below)
cmake/        toolchain file, platform settings and build helpers
scripts/      extract_res.py: copies the icon, cursors and signature out of your JadeEmpire.exe; keeperfill/: the tier-a filler units
```

## Prerequisites

- Windows, CMake 3.25 or later, Python 3 (used by small build steps and `scripts/extract_res.py`).
- A checkout whose `dev/` folder has a path of exactly 24 characters (see "The path of dev/" below).
- Visual Studio .NET 2003 (Visual C++ 7.1, `cl` 13.10.3077) with its Platform SDK. Set the environment variable
  `VS2003_ROOT` to the `Microsoft Visual Studio .NET 2003` directory of that install (the one that holds `Vc7` and
  `Common7`); the presets take the compiler, `nmake`, headers and libraries from there.
- The third-party SDKs, copied into `3rdparty/` as listed in each `MANIFEST.txt` (see `3rdparty/README.md`), and the
  import library `3rdparty/Vorbis/1.1/lib/vorbisfile.lib`, made as its README.md says.
- The icon, cursors and signature of the game, extracted once from your own copy of `JadeEmpire.exe`:

  ```
  python scripts/extract_res.py "C:\path\to\JadeEmpire.exe"
  ```

  This writes `dev/Warriors/res/` (6 files) and checks each file against `scripts/extract_res.sha256`.

None of these files are part of the repository. With them in place the build reads nothing else outside the
repository and the toolchain.

### The path of dev/

`JadeEmpire.exe` records the folder it was built in, `c:\backup\bioware\jadepc`. The build writes that text over its own
folder without moving anything, so the path of `dev/` needs the same length, 24 characters: `C:/code/odyssey-jade/dev`
for example. In another folder the game builds as well, but `release/JadeEmpire.exe` is not written; CMake says so.

## Build

```
set VS2003_ROOT=C:\path\to\Microsoft Visual Studio .NET 2003
cmake --preset tier-a
cmake --build --preset tier-a
```

The executable is written to `build/<preset>/release/JadeEmpire.exe`. The presets compile the same sources with the
same options; they differ only in how the linker lays out the functions:

| Preset | |
|---|---|
| `tier-a` | the default: byte-identical `JadeEmpire.exe` (SHA-256 `38224cc99f054f04f83190a369b82b2bc3ca65de114d780909a8ae2d09dc03c1`). No order file; 18 generated units of unreferenced functions are compiled into `Warriors` (`JADE_KEEPER_FILL=ON`, `scripts/keeperfill/`). |
| `tier-b` | no filler units. The linker places the functions in the order of the shipped file, listed in `cmake/order/jadeempire.txt` (`/ORDER`, `JADE_LINK_ORDER=ON`). Every function is identical to the shipped one; the file as a whole is not (see below). |
| `tier-c` | the source tree alone: no order file, no filler units. Every function is identical to the shipped one, in the linker's default order. |
| `vc71` | the toolchain preset the three above inherit; its default options link the same program as `tier-a`, in `build/vc71/Ship/`. `release/JadeEmpire.exe` is not written: the path of the PDB, recorded too, needs a preset name of 6 letters. |

"Identical" leaves out the addresses a function refers to. The linker folds identical functions into one copy and keeps
one of them. Which copy it keeps depends on every function in the link, including unreferenced ones that it discards
afterwards; those of the original build are not known. In `tier-c` some kept copies therefore sit elsewhere than in the
shipped file (116 of 8,977 functions are out of order). The `tier-a` filler units are never referenced and leave no byte
in the image: their only effect is that every folded group keeps the same copy as the original, which puts every function
and every exception-handling funclet at its original address. They are not game code and exist only for that purpose; the
names of the 18 units are inferred. Their contents (`scripts/keeperfill/levers.json`) fit one state of the sources: after
a change to the functions the build still works, but `tier-a` may keep other copies.

`tier-b` places the kept copies with the order file instead, but an order file can only name functions with external
linkage: 44 static functions, and one folded group whose kept copy is static, follow the listed ones, the import
thunks and the C runtime come behind them, and the exception-handling funclets keep the layout of `tier-c`. After a
change to the sources, write the order file again from the map of a `tier-a` build:

```
python cmake/order/order_file.py from-map build/tier-a/Ship/JadeEmpire.map cmake/order/jadeempire.txt
```

Targets: `JadeEmpire` links `Ship/JadeEmpire.exe` in the build directory; `JadeEmpire_release` (part of the default build)
writes `release/JadeEmpire.exe` from it: the build folder, date and time the compiler recorded
(`cmake/release/release_strings.py`), then the link time stamps, checksum, PDB record and signature of the shipped file
(`cmake/release/release_header.py`).

## Addresses

A comment on a function definition gives the address of that function in the released executable:

```
// PC 0x005A1230
```

`PC` is the virtual address in `JadeEmpire.exe`. It is left out where the function has no single address in that image
(inlined everywhere, a template with several instances, or not located). Six functions carry `// Xbox 0x...` instead,
the virtual address in the Xbox executable (`default.xbe`).

A function that is compiled but has no copy in the executable (the linker removed it, nothing calls it) carries
`// Dead code: not in the PC executable` on the line above its definition instead of an address.

# AI Disclaimer

LLMs were used heavily during the development of this source tree reconstruction. Despite this it has been handled
with care and follows strict exactness rules where plausible

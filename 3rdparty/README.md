# 3rdparty/

Third-party SDKs the game is built against, in a versioned `<SDK>/<version>/` layout beside the game tree (`dev/`).
The SDK files are not distributed with this repository: copy them from your own SDK installs into the paths listed
in each directory's `MANIFEST.txt`, which also gives the SHA-256 every file must have. Only the README, manifest
and build files are tracked.

| Directory | SDK | Use |
|---|---|---|
| `DirectX/9.0c-feb2006/` | DirectX SDK, February 2006 | headers, and the libraries of Direct3D 9, D3DX (`d3dx9_29`), DirectSound, DirectInput 8 and XInput (`XINPUT9_1_0`) |
| `DbgHelp/6.5.3.8/` | Debugging Tools for Windows 6.5.3.8 | `dbghelp.h` and `dbghelp.lib` |
| `Bink/1.6c/` | Bink 1.6c (TeamGizka BinkSDK, branch `1.6c`) | `bink.h` (with `radbase.h` of 1.6b), and `binkw32.lib`, the import library the game links |
| `Bink/1.8d/` | Bink 1.8d (TeamGizka BinkSDK, branch `1.8d`) | the `binkw32.dll` shipped beside the game, and its headers; not used by the build |
| `Vorbis/1.1/` | Ogg Vorbis 1.1 | the headers of Ogg and Vorbis, and `vorbisfile.lib`, the import library the game links, made from `vorbisfile.def` |

There is no Miles Sound System here: the game does not import it, its sound goes through DirectSound and Vorbis.

The compiler and its Platform SDK are not kept here; the environment variable `VS2003_ROOT` names their install (see the
README.md of the repository).

Three environment variables name a directory outside the tree to use in place of the one here: `DXSDK_DIR` (the one that
holds `Include` and `Lib`), `BINKSDK_DIR` (the one that holds `binkw32.lib`; `bink.h` and `radbase.h` stand beside it or
in `Bink/1.6c/include/`) and `VORBIS_DIR` (the one that holds `vorbisfile.lib`). `cmake/ThirdParty.cmake` makes the choice.

# 3rdparty/

Third-party SDKs the game is built against, in a versioned `<SDK>/<version>/` layout beside the game tree (`dev/`).
The SDK files are not distributed with this repository: copy them from your own SDK installs into the paths listed
in each directory's `MANIFEST.txt`, which also gives the SHA-256 every file must have. Only the README, manifest
and build files are tracked.

| Directory | SDK | Use |
|---|---|---|
| `DirectX/9.0c-feb2006/` | DirectX SDK, February 2006 | headers and the libraries of Direct3D 9, D3DX, DirectSound, DirectInput 8 and XInput |
| `DbgHelp/6.5.3.8/` | Debugging Tools for Windows 6.5.3.8 | `dbghelp.h` and `dbghelp.lib` |
| `Bink/1.6c/` | Bink 1.6c | headers (`bink.h`, and `radbase.h` of 1.6b) and `binkw32.lib` the game links |
| `Bink/1.8d/` | Bink 1.8d | the `binkw32.dll` shipped beside the game, and its headers; not used by the build |
| `Vorbis/1.1/` | Ogg Vorbis 1.1 | headers of Ogg and Vorbis, and `vorbisfile.lib` the game links, made from `vorbisfile.def` (see its README.md) |

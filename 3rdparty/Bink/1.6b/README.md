# Bink 1.6b

`lib/binkw32.lib` is the import library the build links: the release import library of the Bink 1.6b reconstruction
(TeamGizka BinkSDK, branch `1.6b`), identical to the shipped SDK library. It is the same file as in the tree of
Knights of the Old Republic II (branch `k2`, `3rdparty/Bink/1.6b/`).

JadeEmpire.exe records an import hint for each of its 13 Bink functions, taken from the import library it was linked with
(the place of the function among the exports of the DLL the library was made for). 13 of 13 equal those of this library;
of the import library of Bink 1.8d, the version of the `binkw32.dll` shipped beside the game (`../1.8d/`), 1 of 13 does.

Open: 1.6b or 1.6c. The import library of Bink 1.6c (TeamGizka BinkSDK, branch `1.6c`, files of the SDK without source) is
another file, SHA-256 `95699a24cfbb1cdf1cb63c3104a40706ec0cc4966709693b9901e419e4c41b51`, but it has the same 84 functions
with the same hints and was made with the same library tool, so the executable does not show which of the two was
used. 1.6b is taken here because it can be built from source.

No Bink header is needed: `dev/exomovieplayer/exomovieplayer.cpp` declares the functions it uses.

With the environment variable `BINKSDK_DIR` set, the build takes `binkw32.lib` from that directory instead.

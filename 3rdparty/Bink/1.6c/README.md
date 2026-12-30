# Bink 1.6c

`lib/binkw32.lib` is the import library the build links: that of the Bink 1.6c SDK (TeamGizka BinkSDK, branch `1.6c`,
files of the SDK without source).

JadeEmpire.exe records an import hint for each of its 13 Bink functions, taken from the import library it was linked with
(the place of the function among the exports of the DLL the library was made for). 13 of 13 equal those of this library;
of the import library of Bink 1.8d, the version of the `binkw32.dll` shipped beside the game (`../1.8d/`), 1 of 13 does.

The executable does not show whether 1.6b or 1.6c was used. The import library of 1.6b (SHA-256
`9ee2752bdd9a48ca12ea11bd122bf13be0d8db76b6ceb36e20e33bd68708c99c`, the one Knights of the Old Republic II is built with)
has the same 84 functions with the same hints and differs from this one in its dates only, so either gives the same
executable. 1.6c is taken from the Xbox release of the game: the Bink library in it uses a `BINK` structure of 0x394
bytes, the size since 1.6c, where 1.6b and the Xbox release of Knights of the Old Republic II have 0x38C. That is
evidence for the Bink version the team had in 2005, not for this file itself, and a release between 1.6c and 1.8d is
not excluded.

`include/` holds the headers `dev/exomovieplayer/exomovieplayer.cpp` compiles against:

- `bink.h` is that of the Bink 1.6c SDK (`BINKVERSION "1.6c"`, `BINKDATE "2004-01-20"`), the same file as on the branch
  `1.6c`. That branch has no `radbase.h`, which `bink.h` includes.
- `radbase.h` is that of the Bink 1.6b SDK (BinkSDK, branch `1.6b`, `sdk/radbase.h`). It is not shown to be the 1.6c
  file, but it fits: the branch `1.8d` has the same text, and `bink.h` of 1.6c uses nothing from it that `bink.h` of
  1.6b does not use.

With the environment variable `BINKSDK_DIR` set, the build takes `binkw32.lib` from that directory instead, and the two
headers too if they stand beside it; otherwise the headers come from `include/` here.

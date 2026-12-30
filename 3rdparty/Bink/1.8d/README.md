# Bink 1.8d

`redist/binkw32.dll` is the Bink library shipped beside the game (1.8d, linked 2005-06-25). The TeamGizka BinkSDK
repository, branch `1.8d`, holds its reconstruction from source; the release DLL that branch builds is identical to
the shipped one. `include/` holds the public headers of that branch (bink.h, rad3d.h, radbase.h); bink.h is reconstructed
from the DLL.

Kept for reference; the build does not use it. The game was linked with the import library of an earlier version, see
`../1.6c/README.md`.

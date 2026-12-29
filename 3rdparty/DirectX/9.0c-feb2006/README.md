# DirectX SDK, February 2006

`Include/` and `Lib/x86/` of the DirectX 9.0c SDK, February 2006, the release whose D3DX library is `d3dx9_29`, the one
JadeEmpire.exe imports. `Include/` is the SDK's whole directory: it is searched ahead of the headers of the compiler. Of
`Lib/x86/` the build needs the seven libraries of the manifest; XInput (`XINPUT9_1_0`) is part of this SDK.

The files were unpacked from the SDK's installer, `dxsdk_feb2006.exe` (353,500,904 bytes, SHA-1
`c7d6182451e62ad9f4d76a47382e67cb24b2a11f`).

With the environment variable `DXSDK_DIR` set, the build takes the SDK from that directory instead.

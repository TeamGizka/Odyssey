#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include <d3d9.h>

// The device the render system drives; laid out as far as the Aurora
// renderer reads it (the Warriors Lti files declare the rest).
class RenderDevice
{
public:
    unsigned char m_abReserved[0x510];
    DWORD m_nMaxSimultaneousTextures;
    unsigned char m_abReserved514[0x5E8 - 0x514];
    IDirect3DDevice9* m_pD3DDevice;
    int m_nReserved5EC;
    int m_nReserved5F0;
};

extern bool g_bDeviceResetting;

class RenderSystem
{
public:
    static bool CheckDevice();
    static bool LogError(HRESULT hResult, const char* sFile, int nLine);
    static void Log(const char* sFormat, ...);

    static RenderDevice* pCurDev;
};

#endif

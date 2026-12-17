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
    unsigned char m_abReserved514[0x540 - 0x514];
    DWORD m_dwVertexShaderVersion;
    unsigned char m_abReserved544[0x548 - 0x544];
    DWORD m_dwPixelShaderVersion;
    unsigned char m_abReserved54C[0x568 - 0x54C];
    DWORD m_dwDeclTypes;
    unsigned char m_abReserved56C[0x5E8 - 0x56C];
    IDirect3DDevice9* m_pD3DDevice;
    int m_nReserved5EC;
    int m_nReserved5F0;
};

extern bool g_bDeviceResetting;

// The device settings the render paths read.
struct RenderSettings
{
    int m_anReserved00[5];
    bool m_bReserved14;
    bool m_bReserved15;
    bool m_bSoftwareSkinning;
    bool m_bReserved17;
    int m_anReserved18[2];
    bool m_bReserved20;
    bool m_bReserved21;
    bool m_bMotionTrails;
    bool m_bReserved23;
};

class RenderSystem
{
public:
    static bool CheckDevice();
    static bool LogError(HRESULT hResult, const char* sFile, int nLine);
    static void Log(const char* sFormat, ...);
    static void Shutdown();

    static RenderDevice* pCurDev;
    static RenderSettings r_settings;
};

#endif

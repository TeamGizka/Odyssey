#ifndef RENDERDEVICE_H
#define RENDERDEVICE_H
#include <d3d9.h>
#include "linklist2.h"

class DisplayMode;

// A graphics adapter, its display modes and the device made on it (1524 bytes).
class RenderDevice : public LinkList2<RenderDevice>
{
public:
    RenderDevice(UINT nAdapter);
    ~RenderDevice();

    HRESULT Init();
    HRESULT Reset();
    void Shutdown(bool bRelease);
    void SetWindowedMode(UINT nWidth, UINT nHeight);
    void SetFullscreenMode(DisplayMode* pMode);
    void SetAntiAliasing(UINT nType);
    DisplayMode* GetDisplayMode(UINT nWidth, UINT nHeight, UINT nBitsPerPixel, UINT nRefreshRate);
    DisplayMode* GetDisplayMode(int nMode);
    UINT GetNumModes() { return m_nModes; }
    UINT countRefreshRates(UINT nWidth, UINT nHeight, UINT nBitsPerPixel);
    void DumpHardwareInfo();
    float GetMaxDepthValue();

    D3DDISPLAYMODE m_cDesktopMode;          // +16
    DisplayMode* m_pWindowedMode;           // +32
    DisplayMode* m_pModes;                  // +36
    int m_nModes;                           // +40
    UINT m_nAdapter;                        // +44
    D3DADAPTER_IDENTIFIER9 m_cIdentifier;   // +48
    D3DCAPS9 m_cCaps;                       // +1148
    D3DPRESENT_PARAMETERS m_cPresent;       // +1452
    DisplayMode* m_pCurMode;                // +1508
    IDirect3DDevice9* m_pD3DDevice;         // +1512
    union
    {
        DWORD m_dwDeviceFlags;              // +1516
        struct
        {
            BYTE m_nDeviceFlags : 4;
            BYTE m_bSoftwareVertices : 1;
        };
    };
    DWORD m_bWindowed : 1;                  // +1520
    DWORD m_dwModeFlagsUnused : 31;
};
extern bool g_bUseVertexOpts;

#endif

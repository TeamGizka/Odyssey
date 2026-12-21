#ifndef DISPLAYMODE_H
#define DISPLAYMODE_H

#include <d3d9.h>
#include "linklist2.h"

// What a surface format of a display mode can be used for
#define SURFACE_FORMAT_RGB              0x001
#define SURFACE_FORMAT_ALPHA            0x002
#define SURFACE_FORMAT_DEPTH            0x004
#define SURFACE_FORMAT_STENCIL          0x008
#define SURFACE_FORMAT_DEPTHSTENCIL     0x200
#define SURFACE_FORMAT_TEXTURE          0x400
#define SURFACE_FORMAT_RENDERTARGET     0x800

// A texture or depth format of a display mode (28 bytes).
class SurfaceFormat : public LinkList2<SurfaceFormat>
{
public:
    D3DFORMAT m_eFormat;                    // +16
    BYTE m_nRgbBits;                        // +20
    BYTE m_nAlphaBits;                      // +21
    BYTE m_nDepthBits;                      // +22
    BYTE m_nStencilBits;                    // +23
    DWORD m_dwFlags;                        // +24
};

// A multisample type of a display mode (20 bytes).
class MultiSampleType : public LinkList2<MultiSampleType>
{
public:
    D3DMULTISAMPLE_TYPE m_eType;            // +16
};

// A resolution of a device and the formats it allows (64 bytes).
class DisplayMode : public LinkList2<DisplayMode>
{
public:
    DisplayMode(UINT nWidth, UINT nHeight, D3DFORMAT eFormat, UINT nRefreshRate, UINT nMode, UINT nAdapter, bool bWindowed);
    ~DisplayMode();

    virtual int NodeCompare(DisplayMode* pOther);

    static BYTE rgb_bpp(D3DFORMAT eFormat);
    static BYTE alpha_bpp(D3DFORMAT eFormat);
    static BYTE bpp(D3DFORMAT eFormat);

    MultiSampleType* GetMultiSampleType(UINT nType);
    SurfaceFormat* GetBestStencilFormat();
    UINT GetWidth() { return m_nWidth; }
    UINT GetHeight() { return m_nHeight; }
    UINT GetBitsPerPixel() { return m_nBitsPerPixel; }
    UINT GetRefreshRate() { return m_nRefreshRate; }
    float GetAspectRatio() { return (float)GetWidth() / (float)GetHeight(); }

    UINT m_nWidth;                          // +16
    UINT m_nHeight;                         // +20
    D3DFORMAT m_eFormat;                    // +24
    UINT m_nBitsPerPixel;                   // +28
    UINT m_nMode;                           // +32
    UINT m_nRefreshRate;                    // +36
    SurfaceFormat* m_pDepthFormats;         // +40
    UINT m_nDepthFormats;                   // +44
    SurfaceFormat* m_pTextureFormats;       // +48
    UINT m_nTextureFormats;                 // +52
    MultiSampleType* m_pMultiSampleTypes;   // +56
    UINT m_nMultiSampleTypes;               // +60

private:
    void computeDepthFormats(int nAdapter);
    void computeTextureFormats(int nAdapter);
    void computeMultiSamples(int nAdapter, bool bWindowed);
};

#endif

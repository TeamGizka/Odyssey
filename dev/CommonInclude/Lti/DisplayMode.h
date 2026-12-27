#ifndef DISPLAYMODE_H
#define DISPLAYMODE_H

#include <d3d9.h>
#include "linklist2.h"

// What a pixel format of a display mode can be used for
#define PIXEL_FORMAT_RGB                0x001
#define PIXEL_FORMAT_ALPHA              0x002
#define PIXEL_FORMAT_DEPTH              0x004
#define PIXEL_FORMAT_STENCIL            0x008
#define PIXEL_FORMAT_DEPTHSTENCIL       0x200
#define PIXEL_FORMAT_TEXTURE            0x400
#define PIXEL_FORMAT_RENDERTARGET       0x800

// A texture or depth format of a display mode (28 bytes).
class PixelFormat : public LinkList2<PixelFormat>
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
    static BYTE depth_bpp(D3DFORMAT eFormat);
    static BYTE stencil_bpp(D3DFORMAT eFormat);

    MultiSampleType* GetMultiSampleType(UINT nType);
    PixelFormat* GetBestStencilFormat();
    UINT GetDepthTextureCount();
    UINT GetStencilFormatCount();
    UINT GetTexRenderCount();
    bool IsTexRenderFormat(D3DFORMAT eFormat);
    PixelFormat* GetBestDepthFormat();
    PixelFormat* GetBestDepthTexture();
    PixelFormat* GetBestTexFormat();
    PixelFormat* GetBestTexRender();
    MultiSampleType* GetBestMultiSampleType();
    PixelFormat* GetWorstDepthFormat();
    PixelFormat* GetWorstDepthTexture();
    PixelFormat* GetWorstStencilFormat();
    PixelFormat* GetWorstTexFormat();
    PixelFormat* GetWorstTexRender();
    PixelFormat* GetNextDepthFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetNextDepthStencilFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetNextDepthTexture(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetNextStencilFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetNextTexFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetNextTexRender(PixelFormat* pFormat, bool bWrap);
    MultiSampleType* GetNextMultiSampleType(MultiSampleType* pType, bool bWrap);
    PixelFormat* GetPrevDepthFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetPrevDepthStencilFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetPrevDepthTexture(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetPrevStencilFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetPrevTexFormat(PixelFormat* pFormat, bool bWrap);
    PixelFormat* GetPrevTexRender(PixelFormat* pFormat, bool bWrap);
    MultiSampleType* GetPrevMultiSampleType(MultiSampleType* pType, bool bWrap);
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
    PixelFormat* m_pDepthFormats;           // +40
    UINT m_nDepthFormats;                   // +44
    PixelFormat* m_pTextureFormats;         // +48
    UINT m_nTextureFormats;                 // +52
    MultiSampleType* m_pMultiSampleTypes;   // +56
    UINT m_nMultiSampleTypes;               // +60

private:
    void computeDepthFormats(int nAdapter);
    void computeTextureFormats(int nAdapter);
    void computeMultiSamples(int nAdapter, bool bWindowed);
};

#endif

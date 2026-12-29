///////////////////////////////////////////////////////////////////////////////
//  displaymode.cpp
//
//  A resolution of a device and the formats it allows.
///////////////////////////////////////////////////////////////////////////////

#include "Lti/DisplayMode.h"
#include "Lti/RenderSystem.h"

#define COLOR_FORMATS           18
#define DEPTH_FORMATS           7
#define MULTISAMPLE_TYPES       15

// PC 0x00592FE0
BYTE DisplayMode::rgb_bpp(D3DFORMAT eFormat)
{
    switch (eFormat)
    {
        case D3DFMT_A2B10G10R10:
            return 30;
        case D3DFMT_R8G8B8:
        case D3DFMT_A8R8G8B8:
        case D3DFMT_X8R8G8B8:
            return 24;
        case D3DFMT_R5G6B5:
            return 16;
        case D3DFMT_X1R5G5B5:
        case D3DFMT_A1R5G5B5:
            return 15;
        case D3DFMT_A4R4G4B4:
        case D3DFMT_X4R4G4B4:
            return 12;
        case D3DFMT_R3G3B2:
        case D3DFMT_A8R3G3B2:
        case D3DFMT_DXT1:
        case D3DFMT_DXT2:
        case D3DFMT_DXT3:
        case D3DFMT_DXT4:
        case D3DFMT_DXT5:
            return 8;
        default:
            return 0;
    }
}

// PC 0x00593070
BYTE DisplayMode::alpha_bpp(D3DFORMAT eFormat)
{
    switch (eFormat)
    {
        case D3DFMT_A2B10G10R10:
            return 2;
        case D3DFMT_X1R5G5B5:
        case D3DFMT_A1R5G5B5:
            return 1;
        case D3DFMT_A4R4G4B4:
        case D3DFMT_X4R4G4B4:
            return 4;
        case D3DFMT_A8R8G8B8:
        case D3DFMT_X8R8G8B8:
        case D3DFMT_A8R3G3B2:
        case D3DFMT_DXT1:
        case D3DFMT_DXT2:
        case D3DFMT_DXT3:
        case D3DFMT_DXT4:
        case D3DFMT_DXT5:
            return 8;
        default:
            return 0;
    }
}

// The depth and the stencil bits of a depth format
BYTE DisplayMode::depth_bpp(D3DFORMAT eFormat)
{
    switch (eFormat)
    {
        case D3DFMT_D15S1:
            return 15;
        case D3DFMT_D16_LOCKABLE:
        case D3DFMT_D16:
            return 16;
        case D3DFMT_D24X8:
        case D3DFMT_D24X4S4:
        case D3DFMT_D24S8:
            return 24;
        case D3DFMT_D32:
            return 32;
        default:
            return 0;
    }
}

BYTE DisplayMode::stencil_bpp(D3DFORMAT eFormat)
{
    switch (eFormat)
    {
        case D3DFMT_D15S1:
            return 1;
        case D3DFMT_D24S8:
            return 8;
        case D3DFMT_D24X4S4:
            return 4;
        default:
            return 0;
    }
}

// PC 0x005930F0
int DisplayMode::NodeCompare(DisplayMode* pOther)
{
    if (pOther->GetWidth() < m_nWidth)
        return -1;
    else if (pOther->GetWidth() > m_nWidth)
        return 1;
    if (pOther->GetHeight() < m_nHeight)
        return -1;
    else if (pOther->GetHeight() > m_nHeight)
        return 1;
    if (pOther->GetBitsPerPixel() < m_nBitsPerPixel)
        return -1;
    else if (pOther->GetBitsPerPixel() > m_nBitsPerPixel)
        return 1;
    if (pOther->GetRefreshRate() < m_nRefreshRate)
        return -1;
    if (pOther->GetRefreshRate() > m_nRefreshRate)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00593300
void DisplayMode::computeDepthFormats(int nAdapter)
{
    static D3DFORMAT depth_modes[DEPTH_FORMATS] =
    {
        D3DFMT_D15S1, D3DFMT_D16_LOCKABLE, D3DFMT_D16, D3DFMT_D24X8, D3DFMT_D24X4S4, D3DFMT_D24S8, D3DFMT_D32
    };

    m_pDepthFormats = NULL;
    m_nDepthFormats = 0;
    UINT nDevice = nAdapter < 0 && RenderSystem::pCurDev ? RenderSystem::pCurDev->m_nAdapter : 0;
    for (UINT i = 0; i < DEPTH_FORMATS; i++)
    {
        if (RenderSystem::lpD3D->CheckDeviceFormat(nDevice, D3DDEVTYPE_HAL, m_eFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, depth_modes[i]) == D3D_OK &&
            RenderSystem::lpD3D->CheckDepthStencilMatch(nDevice, D3DDEVTYPE_HAL, m_eFormat, m_eFormat, depth_modes[i]) == D3D_OK)
        {
            bool bTexture = RenderSystem::lpD3D->CheckDeviceFormat(nDevice, D3DDEVTYPE_HAL, m_eFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE,
                                                                  depth_modes[i]) == D3D_OK;
            PixelFormat* pFormat = new PixelFormat;
            pFormat->m_nRgbBits = 0;
            pFormat->m_nAlphaBits = 0;
            pFormat->m_nDepthBits = depth_bpp(depth_modes[i]);
            pFormat->m_nStencilBits = stencil_bpp(depth_modes[i]);
            pFormat->m_eFormat = depth_modes[i];
            pFormat->m_dwFlags = PIXEL_FORMAT_DEPTHSTENCIL | PIXEL_FORMAT_DEPTH;
            if (pFormat->m_nStencilBits > 0)
                pFormat->m_dwFlags |= PIXEL_FORMAT_STENCIL;
            if (bTexture)
                pFormat->m_dwFlags |= PIXEL_FORMAT_TEXTURE;
            pFormat->InsertTail(&m_pDepthFormats);
            m_nDepthFormats++;
        }
    }
}

// PC 0x005931E0
void DisplayMode::computeTextureFormats(int nAdapter)
{
    static D3DFORMAT tex_fmt[COLOR_FORMATS] =
    {
        D3DFMT_A2B10G10R10, D3DFMT_A8R8G8B8, D3DFMT_X8R8G8B8, D3DFMT_R8G8B8, D3DFMT_R5G6B5, D3DFMT_A1R5G5B5,
        D3DFMT_X1R5G5B5, D3DFMT_A4R4G4B4, D3DFMT_X4R4G4B4, D3DFMT_A8R3G3B2, D3DFMT_R3G3B2, D3DFMT_P8,
        D3DFMT_YUY2, D3DFMT_DXT1, D3DFMT_DXT2, D3DFMT_DXT3, D3DFMT_DXT4, D3DFMT_DXT5
    };

    m_pTextureFormats = NULL;
    m_nTextureFormats = 0;
    UINT nDevice = nAdapter < 0 && RenderSystem::pCurDev ? RenderSystem::pCurDev->m_nAdapter : 0;
    for (UINT i = 0; i < COLOR_FORMATS; i++)
    {
        if (RenderSystem::lpD3D->CheckDeviceFormat(nDevice, D3DDEVTYPE_HAL, m_eFormat, 0, D3DRTYPE_TEXTURE, tex_fmt[i]) == D3D_OK)
        {
            bool bTarget = RenderSystem::lpD3D->CheckDeviceFormat(nDevice, D3DDEVTYPE_HAL, m_eFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE,
                                                                 tex_fmt[i]) == D3D_OK;
            PixelFormat* pFormat = new PixelFormat;
            pFormat->m_eFormat = tex_fmt[i];
            pFormat->m_nRgbBits = rgb_bpp(tex_fmt[i]);
            pFormat->m_nAlphaBits = alpha_bpp(tex_fmt[i]);
            pFormat->m_nDepthBits = 0;
            pFormat->m_nStencilBits = 0;
            pFormat->m_dwFlags = PIXEL_FORMAT_TEXTURE | PIXEL_FORMAT_ALPHA | PIXEL_FORMAT_RGB;
            if (bTarget)
                pFormat->m_dwFlags |= PIXEL_FORMAT_RENDERTARGET;
            pFormat->InsertHead(&m_pTextureFormats);
            m_nTextureFormats++;
        }
    }
}

// PC 0x005934C0
void DisplayMode::computeMultiSamples(int nAdapter, bool bWindowed)
{
    static D3DMULTISAMPLE_TYPE samp_type[MULTISAMPLE_TYPES] =
    {
        D3DMULTISAMPLE_16_SAMPLES, D3DMULTISAMPLE_15_SAMPLES, D3DMULTISAMPLE_14_SAMPLES, D3DMULTISAMPLE_13_SAMPLES,
        D3DMULTISAMPLE_12_SAMPLES, D3DMULTISAMPLE_11_SAMPLES, D3DMULTISAMPLE_10_SAMPLES, D3DMULTISAMPLE_9_SAMPLES,
        D3DMULTISAMPLE_8_SAMPLES, D3DMULTISAMPLE_7_SAMPLES, D3DMULTISAMPLE_6_SAMPLES, D3DMULTISAMPLE_5_SAMPLES,
        D3DMULTISAMPLE_4_SAMPLES, D3DMULTISAMPLE_3_SAMPLES, D3DMULTISAMPLE_2_SAMPLES
    };

    m_pMultiSampleTypes = NULL;
    m_nMultiSampleTypes = 0;
    UINT nDevice = nAdapter < 0 && RenderSystem::pCurDev ? RenderSystem::pCurDev->m_nAdapter : 0;
    MultiSampleType* pType;
    for (UINT i = 0; i < MULTISAMPLE_TYPES; i++)
    {
        if (RenderSystem::lpD3D->CheckDeviceMultiSampleType(nDevice, D3DDEVTYPE_HAL, m_eFormat, bWindowed, samp_type[i], NULL) == D3D_OK &&
            RenderSystem::lpD3D->CheckDeviceMultiSampleType(nDevice, D3DDEVTYPE_HAL, m_eFormat, bWindowed, samp_type[i], NULL) == D3D_OK)
        {
            pType = new MultiSampleType;
            pType->m_eType = samp_type[i];
            pType->InsertHead(&m_pMultiSampleTypes);
            m_nMultiSampleTypes++;
        }
    }
    pType = new MultiSampleType;
    pType->m_eType = D3DMULTISAMPLE_NONE;
    pType->InsertHead(&m_pMultiSampleTypes);
    m_nMultiSampleTypes++;
}

// PC 0x005935E0
DisplayMode::DisplayMode(UINT nWidth, UINT nHeight, D3DFORMAT eFormat, UINT nRefreshRate, UINT nMode, UINT nAdapter, bool bWindowed)
{
    m_ppHead = NULL;
    m_pNext = NULL;
    m_pPrev = NULL;
    m_nWidth = nWidth;
    m_nHeight = nHeight;
    m_eFormat = eFormat;
    m_nRefreshRate = nRefreshRate;
    m_nBitsPerPixel = rgb_bpp(eFormat) + alpha_bpp(eFormat);
    m_nMode = nMode;
    computeDepthFormats(nAdapter);
    computeTextureFormats(nAdapter);
    computeMultiSamples(nAdapter, bWindowed);
}

// PC 0x00593690
DisplayMode::~DisplayMode()
{
    Remove();
    while (m_pDepthFormats)
        delete m_pDepthFormats;
    while (m_pTextureFormats)
        delete m_pTextureFormats;
    while (m_pMultiSampleTypes)
        delete m_pMultiSampleTypes;
}

// PC 0x00593150
MultiSampleType* DisplayMode::GetMultiSampleType(UINT nType)
{
    UINT i = 0;
    MultiSampleType* pType = m_pMultiSampleTypes;
    for (; i < nType; pType = pType->GetNext())
    {
        i++;
        if (pType == NULL)
            break;
    }
    return pType;
}

MultiSampleType* DisplayMode::GetBestMultiSampleType()
{
    return m_pMultiSampleTypes->GetTail();
}

MultiSampleType* DisplayMode::GetNextMultiSampleType(MultiSampleType* pType, bool bWrap)
{
    MultiSampleType* pNext = pType->GetNext();
    if (pNext == NULL && bWrap)
        pNext = m_pMultiSampleTypes;
    return pNext;
}

MultiSampleType* DisplayMode::GetPrevMultiSampleType(MultiSampleType* pType, bool bWrap)
{
    if (m_pMultiSampleTypes != pType)
        return pType->m_pPrev;
    if (bWrap)
        return pType->GetTail();
    return NULL;
}

PixelFormat* DisplayMode::GetBestTexFormat()
{
    return m_pTextureFormats->GetTail();
}

PixelFormat* DisplayMode::GetWorstTexFormat()
{
    PixelFormat* pFormat = m_pTextureFormats;
    while (pFormat)
    {
        if (pFormat->m_eFormat < D3DFMT_UYVY)
            return pFormat;
        pFormat = pFormat->GetNext();
    }
    return NULL;
}

PixelFormat* DisplayMode::GetNextTexFormat(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pNext = pFormat->GetNext();
    if (pNext == NULL && bWrap)
        pNext = GetWorstTexFormat();
    return pNext;
}

PixelFormat* DisplayMode::GetPrevTexFormat(PixelFormat* pFormat, bool bWrap)
{
    if (m_pTextureFormats != pFormat)
        return pFormat->m_pPrev;
    if (bWrap)
        return pFormat->GetTail();
    return NULL;
}

UINT DisplayMode::GetDepthTextureCount()
{
    UINT nCount = 0;
    for (PixelFormat* pFormat = m_pDepthFormats; pFormat; pFormat = pFormat->GetNext())
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_TEXTURE)
            nCount++;
    }
    return nCount;
}

PixelFormat* DisplayMode::GetBestDepthTexture()
{
    PixelFormat* pBest = NULL;
    for (PixelFormat* pFormat = m_pDepthFormats; pFormat; pFormat = pFormat->GetNext())
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_TEXTURE)
            pBest = pFormat;
    }
    return pBest;
}

PixelFormat* DisplayMode::GetWorstDepthTexture()
{
    PixelFormat* pFormat = m_pDepthFormats;
    while (pFormat)
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_TEXTURE)
            return pFormat;
        pFormat = pFormat->GetNext();
    }
    return NULL;
}

PixelFormat* DisplayMode::GetNextDepthTexture(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pNext = pFormat->GetNext();
    while (pNext != pFormat)
    {
        if (pNext == NULL)
        {
            if (!bWrap)
                return NULL;
            pNext = m_pDepthFormats;
        }
        else
        {
            if (pNext->m_dwFlags & PIXEL_FORMAT_TEXTURE)
                return pNext;
            pNext = pNext->GetNext();
        }
    }
    return pFormat;
}

PixelFormat* DisplayMode::GetPrevDepthTexture(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pPrev = pFormat->m_pPrev;
    while (pPrev != pFormat)
    {
        if (pPrev == NULL)
        {
            if (!bWrap)
                return NULL;
            pPrev = m_pDepthFormats->GetTail();
        }
        else
        {
            if (pPrev->m_dwFlags & PIXEL_FORMAT_TEXTURE)
                return pPrev;
            pPrev = pPrev->m_pPrev;
        }
    }
    return pFormat;
}

UINT DisplayMode::GetTexRenderCount()
{
    UINT nCount = 0;
    for (PixelFormat* pFormat = m_pTextureFormats; pFormat; pFormat = pFormat->GetNext())
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_RENDERTARGET)
            nCount++;
    }
    return nCount;
}

PixelFormat* DisplayMode::GetBestTexRender()
{
    PixelFormat* pBest = NULL;
    for (PixelFormat* pFormat = m_pTextureFormats; pFormat; pFormat = pFormat->GetNext())
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_RENDERTARGET)
            pBest = pFormat;
    }
    return pBest;
}

PixelFormat* DisplayMode::GetWorstTexRender()
{
    PixelFormat* pFormat = m_pTextureFormats;
    while (pFormat)
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_RENDERTARGET)
            return pFormat;
        pFormat = pFormat->GetNext();
    }
    return NULL;
}

PixelFormat* DisplayMode::GetNextTexRender(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pNext = pFormat->GetNext();
    while (pNext != pFormat)
    {
        if (pNext == NULL)
        {
            if (!bWrap)
                return NULL;
            pNext = m_pTextureFormats;
        }
        else
        {
            if (pNext->m_dwFlags & PIXEL_FORMAT_RENDERTARGET)
                return pNext;
            pNext = pNext->GetNext();
        }
    }
    return pFormat;
}

PixelFormat* DisplayMode::GetPrevTexRender(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pPrev = pFormat->m_pPrev;
    while (pPrev != pFormat)
    {
        if (pPrev == NULL)
        {
            if (!bWrap)
                return NULL;
            pPrev = m_pTextureFormats->GetTail();
        }
        else
        {
            if (pPrev->m_dwFlags & PIXEL_FORMAT_RENDERTARGET)
                return pPrev;
            pPrev = pPrev->m_pPrev;
        }
    }
    return pFormat;
}

bool DisplayMode::IsTexRenderFormat(D3DFORMAT eFormat)
{
    for (PixelFormat* pFormat = m_pTextureFormats; pFormat; pFormat = pFormat->GetNext())
    {
        if (pFormat->m_eFormat == eFormat && (pFormat->m_dwFlags & PIXEL_FORMAT_RENDERTARGET))
            return true;
    }
    return false;
}

PixelFormat* DisplayMode::GetBestDepthFormat()
{
    return m_pDepthFormats->GetTail();
}

PixelFormat* DisplayMode::GetWorstDepthFormat()
{
    return m_pDepthFormats;
}

PixelFormat* DisplayMode::GetNextDepthFormat(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pNext = pFormat->GetNext();
    if (pNext == NULL && bWrap)
        pNext = m_pDepthFormats;
    return pNext;
}

PixelFormat* DisplayMode::GetPrevDepthFormat(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pPrev = pFormat->m_pPrev;
    if (pPrev == NULL && bWrap)
        pPrev = m_pDepthFormats->GetTail();
    return pPrev;
}

UINT DisplayMode::GetStencilFormatCount()
{
    UINT nCount = 0;
    for (PixelFormat* pFormat = m_pDepthFormats; pFormat; pFormat = pFormat->GetNext())
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_STENCIL)
            nCount++;
    }
    return nCount;
}

// PC 0x00593180
PixelFormat* DisplayMode::GetBestStencilFormat()
{
    PixelFormat* pBest = NULL;
    for (PixelFormat* pFormat = m_pDepthFormats; pFormat; pFormat = pFormat->GetNext())
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_STENCIL)
            pBest = pFormat;
    }
    return pBest;
}

PixelFormat* DisplayMode::GetWorstStencilFormat()
{
    PixelFormat* pFormat = m_pDepthFormats;
    while (pFormat)
    {
        if (pFormat->m_dwFlags & PIXEL_FORMAT_STENCIL)
            return pFormat;
        pFormat = pFormat->GetNext();
    }
    return NULL;
}

PixelFormat* DisplayMode::GetNextStencilFormat(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pNext = pFormat->GetNext();
    while (pNext != pFormat)
    {
        if (pNext == NULL)
        {
            if (!bWrap)
                return NULL;
            pNext = m_pDepthFormats;
        }
        else
        {
            if (pNext->m_dwFlags & PIXEL_FORMAT_STENCIL)
                return pNext;
            pNext = pNext->GetNext();
        }
    }
    return pFormat;
}

PixelFormat* DisplayMode::GetPrevStencilFormat(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pPrev = pFormat->m_pPrev;
    while (pPrev != pFormat)
    {
        if (pPrev == NULL)
        {
            if (!bWrap)
                return NULL;
            pPrev = m_pDepthFormats->GetTail();
        }
        else
        {
            if (pPrev->m_dwFlags & PIXEL_FORMAT_STENCIL)
                return pPrev;
            pPrev = pPrev->m_pPrev;
        }
    }
    return pFormat;
}

PixelFormat* DisplayMode::GetNextDepthStencilFormat(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pNext = pFormat->GetNext();
    while (pNext != pFormat)
    {
        if (pNext == NULL)
        {
            if (!bWrap)
                return NULL;
            pNext = m_pDepthFormats;
        }
        else
        {
            if (pNext->m_dwFlags & PIXEL_FORMAT_STENCIL)
                return pNext;
            pNext = pNext->GetNext();
        }
    }
    return pFormat;
}

PixelFormat* DisplayMode::GetPrevDepthStencilFormat(PixelFormat* pFormat, bool bWrap)
{
    PixelFormat* pPrev = pFormat->m_pPrev;
    while (pPrev != pFormat)
    {
        if (pPrev == NULL)
        {
            if (!bWrap)
                return NULL;
            pPrev = m_pDepthFormats->GetTail();
        }
        else
        {
            if (pPrev->m_dwFlags & PIXEL_FORMAT_STENCIL)
                return pPrev;
            pPrev = pPrev->m_pPrev;
        }
    }
    return pFormat;
}

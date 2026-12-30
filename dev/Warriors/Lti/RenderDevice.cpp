///////////////////////////////////////////////////////////////////////////////
//  RenderDevice.cpp
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//  A graphics adapter and the device made on it.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "../../Math3D/math3d.h"
#include "Lti/RenderSystem.h"
#include "Lti/DisplayMode.h"
#include "Lti/SettingsSerializer.h"
#include "../../Aurora/vertconv.h"

#define WINDOW_POSITION_FLAGS   (SWP_FRAMECHANGED | SWP_NOCOPYBITS)

extern HWND ApplicationWindow;
extern bool g_bUseVertexOpts;
int AurWindowUp();

static void LogMode(const char* sFormat, UINT nWidth, UINT nHeight, D3DFORMAT eFormat, const D3DFORMAT& eDepthFormat, UINT nRefreshRate)
{
    RenderSystem::Log(sFormat, nWidth, nHeight, RenderSystem::FormatName(eFormat), RenderSystem::FormatName(eDepthFormat), nRefreshRate);
}

//
//
//
//
//
//
//
//
//
//
//

// PC 0x005964D0
RenderDevice::RenderDevice(UINT nAdapter)
{
    m_nAdapter = nAdapter;
    m_pModes = NULL;
    m_nModes = 0;
    m_pCurMode = NULL;
    m_pD3DDevice = NULL;
    m_bWindowed = FALSE;
    m_dwModeFlagsUnused = 0;
    m_dwDeviceFlags = 0;
    memset(&m_cPresent, 0, sizeof(m_cPresent));
    m_cPresent.BackBufferCount = 1;
    m_cPresent.SwapEffect = D3DSWAPEFFECT_DISCARD;
    m_cPresent.EnableAutoDepthStencil = TRUE;
    m_cPresent.hDeviceWindow = ApplicationWindow;

    D3DFORMAT aFormats[] = { D3DFMT_X8R8G8B8, D3DFMT_R5G6B5 };
    UINT anBits[] = { 32, 16 };
    HRESULT hResult = RenderSystem::lpD3D->GetAdapterIdentifier(m_nAdapter, 0, &m_cIdentifier);
    if (RenderSystem::LogError(hResult, __FILE__, __LINE__))
        RenderSystem::Log("  GetAdapterIdentifier() fails!\n");
    hResult = RenderSystem::lpD3D->GetDeviceCaps(m_nAdapter, D3DDEVTYPE_HAL, &m_cCaps);
    if (RenderSystem::LogError(hResult, __FILE__, __LINE__))
        RenderSystem::Log("  GetDeviceCaps() fails!\n");

    hResult = RenderSystem::lpD3D->GetAdapterDisplayMode(m_nAdapter, &m_cDesktopMode);
    if (RenderSystem::LogError(hResult, __FILE__, __LINE__))
        RenderSystem::Log("  GetAdapterDisplayMode() fails!\n");
    m_pWindowedMode = new DisplayMode(m_cDesktopMode.Width, m_cDesktopMode.Height, m_cDesktopMode.Format, m_cDesktopMode.RefreshRate, 0, m_nAdapter, true);
    if (m_pWindowedMode == NULL)
        RenderSystem::Log("  Out of memory creating desktop mode!\n");
    DisplayMode* pMode;
    for (UINT i = 0; i < 2; i++)
    {
        D3DFORMAT eFormat = aFormats[i];
        UINT nCount = RenderSystem::lpD3D->GetAdapterModeCount(m_nAdapter, eFormat);
        for (UINT nMode = 0; nMode < nCount; nMode++)
        {
            D3DDISPLAYMODE cMode;
            //
            hResult = RenderSystem::lpD3D->EnumAdapterModes(m_nAdapter, eFormat, nMode, &cMode);
            if (RenderSystem::LogError(hResult, __FILE__, __LINE__))
                continue;
            if (cMode.Width < DEFAULT_WIDTH || cMode.Height < DEFAULT_HEIGHT)
                continue;
            if (GetDisplayMode(cMode.Width, cMode.Height, anBits[i], cMode.RefreshRate) == NULL)
            {
                DisplayMode* pNewMode = new DisplayMode(cMode.Width, cMode.Height, cMode.Format, cMode.RefreshRate, m_nModes, m_nAdapter, false);
                pNewMode->InsertSorted(&m_pModes, true);
                m_nModes++;
            }
        }
    }
    UINT nIndex = 0;
    for (pMode = m_pModes; pMode; pMode = pMode->m_pNext)
        pMode->m_nMode = nIndex++;
    g_bUseVertexOpts = SettingsSerializer::GetSetting("Render", "VertexOpt", 1, false, true) != 0;
}

// PC 0x00596350
RenderDevice::~RenderDevice()
{
    Shutdown(true);
    while (m_pModes)
        delete m_pModes;
    delete m_pWindowedMode;
    Remove();
}

// PC 0x00595DA0
void RenderDevice::Shutdown(bool bRelease)
{
    if (m_pD3DDevice && bRelease)
    {
        m_pD3DDevice->Release();
        m_pD3DDevice = NULL;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00596190
HRESULT RenderDevice::Init()
{
    if (m_pD3DDevice)
        return Reset();
    DWORD dwBehavior = m_bSoftwareVertices ? D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED
                                                                        : D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
    HRESULT hResult = RenderSystem::lpD3D->CreateDevice(m_nAdapter, D3DDEVTYPE_HAL, ApplicationWindow, dwBehavior, &m_cPresent, &m_pD3DDevice);
    if (hResult != D3D_OK)
    {
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        RenderSystem::Log("  Error creating D3D device for adapter %u!\r\n  ", m_nAdapter);
        m_pD3DDevice = NULL;
    }
    else
    {
        RenderSystem::Log("  Created HAL Device.  Texture Mem = %uMB\r\n", m_pD3DDevice->GetAvailableTextureMem() >> 20);
    }
    InitVertexConv();
    return hResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00595DD0
HRESULT RenderDevice::Reset()
{
    if (m_pD3DDevice == NULL)
        return D3D_OK;
    HRESULT hResult = m_pD3DDevice->Reset(&m_cPresent);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    return hResult;
}

// PC 0x00595E10
void RenderDevice::SetWindowedMode(UINT nWidth, UINT nHeight)
{
    if (nWidth > m_cDesktopMode.Width)
        nWidth = m_cDesktopMode.Width;
    if (nHeight > m_cDesktopMode.Height)
        nHeight = m_cDesktopMode.Height;
    m_cPresent.BackBufferWidth = nWidth;
    m_cPresent.BackBufferHeight = nHeight;
    m_cPresent.BackBufferFormat = m_cDesktopMode.Format;
    m_cPresent.Windowed = TRUE;
    m_cPresent.PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT;
    m_cPresent.FullScreen_RefreshRateInHz = 0;
    if (m_pWindowedMode->GetBestStencilFormat())
        m_cPresent.AutoDepthStencilFormat = m_pWindowedMode->GetBestStencilFormat()->m_eFormat;
    else if (m_pWindowedMode->GetBitsPerPixel() == 32)
        m_cPresent.AutoDepthStencilFormat = D3DFMT_D24S8;
    else if (m_pWindowedMode->GetBitsPerPixel() == 16)
        m_cPresent.AutoDepthStencilFormat = D3DFMT_D16;

    RECT cRect;
    cRect.left = 0;
    cRect.top = 0;
    cRect.right = nWidth;
    cRect.bottom = nHeight;
    ShowWindow(ApplicationWindow, SW_SHOWMINIMIZED);
    AdjustWindowRect(&cRect, WS_OVERLAPPEDWINDOW, FALSE);
    SetWindowLong(ApplicationWindow, GWL_STYLE, WS_OVERLAPPEDWINDOW);
    SetWindowPos(ApplicationWindow, HWND_NOTOPMOST, 0, 0, cRect.right - cRect.left, cRect.bottom - cRect.top, WINDOW_POSITION_FLAGS);
    ShowWindow(ApplicationWindow, SW_RESTORE);
    AurWindowUp();
    RECT cWindow;
    GetWindowRect(ApplicationWindow, &cWindow);
    if (cWindow.left != 0 || cWindow.top != 0 || cWindow.right != cRect.right - cRect.left || cWindow.bottom != cRect.bottom - cRect.top)
        MoveWindow(ApplicationWindow, 0, 0, cRect.right - cRect.left, cRect.bottom - cRect.top, TRUE);

    m_pWindowedMode->m_nWidth = nWidth;
    m_pWindowedMode->m_nHeight = nHeight;
    m_bWindowed = TRUE;
    m_pCurMode = m_pWindowedMode;
    LogMode("  Setting Windowed Mode: %ux%ux%sx%sx%uHz\r\n", m_pCurMode->m_nWidth, m_pCurMode->m_nHeight, m_pCurMode->m_eFormat,
            m_cPresent.AutoDepthStencilFormat, m_pCurMode->GetRefreshRate());
}

// PC 0x00595FE0
void RenderDevice::SetFullscreenMode(DisplayMode* pMode)
{
    m_pCurMode = pMode;
    m_cPresent.BackBufferWidth = pMode->GetWidth();
    m_cPresent.BackBufferHeight = pMode->GetHeight();
    m_cPresent.BackBufferFormat = pMode->m_eFormat;
    m_cPresent.Windowed = FALSE;
    m_cPresent.PresentationInterval = SettingsSerializer::GetSetting("Render", "PresentImmediate", 0, false, true) ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
    m_cPresent.FullScreen_RefreshRateInHz = pMode->GetRefreshRate();
    if (pMode->GetBestStencilFormat())
        m_cPresent.AutoDepthStencilFormat = pMode->GetBestStencilFormat()->m_eFormat;
    else if (pMode->GetBitsPerPixel() == 32)
        m_cPresent.AutoDepthStencilFormat = D3DFMT_D24S8;
    else if (pMode->GetBitsPerPixel() == 16)
        m_cPresent.AutoDepthStencilFormat = D3DFMT_D16;
    m_bWindowed = FALSE;
    LogMode("  Setting FullScreen Mode: %ux%ux%sx%sx%uHz\r\n", pMode->m_nWidth, pMode->m_nHeight, pMode->m_eFormat,
            m_cPresent.AutoDepthStencilFormat, pMode->GetRefreshRate());

    RECT cRect;
    cRect.left = 0;
    cRect.top = 0;
    cRect.right = GetSystemMetrics(SM_CXSCREEN);
    cRect.bottom = GetSystemMetrics(SM_CYSCREEN);
    AdjustWindowRect(&cRect, WS_POPUP, FALSE);
    SetWindowLong(ApplicationWindow, GWL_STYLE, WS_POPUP);
    SetWindowPos(ApplicationWindow, HWND_NOTOPMOST, 0, 0, cRect.right - cRect.left, cRect.bottom - cRect.top, WINDOW_POSITION_FLAGS);
    AurWindowUp();
}

// PC 0x00596150
void RenderDevice::SetAntiAliasing(UINT nType)
{
    if (nType)
    {
        MultiSampleType* pType = m_pCurMode->GetMultiSampleType(nType);
        if (pType)
        {
            m_cPresent.MultiSampleType = pType->m_eType;
            return;
        }
    }
    m_cPresent.MultiSampleType = D3DMULTISAMPLE_NONE;
}

// PC 0x00596260
DisplayMode* RenderDevice::GetDisplayMode(UINT nWidth, UINT nHeight, UINT nBitsPerPixel, UINT nRefreshRate)
{
    DisplayMode* pMode = m_pModes;
    for (; pMode; pMode = pMode->GetNext())
    {
        if (pMode->GetWidth() == nWidth && pMode->GetHeight() == nHeight && pMode->GetBitsPerPixel() == nBitsPerPixel && pMode->GetRefreshRate() == nRefreshRate)
            return pMode;
    }
    return pMode;
}

// PC 0x005962A0
DisplayMode* RenderDevice::GetDisplayMode(int nMode)
{
    if (nMode < 0 || nMode >= m_nModes)
        return NULL;
    DisplayMode* pMode = m_pModes;
    for (int i = 0; i < nMode; i++)
    {
        pMode = pMode->GetNext();
    }
    return pMode;
}

void RenderDevice::DumpHardwareInfo()
{
    RenderSystem::Log("Adapter: %s\r\n", m_cIdentifier.Description);
    RenderSystem::Log("Found %u display modes:\r\n", m_nModes);
    for (DisplayMode* pMode = m_pModes; pMode; pMode = pMode->m_pNext)
    {
        RenderSystem::Log("  %u x %u x %u x %uHz ( %s )\r\n", pMode->GetWidth(), pMode->GetHeight(), pMode->GetBitsPerPixel(), pMode->GetRefreshRate(), RenderSystem::FormatName(pMode->m_eFormat));
        RenderSystem::Log("    [ %u Texture Formats ]\r\n", pMode->m_nTextureFormats);
        for (PixelFormat* pTexture = pMode->GetWorstTexFormat(); pTexture; pTexture = pMode->GetNextTexFormat(pTexture, false))
        {
            RenderSystem::Log("      %s\r\n", RenderSystem::FormatName(pTexture->m_eFormat));
        }
        RenderSystem::Log("    [ %u Depth Texture Formats ]\r\n", pMode->GetDepthTextureCount());
        for (PixelFormat* pDepthTexture = pMode->GetWorstDepthFormat(); pDepthTexture; pDepthTexture = pMode->GetNextDepthTexture(pDepthTexture, false))
        {
            RenderSystem::Log("      %s\r\n", RenderSystem::FormatName(pDepthTexture->m_eFormat));
        }
        RenderSystem::Log("    [ %u Renderable Texture Formats ]\r\n", pMode->GetTexRenderCount());
        for (PixelFormat* pTexRender = pMode->GetWorstTexRender(); pTexRender; pTexRender = pMode->GetNextTexRender(pTexRender, false))
        {
            RenderSystem::Log("      %s\r\n", RenderSystem::FormatName(pTexRender->m_eFormat));
        }
        RenderSystem::Log("    [ %u Depth Formats ]\r\n", pMode->m_nDepthFormats);
        for (PixelFormat* pDepth = pMode->GetWorstDepthFormat(); pDepth; pDepth = pMode->GetNextDepthFormat(pDepth, false))
        {
            RenderSystem::Log("      %s\r\n", RenderSystem::FormatName(pDepth->m_eFormat));
        }
    }
}

float RenderDevice::GetMaxDepthValue()
{
    BYTE nBits = DisplayMode::depth_bpp(m_cPresent.AutoDepthStencilFormat);
    return (float)(unsigned long)((1i64 << nBits) - 1);
}

// PC 0x005962D0
UINT RenderDevice::countRefreshRates(UINT nWidth, UINT nHeight, UINT nBitsPerPixel)
{
    UINT nRates = 0;
    for (DisplayMode* pMode = m_pModes; pMode; pMode = pMode->GetNext())
    {
        if (pMode->GetWidth() == nWidth && pMode->GetHeight() == nHeight && pMode->GetBitsPerPixel() == nBitsPerPixel)
            nRates++;
    }
    return nRates;
}

// PC 0x00596420
template void LinkList2<DisplayMode>::InsertSorted(DisplayMode** ppHead, bool bAscending);

bool g_bUseVertexOpts = true;

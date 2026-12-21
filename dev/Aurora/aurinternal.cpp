#include <string.h>
#include <windows.h>
#include <math.h>

#include "aurinternal.h"
#include "aurrenderdx.h"
#include "aurora.h"
#include "aurtexman.h"
#include "aurglext.h"
#include "aurvertexprog.h"
#include "Lti/RenderSystem.h"
#include "Lti/Dx9_State.h"

void AurStringsFree();
void AurFreeFont();
void AurDeleteAllFonts();

extern int g_DeleteBasicTextures;

IDirect3D9* g_pD3D;

CAurora* CAurInternal::AuroraInstance;
int CAurInternal::AuroraCount;

unsigned short CAurInternal::m_nHeadLightEnabled = 0xffff;

short CAurInternal::m_nColorDepth = 0;
// PC 0x005FF230
void AurEnableHeadLight()
{
    CAurInternal::m_nHeadLightEnabled = 1;
}
// PC 0x005FF240
void AurDisableHeadLight()
{
    CAurInternal::m_nHeadLightEnabled = 0;
}
// PC 0x005FF260
int CAurInternal::FullScreen()
{
    return m_bFullScreen;
}
// PC 0x005FF270
bool CAurInternal::GetValidMode(unsigned int* pnWidth, unsigned int* pnHeight,
                               unsigned char* pnBitsPerPixel,
                               unsigned int* pnRefreshRate, bool bSetMode)
{
    bool bFoundMode;
    DWORD nModeNumber;
    DEVMODEA selectedMode;
    DEVMODEA displayMode;

    memset(&displayMode, 0, sizeof(displayMode));
    displayMode.dmSize = sizeof(displayMode);
    memset(&selectedMode, 0, sizeof(selectedMode));
    selectedMode.dmSize = sizeof(selectedMode);
    nModeNumber = 0;
    bFoundMode = false;
    if (EnumDisplaySettingsA(NULL, 0, &displayMode))
    {
        do
        {
            if (displayMode.dmPelsWidth <= *pnWidth &&
                displayMode.dmPelsHeight <= *pnHeight &&
                displayMode.dmBitsPerPel <= *pnBitsPerPixel &&
                displayMode.dmDisplayFrequency <= *pnRefreshRate &&
                displayMode.dmPelsWidth >= selectedMode.dmPelsWidth &&
                displayMode.dmPelsHeight >= selectedMode.dmPelsHeight &&
                displayMode.dmBitsPerPel >= selectedMode.dmBitsPerPel &&
                (displayMode.dmDisplayFrequency >= selectedMode.dmDisplayFrequency ||
                 displayMode.dmPelsWidth != selectedMode.dmPelsWidth ||
                 displayMode.dmPelsHeight != selectedMode.dmPelsHeight ||
                 displayMode.dmBitsPerPel != selectedMode.dmBitsPerPel))
            {
                selectedMode = displayMode;
                bFoundMode = true;
            }
            memset(&displayMode, 0, sizeof(displayMode));
            displayMode.dmSize = sizeof(displayMode);
            nModeNumber++;
        } while (EnumDisplaySettingsA(NULL, nModeNumber, &displayMode));

    }
    if (!bFoundMode)
    {
        return false;
    }
    if (ChangeDisplaySettingsA(&selectedMode, CDS_TEST) != DISP_CHANGE_SUCCESSFUL)
    {
        return false;
    }
    if (bSetMode)
    {
        *pnWidth = selectedMode.dmPelsWidth;
        *pnHeight = selectedMode.dmPelsHeight;
        *pnBitsPerPixel = (unsigned char)selectedMode.dmBitsPerPel;
        *pnRefreshRate = selectedMode.dmDisplayFrequency;
        return true;
    }

    return selectedMode.dmPelsWidth == *pnWidth &&
           selectedMode.dmPelsHeight == *pnHeight &&
           selectedMode.dmBitsPerPel == *pnBitsPerPixel &&
           selectedMode.dmDisplayFrequency == *pnRefreshRate;
}
// PC 0x005FF460
void CAurInternal::RestoreDesktopDisplayMode()
{
    ResetGammaRamp(1.0f, 1);
    if (m_bDisplayModeChanged == 0)
    {
        return;
    }
    ChangeDisplaySettingsA(NULL, 0);
}
// PC 0x005FF490
void CAurInternal::RestoreAuroraDisplayMode()
{
    ResetGammaRamp(m_fGamma, 1);
    if (m_bDisplayModeChanged != 0)
    {
        DEVMODEA* pDisplayMode = (DEVMODEA*)&m_cDisplayMode[0];
        if (ChangeDisplaySettingsA(pDisplayMode, CDS_TEST) == DISP_CHANGE_SUCCESSFUL)
        {
            ChangeDisplaySettingsA(pDisplayMode, CDS_FULLSCREEN);
        }
    }
}
// PC 0x005FF4D0
void CAurInternalDX::SwapBuffers()
{
    m_pD3DDevice->Present(NULL, NULL, NULL, NULL);
}
// PC 0x005FF4F0
int CAurInternalDX::Initialize(HWND hApplicationWindow, HWND hRenderWindow,
                               unsigned int nWidth, unsigned int nHeight,
                               unsigned char nBitsPerPixel, unsigned int nRefreshRate,
                               int bFullScreen, int nColorDepth, int nDepthBits)
{
    static int initialized = 1;

    m_nHeadLightEnabled = 0xffff;
    if (initialized)
    {
        initialized = 0;
        D3DRender::InitRenderSystem();
    }
    if (FAILED(RenderSystem::Init(hApplicationWindow)))
    {
        RenderSystem::Shutdown();
        return 0;
    }
    g_pD3D = RenderSystem::pD3D;
    D3DRender::SetD3DDevice(RenderSystem::pCurDev->m_pD3DDevice);
    D3DRender::SetMultiSampleType(D3DMULTISAMPLE_NONE);
    ShowWindow(hApplicationWindow, SW_SHOWNORMAL);
    Dx9State::SetRenderState(D3DRS_CULLMODE, cullTranslationTable[1]);
    D3DRender::SetViewPort(0, 0, nWidth, nHeight);
    AurInitExtensions();
    if (AurVertexProgramsAvailable())
    {
        TrackMatrices();
    }
    m_nColorDepth = nBitsPerPixel;
    return 1;
}

// PC 0x005FF5D0
int CAurInternalDX::InitEditor(HWND hApplicationWindow, HWND hRenderWindow,
                               unsigned int nWidth, unsigned int nHeight,
                               unsigned char nBitsPerPixel, unsigned int nRefreshRate,
                               int bFullScreen)
{
    return 0;
}
// PC 0x005FF5E0
void CAurInternalDX::Reshape(int nWidth, int nHeight)
{
    m_nWidth = nWidth;
    m_nHeight = nHeight;
    g_nScreenWidth = nWidth;
    g_nScreenHeight = nHeight;

    if (nWidth != 1 && nHeight != 1)
    {
        if (nWidth == 0)
        {
            nWidth = 1;
        }
        if (nHeight == 0)
        {
            nHeight = 1;
        }
        D3DRender::SetViewPort(0, 0, nWidth, nHeight);
    }
}
// PC 0x005FF630
void CAurInternalDX::ShutDown(int bReleaseRenderer)
{
    if (bReleaseRenderer)
    {
        AurTextureClearAll();
    }
    D3DRender::Shutdown(bReleaseRenderer);
    if (bReleaseRenderer)
    {
        ResetGammaRamp(1.0f, 0);
    }
}
// PC 0x005FF670
CAurInternalDX::~CAurInternalDX()
{
    AurStringsFree();
    AurFreeFont();
    AurDeleteAllFonts();
    g_DeleteBasicTextures = 1;
    AurDumpAllDelayFreedTextures();
    AurTextureFreeAll();
    g_DeleteBasicTextures = 0;
    if (g_rgbFaceMaterialsTable != 0)
    {
        delete[] g_rgbFaceMaterialsTable;
        g_rgbFaceMaterialsTable = 0;
    }
    ShutDown(1);
}
// PC 0x005FF720
int CAurInternal::ResetGammaRamp(float fGamma, int bSaveGamma)
{
    unsigned short* pRamp;
    int nChannel;
    int nIntensity;
    unsigned short nHighByte;
    unsigned short ramp[768];

    if (bSaveGamma == 0)
    {
        m_fGamma = fGamma;
    }
    pRamp = ramp;
    for (nChannel = 3; nChannel != 0; nChannel--)
    {
        nIntensity = 0;
        do
        {
            nHighByte = (unsigned short)(pow(nIntensity * (1.0 / 255.0), (double)fGamma) * 255.0);
            *pRamp = (unsigned short)(nIntensity++ | (nHighByte << 8));
            pRamp++;
        } while (nIntensity < 256);
    }
    return SetDeviceGammaRamp(GetDC(NULL), ramp);
}
// PC 0x005FF7D0
CAurInternalDX* CAurInternalDX::NewCAuroraInstance()
{
    if (AuroraInstance == 0)
    {
        AuroraInstance = new CAurInternalDX;
    }
    AuroraCount++;
    return (CAurInternalDX*)AuroraInstance;
}
// PC 0x005FF860
CAurInternal* CAurInternal::NewCAuroraInstance()
{
    return CAurInternalDX::NewCAuroraInstance();
}

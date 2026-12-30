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
#include "Lti\Dx9_State.h"

void AurStringsFree();
void AurFreeFont();
void AurDeleteAllFonts();

extern int g_DeleteBasicTextures;

//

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

// PC 0x005FF860
CAurInternal* CAurInternal::NewCAuroraInstance()
{
    return CAurInternalDX::NewCAuroraInstance();
}

CAurInternal::CAurInternal()
{
    m_fGamma = 1.0f;
    m_bDisplayModeChanged = FALSE;
    m_bFullScreen = FALSE;
    m_nColorDepth = 0;
}

// PC 0x005FF250
CAurInternal::~CAurInternal()
{
}

// PC 0x005FF260
int CAurInternal::FullScreen()
{
    return m_bFullScreen;
}

int CAurInternal::GetGLContext()
{
    return 0;
}

// PC 0x005FF270
bool CAurInternal::GetValidMode(unsigned long* pnWidth, unsigned long* pnHeight,
                               unsigned char* pnBitsPerPixel,
                               unsigned long* pnRefreshRate, bool bSetMode)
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
                displayMode.dmBitsPerPel >= selectedMode.dmBitsPerPel)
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
    ResetGammaRamp(1.0f, TRUE);
    if (!m_bDisplayModeChanged)
    {
        return;
    }
    ChangeDisplaySettingsA(NULL, 0);
}
// PC 0x005FF490
void CAurInternal::RestoreAuroraDisplayMode()
{
    ResetGammaRamp(m_fGamma, TRUE);
    if (m_bDisplayModeChanged)
    {
        DEVMODEA* pDisplayMode = (DEVMODEA*)&m_cDisplayMode[0];
        if (ChangeDisplaySettingsA(pDisplayMode, CDS_TEST) == DISP_CHANGE_SUCCESSFUL)
        {
            ChangeDisplaySettingsA(pDisplayMode, CDS_FULLSCREEN);
        }
    }
}

void CAurInternal::DestroyCAuroraInstance()
{
    if (AuroraInstance != NULL && --AuroraCount == 0)
    {
        delete AuroraInstance;
        AuroraInstance = NULL;
    }
}

// PC 0x005FF4D0
void CAurInternalDX::SwapBuffers()
{
    m_pD3DDevice->Present(NULL, NULL, NULL, NULL);
}

// PC 0x005FF7D0
CAurInternalDX* CAurInternalDX::NewCAuroraInstance()
{
    if (AuroraInstance == NULL)
    {
        AuroraInstance = new CAurInternalDX;
    }
    AuroraCount++;
    return (CAurInternalDX*)AuroraInstance;
}

// PC 0x005FF4F0
int CAurInternalDX::Initialize(HWND hApplicationWindow, HWND hRenderWindow,
                               unsigned long nWidth, unsigned long nHeight,
                               unsigned char nBitsPerPixel, unsigned long nRefreshRate,
                               BOOL bFullScreen, int nColorDepth, int nDepthBits)
{
    static int notinitialized = 1;

    m_nHeadLightEnabled = 0xffff;
    if (notinitialized)
    {
        notinitialized = 0;
        D3DRender::InitRenderSystem();
    }
    if (FAILED(RenderSystem::Init(hApplicationWindow)))
    {
        RenderSystem::Shutdown();
        return FALSE;
    }
    D3DRender::cm_lpd3d = RenderSystem::lpD3D;
    D3DRender::SetD3DDevice(RenderSystem::pCurDev->m_pD3DDevice);
    D3DRender::SetMultiSampleType(D3DMULTISAMPLE_NONE);
    ShowWindow(hApplicationWindow, SW_SHOWNORMAL);
    int nWinding = 1;
    Dx9State::SetRenderState(D3DRS_CULLMODE, cullTranslationTable[nWinding]);
    D3DRender::SetViewPort(0, 0, nWidth, nHeight);
    AurInitExtensions();
    if (AurVertexProgramsAvailable())
    {
        TrackMatrices();
    }
    m_nColorDepth = nBitsPerPixel;
    return TRUE;
}

// PC 0x005FF5D0
int CAurInternalDX::InitEditor(HWND hApplicationWindow, HWND hRenderWindow,
                               unsigned long nWidth, unsigned long nHeight,
                               unsigned char nBitsPerPixel, unsigned long nRefreshRate,
                               BOOL bFullScreen)
{
    return FALSE;
}
void SetAntiAliasing(int nAntiAliasing)
{
}

void SetVSync(int nVSync)
{
}

CAurInternalDX::CAurInternalDX()
{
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
        D3DRender::SetViewPort(0, 0, nWidth ? nWidth : 1, nHeight ? nHeight : 1);
    }
}

// PC 0x005FF630
void CAurInternalDX::ShutDown(BOOL bReleaseRenderer)
{
    if (bReleaseRenderer)
    {
        AurTextureClearAll();
    }
    D3DRender::Shutdown(bReleaseRenderer);
    if (bReleaseRenderer)
    {
        ResetGammaRamp(1.0f, FALSE);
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
    ShutDown(TRUE);
}
// PC 0x005FF720
int CAurInternal::ResetGammaRamp(float fGamma, BOOL bSaveGamma)
{
    unsigned short* pRamp;
    int nChannel;
    int nIntensity;
    unsigned short nHighByte;
    unsigned short ramp[768];

    if (!bSaveGamma)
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

///////////////////////////////////////////////////////////////////////////////
//  RenderSystem.cpp
//  The devices of the PC build, the one in use and what is made on it.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <dxerr9.h>
#include <d3dx9.h>
#include "exobase.h"
#include "../../Math3D/math3d.h"
#include "../../Aurora/aurrenderdx.h"
#include "Lti/RenderSystem.h"
#include "Lti/Dx9_State.h"
#include "Lti/DisplayMode.h"
#include "../cappbase.h"
#include "../cguimanager.h"
#include "../cpanelloadingscreen.h"
#include "../cexomovieplayer.h"
#include "../cinputtypemanager.h"
#include "../autorimloader.h"

IDirect3D9* RenderSystem::pD3D = NULL;
RenderDevice* RenderSystem::pDevices = NULL;
UINT RenderSystem::nDevices = 0;
UINT RenderSystem::nCurAdapter = NO_ADAPTER;
RenderDevice* RenderSystem::pCurDev = NULL;
RenderSettings RenderSystem::r_settings;

bool g_bDeviceResetting = false;
static int s_bDeviceLost = FALSE;
static char s_szLogMode[] = "w";

HWND hWnd;
extern float g_ScrXScale;
extern float g_ScrYScale;

// PC 0x00596C60
BYTE DisplayMode::bpp(D3DFORMAT eFormat)
{
    return rgb_bpp(eFormat) + alpha_bpp(eFormat);
}

// PC 0x00596C80
HRESULT RenderSystem::InitDevice(UINT nAdapter)
{
    HRESULT hResult = D3D_OK;
    if (nCurAdapter != nAdapter)
    {
        if (pCurDev)
        {
            pCurDev->Shutdown(true);
            pCurDev = NULL;
        }
        nCurAdapter = nAdapter;
        if (nAdapter != NO_ADAPTER)
        {
            pCurDev = &pDevices[nAdapter];
            hResult = pCurDev->Init();
            if (FAILED(hResult))
                return hResult;
        }
    }
    Dx9State::ApplyDefaults();
    return hResult;
}

// PC 0x00596CE0
void RenderSystem::Log(const char* sFormat, ...)
{
    char szLine[LOG_LINE_LENGTH];
    va_list pArguments;
    va_start(pArguments, sFormat);
    _vsnprintf(szLine, LOG_LINE_LENGTH, sFormat, pArguments);
    va_end(pArguments);
    FILE* pFile = fopen("logs\\d3d.log", s_szLogMode);
    if (pFile)
    {
        if (s_szLogMode[0] == 'w')
        {
            SYSTEMTIME cTime;
            GetLocalTime(&cTime);
            s_szLogMode[0] = 'a';
            fprintf(pFile, "====================================================\n");
            fprintf(pFile, "D3D Error Log - Jade Empire\n");
            fprintf(pFile, "Compile Time: %s %s\n", __DATE__, __TIME__);
            fprintf(pFile, "Run Time: %02u/%02u/%04u %02i:%02i\n", cTime.wMonth, cTime.wDay, cTime.wYear, cTime.wHour, cTime.wMinute);
            fprintf(pFile, "====================================================\n");
        }
        fwrite(szLine, strlen(szLine), 1, pFile);
        fflush(pFile);
        fclose(pFile);
    }
    OutputDebugStringA(szLine);
}

// PC 0x00596E00
bool RenderSystem::LogError(HRESULT hResult, const char* sFile, int nLine)
{
    if (hResult == D3D_OK)
        return false;
    const char* sError = DXGetErrorString9(hResult);
    const char* sDescription = DXGetErrorDescription9(hResult);
    Log("%s(%i): %s - %s\n", sFile, nLine, sError, sDescription);
    return FAILED(hResult);
}

// PC 0x00596E40
const char* RenderSystem::FormatName(D3DFORMAT eFormat)
{
    switch (eFormat)
    {
        case D3DFMT_R8G8B8: return "D3DFMT_R8G8B8";
        case D3DFMT_A8R8G8B8: return "D3DFMT_A8R8G8B8";
        case D3DFMT_X8R8G8B8: return "D3DFMT_X8R8G8B8";
        case D3DFMT_R5G6B5: return "D3DFMT_R5G6B5";
        case D3DFMT_X1R5G5B5: return "D3DFMT_X1R5G5B5";
        case D3DFMT_A1R5G5B5: return "D3DFMT_A1R5G5B5";
        case D3DFMT_A4R4G4B4: return "D3DFMT_A4R4G4B4";
        case D3DFMT_R3G3B2: return "D3DFMT_R3G3B2";
        case D3DFMT_A8: return "D3DFMT_A8";
        case D3DFMT_A8R3G3B2: return "D3DFMT_A8R3G3B2";
        case D3DFMT_X4R4G4B4: return "D3DFMT_X4R4G4B4";
        case D3DFMT_A2B10G10R10: return "D3DFMT_A2B10G10R10";
        case D3DFMT_G16R16: return "D3DFMT_G16R16";
        case D3DFMT_A8P8: return "D3DFMT_A8P8";
        case D3DFMT_P8: return "D3DFMT_P8";
        case D3DFMT_L8: return "D3DFMT_L8";
        case D3DFMT_A8L8: return "D3DFMT_A8L8";
        case D3DFMT_A4L4: return "D3DFMT_A4L4";
        case D3DFMT_V8U8: return "D3DFMT_V8U8";
        case D3DFMT_L6V5U5: return "D3DFMT_L6V5U5";
        case D3DFMT_X8L8V8U8: return "D3DFMT_X8L8V8U8";
        case D3DFMT_Q8W8V8U8: return "D3DFMT_Q8W8V8U8";
        case D3DFMT_V16U16: return "D3DFMT_V16U16";
        case D3DFMT_A2W10V10U10: return "D3DFMT_A2W10V10U10";
        case D3DFMT_UYVY: return "D3DFMT_UYVY";
        case D3DFMT_YUY2: return "D3DFMT_YUY2";
        case D3DFMT_DXT1: return "D3DFMT_DXT1";
        case D3DFMT_DXT2: return "D3DFMT_DXT2";
        case D3DFMT_DXT3: return "D3DFMT_DXT3";
        case D3DFMT_DXT4: return "D3DFMT_DXT4";
        case D3DFMT_DXT5: return "D3DFMT_DXT5";
        case D3DFMT_D16_LOCKABLE: return "D3DFMT_D16_LOCKABLE";
        case D3DFMT_D32: return "D3DFMT_D32";
        case D3DFMT_D15S1: return "D3DFMT_D15S1";
        case D3DFMT_D24S8: return "D3DFMT_D24S8";
        case D3DFMT_D16: return "D3DFMT_D16";
        case D3DFMT_D24X8: return "D3DFMT_D24X8";
        case D3DFMT_D24X4S4: return "D3DFMT_D24X4S4";
        case D3DFMT_VERTEXDATA: return "D3DFMT_VERTEXDATA";
        case D3DFMT_INDEX16: return "D3DFMT_INDEX16";
        case D3DFMT_INDEX32: return "D3DFMT_INDEX32";
        default:
            return "???";
    }
}

// PC 0x00597600
int RenderSystem::Shutdown()
{
    if (pCurDev)
    {
        pCurDev->Shutdown(true);
        pCurDev = NULL;
        nCurAdapter = NO_ADAPTER;
    }
    while (pDevices)
        delete pDevices;
    nDevices = 0;
    if (pD3D)
    {
        pD3D->Release();
        pD3D = NULL;
    }
    return 0;
}

// PC 0x00597680
HRESULT RenderSystem::ApplySettings(RenderSettings* pSettings)
{
    bool bReset = false;
    if (pSettings == NULL)
        pSettings = &r_settings;
    else
        r_settings = *pSettings;
    if (pSettings->m_nAdapter >= nDevices)
    {
        Log("RenderSystem.ApplySettings: Adapter from settings not found, using default!\n");
        pSettings->m_nAdapter = 0;
    }
    if (pDevices[pSettings->m_nAdapter].m_cCaps.MaxVertexShaderConst < MIN_SKINNING_CONSTANTS)
        pSettings->m_bSoftwareSkinning = true;
    if (pCurDev)
    {
        if (pSettings->m_nAdapter != nCurAdapter || pSettings->m_nWidth != pCurDev->m_cPresent.BackBufferWidth || pSettings->m_nHeight != pCurDev->m_cPresent.BackBufferHeight
            || pCurDev->m_pCurMode->GetMultiSampleType(pSettings->m_nAntiAliasing)->m_eType != pCurDev->m_cPresent.MultiSampleType
            || (pSettings->m_nDisplayFormat + 1) * 16 != DisplayMode::bpp(pCurDev->m_cPresent.BackBufferFormat) || pSettings->m_nRefreshRate != pCurDev->m_cPresent.FullScreen_RefreshRateInHz)
        {
            bReset = true;
        }
        if (pSettings->m_bWindowed == (pCurDev->m_cPresent.Windowed == FALSE))
            bReset = true;
    }
    if (pCurDev == NULL || bReset)
    {
        if (pSettings->m_bWindowed)
        {
            pDevices[pSettings->m_nAdapter].SetWindowedMode(pSettings->m_nWidth, pSettings->m_nHeight);
        }
        else
        {
            DisplayMode* pMode = pDevices[pSettings->m_nAdapter].GetDisplayMode(pSettings->m_nWidth, pSettings->m_nHeight, (pSettings->m_nDisplayFormat + 1) * 16, pSettings->m_nRefreshRate);
            if (pMode == NULL)
            {
                Log("RenderSystem.ApplySettings: Display mode from settings not found, using default!\n");
                pSettings->m_nWidth = DEFAULT_WIDTH;
                pSettings->m_nHeight = DEFAULT_HEIGHT;
                pSettings->m_nDisplayFormat = 1;
                pSettings->m_nRefreshRate = DEFAULT_REFRESH_RATE;
                pMode = pDevices[pSettings->m_nAdapter].GetDisplayMode(DEFAULT_WIDTH, DEFAULT_HEIGHT, 32, DEFAULT_REFRESH_RATE);
                if (pMode == NULL)
                {
                    Log("RenderSystem.ApplySettings: ERROR: Device does not support the default display mode, can't run the game!\n");
                    return D3DERR_NOTAVAILABLE;
                }
            }
            pDevices[pSettings->m_nAdapter].SetFullscreenMode(pMode);
        }
        pDevices[pSettings->m_nAdapter].SetAntiAliasing(pSettings->m_nAntiAliasing);
    }
    enableshadowblur = pSettings->m_bSoftShadows != 0;
    doframebuffer = pSettings->m_bFrameBufferEffects != 0;
    CAutoFullscreenGuiRimLoader::m_nOldFrameBuffer = doframebuffer;
    if (pCurDev == NULL)
        return InitDevice(pSettings->m_nAdapter);
    D3DRender::SetFrameBufferTexturesLoaded(pSettings->m_bFrameBufferEffects);
    if (bReset)
    {
        s_bDeviceLost = TRUE;
        g_bDeviceResetting = true;
    }
    nCurAdapter = pSettings->m_nAdapter;
    return D3D_OK;
}

// PC 0x00597900
int RenderSystem::DestroyDeviceResources()
{
    if (pCurDev)
    {
        UINT i;
        for (i = 0; i < pCurDev->m_cCaps.MaxTextureBlendStages; i++)
        {
            pCurDev->m_pD3DDevice->SetTexture(i, NULL);
        }
        for (i = 0; i < pCurDev->m_cCaps.MaxStreams; i++)
        {
            Dx9State::SetStreamSource(i, NULL, 0, 0);
        }
        pCurDev->m_pD3DDevice->SetIndices(NULL);
        D3DRender::ShutdownForDevice();
        if (g_pAppBase->GetGuiManager()->GetLoadingScreen() && g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer &&
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer->IsMoviePlaying())
        {
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer->PauseMovie();
        }
    }
    return 0;
}

// PC 0x00597A40
int RenderSystem::CreateDeviceResources()
{
    D3DRender::InitRenderSystemForDevice();
    Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    Dx9State::SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    Dx9State::SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
    Dx9State::SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
    if (g_pAppBase->GetGuiManager()->GetLoadingScreen() && g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer &&
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer->IsMoviePlaying())
    {
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer->ResumeMovie();
    }
    CInputTypeManager cInputType(INPUT_TYPE_TRANSITION);
    return 0;
}

// PC 0x00597B00
HRESULT RenderSystem::Init(HWND hWindow)
{
    hWnd = hWindow;
    if (pD3D == NULL)
    {
        pD3D = Direct3DCreate9(D3D_SDK_VERSION);
        if (pD3D == NULL)
            return E_FAIL;
    }
    nDevices = pD3D->GetAdapterCount();
    for (UINT i = 0; i < nDevices; i++)
    {
        RenderDevice* pDevice = new RenderDevice(i);
        pDevice->InsertTail(&pDevices);
    }
    r_settings.Load();
    ApplySettings(NULL);
    Dx9State::ApplyDefaults();
    Dx9State::SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, r_settings.m_nAntiAliasing != 0);
    return D3D_OK;
}

// PC 0x00597C60
bool RenderSystem::CheckDevice()
{
    if (pCurDev == NULL)
        return false;
    if (!s_bDeviceLost)
    {
        HRESULT hResult = pCurDev->m_pD3DDevice->TestCooperativeLevel();
        if (hResult == D3DERR_DEVICELOST)
            return false;
        if (hResult == D3D_OK)
            return true;
        s_bDeviceLost = TRUE;
        g_bDeviceResetting = true;
    }
    DestroyDeviceResources();
    if (pCurDev->m_nAdapter == nCurAdapter)
    {
        HRESULT hResult = pCurDev->Reset();
        if (LogError(hResult, __FILE__, __LINE__))
            return false;
    }
    else
    {
        pCurDev->Shutdown(true);
        pCurDev = NULL;
        nCurAdapter = NO_ADAPTER;
        HRESULT hResult = InitDevice(nCurAdapter);
        if (LogError(hResult, __FILE__, __LINE__))
            return false;
    }
    g_nScreenWidth = r_settings.m_nWidth;
    g_nScreenHeight = r_settings.m_nHeight;
    g_ScrXScale = g_nScreenWidth / 640.0f;
    g_ScrYScale = g_nScreenHeight / 480.0f;
    D3DRender::SetViewPort(0, 0, r_settings.m_nWidth, r_settings.m_nHeight);
    CreateDeviceResources();
    Dx9State::ApplyDefaults();
    Dx9State::SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, r_settings.m_nAntiAliasing != 0);
    s_bDeviceLost = FALSE;
    g_bDeviceResetting = false;
    return true;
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
// PC 0x00597080
void RenderSystem::SaveStencilBuffer()
{
    struct StencilVertex
    {
        float m_fX;
        float m_fY;
        float m_fZ;
        float m_fRHW;
        D3DCOLOR m_nColor;
    };

    IDirect3DDevice9* pDevice = pCurDev ? pCurDev->m_pD3DDevice : NULL;
    UINT nWidth = pCurDev->m_pCurMode->m_nWidth;
    UINT nHeight = pCurDev->m_pCurMode->m_nHeight;
    StencilVertex aVertices[4] =
    {
        { 0.0f, 0.0f, 0.0f, 1.0f, 0 },
        { (float)nWidth, 0.0f, 0.0f, 1.0f, 0 },
        { 0.0f, (float)nHeight, 0.0f, 1.0f, 0 },
        { (float)nWidth, (float)nHeight, 0.0f, 1.0f, 0 }
    };
    IDirect3DTexture9* pTexture;
    IDirect3DSurface9* pSurface;
    IDirect3DSurface9* pOldTarget;
    HRESULT hResult = pDevice->CreateTexture(nWidth, nHeight, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &pTexture, NULL);
    if (LogError(hResult, __FILE__, __LINE__))
        return;

    //
    hResult = pTexture->GetSurfaceLevel(0, &pSurface);
    if (!LogError(hResult, __FILE__, __LINE__))
    {
        //
        // Draw to the surface in place of the back buffer
        //
        //
        pDevice->GetRenderTarget(0, &pOldTarget);
        //
        //
        hResult = pDevice->SetRenderTarget(0, pSurface);
        if (!LogError(hResult, __FILE__, __LINE__))
        {
            DWORD dwStencilEnable;
            DWORD dwZEnable;
            DWORD dwAlphaTest;
            DWORD dwAlphaBlend;
            DWORD dwZWrite;
            DWORD dwColorWrite;
            DWORD dwCullMode;
            DWORD dwStencilMask;
            DWORD dwStencilPass;
            DWORD dwStencilFunc;
            DWORD dwStencilRef;

            // Every state the test needs, with what it was
            pDevice->GetRenderState(D3DRS_STENCILENABLE, &dwStencilEnable);
            pDevice->SetRenderState(D3DRS_STENCILENABLE, TRUE);
            pDevice->GetRenderState(D3DRS_ZENABLE, &dwZEnable);
            pDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
            pDevice->GetRenderState(D3DRS_ALPHATESTENABLE, &dwAlphaTest);
            pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            pDevice->GetRenderState(D3DRS_ALPHABLENDENABLE, &dwAlphaBlend);
            pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            pDevice->GetRenderState(D3DRS_ZWRITEENABLE, &dwZWrite);
            pDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            pDevice->GetRenderState(D3DRS_COLORWRITEENABLE, &dwColorWrite);
            pDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF);
            pDevice->GetRenderState(D3DRS_CULLMODE, &dwCullMode);
            pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
            pDevice->GetRenderState(D3DRS_STENCILMASK, &dwStencilMask);
            pDevice->SetRenderState(D3DRS_STENCILMASK, 0xFFFFFFFF);
            pDevice->GetRenderState(D3DRS_STENCILPASS, &dwStencilPass);
            pDevice->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
            pDevice->GetRenderState(D3DRS_STENCILFUNC, &dwStencilFunc);
            pDevice->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_LESSEQUAL);
            pDevice->GetRenderState(D3DRS_STENCILREF, &dwStencilRef);

            // One quad for each step of 32: the brighter, the higher the count
            pDevice->Clear(0, NULL, D3DCLEAR_TARGET, 0xFFFF0000, 0.0f, 0);
            pDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
            for (int nLevel = 0; nLevel < 256; nLevel += 32)
            {
                pDevice->SetRenderState(D3DRS_STENCILREF, nLevel);
                aVertices[0].m_nColor = aVertices[1].m_nColor = aVertices[2].m_nColor = aVertices[3].m_nColor = 0xFF000000 | (nLevel << 16) | (nLevel << 8) | nLevel;
                pDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, aVertices, sizeof(StencilVertex));
            }

            pDevice->SetRenderState(D3DRS_STENCILENABLE, dwStencilEnable);
            pDevice->SetRenderState(D3DRS_ZENABLE, dwZEnable);
            pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, dwAlphaTest);
            pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, dwAlphaBlend);
            pDevice->SetRenderState(D3DRS_ZWRITEENABLE, dwZWrite);
            pDevice->SetRenderState(D3DRS_COLORWRITEENABLE, dwColorWrite);
            pDevice->SetRenderState(D3DRS_CULLMODE, dwCullMode);
            pDevice->SetRenderState(D3DRS_STENCILMASK, dwStencilMask);
            pDevice->SetRenderState(D3DRS_STENCILPASS, dwStencilPass);
            pDevice->SetRenderState(D3DRS_STENCILFUNC, dwStencilFunc);
            pDevice->SetRenderState(D3DRS_STENCILREF, dwStencilRef);
            pDevice->SetRenderTarget(0, pOldTarget);
            pOldTarget->Release();

            // The next free number
            static int s_nFile = 0;
            char szFile[64];
            sprintf(szFile, "Stencil_%04i.jpg", s_nFile++);
            hResult = D3DXSaveSurfaceToFile(szFile, D3DXIFF_JPG, pSurface, NULL, NULL);
            if (LogError(hResult, __FILE__, __LINE__))
                OutputDebugString("SaveSurfaceToFile() fails, probably doesn't work for default pool textures!\n");
        }
        pSurface->Release();
    }
    pTexture->Release();
}

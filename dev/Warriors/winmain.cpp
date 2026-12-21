///////////////////////////////////////////////////////////////////////////////
//  winmain.cpp
//
//  The program of the PC build: its window, its clock and its screen.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cguimanager.h"
#include "cpanelloadingscreen.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurstring.h"
#include "../Aurora/aurrenderdx.h"

#define MILLISECONDS_PER_SECOND     1000

#define CLEAR_ALL                   (D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)

void AurRenderStrings();

extern float g_fFrameTime;
extern int g_nDrawnMovies;

static STICKYKEYS s_cStickyKeys = { sizeof(STICKYKEYS), 0 };
static TOGGLEKEYS s_cToggleKeys = { sizeof(TOGGLEKEYS), 0 };
static FILTERKEYS s_cFilterKeys = { sizeof(FILTERKEYS), 0 };

// PC 0x004A3450
int GetPerfTime()
{
    static bool s_bStarted = false;
    static LARGE_INTEGER s_nStart;
    LARGE_INTEGER nFrequency;
    LARGE_INTEGER nNow;
    if (!s_bStarted)
    {
        QueryPerformanceCounter(&s_nStart);
        s_bStarted = true;
    }
    if (QueryPerformanceFrequency(&nFrequency) && QueryPerformanceCounter(&nNow))
        return (int)((nNow.QuadPart - s_nStart.QuadPart) * MILLISECONDS_PER_SECOND / nFrequency.QuadPart);
    return GetTickCount();
}

// PC 0x004A34D0
void UpdateScreen(int bClear, int bPresent)
{
    if (bClear || g_pAppBase->m_bThreadedMovie == 0)
    {
        AurIncrementGlobalFrameCounter();
        g_nDrawnMovies = 0;
        D3DRender::BeginScene();
        if (bInD3dScene)
        {
            if (!bClear)
                AurMakeCurrent();
            // An empty function without a known name is called here
            if (!bClear)
            {
                D3DRender::Clear(CLEAR_ALL);
                if (bPresent)
                    g_pAppBase->GetCampaign()->m_pCamera->RenderScene();
            }
            AurGUIPerFrameSetup();
            AurGUIStartLayer();
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN)->Update(g_fFrameTime);
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN)->Draw(g_fFrameTime);
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC))
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC)->Draw(g_fFrameTime);
            AurGUIStopLayer();
            AurRenderStrings();
            // and here
            D3DRender::EndScene(TRUE);
            if (g_pAppBase->m_bThreadedMovie == 0 || g_nDrawnMovies != 0)
                D3DRender::SwapBuffers(NULL);
        }
    }
}

// PC 0x004A3660
void AllowAccessibilityShortcutKeys(bool bAllow)
{
    if (bAllow)
    {
        SystemParametersInfo(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &s_cStickyKeys, 0);
        SystemParametersInfo(SPI_SETTOGGLEKEYS, sizeof(TOGGLEKEYS), &s_cToggleKeys, 0);
        SystemParametersInfo(SPI_SETFILTERKEYS, sizeof(FILTERKEYS), &s_cFilterKeys, 0);
    }
    else
    {
        STICKYKEYS cStickyKeys = s_cStickyKeys;
        if ((cStickyKeys.dwFlags & SKF_STICKYKEYSON) == 0)
        {
            cStickyKeys.dwFlags &= ~SKF_HOTKEYACTIVE;
            cStickyKeys.dwFlags &= ~SKF_CONFIRMHOTKEY;
            SystemParametersInfo(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &cStickyKeys, 0);
        }
        TOGGLEKEYS cToggleKeys = s_cToggleKeys;
        if ((cToggleKeys.dwFlags & TKF_TOGGLEKEYSON) == 0)
        {
            cToggleKeys.dwFlags &= ~TKF_HOTKEYACTIVE;
            cToggleKeys.dwFlags &= ~TKF_CONFIRMHOTKEY;
            SystemParametersInfo(SPI_SETTOGGLEKEYS, sizeof(TOGGLEKEYS), &cToggleKeys, 0);
        }
        FILTERKEYS cFilterKeys = s_cFilterKeys;
        if ((cFilterKeys.dwFlags & FKF_FILTERKEYSON) == 0)
        {
            cFilterKeys.dwFlags &= ~FKF_HOTKEYACTIVE;
            cFilterKeys.dwFlags &= ~FKF_CONFIRMHOTKEY;
            SystemParametersInfo(SPI_SETFILTERKEYS, sizeof(FILTERKEYS), &cFilterKeys, 0);
        }
    }
}

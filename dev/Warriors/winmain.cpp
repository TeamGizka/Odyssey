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
#include "crules.h"
#include "cexomovieplayer.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurstring.h"
#include "../Aurora/aurrenderdx.h"
#include "Lti/RenderSystem.h"
#include "Lti/SettingsSerializer.h"

#define MILLISECONDS_PER_SECOND     1000

// The surface materials: the material of a face without one, and the flags kept of each row
#define NO_FACE_MATERIAL            0x40000000
#define FACE_MATERIAL_FLAGS         5

#define CLEAR_ALL                   (D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)

// The screen the panels are laid out for
#define GUI_SCREEN_WIDTH            640
#define GUI_SCREEN_HEIGHT           480
#define SCREEN_WIDTH_1152           1152

struct LtiDebugMemDelta;
struct _EXCEPTION_POINTERS;

void AurRenderStrings();
void AllowAccessibilityShortcutKeys(bool bAllow);
__declspec(noreturn) void PlayGame();
bool LtiDebug_EnableAllocLogging(bool bEnable);
bool LtiDebug_SetMemAllocDeltas(LtiDebugMemDelta* pDeltas);
void LtiDebug_CheckMemory();
void LtiDebug_Init();
void LtiDebug_Shutdown();
int LtiDebug_ExceptionFilter(_EXCEPTION_POINTERS* pPointers);
void CloseSettingsKey();

extern float g_fFontScale;

CAppBase* g_pAppBase = NULL;
CRules* g_pRules = NULL;
CExoSound* g_pExoSound = NULL;
CAurScene* g_pScene = NULL;
HWND g_hWnd = NULL;
int g_nScreenWidth = GUI_SCREEN_WIDTH;
int g_nScreenHeight = GUI_SCREEN_HEIGHT;
float g_ScrXScale = 1.0f;
float g_ScrYScale = 1.0f;
int g_bBeginScene = 0;
int g_bDrawThisFrame = 1;
bool g_ShuttingDown = false;
unsigned __int64 g_nCurrentUpdate = 0;
CExoString g_strArtOverrideINI;
HANDLE hMutex = NULL;
HINSTANCE g_hInst = NULL;

STICKYKEYS g_StartupStickyKeys = { sizeof(STICKYKEYS), 0 };
TOGGLEKEYS g_StartupToggleKeys = { sizeof(TOGGLEKEYS), 0 };
FILTERKEYS g_StartupFilterKeys = { sizeof(FILTERKEYS), 0 };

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
        CExoMoviePlayer::m_bRenderedFrame = 0;
        D3DRender::BeginScene();
        if (bInD3dScene)
        {
            if (!bClear)
                AurMakeCurrent();
            LtiDebug_CheckMemory();
            if (!bClear)
            {
                D3DRender::Clear(CLEAR_ALL);
                if (bPresent)
                    g_pAppBase->GetCampaign()->m_pCamera->RenderScene();
            }
            AurGUIPerFrameSetup();
            AurGUIStartLayer();
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN)->Update(DeltaT);
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN)->Draw(DeltaT);
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC))
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC)->Draw(DeltaT);
            AurGUIStopLayer();
            AurRenderStrings();
            LtiDebug_CheckMemory();
            D3DRender::EndScene(TRUE);
            if (g_pAppBase->m_bThreadedMovie == 0 || CExoMoviePlayer::m_bRenderedFrame != 0)
                D3DRender::SwapBuffers(NULL);
        }
    }
}

// PC 0x004A3660
void AllowAccessibilityShortcutKeys(bool bAllow)
{
    if (bAllow)
    {
        SystemParametersInfo(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &g_StartupStickyKeys, 0);
        SystemParametersInfo(SPI_SETTOGGLEKEYS, sizeof(TOGGLEKEYS), &g_StartupToggleKeys, 0);
        SystemParametersInfo(SPI_SETFILTERKEYS, sizeof(FILTERKEYS), &g_StartupFilterKeys, 0);
    }
    else
    {
        STICKYKEYS cStickyKeys = g_StartupStickyKeys;
        if ((cStickyKeys.dwFlags & SKF_STICKYKEYSON) == 0)
        {
            cStickyKeys.dwFlags &= ~SKF_HOTKEYACTIVE;
            cStickyKeys.dwFlags &= ~SKF_CONFIRMHOTKEY;
            SystemParametersInfo(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &cStickyKeys, 0);
        }
        TOGGLEKEYS cToggleKeys = g_StartupToggleKeys;
        if ((cToggleKeys.dwFlags & TKF_TOGGLEKEYSON) == 0)
        {
            cToggleKeys.dwFlags &= ~TKF_HOTKEYACTIVE;
            cToggleKeys.dwFlags &= ~TKF_CONFIRMHOTKEY;
            SystemParametersInfo(SPI_SETTOGGLEKEYS, sizeof(TOGGLEKEYS), &cToggleKeys, 0);
        }
        FILTERKEYS cFilterKeys = g_StartupFilterKeys;
        if ((cFilterKeys.dwFlags & FKF_FILTERKEYSON) == 0)
        {
            cFilterKeys.dwFlags &= ~FKF_HOTKEYACTIVE;
            cFilterKeys.dwFlags &= ~FKF_CONFIRMHOTKEY;
            SystemParametersInfo(SPI_SETFILTERKEYS, sizeof(FILTERKEYS), &cFilterKeys, 0);
        }
    }
}

// PC 0x004A3750
void SetAurora2daData()
{
    int nDefault = NO_FACE_MATERIAL;
    C2DA* p2DA = g_pRules->m_p2DArrays->GetSurfaceMaterialTable();
    int nWalkColumn = p2DA->GetColumnIndex("Walk");
    int nDrivableColumn = p2DA->GetColumnIndex("Drivable");
    int nLabelColumn = p2DA->GetColumnIndex("Label");
    int nFlareBlockColumn = p2DA->GetColumnIndex("FlareBlock");
    int nCount = p2DA->GetNumRows();
    bool* pbWalkable = new bool[nCount * FACE_MATERIAL_FLAGS];
    bool* pbDrivable = pbWalkable + nCount;
    bool* pbTrigger = pbDrivable + nCount;
    bool* pbFlareBlock = pbTrigger + nCount;
    CExoString sLabel;
    for (int i = 0; i < nCount; i++)
    {
        int nValue;
        pbWalkable[i] = p2DA->GetINTEntry(i, nWalkColumn, &nValue) && nValue == 1;
        pbDrivable[i] = p2DA->GetINTEntry(i, nDrivableColumn, &nValue) && nValue == 1;
        pbFlareBlock[i] = p2DA->GetINTEntry(i, nFlareBlockColumn, &nValue) && nValue == 1;
        if (p2DA->GetCExoStringEntry(i, nLabelColumn, &sLabel) && stricmp(sLabel.CStr(), "Trigger") == 0)
        {
            pbTrigger[i] = true;
            nDefault = i;
        }
        else
        {
            pbTrigger[i] = false;
        }
    }
    AurSetFaceMaterials(nCount, nDefault, pbWalkable, pbDrivable, pbTrigger, pbFlareBlock, NULL);
    delete[] pbWalkable;
}

// PC 0x004A53B0
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR szCmdLine, int nCmdShow)
{
    LtiDebug_EnableAllocLogging(false);
    LtiDebug_SetMemAllocDeltas(NULL);
    SettingsSerializer::Init("JadeEmpire");
    SystemParametersInfo(SPI_GETSTICKYKEYS, sizeof(STICKYKEYS), &g_StartupStickyKeys, 0);
    SystemParametersInfo(SPI_GETTOGGLEKEYS, sizeof(TOGGLEKEYS), &g_StartupToggleKeys, 0);
    SystemParametersInfo(SPI_GETFILTERKEYS, sizeof(FILTERKEYS), &g_StartupFilterKeys, 0);

    // The game runs on the first processor only
    OSVERSIONINFO cVersion;
    cVersion.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
    BOOL bResult = GetVersionEx(&cVersion);
    if (bResult && cVersion.dwPlatformId == VER_PLATFORM_WIN32_NT && cVersion.dwMajorVersion >= 4)
    {
        DWORD nProcessMask;
        DWORD nSystemMask;
        bResult = GetProcessAffinityMask(GetCurrentProcess(), &nProcessMask, &nSystemMask);
        if (bResult && (nProcessMask & 1))
            SetProcessAffinityMask(GetCurrentProcess(), 1);
    }

    g_nScreenWidth = SettingsSerializer::GetSetting("Render", "ScrW", GUI_SCREEN_WIDTH, false, true);
    g_nScreenHeight = SettingsSerializer::GetSetting("Render", "ScrH", GUI_SCREEN_HEIGHT, false, true);
    g_ScrXScale = g_nScreenWidth / 640.0f;
    g_ScrYScale = g_nScreenHeight / 480.0f;
    if (g_nScreenHeight <= 480)
        g_fFontScale = 0.89f;
    else if (g_nScreenHeight <= 600)
        g_fFontScale = 0.85f;
    else if (g_nScreenHeight <= 800 && g_nScreenWidth != SCREEN_WIDTH_1152)
        g_fFontScale = 0.75f;
    else
        g_fFontScale = 0.7f;

    if (!FindWindow("JadeEmpPC", "Jade Empire"))
    {
        g_hInst = hInstance;
        AllowAccessibilityShortcutKeys(false);
        RECT cScreen;
        cScreen.top = 0;
        cScreen.left = 0;
        cScreen.right = RenderSystem::r_settings.m_nWidth;
        cScreen.bottom = RenderSystem::r_settings.m_nHeight;
        RenderSystem::Log("WinMain.cpp SET #3!!!\n");
        if (!ClipCursor(&cScreen))
            RenderSystem::Log("Unable to set the clip cursor rect! (%i)", GetLastError());
        if (SettingsSerializer::GetSetting("Game", "LogExceptions", TRUE, false, true))
        {
            LtiDebug_Init();
            __try
            {
                PlayGame();
            }
            __except (LtiDebug_ExceptionFilter(GetExceptionInformation()))
            {
            }
            LtiDebug_Shutdown();
            RenderSystem::Log("WinMain.cpp NULL #5!!!\n");
            if (!ClipCursor(NULL))
                RenderSystem::Log("Unable to reset the clip cursor rect! (%i)", GetLastError());
            ReleaseCapture();
            AllowAccessibilityShortcutKeys(true);
            while (ShowCursor(TRUE) < 0)
                ;
            if (hMutex)
                ReleaseMutex(hMutex);
            CloseSettingsKey();
        }
        else
        {
            PlayGame();
        }
    }
    return 0;
}

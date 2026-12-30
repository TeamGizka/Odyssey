///////////////////////////////////////////////////////////////////////////////
//  winmain.cpp
//
//  The program of the PC build: its window, its clock and its screen.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <new>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cguimanager.h"
#include "cpanelloadingscreen.h"
#include "crules.h"
#include "aimaster.h"
#include "cplayercreature.h"
#include "cguimessagebox.h"
#include "cpanelmain.h"
#include "cpanelmenu.h"
#include "cgameoptions.h"
#include "controllerrumble.h"
#include "pathfind.h"
#include "carea.h"
#include "exotlktable.h"
#include "worldtimer.h"
#include "exomovieplayer.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurinternal.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurstring.h"
#include "../Aurora/aurrenderdx.h"
#include "Lti/RenderSystem.h"
#include "Lti/SettingsSerializer.h"
#include "Lti/Lti_Debug.h"

#define MILLISECONDS_PER_SECOND     1000

// The surface materials: the material of a face without one, and the flags kept of each row
#define NO_FACE_MATERIAL            0x40000000
#define FACE_MATERIAL_FLAGS         5

#define CLEAR_ALL                   (CLEAR_COLOR | CLEAR_DEPTH_STENCIL)

// The screen the panels are laid out for
#define GUI_SCREEN_WIDTH            640
#define GUI_SCREEN_HEIGHT           480
#define SCREEN_WIDTH_1152           1152

#define RESOURCE_IMAGE_FILE_LOADED  3

#define TLK_STRREF_SAVING           4065
#define TLK_STRREF_OPTIONS_NOT_LOADED 129422
#define TLK_STRREF_QUICK_SAVE       130592

// The memory of the console the game was written for, in kilobytes
#define TOTAL_MEMORY                131072.0f

// The seconds of one frame, at most and at least
#define MAX_FRAME_TIME              0.25f
#define MIN_FRAME_TIME              0.0001f

#define CLAMPED_FRAME_TIME          33          // milliseconds
#define ATTRACT_MODE_IDLE_TIME      30000000    // microseconds

#define SAVE_DISK_SPACE             0x3200000
#define SAVE_SCREEN_TIME            3000        // milliseconds
#define SAVE_SCREEN_STEPS           17
char* AurGetVersionString(char* sArguments);
void AurRenderStrings();
void AurStringsClearBuffer();
void AurStringsRenderBuffer();
void SetConsoleFontColor(char* szColors);
HWND AurCreateWindow(char* sName, int nUnused, WNDPROC pWndProc);
void AurCloseWindow();
LRESULT CALLBACK AurWndProc(HWND hWindow, UINT nMsg, WPARAM wParam, LPARAM lParam);
int AurWindowUp();
void AllowAccessibilityShortcutKeys(bool bAllow);
void PlayGame();
void SetDebugObjects(const SafePointer<CAurObject>& pCharacter, const SafePointer<CAurObject>& pSelected);
extern const BOOL RenderHexGrid;
extern float g_fFontScale;
extern float FPS;
extern float memoryfree;
extern int MouseX;
extern int MouseY;
extern int WindowActive;
extern int exportmembers;
extern int memoryused;
extern int maxmemoryused;
extern BOOL g_ltiQuickSave;
extern bool g_LogRenderPaths;
HWND g_hWnd = NULL;
void* g_pAurora = NULL;
CAurScene* g_pScene = NULL;
HANDLE hMutex = NULL;
HINSTANCE g_hInst = NULL;
unsigned __int64 g_nCurrentUpdate = 0;
int g_nScreenWidth = GUI_SCREEN_WIDTH;
int g_nScreenHeight = GUI_SCREEN_HEIGHT;
float g_ScrXScale = 1.0f;
float g_ScrYScale = 1.0f;
int g_nBitsPerPixel = 32;
bool g_LogRenderPathsNextFrame = false;
BOOL g_bDrawThisFrame = TRUE;
int g_MemWarningThreshold = 9999;
LtiDebugMemDeltaEntry g_DbgDeltaEntries[2] = { { 704, -1, 0 }, { 192, 1, 0 } };
LtiDebugMemDelta g_DbgDelta = { 2, g_DbgDeltaEntries, 0, 240000, 260000, 0 };
bool g_ShuttingDown = false;
CAppBase* g_pAppBase = NULL;
CRules* g_pRules = NULL;
CExoString g_strArtOverrideINI("HD0:art");
CExoSound* g_pExoSound = NULL;
HHOOK g_hKeyboardHook = NULL;
BOOL g_bBeginScene = FALSE;
int g_nUseBigMusicPackets = FALSE;
static SafePointer<CAurObject> character;
static SafePointer<CAurObject> selected;
STICKYKEYS g_StartupStickyKeys = { sizeof(STICKYKEYS), 0 };
TOGGLEKEYS g_StartupToggleKeys = { sizeof(TOGGLEKEYS), 0 };
FILTERKEYS g_StartupFilterKeys = { sizeof(FILTERKEYS), 0 };

// PC 0x004A3450
int GetPerfTime()
{
    static bool init = false;
    static LARGE_INTEGER appStartTime;
    LARGE_INTEGER nFrequency;
    LARGE_INTEGER nNow;
    if (!init)
    {
        QueryPerformanceCounter(&appStartTime);
        init = true;
    }
    if (QueryPerformanceFrequency(&nFrequency) && QueryPerformanceCounter(&nNow))
        return (int)((nNow.QuadPart - appStartTime.QuadPart) * MILLISECONDS_PER_SECOND / nFrequency.QuadPart);
    return GetTickCount();
}

char* loadvis(char* sArguments)
{
    char szName[32];
    sscanf(sArguments, "%s", szName);
    if (g_pScene->LoadVisibility(szName))
    {
        return "ok";
    }
    return "nope";
}

char* DisplayVersion(char* sArguments)
{
    if (g_pAppBase->m_bThreadedMovie)
    {
        return "No text display during load movie";
    }
    CExoFile cFile("SCRATCH:\\Version", RESTYPE_TXT, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
    CExoString sText;
    sText.Format("Version: %d S\n", g_pAppBase->m_nBuildNumber);
    sText.Format("Version: %d R\n", g_pAppBase->m_nBuildNumber);
    AurPostString(sText.CStr(), 4, 9, 12.2f);
    AurPostString(sText.CStr(), 40, 9, 12.2f);
    cFile.Write(sText);
    sText.Format("\"%s\"\n", g_pAppBase->m_sBuildName.CStr());
    AurPostString(sText.CStr(), 4, 11, 12.2f);
    AurPostString(sText.CStr(), 40, 11, 12.2f);
    cFile.Write(sText);
    sText.Format("\"%s\"\n", g_pAppBase->m_sBuildDate.CStr());
    AurPostString(sText.CStr(), 4, 13, 12.2f);
    AurPostString(sText.CStr(), 40, 13, 12.2f);
    cFile.Write(sText);
    sText.Format("Aurora Version: %s\n", AurGetVersionString(""));
    AurPostString(sText.CStr(), 4, 15, 12.2f);
    AurPostString(sText.CStr(), 40, 15, 12.2f);
    cFile.Write(sText);
    return "";
}

void UpdateCPUTime()
{
    if (g_pAppBase->GetPauseTimer())
    {
        DeltaT = (__int64)g_pAppBase->GetPauseTimer()->GetSnapshotTimeDifference() * 0.000001f;
        if (DeltaT > MAX_FRAME_TIME)
            DeltaT = MAX_FRAME_TIME;
        else if (DeltaT <= 0.0f)
            DeltaT = MIN_FRAME_TIME;
        g_pAppBase->m_fFrameTime = DeltaT;
        g_pAppBase->GetPauseTimer()->SetSnapshotTime(1.0f);
    }
}

void UpdateExecutionTime()
{
    if (g_pAppBase->GetWorldTimer() && !g_pAppBase->GetWorldTimer()->m_bPaused)
    {
        g_pAppBase->m_fElapsed = (__int64)g_pAppBase->GetWorldTimer()->GetSnapshotTimeDifference() * 0.000001f;
        g_pAppBase->GetWorldTimer()->SetSnapshotTime(1.0f);
    }
    else
    {
        g_pAppBase->m_fElapsed = 0.0f;
    }
}

void UpdateGameTime()
{
    static float fTimeRate = 1.0f;
    if (g_pAppBase->GetGameTimer() && !g_pAppBase->GetGameTimer()->m_bPaused)
    {
        fTimeRate = 1.0f;
        if (g_pAppBase->m_oidFocusCreature != CObjectId::INVALID_ID)
            fTimeRate = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetFocusCreature())->AsCCreature()->m_cFocus.m_fTimeFactor;
        g_pAppBase->m_fRealFrameTime = (__int64)g_pAppBase->GetGameTimer()->GetSnapshotTimeDifference() * 0.000001f;
        g_pAppBase->GetGameTimer()->SetSnapshotTime(fTimeRate);
    }
    else
    {
        g_pAppBase->m_fRealFrameTime = 0.0f;
    }
}

void UpdateTimeSnapshots()
{
    UpdateCPUTime();
    UpdateExecutionTime();
    UpdateGameTime();
}

// PC 0x004A3750
void SetAurora2daData()
{
    int nDefault = NO_FACE_MATERIAL;
    C2DA* p2DA = g_pRules->Get2DArrays()->GetSurfaceMaterialTable();
    int nWalkColumn;
    int nDrivableColumn;
    int nLabelColumn;
    int nFlareBlockColumn;
    {
        nWalkColumn = p2DA->GetColumnIndex("Walk");
        nDrivableColumn = p2DA->GetColumnIndex("Drivable");
        nLabelColumn = p2DA->GetColumnIndex("Label");
        CExoString sColumn("FlareBlock");
        nFlareBlockColumn = p2DA->GetColumnIndex(sColumn);
    }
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

CAppBase::~CAppBase()
{
    Clean();
}

// PC 0x004A3A40
void PlayGame()
{
    int nNumRequested = 0;
    exportmembers = 0;

    // One copy of the game at a time
    hMutex = OpenMutex(SYNCHRONIZE, FALSE, "JadeEmpire");
    if (hMutex)
        goto Failed;
    hMutex = CreateMutex(NULL, FALSE, "JadeEmpire");
    BOOL bFirstFrame = TRUE;
    CAppBase::CheckForDemoRebootInfoFromXBox();
    g_pAppBase = new CAppBase();
    g_pAppBase->StartServices();
    g_pAppBase->GetXbInput()->m_aGamepads[0].m_cInputSettings.Load();
    g_pExoBase->GetTlkTable()->SetEvade(g_pAppBase->GetXbInput()->m_aGamepads[0].m_cInputSettings.GetEvadeMethod());
    g_hWnd = AurCreateWindow("Jade Empire", 1, AurWndProc);
    if (!g_hWnd)
    {
Failed:
        exit(1);
    }

    g_pAppBase->CheckForRebootInfoFromXBox();
    CPanelStatic* pStatic = NULL;
    if (!g_pAppBase->m_pRebootInfo)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_STATIC, 0);
        pStatic = (CPanelStatic*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC);
        pStatic->SetRandomStaticImage();
        pStatic->m_pBackground->SetExtent(pStatic->m_cExtent);
        UpdateScreen(FALSE, TRUE);
    }
    g_pAppBase->HandlePotentialRebootLoadScreen();
    D3DRender::SetDepthFunc(Aurora::CMP_LEQUAL);
    g_pAppBase->SetEventDescriptions();
    g_pScene = NewCAurScene("scene");
    AurDisableHeadLight();
    SetConsoleFontColor("1.0 1.0 1.0 1.0 1.0 1.0 1.0 0.5");
    g_pAppBase->RequestCacheList("startsound", &nNumRequested);
    if (pStatic && nNumRequested > 0)
    {
        pStatic->SetRandomStaticImage();
        UpdateScreen(FALSE, TRUE);
    }
    g_pAppBase->RequestCacheList("startbips1", &nNumRequested);
    if (pStatic && nNumRequested > 0)
    {
        pStatic->SetRandomStaticImage();
        UpdateScreen(FALSE, TRUE);
    }
    g_pAppBase->RequestCacheList("startbips2", &nNumRequested);
    if (pStatic && nNumRequested > 0)
    {
        pStatic->SetRandomStaticImage();
        UpdateScreen(FALSE, TRUE);
    }
    CExoString sGlobal("HD0:Data\\global-a");
    if (g_pExoResMan->GetResourceImageFileState(sGlobal) != RESOURCE_IMAGE_FILE_LOADED)
        g_pAppBase->LoadResources();
    if (g_pAppBase->GetGuiManager()->GetLoadingScreen())
    {
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->IncrementStep();
        UpdateScreen(FALSE, TRUE);
    }

    g_pExoSound = new CExoSound();
    g_pExoSound->SetMusicVolume(g_pAppBase->GetGameOptions()->GetMusicVolume() * 0.01f);
    g_pExoSound->SetVoiceVolume(g_pAppBase->GetGameOptions()->GetVoiceVolume() * 0.01f);
    g_pExoSound->SetSoundFXVolume(g_pAppBase->GetGameOptions()->GetSoundFXVolume() * 0.01f);
    g_pExoSound->HeadphoneSupport(g_pAppBase->GetGameOptions()->GetHeadphones());
    g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    g_pAppBase->ResetIdleTime();

    // An artist's file names an area to start in
    CExoString sArea;
    char szSection[] = "Autoload";
    char szEntry[] = "Area";
    if (CExoIni::ReadIniEntry(sArea, g_strArtOverrideINI.CStr(), szSection, szEntry, FALSE) == TRUE)
    {
        g_cOverrideLayout = sArea;
        g_bArtistOverride = TRUE;
        g_pAppBase->GetXbInput()->SetActiveGamepad(g_pAppBase->m_cXbInput.m_cGUIInput.m_aActions[GUIACTION_GAMEPAD].m_nState, 0);
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        pCampaign->New();
        CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
        pPlayer->m_oidSelf.SetArea(0);
        pCampaign->SetActiveArea(pPlayer->m_oidSelf.GetArea(), CExoString(), 0xFFFFFFFF);
    }
    else
    {
        if (pStatic)
        {
            pStatic->SetRandomStaticImage();
            UpdateScreen(FALSE, TRUE);
        }
        g_pAppBase->RequestCacheList("stylestunt", &nNumRequested);
        if (pStatic && nNumRequested > 0)
        {
            pStatic->SetRandomStaticImage();
            UpdateScreen(FALSE, TRUE);
        }
        g_pAppBase->RequestCacheList("stylevisual", &nNumRequested);
        if (pStatic && nNumRequested > 0)
        {
            pStatic->SetRandomStaticImage();
            UpdateScreen(FALSE, TRUE);
        }
        BOOL bReboot = g_pAppBase->m_pRebootInfo != NULL;
        g_pAppBase->HandlePotentialReboot();
        if (!bReboot)
        {
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC))
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STATIC);
            g_pAppBase->m_bInMainMenu = TRUE;
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_MENU, 0);
            g_pAppBase->GetGuiManager()->GetMenu()->ShowMenu(TRUE, 0.0f);
        }
    }
    float fGamma = g_pAppBase->GetGameOptions()->m_fGamma;
    AurSetGamma(fGamma);
    SetAurora2daData();
    g_pAppBase->GetPauseTimer()->SetSnapshotTime(1.0f);
    g_pAppBase->ResetInputTime();
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC))
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STATIC);

    if (g_pAppBase && g_pAppBase->GetGameOptions() && g_pAppBase->GetGameOptions()->m_nReserved32 != 0 &&
        g_pAppBase->GetGameOptions()->m_nReserved32 != 1)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirmation = g_pAppBase->GetGuiManager()->GetConfirmation();
        pConfirmation->HideCancelButton(TRUE);
        g_pExoBase->GetTlkTable()->SetCustomToken(0, "JadeGO");
        pConfirmation->SetTextLabel(TLK_STRREF_OPTIONS_NOT_LOADED);
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))
            pConfirmation->DoAutoPause();
    }

    BOOL bWindowPaused = FALSE;
    unsigned int nNextFrameTime = 0;
    BOOL bClampFPS = SettingsSerializer::GetSetting("Game", "ClampFPS", TRUE, false, true);
    g_ShuttingDown = false;
    RECT cScreen;
    cScreen.top = 0;
    cScreen.left = 0;
    cScreen.right = RenderSystem::r_settings.m_nWidth;
    cScreen.bottom = RenderSystem::r_settings.m_nHeight;
    RenderSystem::Log("WinMain.cpp SET #1!!!\n");
    BOOL bClipped = ClipCursor(&cScreen);
    if (!bClipped)
        RenderSystem::Log("Unable to clip rect: (%i)", GetLastError());

    while (AurWindowUp() && !g_ShuttingDown)
    {
        if (bClampFPS)
        {
            unsigned int nTime = GetPerfTime();
            if (nTime < nNextFrameTime)
            {
                while (nTime < nNextFrameTime)
                {
                    unsigned int nWait = nNextFrameTime - nTime;
                    if ((int)nWait > 0 && nWait <= CLAMPED_FRAME_TIME)
                        Sleep(nWait);
                    nTime = GetPerfTime();
                }
            }
            else
            {
                nNextFrameTime = nTime;
                Sleep(0);
            }
            nNextFrameTime += CLAMPED_FRAME_TIME;
        }

        memoryused = (int)(TOTAL_MEMORY - memoryfree);
        if (maxmemoryused < memoryused)
            maxmemoryused = memoryused;

        if (g_pAppBase->GetPauseTimer())
        {
            DeltaT = (__int64)g_pAppBase->GetPauseTimer()->GetSnapshotTimeDifference() * 0.000001f;
            if (DeltaT > MAX_FRAME_TIME)
                DeltaT = MAX_FRAME_TIME;
            else if (DeltaT <= 0.0f)
                DeltaT = MIN_FRAME_TIME;
            g_pAppBase->m_fFrameTime = DeltaT;
            g_pAppBase->GetPauseTimer()->SetSnapshotTime(1.0f);
        }
        if (g_pAppBase->GetWorldTimer() && !g_pAppBase->GetWorldTimer()->m_bPaused)
        {
            g_pAppBase->m_fElapsed = (__int64)g_pAppBase->GetWorldTimer()->GetSnapshotTimeDifference() * 0.000001f;
            g_pAppBase->GetWorldTimer()->SetSnapshotTime(1.0f);
        }
        else
        {
            g_pAppBase->m_fElapsed = 0.0f;
        }
        if (g_pAppBase->GetGameTimer() && !g_pAppBase->GetGameTimer()->m_bPaused)
        {
            float fTimeRate = 1.0f;
            if (g_pAppBase->m_oidFocusCreature != CObjectId::INVALID_ID)
                fTimeRate = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetFocusCreature())->AsCCreature()->m_cFocus.m_fTimeFactor;
            g_pAppBase->m_fRealFrameTime = (__int64)g_pAppBase->GetGameTimer()->GetSnapshotTimeDifference() * 0.000001f;
            g_pAppBase->GetGameTimer()->SetSnapshotTime(fTimeRate);
        }
        else
        {
            g_pAppBase->m_fRealFrameTime = 0.0f;
        }

        // A movie has the screen for itself
        if (g_pAppBase->m_pMoviePlayer && g_pAppBase->m_pMoviePlayer->IsMoviePlaying() &&
            !g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
        {
            CExoMoviePlayer::m_bRenderedFrame = FALSE;
            if (g_pAppBase->m_pMoviePlayer->RenderFrame(FALSE, -1, -1, -1, -1))
            {
                if (CExoMoviePlayer::m_bRenderedFrame)
                    D3DRender::SwapBuffers(NULL);
                if (g_pAppBase->GetControllerRumble())
                    g_pAppBase->GetControllerRumble()->UpdateRumble(DeltaT, DeltaT);
                if (!g_pAppBase->m_pMoviePlayer->ProcessInput())
                    g_pAppBase->m_pMoviePlayer->StopMovie();
            }
            else
            {
                g_pAppBase->m_pMoviePlayer->StopMovie();
            }
            continue;
        }

        if (g_pAppBase->GetPauseRequested() != g_pAppBase->GetGamePaused())
        {
            BOOL bUnpause = g_pAppBase->m_bUnpauseRequested;
            g_pAppBase->SetGamePaused(g_pAppBase->GetPauseRequested(), bUnpause);
            g_pAppBase->m_bPauseRequested = g_pAppBase->GetGamePaused();
        }
        AurIncrementGlobalFrameCounter();
        BOOL bDrawScene = CPreventGameFromDrawing::m_nReferences == 0;
        g_bDrawThisFrame = TRUE;
        g_bBeginScene = TRUE;
        if (g_LogRenderPathsNextFrame)
        {
            g_LogRenderPaths = true;
            RenderSystem::Log("\n---- BEGIN ONE FRAME OF RENDER PATH LOGGING ----\n");
            g_LogRenderPathsNextFrame = false;
        }

        // The game stops while its device or its window is away
        D3DRender::BeginScene();
        if (!bInD3dScene)
        {
            if ((g_pAppBase->GetGuiManager()->m_bGameSceneSaved || g_pAppBase->GetCampaign()->m_pMiniGame) && !g_pAppBase->GetGamePaused())
            {
                OutputDebugString("SETTING COMBAT PAUSE BECAUSE RENDERING DEVICE IS LOST!\n");
                g_pAppBase->SetCombatPaused(TRUE, FALSE);
                bWindowPaused = TRUE;
                RenderSystem::Log("WinMain.cpp NULL #1!!!\n");
                ClipCursor(NULL);
            }
            bDrawScene = FALSE;
            g_bDrawThisFrame = FALSE;
        }
        else
        {
            if (!WindowActive)
            {
                if ((g_pAppBase->GetGuiManager()->m_bGameSceneSaved || g_pAppBase->GetCampaign()->m_pMiniGame) && !g_pAppBase->GetGamePaused())
                {
                    OutputDebugString("SETTING COMBAT PAUSE BECAUSE WINDOW ISN'T ACTIVE!\n");
                    g_pAppBase->SetCombatPaused(TRUE, FALSE);
                    bWindowPaused = TRUE;
                    RenderSystem::Log("WinMain.cpp NULL #2!!!\n");
                    ClipCursor(NULL);
                }
            }
            else if (bWindowPaused)
            {
                OutputDebugString("SETTING COMBAT UNPAUSED BECAUSE WINDOW IS NOW ACTIVE AND WE ARE IN SCENE!\n");
                g_pAppBase->SetCombatPaused(FALSE, FALSE);
                bWindowPaused = FALSE;
                RECT cClip;
                cClip.top = 0;
                cClip.left = 0;
                cClip.right = RenderSystem::r_settings.m_nWidth;
                cClip.bottom = RenderSystem::r_settings.m_nHeight;
                RenderSystem::Log("WinMain.cpp SET #2!!!\n");
                ClipCursor(&cClip);
            }
            D3DRender::Clear(CLEAR_ALL);
            if (bDrawScene && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetCamera())
                g_pAppBase->GetCampaign()->GetCamera()->RenderSceneStage(0);
        }

        AurStringsClearBuffer();
        if (g_pAppBase->GetGamePaused())
        {
            g_pAppBase->UpdateGamePaused();
            if (g_bDrawThisFrame && bDrawScene)
                g_pAppBase->GetCampaign()->GetCamera()->RenderSceneStage(1);
        }
        else
        {
            g_pAppBase->m_nReserved76 = 1;
            unsigned __int64 nTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
            if (nTime - g_pAppBase->GetFadeEndTime() >= ATTRACT_MODE_IDLE_TIME && g_pAppBase->AttractModePossible())
                g_pAppBase->ActivateAttractMode();
            BOOL bDraw = bDrawScene != FALSE;
            g_pAppBase->Update(bDraw);
            ++g_nCurrentUpdate;
        }
        if (g_pAppBase->GetCampaign())
        {
            if (bDrawScene && g_bDrawThisFrame)
                g_pAppBase->GetCampaign()->GetCamera()->RenderSceneStage(2);
            if (RenderHexGrid == TRUE && g_bDrawThisFrame)
                g_pAppBase->GetCampaign()->GetPathEngine()->m_pGrid->DebugRender();
        }
        if (g_bDrawThisFrame && bInD3dScene)
        {
            AurGUIPerFrameSetup();
            g_pAppBase->GetGuiManager()->Draw(DeltaT);
        }
        if (CAppBase::DISPLAY_FPSMEM && SettingsSerializer::GetSetting("Debug", "ShowFPS", FALSE, false, true))
        {
            CExoString sText;
            sText.Format("FPS: %5.2f", FPS);
            AurPostString(sText.CStr(), (int)(g_ScrXScale * 20.0f + 0.5f), (int)(g_ScrYScale * 30.0f + 0.5f), 1.0f);
            sText.Format("Mouse (%i,%i)", MouseX, MouseY);
            AurPostString(sText.CStr(), (int)(g_ScrXScale * 20.0f + 0.5f), (int)(g_ScrYScale * 32.0f + 0.5f), 1.0f);
        }
        if (g_bDrawThisFrame && bInD3dScene)
        {
            AurRenderStrings();
            AurStringsRenderBuffer();
        }
        if (g_bDrawThisFrame && bInD3dScene)
        {
            D3DRender::EndScene(TRUE);
            D3DRender::SwapBuffers(NULL);
            if (g_LogRenderPaths)
            {
                g_LogRenderPaths = false;
                RenderSystem::Log("---- END RENDER PATH LOGGING ----\n\n");
            }
        }
        g_bBeginScene = FALSE;
        if (bFirstFrame)
        {
            g_pAppBase->GrassInit();
            bFirstFrame = FALSE;
        }
        if (g_pExoSound && g_pAppBase->GetCampaign())
            g_pExoSound->Update(g_pAppBase->GetCampaign()->GetCamera(), FALSE);

        // The saves the scripts and the player asked for
        if (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->m_bAutoSavePlotPoint == TRUE)
        {
            if (!g_pAppBase->IsPlayerInCombatState())
                g_pAppBase->GetCampaign()->Save(g_pAppBase->GetCampaign()->m_lsAutoSavePlotPointName.GetString(0), SAVETYPE_PLOTPOINT);
            g_pAppBase->GetCampaign()->m_bAutoSavePlotPoint = FALSE;
        }
        if (g_ltiQuickSave || (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->m_bAutoSave == TRUE))
        {
            if (!g_pAppBase->IsPlayerInCombatState())
            {
                char szDrive[8];
                ULARGE_INTEGER nFreeBytes;
                SettingsSerializer::GetGameDrive(szDrive);
                if (GetDiskFreeSpaceEx(szDrive, &nFreeBytes, NULL, NULL) && nFreeBytes.QuadPart >= SAVE_DISK_SPACE)
                {
                    if (g_pExoSound)
                    {
                        OutputDebugString("My Pause\n");
                        g_pExoSound->Pause(TRUE);
                        Sleep(250);
                        OutputDebugString("Post Pause\n");
                    }
                    g_pAppBase->SetGamePaused(TRUE, FALSE);
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 1);
                    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetSteps(20);
                    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetCurrentStep(0);
                    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetLoadingText(TLK_STRREF_SAVING);
                    unsigned __int64 nStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
                    UpdateScreen(FALSE, TRUE);
                    if (g_ltiQuickSave)
                    {
                        STR_RES strRes;
                        g_pExoBase->GetTlkTable()->Fetch(TLK_STRREF_QUICK_SAVE, strRes, 0, FALSE, TRUE);
                        WCHAR wszName[522];
                        MultiByteToWideChar(CP_UTF8, 0, strRes.m_sString.CStr(), strlen(strRes.m_sString.CStr()) + 1, wszName, 522);
                        g_pAppBase->GetCampaign()->Delete(wszName);
                        g_pAppBase->GetCampaign()->Save(strRes.m_sString.CStr(), SAVETYPE_NORMAL);
                    }
                    else
                    {
                        g_pAppBase->GetCampaign()->Save("", SAVETYPE_AUTOSAVE);
                    }

                    // The save screen stays for three seconds
                    int nWait = SAVE_SCREEN_TIME - (int)((g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - nStartTime) / 1000);
                    nWait = nWait > 0 ? nWait : 0;
                    for (int i = SAVE_SCREEN_STEPS; i > 0; i--)
                    {
                        g_pAppBase->GetGuiManager()->GetLoadingScreen()->IncrementStep();
                        UpdateScreen(FALSE, TRUE);
                        int nStep = nWait / i;
                        Sleep(nStep);
                        nWait -= nStep;
                    }
                    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
                    g_pAppBase->SetGamePaused(FALSE, FALSE);
                    if (g_pExoSound)
                    {
                        OutputDebugString("My Resume\n");
                        g_pExoSound->Resume();
                        Sleep(50);
                        OutputDebugString("Post Resume\n");
                    }
                }
            }
            g_pAppBase->GetCampaign()->m_bAutoSave = FALSE;
            g_ltiQuickSave = FALSE;
        }

        // The way to the next area is a reboot into the running game's save
        if (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->m_bPendingNewArea == TRUE)
        {
            CExoString sSaveName;
            sSaveName.Format("SCRATCH:\\%s\\", CAMPAIGN_INPROGRESS);
            sSaveName = g_pExoBase->GetExoAliasList()->ResolveFileName(sSaveName, RESTYPE_INVALID, FALSE);
            // [INFERRED] A dead statement. The image keeps two objects alive together here, and PlayGame is the first
            // function of the file to name the safe pointer built from a pointer. The callee is not known.
            // DEBT: the name SetDebugObjects and the form of a call are inferred
            if (FALSE)
                SetDebugObjects(NULL, NULL);
            CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame;
            pRebootInfo->SetSaveName(sSaveName);
            pRebootInfo->m_nBuildType = E3;
            pRebootInfo->SetGamepad(g_pAppBase->GetXbInput()->m_anActiveGamepads[0]);
            int nMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetSteps(1);
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetCurrentStep(0);
            unsigned long nVisited = g_pAppBase->GetCampaign()->GetAreaVisitedByTag(g_pAppBase->GetCampaign()->GetPendingAreaTag());
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_nHintsUsed = nVisited;
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetAreaTag(g_pAppBase->GetCampaign()->GetPendingAreaTag());
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->UpdateBackground();
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->UpdateLabel(0xFFFFFFFF, FALSE);
            pRebootInfo->m_nScreenIndex = g_pAppBase->GetGuiManager()->GetLoadingScreen()->GetScreenIndex();
            pRebootInfo->SetMovieIndex(g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_nMovieIndex);
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetMovieIndex(nMovie, FALSE);
            pRebootInfo->m_nLoadMovie = nMovie;
            g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
            g_pAppBase->GetCampaign()->m_bPendingNewArea = FALSE;
            if (g_pAppBase->GetCampaign()->GetPlayerCreature())
            {
                g_pAppBase->GetCampaign()->GetPlayerCreature()->SetMiniGameAreaTag(g_pAppBase->GetCampaign()->GetPendingAreaTag());
                g_pAppBase->GetCampaign()->GetPlayerCreature()->SetMiniGameWaypoint(g_pAppBase->GetCampaign()->GetPendingWayPoint());
                g_pAppBase->GetCampaign()->GetPlayerCreature()->ClearPassiveSelection(TRUE);
                g_pAppBase->GetCampaign()->GetPlayerCreature()->DeactivateAllHenchmen();
                g_pAppBase->m_pAIMaster->ClearAllEvents(g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf);
                g_pAppBase->GetCampaign()->GetPlayerCreature()->ClearAllActions();
                g_pAppBase->GetCampaign()->GetPlayerCreature()->SetLockOrientation(FALSE);
                g_pAppBase->GetCampaign()->Save(CAMPAIGN_INPROGRESS, SAVETYPE_INPROGRESS);
            }
        }

        g_pAppBase->HandlePotentialReboot();
        if (g_pAppBase->m_nReserved60444)
        {
            if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONTROL_DISPLAY) && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_IN_GAME_LOOP, 0);
            g_pAppBase->m_nReserved60444 = 0;
        }
    }
    exit(0);
    g_pAppBase->PreRebootCleanup();
    if (g_pScene)
    {
        delete g_pScene;
        g_pScene = NULL;
    }
    if (g_pExoSound)
    {
        delete g_pExoSound;
        g_pExoSound = NULL;
    }
    if (g_pAppBase)
    {
        delete g_pAppBase;
        g_pAppBase = NULL;
    }
    g_pExoBase->GetExoAliasList()->Clear();
    if (g_pExoResMan)
    {
        delete g_pExoResMan;
        g_pExoResMan = NULL;
    }
    if (g_pExoBase)
    {
        delete g_pExoBase;
        g_pExoBase = NULL;
    }
    CInputTypeManager::FinalClean();
    AurCloseWindow();
}

// PC 0x004A34D0
void UpdateScreen(BOOL bClear, BOOL bPresent)
{
    if (bClear || g_pAppBase->m_bThreadedMovie == FALSE)
    {
        AurIncrementGlobalFrameCounter();
        CExoMoviePlayer::m_bRenderedFrame = FALSE;
        D3DRender::BeginScene();
        if (bInD3dScene)
        {
            if (!bClear)
                AurMakeCurrent();
            AurStringsClearBuffer();
            if (!bClear)
            {
                D3DRender::Clear(CLEAR_ALL);
                if (bPresent)
                    g_pAppBase->GetCampaign()->GetCamera()->RenderScene();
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
            AurStringsRenderBuffer();
            D3DRender::EndScene(TRUE);
            if (g_pAppBase->m_bThreadedMovie == FALSE || CExoMoviePlayer::m_bRenderedFrame != FALSE)
                D3DRender::SwapBuffers(NULL);
        }
    }
}

void SetProcessorAffinity(unsigned int nProcessor)
{
    if (nProcessor < 32)
    {
        OSVERSIONINFO cVersion;
        cVersion.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
        BOOL bResult = GetVersionEx(&cVersion);
        if (bResult && cVersion.dwPlatformId == VER_PLATFORM_WIN32_NT && cVersion.dwMajorVersion >= 4)
        {
            DWORD nProcessMask;
            DWORD nSystemMask;
            bResult = GetProcessAffinityMask(GetCurrentProcess(), &nProcessMask, &nSystemMask);
            if (bResult)
            {
                DWORD nMask = 1;
                while (nProcessor--)
                    nMask *= 2;
                if (nProcessMask & nMask)
                    SetProcessAffinityMask(GetCurrentProcess(), nMask);
            }
        }
    }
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

    SetProcessorAffinity(0);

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
            __except (LtiDebug_HandleException(GetExceptionInformation()))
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
            SettingsSerializer::Shutdown();
        }
        else
        {
            PlayGame();
        }
    }
    return 0;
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

void EnterAurRenderLoop()
{
}

void AurRenderScene()
{
    CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
    if (pCamera)
    {
        AurIncrementGlobalFrameCounter();
        D3DRender::BeginScene();
        D3DRender::Clear(CLEAR_ALL);
        AurStringsClearBuffer();
        pCamera->RenderScene();
        D3DRender::EndScene(TRUE);
    }
}

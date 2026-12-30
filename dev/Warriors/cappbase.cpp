///////////////////////////////////////////////////////////////////////////////
//  cappbase.cpp
//  The application: what the game and its screens share.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include "exobase.h"
#include "exoresman.h"
#include "../exosound/exosound.h"
#include "cgameobject.h"
#include "ccombat.h"
#include "cplayercreature.h"
#include "ccampaign.h"
#include "vmachinecommands.h"
#include "xbinput.h"
#include "../minigame/cminigame.h"
#include "cguimessagebox.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "cwartlktable.h"
#include "cfloatymanager.h"
#include "crules.h"
#include "cappbase.h"
#include "ccombatinput.h"
#include "cplayercontrol.h"
#include "cbehaviorcombatcamera.h"
#include "cinputtypemanager.h"
#include "cattractmode.h"
#include "cpanelamulet2.h"
#include "controllerrumble.h"
#include "canimbase.h"
#include "cgameobject_visualeffects.h"
#include "cpanelplayerstatus.h"
#include "cpanelloadingscreen.h"
#include "cpanelhideload.h"
#include "careamap.h"
#include "carea.h"
#include "cpanelingameloop.h"
#include "exomovieplayer.h"
#include "cgameoptions.h"
#include "cobjectstorage.h"
#include "artplaceable.h"
#include "worldtimer.h"
#include "canimationsystem.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"
#include "../script/script.h"
#include "../exobase/xbox_port/iniparser.h"
#include "../AuroraInterface/aurorainterface.h"
#include "cgem.h"
#include "aimaster.h"
#include "ampeffect.h"
#include "ccombatlog.h"
#include "ccrusteffect.h"
#include "ceffectlodmanager.h"
#include "chintsystem.h"
#include "ctutorial.h"
#include "exo2da.h"
#include "Lti/SettingsSerializer.h"
#include "Lti/RenderSystem.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurstring.h"
#include "../Aurora/aurtexman.h"
#include "../Aurora/aurrenderdx.h"
#include "Lti/Lti_Debug.h"

// The version of the demo the console left for the reboot
#define DEMO_REBOOT_NONE            2
#define LAUNCH_TYPE_END_GAME        0
#define LAUNCH_TYPE_RESTART         1
#define LAUNCH_TYPE_NEW_GAME        2
#define LAUNCH_TYPE_LOAD_GAME       3
#define LAUNCH_TYPE_MINIGAME        4
#define LAUNCH_TYPE_QUICK_START     5

// The results of ReadCRCFile
#define READ_CRC_FILE_OK            0
#define READ_CRC_FILE_NOT_FOUND     1
#define READ_CRC_FILE_FAILED        2

#define MASTER_SAVE_PREFIX          "Msav"
#define MASTER_SAVE_PREFIX_LENGTH   4

#define CUTSCENE_KEY_LENGTH         32




#define WORLD_TIME_SCALE            1000000

// How often the rims of the henchmen are looked at behind the load screen
#define HENCHMEN_RIM_INTERVAL       0.5f

#define STATUS_FOCUS                18
#define STATUS_NO_FOCUS             66
#define CRUST_EFFECT_NO_FOCUS       181
#define TLK_STRREF_NO_FOCUS         75430
#define FOCUS_MODE_SOUND            9
#define SCENE_SPEED_FOCUS           3
#define MODEL_BODY                  255
#define MODEL_MOUNT                 254

// The buttons of the question before a minigame
#define TLK_STRREF_MINIGAME_YES     35200
#define TLK_STRREF_MINIGAME_NO      35201

//
// What the reboot into the menu tells the player
#define TLK_STRREF_NEW_GAME_FAILED  43781
#define TLK_STRREF_LOAD_GAME_FAILED 46952
#define REBOOT_WAIT_TIME            100
#define REBOOT_WAIT_LOOPS           100
// The number of a save stands behind its prefix
#define SAVE_NUMBER_POSITION        5
#define BUILD_NUMBER                173741
// Deletes an object the application owns
#define APP_DELETE(p)               if (p) { delete p; p = NULL; }
#define STATUS_COMBAT_INPUT         5
extern int WindowActive;
extern int g_DeleteBasicTextures;
extern HWND g_hWnd;
extern BOOL g_bBeginScene;
extern BOOL g_bDrawThisFrame;
extern bool g_ShuttingDown;
// The page a reboot hands on to the next title
struct LAUNCH_DATA
{
    unsigned char Data[3072];
};
//
//
//
// What the title that starts the game asks for (512 bytes)
struct KINGDOM_LAUNCH_DATA
{
    int m_nTitle;                           // +0
    int m_nType;                            // +4
    CMiniGameStats m_cMiniGameStats;        // +8
    int m_nScreenIndex;                     // +88
    int m_nLoadMovie;                       // +92
    unsigned int m_nMessage;                // +96
    BOOL m_bFromMiniGame;                   // +100
    int m_nMovieIndex;                      // +104
    union
    {
        struct
        {
            int m_nGamepad;                 // +108
            int m_nBuildType;               // +112
            union
            {
                char m_sSaveName[MAX_PATH]; // +116
                struct
                {
                    int m_nAppearance;      // +116
                    unsigned char m_nGender; // +120
                    int m_nBody;            // +124
                    int m_nMind;            // +128
                    int m_nSpirit;          // +132
                    int m_nHealth;          // +136
                    int m_nFocus;           // +140
                    int m_nChi;             // +144
                    int m_nStyle1;          // +148
                    int m_nStyle2;          // +152
                    char m_sName[50];       // +156
                    char m_sDirectory[300]; // +206
                    int m_nE3;              // +508
                };
            };
        };
        struct
        {
            int m_nMissionGroup;            // +108
            int m_nActiveGamepad;           // +112
            int m_nSecondGamepad;           // +116
            bool m_bTwoPlayers;             // +120
            bool m_bFromMenu;               // +121
            char m_sScratchPath[64];        // +122
            int m_anWeapons[MINIGAME_NUM_WEAPONS]; // +188
            bool m_bReturnToGame;           // +200
        };
    };
};
CExoResMan* g_pExoResMan = NULL;
int g_nWhoLaunchedMe = 0;
CAuroraInterface* g_pAuroraInterface = NULL;
LAUNCH_DATA g_CDXLaunchData = { 0 };
LAUNCH_DATA g_LaunchData = { 0 };
CExoBase* g_pExoBase = NULL;
int E3 = BUILDTYPE_NORMAL;
int Kiosk = 0;
int CoverMount = 0;
int CAppBase::DISPLAY_FPSMEM = 1;
char g_sLaunchDir[MAX_PATH];
BOOL Preorder = FALSE;

BOOL gUsingDVD = FALSE;
int gUseVince = 0;

extern BOOL g_bAreaOverride;
extern const float fSepiaDesaturation;
extern const Vector vSepiaColor;
const Vector focusmodesatcolor1(1.0f, 1.0f, 1.0f);
const Vector focusmodesatcolor2(1.0f, 1.0f, 1.0f);
const float focusmodesat1 = 0.0f;
const float focusmodesat2 = 0.4f;
extern const int focusmodefuzzyness = 4;
bool g_bLaunchedByJade = false;
bool g_PrevJadeTimeout = false;
static float s_fHenchmenRimTime = 0.0f;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

static BOOL IsPreorder(const CExoString& sFileName)
{
    return FALSE;
}

// PC 0x0040E820
CAppBase::CAppBase()
{
    CExoString::InitExoString();
    m_nBuildNumber = BUILD_NUMBER;
    m_nVersion = 0;
    m_sBuildName = "Automated Build";
    m_sBuildDate = "2005-3-14__1915";
    m_pVirtualMachineCommands = NULL;
    m_pVirtualMachine = NULL;
    m_pGameTimer = NULL;
    m_pWorldTimer = NULL;
    m_pPauseTimer = NULL;
    m_pTlkTable = NULL;
    m_pCampaign = NULL;
    m_pMoviePlayer = NULL;
    m_pGameOptions = NULL;
    m_fHideLoadTime = -1.0f;
    m_bHideLoadShown = FALSE;
    m_nRimBaseCamp = -1;
    m_nRimState = -1;
    m_pGuiManager = NULL;
    m_nInputClass = 1;
    m_fFrameTime = 0.0f;
    m_bGamePaused = FALSE;
    m_bPauseRequested = FALSE;
    m_bUnpauseRequested = FALSE;
    m_bCombatPaused = FALSE;
    m_bRunning = 1;
    m_nPauseTime = 0;
    m_nPausedTime = 0;
    m_nPauseCount = 0;
    m_bAttractMode = FALSE;
    m_bInMainMenu = FALSE;
    m_nFadeEndTime = 0;
    m_pAttractMode = NULL;
    m_pControllerRumble = NULL;
    m_pCombatLog = NULL;
    m_pGemRepository = NULL;
    m_nLaunchType = 0;
    m_sLaunchPath = "";
    m_oidFocusCreature = CObjectId::INVALID_ID;
    m_pRebootInfo = NULL;
    m_pGameInput = NULL;
    m_pCombatInput = NULL;
    m_bRestoreCombatState = FALSE;
    m_pAnimationSystem = NULL;
    m_bEnvironmentAnimated = 1;
    m_fEnvironmentSpeed = 1.0f;
    m_bCombatInputEnabled = TRUE;
    m_bThreadedMovie = FALSE;
    m_bMiniGameScriptRun = FALSE;
    m_afStatScales[0] = 1.0f;
    m_afStatScales[1] = 1.0f;
    m_afStatScales[2] = 1.0f;
    m_oidDepthOfFieldCenter = CObjectId::INVALID_OID;
    m_fDepthOfFieldWidth = 5.0f;
    m_bSepiaEffect = FALSE;
    Vector& vSaturation = m_vSaturation;
    vSaturation.m_fX = 1.0f;
    vSaturation.m_fY = 1.0f;
    vSaturation.m_fZ = 1.0f;
    m_fSaturation = 1.0f;
    m_bInGameMenuRequested = 0;
    m_nStyleSortMode = 0;
    m_szLastWorldMapDestination[0] = 0;
    m_nMainMenuSelection = -1;
    m_bPlayingMovie = FALSE;
    m_bJadeMasterSaveExists = FALSE;
    m_bJadeMasterMode = FALSE;
    m_fDepthOfFieldDistance = 30.0f;
    gUsingDVD = TRUE;
}

// Dead code: not in the PC executable
void CAppBase::SetupSpecialBuilds()
{
    gUsingDVD = TRUE;
}

// PC 0x00408F90
void CAppBase::SetLastWorldMapDestination(CExoString sDestination)
{
    strcpy(m_szLastWorldMapDestination, sDestination.CStr());
}

// PC 0x00409000
const char* CAppBase::GetLastWorldMapDestination()
{
    return m_szLastWorldMapDestination;
}

// Dead code: not in the PC executable
void CAppBase::GiveLastWorldMapDestination(CExoString* psDestination)
{
    *psDestination = m_szLastWorldMapDestination;
}

// PC 0x00409010
void CAppBase::LoadResources()
{
    g_pExoResMan->AddFixedKeyTableFile("HD0:CHITIN");
    g_pExoResMan->AddResourceImageFile("HD0:Data\\global-a", FALSE, FALSE, TRUE);
}

// PC 0x0040AC40
void CAppBase::StartServices()
{
    CExoString sLanguage;
    CExoString sPath;
    CExoHash::Initialize();
    CIniParser cAliasFile;
    CIniParser cDebugFile;
    char szFileName[MAX_PATH];
    sprintf(szFileName, "%sdebug.ini", g_sLaunchDir);
    cDebugFile.LoadFile(szFileName);
    m_pTlkTable = new CWarTlkTable(cDebugFile);
    g_pExoBase = new CExoBase(m_pTlkTable);
    g_pExoBase->LoadAliases(cAliasFile);

    // The folders of the language stand beside the ones of the game
    sLanguage = "English";
    sPath.Format("%s%s", g_sLaunchDir, sLanguage.CStr());
    g_pExoBase->GetExoAliasList()->Add("LOCALIZEDROOT", sPath);
    sPath.Format("%s%s\\Fonts", g_sLaunchDir, sLanguage.CStr());
    g_pExoBase->GetExoAliasList()->Add("LOCALIZEDFONTS", sPath);
    sPath.Format("%s%s\\Movies", g_sLaunchDir, sLanguage.CStr());
    g_pExoBase->GetExoAliasList()->Add("LOCALIZEDMOVIES", sPath);
    sPath.Format("%s%s\\Override", g_sLaunchDir, sLanguage.CStr());
    g_pExoBase->GetExoAliasList()->Add("LOCALIZEDOVERRIDE", sPath);
    g_pExoBase->GetExoDebug()->WriteToLogFile("Jade", 1);

    g_pExoResMan = new CExoResMan;
    g_pAuroraInterface = new CAuroraInterface;
    g_pExoResMan->AddResourceDirectory("OVERRIDE:");
    g_pExoResMan->AddResourceDirectory("LOCALIZEDOVERRIDE:");
    g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\loadscreens", CExoResMan::PRIORITY_MODULE);
    CExoString sImageFile("HD0:Data\\globalunload-a");
    g_pExoResMan->AddResourceImageFile(sImageFile, FALSE, FALSE, TRUE);
    sImageFile = "HD0:Data\\miniglobal-a";
    g_pExoResMan->AddResourceImageFile(sImageFile, FALSE, FALSE, TRUE);
    if (g_pExoResMan->GetResourceImageFileState(sImageFile) != RESOURCE_IMAGE_FILE_LOADED)
        LoadResources();
    if (!g_pExoBase->GetTlkTable()->OpenFile("LOCALIZEDROOT:dialog"))
        g_pExoBase->GetTlkTable()->OpenFile("HD0:dialog");

    g_pRules = new CRules;
    CFloatyManager().PurgeAllMemory(false);
    m_pVirtualMachine = new CVirtualMachine;
    m_pVirtualMachineCommands = new CVirtualMachineCommands;
    m_pVirtualMachine->SetCommandImplementer(m_pVirtualMachineCommands);
    m_pGuiManager = new CManagerWarriors;
    m_pAIMaster = new CAIMaster;
    m_pGameTimer = new CWorldTimer;
    m_pWorldTimer = new CWorldTimer;
    m_pPauseTimer = new CWorldTimer;
    m_pGameOptions = new CGameOptions;
    m_pCampaign = new CCampaign;
    m_pCombat = new CCombat;
    m_pAttractMode = new CAttractMode;
    m_pControllerRumble = new CControllerRumble;
    m_pMoviePlayer = new CExoMoviePlayer;
    m_pCombatLog = new CCombatLog();
    m_pAnimationSystem = new CAnimationSystem;
    m_pGemRepository = new CGemRepository;
    m_cDyingEffects.Load();
    CCrustEffect::InitializeColumnIndexLUTs();

    // The code of a preorder is not read on the PC
    if (!Kiosk && !CoverMount)
    {
        unsigned char* pData = NULL;
        Preorder = IsPreorder("Preorder.txt");
        delete[] pData;
    }
}

// Dead code: not in the PC executable
void CAppBase::Clean()
{
    if (m_pAIMaster)
        m_pAIMaster->NoSeriously_ClearALLEvents();
    CAmpEffect::ClearAll();
    CHintSystem().Clean();
    m_cInterpManager.Clean();
    m_cDyingEffects.Unload();
    APP_DELETE(m_pGemRepository);
    APP_DELETE(m_pAnimationSystem);
    APP_DELETE(m_pCombatInput);
    APP_DELETE(m_pGameInput);
    APP_DELETE(m_pRebootInfo);
    CFloatyManager().PurgeAllMemory(true);
    APP_DELETE(m_pCombatLog);
    APP_DELETE(m_pControllerRumble);
    APP_DELETE(m_pGameOptions);
    APP_DELETE(m_pMoviePlayer);
    APP_DELETE(m_pAttractMode);
    APP_DELETE(m_pGuiManager);
    APP_DELETE(m_pPauseTimer);
    APP_DELETE(m_pWorldTimer);
    APP_DELETE(m_pGameTimer);
    APP_DELETE(m_pAIMaster);
    APP_DELETE(m_pVirtualMachine);
    APP_DELETE(m_pVirtualMachineCommands);
    APP_DELETE(g_pRules);
    APP_DELETE(m_pCombat);
    APP_DELETE(m_pCampaign);
    CTutorial::Clean();
    CEffectLodManager::Clean();

    APP_DELETE(g_pAuroraInterface);
    if (g_pMaterialLibrary)
    {
        g_pMaterialLibrary->Clear();
        APP_DELETE(g_pMaterialLibrary);
    }
    g_DeleteBasicTextures = 1;
    AurDumpAllDelayFreedTextures();
    AurTextureFreeAll();
    g_DeleteBasicTextures = 0;
    if (g_rgbFaceMaterialsTable)
    {
        delete[] g_rgbFaceMaterialsTable;
        g_rgbFaceMaterialsTable = NULL;
    }

    g_pExoResMan->RemoveResourceImageFile("HD0:Data\\global-a");
    g_pExoResMan->RemoveResourceImageFile("HD0:Data\\miniglobal-a");
    g_pExoResMan->RemoveResourceImageFile("HD0:Data\\globalunload-a");
    g_pExoResMan->RemoveEncapsulatedResourceFile("HD0:Data\\loadscreens");
    g_pExoResMan->RemoveFixedKeyTableFile("HD0:CHITIN");
    g_pExoResMan->RemoveResourceDirectory("OVERRIDE:");
    APP_DELETE(m_pTlkTable);
    g_pExoResMan->DumpAll();
}

// Dead code: not in the PC executable
BOOL CAppBase::ReadContentFile(const CExoString& sFileName, unsigned char** ppData, unsigned long& nSize)
{
    return FALSE;
}

// PC 0x0040CA50
void CAppBase::Update(BOOL bDrawScene)
{
    if (m_pAIMaster)
        m_pAIMaster->UpdateState();
    HandleInputPanic();
    ProcessInput();
    if (m_fHideLoadTime >= 0.0f)
    {
        m_fHideLoadTime -= m_fFrameTime;
        if (m_fHideLoadTime < 0.0f)
            HideLoad(-1.0f, TRUE, TRUE);
    }

    CCampaign* pCampaign = GetCampaign();
    CPlayerCreature* pPlayer = pCampaign ? pCampaign->GetPlayerCreature() : NULL;
    if (pPlayer)
    {
        if (pPlayer->GetPlayerControl())
            pPlayer->GetPlayerControl()->Control(m_fFrameTime);
        if (pPlayer->GetPlayerControl())
        {
            if (pCampaign->GetHexGridSize() > 0 && pCampaign->GetActiveArea()->ShouldCutsceneUpdateRooms())
            {
                if (pCampaign->GetActiveArea()->m_nRoom >= 0)
                {
                    CAurScene* pScene = pCampaign->GetActiveArea()->GetScene();
                    int nRoom = pCampaign->GetActiveArea()->m_nRoom;
                    pScene->SetCurrentRoom(nRoom);
                }
                else if (pPlayer->GetRoom() >= 0)
                {
                    pCampaign->GetActiveArea()->GetScene()->SetCurrentRoom(pPlayer->GetRoom());
                }
                else
                {
                    int nRoom = pCampaign->GetActiveArea()->GetRoomIndex(g_pAppBase->GetCampaign()->GetCamera()->GetPosition());
                    if (nRoom >= 0)
                    {
                        pCampaign->GetActiveArea()->m_nRoom = nRoom;
                        pCampaign->GetActiveArea()->GetScene()->SetCurrentRoom(nRoom);
                    }
                    else
                    {
                        pCampaign->GetActiveArea()->GetScene()->SetCurrentRoom((CAurRoom*)NULL);
                    }
                }
            }
            else if (g_pAppBase->GetCampaign()->GetHexGridSize() <= 0)
            {
                if (pPlayer->GetRoom() >= 0)
                {
                    pCampaign->GetActiveArea()->GetScene()->SetCurrentRoom(pPlayer->GetRoom());
                }
                else
                {
                    int nRoom = pCampaign->GetActiveArea()->GetRoomIndex(pPlayer->m_cPositional.GetPosition());
                    if (nRoom >= 0)
                    {
                        pPlayer->m_nRoom = nRoom;
                        pCampaign->GetActiveArea()->GetScene()->SetCurrentRoom(nRoom);
                    }
                    else
                    {
                        pCampaign->GetActiveArea()->GetScene()->SetCurrentRoom((CAurRoom*)NULL);
                    }
                }
            }
        }
    }

    //
    //
    if (g_pScene)
        g_pScene->AnimateCameras(m_fFrameTime);
    if (!IsPaused() && pCampaign)
        pCampaign->UpdateCamera();
    if (bDrawScene && g_bDrawThisFrame && pCampaign)
        GetCampaign()->GetCamera()->RenderSceneStage(1);
    if (pPlayer && pPlayer->m_bUseAreaTransitions && !pCampaign->m_pMiniGame)
    {
        pPlayer->DetermineRoom();
        if (pPlayer->m_nRoom >= 0)
            GetCampaign()->CalculateRoom();
    }
    if (GetRestoreCombatState() && pPlayer && pPlayer->m_nRoom >= 0 && !GetGuiManager()->IsFadeDone())
    {
        SetGamePaused(!g_pAppBase->GetGamePaused(), TRUE);
        m_bRestoreCombatState = FALSE;
    }

    if (pPlayer && !GetCampaign()->m_pMiniGame && GetCampaign()->GetActiveArea() && !m_bGamePaused && !m_bPauseRequested)
    {
        CObjectStorage* pStorage = GetCampaign();
        unsigned long nArea = GetCampaign()->GetActiveArea()->GetId().GetIndex();
        unsigned long nIndex = 0;
        for (CCreature* pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
        {
            if (pCreature->GetCombatState())
                pCreature->UpdateCombatPosition(m_fFrameTime);
        }
        if (pPlayer->m_bCombatAITargetted)
            pPlayer->UpdateCombatPosition(m_fFrameTime);
    }
    if (!IsPaused() && pCampaign)
        pCampaign->Update();
    if (pCampaign && !GetCampaign()->m_pMiniGame && GetCombatState())
        GetCombat()->Update();
    if (m_pAnimationSystem)
        m_pAnimationSystem->Update(m_fFrameTime);
    if (g_pScene)
        g_pScene->Animate(m_fFrameTime, false);
    CCrustEffect::UpdateCrustEffects(m_fFrameTime);
    CFloatyManager().Update();
    CHintSystem().Update(m_fFrameTime);
    if (GetControllerRumble())
        GetControllerRumble()->UpdateRumble(GetElapsed(), GetRealFrameTime());

    // A minigame leaves the script that goes on with the game
    if (m_cMiniGameStats.m_nScore != -1 && !m_bMiniGameScriptRun)
    {
        if (m_cMiniGameStats.m_sResumeScript[0])
        {
            CExoString sScript(m_cMiniGameStats.m_sResumeScript);
            EXOWARNING(GetVirtualMachine()->RunScript(&sScript, -1, FALSE), "CAppBase::Update(): Couldn't run script after returning from minigame mission");
        }
        m_bMiniGameScriptRun = TRUE;
    }

    if (focusmodefuzzyness > 0 && AurIsDepthOfFieldEnabled() && m_oidDepthOfFieldCenter != CObjectId::INVALID_OID)
    {
        CGameObject* pCenter = GetCampaign()->GetGameObject(m_oidDepthOfFieldCenter);
        if (pCenter && pCenter->GetPositional())
        {
            CAurCamera* pCamera = GetCampaign()->GetCamera();
            CGameObject_Positional* pPositional = pCenter->GetCGameObject_Positional();
            Vector vToCenter = pPositional->GetPosition() - pCamera->GetPosition();
            float fDistance = vToCenter * pCamera->GetLookDir();
            float fMinDistance = m_fDepthOfFieldWidth * 0.5f;
            if (fDistance < fMinDistance)
                fDistance = fMinDistance;
            AurSetDepthOfField(fDistance, m_fDepthOfFieldWidth);
        }
    }
    g_pExoResMan->RemoveRimsToBeRemoved();
}

// PC 0x0040B560
void CAppBase::ProcessInput()
{
    switch (m_nInputClass)
    {
        case INPUT_CLASS_MINIGAME:
        {
            const CActionTrigger** ppTriggers = m_cXbInput.GetMinigameInput();
            GetCampaign()->m_pMiniGame->HandleInputEvent(ppTriggers);
            break;
        }
        case INPUT_CLASS_GUI:
        {
            const CActionTrigger* pTrigger;
            if (m_cXbInput.m_anActiveGamepads[0] != -1)
                pTrigger = m_cXbInput.GetGUIInput(m_cXbInput.m_anActiveGamepads[0]);
            else
                pTrigger = m_cXbInput.GetGUIInput(-1);
            GetGuiManager()->HandleInputEvent(pTrigger);
            break;
        }
        case INPUT_CLASS_GAME:
        {
            CActionTrigger* pTrigger = m_cXbInput.GetCombatInput();
            GetCombat()->m_pCombatInput->HandleInputEvent(pTrigger);
            break;
        }
        case INPUT_CLASS_NONE:
        {
            CActionTrigger* pTrigger = m_cXbInput.GetPCInput();
            GetCampaign()->GetPlayerCreature()->HandleInputEvent(pTrigger);
            break;
        }
        case INPUT_CLASS_RESERVED6:
        {
            const CActionTrigger* pTrigger = m_cXbInput.GetPlaceableInput();
            if (CArtPlaceable::m_pInputPlaceable)
                HandlePlaceableInput(pTrigger);
            else
                CArtPlaceable::RelinquishInput();
            break;
        }
    }
}

// PC 0x0040D010
void CAppBase::SetEventDescriptions()
{
    m_cXbInput.m_cMovieInput.MapControl(CONTROL_START, MOVIEACTION_START, INPUT_MODE_BUTTON);
    m_cXbInput.m_cMovieInput.MapControl(CONTROL_A, MOVIEACTION_SKIP, INPUT_MODE_BUTTON);
    m_cXbInput.m_cMovieInput.MapControl(CONTROL_B, MOVIEACTION_SKIP, INPUT_MODE_BUTTON);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_THUMB_LY, MGACTION_MOVE_Y, INPUT_MODE_ANALOG);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_DPAD_UP, MGACTION_MOVE_Y, INPUT_MODE_ANALOG);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_DPAD_DOWN, MGACTION_MOVE_Y, INPUT_MODE_ANALOG);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_THUMB_LX, MGACTION_MOVE_X, INPUT_MODE_ANALOG);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_DPAD_LEFT, MGACTION_MOVE_X, INPUT_MODE_ANALOG);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_DPAD_RIGHT, MGACTION_MOVE_X, INPUT_MODE_ANALOG);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_A, MGACTION_FIRE_AIR, INPUT_MODE_STATE);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_X, MGACTION_FIRE_SPECIAL, INPUT_MODE_STATE);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_Y, MGACTION_BUTTON_Y, INPUT_MODE_STATE);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_BACK, MGACTION_PAUSE, INPUT_MODE_BUTTON);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_START, MGACTION_OPTIONS, INPUT_MODE_BUTTON);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_LEFT_TRIGGER, MGACTION_PREVIOUS_SPECIAL, INPUT_MODE_STATE);
    m_cXbInput.m_cMinigameInput.MapControl(CONTROL_RIGHT_TRIGGER, MGACTION_NEXT_SPECIAL, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_THUMB_LY, PCACTION_MOVE_Y, INPUT_MODE_ANALOG);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_DPAD_UP, COMBATACTION_STYLE_UP, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_DPAD_DOWN, COMBATACTION_STYLE_DOWN, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_THUMB_LX, PCACTION_MOVE_X, INPUT_MODE_ANALOG);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_DPAD_LEFT, PCACTION_STYLE_LEFT, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_DPAD_RIGHT, PCACTION_STYLE_RIGHT, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_DPAD_UP, PCACTION_STYLE_UP, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_DPAD_DOWN, PCACTION_STYLE_DOWN, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_DPAD_LEFT, COMBATACTION_STYLE_LEFT, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_DPAD_RIGHT, COMBATACTION_STYLE_RIGHT, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_THUMB_RY, PCACTION_LOOK_Y, INPUT_MODE_ANALOG);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_THUMB_RX, PCACTION_LOOK_X, INPUT_MODE_ANALOG);
    m_cXbInput.m_cPCInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_EXPLORE_EXPLORE), PCACTION_EXPLORE, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_EXPLORE_STAND_STILL), PCACTION_STAND_STILL, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_EXPLORE_PAUSE), PCACTION_PAUSE, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_EXPLORE_FOCUS), PCACTION_FOCUS, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_START, PCACTION_MENU, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_EXPLORE_CHI_HEAL), PCACTION_CHI_HEAL, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_RIGHT_THUMB, PCACTION_FREE_LOOK, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_QUICK_1, PCACTION_QUICK_1, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_QUICK_4, PCACTION_AMULET, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_11, PCACTION_HENCHMEN, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_12, PCACTION_JOURNAL, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_13, PCACTION_MINI_MAP, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_14, PCACTION_QUICK_LOAD, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_15, PCACTION_QUICK_SAVE, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_1, PCACTION_FIGHT_STYLE_1, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_2, PCACTION_FIGHT_STYLE_2, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_3, PCACTION_FIGHT_STYLE_3, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_4, PCACTION_FIGHT_STYLE_4, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_5, PCACTION_FIGHT_STYLE_5, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_6, PCACTION_FIGHT_STYLE_6, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_7, PCACTION_FIGHT_STYLE_7, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_8, PCACTION_FIGHT_STYLE_8, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_9, PCACTION_FIGHT_STYLE_9, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_KEY_10, PCACTION_FIGHT_STYLE_10, INPUT_MODE_STATE);
    m_cXbInput.m_cPCInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_EXPLORE_TARGET_LEFT), PCACTION_TARGET_LEFT, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_EXPLORE_TARGET_RIGHT), PCACTION_TARGET_RIGHT, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPCInput.MapControl(CONTROL_BACK, PCACTION_RESET_CAMERA, INPUT_MODE_BUTTON);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_THUMB_LY, COMBATACTION_MOVE_Y, INPUT_MODE_ANALOG);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_THUMB_LX, COMBATACTION_MOVE_X, INPUT_MODE_ANALOG);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_ATTACK), COMBATACTION_ATTACK, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_BLOCK), COMBATACTION_BLOCK, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_STRONG_ATTACK), COMBATACTION_STRONG_ATTACK, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_FOCUS), COMBATACTION_FOCUS, INPUT_MODE_BUTTON);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_START, COMBATACTION_MENU, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_CHI_HEAL), COMBATACTION_CHI_HEAL, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_CHI_STRIKE), COMBATACTION_CHI_STRIKE, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_TARGET_RIGHT), COMBATACTION_TARGET_RIGHT, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(m_pGameOptions->GetInputIDForAction(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_COMBAT_TARGET_LEFT), COMBATACTION_TARGET_LEFT, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_THUMB_RY, COMBATACTION_LOOK_Y, INPUT_MODE_ANALOG);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_THUMB_RX, COMBATACTION_LOOK_X, INPUT_MODE_ANALOG);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_BACK, COMBATACTION_PAUSE, INPUT_MODE_BUTTON);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_14, COMBATACTION_QUICK_LOAD, INPUT_MODE_BUTTON);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_1, COMBATACTION_FIGHT_STYLE_1, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_2, COMBATACTION_FIGHT_STYLE_2, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_3, COMBATACTION_FIGHT_STYLE_3, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_4, COMBATACTION_FIGHT_STYLE_4, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_5, COMBATACTION_FIGHT_STYLE_5, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_6, COMBATACTION_FIGHT_STYLE_6, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_7, COMBATACTION_FIGHT_STYLE_7, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_8, COMBATACTION_FIGHT_STYLE_8, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_9, COMBATACTION_FIGHT_STYLE_9, INPUT_MODE_STATE);
    m_cXbInput.m_cCombatInput.MapControl(CONTROL_KEY_10, COMBATACTION_FIGHT_STYLE_10, INPUT_MODE_STATE);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_THUMB_LY, GUIACTION_LSTICK_Y, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_THUMB_LX, GUIACTION_LSTICK_X, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_THUMB_RY, GUIACTION_RSTICK_Y, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_THUMB_RX, GUIACTION_RSTICK_X, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_A, GUIACTION_SELECT, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_B, GUIACTION_BACK, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_X, GUIACTION_X, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_Y, GUIACTION_Y, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_START, GUIACTION_START, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_BACK, GUIACTION_CANCEL, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_LEFT_TRIGGER, GUIACTION_LTRIGGER, INPUT_MODE_STATE);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_RIGHT_TRIGGER, GUIACTION_RTRIGGER, INPUT_MODE_STATE);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_WHITE, GUIACTION_WHITE, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_BLACK, GUIACTION_BLACK, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_MOUSE_LEFT, GUIACTION_MOUSE_LEFT, INPUT_MODE_STATE);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_MOUSE_MIDDLE, GUIACTION_MOUSE_MIDDLE, INPUT_MODE_STATE);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_MOUSE_RIGHT, GUIACTION_MOUSE_RIGHT, INPUT_MODE_STATE);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_WHEEL_UP, GUIACTION_WHEEL_UP, INPUT_MODE_BUTTON);
    m_cXbInput.m_cGUIInput.MapControl(CONTROL_WHEEL_DOWN, GUIACTION_WHEEL_DOWN, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPlaceableInput.MapControl(CONTROL_THUMB_LY, PLACEABLEACTION_MOVE_Y, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cPlaceableInput.MapControl(CONTROL_THUMB_LX, PLACEABLEACTION_MOVE_X, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cPlaceableInput.MapControl(CONTROL_THUMB_RY, PLACEABLEACTION_LOOK_Y, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cPlaceableInput.MapControl(CONTROL_THUMB_RX, PLACEABLEACTION_LOOK_X, INPUT_MODE_TRANSITION);
    m_cXbInput.m_cPlaceableInput.MapControl(CONTROL_B, PLACEABLEACTION_EXIT, INPUT_MODE_BUTTON);
    m_cXbInput.m_cPlaceableInput.MapControl(CONTROL_BACK, PLACEABLEACTION_PAUSE, INPUT_MODE_BUTTON);
}

// PC 0x004090D0
void CAppBase::AttachPlayerCreatureToArea(CAurCamera* pCamera)
{
    CPlayerCreature* pPlayer = GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        if (pPlayer->GetPlayerControl() == NULL)
            pPlayer->SetPlayerControl(new CPlayerControlCamRelative(pPlayer->GetId(), pCamera));
        pPlayer->GetPlayerControl()->SetEnabled(TRUE);
        if (m_pGameInput == NULL)
            m_pGameInput = new CInputTypeManager(INPUT_TYPE_PC);
    }
}

// PC 0x004091B0
unsigned short CAppBase::GetCombatState()
{
    if (m_pCombat)
        return m_pCombat->GetCombatState();
    return 0;
}

void CAppBase::GrassInit()
{
}

// Dead code: not in the PC executable
char* SwitchArea(char* sArguments)
{
    char szArea[32];
    char szWaypoint[32];
    CExoString sArea;
    CExoString sWaypoint;
    CExoString sScript("j00_a_setcheat");
    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, CObjectId::INVALID_ID, TRUE);
    memset(szArea, 0, sizeof(szArea));
    memset(szWaypoint, 0, sizeof(szWaypoint));
    sscanf(sArguments, "%32s %32s", szArea, szWaypoint);
    sArea = szArea;
    sWaypoint = szWaypoint;
    if (sArea.IsEmpty())
    {
        return "Usage: SwitchArea <AreaTag> <WaypointTag>";
    }
    if (sWaypoint.IsEmpty())
    {
        sWaypoint = "worldmap";
    }
    g_pAppBase->GetCampaign()->SetPendingNewArea(sArea.LowerCase(), sWaypoint.LowerCase());
    return "ok";
}

// Dead code: not in the PC executable
char* SwitchToMinigame(char* sArguments)
{
    int nIndex = 0;
    if (sscanf(sArguments, "%d", &nIndex) != 1)
    {
        return "Usage: SwitchToMinigame <Index>";
    }
    return "Ernesto, 9/July/2004: This command is no longer supported.";
}

// Dead code: not in the PC executable
char* SetDefaultGameOptions(char* sArguments)
{
    g_pAppBase->GetGameOptions()->SetDefaults();
    g_pAppBase->GetGameOptions()->SaveToDisk();
    g_pAppBase->SetEventDescriptions();
    return "Defaults Set";
}

// Dead code: not in the PC executable
void CAppBase::DeactivatePlayerCombatSystems()
{
    CCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        if (m_pCombatInput)
        {
            delete m_pCombatInput;
            m_pCombatInput = NULL;
        }
        g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
        pPlayer->EndCombatMode(FALSE);
        GetCampaign()->GetPlayerCreature()->RestoreDefRoomCameraBehavior();
        g_pAppBase->DeactivateCombatGUI();
        g_pExoSound->StopCombatMusic(TRUE);
        g_pExoSound->ResumeAmbient_Combat();
        SetPlaceablesNonTransparent();
    }
}

// PC 0x0040B640
void CAppBase::SetPlaceablesNonTransparent()
{
    unsigned long nIterator;
    CCampaign* pCampaign = GetCampaign();
    unsigned long nArea = pCampaign->GetActiveArea()->GetId().GetIndex();
    for (CArtPlaceable* pPlaceable = (CArtPlaceable*)pCampaign->GetFirst(nArea, OBJECT_TYPE_PLACEABLE, nIterator); pPlaceable;
         pPlaceable = (CArtPlaceable*)pCampaign->GetNext(nArea, OBJECT_TYPE_PLACEABLE, nIterator))
    {
        if (pPlaceable->m_bBlocksLine)
        {
            if (pPlaceable->GetAnimBase() && pPlaceable->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
                pPlaceable->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(1.0f);
            pPlaceable->m_bBlocksLine = FALSE;
        }
    }
}

void CAppBase::DeactivateCombatMode(CObjectId oidCreature)
{
}

// PC 0x004091D0
void CAppBase::DeactivatePlayerCombatAreas()
{
    if (m_pCombat)
        m_pCombat->DeactivatePlayerCombatAreas(FALSE);
}

// PC 0x004091F0
void CAppBase::ActivateCombatGUI()
{
    GetGuiManager()->ShowAllInGameGUIs(FALSE, HIDE_GUI_COMBAT);
}

// PC 0x0040B710
BOOL CAppBase::AttractModePossible()
{
    return !m_bAttractMode && m_bInMainMenu && !(GetGuiManager()->GetPanel(PANEL_CHARACTER_SELECT) && GetGuiManager()->GetPanel(PANEL_CHARACTER_SELECT)->GetVisible()) &&
           !(GetGuiManager()->GetPanel(PANEL_CHARACTER_MODEL_SELECT) && GetGuiManager()->GetPanel(PANEL_CHARACTER_MODEL_SELECT)->GetVisible()) &&
           !(GetGuiManager()->GetPanel(PANEL_CHAR_SUMMARY) && GetGuiManager()->GetPanel(PANEL_CHAR_SUMMARY)->GetVisible()) &&
           !GetGuiManager()->GetPanel(PANEL_MG_SPECIAL_SELECT) && !GetGuiManager()->GetPanel(PANEL_MINIGAME) && GetGuiManager()->GetPanel(PANEL_MENU) &&
           GetGuiManager()->GetPanel(PANEL_MENU)->GetVisible() && !m_bGamePaused && GetCampaign()->m_pMiniGame == NULL && !IsPlayerInCombatState() &&
           GetCampaign()->GetActiveArea() == NULL;
}

// PC 0x00409200
void CAppBase::DeactivateCombatGUI()
{
    if (GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP) == NULL)
    {
        GetGuiManager()->NewPanel(PANEL_AREA_MINI_MAP, 0);
        ((CPanelAreaMiniMap*)GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))->SetMapMode((CPanelAreaMiniMap::eMapMode)GetGameOptions()->m_nMiniMapMode);
    }
    else
    {
        GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP)->SetVisible(TRUE);
    }
    if (GetGuiManager()->GetCurrentSelectedObject() == NULL)
        GetGuiManager()->NewCurrentSelectedObject();
    if (GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN) == NULL)
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CURRENT_SELECTED_HENCHMAN, 0);
    GetGuiManager()->ShowAllInGameGUIs(TRUE, HIDE_GUI_COMBAT);
}

// PC 0x004092A0
BOOL CAppBase::IsPlayerInCombatState()
{
    BOOL bInCombatState = FALSE;
    if (m_pCampaign && m_pCampaign->GetPlayerCreature())
        bInCombatState = m_pCampaign->GetPlayerCreature()->GetCombatState();
    return bInCombatState;
}

// PC 0x004092E0
void CAppBase::ActivateAttractMode()
{
    m_bAttractMode = TRUE;
    if (!m_pAttractMode->BeginAttractMode())
    {
        m_bAttractMode = FALSE;
    }
}

// PC 0x0040B840
void CAppBase::DeactivateAttractMode()
{
    m_bAttractMode = FALSE;
    m_pMoviePlayer->RemoveInputClass();
    ResetIdleTime();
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0040B870
void CAppBase::ActivateFocusMode(CObjectId oidCreature)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    EXOASSERT(pCampaign);
    if (m_oidFocusCreature == CObjectId::INVALID_ID)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetGameObject(oidCreature)->AsCCreature();
        if (pCreature && !pCreature->m_cDurationStatusList.GetStatus(STATUS_NO_FOCUS))
        {
            if (pCreature->m_cFocus.GetStatCur() <= 0.0)
            {
                // Without focus the creature only shows that it has none
                if (!CCrustEffect::IsEffectActive(pCreature->GetId(), CRUST_EFFECT_NO_FOCUS, FALSE))
                {
                    CCrustEffect::Create(CRUST_EFFECT_NO_FOCUS, pCreature->GetId(), (EffectLodability)0, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                    CFloatyManager().CreateFloatyTextFireAndForget(pCreature, FLOATY_TYPE_FOCUS, TLK_STRREF_NO_FOCUS);
                }
            }
            else
            {
                // Everybody but the creature in focus slows down; the player
                // gives his factor to the whole scene
                float fTimeFactor = pCreature->m_cFocus.m_fTimeFactor;
                m_oidFocusCreature = oidCreature;
                CCreature* pFocusCreature = NULL;
                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                if (pPlayer->GetId() == m_oidFocusCreature)
                {
                    pFocusCreature = pPlayer;
                    pPlayer->m_fFocusTimeFactor = fTimeFactor;
                }
                else
                {
                    pPlayer->m_fTimeFactor = fTimeFactor * pPlayer->m_fTimeFactor;
                    pPlayer->m_cAI.m_fTimeFactor = pPlayer->m_fTimeFactor;
                }

                int nNumCreatures = pCampaign->GetTotalCreatureCount();
                for (int i = 0; i < nNumCreatures; i++)
                {
                    CCreature* pOther = pCampaign->GetTotalCreature(i);
                    if (pOther->GetId() == m_oidFocusCreature)
                    {
                        pFocusCreature = pOther;
                    }
                    else
                    {
                        pOther->m_fTimeFactor = fTimeFactor * pOther->m_fTimeFactor;
                        pOther->m_cAI.m_fTimeFactor = pOther->m_fTimeFactor;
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
                EXOASSERT(pFocusCreature);
                float fAnimationSpeed = pFocusCreature->GetAnimBase()->GetModel(MODEL_BODY)->GetBaseAnimationSpeed();
                pCampaign->GetActiveArea()->GetScene()->MultiplySceneSpeed(fTimeFactor, SCENE_SPEED_FOCUS, true);
                pFocusCreature->GetAnimBase()->GetModel(MODEL_BODY)->SetBaseAnimationSpeed(fAnimationSpeed, true);
                if (pFocusCreature->GetAnimBase()->GetModel(MODEL_MOUNT))
                    pFocusCreature->GetAnimBase()->GetModel(MODEL_MOUNT)->SetBaseAnimationSpeed(fAnimationSpeed, true);
                g_pExoSound->ActivateSlowMode(1.0f, TRUE, TRUE);
                pFocusCreature->SoundSource_PlaySoundSet(FOCUS_MODE_SOUND);
                UpdateGlobalSaturationSetting();

                AurSetDepthOfFieldFuzzyness(focusmodefuzzyness);
                D3DRender::cm_bDepthOfFieldEnabled = true;
                if (pFocusCreature->GetMainCombatTarget() == CObjectId::INVALID_OID)
                    m_oidDepthOfFieldCenter = m_oidFocusCreature;
                else
                    m_oidDepthOfFieldCenter = pFocusCreature->GetMainCombatTarget();

                if (pPlayer == pFocusCreature)
                {
                    pPlayer->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_FOCUS);
                    if (m_pCampaign->GetChapter() <= 1)
                        m_pGuiManager->NewPanel(PANEL_FOCUS_MODE, 0);
                }
            }
        }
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
//
//
//
//
//
//
//
//
//

// PC 0x0040BBC0
void CAppBase::DeactivateFocusMode(BOOL bInstant, BOOL bForce)
{
    if (m_oidFocusCreature != CObjectId::INVALID_ID)
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        EXOASSERTMSG(pArea, "No active area when deactivating focus mode.");
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetGameObject(m_oidFocusCreature)->AsCCreature();
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        float fFocusTimeFactor = pCreature->m_cFocus.m_fTimeFactor;
        if (pCreature->AsCPlayerCreature())
        {
            fFocusTimeFactor = pPlayer->m_fFocusTimeFactor;
            pPlayer->m_fFocusTimeFactor = -1.0f;
        }
        if (bInstant)
            g_pExoSound->DeactivateSlowMode(TRUE, TRUE);

        float fAnimationSpeed = 1.0f;
        if (pCreature->GetAnimBase()->GetModel(MODEL_BODY))
            fAnimationSpeed = pCreature->GetAnimBase()->GetModel(MODEL_BODY)->GetBaseAnimationSpeed();
        float fTimeFactor = 1.0f / fFocusTimeFactor;
        pArea->GetScene()->MultiplySceneSpeed(fTimeFactor, SCENE_SPEED_FOCUS, true);
        if (pCreature->GetAnimBase()->GetModel(MODEL_BODY))
            pCreature->GetAnimBase()->GetModel(MODEL_BODY)->SetBaseAnimationSpeed(fAnimationSpeed, true);
        if (pCreature->GetAnimBase()->GetModel(MODEL_MOUNT))
            pCreature->GetAnimBase()->GetModel(MODEL_BODY)->SetBaseAnimationSpeed(fAnimationSpeed, true);

        float fCreatureTimeFactor = pCreature->m_fTimeFactor;
        pPlayer->m_fTimeFactor = fTimeFactor * pPlayer->m_fTimeFactor;
        pPlayer->m_cAI.m_fTimeFactor = pPlayer->m_fTimeFactor;
        int nNumCreatures = g_pAppBase->GetCampaign()->GetTotalCreatureCount();
        for (int i = 0; i < nNumCreatures; i++)
        {
            CCreature* pOther = m_pCampaign->GetTotalCreature(i);
            pOther->m_fTimeFactor = fTimeFactor * pOther->m_fTimeFactor;
            pOther->m_cAI.m_fTimeFactor = pOther->m_fTimeFactor;
        }
        pCreature->m_cAI.m_fTimeFactor = fCreatureTimeFactor;
        pCreature->m_fTimeFactor = fCreatureTimeFactor;

        m_oidFocusCreature = CObjectId::INVALID_ID;
        m_oidDepthOfFieldCenter = CObjectId::INVALID_OID;
        D3DRender::cm_bDepthOfFieldEnabled = false;
        if (pPlayer == pCreature)
        {
            pPlayer->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_DEFAULT);
            m_pGuiManager->DeletePanel(PANEL_FOCUS_MODE);
        }
        UpdateGlobalSaturationSetting();
    }
}

// PC 0x00409300
void CAppBase::UpdateGlobalSaturationSetting()
{
    CCampaign* pCampaign = m_pCampaign;
    if (m_bSepiaEffect)
    {
        AurEnableSaturation();
        AurSetSaturationParams(vSepiaColor, fSepiaDesaturation);
    }
    else if (m_oidFocusCreature != CObjectId::INVALID_ID)
    {
        AurEnableSaturation();
        AurSetSaturationParams(focusmodesatcolor1, focusmodesat1, focusmodesatcolor2, focusmodesat2);
    }
    else if (pCampaign && pCampaign->GetPlayerCreature() && pCampaign->GetPlayerCreature()->GetStatus(STATUS_FOCUS))
    {
        AurEnableSaturation();
        AurSetSaturationParams(focusmodesatcolor1, focusmodesat1, focusmodesatcolor2, focusmodesat2);
    }
    else if (pCampaign && pCampaign->m_pMiniGame && pCampaign->m_pMiniGame->IsSaturated())
    {
        Vector vColor(0.0f, 0.0f, 0.0f);
        float fSaturation;
        pCampaign->m_pMiniGame->GetSaturation(vColor, fSaturation);
        AurEnableSaturation();
        AurSetSaturationParams(vColor, fSaturation);
    }
    else if (m_fSaturation < 1.0f)
    {
        AurEnableSaturation();
        AurSetSaturationParams(m_vSaturation, m_fSaturation);
    }
    else
    {
        AurDisableSaturation();
    }
}

// PC 0x00409430
void CAppBase::SetGlobalSaturation(const Vector& vColor, float fSaturation)
{
    m_vSaturation = vColor;
    m_fSaturation = max(0.0f, fSaturation);
    g_pAppBase->UpdateGlobalSaturationSetting();
}

// PC 0x00409490
void CAppBase::GetGlobalSaturation(Vector& vColor, float& fSaturation)
{
    vColor = m_vSaturation;
    fSaturation = m_fSaturation;
}

// Dead code: not in the PC executable
void CAppBase::ActivatePlayerCombatMode(CObjectId oidObject)
{
}

// PC 0x0040BE70
void CAppBase::SetGamePaused(BOOL bPaused, BOOL bCombatPause)
{
    if (m_bCombatPaused)
    {
        if (!bPaused)
        {
            if (m_pCampaign && m_pCampaign->GetPlayerCreature() && !m_pCampaign->GetPlayerCreature()->GetCombatState())
                SetCombatPaused(FALSE, FALSE);
            return;
        }
    }
    else if (!bPaused && m_pGuiManager->GetPanel(PANEL_CONTROL_DISPLAY))
    {
        return;
    }

    if (bPaused && !m_bGamePaused && m_pCampaign && m_pCampaign->GetActiveArea())
    {
        m_fEnvironmentSpeed = m_pCampaign->GetActiveArea()->GetScene()->GetEnvironmentSpeed();
        m_pCampaign->GetActiveArea()->GetScene()->DisableAnimations();
        m_pCampaign->GetActiveArea()->GetScene()->SetEnvironmentSpeed(0.0f);
    }

    if (m_bGamePaused != bPaused && m_pWorldTimer)
    {
        if (bPaused)
        {
            m_pWorldTimer->PauseWorldTimer();
            m_pWorldTimer->SetSnapshotTime(1.0f);
            m_pWorldTimer->SetSnapshotTime(1.0f);
            m_pGameTimer->PauseWorldTimer();
            m_pGameTimer->SetSnapshotTime(1.0f);
            m_pGameTimer->SetSnapshotTime(1.0f);
        }
        else
        {
            m_pWorldTimer->UnpauseWorldTimer();
            m_pWorldTimer->SetSnapshotTime(1.0f);
            m_pWorldTimer->SetSnapshotTime(1.0f);
            m_pGameTimer->UnpauseWorldTimer();
            m_pGameTimer->SetSnapshotTime(1.0f);
            m_pGameTimer->SetSnapshotTime(1.0f);
        }
    }

    m_bGamePaused = bPaused;
    if (bPaused)
    {
        if (bCombatPause)
        {
            if (!m_pGuiManager->GetPanel(PANEL_PAUSED))
                m_pGuiManager->NewPanel(PANEL_PAUSED, 0);
            if (m_pGuiManager->GetPanel(PANEL_PLAYER_STATUS))
                ((CPanelPlayerStatus*)m_pGuiManager->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_RESERVED5, 0.0f, 0, NULL, -1);
        }
    }
    else
    {
        if (m_pCampaign && m_pCampaign->GetActiveArea() && m_pCampaign->GetActiveArea()->GetScene())
        {
            m_pCampaign->GetActiveArea()->GetScene()->SetEnvironmentSpeed(m_fEnvironmentSpeed);
            m_pCampaign->GetActiveArea()->GetScene()->EnableAnimations();
            LtiDebug_CheckMemory();
        }
        if (m_pGuiManager->GetPanel(PANEL_PLAYER_STATUS))
            ((CPanelPlayerStatus*)m_pGuiManager->GetPanel(PANEL_PLAYER_STATUS))->RemoveStatus(PLAYER_STATUS_RESERVED5);
        if (bCombatPause && m_pGuiManager->GetPanel(PANEL_PAUSED))
            m_pGuiManager->DeletePanel(PANEL_PAUSED);
    }

    if (m_pGuiManager->IsGameSceneSaved() && g_pExoSound)
    {
        if (m_bGamePaused)
            g_pExoSound->Pause(FALSE);
        else
            g_pExoSound->Resume();
    }
    m_bPauseRequested = m_bGamePaused;
}

// Dead code: not in the PC executable
float CAppBase::GetObjectTimeFactor(CCreature* pCreature, CCreature* pTarget)
{
    if (pCreature == NULL || pTarget == NULL)
    {
        return 0.0f;
    }
    double fFocus = pCreature->GetFocusBase();
    double fTargetFocus = pTarget->GetFocusBase();
    double fFactor = (fTargetFocus + fFocus) / fFocus + 0.25;
    return max(0.0, min(0.5, fFactor));
}

// PC 0x004094C0
void CAppBase::SetCombatPaused(BOOL bPaused, BOOL bUnpause)
{
    m_bCombatPaused = bPaused;
    if (GetCampaign()->GetCamera()->GetBehavior(-1))
    {
        if (GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_COMBAT_CAMERA ||
            GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
        {
            if (bPaused)
            {
                ((CAurBehavior*)GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->GetCombatCamera())->m_pObject->SetForceAnimate(true);
                GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->m_pFirstPersonCamera->m_pObject->SetForceAnimate(true);
            }
            else
            {
                ((CAurBehavior*)GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->GetCombatCamera())->m_pObject->SetForceAnimate(false);
                GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->m_pFirstPersonCamera->m_pObject->SetForceAnimate(false);
            }
        }
    }
    if (GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
    {
        if (m_bCombatPaused)
            ((CPanelPlayerStatus*)GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_RESERVED5, 0.0f, 0, NULL, -1);
        else
            ((CPanelPlayerStatus*)GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->RemoveStatus(PLAYER_STATUS_RESERVED5);
    }
    if (!bPaused)
        GetCombat()->m_pCombatInput->SoftReset();
    m_bPauseRequested = bPaused;
    m_bUnpauseRequested = bUnpause;
}

// PC 0x0040C140
void CAppBase::UpdateCombatPaused()
{
    if (RenderSystem::CheckDevice() && WindowActive && m_bCombatPaused)
    {
        CPlayerCreature* pPlayer = GetCampaign()->GetPlayerCreature();
        if (pPlayer->m_bCameraTransition && !pPlayer->GetCamTransitionManager()->GetOrbitCamera()->m_bActive)
        {
            pPlayer->GetCamTransitionManager()->EndTransition();
            pPlayer->m_bCameraTransition = 0;
        }

        CObjectStorage* pStorage = GetCampaign();
        unsigned long nArea = GetCampaign()->GetActiveArea()->GetId().GetIndex();
        unsigned long nIndex = 0;
        for (CCreature* pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
        {
            if (pCreature->GetCombatState() && pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(false);
                if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(false);
                if (pCreature->GetCGameObject_VisualEffects())
                    pCreature->GetCGameObject_VisualEffects()->UpdateVisualEffectsList();
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(true);
                if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(true);
            }
        }

        nIndex = 0;
        for (CGameObject* pPlaceable = pStorage->GetElementAt(nArea, OBJECT_TYPE_PLACEABLE, nIndex); pPlaceable; pPlaceable = pStorage->GetElementAt(nArea, OBJECT_TYPE_PLACEABLE, ++nIndex))
        {
            if (pPlaceable->GetCGameObject_VisualEffects())
                pPlaceable->GetCGameObject_VisualEffects()->UpdateVisualEffectsList();
        }

        CFloatyManager().Update();
        GetCombat()->CombatCameraUpdate();
    }
}

// PC 0x0040C3B0
void CAppBase::UpdateGamePaused()
{
    m_bRunning = 0;
    if (RenderSystem::CheckDevice())
    {
        CAurCamera* pCamera = GetCampaign()->GetCamera();
        HandleInputPanic();
        ProcessInput();
        while (g_guiDeleteList.num)
        {
            delete g_guiDeleteList[0];
            g_guiDeleteList.DelIndex(0);
        }
        UpdateCombatPaused();
        if (g_pExoSound)
            g_pExoSound->Update(pCamera, FALSE);
        if (m_pControllerRumble)
            m_pControllerRumble->UpdateRumble(0.0f, 0.0f);
        if (pCamera)
            pCamera->AnimateExternal(m_fFrameTime);

        if (m_fHideLoadTime >= 0.0f)
        {
            BOOL bLoading = FALSE;
            s_fHenchmenRimTime += m_fFrameTime;
            m_fHideLoadTime -= m_fFrameTime;
            if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetActiveArea() && s_fHenchmenRimTime > HENCHMEN_RIM_INTERVAL)
            {
                bLoading = g_pAppBase->GetCampaign()->GetActiveArea()->HandleHenchmenRims(m_nRimBaseCamp, m_nRimState, NULL);
                s_fHenchmenRimTime = 0.0f;
            }
            if (m_fHideLoadTime < 0.0f)
            {
                if (bLoading)
                    HideLoad(3.0f, m_bGamePaused, m_bHideLoadShown);
                else
                    HideLoad(-1.0f, TRUE, TRUE);
            }
        }
    }
}

// PC 0x00409600
void CAppBase::SetRebootInfo(CRebootInfo* pRebootInfo, BOOL bImmediate)
{
    if (m_pRebootInfo)
        delete m_pRebootInfo;
    m_pRebootInfo = pRebootInfo;
}

// PC 0x00409640
BOOL CAppBase::IsJadeMasterSave(const CExoString& sSaveName)
{
    return strnicmp(sSaveName.CStr(), MASTER_SAVE_PREFIX, MASTER_SAVE_PREFIX_LENGTH) == 0;
}

// PC 0x0040C5C0
void CAppBase::PreRebootCleanup()
{
    if (g_pExoSound)
    {
        g_pExoSound->SetMusicState(0, FALSE, TRUE);
        g_pExoSound->DeactivateUpdateThread();
    }
    SetGamePaused(FALSE, FALSE);
    m_bSepiaEffect = FALSE;
    m_fSaturation = 1.0f;
    g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
    AurEnableDepthOfField(false);
    AurDisableSaturation();
    AurDisableSpeedBlur();
    AurDisableScanNoise();
    AurSetSaturationParams(Vector(1.0f, 1.0f, 1.0f), 0.0f, Vector(1.0f, 1.0f, 1.0f), 0.0f);
    SOUNDAPI_StopAll();
    CAmpEffect::m_pInterpOff = NULL;
    if (m_pGameOptions && m_pRebootInfo && m_pRebootInfo->GetType() != REBOOT_TYPE_MINIGAME)
        m_pGameOptions->RestoreCombatDifficulty();
    if (m_pAIMaster)
        m_pAIMaster->NoSeriously_ClearALLEvents();
    if (m_pCampaign)
    {
        if (m_pCampaign->m_pMiniGame && !m_pCampaign->GetActiveArea())
        {
            if (m_pRebootInfo && m_pRebootInfo->GetType() != REBOOT_TYPE_MINIGAME)
            {
                m_pCampaign->DeactivateMiniGame();
            }
            else
            {
                CMiniGame* pMiniGame = m_pCampaign->m_pMiniGame;
                pMiniGame->m_bFromMenu = true;
                m_pCampaign->DeactivateMiniGame();
            }
        }
        else
        {
            m_pCampaign->DeactivateCurrentArea();
        }
    }
    APP_DELETE(m_pCombat);
    APP_DELETE(m_pCampaign);
    CAmpEffect::ClearAll();
    CHintSystem().Clean();
    m_cInterpManager.Clean();
    m_cDyingEffects.Unload();
    APP_DELETE(m_pGemRepository);
    APP_DELETE(m_pCombatInput);
    APP_DELETE(m_pGameInput);
    CFloatyManager().PurgeAllMemory(false);
    APP_DELETE(m_pCombatLog);
    APP_DELETE(m_pControllerRumble);
    APP_DELETE(m_pMoviePlayer);
    APP_DELETE(m_pAttractMode);
    APP_DELETE(m_pPauseTimer);
    APP_DELETE(m_pWorldTimer);
    APP_DELETE(m_pGameTimer);
    APP_DELETE(m_pAIMaster);
    APP_DELETE(m_pVirtualMachine);
    APP_DELETE(m_pVirtualMachineCommands);
    APP_DELETE(g_pRules);
    CTutorial::Clean();
    CEffectLodManager::Clean();
    GetGuiManager()->ClearPanelsTransition();
    GetGuiManager()->m_bGameSceneSaved = FALSE;
    m_bJadeMasterMode = FALSE;
}

// PC 0x00409670
void CAppBase::PostRebootInitialize()
{
    g_pRules = new CRules;
    m_pVirtualMachine = new CVirtualMachine;
    m_pVirtualMachineCommands = new CVirtualMachineCommands;
    m_pVirtualMachine->SetCommandImplementer(m_pVirtualMachineCommands);
    m_pAIMaster = new CAIMaster;
    m_pGameTimer = new CWorldTimer;
    m_pWorldTimer = new CWorldTimer;
    m_pPauseTimer = new CWorldTimer;
    m_pCampaign = new CCampaign;
    m_pCombat = new CCombat;
    m_pAttractMode = new CAttractMode;
    m_pControllerRumble = new CControllerRumble;
    m_pMoviePlayer = new CExoMoviePlayer;
    m_pCombatLog = new CCombatLog();
    m_pGemRepository = new CGemRepository;
    m_cDyingEffects.Load();
    m_bIsInPOPBattle2 = FALSE;
}

// PC 0x0040EAA0
void CAppBase::HandlePotentialReboot()
{
    if (m_pRebootInfo)
    {
        BOOL bPresent = !CPreventGameFromDrawing::m_nReferences;
        PreRebootCleanup();
        if (GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
            UpdateScreen(FALSE, bPresent);
        AurFinishGuiStringAsynchReads();
        AurFinishPostStringAsynchReads();
        if (m_pCampaign && m_pCampaign->GetActiveArea())
            m_pCampaign->GetActiveArea()->UnloadRooms();
        LtiDebug_CheckMemory();
        g_pExoSound->ActivateUpdateThread();
        if (m_pRebootInfo->GetType() == REBOOT_TYPE_AUTO_LOAD)
        {
            RenderSystem::Log("Leave Kiosk on Potential Reboot - Shutdown\n");
            g_ShuttingDown = true;
        }
        g_pAppBase->HandlePotentialRebootRecovery();
    }
}

// PC 0x00409940
int CAppBase::HandlePotentialRebootLoadScreen()
{
    if (m_pRebootInfo)
    {
        switch (m_pRebootInfo->GetType())
        {
            case REBOOT_TYPE_NEW_GAME:
            case REBOOT_TYPE_LOAD_GAME:
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) == NULL)
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(30);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(2);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(m_pRebootInfo->GetScreenIndex());
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(m_pRebootInfo->GetMovieIndex(), FALSE);
                UpdateScreen(FALSE, TRUE);
                break;
            case REBOOT_TYPE_END_GAME:
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) == NULL)
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(2);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(m_pRebootInfo->GetScreenIndex());
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(m_pRebootInfo->GetMovieIndex(), FALSE);
                UpdateScreen(FALSE, TRUE);
                break;
            case REBOOT_TYPE_MINIGAME:
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) == NULL)
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(9);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(m_pRebootInfo->GetScreenIndex());
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(m_pRebootInfo->GetMovieIndex(), FALSE);
                UpdateScreen(FALSE, TRUE);
                break;
        }
    }
    return 0;
}

// PC 0x0048AA20
int CAppBase::RequestCacheList(const CExoString& sList, int* pNumRequested)
{
    return 0;
}

// PC 0x00409B00
void CAppBase::CheckForRebootInfoFromXBox()
{
    int nAutoLoad = SettingsSerializer::GetSetting("Debug", "AutoLoad", 0, false, true);
    int nSave = 0;
    m_bJadeMasterSaveExists = FALSE;
    CExoString sDirectory("SAVE:");
    CExoString sFile;
    CExoString sSaveName;
    sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);
    sFile = sDirectory + "*";
    WIN32_FIND_DATA cFindData;
    HANDLE hFind = FindFirstFile(sFile.CStr(), &cFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            sFile = CExoString(cFindData.cFileName);
            if (strnicmp(sFile.CStr(), MASTER_SAVE_PREFIX, MASTER_SAVE_PREFIX_LENGTH) == 0)
            {
                m_bJadeMasterSaveExists = TRUE;
                if (nSave == nAutoLoad)
                    break;
            }
            if (nSave != nAutoLoad)
            {
                nSave = atoi(&cFindData.cFileName[SAVE_NUMBER_POSITION]);
                if (nSave == nAutoLoad)
                {
                    sSaveName = sFile;
                    if (m_bJadeMasterSaveExists)
                        break;
                }
            }
        } while (FindNextFile(hFind, &cFindData));
        FindClose(hFind);
    }

    if (nAutoLoad > 0 && nSave == nAutoLoad)
    {
        int nResult = CCampaign::CopyToInProgress(sSaveName, FALSE);
        if (nResult == 0)
        {
            CRebootInfoLoadGame* pLoadGame = new CRebootInfoLoadGame;
            pLoadGame->SetSaveName(sSaveName);
            pLoadGame->m_nBuildType = 0;
            pLoadGame->SetGamepad(0);
            pLoadGame->m_nLoadMovie = -1;
            pLoadGame->SetScreenIndex(1);
            pLoadGame->SetMovieIndex(-1);
            pLoadGame->m_nMessage = -1;
            SetRebootInfo(pLoadGame, FALSE);
        }
    }
}

// PC 0x00409DE0
void CAppBase::CheckForDemoRebootInfoFromXBox()
{
    g_nWhoLaunchedMe = DEMO_REBOOT_NONE;
}

// Dead code: not in the PC executable
void CAppBase::CreateRebootInfoFromLaunchData(KINGDOM_LAUNCH_DATA& cLaunchData)
{
    CRebootInfo* pRebootInfo = NULL;
    switch (cLaunchData.m_nType)
    {
        case LAUNCH_TYPE_END_GAME:
        {
            CRebootInfoEndGame* pEndGame = new CRebootInfoEndGame;
            pEndGame->m_nMessage = cLaunchData.m_nMessage;
            pEndGame->m_bFromMiniGame = cLaunchData.m_bFromMiniGame;
            pEndGame->SetMovieIndex(cLaunchData.m_nMovieIndex);
            pEndGame->SetScreenIndex(cLaunchData.m_nScreenIndex);
            pRebootInfo = pEndGame;
            break;
        }
        case LAUNCH_TYPE_RESTART:
        {
            pRebootInfo = new CRebootInfo(REBOOT_TYPE_RESTART);
            break;
        }
        case LAUNCH_TYPE_NEW_GAME:
        {
            CRebootInfoNewGame* pNewGame = new CRebootInfoNewGame;
            pNewGame->m_nAppearance = cLaunchData.m_nAppearance;
            pNewGame->m_nGender = cLaunchData.m_nGender;
            pNewGame->SetGamepad(cLaunchData.m_nGamepad);
            pNewGame->m_nBody = cLaunchData.m_nBody;
            pNewGame->m_nMind = cLaunchData.m_nMind;
            pNewGame->m_nSpirit = cLaunchData.m_nSpirit;
            pNewGame->m_nHealth = cLaunchData.m_nHealth;
            pNewGame->m_nFocus = cLaunchData.m_nFocus;
            pNewGame->m_nChi = cLaunchData.m_nChi;
            pNewGame->m_nStyle1 = cLaunchData.m_nStyle1;
            pNewGame->m_nStyle2 = cLaunchData.m_nStyle2;
            pNewGame->SetScreenIndex(cLaunchData.m_nScreenIndex);
            pNewGame->SetMovieIndex(cLaunchData.m_nMovieIndex);
            pNewGame->m_nLoadMovie = cLaunchData.m_nLoadMovie;
            pNewGame->m_sName = cLaunchData.m_sName;
            pNewGame->m_nBuildType = cLaunchData.m_nBuildType;
            pRebootInfo = pNewGame;
            break;
        }
        case LAUNCH_TYPE_LOAD_GAME:
        {
            CRebootInfoLoadGame* pLoadGame = new CRebootInfoLoadGame;
            pLoadGame->SetSaveName(cLaunchData.m_sSaveName);
            pLoadGame->m_nBuildType = cLaunchData.m_nBuildType;
            pLoadGame->SetGamepad(cLaunchData.m_nGamepad);
            pLoadGame->SetScreenIndex(cLaunchData.m_nScreenIndex);
            pLoadGame->SetMovieIndex(cLaunchData.m_nMovieIndex);
            pLoadGame->m_nLoadMovie = cLaunchData.m_nLoadMovie;
            pLoadGame->SetMiniGameStats(cLaunchData.m_cMiniGameStats);
            pRebootInfo = pLoadGame;
            break;
        }
        case LAUNCH_TYPE_MINIGAME:
        {
            CRebootInfoMiniGame* pMiniGame = new CRebootInfoMiniGame;
            pMiniGame->SetScreenIndex(cLaunchData.m_nScreenIndex);
            pMiniGame->m_nLoadMovie = cLaunchData.m_nLoadMovie;
            pMiniGame->SetMovieIndex(cLaunchData.m_nMovieIndex);
            pMiniGame->m_nMissionGroup = cLaunchData.m_nMissionGroup;
            pMiniGame->m_nActiveGamepad = cLaunchData.m_nActiveGamepad;
            pMiniGame->m_nSecondGamepad = cLaunchData.m_nSecondGamepad;
            pMiniGame->m_bTwoPlayers = cLaunchData.m_bTwoPlayers;
            pMiniGame->m_bFromMenu = cLaunchData.m_bFromMenu;
            pMiniGame->SetScratchPath(cLaunchData.m_sScratchPath);
            pMiniGame->m_anWeapons[0] = cLaunchData.m_anWeapons[0];
            pMiniGame->m_anWeapons[1] = cLaunchData.m_anWeapons[1];
            pMiniGame->m_anWeapons[2] = cLaunchData.m_anWeapons[2];
            pMiniGame->m_bReturnToGame = cLaunchData.m_bReturnToGame;
            pRebootInfo = pMiniGame;
            break;
        }
        case LAUNCH_TYPE_QUICK_START:
        {
            CRebootInfoQuickStart* pQuickStart = new CRebootInfoQuickStart;
            pQuickStart->m_nAppearance = cLaunchData.m_nAppearance;
            pQuickStart->m_nGender = cLaunchData.m_nGender;
            pQuickStart->SetGamepad(cLaunchData.m_nGamepad);
            pQuickStart->m_nBody = cLaunchData.m_nBody;
            pQuickStart->m_nMind = cLaunchData.m_nMind;
            pQuickStart->m_nSpirit = cLaunchData.m_nSpirit;
            pQuickStart->m_nHealth = cLaunchData.m_nHealth;
            pQuickStart->m_nFocus = cLaunchData.m_nFocus;
            pQuickStart->m_nChi = cLaunchData.m_nChi;
            pQuickStart->m_nStyle1 = cLaunchData.m_nStyle1;
            pQuickStart->m_nStyle2 = cLaunchData.m_nStyle2;
            pQuickStart->SetScreenIndex(cLaunchData.m_nScreenIndex);
            pQuickStart->SetMovieIndex(cLaunchData.m_nMovieIndex);
            pQuickStart->m_nLoadMovie = cLaunchData.m_nLoadMovie;
            pQuickStart->m_sName = cLaunchData.m_sName;
            pQuickStart->m_nE3 = cLaunchData.m_nE3;
            pQuickStart->SetDirectory(cLaunchData.m_sDirectory);
            pRebootInfo = pQuickStart;
            break;
        }
    }
    m_pRebootInfo = pRebootInfo;
}

// Dead code: not in the PC executable
char* GetPlayerModelName(char* sArguments)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        return pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetName();
    }
    return "";
}

// Dead code: not in the PC executable
void CAppBase::CreateFakeRebootInfo(BOOL bForce)
{
    if (bForce || m_pRebootInfo == NULL)
    {
        CRebootInfoNewGame* pNewGame = new CRebootInfoNewGame;
        pNewGame->m_nAppearance = 0;
        pNewGame->m_nGender = 1;
        pNewGame->SetGamepad(0);
        pNewGame->m_nBody = 100;
        pNewGame->m_nMind = 100;
        pNewGame->m_nSpirit = 100;
        pNewGame->m_nHealth = 100;
        pNewGame->m_nFocus = 100;
        pNewGame->m_nChi = 100;
        pNewGame->m_nStyle1 = 0;
        pNewGame->m_nStyle2 = 0;
        pNewGame->m_sName = CExoString("Zippy the Wonder Slug");
        if (m_pRebootInfo)
        {
            delete m_pRebootInfo;
        }
        m_pRebootInfo = pNewGame;
    }
}

// Dead code: not in the PC executable
void CAppBase::CreateFakeMinigameRebootInfo(BOOL bForce)
{
    if (bForce || m_pRebootInfo == NULL)
    {
        CRebootInfoMiniGame* pMiniGame = new CRebootInfoMiniGame;
        pMiniGame->m_nMissionGroup = 0;
        pMiniGame->m_nActiveGamepad = 0;
        pMiniGame->m_bFromMenu = true;
        if (m_pRebootInfo)
        {
            delete m_pRebootInfo;
        }
        m_pRebootInfo = pMiniGame;
    }
}

// PC 0x00409DF0
void CAppBase::HandlePlaceableInput(const CActionTrigger* pTrigger)
{
    if (pTrigger[PLACEABLEACTION_MOVE_X].m_nState == -1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("left", 1, FALSE);
    }
    else if (pTrigger[PLACEABLEACTION_MOVE_X].m_nState == 1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("right", 1, FALSE);
    }
    else if (pTrigger[PLACEABLEACTION_MOVE_Y].m_nState == -1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("down", 1, FALSE);
    }
    else if (pTrigger[PLACEABLEACTION_MOVE_Y].m_nState == 1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("up", 1, FALSE);
    }
    else if (pTrigger[PLACEABLEACTION_LOOK_Y].m_nState == -1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("closed", 1, FALSE);
    }
    else if (pTrigger[PLACEABLEACTION_LOOK_Y].m_nState == 1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("open", 1, FALSE);
    }
    else
    {
        if (pTrigger[PLACEABLEACTION_PAUSE].m_nState)
        {
            if (m_bGamePaused)
            {
                m_bPauseRequested = FALSE;
                m_bUnpauseRequested = TRUE;
            }
            else
            {
                m_bPauseRequested = TRUE;
                m_bUnpauseRequested = TRUE;
            }
        }
        if (pTrigger[PLACEABLEACTION_EXIT].m_nState)
            CArtPlaceable::RelinquishInput();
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0040D9B0
BOOL CAppBase::HandlePotentialRebootRecovery()
{
    if (!m_pRebootInfo)
        return FALSE;

    g_bLaunchedByJade = true;
    if (m_pRebootInfo->GetType() != REBOOT_TYPE_AUTO_LOAD)
    {
        PostRebootInitialize();
        m_pGuiManager->EndFade();
        g_pExoSound->PartialShutdown();
    }
    else
    {
        m_pGuiManager->DeletePanel(PANEL_LOADING_SCREEN);
    }

    BOOL bDeleteInfo = TRUE;
    switch (m_pRebootInfo->GetType())
    {
        case REBOOT_TYPE_END_GAME:
        {
            if (((CRebootInfoEndGame*)m_pRebootInfo)->m_bFromMiniGame)
            {
                m_pGuiManager->DeletePanel(PANEL_LOADING_SCREEN);
                m_pGuiManager->NewPanel(PANEL_MINIGAME, 0);
            }
            else
            {
                m_pGuiManager->DeletePanel(PANEL_LOADING_SCREEN);
                m_pGuiManager->NewPanel(PANEL_MENU, 0);
                g_pExoSound->SetNormalMusicState(0);
                CRebootInfo* pEndGame = m_pRebootInfo;
                if (pEndGame->m_nMessage > 0)
                {
                    m_pGuiManager->NewPanel(PANEL_CONFIRMATION, 0);
                    CPanelConfirmation* pConfirmation = m_pGuiManager->GetConfirmation();
                    pConfirmation->HideCancelButton(TRUE);
                    pConfirmation->SetTextLabel(pEndGame->m_nMessage);
                }
            }
            break;
        }
        case REBOOT_TYPE_RESTART:
        {
            m_pGuiManager->NewPanel(PANEL_MENU, 0);
            break;
        }
        case REBOOT_TYPE_NEW_GAME:
        case REBOOT_TYPE_LOAD_GAME:
        case REBOOT_TYPE_QUICK_START:
        {
            m_pGuiManager->DeletePanel(PANEL_MENU);
            CRebootInfoStartGame* pStartGame = (CRebootInfoStartGame*)m_pRebootInfo;
            EXOASSERT(pStartGame);
            m_pGameOptions->SaveToDisk();
            CCampaign* pCampaign = m_pCampaign;
            pCampaign->m_nLoadScreenIndex = pStartGame->GetScreenIndex();
            pCampaign->m_nAreaTransitionMovie = pStartGame->GetLoadMovie();
            switch (m_pRebootInfo->GetType())
            {
                case REBOOT_TYPE_NEW_GAME:
                {
//
//
//
//
//
                    CRebootInfoNewGame* pNewGame = (CRebootInfoNewGame*)m_pRebootInfo;
                    EXOASSERT(pNewGame);
                    if (!pCampaign->New())
                    {
                        CRebootInfoEndGame* pEndGame = new CRebootInfoEndGame;
                        pEndGame->m_nMessage = TLK_STRREF_NEW_GAME_FAILED;
                        SetRebootInfo(pEndGame, FALSE);
                        return FALSE;
                    }
                    CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
                    pPlayer->CCreature::m_nAppearance = pNewGame->GetAppearance();
                    pPlayer->SetAppearance(pNewGame->GetAppearance());
                    pPlayer->m_nGender = pNewGame->GetGender();
                    pPlayer->SetBody(pNewGame->GetBody());
                    pPlayer->SetMind(pNewGame->GetMind());
                    pPlayer->SetSpirit(pNewGame->GetSpirit());
                    pPlayer->SetHealthBase(pNewGame->GetHealth());
                    pPlayer->SetFocusBase(pNewGame->GetFocus());
                    pPlayer->SetChiBase(pNewGame->GetChi());
                    pPlayer->SetHealth((float)pNewGame->GetHealth(), FALSE);
                    pPlayer->SetFocus((float)pNewGame->GetFocus());
                    pPlayer->SetChi((float)pNewGame->GetChi(), FALSE);
                    pPlayer->m_lsFullName.SetString(pNewGame->GetName());
                    pPlayer->GetStyleList().SetSize(0);
                    pPlayer->GetStyleList().Add(new CStyleDescriptor);
                    pPlayer->GetStyleList().Add(new CStyleDescriptor);
                    pPlayer->m_lStyles[0]->Init(pNewGame->GetStyle1(), 1, 0, pPlayer->GetAppearanceType());
                    pPlayer->m_lStyles[1]->Init(pNewGame->GetStyle2(), 1, 0, pPlayer->GetAppearanceType());
                    pPlayer->m_cStyleMapping.Clear();
                    pPlayer->m_cStyleMapping.m_anStyle[0] = pNewGame->GetStyle1();
                    pPlayer->m_cStyleMapping.m_anStyle[1] = pNewGame->GetStyle2();
                    pPlayer->m_cStyleMapping.m_nCurrentSlot = 0;
                    CExoString sSoundSet;
                    g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(pPlayer->GetAppearanceType(), "DefaultSoundSet", &sSoundSet);
                    pPlayer->SetSoundSet(sSoundSet);
                    E3 = pNewGame->GetBuildType();
                    break;
                }
                case REBOOT_TYPE_LOAD_GAME:
                {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
                    CRebootInfoLoadGame* pLoadGame = (CRebootInfoLoadGame*)m_pRebootInfo;
                    EXOASSERT(pLoadGame);
                    E3 = pLoadGame->GetBuildType();
                    if (pLoadGame->m_bJadeMaster)
                    {
                        if (pCampaign->LoadJadeMaster(pLoadGame->GetSaveName()))
                        {
                            CRebootInfoEndGame* pEndGame = new CRebootInfoEndGame;
                            pEndGame->m_nMessage = TLK_STRREF_LOAD_GAME_FAILED;
                            SetRebootInfo(pEndGame, FALSE);
                            return FALSE;
                        }
                        if (!pCampaign->New())
                        {
                            CRebootInfoEndGame* pEndGame = new CRebootInfoEndGame;
                            pEndGame->m_nMessage = TLK_STRREF_NEW_GAME_FAILED;
                            SetRebootInfo(pEndGame, FALSE);
                            return FALSE;
                        }
                        m_bJadeMasterMode = TRUE;
                    }
                    else if (pCampaign->Load(pLoadGame->GetSaveName()))
                    {
                        CRebootInfoEndGame* pEndGame = new CRebootInfoEndGame;
                        pEndGame->m_nMessage = TLK_STRREF_LOAD_GAME_FAILED;
                        SetRebootInfo(pEndGame, FALSE);
                        return FALSE;
                    }
                    m_cMiniGameStats = pLoadGame->m_cResults;
                    break;
                }
                case REBOOT_TYPE_QUICK_START:
                {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
                    CRebootInfoQuickStart* pQuickStart = (CRebootInfoQuickStart*)m_pRebootInfo;
                    EXOASSERT(pQuickStart);
                    if (pCampaign->Load(pQuickStart->GetDirectory()))
                    {
                        CRebootInfoEndGame* pEndGame = new CRebootInfoEndGame;
                        pEndGame->m_nMessage = TLK_STRREF_LOAD_GAME_FAILED;
                        SetRebootInfo(pEndGame, FALSE);
                        return FALSE;
                    }
                    CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
                    pPlayer->CCreature::m_nAppearance = pQuickStart->GetAppearance();
                    pPlayer->m_nGender = pQuickStart->GetGender();
                    pPlayer->SetBody(pQuickStart->GetBody());
                    pPlayer->SetMind(pQuickStart->GetMind());
                    pPlayer->SetSpirit(pQuickStart->GetSpirit());
                    pPlayer->SetHealthBase(pQuickStart->GetHealth());
                    pPlayer->SetFocusBase(pQuickStart->GetFocus());
                    pPlayer->SetChiBase(pQuickStart->GetChi());
                    pPlayer->SetHealth((float)pQuickStart->GetHealth(), FALSE);
                    pPlayer->SetFocus((float)pQuickStart->GetFocus());
                    pPlayer->SetChi((float)pQuickStart->GetChi(), FALSE);
                    pPlayer->m_lsFullName.SetString(pQuickStart->GetName());
                    pPlayer->GetStyleList().SetSize(0);
                    pPlayer->GetStyleList().Add(new CStyleDescriptor);
                    pPlayer->GetStyleList().Add(new CStyleDescriptor);
                    pPlayer->m_lStyles[0]->Init(pQuickStart->GetStyle1(), 1, 0, pPlayer->GetAppearanceType());
                    pPlayer->m_lStyles[1]->Init(pQuickStart->GetStyle2(), 1, 0, pPlayer->GetAppearanceType());
                    pPlayer->m_cStyleMapping.Clear();
                    pPlayer->m_cStyleMapping.m_anStyle[0] = pQuickStart->GetStyle1();
                    pPlayer->m_cStyleMapping.m_anStyle[1] = pQuickStart->GetStyle2();
                    pPlayer->m_cStyleMapping.m_nCurrentSlot = 0;
                    CExoString sSoundSet;
                    g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(pPlayer->GetAppearanceType(), "DefaultSoundSet", &sSoundSet);
                    pPlayer->SetSoundSet(sSoundSet);
                    E3 = pQuickStart->m_nE3;
                    break;
                }
            }

            GetGuiManager()->m_bGameSceneSaved = TRUE;
            if (!m_pGameInput)
                m_pGameInput = new CInputTypeManager(INPUT_TYPE_PC);
            m_cXbInput.SetActiveGamepad(pStartGame->GetGamepad(), 0);
            CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
            CExoString sWaypoint;
            if (pPlayer->m_sMiniGameAreaTag != "")
            {
                int nArea = pCampaign->GetAreaNumberByTag(pPlayer->m_sMiniGameAreaTag);
                if (nArea != -1)
                    pPlayer->m_oidSelf.SetArea(nArea);
                pCampaign->m_bLoadedFromAreaTransition = TRUE;
                pCampaign->SetActiveArea(nArea, pPlayer->m_sMiniGameWaypoint, pStartGame->GetMovieIndex());
                pPlayer->SetMiniGameWaypoint("");
                pPlayer->SetMiniGameAreaTag("");
            }
            else
            {
                if (g_bAreaOverride && sWaypoint.IsEmpty())
                    sWaypoint = "start";
                pCampaign->SetActiveArea(pPlayer->GetId().GetArea(), sWaypoint.LowerCase(), pStartGame->GetMovieIndex());
            }
            g_pExoSound->SetMusicVolume(g_pAppBase->GetGameOptions()->GetMusicVolume() * 0.01f);
            break;
        }
        case REBOOT_TYPE_MINIGAME:
        {
            CRebootInfoMiniGame* pMiniGame = (CRebootInfoMiniGame*)m_pRebootInfo;
            if (GetXbInput())
                GetXbInput()->SetActiveGamepad(pMiniGame->m_nActiveGamepad, 0);
            if (m_pCampaign)
            {
                m_pCampaign->LaunchMiniGame(pMiniGame->m_nMissionGroup, pMiniGame->GetScreenIndex(), pMiniGame->GetMovieIndex(), pMiniGame->m_bTwoPlayers,
                                            pMiniGame->m_nSecondGamepad, pMiniGame->m_bFromMenu, pMiniGame->m_anWeapons, pMiniGame->m_bReturnToGame);
                if (m_pCampaign->m_pMiniGame)
                    m_pCampaign->m_pMiniGame->SetSaveName(pMiniGame->m_sScratchPath);
            }
            break;
        }
        case REBOOT_TYPE_AUTO_LOAD:
        {
            exit(0);
        }
        default:
        {
            bDeleteInfo = FALSE;
            break;
        }
    }

    if (g_pAppBase->m_pRebootInfo->GetType() != REBOOT_TYPE_AUTO_LOAD)
    {
        // The window keeps answering while the disc settles
        Sleep(REBOOT_WAIT_TIME);
        for (int i = 0; i < REBOOT_WAIT_LOOPS; i++)
        {
            MSG cMessage;
            while (PeekMessage(&cMessage, g_hWnd, 0, 0, PM_NOREMOVE))
            {
                if (GetMessage(&cMessage, g_hWnd, 0, 0))
                {
                    TranslateMessage(&cMessage);
                    DispatchMessage(&cMessage);
                }
            }
            Sleep(0);
        }
        if (m_pCampaign->m_pMiniGame)
        {
            CExoString("minigame");
            g_pExoSound->InitMusic(TRUE);
        }
        else if (g_pAppBase->m_pRebootInfo && g_pAppBase->m_pRebootInfo->GetType() == REBOOT_TYPE_END_GAME)
        {
            g_pExoSound->InitMusic(FALSE);
        }
        else
        {
            g_pExoSound->StartAudio();
        }
    }
    if (bDeleteInfo)
    {
        delete m_pRebootInfo;
        m_pRebootInfo = NULL;
    }
    return m_pRebootInfo == NULL;
}

// PC 0x00409EE0
void CAppBase::StopCombatInput(BOOL bStop)
{
    if (IsPlayerInCombatState())
    {
        if (bStop)
        {
            if (m_pCombatInput)
            {
                delete m_pCombatInput;
                m_pCombatInput = NULL;
            }
            m_pCombatInput = new CInputTypeManager(INPUT_TYPE_NONE);
        }
        else
        {
            if (m_pCombatInput)
            {
                delete m_pCombatInput;
                m_pCombatInput = NULL;
            }
            m_pCombatInput = new CInputTypeManager(INPUT_TYPE_COMBAT);
        }
    }
    m_bCombatInputEnabled = !bStop;
}

// PC 0x00409FF0
void CAppBase::EnableCombatInput(BOOL bEnable)
{
    if (!bEnable && m_pCombatInput)
    {
        delete m_pCombatInput;
        m_pCombatInput = NULL;
    } else if (bEnable && m_pCombatInput == NULL && IsPlayerInCombatState())
    {
        m_pCombatInput = new CInputTypeManager(INPUT_TYPE_COMBAT);
    }
    m_bCombatInputEnabled = bEnable;
}

// PC 0x0040A090
void CAppBase::HandleInputPanic()
{
    if (!m_cXbInput.UpdateGamepads())
    {
        CGuiPanel* pMenu = GetGuiManager()->GetPanel(PANEL_MENU);
        BOOL bPanic = FALSE;
        if (pMenu)
        {
            if (m_cXbInput.m_nNumGamepads < 1 && ((int*)pMenu)[1176] != 0)
            {
                bPanic = TRUE;
            }
        }
        else if (g_pAppBase->GetCampaign() && ((m_cXbInput.m_anActiveGamepads[0] == -1 && (g_pAppBase->GetCampaign()->GetPlayerCreature() || g_pAppBase->GetCampaign()->m_pMiniGame)) || m_cXbInput.m_nNumGamepads < 1))
        {
            bPanic = TRUE;
        }
        if (bPanic)
        {
            if (GetGuiManager()->GetPanel(PANEL_INPUT_PANIC) == NULL)
            {
                if (GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
                    ((CPanelInGameLoop*)GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))->m_fScrollTime = 0.0f;
                GetGuiManager()->NewPanel(PANEL_INPUT_PANIC, 0);
            }
        }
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0040A160
void CAppBase::DoMGEncounter(CExoString& sArea, CExoString& sWaypoint, int nGroup, CTrigger* pTrigger)
{
    int nMessage = -1;
    CExoString sImage;
    CExoString sTakeOff;
    C2DA* p2DA = new C2DA("mggroupdata", FALSE);
    if (p2DA && p2DA->Load2DArray())
    {
        if (!p2DA->GetINTEntry(nGroup, "Message", &nMessage) ||
            !p2DA->GetCExoStringEntry(nGroup, "Image", &sImage) ||
            !p2DA->GetCExoStringEntry(nGroup, "TakeOff", &sTakeOff))
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CAppBase::DoMGEncounter(): Could not read data from mggroupdata.2da");
        }
    }
    else
    {
//
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CAppBase::DoMGEncounter(): Could not open and load mggroupdata.2da");
    }
    delete p2DA;
//
//
//
    if (GetMoviePlayer()->StartMovie(sTakeOff) != -1)
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CAppBase::DoMGEncounter(): Couldn't play take off movie");

    GetGuiManager()->NewPanel(PANEL_STATIC, 0);
    CGuiPanel* pStatic = GetGuiManager()->GetPanel(PANEL_STATIC);
    pStatic->SetBackground(sImage);
    GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirmation = GetGuiManager()->GetConfirmation();
    pConfirmation->SetTextLabel(nMessage);
    pConfirmation->m_btnYes.m_cText.m_cParams.SetStrRef(TLK_STRREF_MINIGAME_YES);
    pConfirmation->m_btnNo.m_cText.m_cParams.SetStrRef(TLK_STRREF_MINIGAME_NO);
    pConfirmation->m_pTransitionTrigger = pTrigger;
    pConfirmation->SetMGData(nGroup, sArea, sWaypoint);
}

// PC 0x0040A480
void CAppBase::SetInputClass(int nInputClass)
{
    if (nInputClass == INPUT_CLASS_GAME)
        GetCombat()->m_pCombatInput->Reset();
    if (nInputClass != m_nInputClass)
    {
        CPlayerCreature* pPlayer = GetCampaign()->GetPlayerCreature();
        if ((m_nInputClass == INPUT_CLASS_GAME || m_nInputClass == INPUT_CLASS_NONE) && pPlayer)
            pPlayer->SetStatus(STATUS_COMBAT_INPUT, FALSE, -1, 2.0f);
        switch (nInputClass)
        {
            case INPUT_CLASS_GUI:
                OutputDebugStringA("GUI - Initial Input State Update.\n");
                m_cXbInput.GetGUIInput(-1);
                break;
            case INPUT_CLASS_RESERVED3:
                OutputDebugStringA("MOVIE - Initial Input State Update.\n");
                m_cXbInput.GetMovieInput();
                break;
            case INPUT_CLASS_NONE:
                OutputDebugStringA("PC - Initial Input State Update.\n");
                m_cXbInput.GetPCInput();
                break;
            case INPUT_CLASS_GAME:
                OutputDebugStringA("COMBAT - Initial Input State Update.\n");
                m_cXbInput.GetCombatInput();
                break;
            case INPUT_CLASS_MINIGAME:
                OutputDebugStringA("MINIGAME - Initial Input State Update.\n");
                m_cXbInput.GetMinigameInput();
                break;
        }
    }
    m_nInputClass = nInputClass;
}

// PC 0x0040A590
BOOL CAppBase::TestAndSetCutscene(const CExoString& sCutscene)
{
    char szKey[CUTSCENE_KEY_LENGTH];
    int nCount = SettingsSerializer::GetSetting("Cutscene", "Count", 0, false, true);
    int i = 0;
    while (i < nCount)
    {
        i++;
        sprintf(szKey, "Cutscene%i", i);
        const char* sSeen = SettingsSerializer::GetSetting("Cutscene", szKey, "", false, true);
        const char* sName = sCutscene.CStr();
        if (stricmp(sSeen, sName) == 0)
            return TRUE;
    }
    nCount++;
    sprintf(szKey, "Cutscene%i", nCount);
    SettingsSerializer::WriteSetting("Cutscene", "Count", nCount, false);
    SettingsSerializer::WriteSetting("Cutscene", szKey, sCutscene.CStr(), false);
    return FALSE;
}

char* AlexAlias(char* sArguments)
{
    float fRatio;
    if (sArguments)
    {
        fRatio = (float)atof(sArguments);
    }
    else
    {
        fRatio = 0.5f;
    }
    D3DRender::m_fAccumulationRatio = fRatio;
    D3DRender::EnableSpeedBlur();
    return "Blur.";
}

// PC 0x0040E6C0
void CAppBase::PlayBlockingMovie(const CExoString& sMovie, const CExoString& sCompleteScript)
{
    if (GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
    {
        CResRef cCompleteScript(sCompleteScript);
        CPanelLoadingScreen* pLoadingScreen = GetGuiManager()->GetLoadingScreen();
        pLoadingScreen->m_lCompleteScripts.Add(cCompleteScript);
        pLoadingScreen = GetGuiManager()->GetLoadingScreen();
        pLoadingScreen->SetMovieName(sMovie);
    }
    else
    {
        if (GetCampaign()->GetCamera())
            GetCampaign()->GetCamera()->FinishMultistageRender();
        if (g_bBeginScene)
        {
            D3DRender::EndScene(TRUE);
            g_bBeginScene = FALSE;
        }
        GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
        CResRef cCompleteScript(sCompleteScript);
        CPanelLoadingScreen* pLoadingScreen = GetGuiManager()->GetLoadingScreen();
        pLoadingScreen->m_lCompleteScripts.Add(cCompleteScript);
        pLoadingScreen = GetGuiManager()->GetLoadingScreen();
        pLoadingScreen->SetMovieName(sMovie);
        UpdateScreen(FALSE, TRUE);
        GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
        g_bDrawThisFrame = FALSE;
    }
}

// PC 0x0040A680
int CAppBase::ReadCRCFile(const CExoString& sFileName, unsigned char** ppData, unsigned long& nSize, unsigned long nFlags)
{
    *ppData = NULL;
    nSize = 0;
    FILE* pFile = fopen(sFileName.CStr(), "rb");
    if (pFile == NULL)
        return READ_CRC_FILE_NOT_FOUND;
    if (fseek(pFile, 0, SEEK_END) != 0)
    {
        fclose(pFile);
        return READ_CRC_FILE_FAILED;
    }
    nSize = ftell(pFile);
    *ppData = new unsigned char[nSize];
    if (fseek(pFile, 0, SEEK_SET) != 0 || fread(*ppData, nSize, 1, pFile) != 1)
    {
        delete[] *ppData;
        *ppData = NULL;
        nSize = 0;
        fclose(pFile);
        return READ_CRC_FILE_FAILED;
    }
    fclose(pFile);
    return READ_CRC_FILE_OK;
}

int CAppBase::WriteCRCFile(const CExoString& sFileName, unsigned char* pData, unsigned long nSize, unsigned long nFlags)
{
    FILE* pFile = fopen(sFileName.CStr(), "wb");
    if (pFile == NULL)
        return READ_CRC_FILE_NOT_FOUND;
    int nWritten = fwrite(pData, nSize, 1, pFile);
    fclose(pFile);
    if (nWritten != 1)
        return 5;
    return READ_CRC_FILE_OK;
}

// PC 0x0040A760
void CAppBase::HideLoad(float fTime, BOOL bFadeIn, BOOL bShowLoadScreen)
{
    CPanelHideLoad* pPanel = (CPanelHideLoad*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_HIDE_LOAD);
    if (fTime >= 0.0f)
    {
        if (pPanel == NULL)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_HIDE_LOAD, 0);
            pPanel = (CPanelHideLoad*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_HIDE_LOAD);
        }
        m_fHideLoadTime = fTime;
        m_bHideLoadShown = bShowLoadScreen;
        pPanel->Run(fTime, bShowLoadScreen);
    }
    else
    {
        m_fHideLoadTime = -1.0f;
    }
}

// PC 0x0040A7F0
void UpdateGameWorldTimerForChangeInGameTimer(unsigned __int64 nTimeChange, BOOL bUpdateSnapshot)
{
    float fTimeRate = 1.0f;
    if (g_pAppBase->m_oidFocusCreature != CObjectId::INVALID_ID)
        fTimeRate = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetFocusCreature())->AsCCreature()->m_cFocus.m_fTimeFactor;
    unsigned __int64 nWorldTimeChange = nTimeChange;
    if (fTimeRate != 1.0f)
        nWorldTimeChange = nWorldTimeChange * (unsigned __int64)(fTimeRate * WORLD_TIME_SCALE) / WORLD_TIME_SCALE;
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned __int64 nWorldTime = g_pAppBase->GetGameTimer()->GetSnapshotTime() + nWorldTimeChange;
    g_pAppBase->GetGameTimer()->GetWorldTimeFromSnapshotTime(nWorldTime, &nCalendarDay, &nTimeOfDay);
    g_pAppBase->GetGameTimer()->SetWorldTime(nCalendarDay, nTimeOfDay, bUpdateSnapshot);
}

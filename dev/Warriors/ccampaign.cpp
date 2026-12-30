///////////////////////////////////////////////////////////////////////////////
//  ccampaign.cpp
//
//  The running campaign: loading and saving the game, the areas, the
//  cutscenes and the minigames.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include <math.h>
#include "../Aurora/aurrenderdx.h"
#include "cobjectid.h"
#include "resgff.h"
#include "cgameeffect.h"
#include "cgameobject.h"
#include "exo2da.h"
#include "carea.h"
#include "ccombat.h"
#include "cappbase.h"
#include "cguimanager.h"
#include "CCreature.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cpanelloadingscreen.h"
#include "cpanelcutsceneskip.h"
#include "cpanelload.h"
#include "exomovieplayer.h"
#include "cgameoptions.h"
#include "crebootinfo.h"
#include "cfactions.h"
#include "ctutorial.h"
#include "worldtimer.h"
#include "ccrusteffect.h"
#include "cinputtypemanager.h"
#include "pathfind.h"
#include "cgameobject_ai.h"
#include "controllerrumble.h"
#include "careamap.h"
#include "crules.h"
#include "cguimessagebox.h"
#include "cpanelmain.h"
#include "cpanelplayerstatus.h"
#include "cpanelcombatstyleselector.h"
#include "ccombatanimation.h"
#include "cconversation.h"
#include "cfloatymanager.h"
#include "cbehaviorcutscenecamera.h"
#include "ccutscenestuntmodel.h"
#include "cengineanimation.h"
#include "canimbase.h"
#include "cstatuslist.h"
#include "ccombatinput.h"
#include "cbehaviourcamera.h"
#include "cstyleanimstorage.h"
#include "../minigame/cminigame.h"
#include "../script/script.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurtexman.h"
#include "exotlktable.h"
#include "Lti/RenderSystem.h"

#define CUTSCENE_HIDE_REASON            2
#define MGGROUPS_COLUMN_GROUP           0
#define LOADMOVIE_COLUMN_RESREF         1
#define HANDLER_TRANSFORMATION          16
#define EFFECT_2DA_TIME_STOP            108
#define DIALOGSHOT_LENGTH_EXTREMECLOSEUP 0
#define DIALOGSHOT_LENGTH_CLOSEUP       1
#define DIALOGSHOT_LENGTH_CLOSE         2
#define DIALOGSHOT_LENGTH_MEDCLOSE      3
#define DIALOGSHOT_LENGTH_MEDIUM        4
#define DIALOGSHOT_LENGTH_MEDFULL       5
#define DIALOGSHOT_LENGTH_FULL          6
#define DIALOGSHOT_LENGTH_LONG          7
#define DIALOGSHOT_CONSTRAINT_XCLSUP    64
#define DIALOGSHOT_CONSTRAINT_CLSUP     128
#define DIALOGSHOT_CONSTRAINT_CLOSE     256
#define DIALOGSHOT_CONSTRAINT_MEDCLS    512
#define DIALOGSHOT_CONSTRAINT_MED       1024
#define DIALOGSHOT_CONSTRAINT_MEDFUL    2048
#define DIALOGSHOT_CONSTRAINT_FULL      4096
#define DIALOGSHOT_CONSTRAINT_LONG      8192
#define STRREF_OLD_SAVE_VERSION         17481
#define STRREF_SKIP_CUTSCENE            34145
#define STRREF_JADE_MASTER_UNLOCKED     130646
#define STRREF_JADE_MASTER_SAVED        130647
#define STRREF_SAVE_NAME               93204
// The columns of polymorph.2da
#define POLYMORPH_COLUMN_APPEARANCE     1
#define POLYMORPH_COLUMN_NAME           2
#define POLYMORPH_COLUMN_STYLE          3
#define POLYMORPH_COLUMN_WEAPON_STYLE   4
#define POLYMORPH_COLUMN_BODY           5
#define POLYMORPH_COLUMN_MIND           6
#define POLYMORPH_COLUMN_SPIRIT         7
#define POLYMORPH_COLUMN_QUEST          17
#define POLYMORPH_NUM_QUESTS            4

// The henchman that fights with another style in the third chapter
#define APPEARANCE_POLYMORPH_CHAPTER3   26
#define STYLE_POLYMORPH_CHAPTER3        109

// The Aurora object factory
CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

// The animated camera's script events
static void CutsceneCameraScriptEvent(CAurObject* pObject, char* sEvent, void* pCampaign, void* pUnused);

// The time of the current update
extern unsigned __int64 g_nCurrentUpdate;

// The most recent save of the player
CExoString CCampaign::mruSave("");
// Set while the player turns into a henchman and back
BOOL g_bInHenchmanPolymorph = FALSE;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// The storage's Clean; the image has no copy of its own (every call is expanded)
void CCampaign::Clean()
{
    CObjectStorage::Clean();
}

//
//
//
// PC 0x00426630
static void CutsceneCameraScriptEvent(CAurObject* pObject, char* sEvent, void* pCampaign, void* pUnused)
{
    ((CCampaign*)pCampaign)->CutsceneCamExecuteScriptEvent(sEvent);
}

// PC 0x0042D7B0
CCampaign::CCampaign()
{
    m_pCamera = NewCAurCamera("camera");
    float fNear;
    float fFar;
    m_pCamera->GetClipDist(fNear, fFar);
    m_pCamera->SetClipDist(fNear, 1000000.0f);
    m_pMiniGame = NULL;
    m_pMiniGames = NULL;
    m_nNumMiniGames = 0;
    m_nHintNum = 0;
    m_pTagLookup = NULL;
    m_nTagLookupSize = 0;
    m_nTagLookupAllocated = 0;
    m_hProgressEvent = INVALID_HANDLE_VALUE;
    m_hProgressThread = INVALID_HANDLE_VALUE;
    m_nProgressSteps = 0;
    m_nProgressStep = 0;
    m_nProgressType = 0;
    m_fLoadProgress = 1.0f;
    m_pPathEngine = new CPathEngine();
    m_bAutoSavePending = 0;
    m_bAutoSavePlotPoint = FALSE;
    m_bAutoSave = FALSE;
    m_bPendingNewArea = FALSE;
    m_nStartTime = 0;
    m_nTimePlayed = 0;
    m_cAutoSaveImage = "";
    m_nLoadErrorStrRef = STRREF_INVALID;
    m_oidActiveArea = CObjectId::INVALID_ID;
    m_pConversationObject = NULL;
    m_fAnimatedCameraTime = 0.0f;
    m_pAnimatedCamera = NULL;
    m_pAnimatedCameraHook = NULL;
    m_sAnimatedCameraModel = "";
    m_nHexGridSize = 0;
    m_nConversationCutscenes = 0;
    m_nScriptCutscenes = 0;
    m_fViewAngle = 0.0f;
    m_bAnimatedCameraPausedConversation = FALSE;
    m_bPlayerIsDeadTimer = FALSE;
    m_nPlayerIsDeadTime = 0;
    m_nConversationHistoryStart = 0;
    m_bImportedPlayer = FALSE;
    m_nLoadType = CAMPAIGN_LOAD_NORMAL;
    m_pMiniGameInput = NULL;
    m_bLoadedFromAreaTransition = FALSE;
    m_bRunningRegisteredScript = FALSE;
    m_pStuntModelManager = NULL;
    m_pCombatRetryData = NULL;
    m_bCombatStyleShoutOverride = FALSE;
    m_pCutsceneInput = NULL;
    m_nCountYPound = 0;
    m_nInGameLoopTab = 0;
    m_nDialogShotConstraint = 0;
    m_bWaitOnSoundReady = FALSE;
    m_nWaitOnSoundReadyTime = 0;
    m_nLoadHintOverride = -1;
    m_nAreaTransitionMovie = -1;
    m_nDeathHintOverride = -1;
    m_oidLastConversationSpeaker = OBJECT_INVALID;
    m_nChapter = 1;
}

// PC 0x0042CB10
CCampaign::~CCampaign()
{
    Clean();
    DestroyStorageLists();

    for (int nEntry = 0; nEntry < m_aConversationHistory.GetSize(); nEntry++)
    {
        if (m_aConversationHistory[nEntry])
        {
            delete m_aConversationHistory[nEntry];
            m_aConversationHistory[nEntry] = NULL;
        }
    }
    m_aConversationHistory.SetSize(0);

    if (m_pMiniGames)
    {
        delete[] m_pMiniGames;
        m_pMiniGames = NULL;
    }
    m_nNumMiniGames = 0;

    if (m_pCamera)
    {
        delete m_pCamera;
        m_pCamera = NULL;
    }
    if (m_pPathEngine)
    {
        delete m_pPathEngine;
        m_pPathEngine = NULL;
    }
    if (m_pStuntModelManager)
    {
        delete m_pStuntModelManager;
    }
    if (m_pCombatRetryData)
    {
        delete m_pCombatRetryData;
    }
}

// PC 0x0042F560
int CCampaign::Load(const CExoString& sName)
{
    BOOL bInProgress = FALSE;
    if (sName.Find("INPROGRESS") == -1)
    {
        int nResult = CopyToInProgress(sName, TRUE);
        if (nResult)
        {
            RenderSystem::Log("CCampaign::Load - NO INPROGRESS SAVE(%s)\n", sName.CStr());
            return nResult;
        }
    }
    else
    {
        bInProgress = TRUE;
    }

    CExoString sFileName;
    sFileName.Format("SCRATCH:\\%s\\save.sav", CAMPAIGN_INPROGRESS);
    sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_INVALID, FALSE);

    CResGFF* pGFF = new CResGFF();
    int nResult = pGFF->GetFileData(sFileName.CStr());
    if (nResult)
    {
        RenderSystem::Log("CCaompaign::Load - GetFileData(%s) FAILED\n", sFileName.CStr());
        delete pGFF;
        return nResult;
    }

    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
    {
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->IncrementStep();
        UpdateScreen(FALSE, TRUE);
    }

    if (!LoadCampaignData(pGFF, sName))
    {
        return 4;
    }

    if (!bInProgress)
    {
        SetMostRecentSavegame(sName.CStr());
    }
    return 0;
}

// PC 0x0042F7B0
int CCampaign::LoadJadeMaster(const CExoString& sName)
{
    m_nLoadType = CAMPAIGN_LOAD_JADEMASTER;
    int nResult = Load(sName);
    if (nResult)
    {
        m_nLoadType = CAMPAIGN_LOAD_NORMAL;
    }
    return nResult;
}

// PC 0x0042F7E0
int CCampaign::New()
{
    CResGFF* pGFF = new CResGFF(RESTYPE_SAV, "SAV ", "save");
    if (!pGFF->GetLoaded())
    {
        m_nLoadType = CAMPAIGN_LOAD_NORMAL;
        delete pGFF;
        return 0;
    }

    if (m_nLoadType == CAMPAIGN_LOAD_JADEMASTER)
    {
        m_nLoadType = CAMPAIGN_LOAD_NEW;
        CPlayerCreature* pPlayer = GetPlayerCreature();
        if (pPlayer)
        {
            pPlayer->HealFocusToFull();
            unsigned long nHealth = pPlayer->GetHealthBase();
            pPlayer->SetHealth((float)nHealth, FALSE);
            unsigned long nChi = pPlayer->GetChiBase();
            pPlayer->SetChi((float)nChi, FALSE);
        }
    }
    else
    {
        m_nTimePlayed = 0;
    }
    m_nStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();

    if (!Kiosk && !CoverMount)
    {
        CExoString sDirectory;
        CExoString sSearch;
        CExoString sSaveName;
        CExoString sGFFName;
        CExoString sFileName;
        sDirectory.Format("SCRATCH:\\%s\\", CAMPAIGN_INPROGRESS);
        sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);
        sSearch.Format("%s%s", sDirectory.CStr(), "*");

        WIN32_FIND_DATA cFindData;
        HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (cFindData.cFileName[0] != '.')
                {
                    sFileName.Format("%s%s", sDirectory.CStr(), cFindData.cFileName);
                    BOOL bDeleted = DeleteFile(sFileName.CStr());
                    if (!bDeleted)
                    {
                        m_nLoadType = CAMPAIGN_LOAD_NORMAL;
                        FindClose(hFind);
                        return 0;
                    }
                }
            }
            while (FindNextFile(hFind, &cFindData));
            FindClose(hFind);
        }
    }

    int nResult = LoadCampaignData(pGFF, "");
    m_nLoadType = CAMPAIGN_LOAD_NORMAL;
    return nResult;
}

// PC 0x0042DB10
BOOL CCampaign::LoadCampaignData(CResGFF* pGFF, const CExoString& sName)
{
    m_bImportedPlayer = FALSE;
    RenderSystem::Log("CCampaign::LoadCampaignData - STARTED\n");
    if (m_nLoadType == CAMPAIGN_LOAD_JADEMASTER)
    {
        RenderSystem::Log("--- Loading JadeMaster Character: %s\n", sName.CStr());
    }
    else if (m_nLoadType == CAMPAIGN_LOAD_NEW)
    {
        RenderSystem::Log("--- Loading JadeMaster Campaign.\n");
    }
    CResStruct cTopStruct;
    CResStruct cMiniGameStruct;
    CResStruct cCampaignStruct;
    CResList cMiniGameList;
    CResList cHistoryList;
    CResStruct cHistoryStruct;
    BOOL bSuccess = TRUE;

    if (m_aAreaCache.num > 0)
    {
        m_aAreaCache.num = 0;
    }

    // Throw away the game that runs now
    if (GetListSize(0, OBJECT_TYPE_AREA, TRUE))
    {
        if (m_pMiniGame)
        {
            DeactivateMiniGame();
        }
        else
        {
            DeactivateCurrentArea();
        }
        Clean();
        m_oidActiveArea.Invalidate();
    }

    if (!pGFF->GetTopLevelStruct(&cTopStruct))
    {
        RenderSystem::Log("CCampaign::LoadCampaignData - GetTopLevelStruct FAILED\n");
        delete pGFF;
        return FALSE;
    }
    if (!pGFF->GetStructFromStruct(&cCampaignStruct, &cTopStruct, "Campaign"))
    {
        RenderSystem::Log("CCampaign::LoadCampaignData - GetStructFromStruct FAILED\n");
        delete pGFF;
        return FALSE;
    }
    unsigned long nVersion = g_pAppBase->m_nVersion;
    if (pGFF->ReadFieldDWORD(&cCampaignStruct, "Version", bSuccess, 0) != nVersion)
    {
        RenderSystem::Log("CCampaign::LoadCampaignData - VERSION FAILED\n");
        m_nLoadErrorStrRef = STRREF_OLD_SAVE_VERSION;
        delete pGFF;
        return FALSE;
    }

    if (m_nLoadType != CAMPAIGN_LOAD_JADEMASTER)
    {
        g_pAppBase->GetGameOptions()->RestoreCombatDifficulty();
        m_nMinCombatDifficulty = pGFF->ReadFieldDWORD(&cCampaignStruct, "MinCombatDiff", bSuccess, g_pAppBase->GetGameOptions()->GetCombatDifficulty());
        RenderSystem::Log("Loaded Difficulty: %u\n", m_nMinCombatDifficulty);
        if (m_nLoadType != CAMPAIGN_LOAD_NORMAL || m_nMinCombatDifficulty == GAME_DIFFICULTY_JADEMASTER)
        {
            g_pAppBase->GetGameOptions()->SetMinigameDifficulty(GAME_DIFFICULTY_JADEMASTER);
            g_pAppBase->GetGameOptions()->SetCombatDifficulty(GAME_DIFFICULTY_JADEMASTER);
            m_nMinCombatDifficulty = GAME_DIFFICULTY_JADEMASTER;
            g_pAppBase->m_bJadeMasterMode = TRUE;
        }
        else
        {
            if (g_pAppBase->GetGameOptions()->GetCombatDifficulty() < m_nMinCombatDifficulty)
            {
                RenderSystem::Log("Global Difficulty Lower Than Game: Global=%u, Game=%u\n", g_pAppBase->GetGameOptions()->GetCombatDifficulty(), m_nMinCombatDifficulty);
                m_nMinCombatDifficulty = g_pAppBase->GetGameOptions()->GetCombatDifficulty();
            }
            g_pAppBase->m_bJadeMasterMode = FALSE;
        }
        m_cResRef = pGFF->ReadFieldCResRef(&cCampaignStruct, "ResRef", bSuccess, "");
        Vector vPosition;
        vPosition = pGFF->ReadFieldVector(&cCampaignStruct, "CameraPos", bSuccess, Vector(0.0f, 0.0f, 0.0f));
        Quaternion qOrientation;
        qOrientation = pGFF->ReadFieldQuaternion(&cCampaignStruct, "CameraOrient", bSuccess, Quaternion());
        m_nHintNum = pGFF->ReadFieldDWORD(&cCampaignStruct, "HintNum", bSuccess, 0);
        m_nLoadHintOverride = pGFF->ReadFieldDWORD(&cCampaignStruct, "HintOverride", bSuccess, (unsigned int)-1);
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        nCalendarDay = pGFF->ReadFieldDWORD(&cCampaignStruct, "WTCalendar", bSuccess, nCalendarDay);
        nTimeOfDay = pGFF->ReadFieldDWORD(&cCampaignStruct, "WTTimeOf", bSuccess, nTimeOfDay);
        g_pAppBase->GetWorldTimer()->SetWorldTime(nCalendarDay, nTimeOfDay, FALSE);
        m_nTimePlayed = pGFF->ReadFieldDWORD64(&cCampaignStruct, "TimePlayed", bSuccess, 0);
        m_nChapter = pGFF->ReadFieldDWORD(&cCampaignStruct, "Chapter", bSuccess, 1);
        unsigned long nRandomSeed = pGFF->ReadFieldDWORD(&cCampaignStruct, "RandomSeed", bSuccess, 0);
        if (bSuccess)
        {
            g_pExoBase->GetExoRand()->SetSeed(nRandomSeed);
        }
        m_pCamera->SetPosition(vPosition);
        m_pCamera->SetOrientation(qOrientation);
        m_cVarTable.LoadVarTable(pGFF, &cCampaignStruct);
        g_pRules->m_cFactions.LoadOverrideList(pGFF);
        g_pAppBase->GetGameOptions()->m_nMiniMapMode = pGFF->ReadFieldINT(&cCampaignStruct, "MinimapMode", bSuccess, 0);

        CResList cAreaList;
        CResStruct cAreaStruct;
        if (!pGFF->GetList(&cAreaList, &cTopStruct, "AreaList"))
        {
            RenderSystem::Log("CCampaign::LoadCampaignData - Area List FAILED\n");
            delete pGFF;
            return FALSE;
        }
        unsigned long nAreas = pGFF->GetListCount(&cAreaList);
        for (unsigned long nArea = 0; nArea < nAreas; nArea++)
        {
            if (!pGFF->GetListElement(&cAreaStruct, &cAreaList, nArea))
            {
                RenderSystem::Log("CCampaign::LoadCampaignData - GetListElement FAILED\n");
                delete pGFF;
                return FALSE;
            }
            CAreaCache cArea;
            cArea.m_cResRef = pGFF->ReadFieldCResRef(&cAreaStruct, "ResRef", bSuccess, "");
            cArea.m_sTag = pGFF->ReadFieldCExoString(&cAreaStruct, "Tag", bSuccess, "");
            cArea.m_nState = pGFF->ReadFieldWORD(&cAreaStruct, "AreaState", bSuccess, 3);
            cArea.m_lsName = pGFF->ReadFieldCExoLocString(&cAreaStruct, "AreaName", bSuccess, CExoLocString());
            cArea.m_nVisits = pGFF->ReadFieldDWORD(&cAreaStruct, "AreaVisits", bSuccess, 0);
            cArea.m_nHintsUsed = pGFF->ReadFieldDWORD(&cAreaStruct, "HintsUsed", bSuccess, 0);
            m_aAreaCache.Add(cArea);
        }
    }

    if (!LoadAreaSave(pGFF, sName))
    {
        RenderSystem::Log("CCampaign::LoadCampaignData - Load objects FAILED\n");
        delete pGFF;
        return FALSE;
    }

    if (m_nLoadType != CAMPAIGN_LOAD_JADEMASTER)
    {
        if (!pGFF->GetList(&cMiniGameList, &cTopStruct, "MiniGameList"))
        {
            RenderSystem::Log("CCampaign::LoadCampaignData - Load MiniGame FAILED\n");
            delete pGFF;
            return FALSE;
        }
        if (pGFF->GetListCount(&cMiniGameList) != m_nNumMiniGames)
        {
            if (m_pMiniGames)
            {
                delete[] m_pMiniGames;
                m_pMiniGames = NULL;
            }
            m_nNumMiniGames = pGFF->GetListCount(&cMiniGameList);
            if (m_nNumMiniGames)
            {
                m_pMiniGames = new CResRef[m_nNumMiniGames];
            }
        }
        for (unsigned long nMiniGame = 0; nMiniGame < m_nNumMiniGames; nMiniGame++)
        {
            if (!pGFF->GetListElement(&cMiniGameStruct, &cMiniGameList, nMiniGame))
            {
                RenderSystem::Log("CCampaign::LoadCampaignData - Save Game Data FAILED\n");
                delete pGFF;
                return FALSE;
            }
            m_pMiniGames[nMiniGame] = pGFF->ReadFieldCResRef(&cMiniGameStruct, "ResRef", bSuccess, "");
            if (!bSuccess)
            {
                RenderSystem::Log("CCampaign::LoadCampaignData - NWCAMPAIGN_OBJECTRESREF FAILED\n");
                delete pGFF;
                return FALSE;
            }
        }

        CTutorial().Load(pGFF, &cCampaignStruct);
        m_nStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        if (pGFF->ReadFieldINT(&cCampaignStruct, "CombatState", bSuccess, 0))
        {
            g_pAppBase->m_bRestoreCombatState = TRUE;
        }

        if (pGFF->GetList(&cHistoryList, &cCampaignStruct, "ConvHistList"))
        {
            CExoLocString lsSpeaker;
            CExoLocString lsText;
            CResRef cSoundBank;
            unsigned long nHistory = pGFF->GetListCount(&cHistoryList);
            for (unsigned long nEntry = 0; nEntry < nHistory; nEntry++)
            {
                if (pGFF->GetListElement(&cHistoryStruct, &cHistoryList, nEntry))
                {
                    lsSpeaker = pGFF->ReadFieldCExoLocString(&cHistoryStruct, "Speaker", bSuccess, CExoLocString());
                    lsText = pGFF->ReadFieldCExoLocString(&cHistoryStruct, "Text", bSuccess, CExoLocString());
                    lsText.SetTlkFlags(0);
                    cSoundBank = pGFF->ReadFieldCResRef(&cHistoryStruct, "SoundBank", bSuccess, "");
                    g_pAppBase->GetCampaign()->AddConversationString(lsSpeaker, lsText, cSoundBank);
                }
            }
        }

        m_nCountYPound = pGFF->ReadFieldBYTE(&cCampaignStruct, "CountYPound", bSuccess, 1);
        m_nInGameLoopTab = pGFF->ReadFieldINT(&cCampaignStruct, "LastRing", bSuccess, 0);
    }

    m_bImportedPlayer = TRUE;
    RenderSystem::Log("CCampaign::LoadCampaignData - FINISHED\n");
    delete pGFF;
    return TRUE;
}

// PC 0x00423F70
int CCampaign::CopyToInProgress(const CExoString& sName, BOOL bCopy)
{
    CExoString sDirectory;
    CExoString sSearch;
    CExoString sFileName;
    CExoString sSaveFile;

    sDirectory.Format("SCRATCH:\\%s\\", CAMPAIGN_INPROGRESS);
    sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);

    if (bCopy)
    {
        CreateDirectory(sDirectory.CStr(), NULL);
        sSearch.Format("%s%s", sDirectory.CStr(), "*");

        WIN32_FIND_DATA cFindData;
        HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (cFindData.cFileName[0] != '.')
                {
                    sSaveFile.Format("%s%s", sDirectory.CStr(), cFindData.cFileName);
                    BOOL bDeleted = DeleteFile(sSaveFile.CStr());
                    if (!bDeleted)
                    {
                        FindClose(hFind);
                        return 4;
                    }
                }
            }
            while (FindNextFile(hFind, &cFindData));
            FindClose(hFind);
        }
    }

    sSaveFile.Format("SAVE:%s\\save.sac", sName.CStr());
    CExoFile cFile(sSaveFile, RESTYPE_INVALID, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
    unsigned int nFiles;
    if (!cFile.FileOpened())
    {
        return 3;
    }
    if (cFile.Read(&nFiles, 4, 1) != 4)
    {
        return 3;
    }

    for (unsigned int nFile = 0; nFile < nFiles; nFile++)
    {
        unsigned int nSize;
        if (cFile.Read(&nSize, 4, 1) != 4)
        {
            return 3;
        }
        char* pName = new char[nSize];
        if (cFile.Read(pName, nSize, 1) != nSize)
        {
            delete[] pName;
            return 3;
        }
        sFileName.Format("SCRATCH:%s\\%s", CAMPAIGN_INPROGRESS, pName);
        delete[] pName;

        if (cFile.Read(&nSize, 4, 1) != 4)
        {
            return 3;
        }
        char* pData = new char[nSize];
        if (cFile.Read(pData, nSize, 1) != nSize)
        {
            delete[] pData;
            return 3;
        }
        if (bCopy)
        {
            CExoFile cOutFile(sFileName, RESTYPE_INVALID, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
            if (!cOutFile.FileOpened())
            {
                delete[] pData;
                return 1;
            }
            if (cOutFile.Write(pData, nSize, 1) != nSize)
            {
                delete[] pData;
                return 4;
            }
        }
        delete[] pData;
    }
    return 0;
}

// The steps of a save in progress on the loading screen
#define SAVE_LOADING_SCREEN_STEP(bPresent) \
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN)) \
    { \
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->IncrementStep(); \
        UpdateScreen(FALSE, bPresent); \
    }

// Dead code: not in the PC executable
BOOL CCampaign::SaveCombatRetryToDisk(CExoString& sSavePath)
{
    CExoString sGFFName;
    CExoString sDirectory;
    CExoString sPath;
    CExoString sSearch;
    CExoString sFileName;

    if (m_pCombatRetryData == NULL)
    {
        return FALSE;
    }
    sPath.Format("SCRATCH:\\%s\\", "COMBATRETRY");
    sDirectory = sPath;
    sPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sPath, RESTYPE_INVALID, FALSE);
    sSearch.Format("%s%s", sPath.CStr(), "*");

    WIN32_FIND_DATA cFindData;
    HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (cFindData.cFileName[0] != '.')
            {
                sFileName.Format("%s%s", sPath.CStr(), cFindData.cFileName);
                BOOL bDeleted = DeleteFile(sFileName.CStr());
                if (!bDeleted)
                {
                    FindClose(hFind);
                    return FALSE;
                }
            }
        }
        while (FindNextFile(hFind, &cFindData));
        FindClose(hFind);
    }

    CreateDirectory(sPath.CStr(), NULL);
    HANDLE hFile = CreateFile(sPath.CStr(), GENERIC_ALL, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }
    CloseHandle(hFile);

    sGFFName.Format("%ssave", sDirectory.CStr());
    CResGFF* pGFF = new CResGFF();
    pGFF->GetDataFromPointer(m_pCombatRetryData->m_pCampaignData, m_pCombatRetryData->m_nCampaignDataSize);
    BOOL bWritten = pGFF->WriteGFFFile(sGFFName, RESTYPE_SAV);
    delete pGFF;
    if (!bWritten)
    {
        return FALSE;
    }

    sGFFName.Format("%s%s", sDirectory.CStr(), g_pAppBase->GetCampaign()->GetActiveArea()->GetResRef().GetResRefStr());
    pGFF = new CResGFF();
    pGFF->GetDataFromPointer(m_pCombatRetryData->m_pAreaData, m_pCombatRetryData->m_nAreaDataSize);
    bWritten = pGFF->WriteGFFFile(sGFFName, RESTYPE_SAV);
    delete pGFF;
    if (!bWritten)
    {
        return FALSE;
    }
    sSavePath = sPath;
    return TRUE;
}

// PC 0x00426640
BOOL CCampaign::SaveInProgress(int nSaveType)
{
    CExoString sDirectory;
    CExoString sFileName;
    CExoString sGFFName;
    CResStruct cTopStruct;
    CResStruct cCampaignStruct;
    CResList cAreaList;
    CResStruct cAreaStruct;
    CResStruct cPlayerStruct;
    CResList cMiniGameList;
    CResStruct cMiniGameStruct;
    CExoString sSaveName;

    if (nSaveType != SAVETYPE_COMBAT_RETRY)
    {
        sDirectory.Format("SCRATCH:\\%s", CAMPAIGN_INPROGRESS);
        sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE) + "\\";
        CreateDirectory(sFileName.CStr(), NULL);
        HANDLE hFile = CreateFile(sFileName.CStr(), GENERIC_ALL, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_BACKUP_SEMANTICS, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            return FALSE;
        }
        CloseHandle(hFile);
        sGFFName = sDirectory + "\\save";
    }

    CResGFF* pGFF = new CResGFF();
    if (!pGFF->CreateGFFFile(&cTopStruct, "SAV "))
    {
        goto Failed;
    }
    pGFF->AddStructToStruct(&cCampaignStruct, &cTopStruct, "Campaign", 0);
    pGFF->WriteFieldDWORD(&cCampaignStruct, g_pAppBase->m_nVersion, "Version", 0);
    pGFF->WriteFieldCResRef(&cCampaignStruct, m_cResRef, "ResRef");
    pGFF->WriteFieldVector(&cCampaignStruct, m_pCamera->GetPosition(), "CameraPos", Vector(0.0f, 0.0f, 0.0f));
    pGFF->WriteFieldQuaternion(&cCampaignStruct, m_pCamera->GetOrientation(), "CameraOrient", Quaternion());
    pGFF->WriteFieldDWORD(&cCampaignStruct, m_nHintNum, "HintNum", 0);
    pGFF->WriteFieldDWORD(&cCampaignStruct, m_nLoadHintOverride, "HintOverride", (unsigned int)-1);
    pGFF->WriteFieldBYTE(&cCampaignStruct, m_nCountYPound, "CountYPound", 1);
    pGFF->WriteFieldINT(&cCampaignStruct, m_nInGameLoopTab, "LastRing", 0);

    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    pGFF->WriteFieldDWORD(&cCampaignStruct, nCalendarDay, "WTCalendar");
    pGFF->WriteFieldDWORD(&cCampaignStruct, nTimeOfDay, "WTTimeOf");
    pGFF->WriteFieldDWORD64(&cCampaignStruct, GetPlayedTime(), "TimePlayed", 0);
    pGFF->WriteFieldDWORD(&cCampaignStruct, m_nChapter, "Chapter", 1);
    pGFF->WriteFieldDWORD(&cCampaignStruct, m_nMinCombatDifficulty, "MinCombatDiff");
    unsigned long nRandomSeed = g_pExoBase->GetExoRand()->GetSeed();
    pGFF->WriteFieldDWORD(&cCampaignStruct, nRandomSeed, "RandomSeed");
    m_cVarTable.SaveVarTable(pGFF, &cCampaignStruct);
    g_pRules->m_cFactions.SaveOverrideList(pGFF);
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))
    {
        pGFF->WriteFieldINT(&cCampaignStruct, ((CPanelAreaMiniMap*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))->GetMapMode(), "MinimapMode", 0);
    }

    if (!pGFF->AddList(&cAreaList, &cTopStruct, "AreaList"))
    {
        goto Failed;
    }
    for (int nArea = 0; nArea < m_aAreaCache.GetSize(); nArea++)
    {
        if (!pGFF->AddListElement(&cAreaStruct, &cAreaList, 0))
        {
            goto Failed;
        }
        pGFF->WriteFieldCResRef(&cAreaStruct, m_aAreaCache[nArea].m_cResRef, "ResRef");
        pGFF->WriteFieldCExoString(&cAreaStruct, m_aAreaCache[nArea].m_sTag, "Tag", "");
        pGFF->WriteFieldCExoLocString(&cAreaStruct, m_aAreaCache[nArea].m_lsName, "AreaName", CExoLocString());
        pGFF->WriteFieldWORD(&cAreaStruct, m_aAreaCache[nArea].m_nState, "AreaState", 3);
        pGFF->WriteFieldDWORD(&cAreaStruct, m_aAreaCache[nArea].m_nVisits, "AreaVisits", 0);
        pGFF->WriteFieldDWORD(&cAreaStruct, m_aAreaCache[nArea].m_nHintsUsed, "HintsUsed", 0);
    }

    if (nSaveType == SAVETYPE_COMBAT_RETRY)
    {
        if (m_pCombatRetryData)
        {
            delete m_pCombatRetryData;
            m_pCombatRetryData = NULL;
        }
        m_pCombatRetryData = new CCombatRetryData();
    }

    if (!SaveAreaSave(sDirectory + "\\", nSaveType))
    {
        goto Failed;
    }
    if (!pGFF->AddStructToStruct(&cPlayerStruct, &cTopStruct, "PlayerCreature", 0))
    {
        goto Failed;
    }
    if (!GetPlayerCreature()->Save(pGFF, &cPlayerStruct))
    {
        goto Failed;
    }
    if (!pGFF->AddList(&cMiniGameList, &cTopStruct, "MiniGameList"))
    {
        goto Failed;
    }
    for (unsigned long nMiniGame = 0; nMiniGame < m_nNumMiniGames; nMiniGame++)
    {
        pGFF->AddListElement(&cMiniGameStruct, &cMiniGameList, 0);
        pGFF->WriteFieldCResRef(&cMiniGameStruct, m_pMiniGames[nMiniGame], "ResRef");
    }

    // The conversation history
    {
        CResList cHistoryList;
        CResStruct cHistoryStruct;
        CExoArrayList<CConversationHistoryElement*>& lHistory = g_pAppBase->GetCampaign()->m_aConversationHistory;
        unsigned int nHistory = lHistory.GetSize();
        if (nHistory > 0 && pGFF->AddList(&cHistoryList, &cCampaignStruct, "ConvHistList"))
        {
            CExoLocString lsNoSpeaker;
            CExoLocString lsNoText;
            CResRef cNoSoundBank;
            int nStart = g_pAppBase->GetCampaign()->m_nConversationHistoryStart;
            for (unsigned long nEntry = 0; nEntry < nHistory; nEntry++)
            {
                if (pGFF->AddListElement(&cHistoryStruct, &cHistoryList, nEntry))
                {
                    int nIndex = (nStart + nEntry) % CAMPAIGN_MAX_CONVERSATION_HISTORY;
                    pGFF->WriteFieldCExoLocString(&cHistoryStruct, lHistory[nIndex]->m_lsSpeaker, "Speaker", CExoLocString());
                    pGFF->WriteFieldCExoLocString(&cHistoryStruct, lHistory[nIndex]->m_lsText, "Text", CExoLocString());
                    pGFF->WriteFieldCResRef(&cHistoryStruct, lHistory[nIndex]->m_cSoundBank, "SoundBank", "");
                }
            }
        }
    }

    CTutorial().Save(pGFF, &cCampaignStruct);

    if (nSaveType != SAVETYPE_COMBAT_RETRY)
    {
        if (!pGFF->WriteGFFFile(sGFFName, RESTYPE_SAV))
        {
            goto Failed;
        }
    }
    else if (!pGFF->WriteGFFToPointer(&m_pCombatRetryData->m_pCampaignData, m_pCombatRetryData->m_nCampaignDataSize))
    {
        if (m_pCombatRetryData)
        {
            delete m_pCombatRetryData;
        }
        m_pCombatRetryData = NULL;
        goto Failed;
    }
    delete pGFF;
    return TRUE;

Failed:
    RenderSystem::Log("CCampaign::SaveInProgress FAILED\n");
    delete pGFF;
    if (nSaveType != SAVETYPE_COMBAT_RETRY)
    {
        DeleteFile(sFileName.CStr());
    }
    return FALSE;
}

//
//
//
// PC 0x004273D0
BOOL CCampaign::DeleteOldestAutoSave(int& nNextNumber)
{
    CExoString sAutoSave;
    int nAutoSaves = 0;
    CExoString sQuickSave;
    CExoString sSearch;
    sAutoSave = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_AUTO_SAVE, TRUE, 0);
    sQuickSave = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_SAVE_NAME, TRUE, 0);
    sSearch.Format("SAVE:*");
    sSearch = g_pExoBase->GetExoAliasList()->ResolveFileName(sSearch, RESTYPE_INVALID, FALSE);

    int nHighest = 0;
    SYSTEMTIME cSystemTime;
    FILETIME cOldest;
    char sOldest[MAX_PATH];
    GetLocalTime(&cSystemTime);
    SystemTimeToFileTime(&cSystemTime, &cOldest);

    WIN32_FIND_DATA cFindData;
    HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            int nNumber = 0;
            if (!strnicmp(cFindData.cFileName, sAutoSave.CStr(), strlen(sAutoSave.CStr())))
            {
                nNumber = atoi(&cFindData.cFileName[strlen(sAutoSave.CStr())]);
                if (CompareFileTime(&cFindData.ftCreationTime, &cOldest) < 0)
                {
                    cOldest = cFindData.ftCreationTime;
                    strcpy(sOldest, cFindData.cFileName);
                }
                nAutoSaves++;
            }
            else if (!strnicmp(cFindData.cFileName, sQuickSave.CStr(), strlen(sQuickSave.CStr())))
            {
                nNumber = atoi(&cFindData.cFileName[strlen(sQuickSave.CStr())]);
            }
            if (nNumber > nHighest)
            {
                nHighest = nNumber;
            }
        }
        while (FindNextFile(hFind, &cFindData));
        FindClose(hFind);
    }

    nNextNumber = nHighest + 1;
    if (nAutoSaves >= CPanelSave::MAXAUTOSAVESLOTS)
    {
        WCHAR sWideName[MAX_PATH + 1];
        MultiByteToWideChar(CP_UTF8, 0, sOldest, -1, sWideName, MAX_PATH + 1);
        Delete(sWideName);
    }
    return TRUE;
}

// PC 0x00427720
BOOL CCampaign::Save(const CExoString& sName, int nSaveType)
{
    CExoString sSaveName;
    BOOL bPresent = CPreventGameFromDrawing::m_nReferences == 0;
    CExoString sDirectory;
    CExoString sUnused;

    if (Kiosk || CoverMount)
    {
        return TRUE;
    }

    g_pExoSound->ActivateUpdateThread();
    EXOWARNING(nSaveType != SAVETYPE_PLOTPOINT, "Plot Point saves are deprecated. Do not use because one day this message will turn into an assert.");
    if (!SaveInProgress(nSaveType))
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }

    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) && nSaveType != SAVETYPE_INPROGRESS)
    {
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->IncrementStep();
        UpdateScreen(FALSE, bPresent);
    }

    WCHAR sWideName[MAX_PATH + 1];
    if (nSaveType == SAVETYPE_COMBAT_RETRY)
    {
        g_pExoSound->DeactivateUpdateThread();
        return TRUE;
    }
    else if (nSaveType == SAVETYPE_INPROGRESS)
    {
        g_pExoSound->DeactivateUpdateThread();
        return TRUE;
    }
    else if (nSaveType == SAVETYPE_PLOTPOINT)
    {
        sSaveName = "PP_";
        sSaveName = sSaveName + sName;
        MultiByteToWideChar(CP_UTF8, 0, sSaveName.CStr(), -1, sWideName, MAX_PATH + 1);
        if (SaveGameExists(sWideName))
        {
            Delete(sWideName);
        }
    }
    else if (nSaveType == SAVETYPE_AUTOSAVE)
    {
        STR_RES strRes;
        CExoString sAutoSaveName;
        int nNumber;
        DeleteOldestAutoSave(nNumber);
        sAutoSaveName = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_AUTO_SAVE, TRUE, 0);
        sSaveName = sAutoSaveName + " " + nNumber;
        unsigned long nHours;
        unsigned long nMinutes;
        unsigned long nSeconds;
        g_pAppBase->GetCampaign()->GetFormattedPlayedTime(&nHours, &nMinutes, &nSeconds);
        g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nHours));
        g_pExoBase->GetTlkTable()->SetCustomToken(1, CExoString(nMinutes));
        g_pExoBase->GetTlkTable()->SetCustomToken(2, CExoString(GetPlayerCreature()->GetLevel()));
        g_pExoBase->GetTlkTable()->Fetch(STRREF_SAVE_PLAYED_TIME, strRes, 0, TRUE, TRUE);
        sSaveName = sSaveName + " " + strRes.m_sString;
        MultiByteToWideChar(CP_UTF8, 0, sSaveName.CStr(), -1, sWideName, MAX_PATH + 1);
        if (SaveGameExists(sWideName) == TRUE)
        {
            Delete(sWideName);
        }
    }
    else
    {
        sSaveName = sName;
        MultiByteToWideChar(CP_UTF8, 0, sSaveName.CStr(), -1, sWideName, MAX_PATH + 1);
    }

    sDirectory.Format("SAVE:%s", sSaveName.CStr());
    sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);
    if (!CreateDirectory(sDirectory.CStr(), NULL))
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }
    SAVE_LOADING_SCREEN_STEP(bPresent);
    CExoString sInProgress;
    sInProgress.Format("SCRATCH:%s\\", CAMPAIGN_INPROGRESS);
    sInProgress = g_pExoBase->GetExoAliasList()->ResolveFileName(sInProgress, RESTYPE_INVALID, FALSE);
    CExoString sImage = sDirectory + CExoString("\\SaveImage.tga");
    AurSaveGameSnapshot(sImage.CStr(), 512, true);

    unsigned int nFiles = 0;
    unsigned int nSize;
    CExoString sSearch;
    CExoString sFileName;
    SAVE_LOADING_SCREEN_STEP(bPresent);

    sFileName.Format("SAVE:%s\\save.sac", sSaveName.CStr());
    CExoFile cFile(sFileName, RESTYPE_INVALID, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
    if (!cFile.FileOpened())
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }
    if (cFile.Write(&nFiles, 4, 1) != 4)
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }

    sSearch.Format("%s%s", sInProgress.CStr(), "*");
    WIN32_FIND_DATA cFindData;
    HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (cFindData.cFileName[0] == '.')
            {
                continue;
            }
            sFileName.Format("SCRATCH:%s\\%s", CAMPAIGN_INPROGRESS, cFindData.cFileName);
            nSize = strlen(cFindData.cFileName) + 1;
            if (cFile.Write(&nSize, 4, 1) != 4)
            {
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            if (cFile.Write(cFindData.cFileName, nSize, 1) != nSize)
            {
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            CExoFile cInFile(sFileName, RESTYPE_INVALID, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
            nSize = cInFile.GetSize();
            char* pData = new char[nSize];
            if (cInFile.Read(pData, nSize, 1) != nSize)
            {
                delete[] pData;
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            if (cFile.Write(&nSize, 4, 1) != 4)
            {
                delete[] pData;
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            if (cFile.Write(pData, nSize, 1) != nSize)
            {
                delete[] pData;
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            delete[] pData;
            nFiles++;
        }
        while (FindNextFile(hFind, &cFindData));
        FindClose(hFind);
    }

    if (!cFile.Seek(0, 0))
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }
    if (cFile.Write(&nFiles, 4, 1) != 4)
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }

    int nChapter = m_nChapter;
    g_pAppBase->GetGameOptions()->m_nShellChapter = nChapter;
    g_pAppBase->GetGameOptions()->SaveToDisk();
    SetMostRecentSavegame(sSaveName.CStr());
    return TRUE;
}

// PC 0x004244C0
BOOL CCampaign::Delete(const wchar_t* sName)
{
    CExoString sFileName;
    char sMultiByteName[128];
    sMultiByteName[WideCharToMultiByte(CP_UTF8, 0, sName, wcslen(sName), sMultiByteName, 128, NULL, NULL)] = 0;
    sFileName.Format("SAVE:%s\\SaveImage.tga", sMultiByteName);
    sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_INVALID, FALSE);
    DeleteFile(sFileName.CStr());
    sFileName.Format("SAVE:%s\\save.sac", sMultiByteName);
    sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_INVALID, FALSE);
    DeleteFile(sFileName.CStr());
    sFileName.Format("SAVE:%s", sMultiByteName);
    sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_INVALID, FALSE);
    RemoveDirectory(sFileName.CStr());
    return TRUE;
}

// Dead code: not in the PC executable
void CCampaign::Restore()
{
}

// PC 0x004246A0
void CCampaign::OnDifficultyChange(unsigned long nDifficulty)
{
    if (nDifficulty < m_nMinCombatDifficulty)
    {
        RenderSystem::Log("***** New Min Combat Diff: %u\n", nDifficulty);
        m_nMinCombatDifficulty = nDifficulty;
    }
}

// PC 0x00428350
BOOL CCampaign::SaveJadeMaster()
{
    CExoString sSaveName;
    CExoString sDirectory;
    CExoString sName;

    g_pExoSound->ActivateUpdateThread();
    if (!SaveInProgress(SAVETYPE_NORMAL))
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }

    int nNumber;
    DeleteOldestAutoSave(nNumber);
    sSaveName = CExoString("Msav ") + nNumber;
    STR_RES strRes;
    unsigned long nHours;
    unsigned long nMinutes;
    unsigned long nSeconds;
    g_pAppBase->GetCampaign()->GetFormattedPlayedTime(&nHours, &nMinutes, &nSeconds);
    g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nHours));
    g_pExoBase->GetTlkTable()->SetCustomToken(1, CExoString(nMinutes));
    g_pExoBase->GetTlkTable()->SetCustomToken(2, CExoString(GetPlayerCreature()->GetLevel()));
    g_pExoBase->GetTlkTable()->Fetch(STRREF_SAVE_PLAYED_TIME, strRes, 0, TRUE, TRUE);
    sSaveName = sSaveName + " " + strRes.m_sString;

    WCHAR sWideName[MAX_PATH + 1];
    MultiByteToWideChar(CP_UTF8, 0, sSaveName.CStr(), -1, sWideName, MAX_PATH + 1);
    if (SaveGameExists(sWideName) == TRUE)
    {
        Delete(sWideName);
    }

    sDirectory.Format("SAVE:%s", sSaveName.CStr());
    sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);
    if (!CreateDirectory(sDirectory.CStr(), NULL))
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }

    CExoString sInProgress;
    sInProgress.Format("SCRATCH:%s\\", CAMPAIGN_INPROGRESS);
    sInProgress = g_pExoBase->GetExoAliasList()->ResolveFileName(sInProgress, RESTYPE_INVALID, FALSE);
    CExoString sImage = sDirectory + CExoString("\\SaveImage.tga");
    AurSaveGameSnapshot(sImage.CStr(), 512, true);

    unsigned int nFiles = 0;
    unsigned int nSize;
    CExoString sSearch;
    CExoString sFileName;
    sFileName.Format("SAVE:%s\\save.sac", sSaveName.CStr());
    CExoFile cFile(sFileName, RESTYPE_INVALID, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
    if (!cFile.FileOpened())
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }
    if (cFile.Write(&nFiles, 4, 1) != 4)
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }

    sSearch.Format("%s%s", sInProgress.CStr(), "*");
    WIN32_FIND_DATA cFindData;
    HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (cFindData.cFileName[0] == '.')
            {
                continue;
            }
            sFileName.Format("SCRATCH:%s\\%s", CAMPAIGN_INPROGRESS, cFindData.cFileName);
            nSize = strlen(cFindData.cFileName) + 1;
            if (cFile.Write(&nSize, 4, 1) != 4)
            {
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            if (cFile.Write(cFindData.cFileName, nSize, 1) != nSize)
            {
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            CExoFile cInFile(sFileName, RESTYPE_INVALID, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
            nSize = cInFile.GetSize();
            char* pData = new char[nSize];
            if (cInFile.Read(pData, nSize, 1) != nSize)
            {
                delete[] pData;
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            if (cFile.Write(&nSize, 4, 1) != 4)
            {
                delete[] pData;
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            if (cFile.Write(pData, nSize, 1) != nSize)
            {
                delete[] pData;
                g_pExoSound->DeactivateUpdateThread();
                return FALSE;
            }
            delete[] pData;
            nFiles++;
        }
        while (FindNextFile(hFind, &cFindData));
        FindClose(hFind);
    }

    if (!cFile.Seek(0, 0))
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }
    if (cFile.Write(&nFiles, 4, 1) != 4)
    {
        g_pExoSound->DeactivateUpdateThread();
        return FALSE;
    }

    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    pConfirmation->HideCancelButton(TRUE);
    if (!g_pAppBase->m_bJadeMasterSaveExists)
    {
        g_pAppBase->m_bJadeMasterSaveExists = TRUE;
        if (pConfirmation)
        {
            pConfirmation->SetTextLabel(STRREF_JADE_MASTER_UNLOCKED);
        }
    }
    else
    {
        if (pConfirmation)
        {
            CExoString sText;
            STR_RES strFormat;
            g_pExoBase->GetTlkTable()->Fetch(STRREF_JADE_MASTER_SAVED, strFormat, 0, FALSE, TRUE);
            sText.Format(strFormat.m_sString.CStr(), sSaveName.CStr());
            pConfirmation->SetTextLabel(sText);
        }
    }

    int nChapter = m_nChapter;
    g_pAppBase->GetGameOptions()->m_nShellChapter = nChapter;
    g_pAppBase->GetGameOptions()->SaveToDisk();
    return TRUE;
}

// PC 0x00428D50
void CCampaign::RunRegisteredScript()
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (m_cRegisteredScript.IsValid())
    {
        CExoString sScript;
        m_cRegisteredScript.CopyToString(sScript);
        m_bRunningRegisteredScript = TRUE;
        pVirtualMachine->RunScript(&sScript, GetPlayerCreature()->GetId().GetId(), TRUE);
        m_bRunningRegisteredScript = FALSE;

        // Tell the player the cutscene can be skipped
        CPanelCutsceneSkip* pPanel = (CPanelCutsceneSkip*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CUTSCENE_SKIP);
        if (!pPanel)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CUTSCENE_SKIP, 0);
            pPanel = (CPanelCutsceneSkip*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CUTSCENE_SKIP);
        }
        pPanel->m_lblXButton.m_cBorder.m_cParams.SetFillImage("");
        pPanel->m_lblXText.m_cText.m_cParams.SetStrRef(STRREF_SKIP_CUTSCENE);
        float fAlpha = pPanel->GetAlpha();
        pPanel->SetDeleteTimer(1.0f);
        pPanel->m_cEventScheduler.AddEventFade(fAlpha, fAlpha, 0.05f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        pPanel->m_cEventScheduler.AddEventFade(fAlpha, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x00428EC0
void CCampaign::CalculateRoom()
{
    CArea* pArea = GetActiveArea();
    if (pArea)
    {
        pArea->CalculateRoom();
    }
}

// PC 0x004246D0
CArea* CCampaign::GetActiveArea()
{
    CGameObject* pObject = NULL;
    GetGameObject(m_oidActiveArea, &pObject);
    if (pObject == NULL)
    {
        return NULL;
    }
    return pObject->AsCArea();
}

// PC 0x00428F00
void CCampaign::UpdateCamera()
{
    if (m_pMiniGame)
    {
        m_pMiniGame->Update();
    }

    if (m_nHexGridSize > 0)
    {
        if (m_fAnimatedCameraTime > 0.0f)
        {
            if (m_pAnimatedCameraHook)
            {
                Vector vPosition(0.0f, 0.0f, 0.0f);
                Quaternion qOrientation;
                m_pAnimatedCameraHook->GetWorld(vPosition, qOrientation);
                m_pCamera->SetViewAngle(vPosition.m_fZ);
            }
            if (m_pAnimatedCamera)
            {
                CAurScene* pScene = m_pCamera->AsCAurObject()->GetScene();
                pScene->SetSceneFocus((m_pCamera->GetLookDir() * 10.0f) + m_pAnimatedCamera->GetPosition());
            }
            m_fAnimatedCameraTime -= g_pAppBase->GetFrameTime();
        }
        if (m_fAnimatedCameraTime <= 0.0f)
        {
            if (m_bAnimatedCameraPausedConversation)
            {
                m_bAnimatedCameraPausedConversation = FALSE;
                if (m_pConversationObject)
                {
                    CGameObject_AI* pAI = m_pConversationObject->GetCGameObject_AI();
                    pAI->m_bInConversation -= min(pAI->m_bInConversation, 1);
                }
            }
            m_fAnimatedCameraTime = 0.0f;
            CutsceneUnloadAnimatedCamera();
        }
        if (m_pStuntModelManager)
        {
            m_pStuntModelManager->Update(m_pConversationObject);
        }
    }
}

// PC 0x0042CDD0
void CCampaign::Update()
{
    CMiniGame* pMiniGame = m_pMiniGame;
    CArea* pArea = GetActiveArea();
    if (!pMiniGame && pArea)
    {
        pArea->Update();
        if (m_bWaitOnSoundReady && g_pExoBase->GetExoTimers()->GetHighResolutionTimer() >= m_nWaitOnSoundReadyTime)
        {
            CutsceneWaitOnSoundReady(FALSE);
        }
    }

    if (!m_sPendingAreaTag.IsEmpty())
    {
        m_nPendingArea = GetAreaNumberByTag(m_sPendingAreaTag);
        if (m_nPendingArea != -1)
        {
            m_bPendingNewArea = TRUE;
        }
        else
        {
            m_sPendingAreaTag = "";
            m_sPendingWayPoint = "";
            m_nPendingArea = -1;
        }
    }

    if (m_bPlayerIsDeadTimer == TRUE && m_nPlayerIsDeadTime <= g_nCurrentUpdate)
    {
        if (m_nHexGridSize > 0)
        {
            m_nHexGridSize = 1;
            g_pAppBase->GetCampaign()->EndCutscene(TRUE, FALSE, TRUE);
        }
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_PLAYER_DEATH, 0);
        g_pAppBase->RequestPause();
        m_bPlayerIsDeadTimer = FALSE;
    }
}

// PC 0x0042E8A0
void CCampaign::SetActiveArea(unsigned long nArea, const CExoString& sWaypoint, STRREF nStrRef)
{
    CObjectId oidArea;
    CGameObject* pObject = NULL;

    DeactivateCurrentArea();
    DeactivateMiniGame();
    if (m_pCamera)
    {
        Vector vPosition = m_pCamera->GetPosition();
        g_pExoSound->SetListenerPosition(vPosition);
    }

    if (!g_pAppBase->GetGuiManager()->GetLoadingScreen())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetSteps(30);
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetCurrentStep(3);
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetScreenIndex(m_nLoadScreenIndex);
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->UpdateLabel(nStrRef, FALSE);
    }
    if (m_nAreaTransitionMovie >= 0)
    {
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetMovieIndex(m_nAreaTransitionMovie, TRUE);
    }
    if (g_pAppBase->GetGuiManager()->GetLoadingScreen())
    {
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->IncrementStep();
    }
    UpdateScreen(FALSE, TRUE);

    oidArea.Set(nArea, OBJECT_TYPE_AREA, nArea, FALSE, TRUE, 1);
    m_oidActiveArea = oidArea;
    if (GetGameObject(oidArea, &pObject) == RC_SUCCESS)
    {
        if (g_pAppBase->GetGuiManager()->GetLoadingScreen())
        {
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->IncrementStep();
            UpdateScreen(FALSE, TRUE);
        }

        // The player models and the henchmen's bips stay loaded in every area
        CExoString sBips;
        sBips.Format("HD0:Data\\Bips\\%s", pObject->GetResRef().GetResRefStr());
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\players", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\alien", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile(sBips, CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_abbot0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_bwind0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_dhand0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_dstar0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_ho0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_kang0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_sfox0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_sky0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_wflower0", CExoResMan::PRIORITY_MODULE);
        g_pExoResMan->AddEncapsulatedResourceFile("HD0:Data\\bips\\j00h_zu0", CExoResMan::PRIORITY_MODULE);
    }
    if (m_nAreaTransitionMovie >= 0)
    {
        g_pAppBase->GetGuiManager()->GetLoadingScreen()->StartThreadedMovie();
    }

    if (!g_pScene)
    {
        g_pScene = NewCAurScene("scene");
    }

    if (pObject)
    {
        if (g_pAppBase->GetGuiManager()->GetLoadingScreen())
        {
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->IncrementStep();
            UpdateScreen(FALSE, TRUE);
        }
        CArea* pArea = pObject->AsCArea();
        if (pArea)
        {
            unsigned long nHintsUsed = g_pAppBase->GetCampaign()->GetHintsUsedByTag(pArea->GetTag());
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_nHintsUsed = nHintsUsed;
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetAreaTag(pArea->GetTag());
            if (g_pScene)
            {
                CExoString sImage;
                pArea->CreateStaticCResObject();
                RenderSystem::Log("******\nCCampaign::SetActiveArea:\n");
                RenderSystem::Log("  Area:%s RRS:%s\n******\n", pArea->GetTag().CStr(), pArea->GetResRef().GetResRefStr());

                // The area's own resource image, then the one of its layout
                sImage = "HD0:\\Data\\";
                sImage = sImage + pArea->GetResRef().GetResRefStr();
                sImage = sImage + "\\";
                sImage = sImage + pArea->GetLayout()->GetResRefStr();
                if (!g_pExoResMan->AddResourceImageFile(sImage, TRUE, FALSE, TRUE))
                {
                    sImage = "HD0:\\Data\\";
                    sImage = sImage + pArea->GetLayout()->GetResRefStr();
                    g_pExoResMan->AddResourceImageFile(sImage, TRUE, FALSE, TRUE);
                }
                if (g_pAppBase->GetGuiManager()->GetLoadingScreen())
                {
                    g_pAppBase->GetGuiManager()->GetLoadingScreen()->IncrementStep();
                    UpdateScreen(FALSE, TRUE);
                }
                g_pExoResMan->AddResourceImageFile(sImage, FALSE, FALSE, TRUE);

                sImage = "HD0:\\Data\\";
                sImage = sImage + pArea->GetResRef().GetResRefStr();
                sImage = sImage + "\\";
                sImage = sImage + pArea->GetLayout()->GetResRefStr();
                sImage = sImage + "-a";
                if (!g_pExoResMan->AddResourceImageFile(sImage, TRUE, FALSE, TRUE))
                {
                    sImage = "HD0:\\Data\\";
                    sImage = sImage + pArea->GetLayout()->GetResRefStr();
                    sImage = sImage + "-a";
                    g_pExoResMan->AddResourceImageFile(sImage, TRUE, FALSE, TRUE);
                }
                if (g_pAppBase->GetGuiManager()->GetLoadingScreen())
                {
                    g_pAppBase->GetGuiManager()->GetLoadingScreen()->IncrementStep();
                    UpdateScreen(FALSE, TRUE);
                }
                g_pExoResMan->AddResourceImageFile(sImage, FALSE, FALSE, TRUE);

                CreateStaticCResObjects(OBJECT_TYPE_CREATURE);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_TRIGGER);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_SOUND);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_CROWD);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_PLACEABLE);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_WAYPOINT);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_PROJECTILE);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_STORE);
                Sleep(0);
                CreateStaticCResObjects(OBJECT_TYPE_CAMERAWAYPOINT);
                Sleep(0);

                nHintsUsed++;
                g_pAppBase->GetCampaign()->SetAreaVisitedByTag(pArea->GetTag(), nHintsUsed);
                pArea->ActivateArea(g_pScene, sWaypoint);
                pArea->ActivateAreaObjects(g_pScene, sWaypoint);
                if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_MINI_MAP, 0);
                }
                g_pAppBase->GetGuiManager()->GetAreaMiniMap()->SetArea(pArea->GetTag());
            }
        }
    }

    m_nAreaTransitionMovie = -1;
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
    g_pAppBase->GetGuiManager()->SetFade(FALSE, 0.0f, 0.0f, Vector(0.0f, 0.0f, 0.0f));
    g_pAppBase->GetGuiManager()->SetFade(TRUE, 10.0f, 1.0f, Vector(0.0f, 0.0f, 0.0f));
    if (pObject && pObject->AsCArea())
    {
        pObject->AsCArea()->OnCreate();
    }
    m_sPendingAreaTag = "";
    m_sPendingWayPoint = "";
    m_nPendingArea = -1;
}

// PC 0x004290E0
void CCampaign::DeactivateCurrentArea()
{
    if (m_pMiniGame == NULL && m_oidActiveArea.m_nId != CObjectId::INVALID_ID)
    {
        m_pCamera->SetBehavior(NULL, true);

        CPlayerCreature* pPlayer = GetPlayerCreature();
        delete pPlayer->m_pPlayerControl;
        pPlayer->m_pPlayerControl = NULL;

        if (g_pAppBase->GetCombatState())
        {
            g_pAppBase->DeactivateCombatMode(CObjectId());
        }

        CGameObject* pObject;
        if (GetGameObject(m_oidActiveArea, &pObject) == RC_SUCCESS)
        {
            CArea* pArea = pObject->AsCArea();
            if (pArea)
            {
                pArea->DeactivateArea();
                CExoString sArea(pArea->GetResRef().GetResRefStr());
                CExoString sLayout(pArea->GetLayout()->GetResRefStr());
                Clean();
                DestroyStorageLists();
                CCrustEffect::Clean();
                delete g_pScene;
                g_pScene = NULL;

                CExoString sFileName;
                sFileName = "HD0:\\Data\\";
                sFileName = sFileName + sArea;
                sFileName = sFileName + "\\";
                sFileName = sFileName + sLayout;
                g_pExoResMan->RemoveResourceImageFile(sFileName);
                sFileName = sFileName + "-a";
                g_pExoResMan->RemoveResourceImageFile(sFileName);
                sFileName = "HD0:\\Data\\";
                sFileName = sFileName + sArea;
                g_pExoResMan->RemoveResourceImageFile(sFileName);
                sFileName = sFileName + "-a";
                g_pExoResMan->RemoveResourceImageFile(sFileName);
            }
            else
            {
                delete g_pScene;
                g_pScene = NULL;
            }
        }
    }
}

// PC 0x00424700
CPlayerCreature* CCampaign::GetPlayerCreature()
{
    return (CPlayerCreature*)GetGameObject(0, OBJECT_TYPE_PLAYERCREATURE, 0, TRUE);
}

// PC 0x00429470
void CCampaign::CreateStaticCResObjects(unsigned long nObjectType)
{
    unsigned long nIndex;
    for (nIndex = 0; nIndex < GetListSize(m_oidActiveArea.GetIndex(), nObjectType, TRUE); nIndex++)
    {
        CGameObject* pObject = GetGameObject(m_oidActiveArea.GetIndex(), nObjectType, nIndex, TRUE);
        if (pObject && pObject->GetResRef().IsValid())
        {
            pObject->CreateStaticCResObject();
        }
    }
    for (nIndex = 0; nIndex < GetListSize(m_oidActiveArea.GetIndex(), nObjectType, FALSE); nIndex++)
    {
        CGameObject* pObject = GetGameObject(m_oidActiveArea.GetIndex(), nObjectType, nIndex, FALSE);
        if (pObject && pObject->GetResRef().IsValid())
        {
            pObject->CreateStaticCResObject();
        }
    }
}

// Dead code: not in the PC executable
void CCampaign::PrepareSavedGameImage()
{
}

// Dead code: not in the PC executable
void CCampaign::DestroyStaticCResObjects(unsigned long nObjectType)
{
    unsigned long nIndex;
    for (nIndex = 0; nIndex < GetListSize(m_oidActiveArea.GetIndex(), nObjectType, TRUE); nIndex++)
    {
        GetGameObject(m_oidActiveArea.GetIndex(), nObjectType, nIndex, TRUE)->DestroyStaticCResObject();
    }
    for (nIndex = 0; nIndex < GetListSize(m_oidActiveArea.GetIndex(), nObjectType, FALSE); nIndex++)
    {
        GetGameObject(m_oidActiveArea.GetIndex(), nObjectType, nIndex, FALSE)->DestroyStaticCResObject();
    }
}

// PC 0x004295C0
CCreature* CCampaign::GetTotalCreature(unsigned long nIndex)
{
    if (m_oidActiveArea.GetId() == CObjectId::INVALID_ID)
    {
        return NULL;
    }
    return (CCreature*)GetTotalGameObject(m_oidActiveArea.GetIndex(), OBJECT_TYPE_CREATURE, nIndex);
}

// Dead code: not in the PC executable
CCrowdObject* CCampaign::GetCrowd(unsigned long nIndex)
{
    if (m_oidActiveArea.GetId() == CObjectId::INVALID_ID)
    {
        return NULL;
    }
    return (CCrowdObject*)GetGameObject(m_oidActiveArea.GetIndex(), OBJECT_TYPE_CROWD, nIndex, TRUE);
}

// PC 0x00429630
CArea* CCampaign::GetArea(unsigned long nIndex)
{
    if (m_oidActiveArea.GetId() == CObjectId::INVALID_ID)
    {
        return NULL;
    }
    return (CArea*)GetGameObject(m_oidActiveArea.GetIndex(), OBJECT_TYPE_AREA, nIndex, TRUE);
}

// PC 0x00429690
int CCampaign::GetAreaNumberByTag(const CExoString& sTag)
{
    if (sTag.IsEmpty())
    {
        return -1;
    }
    for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
    {
        if (m_aAreaCache[nArea].m_sTag == sTag)
        {
            return nArea;
        }
    }
    return -1;
}

// Dead code: not in the PC executable
CExoString CCampaign::GetAreaTagByNumber(int nArea)
{
    CExoString sTag = "";
    if (nArea > 0 && nArea < m_aAreaCache.num)
    {
        sTag = m_aAreaCache[nArea].m_sTag;
    }
    return sTag;
}

// PC 0x00429720
unsigned short CCampaign::GetAreaStateByTag(const CExoString& sTag)
{
    if (sTag.IsEmpty())
    {
        return 0xFFFF;
    }
    for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
    {
        if (m_aAreaCache[nArea].m_sTag == sTag)
        {
            return m_aAreaCache[nArea].m_nState;
        }
    }
    return 0;
}

// PC 0x004297E0
unsigned long CCampaign::GetAreaVisitedByTag(const CExoString& sTag)
{
    if (sTag.IsEmpty())
    {
        return 0xFFFF;
    }
    for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
    {
        if (m_aAreaCache[nArea].m_sTag == sTag)
        {
            return m_aAreaCache[nArea].m_nVisits;
        }
    }
    return 0;
}

// Dead code: not in the PC executable
unsigned short CCampaign::GetAreaStateByNumber(int nArea)
{
    if (nArea > 0 && nArea < m_aAreaCache.num)
    {
        return m_aAreaCache[nArea].m_nState;
    }
    return 0;
}

// PC 0x004298A0
unsigned long CCampaign::GetHintsUsedByTag(const CExoString& sTag)
{
    if (sTag.IsEmpty())
    {
        return 0xFFFF;
    }
    for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
    {
        if (m_aAreaCache[nArea].m_sTag == sTag)
        {
            return m_aAreaCache[nArea].m_nHintsUsed;
        }
    }
    return 0;
}

// PC 0x00429960
void CCampaign::SetAreaStateByTag(const CExoString& sTag, unsigned short nState)
{
    if (!sTag.IsEmpty())
    {
        for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
        {
            if (m_aAreaCache[nArea].m_sTag == sTag)
            {
                m_aAreaCache[nArea].m_nState = nState;
            }
        }
    }
}

// Dead code: not in the PC executable
void CCampaign::SetAreaStateByNumber(int nArea, unsigned short nState)
{
    if (nArea > 0 && nArea < m_aAreaCache.num)
    {
        m_aAreaCache[nArea].m_nState = nState;
    }
}

// Dead code: not in the PC executable
CExoString CCampaign::GetAreaNameByTag(CExoString& sTag)
{
    CExoString sName;
    for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
    {
        if (m_aAreaCache[nArea].m_sTag.CompareNoCase(sTag))
        {
            sName = m_aAreaCache[nArea].m_lsName.GetString(0);
            break;
        }
    }
    return sName;
}

// Dead code: not in the PC executable
CExoString CCampaign::GetAreaNameByNumber(int nArea)
{
    CExoString sName;
    if (nArea >= 0 && nArea < m_aAreaCache.num)
    {
        sName = m_aAreaCache[nArea].m_lsName.GetString(0);
    }
    return sName;
}

// Dead code: not in the PC executable
void CCampaign::SetAreaNameByNumber(int nArea, CExoString& sName)
{
    if (nArea >= 0 && nArea < m_aAreaCache.num)
    {
        m_aAreaCache[nArea].m_lsName.SetString(sName);
    }
}

// PC 0x00429A20
void CCampaign::SetAreaVisitedByTag(const CExoString& sTag, unsigned long nVisits)
{
    if (!sTag.IsEmpty())
    {
        for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
        {
            if (m_aAreaCache[nArea].m_sTag == sTag)
            {
                m_aAreaCache[nArea].m_nVisits = nVisits;
            }
        }
    }
}

// PC 0x00429AE0
void CCampaign::SetHintsUsedByTag(const CExoString& sTag, unsigned long nHintsUsed)
{
    if (!sTag.IsEmpty())
    {
        for (int nArea = 0; nArea < m_aAreaCache.num; nArea++)
        {
            if (m_aAreaCache[nArea].m_sTag == sTag)
            {
                m_aAreaCache[nArea].m_nHintsUsed = nHintsUsed;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0042CF20
void CCampaign::LaunchMiniGame(int nMissionGroup, int nWeapon1, int nWeapon2, bool bTwoPlayers, int nGamepad, bool bFromMenu, int* pStats, int nMission)
{
    if (nMission)
    {
        nMission = nMissionGroup;
        nMissionGroup = -1;
    }
    else
    {
        C2DA* pGroups = new C2DA("mggroups", FALSE);
        if (pGroups && pGroups->Load2DArray())
        {
            CExoArrayList<int> lMissions;
            for (int nRow = 0; nRow < pGroups->GetNumRows(); nRow++)
            {
                int nGroup;
                pGroups->GetINTEntry(nRow, MGGROUPS_COLUMN_GROUP, &nGroup);
                if (nGroup == nMissionGroup)
                {
                    lMissions.Add(nRow);
                }
            }
            if (lMissions.num > 0)
            {
                nMission = lMissions[g_pExoBase->GetExoRand()->Rand() % lMissions.num];
            }
            else
            {
                nMission = 0;
                EXOWARNING(FALSE, "CCampaign::LaunchMiniGame(): No missions in selected mission group.");
            }
        }
        else
        {
            nMission = 0;
            EXOWARNING(FALSE, "CCampaign::LaunchMiniGame(): Couldn't load mggroups.2da");
        }
        delete pGroups;
    }

    if (g_pAppBase->GetControllerRumble())
    {
        g_pAppBase->GetControllerRumble()->Disable(true);
    }
    delete g_pScene;
    g_pScene = NewCAurScene("scene");
    RenderSystem::Log("CMiniGame::LaunchMiniGame: %i %i %i %i\n", nMission, nMissionGroup, nWeapon1, nWeapon2);

    m_pMiniGame = new CMiniGame();
    CAurCamera* pCamera = m_pCamera;
    pCamera->AttachToScene(g_pScene, 3);
    pCamera->SetBehavior(NULL, true);
    CMiniGame* pMiniGame = m_pMiniGame;
    pMiniGame->m_pCamera = pCamera;
    DeactivateCurrentArea();
    m_pMiniGame->Go(nMission, nMissionGroup, nWeapon1, nWeapon2, bTwoPlayers, nGamepad, bFromMenu, pStats);
    m_pMiniGameInput = new CInputTypeManager(INPUT_TYPE_MINI);

    if (g_pAppBase->GetGameOptions()->GetCombatDifficulty() == GAME_DIFFICULTY_JADEMASTER)
    {
        g_pAppBase->GetGameOptions()->SetMinigameDifficulty(GAME_DIFFICULTY_JADEMASTER);
        g_pAppBase->GetGameOptions()->SetCombatDifficulty(GAME_DIFFICULTY_JADEMASTER);
        m_nMinCombatDifficulty = GAME_DIFFICULTY_JADEMASTER;
        g_pAppBase->m_bJadeMasterMode = TRUE;
    }
}

// PC 0x00429BA0
void CCampaign::ActivateMiniGame(int nMissionGroup, bool bFromMenu, int nWeapon1, int nWeapon2, int nWeapon3)
{
    int nMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(99999999);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(0);
    int nScreenIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->GetScreenIndex();
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel((unsigned int)-1, TRUE);
    int nMovieIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex;
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieIndex(nMovie, FALSE);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);

    CRebootInfoMiniGame* pRebootInfo = new CRebootInfoMiniGame();
    pRebootInfo->m_nMissionGroup = nMissionGroup;
    pRebootInfo->SetScreenIndex(nScreenIndex);
    pRebootInfo->SetMovieIndex(nMovieIndex);
    pRebootInfo->m_nActiveGamepad = g_pAppBase->m_cXbInput.GetActiveGamepad(0);
    pRebootInfo->m_nSecondGamepad = -1;
    pRebootInfo->m_bTwoPlayers = false;
    pRebootInfo->m_bFromMenu = bFromMenu;
    pRebootInfo->m_bReturnToGame = true;

    CExoString sDirectory;
    sDirectory.Format("SCRATCH:\\%s\\", CAMPAIGN_INPROGRESS);
    sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);
    pRebootInfo->SetScratchPath(sDirectory.CStr());
    pRebootInfo->m_anWeapons[0] = nWeapon1;
    pRebootInfo->m_anWeapons[1] = nWeapon2;
    pRebootInfo->m_anWeapons[2] = nWeapon3;
    g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
}

// PC 0x00429DE0
void CCampaign::ActivateMiniGame(unsigned long nMissionGroup, CExoString& sAreaTag, CExoString& sWaypoint, bool bTwoPlayers, int nSecondGamepad, bool bFromMenu, int nWeapon1, int nWeapon2, int nWeapon3)
{
    if (g_pAppBase->IsPlayerInCombatState())
    {
        return;
    }

    int nMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(99999999);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(0);
    int nScreenIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->GetScreenIndex();
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel((unsigned int)-1, TRUE);
    int nMovieIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex;
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieIndex(nMovie, FALSE);

    if (!bFromMenu)
    {
        // Remember where the player goes back to, and save the game behind the minigame
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetMiniGameAreaTag(sAreaTag.CStr());
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetMiniGameWaypoint(sWaypoint.CStr());
        g_pAppBase->GetCampaign()->GetPlayerCreature()->ClearPassiveSelection(TRUE);
        g_pAppBase->GetCampaign()->Save(CAMPAIGN_INPROGRESS, SAVETYPE_INPROGRESS);
    }
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);

    CRebootInfoMiniGame* pRebootInfo = new CRebootInfoMiniGame();
    pRebootInfo->m_nMissionGroup = nMissionGroup;
    pRebootInfo->SetScreenIndex(nScreenIndex);
    pRebootInfo->SetMovieIndex(nMovieIndex);
    pRebootInfo->m_nLoadMovie = nMovie;
    pRebootInfo->m_nActiveGamepad = g_pAppBase->m_cXbInput.GetActiveGamepad(0);
    pRebootInfo->m_nSecondGamepad = nSecondGamepad;
    pRebootInfo->m_bTwoPlayers = bTwoPlayers;
    pRebootInfo->m_bFromMenu = bFromMenu;
    pRebootInfo->m_bReturnToGame = bFromMenu;

    CExoString sDirectory;
    sDirectory.Format("SCRATCH:\\%s\\", CAMPAIGN_INPROGRESS);
    sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);
    pRebootInfo->SetScratchPath(sDirectory.CStr());
    pRebootInfo->m_anWeapons[0] = nWeapon1;
    pRebootInfo->m_anWeapons[1] = nWeapon2;
    pRebootInfo->m_anWeapons[2] = nWeapon3;
    g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
}

// PC 0x0042D250
void CCampaign::DeactivateMiniGame()
{
    if (m_pMiniGame)
    {
        m_pMiniGame->Stop();
        DeleteMiniGame();
    }
}

// PC 0x0042A150
void CCampaign::DeleteMiniGame()
{
    if (m_pMiniGameInput)
    {
        delete m_pMiniGameInput;
    }
    m_pMiniGameInput = NULL;
    if (m_pMiniGame)
    {
        delete m_pMiniGame;
    }
    m_pMiniGame = NULL;
    delete g_pScene;
    g_pScene = NULL;
}

// The loading thread: the pause between two frames and its stack
#define LOAD_PROGRESS_SLEEP         30

// Dead code: not in the PC executable
DWORD WINAPI ProgressThreadProc(void* pParam)
{
    CResRef cMovie = CCampaign::GetLoadMovie();
    CPanelLoadingScreen* pLoadingScreen = g_pAppBase->GetGuiManager()->GetLoadingScreen();
    g_pAppBase->m_bThreadedMovie = TRUE;
    if (pLoadingScreen == NULL)
    {
        g_pAppBase->GetMoviePlayer()->RenderFrame(FALSE, -1, -1, -1, -1);
    }

    while (g_pAppBase->GetMoviePlayer()->IsMoviePlaying())
    {
        CPanelLoadingScreen* pPanel = g_pAppBase->GetGuiManager()->GetLoadingScreen();
        if (pLoadingScreen == NULL && pPanel == NULL)
        {
            g_pAppBase->GetMoviePlayer()->RenderFrame(FALSE, -1, -1, -1, -1);
        }
        else if (pPanel)
        {
            CGuiExtent cExtent = pPanel->m_lblShade.m_cExtent;
            g_pAppBase->GetMoviePlayer()->RenderFrame(FALSE, cExtent.m_nLeft, cExtent.m_nTop, cExtent.m_nWidth, cExtent.m_nHeight);
            UpdateScreen(FALSE, TRUE);
        }
        else
        {
            g_pAppBase->m_bThreadedMovie = FALSE;
            g_pAppBase->GetMoviePlayer()->StopMovie();
            return 0;
        }
        D3DRender::SwapBuffers(NULL);
        if (!g_pAppBase->GetMoviePlayer()->ProcessInput())
        {
            break;
        }
        Sleep(LOAD_PROGRESS_SLEEP);
    }
    Sleep(LOAD_PROGRESS_SLEEP);
    g_pAppBase->m_bThreadedMovie = FALSE;
    g_pAppBase->GetMoviePlayer()->StopMovie();
    return 0;
}

// Dead code: not in the PC executable
CExoString CCampaign::GetLoadMovie()
{
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
    {
        return ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->GetMovie(0).GetResRefStr();
    }
    return "";
}

#define LOAD_PROGRESS_STACK_SIZE    0x8000

// Dead code: not in the PC executable
void CCampaign::BeginLoadProgress()
{
    m_hProgressEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
    m_hProgressThread = CreateThread(NULL, LOAD_PROGRESS_STACK_SIZE, ProgressThreadProc, this, CREATE_SUSPENDED, NULL);
    SetThreadPriority(m_hProgressThread, THREAD_PRIORITY_NORMAL);
    ResumeThread(m_hProgressThread);
}

// Dead code: not in the PC executable
void CCampaign::FinishedLoadProgress()
{
    if (m_hProgressEvent != INVALID_HANDLE_VALUE)
    {
        SetEvent(m_hProgressEvent);
    }
    if (m_hProgressThread != INVALID_HANDLE_VALUE)
    {
        WaitForSingleObject(m_hProgressThread, INFINITE);
        CloseHandle(m_hProgressThread);
        m_hProgressThread = INVALID_HANDLE_VALUE;
    }
    if (m_hProgressEvent != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hProgressEvent);
        m_hProgressEvent = INVALID_HANDLE_VALUE;
    }
}

// PC 0x0042A1B0
void CCampaign::AddObjectToTagLookup(const CExoString& sTag, unsigned long oidObject, unsigned long nGrowBy)
{
    CExoString sLowerTag = sTag.LowerCase();
    if (sLowerTag.IsEmpty() || oidObject == OBJECT_INVALID || !nGrowBy)
    {
        return;
    }

    if (m_nTagLookupSize == m_nTagLookupAllocated)
    {
        m_nTagLookupAllocated += nGrowBy;
        CTagLookupEntry** pNewLookup = new CTagLookupEntry*[m_nTagLookupAllocated];
        memset(&pNewLookup[m_nTagLookupSize], 0, (m_nTagLookupAllocated - m_nTagLookupSize) * sizeof(CTagLookupEntry*));
        memcpy(pNewLookup, m_pTagLookup, m_nTagLookupSize * sizeof(CTagLookupEntry*));
        delete[] m_pTagLookup;
        m_pTagLookup = pNewLookup;
    }

    CTagLookupEntry* pEntry = new CTagLookupEntry;
    pEntry->m_sTag = sLowerTag;
    pEntry->m_oidObject = oidObject;
    pEntry->m_nHash = CExoHash::Hash(sLowerTag.CStr(), (unsigned int)-1);

    unsigned long nIndex = m_nTagLookupSize;
    while (nIndex > 0)
    {
        if (pEntry->m_nHash >= m_pTagLookup[nIndex - 1]->m_nHash)
        {
            if (pEntry->m_nHash <= m_pTagLookup[nIndex - 1]->m_nHash)
            {
                pEntry->m_nHash++;
                for (; nIndex < m_nTagLookupSize; nIndex++)
                {
                    if (!m_pTagLookup[nIndex + 1] || pEntry->m_nHash != m_pTagLookup[nIndex + 1]->m_nHash)
                    {
                        break;
                    }
                    m_pTagLookup[nIndex] = m_pTagLookup[nIndex + 1];
                    pEntry->m_nHash++;
                }
            }
            break;
        }
        m_pTagLookup[nIndex] = m_pTagLookup[nIndex - 1];
        nIndex--;
    }
    m_pTagLookup[nIndex] = pEntry;
    m_nTagLookupSize++;
}

// PC 0x0042D270
void CCampaign::ClearTagLookup()
{
    if (m_pTagLookup)
    {
        for (int nIndex = m_nTagLookupSize - 1; nIndex >= 0; nIndex--)
        {
            delete m_pTagLookup[nIndex];
        }
        delete[] m_pTagLookup;
        m_pTagLookup = NULL;
    }
    m_nTagLookupSize = 0;
    m_nTagLookupAllocated = 0;
}

// PC 0x00424710
unsigned long CCampaign::FindObjectInTagLookup(const CExoString& sTag, unsigned long nNth, int nObjectType)
{
    if (sTag.IsEmpty())
    {
        return OBJECT_INVALID;
    }

    unsigned long nHash = CExoHash::Hash(sTag.CStr(), (unsigned int)-1);
    unsigned long nLow = 0;
    unsigned long nHigh = m_nTagLookupSize;
    while (nHigh > nLow)
    {
        unsigned long nMiddle = (nLow + nHigh) >> 1;
        if (m_pTagLookup[nMiddle]->m_nHash > nHash)
        {
            nHigh = nMiddle;
        }
        else if (m_pTagLookup[nMiddle]->m_nHash < nHash)
        {
            nLow = nMiddle + 1;
        }
        else
        {
            if (m_pTagLookup[nMiddle]->m_sTag == sTag)
            {
                if (nObjectType)
                {
                    CObjectId oidObject(m_pTagLookup[nMiddle]->m_oidObject);
                    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
                    if (pObject && pObject->GetId().GetObjectType() == (unsigned long)nObjectType)
                    {
                        if (!nNth)
                        {
                            return m_pTagLookup[nMiddle]->m_oidObject;
                        }
                        nNth--;
                    }
                }
                else
                {
                    if (!nNth)
                    {
                        return m_pTagLookup[nMiddle]->m_oidObject;
                    }
                    nNth--;
                }
            }
            for (nMiddle++, nHash++; nMiddle < m_nTagLookupSize; nMiddle++, nHash++)
            {
                if (m_pTagLookup[nMiddle]->m_nHash != nHash)
                {
                    return OBJECT_INVALID;
                }
                if (m_pTagLookup[nMiddle]->m_sTag == sTag)
                {
                    if (nObjectType)
                    {
                        CObjectId oidObject(m_pTagLookup[nMiddle]->m_oidObject);
                        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
                        if (pObject && pObject->GetId().GetObjectType() == (unsigned long)nObjectType)
                        {
                            if (!nNth)
                            {
                                return m_pTagLookup[nMiddle]->m_oidObject;
                            }
                            nNth--;
                        }
                    }
                    else
                    {
                        if (!nNth)
                        {
                            return m_pTagLookup[nMiddle]->m_oidObject;
                        }
                        nNth--;
                    }
                }
            }
            return OBJECT_INVALID;
        }
    }
    return OBJECT_INVALID;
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

// PC 0x0042A3B0
void CCampaign::StartCutscene(CObjectId oidConversationOwner, BOOL bConversation, BOOL bScript, float fSnapAngle, float fSnapRange, BOOL bEnableInput)
{
    m_pConversationObject = GetGameObject(oidConversationOwner);
    g_pAppBase->GetCampaign()->GetPlayerCreature()->ResetPhysicalStates();
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))
    {
        CGuiManager::m_MouseInfo.HideMouseCursor();
    }

    // Turn the camera toward the snap angle when it looks too far away from it
    if (fSnapAngle != -1.0f && fSnapRange != -1.0f)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        Vector vToCamera = normalize(m_pCamera->GetPosition() - pPlayer->m_cPositional.GetPosition());
        float fAngle = fSnapAngle * DEG_TO_RAD;
        Vector vSnap = normalize(Vector((float)cos(fAngle), (float)sin(fAngle), 0.0f));
        float fDifference = (float)(acos(vToCamera * vSnap) * RAD_TO_DEG);
        if (fabs(fDifference) >= fSnapRange * 0.5f)
        {
            CPlayerCreature* pCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
            vSnap *= fastmag(m_pCamera->GetPosition() - pCreature->m_cPositional.GetPosition());
            CPlayerCreature* pCenterCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
            Vector vCamera = vSnap + pCenterCreature->m_cPositional.GetPosition();
            if (m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
            {
                vCamera.m_fZ = ((CCameraKingdom*)m_pCamera->GetBehavior(-1))->GetDesiredCameraHeight(vCamera, FALSE);
            }
            else if (g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vCamera, FALSE, FALSE) == -9.0f)
            {
                vCamera.m_fZ = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition.m_fZ + 1.3f;
            }
            else
            {
                vCamera.m_fZ = m_pCamera->GetPosition().m_fZ;
            }
            CPlayerCreature* pPlayerCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
            Vector vDirection = pPlayerCreature->m_cPositional.GetPosition() - vCamera;
            m_pCamera->SetPosition(vCamera);
            m_pCamera->SetOrientation(YawPitchRoll(Yaw(normalize(vDirection)), 90.0f, 0.0f));
        }
    }
    GetPlayerCreature()->SetCameraBehavior(BEHAVIOUR_TYPE_CUTSCENE_CAMERA, NULL);
    GetPlayerCreature()->SetStatus(STATUS_FOCUS_MODE, FALSE, OBJECT_INVALID, 2.0f);
    GetPlayerCreature()->SetStatus(STATUS_HEALING, FALSE, OBJECT_INVALID, 2.0f);
    if (m_nHexGridSize <= 0)
    {
        GetPlayerCreature()->StopHeartbeatFeedback();
        m_fViewAngle = m_pCamera->GetViewAngle();
        GetPlayerCreature()->RemoveBreadcrumbs();
        if (!bConversation && !bEnableInput)
        {
            m_pCutsceneInput = new CInputTypeManager(INPUT_TYPE_GUI);
            GetPlayerCreature()->SetStatus(STATUS_NO_PLAYER_MOVE, FALSE, OBJECT_INVALID, 2.0f);
            CCombatInput* pCombatInput = g_pAppBase->GetCombat()->m_pCombatInput;
            pCombatInput->m_nMoveX = 0;
            pCombatInput->m_nMoveY = 0;
            g_pAppBase->EnableCombatInput(FALSE);
        }
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        pPlayer->ClearAllActions();
//
//
//
        char* pBreadcrumbs = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pPlayerControl;
        if (pBreadcrumbs)
        {
            *(int*)(pBreadcrumbs + 160) = TRUE;
        }
        g_pAppBase->GetCampaign()->GetPlayerCreature()->ClearPassiveSelection(TRUE);
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
        }
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY))
        {
            EXOWARNING(FALSE, "Why is this panel up without setting the cutscene counter?");
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONVERSATION_ENTRY);
        }
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONVERSATION_ENTRY, 0);
        if (!bEnableInput)
        {
            CGuiPanel* pPanel = g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
            pPanel->SetWantsInput(TRUE);
//
        }
        if (!bConversation)
        {
            CPanelConversationEntry* pEntry = (CPanelConversationEntry*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
            pEntry->SetPanelSize(CPanelConversationEntry::PANEL_SIZE_MEDIUM, 0.25f);
        }
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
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
            EXOWARNING(FALSE, "Why is this panel up without setting the cutscene counter?");
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONVERSATION_REPLY);
        }
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONVERSATION_REPLY, 0);
        if (!bEnableInput)
        {
            CGuiPanel* pPanel = g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
            pPanel->SetWantsInput(TRUE);
//
        }
        if (!bConversation)
        {
            CPanelConversationReply* pReply = (CPanelConversationReply*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY);
            pReply->SetPanelSize((CPanelConversationReply::ePanelSize)1, 0.25f);
        }

        if (g_pAppBase->m_oidFocusCreature != CObjectId::INVALID_ID)
        {
            g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
        }
        g_pAppBase->GetGuiManager()->ShowAllInGameGUIs(FALSE, CUTSCENE_HIDE_REASON);
        CFloatyManager().ShowAllElements(FALSE, CUTSCENE_HIDE_REASON);
        if (g_pAppBase->GetCampaign()->GetActiveArea()->GetTag() != "j04_city_core")
        {
            AurSetGobLODEnabled(false);
        }
        AurSetRimLightFadeEnabled(false);
    }
    m_nHexGridSize++;
    if (bScript)
    {
        m_nScriptCutscenes++;
    }
    if (bConversation)
    {
        if (!m_nConversationCutscenes)
        {
            CPanelConversationEntry* pEntry = (CPanelConversationEntry*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
            pEntry->SetPanelSize(CPanelConversationEntry::PANEL_SIZE_LARGE, 0.25f);
            CPanelConversationReply* pReply = (CPanelConversationReply*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY);
            pReply->SetPanelSize((CPanelConversationReply::ePanelSize)2, 0.25f);
            CConversation::ModifyNonConversationGUIs(FALSE);
        }
        m_nConversationCutscenes++;
    }

    if (m_pStuntModelManager == NULL)
    {
        m_pStuntModelManager = new CCutsceneStuntModelManager();
    }
    else
    {
        m_pStuntModelManager->Clean(m_pConversationObject);
    }
    GetPlayerCreature()->SetStatus(STATUS_ALIGNMENT_CHANGED, FALSE, OBJECT_INVALID, 2.0f);
    GetCutsceneCameraBehavior()->m_fViewAngle = m_fViewAngle;
    GetActiveArea()->ShowAllGroundPiles(FALSE);
    int nCreatures = GetListSize(m_oidActiveArea.GetArea(), OBJECT_TYPE_CREATURE, TRUE) + GetListSize(m_oidActiveArea.GetArea(), OBJECT_TYPE_CREATURE, FALSE);
    for (int nIndex = 0; nIndex < nCreatures; nIndex++)
    {
        CCreature* pCreature = GetTotalCreature(nIndex);
        if (pCreature)
        {
            pCreature->GetCGameObject_SoundSource()->DisableSoundSet(31);
            if (pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->EnableControllingFrom("headbone", true);
                if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->EnableControllingFrom("headbone", true);
                }
            }
        }
    }

    if (GetPlayerCreature()->GetAnimBase() && GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->EnableControllingFrom("headbone", true);
        if (GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->EnableControllingFrom("headbone", true);
        }
    }
}

// PC 0x0042AE90
void CCampaign::EndCutscene(BOOL bClearActions, BOOL bConversation, BOOL bKeepCamera)
{
    if (m_nHexGridSize <= 0)
    {
        return;
    }

    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE) &&
        !g_pAppBase->GetGuiManager()->GetPanel(PANEL_RESERVED20) &&
        !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION) &&
        !g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_SPECIAL_SELECT))
    {
        CGuiManager::m_MouseInfo.HideMouseCursor();
    }

    if (bClearActions && m_nConversationCutscenes > 0)
    {
        m_nConversationCutscenes--;
    }

    CPanelConversationEntry* pEntry = (CPanelConversationEntry*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
    CPanelConversationReply* pReply = (CPanelConversationReply*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY);
    if (m_nHexGridSize == 1)
    {
        m_nConversationCutscenes = 0;
        pEntry->SetPanelSize(CPanelConversationEntry::PANEL_SIZE_SMALL, 0.25f);
        pReply->SetPanelSize(CPanelConversationReply::PANEL_SIZE_SMALL, 0.25f);
        CConversation::ModifyNonConversationGUIs(TRUE);
        GetActiveArea()->ShowAllGroundPiles(TRUE);
    }
    else if (!m_nConversationCutscenes)
    {
        pEntry->SetPanelSize(CPanelConversationEntry::PANEL_SIZE_MEDIUM, 0.25f);
        pReply->SetPanelSize((CPanelConversationReply::ePanelSize)1, 0.25f);
    }

    if (bConversation)
    {
        m_nScriptCutscenes--;
    }

    CutsceneUnloadAnimatedCamera();
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    if (pCampaign->m_pStuntModelManager)
    {
        pCampaign->m_pStuntModelManager->Clean(pCampaign->m_pConversationObject);
    }

    if (m_nHexGridSize > 1)
    {
        m_nHexGridSize--;
        return;
    }

    AurSetGobLODEnabled(true);
    AurSetRimLightFadeEnabled(true);
    g_pAppBase->GetGuiManager()->ShowAllInGameGUIs(TRUE, CUTSCENE_HIDE_REASON);
    CFloatyManager().ShowAllElements(TRUE, CUTSCENE_HIDE_REASON);
    if (!bKeepCamera)
    {
        GetPlayerCreature()->GetCamTransitionManager()->m_bRestorePosition = 0;
    }
    GetPlayerCreature()->RestoreDefRoomCameraBehavior();
    m_pCamera->SetViewAngle(m_fViewAngle);
    if (m_pCutsceneInput)
    {
        delete m_pCutsceneInput;
    }
    m_pCutsceneInput = NULL;
    g_pAppBase->EnableCombatInput(TRUE);

    char* pBreadcrumbs = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pPlayerControl;
    if (pBreadcrumbs)
    {
        *(int*)(pBreadcrumbs + 160) = FALSE;
    }
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONVERSATION_ENTRY);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONVERSATION_REPLY);
    m_nHexGridSize = 0;
    g_pAppBase->ResetIdleTime();
    GetPlayerCreature()->UpdateHeartbeatFeedback();
    GetPlayerCreature()->SetStatus(STATUS_ALIGNMENT_CHANGED, TRUE, OBJECT_INVALID, 2.0f);

    int nCreatures = GetTotalCreatureCount();
    for (int nIndex = 0; nIndex < nCreatures; nIndex++)
    {
        CCreature* pCreature = GetTotalCreature(nIndex);
        if (pCreature)
        {
            pCreature->GetCGameObject_SoundSource()->DisableSoundSet(-1);
            if (pCreature->GetCombatState() && !pCreature->IsLarge() && pCreature->GetAnimBase() &&
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->EnableControllingFrom("headbone", false);
                if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->EnableControllingFrom("headbone", false);
                }
            }
        }
    }

    if (GetPlayerCreature()->GetCombatState() && GetPlayerCreature()->GetAnimBase() &&
        GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->EnableControllingFrom("headbone", false);
        if (GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetPlayerCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->EnableControllingFrom("headbone", false);
        }
    }
}

// PC 0x004248E0
CCutsceneCamera* CCampaign::GetCutsceneCameraBehavior()
{
    if (GetPlayerCreature())
    {
        return (CCutsceneCamera*)GetPlayerCreature()->GetCamTransitionManager()->m_pDialogCamera;
    }
    return NULL;
}

// PC 0x00424920
void CCampaign::CutsceneUnloadAnimatedCamera()
{
    if (m_pAnimatedCamera)
    {
        if (m_bAnimatedCameraPausedConversation && m_pConversationObject)
        {
            CGameObject_AI* pAI = m_pConversationObject->GetCGameObject_AI();
            pAI->m_bInConversation -= min(pAI->m_bInConversation, 1);
        }
        m_pCamera->AttachToObject(NULL, NULL, 0, 3);
        m_pAnimatedCamera->DisableInCutscene();
        delete m_pAnimatedCamera;
        m_pAnimatedCamera = NULL;
        m_pAnimatedCameraHook = NULL;
        GetPlayerCreature()->SetCameraBehavior(BEHAVIOUR_TYPE_CUTSCENE_CAMERA, NULL);
    }
}

// PC 0x004249D0
void CCampaign::CutscenePauseConversation()
{
    CGameObject* pObject = m_pConversationObject;
    if (pObject)
    {
        if (pObject->GetConversationOwner() == m_pConversationObject->GetId().GetId())
        {
            if (m_pConversationObject->GetCGameObject_AI()->m_bInConversation > 0)
            {
                CGameObject_AI* pAI = m_pConversationObject->GetCGameObject_AI();
                pAI->m_bInConversation++;
            }
            else
            {
                m_pConversationObject->GetCGameObject_AI()->m_bInConversation = TRUE;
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

// PC 0x0042B3C0
void CCampaign::CutsceneCameraAnimation(CExoString& sModel, CExoString& sAnimation, float fFOV, bool bLoopingAnimation, bool bPauseConversation)
{
    if (m_nHexGridSize <= 0)
    {
        return;
    }

    if (!m_pAnimatedCamera && sModel != "")
    {
        m_pAnimatedCamera = NewCAurObject(sModel.CStr(), "", NULL, NULL, NULL);
        EXOASSERTMSG(m_pAnimatedCamera, "CCampaign:CutsceneCameraAnimation could not load animated camera model.");
        m_pAnimatedCamera->RegisterStringCallBack(CutsceneCameraScriptEvent, "*", this, 10.0f, true);
    }
    else if (m_pAnimatedCamera && sModel != m_sAnimatedCameraModel)
    {
        if (m_bAnimatedCameraPausedConversation)
        {
            m_bAnimatedCameraPausedConversation = FALSE;
            if (m_pConversationObject)
            {
                CGameObject_AI* pAI = m_pConversationObject->GetCGameObject_AI();
                pAI->m_bInConversation -= min(pAI->m_bInConversation, 1);
            }
        }
        if (m_pAnimatedCamera)
        {
            delete m_pAnimatedCamera;
        }
        m_pAnimatedCamera = NewCAurObject(sModel.CStr(), "", NULL, NULL, NULL);
//
//
//
//
        EXOASSERTMSG(m_pAnimatedCamera, "CCampaign:CutsceneCameraAnimation could not load animated camera model.");
        m_pAnimatedCamera->RegisterStringCallBack(CutsceneCameraScriptEvent, "*", this, 10.0f, true);
    }

    if (m_pConversationObject && bPauseConversation)
    {
        m_bAnimatedCameraPausedConversation = TRUE;
        CutscenePauseConversation();
    }

    m_pAnimatedCamera->AttachToScene(g_pScene, 3);
    m_pAnimatedCamera->SetPosition(Vector(0.0f, 0.0f, 0.0f));
    m_pAnimatedCamera->SetOrientation(YawPitchRoll(-Yaw(m_pAnimatedCamera->GetOrientation()),
                                                   -Pitch(m_pAnimatedCamera->GetOrientation()),
                                                   Roll(m_pAnimatedCamera->GetOrientation())));
    m_pCamera->AttachToObject(m_pAnimatedCamera, "camerahook", 0, 3);
    m_pAnimatedCameraHook = m_pAnimatedCamera->GetPart("fov");
    m_pAnimatedCamera->EnableAlwaysRender();
    m_pAnimatedCamera->EnableInCutscene();

    float fStart = 0.0f;
    m_pAnimatedCamera->GetAnimation(sAnimation.CStr(), &fStart, &m_fAnimatedCameraTime);
    m_fAnimatedCameraTime -= 0.00033333333f;
    if (m_fAnimatedCameraTime < 0.0f)
    {
        m_fAnimatedCameraTime = 0.0f;
    }
    else if (bLoopingAnimation)
    {
        m_fAnimatedCameraTime = FLT_MAX;
    }

    if (bLoopingAnimation)
    {
        m_pAnimatedCamera->PlayAnimation(sAnimation.CStr(), 1.0f, Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f, -1.0f, NULL);
    }
    else
    {
        m_pAnimatedCamera->PlayAnimation(sAnimation.CStr(), 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f, -1.0f, NULL);
    }

    if (fFOV > 0.0f)
    {
        m_pCamera->SetViewAngle(fFOV);
    }
}

// PC 0x00424A40
void CCampaign::CutsceneStuntModelAnimation(CObjectId& oidTarget, CExoString& sModel, CExoString& sAnimation, bool bLoopingAnimation, bool bMoveToOrigin, bool bPauseConversation, float fTargetScale)
{
    m_pStuntModelManager->AddStuntModel(oidTarget, sModel, sAnimation, m_pConversationObject, bLoopingAnimation, bMoveToOrigin, bPauseConversation, fTargetScale);
}

// PC 0x00424A80
unsigned __int64 CCampaign::GetPlayedTime()
{
    return m_nTimePlayed - m_nStartTime + g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
}

// PC 0x00424AB0
void CCampaign::GetFormattedPlayedTime(unsigned long* pHours, unsigned long* pMinutes, unsigned long* pSeconds)
{
    unsigned int nSeconds = (unsigned int)(GetPlayedTime() / 1000000);
    unsigned int nHours = nSeconds / CWorldTimer::SECONDS_IN_HOUR;
    unsigned int nMinutes = nSeconds % CWorldTimer::SECONDS_IN_HOUR / CWorldTimer::SECONDS_IN_MINUTE;
    nSeconds = nSeconds % CWorldTimer::SECONDS_IN_HOUR % CWorldTimer::SECONDS_IN_MINUTE;
    if (pHours)
    {
        *pHours = nHours;
    }
    if (pMinutes)
    {
        *pMinutes = nMinutes;
    }
    if (pSeconds)
    {
        *pSeconds = nSeconds;
    }
}

// PC 0x00424B30
BOOL CCampaign::SaveGameExists(const wchar_t* sName)
{
    CExoString sFileName;
    char sMultiByteName[128];
    sMultiByteName[WideCharToMultiByte(CP_UTF8, 0, sName, wcslen(sName), sMultiByteName, 128, NULL, NULL)] = 0;
    sFileName.Format("SAVE:%s\\save.sac", sMultiByteName);
    CExoFile cFile(sFileName, RESTYPE_INVALID, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
    return cFile.FileOpened();
}

// Empty in this build
void CCampaign::GetSavedGameImage(BOOL bFullScreen, BOOL bNow)
{
}

// PC 0x0042B750
void CCampaign::StartPlayerIsDeadTimer()
{
    Vector vColor(0.0f, 0.0f, 0.0f);
    m_bPlayerIsDeadTimer = TRUE;
    m_nPlayerIsDeadTime = g_nCurrentUpdate + 63;
    g_pAppBase->GetCampaign()->StartCutscene(CObjectId::INVALID_OID, TRUE, FALSE, -1.0f, -1.0f, FALSE);
    g_pAppBase->GetGuiManager()->SetFade(FALSE, 0.5f, 1.5f, vColor);
}

// PC 0x0042B800
CGameEffect* CCampaign::Create2DAEffectByAnimation(int nAnimation, int nStyle)
{
    int n2DAEffect = g_pAppBase->GetCombat()->GetMove2DAEffect(nAnimation, nStyle);
    CGameEffect* pEffect;
    if (n2DAEffect > 0)
    {
        pEffect = Create2DAEffect(n2DAEffect, g_pAppBase->GetCombat()->GetMoveEffectParameter(nAnimation, nStyle));
        if (pEffect->GetDurationType())
        {
            pEffect->SetDuration(g_pAppBase->GetCombat()->GetMoveEffectDuration(nAnimation, nStyle));
        }
        pEffect->m_nSpellId = nStyle;
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | 0x08;
        pEffect->SetUnblockable(g_pAppBase->GetCombat()->GetMoveUnblockable(nAnimation, nStyle));
    }
    else
    {
        pEffect = NULL;
    }
    return pEffect;
}

// PC 0x00424C30
CGameEffect* CCampaign::Create2DAEffect(int n2DAEffect, int nRowIndex)
{
    CGameEffect* pEffect = NULL;
    if (n2DAEffect > 0)
    {
        pEffect = new CGameEffect(TRUE);
    C2DA* pEffects = g_pRules->Get2DArrays()->Get2DA(TWODA_EFFECTS);
    int n2DA = 0;
    pEffects->GetINTEntry(n2DAEffect, "2DA", &n2DA);
    pEffect->m_n2DAEffect = n2DA;
    int nRow = 0;
    pEffects->GetINTEntry(n2DAEffect, "Row", &nRow);
    if (nRow > 0)
    {
        pEffect->m_nRowIndex = nRow;
        pEffect->SetInteger(0, nRowIndex);
    }
    else
    {
        pEffect->m_nRowIndex = nRowIndex;
    }
    int nEffectId = 0;
    pEffects->GetINTEntry(n2DAEffect, "EffectID", &nEffectId);
    pEffect->m_nType = (unsigned short)nEffectId;
    if (nEffectId == HANDLER_TRANSFORMATION || n2DAEffect == EFFECT_2DA_TIME_STOP)
    {
        pEffect->m_bScripted = TRUE;
    }
    int nDurationType = 0;
    pEffects->GetINTEntry(n2DAEffect, "DurationType", &nDurationType);
    pEffect->SetDurationType((unsigned short)nDurationType);
}
return pEffect;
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

// PC 0x00424E10
float CCampaign::GetCurrentFXFloatValue(int nIndex)
{
    float fValue0;
    float fValue1;
    float fValue2;
    float fValue3;

    switch (nIndex)
    {
    case ENGINEANIMATION_TYPE_ACCUMULATION_RATIO:
        return g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetAccumulationRatio();
    case ENGINEANIMATION_TYPE_FOG_NEAR:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fValue0, fValue1);
        return fValue0;
    case ENGINEANIMATION_TYPE_FOG_FAR:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fValue0, fValue1);
                return fValue0;
    case ENGINEANIMATION_TYPE_OCEAN_FRESNEL:
        return g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanFresnel();
    case ENGINEANIMATION_TYPE_OCEAN_HEIGHT:
        return g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanPlaneHeight();
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue0, fValue1, fValue2, fValue3);
        return fValue0;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue0, fValue1, fValue2, fValue3);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue0, fValue1, fValue2, fValue3);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue0, fValue1, fValue2, fValue3);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue0, fValue1, fValue2, fValue3);
        return fValue0;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue0, fValue1, fValue2, fValue3);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue0, fValue1, fValue2, fValue3);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue0, fValue1, fValue2, fValue3);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue0, fValue1, fValue2, fValue3);
        return fValue0;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue0, fValue1, fValue2, fValue3);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue0, fValue1, fValue2, fValue3);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue0, fValue1, fValue2, fValue3);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue0, fValue1, fValue2, fValue3);
        return fValue0;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue0, fValue1, fValue2, fValue3);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue0, fValue1, fValue2, fValue3);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue0, fValue1, fValue2, fValue3);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue0, fValue1, fValue2, fValue3);
        return fValue0;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue0, fValue1, fValue2, fValue3);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue0, fValue1, fValue2, fValue3);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue0, fValue1, fValue2, fValue3);
        return fValue3;
    case ENGINEANIMATION_TYPE_PIXEL_FLARE_MAX_SCALE:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&fValue0, &fValue1, &fValue2, &fValue3);
        return fValue3;
    default:
        EXOWARNING(FALSE, "Possible invalid Float Identifier in CAnimateFloat!");
        return 0.0f;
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

// PC 0x00425490
Vector CCampaign::GetCurrentFXVectorValue(int nIndex)
{
    Vector vValue(0.0f, 0.0f, 0.0f);
    float fMaxScale;

    switch (nIndex)
    {
    case ENGINEANIMATION_TYPE_FOG_COLOUR:
        vValue = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogColor();
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_CLIP:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanClip(vValue.m_fX, vValue.m_fY);
        break;
    case ENGINEANIMATION_TYPE_PIXEL_FLARE_THRESHOLD:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&vValue.m_fX, &vValue.m_fY, &vValue.m_fZ, &fMaxScale);
        break;
    case ENGINEANIMATION_TYPE_WIND_DIRECTION:
        vValue = AurGetGlobalWind();
        break;
    case ENGINEANIMATION_TYPE_WIND_VARIATION:
        vValue = AurGetGlobalWindVariation();
        break;
    default:
        EXOWARNING(FALSE, "Possible invalid Float Identifier in CAnimateVector!");
        break;
    }
    return vValue;
}

// PC 0x004255F0
void CCampaign::StoreFXStates()
{
    int nIndex;
    for (nIndex = 0; nIndex < CAMPAIGN_NUM_FX_FLOATS; nIndex++)
    {
        m_pFXFloats[nIndex] = GetCurrentFXFloatValue(nIndex);
    }
    for (nIndex = 0; nIndex < CAMPAIGN_NUM_FX_VECTORS; nIndex++)
    {
        m_pFXVectors[nIndex] = GetCurrentFXVectorValue(nIndex);
    }
}

// PC 0x00425660
void CCampaign::RestoreFXStates(float fTime, int nBlendType)
{
    unsigned short nIndex;
    for (nIndex = 0; nIndex < CAMPAIGN_NUM_FX_FLOATS; nIndex++)
    {
        if (m_pFXFloats[nIndex] != GetCurrentFXFloatValue(nIndex))
        {
            (new CAnimateFloat(nIndex, m_pFXFloats[nIndex], fTime, nBlendType))->AddToCurrentArea();
        }
    }
    for (nIndex = 0; nIndex < CAMPAIGN_NUM_FX_VECTORS; nIndex++)
    {
        if (GetCurrentFXVectorValue(nIndex) != m_pFXVectors[nIndex])
        {
            (new CAnimateVector(nIndex, m_pFXVectors[nIndex], fTime, nBlendType))->AddToCurrentArea();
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

// PC 0x00425780
void CCampaign::CutsceneCamExecuteScriptEvent(char* sEvent)
{
    CExoString sScript(sEvent);
    if (m_nHexGridSize <= 0 || sScript.Find("script_") == -1)
    {
        return;
    }
    sScript = sScript.SubString(sScript.Find('_') + 1, -1);
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = pVirtualMachine->RunScript(&sScript, GetActiveArea()->GetId().GetId(), TRUE);
    EXOASSERTMSG(bResult, (CExoString("Bad script ") + sScript).CStr());
}

// PC 0x00425930
void CCampaign::CutscenePropLoad(CResRef& cResRef, CExoString& sPropTag)
{
    m_pStuntModelManager->LoadProp(cResRef, sPropTag);
}

// PC 0x00425940
void CCampaign::CutscenePropUnload(CExoString& sPropTag)
{
    m_pStuntModelManager->UnloadProp(sPropTag);
}

// PC 0x00425950
void CCampaign::CutscenePropAttach(CExoString& sPropTag, CExoString& sAttachTarget, CExoString& sPart)
{
    m_pStuntModelManager->AttachProp(sPropTag, sAttachTarget, sPart);
}

// PC 0x00425960
void CCampaign::CutscenePropDetach(CExoString& sPropTag)
{
    m_pStuntModelManager->DetachProp(sPropTag);
}

// PC 0x00425970
void CCampaign::CutscenePropSetPosition(CExoString& sPropTag, Vector vPosition)
{
    m_pStuntModelManager->SetPropPosition(sPropTag, vPosition);
}

// Dead code: not in the PC executable
void CCampaign::CutscenePropSetOrientation(CExoString& sPropTag, Vector vOrientation)
{
    m_pStuntModelManager->SetPropOrientation(sPropTag, vOrientation);
}

// PC 0x004259A0
void CCampaign::CutscenePropSetOrientation(CExoString& sPropTag, const Quaternion& qOrientation)
{
    m_pStuntModelManager->SetPropOrientation(sPropTag, qOrientation);
}

// PC 0x004259B0
void CCampaign::CutscenePropPlayAnimation(CExoString& sPropTag, CExoString& sAnimation, BOOL bLooping)
{
    m_pStuntModelManager->PlayPropAnimation(sPropTag, sAnimation, bLooping);
}

// PC 0x0042D2E0
void CCampaign::AddConversationString(const CExoLocString& lsSpeaker, CExoLocString lsText, const CResRef& cSoundBank)
{
    if (lsText.IsEmpty())
    {
        return;
    }
    lsText.SetTlkFlags(0);
    BOOL bFound = FALSE;
    int nEntry = 0;
    if (lsSpeaker.GetStringRef() == TUTORIAL_SPEAKER_STRREF)
    {
        bFound = FALSE;
        while (nEntry < m_aConversationHistory.GetSize() && !bFound)
        {
            CConversationHistoryElement* pHistory = m_aConversationHistory[nEntry];
            bFound = pHistory->m_lsSpeaker.GetStringRef() == TUTORIAL_SPEAKER_STRREF && pHistory->m_lsText.m_dwStringRef == lsText.m_dwStringRef;
            nEntry++;
        }
    }
    if (bFound)
    {
        return;
    }
    if (m_aConversationHistory.GetSize() >= CAMPAIGN_MAX_CONVERSATION_HISTORY)
    {
        m_aConversationHistory[m_nConversationHistoryStart]->m_lsSpeaker = lsSpeaker;
        m_aConversationHistory[m_nConversationHistoryStart]->m_lsText = lsText;
        m_aConversationHistory[m_nConversationHistoryStart]->m_cSoundBank = cSoundBank;
        m_nConversationHistoryStart = (m_nConversationHistoryStart + 1) % CAMPAIGN_MAX_CONVERSATION_HISTORY;
    }
    else
    {
        CConversationHistoryElement* pEntry = new CConversationHistoryElement;
        pEntry->m_lsSpeaker = lsSpeaker;
        pEntry->m_lsText = lsText;
        pEntry->m_cSoundBank = cSoundBank;
        m_aConversationHistory.Add(pEntry);
    }
}

// PC 0x0042B8F0
void CCampaign::CutsceneEnableAllTriggers(BOOL bEnable)
{
    if (bEnable == TRUE)
    {
        while (m_lDisabledTriggers.GetHeadPos() != NULL)
        {
            CObjectId* pId = (CObjectId*)m_lDisabledTriggers.RemoveHead();
            CGameObject* pObject = GetGameObject(*pId);
            if (pObject)
            {
                pObject->m_aBitArray[0] |= 1;
            }
            delete pId;
        }
        return;
    }

    unsigned long nIterator = 0;
    CGameObject* pTrigger = GetFirst(m_oidActiveArea.GetIndex(), OBJECT_TYPE_TRIGGER, nIterator);
    if (pTrigger && pTrigger->IsActive())
    {
        CObjectId* pId = new CObjectId;
        *pId = pTrigger->GetId();
        m_lDisabledTriggers.AddTail(pId);
        pTrigger->m_aBitArray[0] &= ~1;
    }
    for (pTrigger = GetNext(m_oidActiveArea.GetIndex(), OBJECT_TYPE_TRIGGER, nIterator); pTrigger;
         pTrigger = GetNext(m_oidActiveArea.GetIndex(), OBJECT_TYPE_TRIGGER, nIterator))
    {
        if (pTrigger->IsActive())
        {
            CObjectId* pId = new CObjectId;
            *pId = pTrigger->GetId();
            m_lDisabledTriggers.AddTail(pId);
            pTrigger->m_aBitArray[0] &= ~1;
        }
    }
}

// PC 0x00425A40
void CCampaign::SetPendingNewArea(const CExoString& sAreaTag, const CExoString& sWayPoint)
{
    
    CPlayerCreature* pPlayer = GetPlayerCreature();
    if (pPlayer && !pPlayer->GetStatus(STATUS_STUNNED) && !pPlayer->GetStatus(STATUS_KNOCKED_DOWN))
    {
        m_sPendingAreaTag = sAreaTag;
        m_sPendingWayPoint = sWayPoint;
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

// PC 0x0042D530
BOOL CCampaign::PolymorphPlayerToHenchman(int nHenchman)
{
    if (nHenchman == -1)
    {
        if (GetPlayerCreature()->m_bPolymorphed)
        {
            CExoString sPlayerFile("polyplayer");
            if (!ImportPlayer(sPlayerFile, -1))
            {
                EXOASSERTMSG(FALSE, "Failed to import the player when polymorphing back to player!");
                return FALSE;
            }
            GetPlayerCreature()->m_bPolymorphed = FALSE;
            if (GetPlayerCreature()->m_nUnspentStylePoints > 0 && g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
            {
                ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_LEVEL_UP, 0.0f, 0, NULL, -1);
            }
            return TRUE;
        }
    }
    else if (!GetPlayerCreature()->m_bPolymorphed)
    {
        CExoString sPlayerFile("polyplayer");
        if (!ExportPlayer(sPlayerFile))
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
            EXOASSERTMSG(FALSE, "Failed to export the player when polymorphing into a hench!");
            return FALSE;
        }
    }

    CExoString sHenchmanFile("polymorphbase");
    if (!ImportPlayer(sHenchmanFile, nHenchman))
    {
//
//
        EXOASSERTMSG(FALSE, "Failed to import henchman data when polymorphing into a hench!");
        return FALSE;
    }
    CPlayerCreature* pPlayer = GetPlayerCreature();
    if (pPlayer->GetCombatState())
    {
        CCombatAnimation* pCombatAnimation = pPlayer->GetCombatAnimation();
    pCombatAnimation->StartStyleSwitchAnimations(pPlayer->GetCurrentStyle(), pPlayer->GetCurrentStyleLevel(), pPlayer->GetCurrentStyleIndex(), TRUE);
    }
    pPlayer->m_bPolymorphed = TRUE;
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
    {
        ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->RemoveStatus(PLAYER_STATUS_LEVEL_UP);
    }
    return FALSE;
}

// PC 0x0042BA90
BOOL CCampaign::ImportPlayer(CExoString& sFileName, int nPolymorph)
{
    CResStruct cPlayerStruct;
    CExoString sPath;
    CExoString sDirectory;
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Vector vOrientation;
    CObjectId oidPlayer;

    sDirectory.Format("SCRATCH:\\%s\\", CAMPAIGN_INPROGRESS);
    sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sDirectory, RESTYPE_INVALID, FALSE);
    sPath.Format("%s%s", sDirectory.CStr(), sFileName);
    sPath = sPath + ".sav";

    // An exported player comes first, then one the game ships with
    CResGFF* pGFF = new CResGFF();
    if (pGFF->GetFileData(sPath.CStr()))
    {
        delete pGFF;
        pGFF = new CResGFF(RESTYPE_SAV, "SAV ", sFileName);
        if (!pGFF->GetLoaded())
        {
            delete pGFF;
            return FALSE;
        }
    }

    // What the player keeps
    vPosition = GetPlayerCreature()->m_cPositional.GetPosition();
    vOrientation = GetPlayerCreature()->m_cPositional.GetOrientation();
    oidPlayer.m_nId = GetPlayerCreature()->GetId().m_nId;
    unsigned long nExperience = GetPlayerCreature()->m_nExperience;
    unsigned char nLevel = GetPlayerCreature()->GetLevel();
    for (int nSlot = 0; nSlot < g_pAppBase->GetCampaign()->GetPlayerCreature()->GetAmulet().GetMaxNumOpenSlots(); nSlot++)
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->MoveGemFromAmuletToInventory(nSlot);
    }
    GetPlayerCreature()->m_lGemRepository.num = 0;
    GetPlayerCreature()->WipeJournal();
    GetPlayerCreature()->Deactivate(FALSE);

    if (!pGFF->GetTopLevelStruct(&cPlayerStruct))
        return FALSE;
    if (!GetPlayerCreature()->Load(pGFF, &cPlayerStruct))
        return FALSE;

    GetPlayerCreature()->SetPosition(vPosition, TRUE);
    GetPlayerCreature()->SetOrientation(vOrientation, TRUE, FALSE, 360.0f);
    GetPlayerCreature()->SetId(oidPlayer);
    GetPlayerCreature()->SetCurrentExperience(nExperience);
    GetPlayerCreature()->m_nLevel = nLevel;
    if (nPolymorph == -1)
    {
        GetPlayerCreature()->SetBody(GetPlayerCreature()->GetBody());
        GetPlayerCreature()->SetMind(GetPlayerCreature()->GetMind());
        GetPlayerCreature()->SetSpirit(GetPlayerCreature()->GetSpirit());
        GetPlayerCreature()->SetHealthBase(GetPlayerCreature()->GetHealthBase());
        GetPlayerCreature()->SetHealth(GetPlayerCreature()->GetHealth(), FALSE);
        GetPlayerCreature()->SetChiBase(GetPlayerCreature()->GetChiBase());
        GetPlayerCreature()->SetChi(GetPlayerCreature()->GetChi(), FALSE);
        GetPlayerCreature()->SetFocusBase(GetPlayerCreature()->GetFocusBase());
        GetPlayerCreature()->SetFocus(GetPlayerCreature()->GetFocusMax());
    }
    else
    {
        C2DA* pPolymorph = new C2DA("polymorph", FALSE);
        pPolymorph->Load2DArray();
        GetPlayerCreature()->SetAppearanceType(pPolymorph->GetINTEntry(nPolymorph, POLYMORPH_COLUMN_APPEARANCE));
        GetPlayerCreature()->SetBody(pPolymorph->GetINTEntry(nPolymorph, POLYMORPH_COLUMN_BODY));
        GetPlayerCreature()->SetMind(pPolymorph->GetINTEntry(nPolymorph, POLYMORPH_COLUMN_MIND));
        GetPlayerCreature()->SetSpirit(pPolymorph->GetINTEntry(nPolymorph, POLYMORPH_COLUMN_SPIRIT));
        GetPlayerCreature()->SetHealthBase((int)(GetPlayerCreature()->GetBody() * 10.0f + 100.0f));
        GetPlayerCreature()->SetHealth(GetPlayerCreature()->GetBody() * 10.0f + 100.0f, TRUE);
        GetPlayerCreature()->SetChiBase((int)(GetPlayerCreature()->GetSpirit() * 10.0f + 100.0f));
        GetPlayerCreature()->SetChi(GetPlayerCreature()->GetSpirit() * 10.0f + 100.0f, TRUE);
        GetPlayerCreature()->SetFocusBase(0);
        GetPlayerCreature()->SetFocus(0);
        GetPlayerCreature()->m_cStyleMapping.m_nCombatStylePoints = 0;

        int nStyle = pPolymorph->GetINTEntry(nPolymorph, POLYMORPH_COLUMN_STYLE);
        int nWeaponStyle = pPolymorph->GetINTEntry(nPolymorph, POLYMORPH_COLUMN_WEAPON_STYLE);
        if (GetPlayerCreature()->GetAppearanceType() == APPEARANCE_POLYMORPH_CHAPTER3 && g_pAppBase->GetCampaign()->GetChapter() == 3)
        {
            nStyle = STYLE_POLYMORPH_CHAPTER3;
        }
        if (nStyle)
        {
            GetPlayerCreature()->AddStyle(nStyle, nLevel);
            GetPlayerCreature()->m_cStyleMapping.m_anStyle[2] = nStyle;
        }

        // The hardest setting gives the henchman more to fight with
        if (g_pAppBase->GetGameOptions()->GetCombatDifficulty() == GAME_DIFFICULTY_JADEMASTER)
        {
            if (GetPlayerCreature()->GetAppearanceType() == APPEARANCE_POLYMORPH_CHAPTER3 && g_pAppBase->GetCampaign()->GetChapter() == 3)
            {
                int nStyles = GetPlayerCreature()->GetStyleList().num;
                for (int i = 0; i < nStyles; i++)
                {
                    CPlayerCreature* pPlayer = GetPlayerCreature();
                    pPlayer->m_lStyles[i]->m_fHealthDamageModifier *= 3.0f;
                }
            }
            unsigned int nHealth = GetPlayerCreature()->GetHealthBase();
            GetPlayerCreature()->SetHealthBase(nHealth * 3);
            nHealth = GetPlayerCreature()->GetHealth();
            GetPlayerCreature()->SetHealth(nHealth * 3, FALSE);
            unsigned int nChi = GetPlayerCreature()->GetChiBase();
            GetPlayerCreature()->SetChiBase(nChi * 2);
            nChi = GetPlayerCreature()->GetChi();
            GetPlayerCreature()->SetChi(nHealth * 2, FALSE);
        }
        if (nWeaponStyle)
        {
            GetPlayerCreature()->AddStyle(nWeaponStyle, nLevel);
            GetPlayerCreature()->m_cStyleMapping.m_anStyle[0] = nWeaponStyle;
        }
        GetPlayerCreature()->SetCurrentStyle(nStyle);
        if (!nStyle || !nWeaponStyle)
        {
            GetPlayerCreature()->RemoveStyle(0);
        }

        GetPlayerCreature()->SetFullName(g_pExoBase->GetTlkTable()->GetSimpleString(pPolymorph->GetINTEntry(nPolymorph, POLYMORPH_COLUMN_NAME), TRUE, 0));
        CExoString sQuest;
        CResRef cQuest;
        for (int nQuest = 0; nQuest < POLYMORPH_NUM_QUESTS; nQuest++)
        {
            pPolymorph->GetCExoStringEntry(nPolymorph, POLYMORPH_COLUMN_QUEST + nQuest, &sQuest);
            cQuest = sQuest;
            GetPlayerCreature()->GetJournal()->AddQuest(cQuest);
        }
        pPolymorph->Unload2DArray();
        delete pPolymorph;
    }

    if (g_pAppBase->GetGuiManager()->GetCombatStyleSelector())
    {
        g_pAppBase->GetGuiManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
    }

    CExoString sSoundSet;
    g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(GetPlayerCreature()->GetAppearanceType(), "DefaultSoundSet", &sSoundSet);
    GetPlayerCreature()->SetSoundSet(sSoundSet);
    GetPlayerCreature()->Activate("");
    if (GetPlayerCreature()->GetCombatState())
    {
        GetPlayerCreature()->RegisterCombatCallbacks();
    }
    delete pGFF;
    return TRUE;
}

// PC 0x00425AA0
BOOL CCampaign::ExportPlayer(CExoString& sFileName)
{
    CResGFF cGFF;
    CExoString sFullName;
    CExoString sPath;
    CResStruct cTopStruct;

    sPath.Format("SCRATCH:\\%s\\", CAMPAIGN_INPROGRESS);
    CExoString sDirectory = g_pExoBase->GetExoAliasList()->ResolveFileName(sPath, RESTYPE_INVALID, FALSE);
    CreateDirectory(sDirectory.CStr(), NULL);
    sFullName.Format("%s%s", sPath.CStr(), sFileName);
    if (!cGFF.CreateGFFFile(&cTopStruct, "SAV "))
    {
        return FALSE;
    }
    if (!GetPlayerCreature()->Save(&cGFF, &cTopStruct))
    {
        return FALSE;
    }
    if (!cGFF.WriteGFFFile(sFullName, RESTYPE_SAV))
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x00425CD0
void CCampaign::StopLastConversationVO(unsigned short nAnimation)
{
    CObjectId oidSpeaker = m_oidLastConversationSpeaker;
    CGameObject* pSpeaker = GetGameObject(oidSpeaker);
    if (pSpeaker && pSpeaker->GetCGameObject_AI())
    {
        CGameObject_AI* pAI = pSpeaker->GetCGameObject_AI();
        pAI->m_cVoiceCue.Stop(TRUE);
        if (pSpeaker->AsCCreature())
        {
            CCreature* pCreature = pSpeaker->AsCCreature();
            BOOL bDead = pCreature->GetStatus(STATUS_STUNNED) || pCreature->GetStatus(STATUS_KNOCKED_DOWN);
            if (!bDead)
            {
                pSpeaker->AsCCreature()->SetAnimation(nAnimation, 1.0f, 0, 0, NULL); }
            pSpeaker->AsCCreature()->StopLipSync();
            if (!bDead)
            {
                if (pSpeaker->GetConversationOwner() == OBJECT_INVALID && pSpeaker->GetTag() == "j00h_wflower")
                {
                    pSpeaker->AsCCreature()->SetEmotion((ECreatureEmotions)0, FALSE, 0.0f);
                }
                else
                {
                    ECreatureEmotions nEmotion = (ECreatureEmotions)pSpeaker->AsCCreature()->m_eEmotion;
                    pSpeaker->AsCCreature()->SetEmotion(nEmotion, FALSE, 0.0f);
                }
            }
        }
    }
    m_oidLastConversationSpeaker = OBJECT_INVALID;
}

//
// PC 0x00425E00
void CCampaign::SetMostRecentSavegame(char* sName)
{
    if (sName)
    {
        RenderSystem::Log("Setting MRU SAVE: %s\n", sName);
        mruSave = sName;
    }
    else
    {
        if (!mruSave.IsEmpty())
        {
            WCHAR sWideName[MAX_PATH];
            MultiByteToWideChar(CP_UTF8, 0, mruSave.CStr(), -1, sWideName, MAX_PATH);
            if (!SaveGameExists(sWideName))
            {
                RenderSystem::Log("Clearing non-existant MRU SAVE: %s\n", mruSave.CStr());
                mruSave = "";
            }
        }
        if (mruSave.IsEmpty())
        {
            CExoString sSearch;
            FILETIME cNewest;
            cNewest.dwLowDateTime = 0;
            cNewest.dwHighDateTime = 0;
            sSearch = g_pExoBase->GetExoAliasList()->ResolveFileName("SAVE:*", RESTYPE_INVALID, FALSE);

            WIN32_FIND_DATA cFindData;
            HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
            if (hFind != INVALID_HANDLE_VALUE)
            {
                do
                {
                    if (cFindData.cFileName[0] != '.' && CompareFileTime(&cFindData.ftCreationTime, &cNewest) > 0)
                    {
                        cNewest = cFindData.ftCreationTime;
                        mruSave = cFindData.cFileName;
                    }
                }
                while (FindNextFile(hFind, &cFindData) == TRUE);
            }
            FindClose(hFind);
            RenderSystem::Log("Found MRU SAVE game: %s\n", mruSave.CStr());
        }
    }

    m_sMostRecentSavePath = mruSave + "\\";
    m_sMostRecentSave = mruSave;
}

// PC 0x00426090
int CCampaign::GetDialogShotConstraintMinLength()
{
    int nLength = 0;
    if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_XCLSUP)
    {
        nLength = DIALOGSHOT_LENGTH_EXTREMECLOSEUP;
    }
    else if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_CLSUP)
    {
        nLength = DIALOGSHOT_LENGTH_CLOSEUP;
    }
    else if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_CLOSE)
    {
        nLength = DIALOGSHOT_LENGTH_CLOSE;
    }
    else if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_MEDCLS)
    {
        nLength = DIALOGSHOT_LENGTH_MEDCLOSE;
    }
    else if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_MED)
    {
        nLength = DIALOGSHOT_LENGTH_MEDIUM;
    }
    else if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_MEDFUL)
    {
        nLength = DIALOGSHOT_LENGTH_MEDFULL;
    }
    else if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_FULL)
    {
        nLength = DIALOGSHOT_LENGTH_FULL;
    }
    else if (m_nDialogShotConstraint & DIALOGSHOT_CONSTRAINT_LONG)
    {
        nLength = DIALOGSHOT_LENGTH_LONG;
    }
    return nLength;
}

//
// PC 0x004260F0
int CCampaign::GetLoadMovieID()
{
    if (m_nAreaTransitionMovie != -1)
    {
        C2DA* pMovies = new C2DA("loadmovie", FALSE);
        if (pMovies)
        {
            if (pMovies->Load2DArray())
            {
                CExoString sMovie;
                CExoString sSecondMovie;
                pMovies->GetCExoStringEntry(m_nAreaTransitionMovie, LOADMOVIE_COLUMN_RESREF, &sMovie);
                g_pAppBase->PlayBlockingMovie(sMovie, sSecondMovie);
            }
            delete pMovies;
        }
        m_nAreaTransitionMovie = -1;
    }
    return m_nAreaTransitionMovie;
}

// PC 0x00426200
void CCampaign::CutsceneWaitOnSoundReady(BOOL bWait)
{
    if (bWait)
    {
        m_bWaitOnSoundReady = TRUE;
        m_nWaitOnSoundReadyTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer() + 2000;
        CGameObject* pObject = m_pConversationObject;
        if (pObject)
        {
            if (pObject->GetConversationOwner() == m_pConversationObject->GetId().GetId())
            {
                if (m_pConversationObject->GetCGameObject_AI()->m_bInConversation > 0)
                {
                    CGameObject_AI* pAI = m_pConversationObject->GetCGameObject_AI();
                    pAI->m_bInConversation++;
                }
                else
                {
                    m_pConversationObject->GetCGameObject_AI()->m_bInConversation = TRUE;
                }
            }
        }
    }
    else if (m_bWaitOnSoundReady && m_pConversationObject)
    {
        m_bWaitOnSoundReady = FALSE;
        CGameObject_AI* pAI = m_pConversationObject->GetCGameObject_AI();
        pAI->m_bInConversation -= min(pAI->m_bInConversation, 1);
    }
}

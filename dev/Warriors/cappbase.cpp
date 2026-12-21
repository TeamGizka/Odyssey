///////////////////////////////////////////////////////////////////////////////
//  cappbase.cpp
//
//  The application: what the game and its screens share.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include "exobase.h"
#include "exoresman.h"
#include "../exosound/exosound.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatinput.h"
#include "cplayercreature.h"
#include "cplayercontrol.h"
#include "ccameracombat.h"
#include "cinputtypemanager.h"
#include "cattractmode.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "cpanelamulet2.h"
#include "controllerrumble.h"
#include "cfloatymanager.h"
#include "canimbase.h"
#include "cgameobject_visualeffects.h"
#include "cpanelplayerstatus.h"
#include "cpanelloadingscreen.h"
#include "cpanelhideload.h"
#include "careamap.h"
#include "carea.h"
#include "cpanelingameloop.h"
#include "cexomovieplayer.h"
#include "crebootinfo.h"
#include "cgameoptions.h"
#include "cobjectstorage.h"
#include "artplaceable.h"
#include "worldtimer.h"
#include "Lti/SettingsSerializer.h"
#include "Lti/RenderSystem.h"
#include "../minigame/cminigame.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurstring.h"
#include "../Aurora/aurrenderdx.h"

// The version of the demo the console left for the reboot
#define DEMO_REBOOT_NONE            2

// The results of ReadCRCFile
#define READ_CRC_FILE_OK            0
#define READ_CRC_FILE_NOT_FOUND     1
#define READ_CRC_FILE_FAILED        2

#define MASTER_SAVE_PREFIX          "Msav"
#define MASTER_SAVE_PREFIX_LENGTH   4

#define CUTSCENE_KEY_LENGTH         32




#define WORLD_TIME_SCALE            1000000

#define STUNNED_SATURATION          0.4f

// How often the rims of the henchmen are looked at behind the load screen
#define HENCHMEN_RIM_INTERVAL       0.5f

#define STATUS_FOCUS                18
#define STATUS_COMBAT_INPUT         5

extern int WindowActive;
extern int g_bBeginScene;
extern int g_bDrawThisFrame;
extern bool g_ShuttingDown;

CExoBase* g_pExoBase = NULL;
CExoResMan* g_pExoResMan = NULL;
int E3 = 0;
int Kiosk = 0;
int CoverMount = 0;
int Preorder = 0;
int gUsingDVD = 0;

bool g_PrevJadeTimeout = false;

static float s_fSepiaSaturation = 0.18f;
static Vector s_vSepiaColor(0.753f, 0.465f, 0.262f);
static Vector s_vFocusColor(1.0f, 1.0f, 1.0f);
static Vector s_vFocusScale(1.0f, 1.0f, 1.0f);
static int s_nDemoReboot = 0;
static float s_fHenchmenRimTime = 0.0f;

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

// PC 0x00409010
void CAppBase::LoadResources()
{
    g_pExoResMan->AddFixedKeyTableFile("HD0:CHITIN");
    g_pExoResMan->AddResourceImageFile("HD0:Data\\global-a", FALSE, 0, TRUE);
}

// PC 0x004090D0
void CAppBase::AttachPlayerCreatureToArea(CAurCamera* pCamera)
{
    CPlayerCreature* pPlayer = GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        if (pPlayer->GetPlayerControl() == NULL)
            pPlayer->SetPlayerControl(new CPlayerControlCamRelative(pPlayer->m_oidSelf, pCamera));
        pPlayer->GetPlayerControl()->SetEnabled(TRUE);
        if (m_pGameInput == NULL)
            m_pGameInput = new CInputTypeManager((eInputType)2);
    }
}

// PC 0x004091B0
unsigned short CAppBase::GetCombatState()
{
    if (m_pCombat)
        return m_pCombat->GetCombatState();
    return 0;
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
    if (GetGuiManager()->m_pPanel100 == NULL)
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
        bInCombatState = m_pCampaign->GetPlayerCreature()->m_nCombatState;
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

// PC 0x00409300
void CAppBase::UpdateGlobalSaturationSetting()
{
    CCampaign* pCampaign = m_pCampaign;
    if (m_bSepiaEffect)
    {
        AurEnableSaturation();
        AurSetSaturationParams(s_vSepiaColor, s_fSepiaSaturation);
    }
    else if (m_oidFocusCreature != CObjectId::INVALID_ID)
    {
        AurEnableSaturation();
        AurSetSaturationParams(s_vFocusColor, 0.0f, s_vFocusScale, STUNNED_SATURATION);
    }
    else if (pCampaign && pCampaign->GetPlayerCreature() && pCampaign->GetPlayerCreature()->GetStatus(STATUS_FOCUS))
    {
        AurEnableSaturation();
        AurSetSaturationParams(s_vFocusColor, 0.0f, s_vFocusScale, STUNNED_SATURATION);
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

// PC 0x004094C0
void CAppBase::SetCombatPaused(int bPaused, int bUnpause)
{
    m_bCombatPaused = bPaused;
    if (GetCampaign()->m_pCamera->GetBehavior(-1))
    {
        if (GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_COMBAT_CAMERA ||
            GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
        {
            if (bPaused)
            {
                ((CAurBehavior*)GetCampaign()->GetPlayerCreature()->m_pCamTransitionManager->m_pCombatCamera)->m_pObject->SetForceAnimate(true);
                GetCampaign()->GetPlayerCreature()->m_pCamTransitionManager->m_pFirstPersonCamera->m_pObject->SetForceAnimate(true);
            }
            else
            {
                ((CAurBehavior*)GetCampaign()->GetPlayerCreature()->m_pCamTransitionManager->m_pCombatCamera)->m_pObject->SetForceAnimate(false);
                GetCampaign()->GetPlayerCreature()->m_pCamTransitionManager->m_pFirstPersonCamera->m_pObject->SetForceAnimate(false);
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

// PC 0x00409600
void CAppBase::SetRebootInfo(CRebootInfo* pRebootInfo, int bImmediate)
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

// PC 0x00409940
int CAppBase::HandlePotentialRebootLoadScreen()
{
    if (m_pRebootInfo)
    {
        switch (m_pRebootInfo->m_nType)
        {
            case REBOOT_TYPE_NEW_GAME:
            case REBOOT_TYPE_LOAD_GAME:
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) == NULL)
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(30);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(2);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(m_pRebootInfo->m_nScreenIndex);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(m_pRebootInfo->m_nMovieIndex, FALSE);
                UpdateScreen(FALSE, TRUE);
                break;
            case REBOOT_TYPE_END_GAME:
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) == NULL)
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(2);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(m_pRebootInfo->m_nScreenIndex);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(m_pRebootInfo->m_nMovieIndex, FALSE);
                UpdateScreen(FALSE, TRUE);
                break;
            case REBOOT_TYPE_MINIGAME:
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) == NULL)
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(9);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(m_pRebootInfo->m_nScreenIndex);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(m_pRebootInfo->m_nMovieIndex, FALSE);
                UpdateScreen(FALSE, TRUE);
                break;
        }
    }
    return 0;
}

// PC 0x00409DE0
void CAppBase::CheckForDemoRebootInfoFromXBox()
{
    s_nDemoReboot = DEMO_REBOOT_NONE;
}

// PC 0x00409DF0
void CAppBase::HandlePlaceableInput(const CActionTrigger* pTrigger)
{
    if (pTrigger[1].m_nState == -1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("left", 1, FALSE);
    }
    else if (pTrigger[1].m_nState == 1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("right", 1, FALSE);
    }
    else if (pTrigger[2].m_nState == -1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("down", 1, FALSE);
    }
    else if (pTrigger[2].m_nState == 1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("up", 1, FALSE);
    }
    else if (pTrigger[5].m_nState == -1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("closed", 1, FALSE);
    }
    else if (pTrigger[5].m_nState == 1)
    {
        CArtPlaceable::m_pInputPlaceable->Use("open", 1, FALSE);
    }
    else
    {
        if (pTrigger[3].m_nState)
        {
            m_bPauseRequested = !m_bGamePaused;
            m_bUnpauseRequested = TRUE;
        }
        if (pTrigger[0].m_nState)
            CArtPlaceable::RelinquishInput();
    }
}

// PC 0x00409EE0
void CAppBase::StopCombatInput(int bStop)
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
            m_pCombatInput = new CInputTypeManager(INPUT_TYPE_TRANSITION);
        }
        else
        {
            if (m_pCombatInput)
            {
                delete m_pCombatInput;
                m_pCombatInput = NULL;
            }
            m_pCombatInput = new CInputTypeManager(INPUT_TYPE_GAME);
        }
    }
    m_bCombatInputEnabled = !bStop;
}

// PC 0x00409FF0
void CAppBase::EnableCombatInput(int bEnable)
{
    if (!bEnable)
    {
        if (m_pCombatInput)
        {
            delete m_pCombatInput;
            m_pCombatInput = NULL;
        }
    }
    else if (m_pCombatInput == NULL && IsPlayerInCombatState())
    {
        m_pCombatInput = new CInputTypeManager(INPUT_TYPE_GAME);
    }
    m_bCombatInputEnabled = bEnable;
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
        if (stricmp(sSeen, sCutscene.CStr()) == 0)
            return TRUE;
    }
    nCount++;
    sprintf(szKey, "Cutscene%i", nCount);
    SettingsSerializer::WriteSetting("Cutscene", "Count", nCount, false);
    SettingsSerializer::WriteSetting("Cutscene", szKey, sCutscene.CStr(), false);
    return FALSE;
}

// PC 0x0040A680
int CAppBase::ReadCRCFile(const CExoString& sFileName, unsigned char** ppData, unsigned int& nSize, unsigned int nFlags)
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

// PC 0x0040A760
void CAppBase::HideLoad(float fTime, int bFadeIn, int bShowLoadScreen)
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
void UpdateGameWorldTimerForChangeInGameTimer(unsigned __int64 nTimeChange, int bUnused)
{
    float fTimeRate = 1.0f;
    if (g_pAppBase->m_oidFocusCreature != CObjectId::INVALID_OID)
        fTimeRate = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetFocusCreature())->AsCCreature()->m_cFocus.m_fTimeFactor;
    if (fTimeRate != 1.0f)
        nTimeChange = nTimeChange * (unsigned __int64)(fTimeRate * WORLD_TIME_SCALE) / WORLD_TIME_SCALE;
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    CWorldTimer* pTimer = g_pAppBase->GetGameTimer();
    nTimeChange += pTimer->GetSnapshotTime();
    pTimer->GetWorldTimeFromSnapshotTime(nTimeChange, &nCalendarDay, &nTimeOfDay);
    pTimer->SetWorldTime(nCalendarDay, nTimeOfDay, bUnused);
}

// PC 0x0040A090
void CAppBase::HandleInputPanic()
{
    if (!m_cXbInput.UpdateGamepads())
    {
        CGuiPanel* pMenu = GetGuiManager()->GetPanel(PANEL_MENU);
        if (pMenu ? m_cXbInput.m_nNumGamepads < 1 && ((int*)pMenu)[1176] != 0
                  : g_pAppBase->GetCampaign() && ((m_cXbInput.m_anActiveGamepads[0] == -1 && (g_pAppBase->GetCampaign()->GetPlayerCreature() || g_pAppBase->GetCampaign()->m_pMiniGame)) ||
                                                  m_cXbInput.m_nNumGamepads < 1))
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
            const CActionTrigger* pTrigger = m_cXbInput.GetCombatInput();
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

// PC 0x0040B640
void CAppBase::SetPlaceablesNonTransparent()
{
    unsigned int nIterator;
    unsigned long nArea = GetCampaign()->GetActiveArea()->GetId().GetIndex();
    for (CArtPlaceable* pPlaceable = (CArtPlaceable*)GetCampaign()->GetFirst(nArea, OBJECT_TYPE_PLACEABLE, nIterator); pPlaceable;
         pPlaceable = (CArtPlaceable*)GetCampaign()->GetNext(nArea, OBJECT_TYPE_PLACEABLE, nIterator))
    {
        if (pPlaceable->m_bBlocksLine)
        {
            if (pPlaceable->GetAnimBase() && pPlaceable->GetAnimBase()->GetModel(255))
                pPlaceable->GetAnimBase()->GetModel(255)->SetModAlpha(1.0f);
            pPlaceable->m_bBlocksLine = FALSE;
        }
    }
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

// PC 0x0040B840
void CAppBase::DeactivateAttractMode()
{
    m_bAttractMode = FALSE;
    m_pMoviePlayer->RemoveInputClass();
    ResetIdleTime();
}

// PC 0x0040C140
void CAppBase::UpdateCombatPaused()
{
    if (RenderSystem::CheckDevice() && WindowActive && m_bCombatPaused)
    {
        CPlayerCreature* pPlayer = GetCampaign()->GetPlayerCreature();
        if (pPlayer->m_nReserved4480 && !pPlayer->m_pCamTransitionManager->m_pOrbitCamera->m_bActive)
        {
            pPlayer->m_pCamTransitionManager->EndTransition();
            pPlayer->m_nReserved4480 = 0;
        }

        CObjectStorage* pStorage = GetCampaign();
        unsigned int nArea = GetCampaign()->GetActiveArea()->GetId().GetIndex();
        unsigned int nIndex = 0;
        for (CCreature* pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
        {
            if (pCreature->m_nCombatState && pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(255))
            {
                pCreature->GetAnimBase()->GetModel(255)->SetForceAnimate(false);
                if (pCreature->GetAnimBase()->GetModel(254))
                    pCreature->GetAnimBase()->GetModel(254)->SetForceAnimate(false);
                if (pCreature->GetCGameObject_VisualEffects())
                    pCreature->GetCGameObject_VisualEffects()->UpdateVisualEffectsList();
                pCreature->GetAnimBase()->GetModel(255)->SetForceAnimate(true);
                if (pCreature->GetAnimBase()->GetModel(254))
                    pCreature->GetAnimBase()->GetModel(254)->SetForceAnimate(true);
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
    m_nReserved76 = 0;
    if (RenderSystem::CheckDevice())
    {
        CAurCamera* pCamera = GetCampaign()->m_pCamera;
        HandleInputPanic();
        ProcessInput();
        while (g_lControlsToDelete.num)
        {
            delete g_lControlsToDelete[0];
            g_lControlsToDelete.DelIndex(0);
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

// PC 0x0040E6C0
void CAppBase::PlayBlockingMovie(const CExoString& sMovie, const CExoString& sSecondMovie)
{
    if (GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
    {
        CResRef cSecondMovie(sSecondMovie);
        GetGuiManager()->GetLoadingScreen()->m_lMovies.Add(cSecondMovie);
        CPanelLoadingScreen* pLoadingScreen = GetGuiManager()->GetLoadingScreen();
        CResRef cMovie(sMovie);
        pLoadingScreen->m_lMovies.Add(cMovie);
    }
    else
    {
        if (GetCampaign()->m_pCamera)
            GetCampaign()->m_pCamera->FinishMultistageRender();
        if (g_bBeginScene)
        {
            D3DRender::EndScene(TRUE);
            g_bBeginScene = FALSE;
        }
        GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
        CResRef cSecondMovie(sSecondMovie);
        GetGuiManager()->GetLoadingScreen()->m_lMovies.Add(cSecondMovie);
        CPanelLoadingScreen* pLoadingScreen = GetGuiManager()->GetLoadingScreen();
        CResRef cMovie(sMovie);
        pLoadingScreen->m_lMovies.Add(cMovie);
        UpdateScreen(FALSE, TRUE);
        GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
        g_bDrawThisFrame = FALSE;
    }
}

// PC 0x0040EAA0
void CAppBase::HandlePotentialReboot()
{
    if (m_pRebootInfo)
    {
        int bPresent = !CPreventGameFromDrawing::m_nReferences;
        PreRebootCleanup();
        if (GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
            UpdateScreen(FALSE, bPresent);
        AurFinishGuiStringAsynchReads();
        AurFinishPostStringAsynchReads();
        if (m_pCampaign && m_pCampaign->GetActiveArea())
            m_pCampaign->GetActiveArea()->UnloadRooms();
        // An empty function without a known name is called here
        g_pExoSound->ActivateUpdateThread();
        if (m_pRebootInfo->m_nType == REBOOT_TYPE_AUTO_LOAD)
        {
            RenderSystem::Log("Leave Kiosk on Potential Reboot - Shutdown\n");
            g_ShuttingDown = true;
        }
        g_pAppBase->HandlePotentialRebootRecovery();
    }
}

void CAppBase::DeactivateCombatMode(CObjectId oidCreature)
{
}

// PC 0x0048AA20
int CAppBase::RequestCacheList(const CExoString& sList, int* pNumRequested)
{
    return 0;
}

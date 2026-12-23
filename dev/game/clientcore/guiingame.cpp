#include "guiingame.h"
#include "swguisaveload.h"
#include "swguimaininterfacepc2.h"
#include "swgui.h"
#include "swguidialog.h"
#include "exoresman.h"
#include "nwerffile.h"
#include "swguiingame.h"
#include "swguiingametutorialbox.h"
#include "swguiskillflowchart.h"
#include "swguiingameareatransition.h"
#include "swguifade.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "nwcmodule.h"
#include "nwcarea.h"
#include "nwsarea.h"
#include "swguiCreateItem.h"
#include "swguilegalscreen.h"
#include "swguiSubCreateItem.h"
#include "swguiingameequip.h"
#include "guiingame.h"
#include "clientexoappinternal.h"
#include "exoinput.h"
#include "swguiDebugLoadModule.h"
#include "swguiPowersFeatsSkillsDebugMenu.h"
#include "exobase.h"
#include "worldtimer.h"
#include "clientoptions.h"
#include "exobase.h"
#include "swguistore.h"
#include "nwmessage.h"
#include "exobase.h"
#include "nwcobject.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "nwcanimbase.h"
#include "swguiingame.h"
#include "swguiingamecharacter.h"
#include "swguiingame.h"
#include "swguiingamemap.h"
#include "swguiingameoptions.h"
#include "nwtlktable.h"
#include "nwsplayer.h"
#include "nwcanimbase.h"
#include "nwscript.h"
#include "nwccreature.h"
#include "aurcamera.h"
#include "partytables.h"
#include "swparty.h"
#include "nwsobject.h"
#include "swbehaviorcamera.h"
#include "swbehaviorcameradialog.h"
#include "swguipartyselection.h"
#include "swguiingamepause.h"
#include "swguiingamesolomodequery.h"
#include "swmain.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <float.h>

#include "nwcplaceable.h"
#include "nwsplaceable.h"
#include "swguiingame.inl"
#ifdef _XBOX
template <> inline CExoLinkedList<CExoString>::CExoLinkedList();
#endif
#ifdef _XBOX

#undef SWGUI_PANEL_MODE_OVERLAY
#define SWGUI_PANEL_MODE_OVERLAY 0
#endif

#define DIALOG_CAMERA_GRAN_PULLBACK_OFFSET 0.25f

#define GUIINGAME_DEBUG 0





CSWGuiPanel* g_pDynamicGUI = NULL;
int trapbadstrref = 0;
#ifdef _XBOX
BOOL g_bCreateAllGUIs = FALSE;
#else
BOOL g_bCreateAllGUIs = TRUE;
#endif
BOOL g_bEnableDebugMenu = TRUE;
BOOL g_bModifiedSound = TRUE;
BOOL bDisableLetterbox = FALSE;

Vector CGuiInGame::ENABLED_ICON_COLOR(1.0f, 1.0f, 1.0f);
Vector CGuiInGame::DISABLED_ICON_COLOR(0.35f, 0.35f, 0.35f);
Vector CGuiInGame::STANDARD_BLUE(0.0f, 0.64f, 0.96f);
Vector CGuiInGame::COLOR_TRANSPARENT(-1.0f, -1.0f, -1.0f);
Vector CGuiInGame::COLOR_WHITE(1.0f, 1.0f, 1.0f);
Vector CGuiInGame::COLOR_BLUE(0.0f, 0.66f, 0.98f);
Vector CGuiInGame::COLOR_YELLOW(0.98f, 1.0f, 0.0f);
Vector CGuiInGame::COLOR_CYAN(0.4f, 1.0f, 1.0f);
Vector CGuiInGame::COLOR_RED(0.74f, 0.11f, 0.0f);
Vector CGuiInGame::COLOR_GREEN(0.28f, 0.92f, 0.11f);
Vector CGuiInGame::COLOR_ORANGE(0.98f, 0.45f, 0.0f);
Vector CGuiInGame::COLOR_PURPLE(0.95f, 0.0f, 0.85f);
Vector CGuiInGame::DISABLED_TEXT(0.4f, 0.4f, 0.3f);
Vector CGuiInGame::COLOR_NEW_GREEN(0.05f, 0.35f, 0.27f);
Vector CGuiInGame::COLOR_NEW_HIGHLIGHT(0.7f, 0.7f, 0.6f);
Vector CGuiInGame::COLOR_NEW_TEXT(0.1f, 0.7f, 0.55f);
Vector CGuiInGame::COLOR_NEW_BONUS(0.95f, 0.66f, 0.3f);
Vector CGuiInGame::COLOR_LIGHT_GOLD(0.64f, 0.53f, 0.18f);
Vector CGuiInGame::COLOR_DARK_GOLD(0.31f, 0.25f, 0.09f);
Vector CGuiInGame::COLOR_DARK_TAN(0.4f, 0.4f, 0.3f);
Vector CGuiInGame::COLOR_PAZAAK_GOLD(0.8f, 0.65f, 0.2f);
Vector CGuiInGame::COLOR_UPGRADE_TEXT(0.0f, 0.66f, 0.98f);
Vector CGuiInGame::COLOR_UPGRADE_BORDER(0.0f, 0.33f, 0.5f);
Vector CGuiInGame::COLOR_BLACK;

extern BOOL bDisableLetterbox;
extern bool g_bLetterBoxMode;

// Dead code: not in the PC executable
const char* HideGUI(char* sCommand)
{
    if (g_pDynamicGUI != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->RemovePanel(
            g_pDynamicGUI);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(0);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(0, TRUE);
#endif
        if (g_pDynamicGUI != NULL)
        {
            delete g_pDynamicGUI;
        }
        g_pDynamicGUI = NULL;
    }
    return "";
}
#ifndef _XBOX
// Dead code: not in the PC executable
const char* ShowGUI(char* sCommand)
{
    if (*sCommand == 0)
    {
        return "need to specify the GUI to create";
    }
    if (g_pDynamicGUI != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->RemovePanel(
            g_pDynamicGUI);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(0);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(0, TRUE);
#endif
        if (g_pDynamicGUI != NULL)
        {
            delete g_pDynamicGUI;
        }
        g_pDynamicGUI = NULL;
    }
    g_pDynamicGUI = new CSWGuiDynamic(
        g_pAppManager->GetClientExoApp()->GetSWGuiManager(), CResRef(sCommand));
    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
        g_pDynamicGUI, 0, TRUE);
#ifdef _XBOX
    g_pAppManager->GetClientExoApp()->SetInputClass(2);
#else
    g_pAppManager->GetClientExoApp()->SetInputClass(2, TRUE);
#endif
    return "";
}
#endif



// PC 0x0067CAE0 GOG 0x0067C8B0 Xbox 0x00055100
void CSWGuiStatusSummary::AddExperience(int nExperience)
{
    if (nExperience != 0)
    {
        m_cStatusSummary.m_nExperience += nExperience;
        m_cStatusSummary.m_bDisplaySPending = 1;
    }
}
// PC 0x0067CB00 GOG 0x0067C8D0 Xbox 0x00055120
void CSWGuiStatusSummary::AddStealthExperience(int nExperience)
{
    if (nExperience != 0)
    {
        m_cStatusSummary.m_nStealthExperience += nExperience;
        m_cStatusSummary.m_bDisplaySPending = 1;
    }
}
#include "swguiupgrade.h"
// PC 0x00685280 GOG 0x00684FF0 Xbox 0x0005CC10
CGuiInGame::CGuiInGame()
{
    g_pAppManager->GetClientExoApp()->GetClientOptions()
        ->SetCameraMode(CClientOptions::CAMERA_MODE_ON_A_STICK);
    m_pMessageBuffer = new CGuiInGameMessage[MESSAGE_BUFFER_CAPACITY];
    m_pDialogBuffer = new CGuiInGameDialogMessage[MESSAGE_BUFFER_CAPACITY];
    m_pCombatBuffer = new CGuiInGameMessage[MESSAGE_BUFFER_CAPACITY];
    m_nAbilityMode = 0;
    m_bJournalDone = 0;
    m_nInventoryFilter = 0;
    m_nMessageType = MESSAGE_TYPE_DIALOG;
    m_bDialogEntryShown = FALSE;
    m_pDialog = NULL;
    m_MessageBufferSize = 0;
    m_nDialogBufferSize = 0;
    m_nCombatBufferSize = 0;
    m_bItemCreateMenuAvailable = FALSE;
    m_bReplyPending = FALSE;
    m_LevelUpMode = 0;
    m_nLastGuiPanel = SCREEN_EQUIP;
    m_nSWGuiState = 0;
    m_pPartySelection = 0;
    m_pDialogTop = NULL;
    m_pDialogLetterbox = NULL;
    m_pDialogFade = NULL;
    m_pGlobalFade = NULL;
    m_pGalaxyMap = NULL;
    m_pBarkBubble = NULL;
    m_pExamineBox = NULL;
    m_pContainer = NULL;
    m_pLoadModuleDebugMenu = NULL;
    m_pItemCreateMenu = NULL;
    m_pPowersFeatsSkillsDebugMenu = NULL;
    m_pSubItemCreateMenu = NULL;
    m_pCameraDialog = NULL;
    m_pComputerDialog = NULL;
    m_pComputerScreen = NULL;
    m_pMessagesPanel = NULL;
    m_pStorePanel = NULL;
    m_pUpgradeScreen = NULL;
    m_pChemicalUpgradeScreen = NULL;
    m_pSwoopUpgradeScreen = NULL;
    m_pMainInterface = NULL;
    m_pAreaTransition = NULL;
    m_pMessageBox = NULL;
    m_pDatapad = NULL;
    m_pDeathDisplay = NULL;
    m_pSkillInfoBox = NULL;
    m_pControllerLossBox = NULL;
    m_pStatusSummary = NULL;
    m_pPendingStatusSummary = NULL;
    m_pInGameMenu = NULL;
    for (unsigned char nScreen = 0; nScreen < IN_GAME_SCREEN_COUNT; nScreen++)
        m_apScreenPanels[nScreen] = 0;
    m_asReplyText = NULL;
    m_pnReplyIndex = NULL;
    m_poidReplyListener = NULL;
    m_pnReplyCameraAngle = NULL;
    m_pnReplyCameraId = NULL;
    m_pfReplyCameraHeight = NULL;
    m_pfReplyTargetHeight = NULL;
    m_pnReplyWaitFlags = NULL;
    m_pnReplyCameraAnimation = NULL;
    m_pfReplyFieldOfView = NULL;
    m_pnReplyVideoEffect = NULL;
    m_pnReplyFadeType = NULL;
    m_pvReplyFadeColor = NULL;
    m_pfReplyFadeDelay = NULL;
    m_pfReplyFadeLength = NULL;
    m_pnReplyAnimations = NULL;
    m_ppnReplyAnimationIDs = NULL;
    m_ppnReplyAnimationFlags = NULL;
    m_nReplies = 0;
    m_nDialogCameraState = 0;
    m_bShotCameraInitialized = FALSE;
    m_bAnimatedCameraActive = FALSE;
    m_fAnimatedCameraTime = 0;
    m_bAnimatedCameraLoaded = FALSE;
    m_bDialogCameraAnimationActive = FALSE;
    m_nComputerCameraWaitFlags = 0;
    m_nDialogAnimations = 0;
    m_nLastDialogAnimations = 0;
    m_nDialogCameraAnimation = CREATURE_ANIMATION_NO_IDLE_FALLBACK;
    m_nStuntModels = 0;
    m_pnStuntModelIDs = NULL;
    m_pStuntModelResRefs = NULL;
    m_pDialogAnimations = NULL;
    m_pDialogAnimationFlags = NULL;
    m_pLastDialogAnimations = NULL;
    m_pLastDialogAnimationFlags = NULL;
    m_pGuiManager = NULL;
    m_oidDialogSoundObject = -1;
    m_oidDialogCamera = OBJECT_INVALID;
    m_oidDialogObject1 = OBJECT_INVALID;
    m_oidDialogObject2 = OBJECT_INVALID;
    m_oidPreviousDialogObject1 = OBJECT_INVALID;
    m_oidPreviousDialogObject2 = OBJECT_INVALID;
    m_bPendingDialogBark = FALSE;
    m_sPendingDialogBark = "";
    m_nGlobalDialogState = 0;
    m_bAnimatedCut = FALSE;
    m_bOldHitCheck = FALSE;
    m_bInitialized = TRUE;
    CExoIni cIni;
    CExoString sCompass;
#ifdef _XBOX
    if (cIni.ReadIniEntry(sCompass, "d:\\swkotor2.ini", "Display Options", "Compass"))
#else
    if (cIni.ReadIniEntry(sCompass, ".\\swkotor2.ini", "Display Options", "Compass"))
#endif
        m_bInitialized = sCompass.AsINT() != 0;
    m_nPlaceableCameras = 0;
    m_bComputerCameraShot = FALSE;
    m_fComputerCameraMicRange = 0.0f;
    m_pDialogSound = NULL;
    m_bDialogSoundQueried = FALSE;
    m_nDialogReply = 0;
    m_nDialogReplyCount = 0;
    m_bDialogReplySelected = FALSE;
    m_nDialogReplySelection = 0;
    m_bPaused = FALSE;
#ifndef _XBOX
    m_nPauseState = 0;
#endif
    m_nDialogSpanningTextRemaining = 0;
    m_nDialogSpanningTextCount = 0;
    m_bHoldWorldFadeInForDialog = FALSE;
    m_oidPostDialogCharacterSwitch = OBJECT_INVALID;
#ifdef _XBOX
    m_bShowDialogDebugText = FALSE;
    m_nDialogReplyRow = 16;
#endif
    for (int nTutorialByte = 0; nTutorialByte < sizeof(m_aTutorialWindowsShown); nTutorialByte++)
        m_aTutorialWindowsShown[nTutorialByte] = 0;
    m_nGlobalUnpauseableState = 1;
    m_bControllerPauseActive = FALSE;
    m_bPausedByCombatBeforeControllerPause = FALSE;
#ifdef _XBOX
    m_bCreditSequenceInProgress = FALSE;
#endif
    m_nDialogScrollWait = 0;
    m_bDialogScrollFinished = FALSE;
    m_pDialogAmbientTrack = NULL;
#ifdef _XBOX
    m_pCreditsMusic = NULL;
#endif
    m_fDialogCameraPullBackRange = 0.0f;
    m_nNoClickDay = 0;
    m_nNoClickTime = 0;
    m_nNoClickDuration = 0;
    m_bUsePartyCharacterForDialog = FALSE;
    m_nDialogSoundId = OBJECT_INVALID;
    m_cDialogSound = "";
    for (unsigned char nParticipant = 0; nParticipant < 3; nParticipant++)
        m_aDialogParticipants[nParticipant] = OBJECT_INVALID;
    m_oidCameraAnimationObject = OBJECT_INVALID;
    m_bDeferredFOVCall = FALSE;
    m_fDeferredFieldOfView = 0.0f;
    m_bTransitionScriptRunning = FALSE;
#ifdef _XBOX
    m_bPlayCreditsMusic = TRUE;
#endif
    m_bInputActiveBeforeControllerPause = FALSE;
#ifndef _XBOX
    m_vAreaTransition = Vector(0.0f, 0.0f, 0.0f);
    m_oidAreaTransition = OBJECT_INVALID;
    m_bCameraRelativeAreaTransition = TRUE;
#endif
    m_bFadeUntilScript = FALSE;
    m_bVideoEffectEnabled = FALSE;
    m_bKeepStealthInDialog = FALSE;
    m_pDemoScreen = NULL;
}
// PC 0x006858F0 GOG 0x00685660 Xbox 0x0005A3B0
CGuiInGame::~CGuiInGame()
{
    ShutDown();
    ShutDownGlobal();
    delete [] m_pDialogBuffer;
    delete [] m_pMessageBuffer;
    delete [] m_pCombatBuffer;
    if (GUIINGAME_DEBUG)
    {
        delete [] m_asReplyText;
    }
    while (m_lDialogNoOrientList.GetHeadPos() != 0)
        delete m_lDialogNoOrientList.RemoveHead();
    if (m_pDialogAmbientTrack != 0)
    {
        delete m_pDialogAmbientTrack;
        m_pDialogAmbientTrack = 0;
    }
    if (m_pDialogSound != 0)
    {
        m_pDialogSound->Stop();
        delete m_pDialogSound;
        m_pDialogSound = 0;
    }
}

// Dead code: not in the PC executable
void CGuiInGame::ClearLastDialogAnimationData()
{
    m_nLastDialogAnimations = 0;
    if (m_pLastDialogAnimations != NULL)
    {
        delete [] m_pLastDialogAnimations;
        m_pLastDialogAnimations = NULL;
    }
    if (m_pLastDialogAnimationFlags != NULL)
    {
        delete [] m_pLastDialogAnimationFlags;
        m_pLastDialogAnimationFlags = NULL;
    }
}
// PC 0x0067CC10 GOG 0x0067C9F0 Xbox 0x00052370
void CGuiInGame::AppendToCombatBuffer(const CExoString& sMessage,
                                      unsigned long nType, unsigned char nColor)
{
    if (sMessage != "")
    {
        if (m_nCombatBufferSize >= 64)
        {
            m_nCombatBufferSize = 63;
            for (unsigned long i = 0; i < m_nCombatBufferSize; i++)
            {
                m_pCombatBuffer[i] = m_pCombatBuffer[i + 1];
            }
        }
        m_pCombatBuffer[m_nCombatBufferSize].m_sMessage = sMessage;
        m_pCombatBuffer[m_nCombatBufferSize].m_nType = nType;
        m_pCombatBuffer[m_nCombatBufferSize++].m_nColor = nColor;
    }
}
// PC 0x0067CCF0 GOG 0x0067CAD0 Xbox 0x00052450
BOOL CGuiInGame::SetLevelUpMode(BOOL bMode)
{
    if (m_LevelUpMode != bMode)
    {
        m_LevelUpMode = bMode;
    }
    return bMode;
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CGuiInGame::ClearMapDisplays()
{
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CGuiInGame::ShowDebugMenu()
{
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CGuiInGame::DestroyDeathMenuGUI()
{
}

// Dead code: not in the PC executable
void CGuiInGame::UnToggleOff()
{
    if (m_bReplyPending)
    {
        m_bReplyPending = FALSE;
    }
}

// PC 0x0067CD10 GOG 0x0067CAF0 Xbox 0x00052470
void CGuiInGame::SetConversationType(unsigned long nType,
                                     unsigned char nComputerType)
{
    if (nType == CONVERSATION_TYPE_COMPUTER)
    {
        if (m_pComputerDialog == NULL)
        {
            m_pComputerDialog = new CSWGuiDialogComputer(m_pGuiManager);
        }
        m_pDialog = m_pComputerDialog;
        m_pComputerDialog->SetType(nComputerType);
    }
    else
    {
        m_pDialog = m_pCameraDialog;
    }
}

// Dead code: not in the PC executable
void CGuiInGame::ClearDialogAnimationData()
{
    m_nDialogAnimations = 0;
    if (m_pDialogAnimations != NULL)
    {
        delete [] m_pDialogAnimations;
        m_pDialogAnimations = NULL;
    }
    if (m_pDialogAnimationFlags != NULL)
    {
        delete [] m_pDialogAnimationFlags;
        m_pDialogAnimationFlags = NULL;
    }
}
// PC 0x0067CDB0 GOG 0x0067CB90 Xbox 0x00055C50
int CGuiInGame::InitializeStuntModelData(unsigned long nModels)
{
    int nResult = 0;
    if (nModels != 0)
    {
        if (m_pnStuntModelIDs != NULL)
        {
            delete[] m_pnStuntModelIDs;
            m_pnStuntModelIDs = NULL;
        }
        if (m_pStuntModelResRefs != NULL)
        {
            delete[] m_pStuntModelResRefs;
            m_pStuntModelResRefs = NULL;
        }
        m_nStuntModels = nModels;
        m_pnStuntModelIDs = new OBJECT_ID[nModels];
        m_pStuntModelResRefs = new CResRef[m_nStuntModels];
        if (m_pnStuntModelIDs != NULL && m_pStuntModelResRefs != NULL)
        {
            nResult = 1;
        }
        else
        {
            delete[] m_pnStuntModelIDs;
            m_pnStuntModelIDs = NULL;
            delete[] m_pStuntModelResRefs;
            m_pStuntModelResRefs = NULL;
            m_nStuntModels = 0;
            nResult = 0;
        }
    }
    return nResult;
}
// PC 0x0067CEC0 GOG 0x0067CCA0 Xbox 0x000524D0
void CGuiInGame::SetDialogAnimationData(unsigned long nIndex, OBJECT_ID nAnimation,
                                        unsigned short nFlags)
{
    if (nIndex < m_nDialogAnimations)
    {
        if (m_pDialogAnimations != NULL && m_pDialogAnimationFlags != NULL)
        {
            m_pDialogAnimations[nIndex] = nAnimation;
            m_pDialogAnimationFlags[nIndex] = nFlags;
        }
    }
}
// PC 0x0067CF00 GOG 0x0067CCE0 Xbox 0x00052510
void CGuiInGame::SetReplyData(
    unsigned long nReply, const CExoString& sText, unsigned long nReplyIndex,
    OBJECT_ID oidListener, unsigned long nCameraAngle, int nCameraId, float fCameraHeight,
    float fTargetHeight, unsigned long nWaitFlags, unsigned short nCameraAnimation, float fFieldOfView,
    int nVideoEffect, unsigned char nFadeType, const Vector& vFadeColor,
    float fFadeDelay, float fFadeLength, unsigned long nAnimations,
    OBJECT_ID* pnAnimationIDs, unsigned short* pnAnimationFlags)
{
    if (nReply < m_nReplies)
    {
        m_asReplyText[nReply] = sText;
        m_pnReplyIndex[nReply] = nReplyIndex;
        m_poidReplyListener[nReply] = oidListener;
        m_pnReplyCameraAngle[nReply] = nCameraAngle;
        m_pnReplyCameraId[nReply] = nCameraId;
        m_pfReplyCameraHeight[nReply] = fCameraHeight;
        m_pfReplyTargetHeight[nReply] = fTargetHeight;
        m_pnReplyWaitFlags[nReply] = nWaitFlags;
        m_pnReplyCameraAnimation[nReply] = nCameraAnimation;
        m_pfReplyFieldOfView[nReply] = fFieldOfView;
        m_pnReplyVideoEffect[nReply] = nVideoEffect;
        m_pnReplyFadeType[nReply] = nFadeType;
        m_pvReplyFadeColor[nReply] = vFadeColor;
        m_pfReplyFadeDelay[nReply] = fFadeDelay;
        m_pfReplyFadeLength[nReply] = fFadeLength;
        m_pnReplyAnimations[nReply] = nAnimations;
        if (nAnimations != 0)
        {
            m_ppnReplyAnimationIDs[nReply] = new OBJECT_ID[nAnimations];
            m_ppnReplyAnimationFlags[nReply] = new unsigned short[nAnimations];
        }
        else
        {
            m_ppnReplyAnimationIDs[nReply] = NULL;
            m_ppnReplyAnimationFlags[nReply] = NULL;
        }
        for (int i = 0; i < (int)nAnimations; i++)
        {
            m_ppnReplyAnimationIDs[nReply][i] = pnAnimationIDs[i];
            m_ppnReplyAnimationFlags[nReply][i] = pnAnimationFlags[i];
        }
    }
}
// PC 0x0067D0A0 GOG 0x0067CE80 Xbox 0x000526C0
CExoString CGuiInGame::GetCameraAnimationName(unsigned short nAnimation)
{
    CExoString sName("none");

    if (nAnimation == CREATURE_ANIMATION_NO_IDLE_FALLBACK)
        return sName;

    switch (nAnimation)
    {
    case CUTSCENE_ANIMATION_FIRST:
        sName = "cut001";
        break;
    case CUTSCENE_ANIMATION_FIRST + 1:
        sName = "cut002";
        break;
    case CUTSCENE_ANIMATION_FIRST + 2:
        sName = "cut003";
        break;
    case CUTSCENE_ANIMATION_FIRST + 3:
        sName = "cut004";
        break;
    case CUTSCENE_ANIMATION_FIRST + 4:
        sName = "cut005";
        break;
    case CUTSCENE_ANIMATION_FIRST + 5:
        sName = "cut006";
        break;
    case CUTSCENE_ANIMATION_FIRST + 6:
        sName = "cut007";
        break;
    case CUTSCENE_ANIMATION_FIRST + 7:
        sName = "cut008";
        break;
    case CUTSCENE_ANIMATION_FIRST + 8:
        sName = "cut009";
        break;
    case CUTSCENE_ANIMATION_FIRST + 9:
        sName = "cut010";
        break;
    case CUTSCENE_ANIMATION_FIRST + 10:
        sName = "cut011";
        break;
    case CUTSCENE_ANIMATION_FIRST + 11:
        sName = "cut012";
        break;
    case CUTSCENE_ANIMATION_FIRST + 12:
        sName = "cut013";
        break;
    case CUTSCENE_ANIMATION_FIRST + 13:
        sName = "cut014";
        break;
    case CUTSCENE_ANIMATION_FIRST + 14:
        sName = "cut015";
        break;
    case CUTSCENE_ANIMATION_FIRST + 15:
        sName = "cut016";
        break;
    case CUTSCENE_ANIMATION_FIRST + 16:
        sName = "cut017";
        break;
    case CUTSCENE_ANIMATION_FIRST + 17:
        sName = "cut018";
        break;
    case CUTSCENE_ANIMATION_FIRST + 18:
        sName = "cut019";
        break;
    case CUTSCENE_ANIMATION_FIRST + 19:
        sName = "cut020";
        break;
    case CUTSCENE_ANIMATION_FIRST + 20:
        sName = "cut021";
        break;
    case CUTSCENE_ANIMATION_FIRST + 21:
        sName = "cut022";
        break;
    case CUTSCENE_ANIMATION_FIRST + 22:
        sName = "cut023";
        break;
    case CUTSCENE_ANIMATION_FIRST + 23:
        sName = "cut024";
        break;
    case CUTSCENE_ANIMATION_FIRST + 24:
        sName = "cut025";
        break;
    case CUTSCENE_ANIMATION_FIRST + 25:
        sName = "cut026";
        break;
    case CUTSCENE_ANIMATION_FIRST + 26:
        sName = "cut027";
        break;
    case CUTSCENE_ANIMATION_FIRST + 27:
        sName = "cut028";
        break;
    case CUTSCENE_ANIMATION_FIRST + 28:
        sName = "cut039";
        break;
    case CUTSCENE_ANIMATION_FIRST + 29:
        sName = "cut030";
        break;
    case CUTSCENE_ANIMATION_FIRST + 30:
        sName = "cut031";
        break;
    case CUTSCENE_ANIMATION_FIRST + 31:
        sName = "cut032";
        break;
    case CUTSCENE_ANIMATION_FIRST + 32:
        sName = "cut033";
        break;
    case CUTSCENE_ANIMATION_FIRST + 33:
        sName = "cut034";
        break;
    case CUTSCENE_ANIMATION_FIRST + 34:
        sName = "cut035";
        break;
    case CUTSCENE_ANIMATION_FIRST + 35:
        sName = "cut036";
        break;
    case CUTSCENE_ANIMATION_FIRST + 36:
        sName = "cut037";
        break;
    case CUTSCENE_ANIMATION_FIRST + 37:
        sName = "cut038";
        break;
    case CUTSCENE_ANIMATION_FIRST + 38:
        sName = "cut039";
        break;
    case CUTSCENE_ANIMATION_FIRST + 39:
        sName = "cut040";
        break;
    case CUTSCENE_ANIMATION_FIRST + 40:
        sName = "cut041";
        break;
    case CUTSCENE_ANIMATION_FIRST + 41:
        sName = "cut042";
        break;
    case CUTSCENE_ANIMATION_FIRST + 42:
        sName = "cut043";
        break;
    case CUTSCENE_ANIMATION_FIRST + 43:
        sName = "cut044";
        break;
    case CUTSCENE_ANIMATION_FIRST + 44:
        sName = "cut045";
        break;
    case CUTSCENE_ANIMATION_FIRST + 45:
        sName = "cut046";
        break;
    case CUTSCENE_ANIMATION_FIRST + 46:
        sName = "cut047";
        break;
    case CUTSCENE_ANIMATION_FIRST + 47:
        sName = "cut048";
        break;
    case CUTSCENE_ANIMATION_FIRST + 48:
        sName = "cut049";
        break;
    case CUTSCENE_ANIMATION_FIRST + 49:
        sName = "cut050";
        break;
    case CUTSCENE_ANIMATION_FIRST + 50:
        sName = "cut051";
        break;
    case CUTSCENE_ANIMATION_FIRST + 51:
        sName = "cut052";
        break;
    case CUTSCENE_ANIMATION_FIRST + 52:
        sName = "cut053";
        break;
    case CUTSCENE_ANIMATION_FIRST + 53:
        sName = "cut054";
        break;
    case CUTSCENE_ANIMATION_FIRST + 54:
        sName = "cut055";
        break;
    case CUTSCENE_ANIMATION_FIRST + 55:
        sName = "cut056";
        break;
    case CUTSCENE_ANIMATION_FIRST + 56:
        sName = "cut057";
        break;
    case CUTSCENE_ANIMATION_FIRST + 57:
        sName = "cut058";
        break;
    case CUTSCENE_ANIMATION_FIRST + 58:
        sName = "cut059";
        break;
    case CUTSCENE_ANIMATION_FIRST + 59:
        sName = "cut060";
        break;
    case CUTSCENE_ANIMATION_FIRST + 60:
        sName = "cut061";
        break;
    case CUTSCENE_ANIMATION_FIRST + 61:
        sName = "cut062";
        break;
    case CUTSCENE_ANIMATION_FIRST + 62:
        sName = "cut063";
        break;
    case CUTSCENE_ANIMATION_FIRST + 63:
        sName = "cut064";
        break;
    case CUTSCENE_ANIMATION_FIRST + 64:
        sName = "cut065";
        break;
    case CUTSCENE_ANIMATION_FIRST + 65:
        sName = "cut066";
        break;
    case CUTSCENE_ANIMATION_FIRST + 66:
        sName = "cut067";
        break;
    case CUTSCENE_ANIMATION_FIRST + 67:
        sName = "cut068";
        break;
    case CUTSCENE_ANIMATION_FIRST + 68:
        sName = "cut069";
        break;
    case CUTSCENE_ANIMATION_FIRST + 69:
        sName = "cut070";
        break;
    case CUTSCENE_ANIMATION_FIRST + 70:
        sName = "cut071";
        break;
    case CUTSCENE_ANIMATION_FIRST + 71:
        sName = "cut072";
        break;
    case CUTSCENE_ANIMATION_FIRST + 72:
        sName = "cut073";
        break;
    case CUTSCENE_ANIMATION_FIRST + 73:
        sName = "cut074";
        break;
    case CUTSCENE_ANIMATION_FIRST + 74:
        sName = "cut075";
        break;
    case CUTSCENE_ANIMATION_FIRST + 75:
        sName = "cut076";
        break;
    case CUTSCENE_ANIMATION_FIRST + 76:
        sName = "cut077";
        break;
    case CUTSCENE_ANIMATION_FIRST + 77:
        sName = "cut078";
        break;
    case CUTSCENE_ANIMATION_FIRST + 78:
        sName = "cut079";
        break;
    case CUTSCENE_ANIMATION_FIRST + 79:
        sName = "cut080";
        break;
    case CUTSCENE_ANIMATION_FIRST + 80:
        sName = "cut081";
        break;
    case CUTSCENE_ANIMATION_FIRST + 81:
        sName = "cut082";
        break;
    case CUTSCENE_ANIMATION_FIRST + 82:
        sName = "cut083";
        break;
    case CUTSCENE_ANIMATION_FIRST + 83:
        sName = "cut084";
        break;
    case CUTSCENE_ANIMATION_FIRST + 84:
        sName = "cut085";
        break;
    case CUTSCENE_ANIMATION_FIRST + 85:
        sName = "cut086";
        break;
    case CUTSCENE_ANIMATION_FIRST + 86:
        sName = "cut087";
        break;
    case CUTSCENE_ANIMATION_FIRST + 87:
        sName = "cut088";
        break;
    case CUTSCENE_ANIMATION_FIRST + 88:
        sName = "cut089";
        break;
    case CUTSCENE_ANIMATION_FIRST + 89:
        sName = "cut090";
        break;
    case CUTSCENE_ANIMATION_FIRST + 90:
        sName = "cut091";
        break;
    case CUTSCENE_ANIMATION_FIRST + 91:
        sName = "cut092";
        break;
    case CUTSCENE_ANIMATION_FIRST + 92:
        sName = "cut093";
        break;
    case CUTSCENE_ANIMATION_FIRST + 93:
        sName = "cut094";
        break;
    case CUTSCENE_ANIMATION_FIRST + 94:
        sName = "cut095";
        break;
    case CUTSCENE_ANIMATION_FIRST + 95:
        sName = "cut096";
        break;
    case CUTSCENE_ANIMATION_FIRST + 96:
        sName = "cut097";
        break;
    case CUTSCENE_ANIMATION_FIRST + 97:
        sName = "cut098";
        break;
    case CUTSCENE_ANIMATION_FIRST + 98:
        sName = "cut099";
        break;
    case CUTSCENE_ANIMATION_FIRST + 99:
        sName = "cut100";
        break;
    case CUTSCENE_ANIMATION_FIRST + 100:
        sName = "cut101";
        break;
    case CUTSCENE_ANIMATION_FIRST + 101:
        sName = "cut102";
        break;
    case CUTSCENE_ANIMATION_FIRST + 102:
        sName = "cut103";
        break;
    case CUTSCENE_ANIMATION_FIRST + 103:
        sName = "cut104";
        break;
    case CUTSCENE_ANIMATION_FIRST + 104:
        sName = "cut105";
        break;
    case CUTSCENE_ANIMATION_FIRST + 105:
        sName = "cut106";
        break;
    case CUTSCENE_ANIMATION_FIRST + 106:
        sName = "cut107";
        break;
    case CUTSCENE_ANIMATION_FIRST + 107:
        sName = "cut108";
        break;
    case CUTSCENE_ANIMATION_FIRST + 108:
        sName = "cut109";
        break;
    case CUTSCENE_ANIMATION_FIRST + 109:
        sName = "cut110";
        break;
    case CUTSCENE_ANIMATION_FIRST + 110:
        sName = "cut111";
        break;
    case CUTSCENE_ANIMATION_FIRST + 111:
        sName = "cut112";
        break;
    case CUTSCENE_ANIMATION_FIRST + 112:
        sName = "cut113";
        break;
    case CUTSCENE_ANIMATION_FIRST + 113:
        sName = "cut114";
        break;
    case CUTSCENE_ANIMATION_FIRST + 114:
        sName = "cut115";
        break;
    case CUTSCENE_ANIMATION_FIRST + 115:
        sName = "cut116";
        break;
    case CUTSCENE_ANIMATION_FIRST + 116:
        sName = "cut117";
        break;
    case CUTSCENE_ANIMATION_FIRST + 117:
        sName = "cut118";
        break;
    case CUTSCENE_ANIMATION_FIRST + 118:
        sName = "cut119";
        break;
    case CUTSCENE_ANIMATION_FIRST + 119:
        sName = "cut120";
        break;
    case CUTSCENE_ANIMATION_FIRST + 120:
        sName = "cut121";
        break;
    case CUTSCENE_ANIMATION_FIRST + 121:
        sName = "cut122";
        break;
    case CUTSCENE_ANIMATION_FIRST + 122:
        sName = "cut123";
        break;
    case CUTSCENE_ANIMATION_FIRST + 123:
        sName = "cut124";
        break;
    case CUTSCENE_ANIMATION_FIRST + 124:
        sName = "cut125";
        break;
    case CUTSCENE_ANIMATION_FIRST + 125:
        sName = "cut126";
        break;
    case CUTSCENE_ANIMATION_FIRST + 126:
        sName = "cut127";
        break;
    case CUTSCENE_ANIMATION_FIRST + 127:
        sName = "cut128";
        break;
    case CUTSCENE_ANIMATION_W_FIRST:
        sName = "cut001w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 1:
        sName = "cut002w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 2:
        sName = "cut003w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 3:
        sName = "cut004w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 4:
        sName = "cut005w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 5:
        sName = "cut006w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 6:
        sName = "cut007w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 7:
        sName = "cut008w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 8:
        sName = "cut009w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 9:
        sName = "cut010w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 10:
        sName = "cut011w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 11:
        sName = "cut012w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 12:
        sName = "cut013w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 13:
        sName = "cut014w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 14:
        sName = "cut015w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 15:
        sName = "cut016w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 16:
        sName = "cut017w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 17:
        sName = "cut018w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 18:
        sName = "cut019w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 19:
        sName = "cut020w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 20:
        sName = "cut021w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 21:
        sName = "cut022w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 22:
        sName = "cut023w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 23:
        sName = "cut024w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 24:
        sName = "cut025w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 25:
        sName = "cut026w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 26:
        sName = "cut027w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 27:
        sName = "cut028w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 28:
        sName = "cut039w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 29:
        sName = "cut030w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 30:
        sName = "cut031w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 31:
        sName = "cut032w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 32:
        sName = "cut033w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 33:
        sName = "cut034w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 34:
        sName = "cut035w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 35:
        sName = "cut036w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 36:
        sName = "cut037w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 37:
        sName = "cut038w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 38:
        sName = "cut039w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 39:
        sName = "cut040w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 40:
        sName = "cut041w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 41:
        sName = "cut042w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 42:
        sName = "cut043w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 43:
        sName = "cut044w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 44:
        sName = "cut045w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 45:
        sName = "cut046w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 46:
        sName = "cut047w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 47:
        sName = "cut048w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 48:
        sName = "cut049w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 49:
        sName = "cut050w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 50:
        sName = "cut051w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 51:
        sName = "cut052w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 52:
        sName = "cut053w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 53:
        sName = "cut054w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 54:
        sName = "cut055w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 55:
        sName = "cut056w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 56:
        sName = "cut057w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 57:
        sName = "cut058w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 58:
        sName = "cut059w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 59:
        sName = "cut060w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 60:
        sName = "cut061w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 61:
        sName = "cut062w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 62:
        sName = "cut063w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 63:
        sName = "cut064w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 64:
        sName = "cut065w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 65:
        sName = "cut066w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 66:
        sName = "cut067w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 67:
        sName = "cut068w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 68:
        sName = "cut069w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 69:
        sName = "cut070w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 70:
        sName = "cut071w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 71:
        sName = "cut072w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 72:
        sName = "cut073w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 73:
        sName = "cut074w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 74:
        sName = "cut075w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 75:
        sName = "cut076w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 76:
        sName = "cut077w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 77:
        sName = "cut078w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 78:
        sName = "cut079w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 79:
        sName = "cut080w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 80:
        sName = "cut081w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 81:
        sName = "cut082w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 82:
        sName = "cut083w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 83:
        sName = "cut084w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 84:
        sName = "cut085w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 85:
        sName = "cut086w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 86:
        sName = "cut087w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 87:
        sName = "cut088w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 88:
        sName = "cut089w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 89:
        sName = "cut090w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 90:
        sName = "cut091w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 91:
        sName = "cut092w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 92:
        sName = "cut093w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 93:
        sName = "cut094w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 94:
        sName = "cut095w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 95:
        sName = "cut096w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 96:
        sName = "cut097w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 97:
        sName = "cut098w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 98:
        sName = "cut099w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 99:
        sName = "cut100w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 100:
        sName = "cut101w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 101:
        sName = "cut102w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 102:
        sName = "cut103w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 103:
        sName = "cut104w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 104:
        sName = "cut105w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 105:
        sName = "cut106w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 106:
        sName = "cut107w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 107:
        sName = "cut108w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 108:
        sName = "cut109w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 109:
        sName = "cut110w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 110:
        sName = "cut111w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 111:
        sName = "cut112w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 112:
        sName = "cut113w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 113:
        sName = "cut114w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 114:
        sName = "cut115w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 115:
        sName = "cut116w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 116:
        sName = "cut117w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 117:
        sName = "cut118w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 118:
        sName = "cut119w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 119:
        sName = "cut120w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 120:
        sName = "cut121w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 121:
        sName = "cut122w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 122:
        sName = "cut123w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 123:
        sName = "cut124w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 124:
        sName = "cut125w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 125:
        sName = "cut126w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 126:
        sName = "cut127w";
        break;
    case CUTSCENE_ANIMATION_W_FIRST + 127:
        sName = "cut128w";
        break;
    case CUTSCENE_ANIMATION_L_FIRST:
        sName = "cut001l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 1:
        sName = "cut002l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 2:
        sName = "cut003l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 3:
        sName = "cut004l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 4:
        sName = "cut005l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 5:
        sName = "cut006l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 6:
        sName = "cut007l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 7:
        sName = "cut008l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 8:
        sName = "cut009l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 9:
        sName = "cut010l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 10:
        sName = "cut011l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 11:
        sName = "cut012l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 12:
        sName = "cut013l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 13:
        sName = "cut014l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 14:
        sName = "cut015l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 15:
        sName = "cut016l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 16:
        sName = "cut017l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 17:
        sName = "cut018l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 18:
        sName = "cut019l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 19:
        sName = "cut020l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 20:
        sName = "cut021l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 21:
        sName = "cut022l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 22:
        sName = "cut023l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 23:
        sName = "cut024l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 24:
        sName = "cut025l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 25:
        sName = "cut026l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 26:
        sName = "cut027l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 27:
        sName = "cut028l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 28:
        sName = "cut039l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 29:
        sName = "cut030l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 30:
        sName = "cut031l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 31:
        sName = "cut032l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 32:
        sName = "cut033l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 33:
        sName = "cut034l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 34:
        sName = "cut035l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 35:
        sName = "cut036l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 36:
        sName = "cut037l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 37:
        sName = "cut038l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 38:
        sName = "cut039l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 39:
        sName = "cut040l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 40:
        sName = "cut041l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 41:
        sName = "cut042l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 42:
        sName = "cut043l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 43:
        sName = "cut044l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 44:
        sName = "cut045l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 45:
        sName = "cut046l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 46:
        sName = "cut047l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 47:
        sName = "cut048l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 48:
        sName = "cut049l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 49:
        sName = "cut050l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 50:
        sName = "cut051l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 51:
        sName = "cut052l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 52:
        sName = "cut053l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 53:
        sName = "cut054l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 54:
        sName = "cut055l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 55:
        sName = "cut056l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 56:
        sName = "cut057l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 57:
        sName = "cut058l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 58:
        sName = "cut059l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 59:
        sName = "cut060l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 60:
        sName = "cut061l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 61:
        sName = "cut062l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 62:
        sName = "cut063l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 63:
        sName = "cut064l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 64:
        sName = "cut065l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 65:
        sName = "cut066l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 66:
        sName = "cut067l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 67:
        sName = "cut068l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 68:
        sName = "cut069l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 69:
        sName = "cut070l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 70:
        sName = "cut071l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 71:
        sName = "cut072l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 72:
        sName = "cut073l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 73:
        sName = "cut074l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 74:
        sName = "cut075l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 75:
        sName = "cut076l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 76:
        sName = "cut077l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 77:
        sName = "cut078l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 78:
        sName = "cut079l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 79:
        sName = "cut080l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 80:
        sName = "cut081l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 81:
        sName = "cut082l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 82:
        sName = "cut083l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 83:
        sName = "cut084l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 84:
        sName = "cut085l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 85:
        sName = "cut086l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 86:
        sName = "cut087l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 87:
        sName = "cut088l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 88:
        sName = "cut089l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 89:
        sName = "cut090l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 90:
        sName = "cut091l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 91:
        sName = "cut092l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 92:
        sName = "cut093l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 93:
        sName = "cut094l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 94:
        sName = "cut095l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 95:
        sName = "cut096l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 96:
        sName = "cut097l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 97:
        sName = "cut098l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 98:
        sName = "cut099l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 99:
        sName = "cut100l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 100:
        sName = "cut101l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 101:
        sName = "cut102l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 102:
        sName = "cut103l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 103:
        sName = "cut104l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 104:
        sName = "cut105l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 105:
        sName = "cut106l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 106:
        sName = "cut107l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 107:
        sName = "cut108l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 108:
        sName = "cut109l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 109:
        sName = "cut110l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 110:
        sName = "cut111l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 111:
        sName = "cut112l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 112:
        sName = "cut113l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 113:
        sName = "cut114l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 114:
        sName = "cut115l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 115:
        sName = "cut116l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 116:
        sName = "cut117l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 117:
        sName = "cut118l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 118:
        sName = "cut119l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 119:
        sName = "cut120l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 120:
        sName = "cut121l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 121:
        sName = "cut122l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 122:
        sName = "cut123l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 123:
        sName = "cut124l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 124:
        sName = "cut125l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 125:
        sName = "cut126l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 126:
        sName = "cut127l";
        break;
    case CUTSCENE_ANIMATION_L_FIRST + 127:
        sName = "cut128l";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST:
        sName = "cut001wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 1:
        sName = "cut002wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 2:
        sName = "cut003wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 3:
        sName = "cut004wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 4:
        sName = "cut005wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 5:
        sName = "cut006wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 6:
        sName = "cut007wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 7:
        sName = "cut008wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 8:
        sName = "cut009wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 9:
        sName = "cut010wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 10:
        sName = "cut011wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 11:
        sName = "cut012wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 12:
        sName = "cut013wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 13:
        sName = "cut014wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 14:
        sName = "cut015wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 15:
        sName = "cut016wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 16:
        sName = "cut017wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 17:
        sName = "cut018wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 18:
        sName = "cut019wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 19:
        sName = "cut020wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 20:
        sName = "cut021wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 21:
        sName = "cut022wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 22:
        sName = "cut023wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 23:
        sName = "cut024wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 24:
        sName = "cut025wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 25:
        sName = "cut026wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 26:
        sName = "cut027wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 27:
        sName = "cut028wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 28:
        sName = "cut039wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 29:
        sName = "cut030wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 30:
        sName = "cut031wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 31:
        sName = "cut032wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 32:
        sName = "cut033wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 33:
        sName = "cut034wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 34:
        sName = "cut035wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 35:
        sName = "cut036wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 36:
        sName = "cut037wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 37:
        sName = "cut038wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 38:
        sName = "cut039wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 39:
        sName = "cut040wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 40:
        sName = "cut041wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 41:
        sName = "cut042wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 42:
        sName = "cut043wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 43:
        sName = "cut044wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 44:
        sName = "cut045wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 45:
        sName = "cut046wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 46:
        sName = "cut047wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 47:
        sName = "cut048wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 48:
        sName = "cut049wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 49:
        sName = "cut050wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 50:
        sName = "cut051wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 51:
        sName = "cut052wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 52:
        sName = "cut053wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 53:
        sName = "cut054wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 54:
        sName = "cut055wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 55:
        sName = "cut056wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 56:
        sName = "cut057wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 57:
        sName = "cut058wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 58:
        sName = "cut059wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 59:
        sName = "cut060wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 60:
        sName = "cut061wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 61:
        sName = "cut062wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 62:
        sName = "cut063wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 63:
        sName = "cut064wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 64:
        sName = "cut065wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 65:
        sName = "cut066wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 66:
        sName = "cut067wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 67:
        sName = "cut068wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 68:
        sName = "cut069wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 69:
        sName = "cut070wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 70:
        sName = "cut071wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 71:
        sName = "cut072wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 72:
        sName = "cut073wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 73:
        sName = "cut074wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 74:
        sName = "cut075wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 75:
        sName = "cut076wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 76:
        sName = "cut077wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 77:
        sName = "cut078wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 78:
        sName = "cut079wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 79:
        sName = "cut080wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 80:
        sName = "cut081wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 81:
        sName = "cut082wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 82:
        sName = "cut083wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 83:
        sName = "cut084wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 84:
        sName = "cut085wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 85:
        sName = "cut086wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 86:
        sName = "cut087wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 87:
        sName = "cut088wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 88:
        sName = "cut089wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 89:
        sName = "cut090wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 90:
        sName = "cut091wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 91:
        sName = "cut092wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 92:
        sName = "cut093wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 93:
        sName = "cut094wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 94:
        sName = "cut095wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 95:
        sName = "cut096wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 96:
        sName = "cut097wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 97:
        sName = "cut098wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 98:
        sName = "cut099wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 99:
        sName = "cut100wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 100:
        sName = "cut101wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 101:
        sName = "cut102wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 102:
        sName = "cut103wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 103:
        sName = "cut104wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 104:
        sName = "cut105wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 105:
        sName = "cut106wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 106:
        sName = "cut107wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 107:
        sName = "cut108wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 108:
        sName = "cut109wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 109:
        sName = "cut110wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 110:
        sName = "cut111wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 111:
        sName = "cut112wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 112:
        sName = "cut113wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 113:
        sName = "cut114wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 114:
        sName = "cut115wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 115:
        sName = "cut116wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 116:
        sName = "cut117wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 117:
        sName = "cut118wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 118:
        sName = "cut119wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 119:
        sName = "cut120wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 120:
        sName = "cut121wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 121:
        sName = "cut122wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 122:
        sName = "cut123wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 123:
        sName = "cut124wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 124:
        sName = "cut125wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 125:
        sName = "cut126wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 126:
        sName = "cut127wl";
        break;
    case CUTSCENE_ANIMATION_WL_FIRST + 127:
        sName = "cut128wl";
        break;
    }

    return sName;
}
// PC 0x0067F060 GOG 0x0067EE40 Xbox 0x00056320
BOOL CGuiInGame::InitializeShotCamera()
{
    if (!m_bShotCameraInitialized)
    {
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pModule != NULL)
        {
            int nDialogCameraType = m_bOldHitCheck;
            pModule->SetDialogCamera(nDialogCameraType);
        }
        m_bShotCameraInitialized = TRUE;
    }
    return m_bShotCameraInitialized;
}
// PC 0x0067F0A0 GOG 0x0067EE80 Xbox 0x00054630
void CGuiInGame::LoadAmbientTrackForDialog(const CResRef& cAmbientTrack)
{
    if (m_pDialogAmbientTrack != NULL)
    {
        delete m_pDialogAmbientTrack;
        m_pDialogAmbientTrack = NULL;
    }

    if (cAmbientTrack.IsValid())
    {
        m_pDialogAmbientTrack = new CExoStreamingSoundSource(TRUE);
        if (m_pDialogAmbientTrack != NULL)
        {
            m_pDialogAmbientTrack->SetPriorityGroup(
                CExoStreamingSoundSource::PRIORITY_GROUP_DIALOG_AMBIENT);
#ifdef _XBOX
            m_pDialogAmbientTrack->Play(cAmbientTrack, 11, FALSE, 1, FALSE);
#else
            m_pDialogAmbientTrack->Play(cAmbientTrack, RESTYPE_MP3, FALSE, TRUE, FALSE);
#endif
        }
    }
}
// PC 0x0067F160 GOG 0x0067EF40 Xbox 0x00056430
void CGuiInGame::SetComputerCameraShot(int nCamera, unsigned long nWaitFlags,
                                     int nVideoEffect)
{
    if (m_nPlaceableCameras != 0)
    {
        if (nVideoEffect != CAMERA_VIDEO_EFFECT_UNCHANGED &&
            nVideoEffect != CAMERA_VIDEO_EFFECT_SECURITY_NO_LABEL)
            m_pComputerScreen->SetLiveFeedMessageVisible(TRUE);
        else
            m_pComputerScreen->SetLiveFeedMessageVisible(FALSE);
        m_pGuiManager->RemovePanel(m_pDialog);
        m_pGuiManager->AddPanel(m_pComputerScreen, 0, TRUE);
        m_pComputerScreen->SetOwner(m_pDialog->m_nOwner);
        CSWBehaviorCameraDialog* pCamera = reinterpret_cast<CSWBehaviorCameraDialog*>(
            g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->
                GetBehavior(AUR_BEHAVIOR_CAMERA_DIALOG));
        if (pCamera != NULL)
        {
            BOOL bFound = FALSE;
            int nIndex;
            for (nIndex = 0; nIndex < m_nPlaceableCameras; nIndex++)
            {
                if (m_aPlaceableCameras[nIndex].m_nCameraID == nCamera)
                {
                    bFound = TRUE;
                    break;
                }
            }
            Vector vPosition;
            Quaternion qOrientation;
            float fFieldOfView = GUI_COMPUTER_CAMERA_DEFAULT_FOV;
            float fMicRange = 0.0f;
            if (bFound)
            {
                vPosition = m_aPlaceableCameras[nIndex].m_vPosition;
                vPosition.m_fZ += m_aPlaceableCameras[nIndex].m_fHeight;
                qOrientation = m_aPlaceableCameras[nIndex].m_qOrientation;
                qOrientation = YawPitchRoll(Yaw(qOrientation),
                    Pitch(qOrientation) + m_aPlaceableCameras[nIndex].m_fPitch,
                    Roll(m_aPlaceableCameras[nIndex].m_qOrientation));
                fFieldOfView = m_aPlaceableCameras[nIndex].m_fFieldOfView;
                fMicRange = m_aPlaceableCameras[nIndex].m_fMicRange;
            }
            pCamera->SetShot(CSWBehaviorCameraDialog::FIXED_CAMERA_SHOT,
                vPosition, qOrientation, fFieldOfView);
            m_bComputerCameraShot = TRUE;
            m_vComputerCameraShot = vPosition;
            m_fComputerCameraMicRange = fMicRange;
            if (nVideoEffect == CAMERA_VIDEO_EFFECT_DEFAULT)
                nVideoEffect = 0;
            if (nVideoEffect != CAMERA_VIDEO_EFFECT_UNCHANGED)
                g_pAppManager->GetClientExoApp()->EnableVideoEffect(nVideoEffect);
            else
                g_pAppManager->GetClientExoApp()->DisableVideoEffect();
        }
        m_nComputerCameraWaitFlags = nWaitFlags;
    }
}
// PC 0x0067F430 GOG 0x0067F210 Xbox 0x00056710
void CGuiInGame::ResetComputerCameraShot()
{
    if (m_pGuiManager->PanelExists(m_pComputerScreen))
    {
        m_pGuiManager->RemovePanel(m_pComputerScreen);
        m_pGuiManager->AddPanel(m_pDialog, CSWGuiManager::PANEL_MODE_FOREGROUND, TRUE);
        if (!m_bVideoEffectEnabled)
            g_pAppManager->GetClientExoApp()->DisableVideoEffect();
    }
}
// PC 0x0067F480 GOG 0x0067F260 Xbox 0x00056760
void CGuiInGame::EndDialogCamera()
{
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    pModule->RestoreCamera();
    m_bAnimatedCameraActive = FALSE;
    m_fAnimatedCameraTime = 0.0f;
    m_bShotCameraInitialized = FALSE;
    m_bAnimatedCameraLoaded = FALSE;
    m_nDialogCameraState = 0;
    m_nDialogCameraAnimation = CREATURE_ANIMATION_NO_IDLE_FALLBACK;
    m_oidDialogCamera = OBJECT_INVALID;
    m_oidDialogObject1 = OBJECT_INVALID;
    m_oidDialogObject2 = OBJECT_INVALID;
    m_oidPreviousDialogObject1 = OBJECT_INVALID;
    m_oidPreviousDialogObject2 = OBJECT_INVALID;
}
// PC 0x0067F4F0 GOG 0x0067F2D0 Xbox 0x000546B0
void CGuiInGame::ShutDownGlobal()
{
    if (m_pMessageBox != NULL)
    {
        delete m_pMessageBox;
        m_pMessageBox = NULL;
    }
    if (m_pDatapad != NULL)
    {
        delete m_pDatapad;
        m_pDatapad = NULL;
    }
    if (m_pDeathDisplay != NULL)
    {
        delete m_pDeathDisplay;
        m_pDeathDisplay = NULL;
    }
    if (m_pSkillInfoBox != NULL)
    {
        delete m_pSkillInfoBox;
        m_pSkillInfoBox = NULL;
    }
    if (m_pTutorialBox != NULL)
    {
        delete m_pTutorialBox;
        m_pTutorialBox = NULL;
    }
    if (m_pControllerLossBox != NULL)
    {
        delete m_pControllerLossBox;
        m_pControllerLossBox = NULL;
    }
    m_pGuiManager = NULL;
}
// PC 0x0067F580 GOG 0x0067F360 Xbox 0x00054740
SFeedbackMessage* CGuiInGame::GetMessageBuffer()
{
    return (SFeedbackMessage*)m_pMessageBuffer;
}
// PC 0x0067F590 GOG 0x0067F370 Xbox 0x00054750
int CGuiInGame::GetMessageBufferSize()
{
    return m_MessageBufferSize;
}

// Dead code: not in the PC executable
void CGuiInGame::HandleDialogClose(BOOL bClose)
{
    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->RemovePanel(m_pDialog);
    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->RemovePanel(m_pComputerScreen);
}

// Dead code: not in the PC executable
void CGuiInGame::HandleInventoryClose(BOOL bClose)
{
}
// PC 0x0067F5A0 GOG 0x0067F380 Xbox 0x00056AE0
BOOL CGuiInGame::LoadStuntModelsForDialog()
{
    char sModel[17];
    for (unsigned long nModel = 0; nModel < m_nStuntModels; nModel++)
    {
        CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
        CSWCObject* pObject = pClientApp->GetGameObject(
            m_pnStuntModelIDs[nModel]);
        if (pObject != NULL)
        {
            CSWCObject* pClientObject = pObject->AsSWCObject();
            if (pClientObject != NULL)
            {
                m_pStuntModelResRefs[nModel].CopyToString(sModel);
                if (sModel[0] != 0)
                {
                    CAurObject* pModel = pClientObject->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, FALSE);
                    if (pModel == NULL)
                        return FALSE;
                    pModel->LoadAddInAnimations(sModel);
                    pModel = pClientObject->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, FALSE);
                    if (pModel != NULL)
                        pModel->LoadAddInAnimations(sModel);
                }
            }
        }
    }
    return TRUE;
}
// PC 0x0067F670 GOG 0x0067F450 Xbox 0x00056BD0
void CGuiInGame::UnloadStuntModelsForDialog()
{
    for (unsigned long nModel = 0; nModel < m_nStuntModels; nModel++)
    {
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(
            m_pnStuntModelIDs[nModel]);
        if (pObject != NULL)
        {
            CSWCObject* pClientObject = pObject->AsSWCObject();
            if (pClientObject != NULL)
            {
                CAurObject* pModel = pClientObject->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, FALSE);
                if (pModel != NULL)
                {
                    pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f);
                    pModel->RemoveAddInAnimations();
                }
                CAurObject* pHeadModel = pClientObject->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, FALSE);
                if (pHeadModel != NULL)
                {
                    pHeadModel->PlayAnimation(NULL, 1.0f, 0, 0.0f);
                    pHeadModel->RemoveAddInAnimations();
                }
                CExoString sAnimation;
                unsigned short nAnimation;
                if (pClientObject->AsSWCCreature() != NULL)
                {
                    sAnimation = pClientObject->GetAnimationBase()->GetAnimationName(
                        CREATURE_ANIMATION_LOOPING_PAUSE);
                    nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
                }
                if (pClientObject->AsSWCPlaceable() != NULL)
                {
                    CSWSPlaceable* pServerPlaceable = pClientObject->AsSWCPlaceable()->GetServerPlaceable();
                    if (pServerPlaceable != NULL)
                    {
                        nAnimation = pServerPlaceable->GetAnimation();
                        sAnimation = pClientObject->AsSWCPlaceable()->GetAnimationBase()->GetAnimationName(nAnimation);
                    }
                    else
                    {
                        sAnimation = pClientObject->AsSWCPlaceable()->GetAnimationBase()->GetAnimationName(
                            PLACEABLE_ANIMATION_BASE);
                        nAnimation = PLACEABLE_ANIMATION_BASE;
                    }
                }
                if (pModel != NULL)
                    pModel->PlayAnimation(sAnimation.CStr(), 1.0f, Gob::ANIMATION_FLAG_NO_BLEND, 0.0f);
                if (pHeadModel != NULL)
                    pHeadModel->PlayAnimation(sAnimation.CStr(), 1.0f, Gob::ANIMATION_FLAG_NO_BLEND, 0.0f);
                if (pClientObject->AsSWCCreature() != NULL)
                    pClientObject->SetAnimation(nAnimation, 0, 0);
                if (pClientObject->AsSWCPlaceable() != NULL)
                    pClientObject->AsSWCPlaceable()->SetAnimation(nAnimation, 0, 0);
            }
        }
    }
    if (m_pnStuntModelIDs != NULL)
    {
        delete [] m_pnStuntModelIDs;
        m_pnStuntModelIDs = NULL;
    }
    if (m_pStuntModelResRefs != NULL)
    {
        delete [] m_pStuntModelResRefs;
        m_pStuntModelResRefs = NULL;
    }
    m_nStuntModels = 0;
}

// Dead code: not in the PC executable
void CGuiInGame::ShowReplyChosen(unsigned long nReply, unsigned long nReplyCount,
                                 const CExoString& sText)
{
}
// PC 0x0067F930 GOG 0x0067F710 Xbox 0x00056E50
void CGuiInGame::SetSWGuiStatus(int nStatus, BOOL bActive)
{
    switch (nStatus)
    {
    case GUISTATUS_SHOW_MAIN_INTERFACE:
        if (m_nSWGuiState != GUISTATE_HIDDEN)
            m_nSWGuiState = GUISTATE_MAIN_INTERFACE;
        break;
    case GUISTATUS_DIALOG:
        m_nSWGuiState = GUISTATE_DIALOG;
        break;
    case GUISTATUS_HIDE_MAIN_INTERFACE:
        if (m_nSWGuiState != GUISTATE_DIALOG)
            m_nSWGuiState = GUISTATE_HIDDEN;
        break;
    case GUISTATUS_RESTORE_MAIN_INTERFACE:
        if (m_nSWGuiState != GUISTATE_DIALOG)
            m_nSWGuiState = GUISTATE_MAIN_INTERFACE;
        break;
    default:
        return;
    }

    if (m_bItemCreateMenuAvailable && m_pGuiManager != NULL)
    {
        if (m_nSWGuiState == GUISTATE_MAIN_INTERFACE)
        {
            if (m_pGuiManager->PanelExists(m_pMainInterface) == 0)
            {
                m_pGuiManager->AddPanel(m_pMainInterface, SWGUI_PANEL_MODE_OVERLAY, TRUE);
                m_pGuiManager->SendPanelToBack(m_pMainInterface);
            }
#ifndef _XBOX
            if (m_nPauseState != 0 && m_pPausePanel != NULL)
            {
                if (m_pGuiManager->PanelExists(m_pPausePanel) == 0)
                {
                    m_pGuiManager->AddPanel(m_pPausePanel, SWGUI_PANEL_MODE_OVERLAY, TRUE);
                    m_pGuiManager->SendPanelToBack(m_pPausePanel);
                }
            }
#endif
        }
        else
        {
            if (m_pGuiManager->PanelExists(m_pMainInterface) != 0)
                m_pGuiManager->RemovePanel(m_pMainInterface);
            if (bActive)
            {
                if (m_pGuiManager->PanelExists(m_pPausePanel) != 0)
                    m_pPausePanel->SetToBeRemoved(FALSE);
            }
        }
    }
}
// PC 0x0067FA60 GOG 0x0067F840 Xbox 0x00054760
void CGuiInGame::ShowBarkBubble(OBJECT_ID oidObject,
                                 const CExoString& sText,
                                 const CResRef& cSound, BOOL bForceVisible)
{
    if (m_bItemCreateMenuAvailable)
    {
        m_pBarkBubble->SetBark(oidObject, sText, cSound, bForceVisible);
        m_pGuiManager->AddPanel(m_pBarkBubble, 0, TRUE);
    }
}

// Dead code: not in the PC executable
void CGuiInGame::CreateDeathMenuGUI()
{
}
// PC 0x0067FAA0 GOG 0x0067F880 Xbox 0x00057360
void CGuiInGame::ShowGalaxyMapGui(int nPlanet)
{
    if (m_bItemCreateMenuAvailable && m_pPartySelection == 0 &&
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState == 0)
    {
        if (!g_pAppManager->GetClientExoApp()->GetPausedByCombat())
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, 0, FALSE);
        g_pAppManager->GetClientExoApp()->IndicateObject(NULL, 0);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
        SetSWGuiStatus(GUISTATUS_HIDE_MAIN_INTERFACE, TRUE);
        m_pBarkBubble->SetBark(OBJECT_INVALID, "", "", FALSE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
        if (m_pGalaxyMap == NULL)
            m_pGalaxyMap = new CSWGuiInGameGalaxyMap(m_pGuiManager);
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetPartyTable()->SetSelectedPlanet(nPlanet);
        m_pGuiManager->AddPanel(m_pGalaxyMap, CSWGuiManager::PANEL_MODE_FOREGROUND, TRUE);

        m_pGuiManager->PlayGuiSound(CSWGuiManager::GUISOUND_PAZAAK_START);
    }
}
// PC 0x0067FC30 GOG 0x0067FA10 Xbox 0x000574B0
void CGuiInGame::HideGalaxyMapGui()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (g_pAppManager->GetClientExoApp()->GetPausedByCombat())
        {
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
        }
        SetSWGuiStatus(GUISTATUS_RESTORE_MAIN_INTERFACE, TRUE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
        m_pGuiManager->RemovePanel(m_pGalaxyMap);
        if (!g_bCreateAllGUIs)
        {
            delete m_pGalaxyMap;
            m_pGalaxyMap = NULL;
        }

        m_pGuiManager->PlayGuiSound(5);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    }
}
// PC 0x0067FCE0 GOG 0x0067FAC0 Xbox 0x000575D0
void CGuiInGame::ShowItemCreateMenu()
{
    if (m_bItemCreateMenuAvailable)
    {
        m_pGuiManager->AddPanel(m_pItemCreateMenu, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
    }
}
// PC 0x0067FD10 GOG 0x0067FAF0 Xbox 0x00057600
void CGuiInGame::HideItemCreateMenu()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager->PanelExists(m_pItemCreateMenu) != 0)
        {
            m_pGuiManager->PopModalPanel();
            m_pGuiManager->RemovePanel(m_pItemCreateMenu);
            if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME, TRUE);
#endif
            }
            else
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
            }
        }
    }
}
// PC 0x0067FD80 GOG 0x0067FB60 Xbox 0x00057670
void CGuiInGame::ShowSubItemCreateMenu(unsigned long nSubType)
{
    if (m_bItemCreateMenuAvailable)
    {
        m_pSubItemCreateMenu->LoadItems(nSubType);
        m_pGuiManager->AddPanel(m_pSubItemCreateMenu, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
    }
}
// PC 0x0067FDC0 GOG 0x0067FBA0 Xbox 0x000576C0
void CGuiInGame::HideSubItemCreateMenu()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager->PanelExists(m_pSubItemCreateMenu) != 0)
        {
            m_pGuiManager->PopModalPanel();
            m_pGuiManager->RemovePanel(m_pSubItemCreateMenu);
            if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME, TRUE);
#endif
            }
            else
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
            }
            m_pSubItemCreateMenu->ClearItems();
        }
    }
}

// Dead code: not in the PC executable
void CGuiInGame::ShowExamineBox(unsigned long nStrRef, int nReturnInputClass)
{
    if (m_bItemCreateMenuAvailable)
    {
        m_pExamineBox->SetMessage(nStrRef);
        m_pExamineBox->m_nReturnInputMode = nReturnInputClass;
        m_pGuiManager->AddPanel(m_pExamineBox, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
    }
}
// PC 0x0067FE40 GOG 0x0067FC20 Xbox 0x00057740
void CGuiInGame::HideExamineBox()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager->PanelExists(m_pExamineBox) != 0)
        {
            m_pGuiManager->PopModalPanel();
            m_pGuiManager->RemovePanel(m_pExamineBox);
            if (m_pExamineBox->m_nReturnInputMode == 1)
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
                return;
            }
#ifdef _XBOX
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
        }
    }
}
// PC 0x0067FEB0 GOG 0x0067FC90 Xbox 0x000577A0
void CGuiInGame::ShowContainerGui(OBJECT_ID oidContainer, int nGuiType)
{
    if (m_bItemCreateMenuAvailable)
    {
        m_pContainer->SetContainer(oidContainer, nGuiType);
        m_pGuiManager->AddPanel(m_pContainer, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, 3, FALSE);
    }
}
// PC 0x0067FF10 GOG 0x0067FCF0 Xbox 0x00057800
void CGuiInGame::HideContainerGui()
{
    if (m_bItemCreateMenuAvailable &&
        m_pGuiManager->PanelExists(m_pContainer) != 0)
    {
        m_pGuiManager->PopModalPanel();
        m_pGuiManager->RemovePanel(m_pContainer);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
    }
}
// PC 0x0067FF70 GOG 0x0067FD50 Xbox 0x00057860
BOOL CGuiInGame::IsAnimationPlayingInDialog()
{
    BOOL bPlaying = FALSE;
    unsigned long i = 0;
    while (i < m_nDialogAnimations)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCObject* pGameObject =
            pClientExoApp->GetGameObject(m_pDialogAnimations[i]);
        CSWCCreature* pClientObject = pGameObject->AsSWCCreature();
        if (pClientObject != NULL)
        {
            bPlaying = pClientObject->AnimationDialog(pClientObject->m_nCurrentAnimation);
            if (!bPlaying)
            {
                return FALSE;
            }
        }
#ifdef _XBOX
        else
        {
            EXOXBOXASSERT(0);
        }
#endif
        i++;
    }
    if (i == m_nDialogAnimations)
    {
        return TRUE;
    }
    return bPlaying;
}

// Dead code: not in the PC executable
BOOL CGuiInGame::IsDialogStuntAnimation(unsigned short nAnimation)
{
    return nAnimation >= CUTSCENE_ANIMATION_FIRST &&
           nAnimation <= CUTSCENE_ANIMATION_WL_LAST;
}
// PC 0x0067FFF0 GOG 0x0067FDD0 Xbox 0x000547A0
BOOL CGuiInGame::IsLoopingDialogStuntAnimation(unsigned short nAnimation)
{
    return (nAnimation >= 0x578u) && (nAnimation <= 0x6BFu);
}

// Dead code: not in the PC executable
BOOL CGuiInGame::IsFireForgetDialogStuntAnimation(unsigned short nAnimation)
{
    return nAnimation >= CUTSCENE_ANIMATION_FIRST &&
           nAnimation <= CUTSCENE_ANIMATION_W_LAST;
}
// PC 0x00680010 GOG 0x0067FDF0 Xbox 0x00057B40
BOOL CGuiInGame::IsOverlayDialogAnimation(unsigned short nAnimation)
{
    if (nAnimation >= SERVER_ANIMATION_FIRST &&
        nAnimation < g_pRules->m_p2DArrays->m_pDialogAnimations->GetNumRows() +
                         SERVER_ANIMATION_FIRST)
    {
        C2DA* pAnimations = g_pRules->m_p2DArrays->m_pDialogAnimations;
        unsigned short nRow = nAnimation - SERVER_ANIMATION_FIRST;
        BOOL bOverlay;
        BOOL bDialog;
        if (pAnimations->GetINTEntry(
                nRow, CTwoDimArrays::COL2DA_DIALOGANIMATIONS_OVERLAY,
                &bOverlay))
        {
            pAnimations = g_pRules->m_p2DArrays->m_pDialogAnimations;
            if (pAnimations->GetINTEntry(
                    nRow, CTwoDimArrays::COL2DA_DIALOGANIMATIONS_DIALOG,
                    &bDialog) && bOverlay && bDialog)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x006800C0 GOG 0x0067FEA0 Xbox 0x00057D30
void CGuiInGame::HideLoadModuleDebugMenu()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager->PanelExists(m_pLoadModuleDebugMenu) != 0)
        {
            m_pGuiManager->PopModalPanel();
            m_pGuiManager->RemovePanel(m_pLoadModuleDebugMenu);
            if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME, TRUE);
#endif
            }
            else
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
            }
        }
    }
}
// PC 0x00680130 GOG 0x0067FF10 Xbox 0x00057DA0
void CGuiInGame::HidePowersFeatsSkillsDebugMenu()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager->PanelExists(m_pPowersFeatsSkillsDebugMenu) != 0)
        {
            m_pGuiManager->PopModalPanel();
            m_pGuiManager->RemovePanel(m_pPowersFeatsSkillsDebugMenu);
            if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME, TRUE);
#endif
            }
            else
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
            }
        }
    }
}
// PC 0x006801A0 GOG 0x0067FF80 Xbox 0x00057E10
void CGuiInGame::UnlockDialogParticipantOrientations()
{
    CSWCObject* pObject =
        g_pAppManager->m_pClientExoApp->GetGameObject(m_oidDialogObject1);
    if (pObject != NULL && pObject->AsSWCCreature() != NULL)
        pObject->AsSWCCreature()->SetLockOrientationToObject(OBJECT_INVALID, FALSE);

    OBJECT_ID oidObject = m_oidDialogObject2;
    pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsSWCCreature() != NULL)
        pObject->AsSWCCreature()->SetLockOrientationToObject(OBJECT_INVALID, FALSE);
}

// Dead code: not in the PC executable
void CGuiInGame::SetDialogFade(BOOL bFadeIn, float fDelay, float fLength,
                               const Vector& vColor)
{
    if (m_pDialogFade != NULL)
    {
        m_pDialogFade->SetFade(bFadeIn, fDelay, fLength, vColor);
    }
}
// PC 0x00680220 GOG 0x00680000 Xbox 0x000547C0
void CGuiInGame::DialogGuiDoneScroll()
{
    if (m_pDialogLetterbox != NULL)
    {
        m_bDialogScrollFinished = TRUE;
        m_pDialog->ShowDialogMessage();
    }
}
// PC 0x00680240 GOG 0x00680020 Xbox 0x000547E0
BOOL CGuiInGame::IsFadingInDialog()
{
    return m_pDialogFade != NULL && !m_pDialogFade->IsFadeDone();
}
// PC 0x00680260 GOG 0x00680040 Xbox 0x00054800
BOOL CGuiInGame::IsCameraDialog()
{
    return m_pDialog != NULL && m_pDialog == m_pCameraDialog;
}
// PC 0x00680280 GOG 0x00680060 Xbox 0x00057E90
BOOL CGuiInGame::IsInDialog(OBJECT_ID oidObject)
{
    return m_oidDialogObject1 == oidObject || m_oidDialogObject2 == oidObject;
}
// PC 0x006802B0 GOG 0x00680090 Xbox 0x00057EC0
BOOL CGuiInGame::ShowLevelUpGUI(BOOL bAutomatic)
{
    if (m_bItemCreateMenuAvailable &&
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_LevelUpMode != 0)
    {
        if (bAutomatic)
        {
            if (!m_bPaused)
            {
                g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                    SendPlayerToServerInput_TogglePauseRequest();
            }
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
        }
        else if (g_pAppManager->GetClientExoApp()->GetCharacterChangeInProgress())
        {
            return FALSE;
        }
        if (m_apScreenPanels[SCREEN_CHARACTER] == NULL)
        {
            m_apScreenPanels[SCREEN_CHARACTER] = new CSWGuiInGameCharacter(m_pGuiManager);
        }
        static_cast<CSWGuiInGameCharacter*>(m_apScreenPanels[SCREEN_CHARACTER])->
            ShowLevelUpGUI(bAutomatic);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
        return TRUE;
    }
    return FALSE;
}
// PC 0x006803D0 GOG 0x006801B0 Xbox 0x00057FA0
void CGuiInGame::ShowPartySelection(const CExoString& sExitScript, BOOL bFromScript,
                                    int nForceNPC1, int nForceNPC2, BOOL bAllowCancel)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    if (m_bItemCreateMenuAvailable)
    {
        int nControlledNPC = pServer->GetPartyTable()->m_nControlledNPC;
        if (nControlledNPC == -1 &&
            pServer->GetCreatureByGameObjectID(pServer->GetPlayerCreatureId()) != NULL &&
            pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId())->GetArea() != NULL &&
            (!pServer->GetCreatureByGameObjectID(
                pServer->GetPlayerCreatureId())->GetArea()->m_bUnescapable ||
             bFromScript) &&
            m_pGuiManager->PanelExists(m_apScreenPanels[IN_GAME_SCREEN_PARTY_SELECTION]) == 0)
        {
            if (bFromScript)
            {
                if (!m_bPaused)
                {
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                        SendPlayerToServerInput_TogglePauseRequest();
                }
                m_pGuiManager->PlayGuiSound(CSWGuiManager::GUISOUND_PAZAAK_START);
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
            }
            if (m_apScreenPanels[IN_GAME_SCREEN_PARTY_SELECTION] == NULL)
                m_apScreenPanels[IN_GAME_SCREEN_PARTY_SELECTION] = new CSWGuiPartySelection(m_pGuiManager);
            CSWGuiPartySelection* pPartySelection =
                (CSWGuiPartySelection*)m_apScreenPanels[IN_GAME_SCREEN_PARTY_SELECTION];
            pPartySelection->m_sRunScript = sExitScript;
            pPartySelection->m_bPlaySound = bFromScript;
            pPartySelection->SetForcedNPC(nForceNPC1, nForceNPC2);
            pPartySelection->m_bAllowCancel = bAllowCancel;
            pPartySelection->m_nInputClass = INPUT_CLASS_GAME;
            m_pGuiManager->AddPanel(pPartySelection, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
#ifdef _XBOX
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
        }
    }
}
// PC 0x00680570 GOG 0x00680350 Xbox 0x00058110
void CGuiInGame::StartGlobalFade(BOOL bFadeIn, float fFadeStart, float fFadeLength,
                                 const Vector& vColor)
{
    if (m_pDemoScreen != NULL && m_pDemoScreen->m_bShowing)
        return;
    if (m_pGlobalFade != NULL && !m_bFadeUntilScript)
    {
        if (!m_pGuiManager->PanelExists(m_pGlobalFade))
            m_pGuiManager->AddPanel(m_pGlobalFade, SWGUI_PANEL_MODE_OVERLAY, TRUE);
        m_pGlobalFade->SetVisible(TRUE);
        m_pGlobalFade->SetFade(bFadeIn, fFadeStart, fFadeLength, vColor);
    }
}
// PC 0x006805E0 GOG 0x006803C0 Xbox 0x00058180
void CGuiInGame::StopGlobalFade()
{
    if (m_pGlobalFade != NULL && !m_bFadeUntilScript)
    {
        m_pGlobalFade->ResetFade();
        m_pGuiManager->RemovePanel(m_pGlobalFade);
    }
}
// PC 0x00680610 GOG 0x006803F0 Xbox 0x00054820
BOOL CGuiInGame::IsGlobalFading()
{
    return m_pGlobalFade != NULL && !m_pGlobalFade->IsFadeDone();
}
BOOL CGuiInGame::IsGlobalFadeObscuring()  // PC 0x00680630 GOG 0x00680410 Xbox 0x000581B0
{
    return m_pGlobalFade->m_fAlpha > 0.001f;
}

#ifndef _XBOX
void CGuiInGame::StartCreditSequence(const Vector& vColor, const CExoString& sMusic)
{
}
#endif

#ifdef _XBOX
#include "nwcambientsound.h"

void CGuiInGame::StartCreditSequence(const Vector& vColor, const CExoString& sMusic)  // Xbox 0x00059C20
{
    if (!m_bCreditSequenceInProgress)
    {
        CSWGuiInGameCredits* pCredits = new CSWGuiInGameCredits(m_pGuiManager);
        if (pCredits != NULL)
        {
            if (!m_pGuiManager->PanelExists(pCredits))
            {
                m_pGuiManager->AddPanel(pCredits, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
            }
            pCredits->m_vColor = vColor;
            if (g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
                g_pAppManager->GetClientExoApp()->GetModule()->GetArea() != NULL &&
                g_pAppManager->GetClientExoApp()->GetModule()->GetArea()->m_pAmbientSound != NULL)
            {
                CSWCAmbientSound* pAmbientSound = g_pAppManager->GetClientExoApp()->GetModule()->GetArea()->m_pAmbientSound;
                pAmbientSound->StopSounds(FALSE);
            }
            if (m_pCreditsMusic != NULL)
            {
                delete m_pCreditsMusic;
                m_pCreditsMusic = NULL;
            }
            m_pCreditsMusic = new CExoStreamingSoundSource;
            if (m_pCreditsMusic != NULL)
            {
                m_pCreditsMusic->SetPriorityGroup(CExoStreamingSoundSource::PRIORITY_GROUP_DIALOG_AMBIENT);
                if (m_bPlayCreditsMusic == TRUE)
                {
                    m_pCreditsMusic->Play(sMusic.CStr(), 11, FALSE, 1, FALSE);
                }
            }
            m_bCreditSequenceInProgress = TRUE;
        }
    }
}

void CGuiInGame::PostDialogConversationText(const CExoString& sConversation)  // Xbox 0x00059A30
{
    if (m_bShowDialogDebugText)
    {
        EXOLOG("Conv: %s\n", sConversation.CStr());
    }
}

void CGuiInGame::PostDialogSoundText(const CExoString& sSound)  // Xbox 0x00059A50
{
    if (m_bShowDialogDebugText)
    {
        int nRow = m_nDialogReplyRow++;
        if (m_nDialogReplyRow - 16 >= 5)
        {
            m_nDialogReplyRow = 16;
        }
        int nClearRow = nRow + 1;
        if (nClearRow >= 21)
        {
            nClearRow = 16;
        }
        CExoString sText;
        sText.Format(" ");
        EXOLOG("%s\n", sText.CStr());
        if (nRow == 16)
        {
            sText.Format("Audio/Lip: - %s", sSound.CStr());
        }
        else
        {
            sText.Format("           - %s", sSound.CStr());
        }
        EXOLOG("%s\n", sText.CStr());
    }
}

BOOL CGuiInGame::HandleDialogSound(OBJECT_ID oidSpeaker, const CResRef& cSound)  // Xbox 0x0005C910
{
    CExoString sSound;
    cSound.CopyToString(sSound);
    PostDialogSoundText(sSound);
    OBJECT_ID oidObject = m_oidDialogObject1;
    CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
    if (pObject == NULL || pObject->AsSWCObject() == NULL)
        return FALSE;
    CSWCObject* pClientObject = pObject->AsSWCObject();
    if (cSound.IsValid() && pClientObject != NULL)
    {
        if (m_pDialogSound != NULL)
        {
            m_pDialogSound->Stop();
            delete m_pDialogSound;
        }
        m_pDialogSound = new CExoStreamingSoundSource(TRUE);
        m_pDialogSound->SetPriorityGroup(
            CExoStreamingSoundSource::PRIORITY_GROUP_DIALOG_VOICE);
        if (!m_pDialogSound->Play(cSound, 11, TRUE, 0, FALSE) &&
            !m_pDialogSound->Play(cSound, RESTYPE_WAV, TRUE, 0, FALSE))
        {
            return FALSE;
        }
        int nDebugOption = g_pExoInput->GetDebugOption();
        if (nDebugOption == 3)
        {
            m_pDialogSound->SetFixedVariance(1.5f);
        }
        else if (nDebugOption == 1)
        {
            m_pDialogSound->SetFixedVariance(0.75f);
        }
        SetDialogLipSync(oidSpeaker, cSound);
    }
    m_oidDialogSoundObject = pClientObject->GetId();
    return TRUE;
}

const char* ShowGUI(char* sCommand)
{
    if (*sCommand == 0)
    {
        return "need to specify the GUI to create";
    }
    HideGUI("");
    g_pDynamicGUI = new CSWGuiDynamic(
        g_pAppManager->GetClientExoApp()->GetSWGuiManager(), sCommand);
    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
        g_pDynamicGUI, 0, TRUE);
    g_pAppManager->GetClientExoApp()->SetInputClass(2);
    return "";
}

const char* creditsinprogress(char* sCommand)
{
    return g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bCreditSequenceInProgress ? "True" : "False";
}

#endif

// Dead code: not in the PC executable
const char* showcredits(char* sCommand)
{
    Vector vColor(0.0f, 0.0f, 0.0f);
    sscanf(sCommand, "%f %f %f", &vColor.m_fX, &vColor.m_fY, &vColor.m_fZ);
    CExoString sMusic("");
#ifdef _XBOX
    g_pAppManager->GetClientExoApp()->GetInGameGui()->StartCreditSequence(vColor, sMusic);
#else
    g_pAppManager->GetClientExoApp()->StartCreditSequence(vColor, sMusic);
#endif
    return "Success";
}

#ifdef _XBOX

BOOL CGuiInGame::SetAnimatedCamera(unsigned short nAnimation, float fFieldOfView)  // Xbox 0x00056360
{
    if (m_bAnimatedCameraLoaded &&
        nAnimation >= CUTSCENE_ANIMATION_FIRST &&
        nAnimation <= CUTSCENE_ANIMATION_WL_LAST)
    {
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pModule != NULL)
        {
            OBJECT_ID oidCamera = m_oidCameraAnimationObject;
            m_bAnimatedCameraActive = TRUE;
            m_bShotCameraInitialized = FALSE;
            m_nDialogCameraAnimation = nAnimation;
            CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidCamera);
            if (pObject != NULL && pObject->AsSWSObject() != NULL)
            {
                pObject->AsSWSObject()->TimeStampCameraAnimation();
            }
            OBJECT_ID oidTarget = m_oidDialogObject1;
            m_fAnimatedCameraTime = pModule->SetAnimatedCamera(
                nAnimation, fFieldOfView, oidTarget);
            return TRUE;
        }
        EXOXBOXASSERT(0);
    }
    return FALSE;
}
#endif
// PC 0x00680650 GOG 0x00680430 Xbox 0x00054840
BOOL CGuiInGame::InitializePlaceableCameras(int nCameras)
{
    if (nCameras > MAX_PLACEABLE_CAMERAS)
    {
        return FALSE;
    }
    m_nPlaceableCameras = nCameras;
    return TRUE;
}
// PC 0x00680670 GOG 0x00680450 Xbox 0x00054860
void CGuiInGame::SetPlaceableCamera(int nCamera, int nCameraID,
                                    const Vector& vPosition,
                                    const Quaternion& qOrientation,
                                    float fPitch, float fHeight,
                                    float fFieldOfView, float fMicRange)
{
    if (nCamera < m_nPlaceableCameras)
    {
        m_aPlaceableCameras[nCamera].m_nCameraID = nCameraID;
        m_aPlaceableCameras[nCamera].m_vPosition = vPosition;
        m_aPlaceableCameras[nCamera].m_qOrientation = qOrientation;
        m_aPlaceableCameras[nCamera].m_fPitch = fPitch;
        m_aPlaceableCameras[nCamera].m_fHeight = fHeight;
        m_aPlaceableCameras[nCamera].m_fFieldOfView = fFieldOfView;
        m_aPlaceableCameras[nCamera].m_fMicRange = fMicRange;
    }
}
#ifdef _XBOX
void CGuiInGame::SetPaused(BOOL bPaused, unsigned char nReason)  // Xbox 0x000581D0
{
    if (m_bItemCreateMenuAvailable)
    {
        if (bPaused)
        {
            switch (nReason)
            {
            case 1:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                if (m_pPausePanel != NULL)
                    m_pPausePanel->SetPauseReason(nReason);
                if (m_nSWGuiState == TRUE ||
                    g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
                {
                    if (m_pPausePanel != NULL &&
                        m_pGuiManager->PanelExists(m_pPausePanel) == 0 &&
                        g_bInScreenshotMode == FALSE)
                    {
                        m_pGuiManager->AddPanel(m_pPausePanel, SWGUI_PANEL_MODE_OVERLAY, TRUE);
                    }
                }
                else
                {
                    if (m_pPausePanel != NULL && m_pGuiManager->PanelExists(m_pPausePanel) != 0)
                        m_pPausePanel->SetToBeRemoved(FALSE);
                }
                break;
            }
        }
        else
        {
            if (m_pPausePanel != NULL && m_pGuiManager->PanelExists(m_pPausePanel) != 0)
                m_pPausePanel->SetToBeRemoved(FALSE);
        }
        m_bPaused = bPaused;
    }
}
#else
void CGuiInGame::SetPaused(BOOL bPaused, unsigned char nReason)  // PC 0x00680700 GOG 0x006804E0
{
    if (m_bItemCreateMenuAvailable)
    {
        if (bPaused)
        {
            BOOL bPauseGuiEnabled = FALSE;
            switch (nReason)
            {
            case 1:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                bPauseGuiEnabled = TRUE;
                if (m_pPausePanel != NULL)
                    m_pPausePanel->SetPauseReason(nReason);
                if (m_nSWGuiState == GUISTATE_MAIN_INTERFACE ||
                    g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
                {
                    if (m_pPausePanel != NULL &&
                        m_pGuiManager->PanelExists(m_pPausePanel) == 0 &&
                        g_bInScreenshotMode == FALSE)
                    {
                        m_pGuiManager->AddPanel(m_pPausePanel, SWGUI_PANEL_MODE_OVERLAY, TRUE);
                    }
                }
                else
                {
                    if (m_pPausePanel != NULL && m_pGuiManager->PanelExists(m_pPausePanel) != 0)
                        m_pPausePanel->SetToBeRemoved(FALSE);
                }
                break;
            }
            m_nPauseState = bPauseGuiEnabled;
        }
        else
        {
            if (m_pPausePanel != NULL && m_pGuiManager->PanelExists(m_pPausePanel) != 0)
                m_pPausePanel->SetToBeRemoved(FALSE);
            m_nPauseState = 0;
        }
        m_bPaused = bPaused;
    }
}
#endif

// Dead code: not in the PC executable
void CGuiInGame::SetStuntModelData(unsigned long nModel, OBJECT_ID oidObject,
                                   const CResRef& cModel)
{
    if (nModel < m_nStuntModels && m_pnStuntModelIDs != NULL &&
        m_pStuntModelResRefs != NULL)
    {
        m_pnStuntModelIDs[nModel] = oidObject;
        m_pStuntModelResRefs[nModel] = cModel;
    }
}
// PC 0x00680820 GOG 0x00680600 Xbox 0x00054900
CPlaceableCamera* CGuiInGame::GetPlaceableCamera(int nCamera)
{
    if (nCamera > m_nPlaceableCameras)
    {
        return NULL;
    }
    return &m_aPlaceableCameras[nCamera];
}

// Dead code: not in the PC executable
void CGuiInGame::LoadCameraModelForDialog(const CResRef& cCameraModel)
{
    if (cCameraModel.IsValid() && !m_bAnimatedCameraLoaded)
    {
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pModule != NULL)
        {
            pModule->LoadAnimatedCamera(cCameraModel);
            m_bAnimatedCameraLoaded = TRUE;
        }
    }
}
// PC 0x00680850 GOG 0x00680630 Xbox 0x000582B0
BOOL CGuiInGame::HandleDialogModels(unsigned long nPlayerId,
                                  unsigned long nModels,
                                  OBJECT_ID* pObjectIds, CResRef* pModels,
                                  const CResRef& cCameraModel,
                                  const CResRef& cAmbientTrack)
{
    InitializeStuntModelData(nModels);
    for (unsigned long nModel = 0; nModel < nModels; nModel++)
    {
        SetStuntModelData(nModel, pObjectIds[nModel], pModels[nModel]);
    }
    if (!LoadStuntModelsForDialog())
        return FALSE;
    LoadCameraModelForDialog(cCameraModel);
    LoadAmbientTrackForDialog(cAmbientTrack);
    return TRUE;
}
// PC 0x00680930 GOG 0x00680710 Xbox 0x00058390
BOOL CGuiInGame::HandleDialogReplyChosen(unsigned long nPlayerId,
                                      unsigned long nReply,
                                      unsigned long nEntry,
                                      const CExoString& sText,
                                      OBJECT_ID oidTokenTarget,
                                      unsigned char nFlags,
                                      BOOL bSelected)
{
    CExoString sReply(sText);
    if (!sText.IsEmpty())
    {
        OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
        OBJECT_ID oidServer = pPlayer->m_oidPCObject;
        OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidServer);
        CClientExoApp* pObjectApp = g_pAppManager->GetClientExoApp();
        CSWCObject* pObject = pObjectApp->GetGameObject(oidClient);
        g_pSWTlkTable->ParseStr(sReply, pObject, 0, 0);
    }
    return TRUE;
}
void CGuiInGame::ShowStoreGui(OBJECT_ID oidStore, OBJECT_ID oidCreature)  // PC 0x00680A00 GOG 0x006807E0 Xbox 0x00058430
{
    if (m_bItemCreateMenuAvailable && m_pPartySelection == 0 &&
        m_nGlobalDialogState == 0)
    {
        if (!g_pAppManager->GetClientExoApp()->GetPausedByCombat())
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, 0, FALSE);
        g_pAppManager->GetClientExoApp()->IndicateObject(NULL, 0);
        SetSWGuiStatus(GUISTATUS_HIDE_MAIN_INTERFACE, TRUE);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
        m_pBarkBubble->SetBark(OBJECT_INVALID, "", "", FALSE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
        if (m_pStorePanel == NULL)
            m_pStorePanel = new CSWGuiStore(m_pGuiManager);
        m_pStorePanel->m_nStoreId = oidStore;
        m_pStorePanel->m_nCreatureId = oidCreature;
        m_pGuiManager->AddPanel(m_pStorePanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);

        m_pGuiManager->PlayGuiSound(CSWGuiManager::GUISOUND_PAZAAK_START);
    }
}
// PC 0x00680B90 GOG 0x00680970 Xbox 0x00058580
void CGuiInGame::HideStoreGui()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (g_pAppManager->GetClientExoApp()->GetPausedByCombat())
        {
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
        }
        SetSWGuiStatus(GUISTATUS_RESTORE_MAIN_INTERFACE, TRUE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
#ifdef _XBOX
        m_pGuiManager->RemovePanel(m_pStorePanel);
        if (g_bCreateAllGUIs)
        {
            delete m_pStorePanel;
            m_pStorePanel = NULL;
        }
#else
        if (!g_bCreateAllGUIs)
        {
            CSWGuiPanel* pPanel = m_pStorePanel;
            pPanel->m_bDeferredRemoval = 1;
            pPanel->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
            m_pStorePanel = NULL;
        }
        else
        {
            m_pGuiManager->RemovePanel(m_pStorePanel);
        }
#endif
        m_pGuiManager->PlayGuiSound(5);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    }
}
// PC 0x00680C40 GOG 0x00680A20 Xbox 0x00054930
void CGuiInGame::UpdateMessageGUI(CSWGuiPanel* pPanel)
{
    if (pPanel)
    {
        ((CSWGuiInGameMessages*)pPanel)
            ->AddMessages(m_pMessageBuffer, m_MessageBufferSize);
        ((CSWGuiInGameMessages*)pPanel)
            ->AddDialogMessages(m_pDialogBuffer, m_nDialogBufferSize);
        ((CSWGuiInGameMessages*)pPanel)
            ->AddCombatMessages(m_pCombatBuffer, m_nCombatBufferSize);
    }
}

// Dead code: not in the PC executable
void CGuiInGame::PauseBarkBubble()  // Xbox 0x00163160
{
    m_pBarkBubble->Pause();
}

// Dead code: not in the PC executable
void CGuiInGame::ResumeBarkBubble()  // Xbox 0x00163160
{
    m_pBarkBubble->Resume();
}


// Dead code: not in the PC executable
void CGuiInGame::StopBarkBubble(BOOL bFade)  // Xbox 0x00054980
{
    if (m_pBarkBubble != NULL)
    {
        m_pBarkBubble->StopBark(bFade);
    }
}
// PC 0x00680C90 GOG 0x00680A70 Xbox 0x00054990
BOOL CGuiInGame::SetDialogSelection(int nReply, int nReplyCount, BOOL bSelected)
{
    m_nDialogReply = nReply;
    m_nDialogReplyCount = nReplyCount;
    m_nDialogReplySelection = bSelected;
    m_bDialogReplySelected = TRUE;
    return bSelected;
}
// PC 0x00680CC0 GOG 0x00680AA0 Xbox 0x000586A0
void CGuiInGame::ShowSoloModeQuery(int nQuery)
{
    if (m_bItemCreateMenuAvailable && m_pGuiManager && m_pSoloModeQuery)
    {
        CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
        BOOL bMultipleCharacters = FALSE;
        if (pParty)
            bMultipleCharacters = pParty->m_nCharacters > 1;

        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        CSWSCreature* pServerCreature = NULL;
        if (pPlayer)
            pServerCreature = pPlayer->GetServerCreature();

        CSWSArea* pServerArea = NULL;
        if (g_pAppManager->GetClientExoApp()->GetModule())
        {
            CSWCModule* pModule;
            if ((pModule = g_pAppManager->GetClientExoApp()->GetModule())->m_pArea != 0)
                pServerArea = pModule->m_pArea->GetServerArea();
        }

        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState ||
            (pServerArea && pServerArea->m_bTransitionPending) ||
            g_pAppManager->GetClientExoApp()->GetAreaNotReadyToDisplay() ||
            (pServerCreature && (pServerCreature->GetDead() || pServerCreature->GetDeadTemp())) ||
            !bMultipleCharacters)
        {
            m_pGuiManager->PlayGuiSound(SWGUI_SOUND_REJECT);
        }
        else
        {
            if (!m_bPaused)
                g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInput_TogglePauseRequest();
            m_pSoloModeQuery->SetQueryText(nQuery);
            if (!m_pGuiManager->PanelExists(m_pSoloModeQuery))
                m_pGuiManager->AddPanel(m_pSoloModeQuery, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
#ifdef _XBOX
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
        }
    }
}
// PC 0x00680E40 GOG 0x00680C20 Xbox 0x00058820
void CGuiInGame::HideSoloMode()
{
    if (m_pGuiManager->PanelExists(m_pSoloModeQuery))
    {
        if (!m_bPaused)
            g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInput_TogglePauseRequest();
        m_pGuiManager->PopModalPanel();
        m_pSoloModeQuery->SetToBeRemoved(FALSE);
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
    }
}
// PC 0x00680ED0 GOG 0x00680CB0 Xbox 0x000588A0
void CGuiInGame::ShowUpgradeScreen(OBJECT_ID oidItem, OBJECT_ID oidCharacter,
                                   BOOL bDisableItemCreation, BOOL bDisableUpgrade,
                                   CExoString sOverride2DA)
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager != NULL)
        {
            if (m_pUpgradeScreen == NULL)
            {
                CSWSItem* pItem;
                if (oidItem == OBJECT_INVALID ||
                    (pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem)) != NULL)
                {
                    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
                    if (!m_bPaused)
                    {
                        g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                            SendPlayerToServerInput_TogglePauseRequest();
                    }
                    m_pUpgradeScreen = new CSWGuiUpgradeSelection(m_pGuiManager, oidCharacter);
                    m_pUpgradeScreen->SetItem(oidItem);
                    m_pUpgradeScreen->SetCharacter(oidCharacter);
                    if (bDisableItemCreation)
                        m_pUpgradeScreen->SetDisableItemCreation(TRUE);
                    else
                        m_pUpgradeScreen->SetDisableItemCreation(FALSE);
                    if (bDisableUpgrade)
                        m_pUpgradeScreen->SetDisableUpgrade(TRUE);
                    else
                        m_pUpgradeScreen->SetDisableUpgrade(FALSE);
                    if (!sOverride2DA.IsEmpty())
                        m_pUpgradeScreen->SetOverride2DA(sOverride2DA);
                    else
                        m_pUpgradeScreen->SetOverride2DA("");
                    m_pGuiManager->AddPanel(m_pUpgradeScreen, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
#ifdef _XBOX
                    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
                    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
                }
            }
        }
    }
}
// PC 0x00681080 GOG 0x00680E60 Xbox 0x00058A20
void CGuiInGame::ShowChemicalUpgradeScreen(OBJECT_ID oidCharacter)
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager != NULL)
        {
            if (m_pChemicalUpgradeScreen == NULL)
            {
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
                if (!m_bPaused)
                {
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                        SendPlayerToServerInput_TogglePauseRequest();
                }
                m_pChemicalUpgradeScreen =
                    new CSWGuiCreateMedicalItem(m_pGuiManager, oidCharacter);
                m_pGuiManager->AddPanel(m_pChemicalUpgradeScreen,
                                        CSWGuiManager::PANEL_MODE_MODAL, TRUE);
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
            }
        }
    }
}
// PC 0x00681170 GOG 0x00680F50 Xbox 0x00058AD0
void CGuiInGame::HideUpgradeScreen()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager != NULL)
        {
            if (m_pUpgradeScreen != NULL)
            {
                if (!m_bPaused)
                {
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                        SendPlayerToServerInput_TogglePauseRequest();
                }
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
                CSWGuiUpgradeSelection* pUpgradeScreen = m_pUpgradeScreen;
                pUpgradeScreen->m_bDeferredRemoval = 0;
                pUpgradeScreen->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
                m_pUpgradeScreen = NULL;
            }
        }
    }
}
// PC 0x00681200 GOG 0x00680FE0 Xbox 0x00058B60
void CGuiInGame::HideChemicalUpgradeScreen()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager != NULL)
        {
            if (m_pChemicalUpgradeScreen != NULL)
            {
                if (!m_bPaused)
                {
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                        SendPlayerToServerInput_TogglePauseRequest();
                }
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
                CSWGuiCreateMedicalItem* pChemicalUpgradeScreen = m_pChemicalUpgradeScreen;
                pChemicalUpgradeScreen->m_bDeferredRemoval = 0;
                pChemicalUpgradeScreen->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
                m_pChemicalUpgradeScreen = NULL;
            }
        }
    }
}
// PC 0x00681290 GOG 0x00681070 Xbox 0x00058BF0
void CGuiInGame::ShowSwoopUpgradeScreen(OBJECT_ID oidItem)
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager != NULL)
        {
            if (m_pSwoopUpgradeScreen == NULL)
            {
                if (oidItem != OBJECT_INVALID &&
                    g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem) == NULL)
                {
                    return;
                }
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
                if (!m_bPaused)
                {
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                        SendPlayerToServerInput_TogglePauseRequest();
                }
                m_pSwoopUpgradeScreen = new CSWGuiSwoopUpgrade(m_pGuiManager);
                m_pGuiManager->AddPanel(m_pSwoopUpgradeScreen,
                                        CSWGuiManager::PANEL_MODE_MODAL, TRUE);
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
            }
        }
    }
}
// PC 0x00681390 GOG 0x00681170 Xbox 0x00058CC0
void CGuiInGame::HideSwoopUpgradeScreen()
{
    if (m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager != NULL)
        {
            if (m_pSwoopUpgradeScreen != NULL)
            {
                if (!m_bPaused)
                {
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                        SendPlayerToServerInput_TogglePauseRequest();
                }
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
                CSWGuiSwoopUpgrade* pSwoopUpgradeScreen = m_pSwoopUpgradeScreen;
                pSwoopUpgradeScreen->m_bDeferredRemoval = 0;
                pSwoopUpgradeScreen->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
                m_pSwoopUpgradeScreen = NULL;
            }
        }
    }
}
// PC 0x00681420 GOG 0x00681200 Xbox 0x000549C0
CExoString CGuiInGame::DialogNodeSpanningTextParse(const CExoString& sText)
{
    char* pBuffer = NULL;
    if (m_nDialogSpanningTextRemaining > 0)
    {
        return m_asDialogSpanningText[
            m_nDialogSpanningTextCount - m_nDialogSpanningTextRemaining--];
    }

    if (sText.Find("##") != -1)
    {
        m_nDialogSpanningTextCount = 0;
        BOOL bError = FALSE;
        char* pText = new char[sText.GetLength() + 1];
        strcpy(pText, sText.CStr());
        pText[sText.GetLength()] = 0;
        int nPosition = 0;
        pBuffer = pText;
        while (pText[nPosition] != 0)
        {
            if ((pText[nPosition] == '#' && pText[nPosition + 1] == '#') ||
                pText[nPosition + 1] == 0)
            {
                if (nPosition == 0 && pText[1] != 0)
                {
                    EXOXBOXASSERT(0);
                    bError = TRUE;
                    break;
                }
                int nLength = pText[nPosition + 1] == 0 ?
                    nPosition + 1 : nPosition - 1;
                char* pPart = new char[nLength + 1];
                strncpy(pPart, pText, nLength);
                pPart[nLength] = 0;
                CExoString sPart(pPart);
                if (pPart != NULL)
                    delete[] pPart;
                if (m_nDialogSpanningTextCount == MAX_DIALOG_SPANNING_TEXT)
                {
                    EXOXBOXASSERT(0);
                    bError = TRUE;
                    break;
                }
                m_asDialogSpanningText[m_nDialogSpanningTextCount++] = sPart;
                if (pText[nPosition + 1] != 0)
                {
                    if (pText[nPosition + 2] == 0)
                        break;
                    pText += nPosition + 3;
                    nPosition = 0;
                }
                else
                    nPosition++;
            }
            else
                nPosition++;
        }
        delete[] pBuffer;
        if (!bError)
        {
            m_nDialogSpanningTextRemaining = m_nDialogSpanningTextCount;
            return m_asDialogSpanningText[
                m_nDialogSpanningTextCount - m_nDialogSpanningTextRemaining--];
        }
    }
    return sText;
}
// PC 0x00681670 GOG 0x00681450 Xbox 0x00058D50
void CGuiInGame::SetShotFromScript(int nCamera, int nVideoEffect)
{
    if (m_nGlobalDialogState != 0)
    {
        if (m_pDialog != m_pComputerDialog)
        {
            CSWBehaviorCameraDialog* pCamera = reinterpret_cast<CSWBehaviorCameraDialog*>(
                g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->
                    GetBehavior(AUR_BEHAVIOR_CAMERA_DIALOG));
            if (pCamera != NULL)
            {
                BOOL bFound = FALSE;
                int nIndex;
                for (nIndex = 0; nIndex < m_nPlaceableCameras; nIndex++)
                {
                    if (m_aPlaceableCameras[nIndex].m_nCameraID == nCamera)
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                Quaternion qOrientation;
                if (bFound)
                {
                    Vector vPosition = m_aPlaceableCameras[nIndex].m_vPosition;
                    vPosition.m_fZ += m_aPlaceableCameras[nIndex].m_fHeight;
                    qOrientation = m_aPlaceableCameras[nIndex].m_qOrientation;
                    qOrientation = YawPitchRoll(Yaw(qOrientation),
                        Pitch(qOrientation) + m_aPlaceableCameras[nIndex].m_fPitch,
                        Roll(m_aPlaceableCameras[nIndex].m_qOrientation));
                    float fFieldOfView = m_aPlaceableCameras[nIndex].m_fFieldOfView;
                    float fMicRange = m_aPlaceableCameras[nIndex].m_fMicRange;
                    pCamera->SetShot(CSWBehaviorCameraDialog::FIXED_CAMERA_SHOT,
                        vPosition, qOrientation, fFieldOfView);
                    m_bComputerCameraShot = TRUE;
                    m_vComputerCameraShot = vPosition;
                    m_fComputerCameraMicRange = fMicRange;
                    if (nVideoEffect != CAMERA_VIDEO_EFFECT_DEFAULT &&
                        nVideoEffect != CAMERA_VIDEO_EFFECT_UNCHANGED)
                        g_pAppManager->GetClientExoApp()->EnableVideoEffect(nVideoEffect);
                }
            }
        }
        else
        {
            if (!m_bShotCameraInitialized)
                InitializeShotCamera();
            SetComputerCameraShot(nCamera, m_nComputerCameraWaitFlags, nVideoEffect);
            reinterpret_cast<CSWBehaviorCameraDialog*>(
                g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->
                    GetBehavior(AUR_BEHAVIOR_CAMERA_DIALOG))->ApplyCameraShot();
        }
    }
}
// PC 0x006818A0 GOG 0x00681680 Xbox 0x00054BF0
void CGuiInGame::SetMainInterfaceTarget(OBJECT_ID oidTarget, int nFlags)
{
    if (m_pMainInterface != NULL)
    {
        m_pMainInterface->SetTarget(oidTarget, nFlags);
    }
}

#ifndef _XBOX
void CGuiInGame::SetAreaTransition(OBJECT_ID oidArea,  // PC 0x006818C0 GOG 0x006816A0
                                   const Vector& vPosition)
{
    m_vAreaTransition = vPosition;
    m_oidAreaTransition = oidArea;
}
#endif
// PC 0x006818F0 GOG 0x006816D0 Xbox 0x00058F90
void CGuiInGame::HideAreaTransition()
{
    if (g_pAppManager->GetClientExoApp()->GetModule() != NULL)
    {
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pModule->m_pArea != NULL)
        {
            CSWSArea* pServerArea = pModule->m_pArea->GetServerArea();
            if (pServerArea != NULL && pServerArea->m_bTransitionPending)
            {
                if (m_pGuiManager->PanelExists(m_pAreaTransition) != 0)
                {
                    m_pGuiManager->SendPanelToBack(m_pAreaTransition);
                }
                return;
            }
        }
    }
    if (m_bItemCreateMenuAvailable && m_pGuiManager != NULL
        && m_pAreaTransition != NULL)
    {
        Vector vPosition;
        m_pAreaTransition->SetTransitionObject(OBJECT_INVALID, vPosition);
        if (m_pGuiManager->PanelExists(m_pAreaTransition) != 0)
        {
            m_pGuiManager->RemovePanel(m_pAreaTransition);
        }
    }
}
// PC 0x006819C0 GOG 0x006817A0 Xbox 0x00059060
BOOL CGuiInGame::GetBarkBubbleVisible(int& nTop)
{
    CSWGuiExtent* pExtent;

    if (m_pBarkBubble == NULL || m_pGuiManager->PanelExists(m_pBarkBubble) == 0)
    {
        return FALSE;
    }
    pExtent = &m_pBarkBubble->m_cExtent;
    nTop = pExtent->m_nTop + pExtent->m_nHeight;
    return TRUE;
}
// PC 0x00681A00 GOG 0x006817E0 Xbox 0x000590C0
Vector CGuiInGame::GetAreaTranstionPosition()
{
    if (m_pAreaTransition == NULL)
    {
        return Vector();
    }
    return m_pAreaTransition->m_vTransitionPosition;
}
// PC 0x00681A40 GOG 0x00681820 Xbox 0x00054C10
void CGuiInGame::RePopulateMainInterface()
{
    if (m_pMainInterface != NULL)
    {
        m_pMainInterface->PopulateMenus(TRUE);
    }
}
// PC 0x00681A60 GOG 0x00681840 Xbox 0x00059170
Vector CGuiInGame::GetDialogCameraPosition(BOOL bLookAhead)
{
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    Vector vResult;
    if (pCreature != NULL)
        vResult = pCreature->m_vDesiredPosition;

    if ((m_bShotCameraInitialized || m_bAnimatedCameraActive) &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL)
    {
        CAurCamera* pCamera = g_pAppManager->GetClientExoApp()->GetModule()->GetCamera();
        pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        if (pCamera != NULL)
        {
            Vector vPosition = pCamera->GetPosition();
            if (bLookAhead)
            {
                Quaternion qOrientation = pCamera->GetOrientation();
                Vector vDirection = -qOrientation.zdir();
                vPosition = vPosition + normalize(vDirection) * GUI_DIALOG_CAMERA_LOOK_AHEAD_DISTANCE;
            }
            vResult = vPosition;
        }
    }
    return vResult;
}
// PC 0x00681BE0 GOG 0x006819C0 Xbox 0x00054C30
CSWGuiPanel* CGuiInGame::GetGuiInGameScreenPanel(unsigned char nScreen)
{
    if (nScreen >= 8u)
    {
        return NULL;
    }
    return m_apScreenPanels[nScreen];
}
// PC 0x00681C00 GOG 0x006819E0 Xbox 0x00054C50
void CGuiInGame::AddFloatyText(OBJECT_ID oidObject,
                             const CExoString& sText,
                             const Vector& vColor, float fDuration)
{
    if (m_pMainInterface != NULL)
        m_pMainInterface->AddFloatyText(oidObject, sText, vColor, fDuration);
}
// PC 0x00681C20 GOG 0x00681A00 Xbox 0x00054C70
void CGuiInGame::InitializeMap()
{
    if (m_pMainInterface != NULL)
    {
        m_pMainInterface->InitializeMap();
    }
}
// PC 0x00681C30 GOG 0x00681A10 Xbox 0x00059360
void CGuiInGame::UpdateStatus(unsigned char nMessage, int nValue)
{
    CSWGuiStatusSummary* pSummary = m_pStatusSummary;
    if (pSummary != NULL)
    {
        if (pSummary->m_cStatusSummary.m_nSuppressed > 0)
        {
            pSummary->m_cStatusSummary.m_nSuppressed--;
            return;
        }

        switch (nMessage)
        {
        case GUI_STATUS_JOURNAL:
            pSummary->m_cStatusSummary.m_bJournal = 1;
            pSummary->m_cStatusSummary.m_bDisplaySPending = 1;
            break;
        case GUI_STATUS_CREDITS:
            pSummary->AddCredits(nValue);
            break;
        case GUI_STATUS_XP:
            pSummary->AddExperience(nValue);
            break;
        case GUI_STATUS_STEALTH_XP:
            pSummary->AddStealthExperience(nValue);
            break;
        case GUI_STATUS_DARK_SHIFT:
        case GUI_STATUS_LIGHT_SHIFT:
            pSummary->AddAlignmentShift(nValue);
            break;
        case GUI_STATUS_ITEM_RECEIVED:
            pSummary->m_cStatusSummary.m_bItemReceived = 1;
            pSummary->m_cStatusSummary.m_bDisplaySPending = 1;
            break;
        case GUI_STATUS_ITEM_LOST:
            pSummary->m_cStatusSummary.m_bItemLost = 1;
            pSummary->m_cStatusSummary.m_bDisplaySPending = 1;
            break;
        case GUI_STATUS_LEVEL_UP:
            pSummary->m_cStatusSummary.m_bLevelUpSound = 1;
            pSummary->m_cStatusSummary.m_bSoundPending = 1;
            break;
        case GUI_STATUS_NEW_QUEST:
            pSummary->m_cStatusSummary.m_bNewQuestSound = 1;
            pSummary->m_cStatusSummary.m_bSoundPending = 1;
            break;
        case GUI_STATUS_QUEST_COMPLETE:
            pSummary->m_cStatusSummary.m_bCompleteSound = 1;
            pSummary->m_cStatusSummary.m_bSoundPending = 1;
            break;
        case GUI_STATUS_INFLUENCE_GAIN:
            pSummary->AddInfluenceGained(nValue);
            break;
        case GUI_STATUS_INFLUENCE_LOST:
            pSummary->AddInfluenceLost(nValue);
            break;
        case GUI_STATUS_MAX_FP_GAIN:
            pSummary->AddMaxFPGained(nValue);
            break;
        case GUI_STATUS_MAX_FP_LOST:
            pSummary->AddMaxFPLost(nValue);
            break;
        }

    }
}
// PC 0x00681DB0 GOG 0x00681B90 Xbox 0x000594E0
BOOL CGuiInGame::GetPendingStatusSummary()
{
    return m_pStatusSummary != NULL &&
           (m_pStatusSummary->m_cStatusSummary.m_bDisplaySPending ||
            m_pStatusSummary->m_cStatusSummary.m_bSoundPending);
}
// PC 0x00681DD0 GOG 0x00681BB0 Xbox 0x00059500
void CGuiInGame::SetStatusSummary(const CStatusSummary& cSummary)
{
    if (m_pStatusSummary != NULL)
    {
        m_pStatusSummary->m_cStatusSummary = cSummary;
    }
    else
    {
        if (m_pPendingStatusSummary == NULL)
        {
            m_pPendingStatusSummary = new CStatusSummary;
        }
        *m_pPendingStatusSummary = cSummary;
    }
}
// PC 0x00681E30 GOG 0x00681C10 Xbox 0x00059560
void CGuiInGame::GetStatusSummary(CStatusSummary& cSummary)
{
    if (m_pStatusSummary != NULL)
    {
        cSummary = m_pStatusSummary->m_cStatusSummary;
    }
}
// PC 0x00681E50 GOG 0x00681C30 Xbox 0x00059580
void CGuiInGame::SuppressStatusSummary(int nNumEntries)
{
    if (m_pStatusSummary != NULL && nNumEntries >= 0)
    {
        m_pStatusSummary->m_cStatusSummary.m_nSuppressed = nNumEntries;
    }
}
// PC 0x00681E70 GOG 0x00681C50 Xbox 0x00054C80
void CGuiInGame::ShowFlashingStatus(unsigned char nStatus)
{
    if (m_pMainInterface != NULL)
    {
        m_pMainInterface->ShowFlashingStatus(nStatus);
    }
}
// PC 0x00681E90 GOG 0x00681C70 Xbox 0x000595A0
BOOL CGuiInGame::CanPlayDialogAnimations(OBJECT_ID oidObject)
{
    if (oidObject != OBJECT_INVALID)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        OBJECT_ID oidServer = pServer->ClientToServerObjectId(oidObject);
        CGameObject* pObject =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidServer);
        if (pObject == NULL)
        {
            return FALSE;
        }
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (pCreature->IsDebilitated(FALSE) || (pCreature)->GetDead() ||
                pCreature->GetDeadTemp())
            {
                return FALSE;
            }
        }
    }
    return TRUE;
}
// PC 0x00681F10 GOG 0x00681CF0 Xbox 0x00054CA0
BOOL CGuiInGame::SetTutorialReason(unsigned char nReason)
{
    if (m_pTutorialBox == NULL)
    {
        return FALSE;
    }
    return m_pTutorialBox->SetTutorialReason(nReason);
}

// PC 0x00681F30 GOG 0x00681D10 Xbox 0x00054CC0
int CGuiInGame::GetTutorialWindowHasBeenShown(unsigned char nReason)
{
    if (nReason >= TUTORIAL_WINDOW_COUNT)
    {
        return 0;
    }
    unsigned char nByte = nReason / 8;
    unsigned char nBit = nReason - nByte * 8;
    return m_aTutorialWindowsShown[nByte] & (1 << nBit);
}

// Dead code: not in the PC executable
void CGuiInGame::SetTutorialWindowHasBeenShown(unsigned char nReason, BOOL bShown)
{
    if (nReason >= TUTORIAL_WINDOW_COUNT)
    {
        return;
    }
    unsigned char nByte = nReason / 8;
    unsigned char nBit = nReason - nByte * 8;
    if (bShown)
    {
        m_aTutorialWindowsShown[nByte] |= 1 << nBit;
    }
    else
    {
        m_aTutorialWindowsShown[nByte] &= ~(1 << nBit);
    }
}
// PC 0x00681F70 GOG 0x00681D50 Xbox 0x00059960
BOOL CGuiInGame::ShowTutorialWindow(unsigned char nReason,
                                  OBJECT_ID oidInstigator,
                                  OBJECT_ID oidTarget,
                                  unsigned long nActionParam)
{
    if (!g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bTutorialPopups
        || nReason >= TUTORIAL_WINDOW_COUNT)
    {
        return FALSE;
    }

    if (GetTutorialWindowHasBeenShown(nReason))
    {
        return FALSE;
    }
    {
        unsigned char nByte = nReason / 8;
        unsigned char nBit = nReason - nByte * 8;
        m_aTutorialWindowsShown[nByte] |= 1 << nBit;
    }
    m_pTutorialBox->SetTutorialInstigator(oidInstigator, oidTarget, nActionParam);
    CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
    if (!pClientApp->GetSWGuiManager()->PanelExists(m_pTutorialBox))
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        pApp->GetSWGuiManager()->AddPanel(m_pTutorialBox, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
    }
    return TRUE;
}
// PC 0x00682040 GOG 0x00681E20 Xbox 0x00059B00
void CGuiInGame::EnterControllerPauseState()
{
    CSWGuiPanel* pPanel;
    BOOL bPausedByCombat;

    pPanel =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pControllerLossBox;
    if (pPanel != NULL)
    {
        m_pGuiManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
    }
    if (g_pAppManager != NULL && g_pAppManager->GetServerExoApp() != NULL)
    {
        bPausedByCombat = g_pAppManager->GetClientExoApp()->GetPausedByCombat();
        m_bPausedByCombatBeforeControllerPause = bPausedByCombat;
        if (!bPausedByCombat)
        {
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, 0, TRUE);
        }
    }
}
// PC 0x006820A0 GOG 0x00681E80
void CGuiInGame::ResetInterfaceForSize()
{
    if (m_pMainInterface != NULL)
    {
        delete m_pMainInterface;
        m_pMainInterface = new CSWGuiMainInterface(
            g_pAppManager->GetClientExoApp()->GetSWGuiManager());
    }
    if (m_pCameraDialog != NULL)
    {
        delete m_pCameraDialog;
        m_pCameraDialog = new CSWGuiDialogCinematic(
            g_pAppManager->GetClientExoApp()->GetSWGuiManager());
    }
    if (m_pItemCreateMenu != NULL)
        m_pItemCreateMenu->CenterPanel();
    if (m_pLoadModuleDebugMenu != NULL)
        m_pLoadModuleDebugMenu->CenterPanel();
    if (m_pPowersFeatsSkillsDebugMenu != NULL)
        m_pPowersFeatsSkillsDebugMenu->CenterPanel();
    if (m_pSubItemCreateMenu != NULL)
        m_pSubItemCreateMenu->CenterPanel();
    if (m_pMessageBox != NULL)
    {
        delete m_pMessageBox;
        m_pMessageBox = new CSWGuiMessageBox(
            g_pAppManager->GetClientExoApp()->GetSWGuiManager());
    }
    if (m_pContainer != NULL)
        m_pContainer->CenterPanel();
    if (m_pSkillInfoBox != NULL)
        m_pSkillInfoBox->CenterPanel();
    if (m_pTutorialBox != NULL)
        m_pTutorialBox->CenterPanel();
    if (m_pChemicalUpgradeScreen != NULL)
    {
        delete m_pChemicalUpgradeScreen;
        m_pChemicalUpgradeScreen = NULL;
    }
    if (m_pUpgradeScreen != NULL)
    {
        delete m_pUpgradeScreen;
        m_pUpgradeScreen = NULL;
    }
}
// PC 0x00682260 GOG 0x00682040 Xbox 0x00059B60
void CGuiInGame::UpdateControllerPauseState()
{
    if (g_pExoInput->GetMainDeviceLost() != 0 &&
        m_nGlobalUnpauseableState <= 0 && !m_bControllerPauseActive)
    {
        m_bInputActiveBeforeControllerPause = g_pExoInput->GetActive();
        g_pExoInput->SetActive(TRUE);
        EnterControllerPauseState();
        m_bControllerPauseActive = TRUE;
    }
}
// PC 0x006822C0 GOG 0x006820A0 Xbox 0x00059BC0
void CGuiInGame::EndControllerPauseState()
{
    m_bControllerPauseActive = FALSE;
    g_pExoInput->ClearEvents();
    if (m_bInputActiveBeforeControllerPause == TRUE)
    {
        g_pExoInput->SetActive(TRUE);
    }
    else
    {
        g_pExoInput->SetActive(FALSE);
    }
    if (g_pAppManager != NULL && g_pAppManager->GetServerExoApp() != NULL &&
        !m_bPausedByCombatBeforeControllerPause)
    {
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, TRUE);
    }
}
#ifndef _XBOX
int CGuiInGame::ChangeCharacter()  // PC 0x00682320 GOG 0x00682100
{
    return m_pMainInterface->StartRotation();
}
#endif

#ifdef _XBOX

void CGuiInGame::ChangeCharacter()  // Xbox 0x00054D50
{
    m_pMainInterface->StartRotation();
}
#endif
void CGuiInGame::SetupPauseGuiExtent(CSWGuiExtent* pExtent)  // PC 0x00682330 GOG 0x00682110
{
#ifndef _XBOX
    m_pMainInterface->SetupPauseGuiExtent(pExtent);
#endif
}

// Dead code: not in the PC executable
BOOL CGuiInGame::IsPauseGUIVisible()  // Xbox 0x00054D60
{
    return m_pGuiManager->PanelExists(m_pPausePanel);
}
// PC 0x00682340 GOG 0x00682120 Xbox 0x00059E40
unsigned char CGuiInGame::GetInterfaceOffset()
{
    if (m_pMainInterface != NULL)
    {
        return m_pMainInterface->m_nInterfaceOffset;
    }
    return 0;
}
// PC 0x00682360 GOG 0x00682140 Xbox 0x00054D70
void CGuiInGame::SetCombatMessage(unsigned long nMessage)
{
    if (m_pMainInterface != NULL)
    {
        m_pMainInterface->SetCombatMessage(nMessage);
    }
}
// PC 0x00682380 GOG 0x00682160 Xbox 0x00054D90
void CGuiInGame::ShowDialogMessage()
{
    if (m_pDialog == m_pCameraDialog)
    {
        m_pDialog->ShowDialogMessage();
    }
}
// PC 0x006823A0 GOG 0x00682180 Xbox 0x00059E60
BOOL CGuiInGame::GetMiniMapVisible()
{
    if (!g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMiniMap)
    {
        return FALSE;
    }
    if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
    {
        return FALSE;
    }
    if (m_pMainInterface != NULL)
    {
        return m_pMainInterface->m_lblMapborder.m_bVisible;
    }
    return TRUE;
}
// PC 0x006823F0 GOG 0x006821D0 Xbox 0x00059EB0
void CGuiInGame::RemoveGUIPopUps()
{
    CSWGuiPanel* pPanel;
    pPanel = m_pMessageBox;
    if (m_pGuiManager->PanelExists(pPanel) != 0)
    {
        m_pMessageBox->HandleInputEvent(GUIEVENT_CANCEL, 1);
    }
    pPanel = m_pTutorialBox;
    if (m_pGuiManager->PanelExists(pPanel) != 0)
    {
        m_pTutorialBox->HandleInputEvent(GUIEVENT_CANCEL, 1);
    }
    if (m_pGuiManager->PanelExists(m_pSoloModeQuery) != 0)
    {
        m_pSoloModeQuery->HandleInputEvent(GUIEVENT_CANCEL, 1);
    }
    if (m_pGuiManager->PanelExists(m_pContainer) != 0)
    {
        m_pContainer->HandleInputEvent(GUIEVENT_CANCEL, 1);
    }
    pPanel = m_pDatapad;
    if (m_pGuiManager->PanelExists(pPanel) != 0)
    {
        m_pDatapad->HandleInputEvent(GUIEVENT_CANCEL, 1);
    }
}
// PC 0x006824A0 GOG 0x00682280 Xbox 0x00054DA0
void CGuiInGame::UpdateCreatedInGameGUI(int nOldScreen, int nNewScreen)
{
    if (!g_bCreateAllGUIs && nOldScreen != nNewScreen)
    {
        if (nOldScreen != SCREEN_NONE)
        {
            CSWGuiPanel* pOldPanel = m_apScreenPanels[nOldScreen];
            if (pOldPanel != NULL)
            {
                pOldPanel->m_bDeferredRemoval = 0;
                pOldPanel->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
                m_apScreenPanels[nOldScreen] = NULL;
            }
        }
        if (m_apScreenPanels[nNewScreen] == NULL)
        {
            CSWGuiPanel* pNewPanel;
            switch (nNewScreen)
            {
            case SCREEN_EQUIP:
                pNewPanel = new CSWGuiInGameEquip(m_pGuiManager);
                break;
            case SCREEN_INVENTORY:
                pNewPanel = new CSWGuiInGameInventory(m_pGuiManager);
                break;
            case SCREEN_CHARACTER:
                pNewPanel = new CSWGuiInGameCharacter(m_pGuiManager);
                break;
            case SCREEN_ABILITIES:
                pNewPanel = new CSWGuiInGameAbilities(m_pGuiManager);
                break;
            case IN_GAME_SCREEN_PARTY_SELECTION:
                pNewPanel = new CSWGuiPartySelection(m_pGuiManager);
                break;
            case SCREEN_JOURNAL:
                pNewPanel = new CSWGuiInGameJournal(m_pGuiManager);
                break;
            case SCREEN_MAP:
                pNewPanel = new CSWGuiInGameMap(m_pGuiManager);
                break;
            case SCREEN_OPTIONS:
                pNewPanel = new CSWGuiInGameOptions(m_pGuiManager);
                break;
            }
            m_apScreenPanels[nNewScreen] = pNewPanel;
        }
    }
}

#ifdef _XBOX
void CGuiInGame::SetGlobalUnpauseableState(BOOL bUnpauseable)  // Xbox 0x00054F80
{
    if (bUnpauseable == TRUE)
    {
        m_nGlobalUnpauseableState++;
    }
    else if (m_nGlobalUnpauseableState > 0)
    {
        m_nGlobalUnpauseableState--;
    }
    EXOXBOXASSERT(m_nGlobalUnpauseableState != -1);

}
#else
void CGuiInGame::SetGlobalUnpauseableState(BOOL bUnpauseable)  // PC 0x006826D0 GOG 0x006824B0
{
    if (bUnpauseable == TRUE)
        m_nGlobalUnpauseableState++;
    else if (m_nGlobalUnpauseableState > 0)
        m_nGlobalUnpauseableState--;
}
#endif
// PC 0x00682700 GOG 0x006824E0 Xbox 0x00059F60
void CGuiInGame::MarkNoClickEvent(unsigned long nMilliseconds)
{
    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
    pApp->GetWorldTimer()->GetWorldTime(&m_nNoClickDay, &m_nNoClickTime);
    m_nNoClickDuration = nMilliseconds;
}
// PC 0x00682740 GOG 0x00682520 Xbox 0x00059FA0
BOOL CGuiInGame::GetCanClick()
{
    unsigned long nElapsedTime = 0;
    unsigned long nCurrentTime;
    unsigned long nCurrentDay;
    unsigned long nElapsedDay;
    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
    pApp->GetWorldTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime);
    CClientExoApp* pCurrentApp = g_pAppManager->GetClientExoApp();
    pCurrentApp->GetWorldTimer()->SubtractWorldTimes(
        nCurrentDay, nCurrentTime, m_nNoClickDay, m_nNoClickTime, &nElapsedDay,
        &nElapsedTime);
    if (nElapsedDay > 0)
    {
        return TRUE;
    }
    return nElapsedTime >= m_nNoClickDuration;
}
// PC 0x006827D0 GOG 0x006825B0 Xbox 0x00054FC0
void CGuiInGame::SetDialogLipSync(OBJECT_ID nSoundId, const CResRef& cSound)
{
    m_nDialogSoundId = nSoundId;
    m_cDialogSound = cSound;
}
// PC 0x00682800 GOG 0x006825E0 Xbox 0x0005A030
void CGuiInGame::UpdateDialogLipSync()
{
    if (m_nDialogSoundId != OBJECT_INVALID && m_pDialogSound != NULL &&
        m_pDialogSound->IsPlaying() && m_pDialogSound->GetHasStartedStreaming())
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        CSWCObject* pObject = pClient->GetGameObject(m_nDialogSoundId);
        if (pObject != NULL && pObject->AsSWCObject() != NULL)
        {
            pObject->AsSWCObject()->LipSync(m_cDialogSound);
            m_cDialogSound = "";
            m_nDialogSoundId = OBJECT_INVALID;
        }
    }
}
// PC 0x006828A0 GOG 0x00682680 Xbox 0x00054FF0
void CGuiInGame::SetDeferredFOVCallForAnimatedCutscenes(float fFieldOfView)
{
    m_bDeferredFOVCall = TRUE;
    m_fDeferredFieldOfView = fFieldOfView;
}
// PC 0x006828C0 GOG 0x006826A0 Xbox 0x0005A0D0
BOOL CGuiInGame::GetFadeOverridePanelVisible()
{
    if (m_bItemCreateMenuAvailable && m_pGuiManager != NULL)
    {
        return (m_pGalaxyMap != NULL && m_pGuiManager->PanelExists(m_pGalaxyMap) && m_pGalaxyMap->m_bVisible) ||
            (m_pMessagesPanel != NULL && m_pGuiManager->PanelExists(m_pMessagesPanel) && m_pMessagesPanel->m_bVisible) ||
            (m_pStorePanel != NULL && m_pGuiManager->PanelExists(m_pStorePanel) && m_pStorePanel->m_bVisible) ||
            (m_pInGameMenu != NULL && m_pGuiManager->PanelExists(m_pInGameMenu) && m_pInGameMenu->m_bVisible) ||
            g_pAppManager->GetClientExoApp()->GetPazaakIsRunning();
    }
    return FALSE;
}
// PC 0x00682980 GOG 0x00682760
void CGuiInGame::FadeAndStopDialogAmbientTrack()
{
    if (m_pDialogAmbientTrack != NULL)
    {
        g_pAppManager->GetClientExoApp()->FadeAndStopStreamingSoundSource(
            m_pDialogAmbientTrack, 500);
        delete m_pDialogAmbientTrack;
        m_pDialogAmbientTrack = NULL;
    }
}
// PC 0x006829D0 GOG 0x006827B0
void CGuiInGame::ResetInterfaceFont()
{
    if (m_pMainInterface != NULL)
    {
        m_pMainInterface->ResetFont();
    }
    for (int nScreen = 0; nScreen < IN_GAME_SCREEN_COUNT; nScreen++)
    {
        if (m_apScreenPanels[nScreen] != NULL)
        {
            m_apScreenPanels[nScreen]->ResetFont();
        }
    }
}
// PC 0x00682A10 GOG 0x006827F0 Xbox 0x0005A190
void CGuiInGame::ShowDemoScreen(CExoString sImage, int nMinShowTime, int nStrRef, int nLeft, int nTop)
{
    if (m_bItemCreateMenuAvailable && m_pGuiManager != NULL && m_pDemoScreen == NULL)
    {
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
        if (!m_bPaused)
        {
            g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInput_TogglePauseRequest();
        }
        m_pDemoScreen = new CSWDemoScreen(m_pGuiManager, nMinShowTime, nStrRef, nLeft, nTop);
        m_pGuiManager->AddPanel(m_pDemoScreen, 3, TRUE);
        m_pDemoScreen->SetImage(sImage.CStr());
        g_pAppManager->GetClientExoApp()->SetInputClass(2, TRUE);
    }
}
// PC 0x00682B40 GOG 0x00682920 Xbox 0x0005A280
void CGuiInGame::HideDemoScreen()
{
    if (m_bItemCreateMenuAvailable && m_pGuiManager != NULL && m_pDemoScreen != NULL)
    {
        if (!m_bPaused)
        {
            g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInput_TogglePauseRequest();
        }
        g_pAppManager->GetClientExoApp()->SetInputClass(0, TRUE);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
        CSWDemoScreen* pDemoScreen = m_pDemoScreen;
        pDemoScreen->m_bDeferredRemoval = 0;
        pDemoScreen->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
        m_pDemoScreen = NULL;
    }
}
#ifndef _XBOX
// PC 0x00682BD0 GOG 0x006829B0
void CGuiInGame::ShowGameMenuChangeButtons(BOOL bShow)
{
    m_pInGameMenu->ShowChangeButtons(bShow);
}
// PC 0x00682BE0 GOG 0x006829C0
void CGuiInGame::UpdateAbilitiesCharacter()
{
    if (m_apScreenPanels[SCREEN_ABILITIES] != NULL &&
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PanelExists(m_apScreenPanels[SCREEN_ABILITIES]))
        ((CSWGuiInGameAbilities*)m_apScreenPanels[SCREEN_ABILITIES])->UpdateCharacter();
}
// PC 0x00682C10 GOG 0x006829F0
void CGuiInGame::UpdateInventory()
{
    if (m_apScreenPanels[SCREEN_INVENTORY] != NULL &&
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PanelExists(m_apScreenPanels[SCREEN_INVENTORY]))
        ((CSWGuiInGameInventory*)m_apScreenPanels[SCREEN_INVENTORY])->PopulateItemListBox();
}
#endif
// PC 0x00682C40 GOG 0x00682A20 Xbox 0x0005A310
void CGuiInGame::DisplayDeathMessage()
{
    if (m_pDeathDisplay == NULL)
    {
        m_pDeathDisplay = new CSWGuiDeathDisplay(m_pGuiManager);
    }
    g_pAppManager->GetClientExoApp()->SetInputClass(2, FALSE);
    m_pGuiManager->AddPanel(m_pDeathDisplay, 1, TRUE);
}
// PC 0x00682CE0 GOG 0x00682AC0 Xbox 0x00055010
void CGuiInGame::RemoveDeathMessage(bool bLoading)
{
    if (m_pDeathDisplay != NULL)
    {
        if (bLoading && m_pGuiManager->PanelExists(m_pDeathDisplay))
        {
            m_pGuiManager->RemovePanel(m_pDeathDisplay);
        }
        CSWGuiDeathDisplay* pDeathDisplay = m_pDeathDisplay;
        pDeathDisplay->m_bDeferredRemoval = 0;
        pDeathDisplay->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
        m_pDeathDisplay = NULL;
    }
}
#ifndef _XBOX
// PC 0x00682D40 GOG 0x00682B20
void CGuiInGame::EnableCharacterChangeButtons(BOOL bEnable)
{
    if (m_pInGameMenu != NULL)
    {
        m_pInGameMenu->m_bCharacterChangeDisabled = bEnable == FALSE;
    }
}
#endif
// PC 0x00682D60 GOG 0x00682B40
void CGuiInGame::ResetTutorialWindowTracker()
{
    for (int nTutorialByte = 0; nTutorialByte < sizeof(m_aTutorialWindowsShown); nTutorialByte++)
        m_aTutorialWindowsShown[nTutorialByte] = 0;
}
// PC 0x00682D80 GOG 0x00682B60 Xbox 0x0005A370
void CGuiInGame::SetTopMenuOverrideCharacter(int nCharacter)
{
    if (m_pInGameMenu != NULL)
        m_pInGameMenu->m_nTopMenuOverrideCharacter = nCharacter;
}
// PC 0x00682DA0 GOG 0x00682B80 Xbox 0x0005A390
int CGuiInGame::GetTopMenuOverrideCharacter()
{
    if (m_pInGameMenu != NULL)
        return m_pInGameMenu->m_nTopMenuOverrideCharacter;
    return -1;
}
// PC 0x00682DC0 GOG 0x00682BA0 Xbox 0x00055070
BOOL CGuiInGame::GetGlobalFadeActive()
{
    if (m_pGlobalFade != NULL && m_pGuiManager->PanelExists(m_pGlobalFade) &&
        m_pGlobalFade->m_fAlpha >= 0.01f)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x00682E00 GOG 0x00682BE0 Xbox 0x001495D0
template <> inline CExoLinkedList<CExoString>::CExoLinkedList()
{
    m_pcExoLinkedListInternal = new CExoLinkedListInternal;
}
// Dead code: not in the PC executable
BOOL CGuiInGame::GetPartyAccessPanelUp(BOOL bAny)
{
    if (m_pGuiManager == NULL)
    {
        return FALSE;
    }
    if (m_pGuiManager->PanelExists(m_apScreenPanels[0]) != 0)
    {
        return TRUE;
    }
    return !bAny && m_pGuiManager->PanelExists(m_apScreenPanels[1]) != 0;
}
// PC 0x00682E70 GOG 0x00682C50 Xbox 0x00055250
void CGuiInGame::AppendToMsgBuffer(const CExoString& sMessage,
                                   unsigned long nType, unsigned char nColor)
{
    if (sMessage != "")
    {
        if (m_MessageBufferSize >= 64)
        {
            m_MessageBufferSize = 63;
            for (unsigned short i = 0; i < m_MessageBufferSize; i++)
            {
                m_pMessageBuffer[i] = m_pMessageBuffer[i + 1];
            }
        }
        m_pMessageBuffer[m_MessageBufferSize].m_sMessage = sMessage;
        m_pMessageBuffer[m_MessageBufferSize].m_nType = nType;
        m_pMessageBuffer[m_MessageBufferSize++].m_nColor = nColor;
    }
}
// PC 0x00682F30 GOG 0x00682D10 Xbox 0x00055310
void CGuiInGame::AppendToDialogBuffer(const CExoString& sMessage,
                                      const CExoString& sSpeaker)
{
    if (sMessage != "")
    {
        if (m_nDialogBufferSize >= 64)
        {
            m_nDialogBufferSize = 63;
            for (unsigned short i = 0; i < m_nDialogBufferSize; i++)
            {
                m_pDialogBuffer[i] = m_pDialogBuffer[i + 1];
            }
        }
        m_pDialogBuffer[m_nDialogBufferSize].m_sMessage = sMessage;
        m_pDialogBuffer[m_nDialogBufferSize].m_sSpeaker = sSpeaker;
        m_nDialogBufferSize++;
    }
}

// Dead code: not in the PC executable
void CGuiInGame::ToggleOff()
{
    if (!m_bReplyPending)
    {
        m_bReplyPending = TRUE;
    }
}

// PC 0x00682FE0 GOG 0x00682DC0 Xbox 0x0005A690
void CGuiInGame::ShowDialogEntry(const CExoString& sMessage,
                                 OBJECT_ID oidOwner, OBJECT_ID oidSpeaker)
{
#ifndef _XBOX
    if (m_nReplies <= 1u)
    {
        g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->HideMouse(16);
    }
#endif
    if (m_bDialogEntryShown)
    {
        m_pDialog->Reset();
    }
    else
    {
        m_bDialogEntryShown = TRUE;
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_DIALOG);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_DIALOG, TRUE);
#endif
        g_pAppManager->GetClientExoApp()->ResetDriveAcceleration();
        m_pBarkBubble->StopBark(TRUE);
    }
    m_pDialog->SetOwner(oidOwner);
    if (!m_pGuiManager->PanelExists(m_pDialog))
    {
        int nPanelType = 0;
        if (m_pDialog == m_pCameraDialog)
        {
            if (!bDisableLetterbox)
            {
                m_pDialogFade->SetMiddle();
                m_pGuiManager->AddPanel(m_pDialogFade, 0, TRUE);
                m_pDialogTop->SetTop();
                m_pGuiManager->AddPanel(m_pDialogTop, 0, TRUE);
                m_pDialogLetterbox->SetBottom();
                m_pGuiManager->AddPanel(m_pDialogLetterbox, 0, TRUE);
            }
        }
        else if (m_pDialog == m_pComputerDialog)
        {
            nPanelType = 2;
        }
        m_pGuiManager->AddPanel(m_pDialog, nPanelType, TRUE);
        SetSWGuiStatus(GUISTATUS_HIDE_MAIN_INTERFACE, TRUE);
    }
    m_pDialog->SetDialogMessage(sMessage);
}
// PC 0x00683100 GOG 0x00682EE0 Xbox 0x00055D30
int CGuiInGame::StoreLastDialogAnimationData()
{
    int i;

    ClearLastDialogAnimationData();
    m_nLastDialogAnimations = m_nDialogAnimations;
    if (m_nLastDialogAnimations != 0)
    {
        m_pLastDialogAnimations = new OBJECT_ID[m_nDialogAnimations];
        m_pLastDialogAnimationFlags = new unsigned short[m_nDialogAnimations];
    }
    for (i = 0; i < m_nDialogAnimations; i++)
    {
        m_pLastDialogAnimations[i] = m_pDialogAnimations[i];
        m_pLastDialogAnimationFlags[i] = m_pDialogAnimationFlags[i];
    }
    return i;
}
// PC 0x006831D0 GOG 0x00682FB0 Xbox 0x00055E00
void CGuiInGame::ClearRepliesData()
{
    if (m_asReplyText != NULL)
    {
        delete[] m_asReplyText;
        m_asReplyText = NULL;
    }
    if (m_pnReplyIndex != NULL)
    {
        delete m_pnReplyIndex;
        m_pnReplyIndex = NULL;
    }
    if (m_poidReplyListener != NULL)
    {
        delete m_poidReplyListener;
        m_poidReplyListener = NULL;
    }
    if (m_pnReplyCameraAngle != NULL)
    {
        delete m_pnReplyCameraAngle;
        m_pnReplyCameraAngle = NULL;
    }
    if (m_pnReplyCameraId != NULL)
    {
        delete m_pnReplyCameraId;
        m_pnReplyCameraId = NULL;
    }
    if (m_pfReplyCameraHeight != NULL)
    {
        delete m_pfReplyCameraHeight;
        m_pfReplyCameraHeight = NULL;
    }
    if (m_pfReplyTargetHeight != NULL)
    {
        delete m_pfReplyTargetHeight;
        m_pfReplyTargetHeight = NULL;
    }
    if (m_pnReplyWaitFlags != NULL)
    {
        delete m_pnReplyWaitFlags;
        m_pnReplyWaitFlags = NULL;
    }
    if (m_pnReplyCameraAnimation != NULL)
    {
        delete m_pnReplyCameraAnimation;
        m_pnReplyCameraAnimation = NULL;
    }
    if (m_pfReplyFieldOfView != NULL)
    {
        delete m_pfReplyFieldOfView;
        m_pfReplyFieldOfView = NULL;
    }
    if (m_pnReplyVideoEffect != NULL)
    {
        delete m_pnReplyVideoEffect;
        m_pnReplyVideoEffect = NULL;
    }
    if (m_pnReplyFadeType != NULL)
    {
        delete m_pnReplyFadeType;
        m_pnReplyFadeType = NULL;
    }
    if (m_pvReplyFadeColor != NULL)
    {
        delete m_pvReplyFadeColor;
        m_pvReplyFadeColor = NULL;
    }
    if (m_pfReplyFadeDelay != NULL)
    {
        delete m_pfReplyFadeDelay;
        m_pfReplyFadeDelay = NULL;
    }
    if (m_pfReplyFadeLength != NULL)
    {
        delete m_pfReplyFadeLength;
        m_pfReplyFadeLength = NULL;
    }
    for (int i = 0; i < m_nReplies; i++)
    {
        if (m_pnReplyAnimations[i] != 0)
        {
            OBJECT_ID* pnIDs = m_ppnReplyAnimationIDs[i];
            unsigned short* pnFlags = m_ppnReplyAnimationFlags[i];
            if (pnIDs != NULL)
            {
                delete pnIDs;
            }
            if (pnFlags != NULL)
            {
                delete pnFlags;
            }
        }
    }
    if (m_ppnReplyAnimationIDs != NULL)
    {
        delete m_ppnReplyAnimationIDs;
        m_ppnReplyAnimationIDs = NULL;
    }
    if (m_ppnReplyAnimationFlags != NULL)
    {
        delete m_ppnReplyAnimationFlags;
        m_ppnReplyAnimationFlags = NULL;
    }
    if (m_pnReplyAnimations != NULL)
    {
        delete m_pnReplyAnimations;
        m_pnReplyAnimations = NULL;
    }
    m_nReplies = 0;
}
// PC 0x00683410 GOG 0x006831F0 Xbox 0x00056050
int CGuiInGame::InitializeRepliesData(unsigned long nReplies)
{
    int nResult = 0;
    ClearRepliesData();
    m_nReplies = nReplies;
    m_asReplyText = new CExoString[nReplies];
    m_pnReplyIndex = new unsigned long[m_nReplies];
    m_poidReplyListener = new OBJECT_ID[m_nReplies];
    m_pnReplyCameraAngle = new unsigned long[m_nReplies];
    m_pnReplyCameraId = new int[m_nReplies];
    m_pfReplyCameraHeight = new float[m_nReplies];
    m_pfReplyTargetHeight = new float[m_nReplies];
    m_pnReplyWaitFlags = new unsigned long[m_nReplies];
    m_pnReplyCameraAnimation = new unsigned short[m_nReplies];
    m_pfReplyFieldOfView = new float[m_nReplies];
    m_pnReplyVideoEffect = new int[m_nReplies];
    m_pnReplyFadeType = new unsigned char[m_nReplies];
    m_pvReplyFadeColor = new Vector[m_nReplies];
    m_pfReplyFadeDelay = new float[m_nReplies];
    m_pfReplyFadeLength = new float[m_nReplies];
    m_pnReplyAnimations = new int[m_nReplies];
    m_ppnReplyAnimationIDs = new OBJECT_ID*[m_nReplies];
    m_ppnReplyAnimationFlags = new unsigned short*[m_nReplies];
    if (m_asReplyText != NULL &&
        m_pnReplyIndex != NULL &&
        m_poidReplyListener != NULL &&
        m_pnReplyCameraAngle != NULL &&
        m_pnReplyCameraId != NULL &&
        m_pfReplyCameraHeight != NULL &&
        m_pfReplyTargetHeight != NULL &&
        m_pnReplyWaitFlags != NULL &&
        m_pnReplyCameraAnimation != NULL &&
        m_pfReplyFieldOfView != NULL &&
        m_pnReplyVideoEffect != NULL &&
        m_pnReplyFadeType != NULL &&
        m_pvReplyFadeColor != NULL &&
        m_pfReplyFadeDelay != NULL &&
        m_pfReplyFadeLength != NULL &&
        m_pnReplyAnimations != NULL &&
        *m_ppnReplyAnimationIDs != NULL &&
        *m_ppnReplyAnimationFlags != NULL)
    {
        nResult = 1;
    }
    return nResult;
}
#ifndef _XBOX
BOOL CGuiInGame::SetAnimatedCamera(unsigned short nAnimation, float fFieldOfView)  // PC 0x006836D0 GOG 0x006834B0
{
    if (!m_bAnimatedCameraLoaded ||
        nAnimation < CUTSCENE_ANIMATION_FIRST ||
        nAnimation > CUTSCENE_ANIMATION_WL_LAST)
    {
        return FALSE;
    }

    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (pModule == NULL)
    {
        EXOXBOXASSERT(0);
        return FALSE;
    }

    OBJECT_ID oidCamera = m_oidCameraAnimationObject;
    m_bAnimatedCameraActive = TRUE;
    m_bShotCameraInitialized = FALSE;
    m_nDialogCameraAnimation = nAnimation;
    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidCamera);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pObject->AsSWSObject()->TimeStampCameraAnimation();
    }
    OBJECT_ID oidTarget = m_oidDialogObject1;
    m_fAnimatedCameraTime = pModule->SetAnimatedCamera(
        nAnimation, fFieldOfView, oidTarget);
    return TRUE;
}
#endif
// PC 0x00683790 GOG 0x00683570 Xbox 0x000567D0
void CGuiInGame::ShutDown()
{
    if (m_bItemCreateMenuAvailable)
    {
        m_pGuiManager = NULL;
        if (m_pBarkBubble != NULL)
        {
            delete m_pBarkBubble;
            m_pBarkBubble = NULL;
        }
        if (m_pExamineBox != NULL)
        {
            delete m_pExamineBox;
            m_pExamineBox = NULL;
        }
        if (m_pContainer != NULL)
        {
            delete m_pContainer;
            m_pContainer = NULL;
        }
        if (m_pItemCreateMenu != NULL)
        {
            delete m_pItemCreateMenu;
            m_pItemCreateMenu = NULL;
        }
        if (m_pLoadModuleDebugMenu != NULL)
        {
            delete m_pLoadModuleDebugMenu;
            m_pLoadModuleDebugMenu = NULL;
        }
        if (m_pPowersFeatsSkillsDebugMenu != NULL)
        {
            delete m_pPowersFeatsSkillsDebugMenu;
            m_pPowersFeatsSkillsDebugMenu = NULL;
        }
        if (m_pSubItemCreateMenu != NULL)
        {
            delete m_pSubItemCreateMenu;
            m_pSubItemCreateMenu = NULL;
        }
        if (m_pInGameMenu != NULL)
        {
            delete m_pInGameMenu;
            m_pInGameMenu = NULL;
        }
        if (m_pDialogTop != NULL)
        {
            delete m_pDialogTop;
            m_pDialogTop = NULL;
        }
        if (m_pDialogLetterbox != NULL)
        {
            delete m_pDialogLetterbox;
            m_pDialogLetterbox = NULL;
        }
        if (m_pDialogFade != NULL)
        {
            delete m_pDialogFade;
            m_pDialogFade = NULL;
        }
        if (m_pCameraDialog != NULL)
        {
            delete m_pCameraDialog;
            m_pCameraDialog = NULL;
        }
        if (m_pComputerDialog != NULL)
        {
            delete m_pComputerDialog;
            m_pComputerDialog = NULL;
        }
        if (m_pComputerScreen != NULL)
        {
            delete m_pComputerScreen;
            m_pComputerScreen = NULL;
        }
        if (m_pGlobalFade != NULL)
        {
            delete m_pGlobalFade;
            m_pGlobalFade = NULL;
        }
        if (m_pMessagesPanel != NULL)
        {
            delete m_pMessagesPanel;
            m_pMessagesPanel = NULL;
        }
        if (m_pPausePanel != NULL)
        {
            delete m_pPausePanel;
            m_pPausePanel = NULL;
        }
        if (m_pSoloModeQuery != NULL)
        {
            delete m_pSoloModeQuery;
            m_pSoloModeQuery = NULL;
        }
        if (m_pAreaTransition != NULL)
        {
            delete m_pAreaTransition;
            m_pAreaTransition = NULL;
        }
        if (m_pStatusSummary != NULL)
        {
            delete m_pStatusSummary;
            m_pStatusSummary = NULL;
        }
        if (m_pPendingStatusSummary != NULL)
        {
            delete m_pPendingStatusSummary;
            m_pPendingStatusSummary = NULL;
        }
        if (m_pStorePanel != NULL)
        {
            delete m_pStorePanel;
            m_pStorePanel = NULL;
        }
        if (m_pMainInterface != NULL)
        {
            delete m_pMainInterface;
            m_pMainInterface = NULL;
        }
        for (int nScreen = 0; nScreen < IN_GAME_SCREEN_COUNT; nScreen++)
        {
#ifndef _XBOX
            if (nScreen == SCREEN_EQUIP)
            {
                ((CSWGuiInGameEquip*)m_apScreenPanels[SCREEN_EQUIP])->ShutdownCleanup();
            }
#endif
            if (m_apScreenPanels[nScreen] != NULL)
            {
                delete m_apScreenPanels[nScreen];
                m_apScreenPanels[nScreen] = NULL;
            }
        }
        if (m_pGalaxyMap != NULL)
        {
            delete m_pGalaxyMap;
            m_pGalaxyMap = NULL;
        }
        if (m_pnStuntModelIDs != NULL)
        {
            delete [] m_pnStuntModelIDs;
            m_pnStuntModelIDs = NULL;
        }
        if (m_pStuntModelResRefs != NULL)
        {
            delete [] m_pStuntModelResRefs;
            m_pStuntModelResRefs = NULL;
        }
        if (m_pDialogAnimations != NULL)
        {
            delete [] m_pDialogAnimations;
            m_pDialogAnimations = NULL;
        }
        if (m_pDialogAnimationFlags != NULL)
        {
            delete [] m_pDialogAnimationFlags;
            m_pDialogAnimationFlags = NULL;
        }
        if (m_pLastDialogAnimations != NULL)
        {
            delete [] m_pDialogAnimations;
            m_pDialogAnimations = NULL;
        }
        if (m_pLastDialogAnimationFlags != NULL)
        {
            delete [] m_pLastDialogAnimationFlags;
            m_pLastDialogAnimationFlags = NULL;
        }
        m_nStuntModels = 0;
        ClearRepliesData();
        ClearDialogAnimationData();
        ClearLastDialogAnimationData();
        m_bPaused = FALSE;
#ifndef _XBOX
        m_nPauseState = 0;
#endif
        m_bItemCreateMenuAvailable = FALSE;
    }
}
// PC 0x00683AB0 GOG 0x00683890 Xbox 0x0005C140
int CGuiInGame::ResetDialogAnimations()
{
    int nAnimations = m_nLastDialogAnimations;
    for (unsigned int i = 0; i < nAnimations; i++)
    {
        OBJECT_ID oidObject = m_pLastDialogAnimations[i];
        CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
        CSWCObject* pObject = pClientApp->GetGameObject(oidObject);
        if (pObject != NULL)
        {
            if (pObject->AsSWCCreature() != NULL)
            {
                CSWCCreature* pCreature = pObject->AsSWCCreature();
                OBJECT_ID oidCreature = pCreature->GetId();
                if (CanPlayDialogAnimations(oidCreature))
                {
                    pCreature->m_bPlayedOutOfPlace = FALSE;
                    if (pCreature->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                        pCreature->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                    pCreature->m_pAnimBase->SetInCutscene(FALSE);
                }
            }
            if (pObject->AsSWCPlaceable() != NULL)
            {
                CSWCPlaceable* pPlaceable = pObject->AsSWCPlaceable();
                CSWSPlaceable* pServerPlaceable = pPlaceable->GetServerPlaceable();
                if (pPlaceable != NULL)
                {
                    pPlaceable->m_bPlayedOutOfPlace = FALSE;
                    pPlaceable->SetAnimation(pServerPlaceable->GetAnimation(), 0, 0);
                    pPlaceable->m_pAnimBase->SetInCutscene(FALSE);
                }
#ifdef _XBOX
                else
                {
                    EXOXBOXASSERT(0);
                }
#endif
            }
        }
        nAnimations = m_nLastDialogAnimations;
    }
    return nAnimations;
}
// PC 0x00683BA0 GOG 0x00683980 Xbox 0x0005C240
void CGuiInGame::ResetTalkAnimations()
{
    CSWCObject* pObject;

    pObject = g_pAppManager->m_pClientExoApp->GetGameObject(m_oidPreviousDialogObject1);
    if (pObject != NULL && pObject->AsSWCObject() != NULL)
    {
        if (pObject->AsSWCCreature() != NULL)
        {
            if (CanPlayDialogAnimations(pObject->AsSWCCreature()->GetId()))
            {
                if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                    pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                CSWCObject* pCutsceneObject = pObject->AsSWCObject();
                pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
            }
        }
        else
        {
            if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE &&
                pObject->AsSWCDoor() == NULL)
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
            CSWCObject* pCutsceneObject = pObject->AsSWCObject();
            pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
        }
    }

    pObject = g_pAppManager->m_pClientExoApp->GetGameObject(m_oidPreviousDialogObject2);
    if (pObject != NULL && pObject->AsSWCObject() != NULL)
    {
        if (pObject->AsSWCCreature() != NULL)
        {
            if (CanPlayDialogAnimations(pObject->AsSWCCreature()->GetId()))
            {
                if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                    pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                CSWCObject* pCutsceneObject = pObject->AsSWCObject();
                pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
            }
        }
        else
        {
            if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE &&
                pObject->AsSWCDoor() == NULL)
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
            CSWCObject* pCutsceneObject = pObject->AsSWCObject();
            pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
        }
    }
}

inline OBJECT_ID CGuiInGame::GetDialogCamera()
{
    return m_oidDialogCamera;
}
// PC 0x00683D10 GOG 0x00683AF0
#ifdef _XBOX
int CGuiInGame::ShowSWInGameGui()  // Xbox 0x00056F30
#else
int CGuiInGame::ShowSWInGameGui(int nMenu)
#endif
{
    if (m_bItemCreateMenuAvailable)
    {
        CSWGuiManager* pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->ResetPartyMemberItemUse();
        if (pGuiManager != NULL)
        {
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
            g_pAppManager->GetClientExoApp()->IndicateObject(NULL, 0);
            SetSWGuiStatus(GUISTATUS_HIDE_MAIN_INTERFACE, TRUE);
            CExoString sOpenScript("k_sup_guiopen");
            g_pVirtualMachine->RunScript(&sOpenScript, 0, FALSE);

#ifdef _XBOX
            if (g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter() != NULL)
#else
            if (nMenu >= 0 && nMenu < IN_GAME_SCREEN_COUNT)
                m_nLastGuiPanel = nMenu;
            else if (g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter() != NULL)
#endif
            {
                if (g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter()->
                    GetServerCreature()->m_pStats->CanLevelUp())
                    m_nLastGuiPanel = SCREEN_CHARACTER;
            }

            UpdateCreatedInGameGUI(SCREEN_NONE, m_nLastGuiPanel);

            pGuiManager->AddPanel(m_pInGameMenu, 0, TRUE);
            pGuiManager->AddPanel(m_apScreenPanels[m_nLastGuiPanel],
                                 CSWGuiManager::PANEL_MODE_FOREGROUND, TRUE);
            pGuiManager->SendPanelToBack(m_apScreenPanels[m_nLastGuiPanel]);
            m_pInGameMenu->SetActiveControlID(m_nLastGuiPanel, FALSE);
            m_pPartySelection = 1;
            if (!m_bPaused)
                g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                    SendPlayerToServerInput_TogglePauseRequest();
            m_pBarkBubble->Pause();
            if (g_pVirtualMachine != NULL)
            {
                CExoString sScreenScript("k_pend_screenchg");
                g_pVirtualMachine->RunScript(&sScreenScript, OBJECT_INVALID, FALSE);
            }

            m_pGuiManager->PlayGuiSound(CSWGuiManager::GUISOUND_PAZAAK_START);
        }
    }
    return m_pPartySelection;
}

#ifdef _XBOX
BOOL CGuiInGame::HideSWInGameGui()  // Xbox 0x0005C3B0
{
    if (m_bItemCreateMenuAvailable)
    {
        CSWGuiManager* pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        if (pGuiManager == NULL)
            return FALSE;
        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface != NULL)
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->RevertActionBarStates();
        if (pGuiManager->m_lModalPanels.num == 0)
        {
            SetSWGuiStatus(GUISTATUS_RESTORE_MAIN_INTERFACE, TRUE);
            pGuiManager->RemovePanel(m_pInGameMenu);
            if (g_bCreateAllGUIs)
                pGuiManager->RemovePanel(m_apScreenPanels[m_nLastGuiPanel]);

            int nOldScreen = m_nLastGuiPanel;
            int nNewScreen = SCREEN_NONE;
            m_pPartySelection = 0;
            UpdateCreatedInGameGUI(nOldScreen, nNewScreen);
            if (m_bPaused)
            {
                if (g_bInScreenshotMode == FALSE && !m_pGuiManager->PanelExists(m_pPausePanel))
                {
                    m_pGuiManager->AddPanel(m_pPausePanel, SWGUI_PANEL_MODE_OVERLAY, TRUE);
                    m_pGuiManager->SendPanelToBack(m_pPausePanel);
                }
            }
            else
            {
                g_pAppManager->GetClientExoApp()->GetSWCMessage()
                    ->SendPlayerToServerInput_TogglePauseRequest();
            }

            m_pBarkBubble->Resume();
            m_pGuiManager->PlayGuiSound(5);
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
            return TRUE;
        }
    }
    return FALSE;
}
#else
BOOL CGuiInGame::HideSWInGameGui(BOOL bHidePause)  // PC 0x00683F10 GOG 0x00683CF0
{
    if (m_bItemCreateMenuAvailable)
    {
        CSWGuiManager* pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        if (pGuiManager == NULL)
            return FALSE;
        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface != NULL)
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->RevertActionBarStates();
        if (pGuiManager->m_lModalPanels.num == 0)
        {
            SetSWGuiStatus(GUISTATUS_RESTORE_MAIN_INTERFACE, TRUE);
            pGuiManager->RemovePanel(m_pInGameMenu);
            if (g_bCreateAllGUIs)
                pGuiManager->RemovePanel(m_apScreenPanels[m_nLastGuiPanel]);

            int nOldScreen = m_nLastGuiPanel;
            m_pPartySelection = 0;
            UpdateCreatedInGameGUI(nOldScreen, SCREEN_NONE);
            if (m_bPaused)
            {
                if (!bHidePause)
                {
                    if (g_bInScreenshotMode == FALSE && !m_pGuiManager->PanelExists(m_pPausePanel))
                    {
                        m_pGuiManager->AddPanel(m_pPausePanel, SWGUI_PANEL_MODE_OVERLAY, TRUE);
                        m_pGuiManager->SendPanelToBack(m_pPausePanel);
                    }
                }
            }
            else
            {
                g_pAppManager->GetClientExoApp()->GetSWCMessage()
                    ->SendPlayerToServerInput_TogglePauseRequest();
            }
            if (bHidePause && m_pGuiManager->PanelExists(m_pPausePanel))
                m_pPausePanel->SetToBeRemoved(FALSE);

            m_pBarkBubble->Resume();

            m_pGuiManager->PlayGuiSound(5);
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
            return TRUE;
        }
    }
    return FALSE;
}
#endif
// PC 0x00684070 GOG 0x00683E50 Xbox 0x00057180
void CGuiInGame::NextSWInGameGui()
{
    if (m_bItemCreateMenuAvailable)
    {
        CSWGuiManager* pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        if (g_bCreateAllGUIs && m_pPartySelection != 0 && pGuiManager != NULL)
            pGuiManager->RemovePanel(m_apScreenPanels[m_nLastGuiPanel]);

        int nOldScreen = m_nLastGuiPanel;
        m_nLastGuiPanel++;
        if (m_nLastGuiPanel >= IN_GAME_SCREEN_COUNT)
            m_nLastGuiPanel = SCREEN_EQUIP;
        UpdateCreatedInGameGUI(nOldScreen,
            m_pPartySelection != 0 && pGuiManager != NULL ? m_nLastGuiPanel : SCREEN_NONE);

        if (m_pPartySelection != 0 && pGuiManager != NULL)
        {
            pGuiManager->AddPanel(m_apScreenPanels[m_nLastGuiPanel],
                                 CSWGuiManager::PANEL_MODE_FOREGROUND, TRUE);
            pGuiManager->SendPanelToBack(m_apScreenPanels[m_nLastGuiPanel]);
            m_pInGameMenu->SetActiveControlID(m_nLastGuiPanel, TRUE);
            if (g_pVirtualMachine != NULL)
            {
                CExoString sScript("k_pend_screenchg");
                g_pVirtualMachine->RunScript(&sScript, OBJECT_INVALID, FALSE);
            }
        }
    }
}
// PC 0x00684190 GOG 0x00683F70 Xbox 0x00057270
void CGuiInGame::PrevSWInGameGui()
{
    if (m_bItemCreateMenuAvailable)
    {
        CSWGuiManager* pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        if (g_bCreateAllGUIs && m_pPartySelection != 0 && pGuiManager != NULL)
            pGuiManager->RemovePanel(m_apScreenPanels[m_nLastGuiPanel]);

        int nOldScreen = m_nLastGuiPanel;
        m_nLastGuiPanel--;
        if (m_nLastGuiPanel < 0)
            m_nLastGuiPanel = IN_GAME_SCREEN_COUNT - 1;
        UpdateCreatedInGameGUI(nOldScreen,
            m_pPartySelection != 0 && pGuiManager != NULL ? m_nLastGuiPanel : SCREEN_NONE);

        if (m_pPartySelection != 0 && pGuiManager != NULL)
        {
            pGuiManager->AddPanel(m_apScreenPanels[m_nLastGuiPanel],
                                 CSWGuiManager::PANEL_MODE_FOREGROUND, TRUE);
            pGuiManager->SendPanelToBack(m_apScreenPanels[m_nLastGuiPanel]);
            m_pInGameMenu->SetActiveControlID(m_nLastGuiPanel, TRUE);
            if (g_pVirtualMachine != NULL)
            {
                CExoString sScript("k_pend_screenchg");
                g_pVirtualMachine->RunScript(&sScript, OBJECT_INVALID, FALSE);
            }
        }
    }
}
// PC 0x006842B0 GOG 0x00684090
void CGuiInGame::SwitchToSWInGameGui(int nMenu)
{
    if (nMenu >= 0 && nMenu < IN_GAME_SCREEN_COUNT &&
        nMenu != m_nLastGuiPanel && m_bItemCreateMenuAvailable)
    {
        CSWGuiManager* pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        if (g_bCreateAllGUIs && m_pPartySelection != 0 && pGuiManager != NULL)
            pGuiManager->RemovePanel(m_apScreenPanels[m_nLastGuiPanel]);

        UpdateCreatedInGameGUI(m_nLastGuiPanel,
            m_pPartySelection != 0 && pGuiManager != NULL ? nMenu : SCREEN_NONE);
        m_nLastGuiPanel = nMenu;

        if (m_pPartySelection != 0 && pGuiManager != NULL)
        {
            pGuiManager->AddPanel(m_apScreenPanels[m_nLastGuiPanel],
                                 CSWGuiManager::PANEL_MODE_FOREGROUND, TRUE);
            pGuiManager->SendPanelToBack(m_apScreenPanels[m_nLastGuiPanel]);
            m_pInGameMenu->SetActiveControlID(m_nLastGuiPanel, TRUE);
            if (g_pVirtualMachine != NULL)
            {
                CExoString sScript("k_pend_screenchg");
                g_pVirtualMachine->RunScript(&sScript, OBJECT_INVALID, FALSE);
            }
        }
    }
}
// PC 0x006843E0 GOG 0x006841C0 Xbox 0x000578E0
BOOL CGuiInGame::IsLoopingDialogAnimation(unsigned short nAnimation)
{
    if (nAnimation >= SERVER_ANIMATION_FIRST &&
        nAnimation < g_pRules->m_p2DArrays->m_pDialogAnimations->GetNumRows() +
                         SERVER_ANIMATION_FIRST)
    {
        unsigned short nRow = nAnimation - SERVER_ANIMATION_FIRST;
        C2DA* pAnimations = g_pRules->m_p2DArrays->m_pDialogAnimations;
        BOOL bLooping;
        BOOL bDialog;
        if (!pAnimations->GetINTEntry(
                nRow, CTwoDimArrays::COL2DA_DIALOGANIMATIONS_LOOPING,
                &bLooping))
        {
            return FALSE;
        }
        pAnimations = g_pRules->m_p2DArrays->m_pDialogAnimations;
        if (pAnimations->GetINTEntry(
                nRow, CTwoDimArrays::COL2DA_DIALOGANIMATIONS_DIALOG,
                &bDialog) && bLooping && bDialog)
        {
            return TRUE;
        }
        return FALSE;
    }
    else
    {
        C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
        BOOL bLooping;
        BOOL bDialog;
        if (!pAnimations->GetINTEntry(
                nAnimation, CTwoDimArrays::COL2DA_ANIMATIONS_LOOPING,
                &bLooping))
        {
            return IsLoopingDialogStuntAnimation(nAnimation);
        }
        pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
        if ((pAnimations->GetINTEntry(
                 nAnimation, CTwoDimArrays::COL2DA_ANIMATIONS_DIALOG,
                 &bDialog) && bLooping && bDialog) ||
            IsLoopingDialogStuntAnimation(nAnimation))
        {
            return TRUE;
        }
        return FALSE;
    }
}
// PC 0x00684510 GOG 0x006842F0 Xbox 0x00057A10
BOOL CGuiInGame::IsFireForgetDialogAnimation(unsigned short nAnimation)
{
    if (nAnimation >= SERVER_ANIMATION_FIRST &&
        nAnimation < g_pRules->m_p2DArrays->m_pDialogAnimations->GetNumRows() +
                         SERVER_ANIMATION_FIRST)
    {
        unsigned short nRow = nAnimation - SERVER_ANIMATION_FIRST;
        C2DA* pAnimations = g_pRules->m_p2DArrays->m_pDialogAnimations;
        BOOL bFireForget;
        BOOL bDialog;
        if (!pAnimations->GetINTEntry(
                nRow, CTwoDimArrays::COL2DA_DIALOGANIMATIONS_FIREFORGET,
                &bFireForget))
        {
            return FALSE;
        }
        pAnimations = g_pRules->m_p2DArrays->m_pDialogAnimations;
        if (!pAnimations->GetINTEntry(
                nRow, CTwoDimArrays::COL2DA_DIALOGANIMATIONS_DIALOG,
                &bDialog))
        {
            return FALSE;
        }
        if (bFireForget && bDialog)
        {
            return TRUE;
        }
        return FALSE;
    }
    else
    {
        C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
        BOOL bFireForget;
        BOOL bDialog;

        if (!pAnimations->GetINTEntry(
                nAnimation, CTwoDimArrays::COL2DA_ANIMATIONS_FIREFORGET,
                &bFireForget))
        {
            return nAnimation >= CUTSCENE_ANIMATION_FIRST &&
                   nAnimation <= CUTSCENE_ANIMATION_W_LAST;
        }
        pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
        if ((pAnimations->GetINTEntry(
                 nAnimation, CTwoDimArrays::COL2DA_ANIMATIONS_DIALOG,
                 &bDialog) && bFireForget && bDialog) ||
            (nAnimation >= CUTSCENE_ANIMATION_FIRST &&
             nAnimation <= CUTSCENE_ANIMATION_W_LAST))
        {
            return TRUE;
        }
        return FALSE;
    }
}

// PC 0x00684640 GOG 0x00684420 Xbox 0x00057BF0
void CGuiInGame::CleanUpEntryNode()
{
    m_vComputerCameraShot = Vector();
    m_bComputerCameraShot = FALSE;
    m_fComputerCameraMicRange = 0;
    m_pDialogFade->ResetFade();
    if (m_pDialog == NULL)
    {
        ResetComputerCameraShot();
    }
    else if (m_pDialog != m_pCameraDialog)
    {
        ResetComputerCameraShot();
    }
    m_fAnimatedCameraTime = 0.0f;
#ifdef _XBOX
    g_pExoInput->CoolDownEvent(GUIEVENT_ACTIVATE, 0x2EE);
    g_pExoInput->CoolDownEvent(GUIEVENT_ACCEPT, 0x2EE);
#else
    g_pExoInput->CoolDownEvent(CClientExoAppInternal::INPUT_EVENT_MOUSE_LEFT, 0x2EE);
    g_pExoInput->CoolDownEvent(CClientExoAppInternal::INPUT_EVENT_GUI_ACCEPT, 0x2EE);
#endif
}
// PC 0x006846E0 GOG 0x006844C0 Xbox 0x00057C90
void CGuiInGame::CleanUpReplyNode()
{
    m_vComputerCameraShot = Vector();
    m_bComputerCameraShot = FALSE;
    m_fComputerCameraMicRange = 0;
    m_pDialogFade->ResetFade();
    ClearRepliesData();
    if (m_pDialog == NULL)
    {
        ResetComputerCameraShot();
    }
    else if (m_pDialog != m_pCameraDialog)
    {
        ResetComputerCameraShot();
    }
    m_fAnimatedCameraTime = 0.0f;
#ifdef _XBOX
    g_pExoInput->CoolDownEvent(GUIEVENT_ACTIVATE, 750);
    g_pExoInput->CoolDownEvent(GUIEVENT_ACCEPT, 750);
#else
    g_pExoInput->CoolDownEvent(CClientExoAppInternal::INPUT_EVENT_MOUSE_LEFT, 750);
    g_pExoInput->CoolDownEvent(CClientExoAppInternal::INPUT_EVENT_GUI_ACCEPT, 750);
#endif
}
#ifndef _XBOX
// PC 0x00684790 GOG 0x00684570
BOOL CGuiInGame::HandleDialogSound(OBJECT_ID oidSpeaker, const CResRef& cSound)
{
    CSWCObject* pObject = g_pAppManager->m_pClientExoApp->GetGameObject(
        m_oidDialogObject1);
    if (pObject == NULL || pObject->AsSWCObject() == NULL)
        return FALSE;
    CSWCObject* pClientObject = pObject->AsSWCObject();
    if (cSound.IsValid() && pClientObject != NULL)
    {
        if (m_pDialogSound != NULL)
        {
            m_pDialogSound->Stop();
            delete m_pDialogSound;
        }
        m_pDialogSound = new CExoStreamingSoundSource(TRUE);
        m_pDialogSound->SetPriorityGroup(
            CExoStreamingSoundSource::PRIORITY_GROUP_DIALOG_VOICE);
        if (!m_pDialogSound->Play(cSound, RESTYPE_MP3, TRUE, FALSE, FALSE))
        {
            if (g_bVODebugEnabled)
            {
                char szSound[17];
                cSound.CopyToString(szSound);
                EXOLOG("HandleDialogSound: no mp3 %s mode %d\n", szSound,
                       g_pExoSound->GetSoundMode());
            }
            if (!m_pDialogSound->Play(cSound, RESTYPE_WAV, TRUE, FALSE, FALSE))
            {
                if (g_bVODebugEnabled)
                {
                    char szSound[17];
                    cSound.CopyToString(szSound);
                    EXOLOG("HandleDialogSound: no wav %s mode %d\n", szSound,
                           g_pExoSound->GetSoundMode());
                }
                pClientObject->LipSync(cSound);
                return FALSE;
            }
        }
        SetDialogLipSync(oidSpeaker, cSound);
    }
    m_oidDialogSoundObject = pClientObject->GetId();
    return TRUE;
}
#endif

#ifndef _XBOX
void CGuiInGame::UpdateAreaTransitionGUI()  // PC 0x00684920 GOG 0x006846C0
{
    if (m_bItemCreateMenuAvailable && m_pGuiManager != NULL &&
        m_pAreaTransition != NULL)
    {
        CSWCModule* pModule;
        CSWSArea* pServerArea;
        if (g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
            (pModule = g_pAppManager->GetClientExoApp()->GetModule())->m_pArea != 0 &&
            (pServerArea = pModule->m_pArea->GetServerArea()) != 0 &&
            m_nSWGuiState == GUISTATE_MAIN_INTERFACE)
        {
            Vector vPosition = m_pAreaTransition->m_vTransitionPosition;
            if (m_pAreaTransition->m_oidTransitionObject == m_oidAreaTransition &&
                magnitude(vPosition - m_vAreaTransition) < 0.0001f)
                return;

            if (m_oidAreaTransition == OBJECT_INVALID)
                HideAreaTransition();
            else if (pServerArea->m_bTransitionPending)
            {
                if (m_pGuiManager->PanelExists(m_pAreaTransition))
                    m_pGuiManager->SendPanelToBack(m_pAreaTransition);
            }
            else
            {
                m_pAreaTransition->SetTransitionObject(m_oidAreaTransition,
                                                       m_vAreaTransition);
                if (!m_pGuiManager->PanelExists(m_pAreaTransition))
                {
                    m_pGuiManager->AddPanel(m_pAreaTransition,
                        SWGUI_PANEL_MODE_OVERLAY, TRUE);
                    m_pGuiManager->SendPanelToBack(m_pAreaTransition);
                }
            }
        }
        else
            HideAreaTransition();
    }
}
#endif

#ifdef _XBOX

void CGuiInGame::UpdateAreaTransitionGUI(OBJECT_ID oidArea,  // Xbox 0x0005CAA0
                                         const Vector& vPosition)
{
    CSWCModule* pModule;
    CSWSArea* pServerArea;
    if (g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
        (pModule = g_pAppManager->GetClientExoApp()->GetModule())->m_pArea != 0 &&
        (pServerArea = pModule->GetArea()->GetServerArea()) != 0 &&
        oidArea != OBJECT_INVALID &&
        m_nSWGuiState == GUISTATE_MAIN_INTERFACE)
    {
        if (pServerArea->m_bTransitionPending)
        {
            if (m_pGuiManager->PanelExists(m_pAreaTransition))
                m_pGuiManager->SendPanelToBack(m_pAreaTransition);
        }
        else if (m_bItemCreateMenuAvailable && m_pGuiManager != NULL &&
                 m_pAreaTransition != NULL)
        {
            m_pAreaTransition->SetTransitionObject(oidArea, vPosition);
            if (!m_pGuiManager->PanelExists(m_pAreaTransition))
            {
                m_pGuiManager->AddPanel(m_pAreaTransition,
                    SWGUI_PANEL_MODE_OVERLAY, TRUE);
                m_pGuiManager->SendPanelToBack(m_pAreaTransition);
            }
        }
    }
    else
        HideAreaTransition();
}

OBJECT_ID CGuiInGame::GetAreaTransitionObject()  // Xbox 0x000590A0
{
    if (m_pAreaTransition == NULL)
    {
        return OBJECT_INVALID;
    }
    return m_pAreaTransition->m_oidTransitionObject;
}
#endif
// PC 0x00684A90 GOG 0x00684830 Xbox 0x00059110
void CGuiInGame::SetGlobalDialogState(int nState)
{
    m_nGlobalDialogState = nState;
#ifndef _XBOX
    g_bLetterBoxMode = nState == 1;
#endif
    if (nState == 0)
    {
        m_bAnimatedCut = FALSE;
        g_pAppManager->GetServerExoApp()->SetIgnoreConversationStartRange(FALSE);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalUnpauseableState(FALSE);
#ifndef _XBOX
        if (m_bHoldWorldFadeInForDialog)
        {
            m_bHoldWorldFadeInForDialog = FALSE;
            StartGlobalFade(TRUE, 0.0f, 1.0f, Vector());
        }
        g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->ShowMouse(16);
#endif
    }
}
// PC 0x00684B50 GOG 0x006848F0 Xbox 0x00059620
void CGuiInGame::SetLockObjectOrientationInDialog(OBJECT_ID oidObject, BOOL bLock)
{
    if (bLock == TRUE)
    {
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject == NULL || pObject->AsSWCObject() == NULL)
            return;

        else
        {
            CExoLinkedListNode* pPosition = m_lDialogNoOrientList.m_pcExoLinkedListInternal->m_pHead;
            void* pObjectID = m_lDialogNoOrientList.m_pcExoLinkedListInternal->m_pHead;
            if (pObjectID != NULL)
                pObjectID = ((CExoLinkedListNode*)pObjectID)->m_pData;
            while (pPosition != NULL)
            {
                if (*(OBJECT_ID*)pObjectID == oidObject)
                    return;
                pObjectID = m_lDialogNoOrientList.m_pcExoLinkedListInternal->GetNext(pPosition);
            }
            OBJECT_ID* pLockedObjectID = new OBJECT_ID;
            if (pLockedObjectID != NULL)
            {
                *pLockedObjectID = oidObject;
                m_lDialogNoOrientList.m_pcExoLinkedListInternal->AddHead(pLockedObjectID);
            }
        }
    }
    else
    {
        CExoLinkedListNode* pPosition = m_lDialogNoOrientList.m_pcExoLinkedListInternal->m_pHead;
        void* pObjectID = m_lDialogNoOrientList.m_pcExoLinkedListInternal->m_pHead;
        if (pObjectID != NULL)
            pObjectID = ((CExoLinkedListNode*)pObjectID)->m_pData;
        while (pPosition != NULL)
        {
            if (*(OBJECT_ID*)pObjectID == oidObject)
            {
                m_lDialogNoOrientList.m_pcExoLinkedListInternal->Remove(pPosition);
                return;
            }
            pObjectID = m_lDialogNoOrientList.m_pcExoLinkedListInternal->GetNext(pPosition);
        }
    }
}
// PC 0x00684C40 GOG 0x006849E0 Xbox 0x00059710
BOOL CGuiInGame::GetCanOrientInDialog(OBJECT_ID oidObject)
{
    if (oidObject != OBJECT_INVALID)
    {
        CExoLinkedListNode* pPosition = m_lDialogNoOrientList.m_pcExoLinkedListInternal->m_pHead;
        void* pObjectID = m_lDialogNoOrientList.m_pcExoLinkedListInternal->m_pHead;
        if (pObjectID != NULL)
        {
            pObjectID = ((CExoLinkedListNode*)pObjectID)->m_pData;
        }
        while (pPosition != NULL)
        {
            if (*(OBJECT_ID*)pObjectID == oidObject)
            {
                return FALSE;
            }
            pObjectID = m_lDialogNoOrientList.m_pcExoLinkedListInternal->GetNext(pPosition);
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x00684CA0 GOG 0x00684A40 Xbox 0x00059770
void CGuiInGame::SetLockHeadFollowInDialog(OBJECT_ID oidObject, BOOL bLock)
{
    if (bLock == TRUE)
    {
        CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
        CSWCObject* pObject = pClientApp->GetGameObject(oidObject);
        if (pObject == NULL || pObject->AsSWCObject() == NULL)
            return;

        CExoLinkedListNode* pPosition = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->m_pHead;
        void* pObjectID = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->m_pHead;
        if (pObjectID != NULL)
        {
            pObjectID = ((CExoLinkedListNode*)pObjectID)->m_pData;
        }
        while (pPosition != NULL)
        {
            if (*(OBJECT_ID*)pObjectID == oidObject)
                return;
            pObjectID = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->GetNext(pPosition);
        }
        OBJECT_ID* pLockedObjectID = new OBJECT_ID;
        if (pLockedObjectID != NULL)
        {
            *pLockedObjectID = oidObject;
            m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->AddHead(pLockedObjectID);
            if (pObject->AsSWCCreature() == NULL)
                return;
            pObject->AsSWCCreature()->LookAt(OBJECT_INVALID, 0.0f);
        }
    }
    else
    {
        CExoLinkedListNode* pPosition = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->m_pHead;
        void* pObjectID = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->m_pHead;
        if (pObjectID != NULL)
        {
            pObjectID = ((CExoLinkedListNode*)pObjectID)->m_pData;
        }
        while (pPosition != NULL)
        {
            if (*(OBJECT_ID*)pObjectID == oidObject)
            {
                m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->Remove(pPosition);
                return;
            }
            pObjectID = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->GetNext(pPosition);
        }
    }
}
// PC 0x00684DB0 GOG 0x00684B50 Xbox 0x00059880
BOOL CGuiInGame::GetCanHeadFollowInDialog(OBJECT_ID oidObject)
{
    if (oidObject != OBJECT_INVALID)
    {
        CExoLinkedListNode* pPosition = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->m_pHead;
        void* pObjectID = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->m_pHead;
        if (pObjectID != NULL)
        {
            pObjectID = ((CExoLinkedListNode*)pObjectID)->m_pData;
        }
        while (pPosition != NULL)
        {
            if (*(OBJECT_ID*)pObjectID == oidObject)
            {
                return FALSE;
            }
            pObjectID = m_lDialogNoHeadFollowList.m_pcExoLinkedListInternal->GetNext(pPosition);
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x00684E10 GOG 0x00684BB0 Xbox 0x000598E0
BOOL CGuiInGame::TutorialReasonWillShowWindow(unsigned char nReason)
{
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bTutorialPopups)
    {
        if (GetTutorialWindowHasBeenShown(nReason))
        {
            return FALSE;
        }
        if (m_nGlobalDialogState == 0 &&
            m_pTutorialBox->TutorialReasonIsValid(nReason))
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00684E90 GOG 0x00684C30 Xbox 0x00059D90
BOOL CGuiInGame::IsOnDialogNonDependantList(const CExoString& sName)
{
    if (!sName.CompareNoCase(""))
    {
        CExoString* pName = (CExoString*)m_lDialogNonDependantList.m_pcExoLinkedListInternal->GetHead();
        CExoLinkedListNode* pPosition = m_lDialogNonDependantList.m_pcExoLinkedListInternal->m_pHead;
        while (pPosition != NULL)
        {
            if (sName.CompareNoCase(pName->CStr()))
            {
                return TRUE;
            }
            pName = (CExoString*)m_lDialogNonDependantList.m_pcExoLinkedListInternal->GetNext(pPosition);
        }
    }
    return FALSE;
}
#ifndef _XBOX
// Dead code: not in the PC executable
int CGuiInGame::GetCurrentEquipScreenNPC()
{
    int nNPC = -1;

    if (m_pGuiManager != NULL && m_pGuiManager->PanelExists(m_apScreenPanels[0]) != 0)
    {
        nNPC = ((CSWGuiInGameEquip*)m_apScreenPanels[0])->m_nCharacter;
    }
    return nNPC;
}
#endif

// PC 0x00685B20 GOG 0x00685890 Xbox 0x00055160
void CGuiInGame::InitializeGlobal()
{
    if (m_pGuiManager == NULL)
    {
        m_pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
    }
    m_pMessageBox = new CSWGuiMessageBox(m_pGuiManager);
    m_pDatapad = new CSWGuiMessageBox(m_pGuiManager, 1);
    m_pSkillInfoBox = new CSWGuiSkillInfoBox(m_pGuiManager);
    m_pTutorialBox = new CSWGuiTutorialBox(m_pGuiManager);
    m_pControllerLossBox = new CSWGuiControllerLossBox(m_pGuiManager);
}
// PC 0x00685C90 GOG 0x00685A00 Xbox 0x0005A600
void CGuiInGame::AppendToDialogBuffer(const CExoString& sMessage,
                                      OBJECT_ID oidSpeaker)
{
    if (GUIINGAME_DEBUG)
    {
        ClearDialogNonDependantList();
    }
    if (sMessage != "")
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCObject* pObject = pApp->GetGameObject(oidSpeaker);
        if (pObject != NULL)
        {
            CExoString sName;
            sName = pObject->AsSWCObject()->GetName();
            AppendToDialogBuffer(sMessage, sName);
        }
    }
}
// PC 0x00685D50 GOG 0x00685AC0 Xbox 0x000553C0
BOOL CGuiInGame::Initialize()
{
    if (!m_bItemCreateMenuAvailable)
    {
        if (m_pGuiManager == NULL)
        {
            m_pGuiManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
        }
        m_pItemCreateMenu = new CSWGuiCreateItemMenu(m_pGuiManager);
        m_pLoadModuleDebugMenu = new CSWGuiLoadModuleDebugMenu(m_pGuiManager);
        m_pPowersFeatsSkillsDebugMenu = new CSWGuiPowersFeatsSkillsDebugMenu(m_pGuiManager);

        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        pClient->SetLoadBarProgress((int)(pClient->GetLoadStep(1) +
            (pClient->GetLoadStep(0) + pClient->GetLoadStep(3) * 0.2f)), TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);

        m_pSubItemCreateMenu = new CSWGuiCreateItemSubMenu(m_pGuiManager);
        m_pExamineBox = new CSWGuiExamine(m_pGuiManager);
        m_pBarkBubble = new CSWGuiBarkBubble(m_pGuiManager);
        m_pContainer = new CSWGuiContainer(m_pGuiManager);
        m_pCameraDialog = new CSWGuiDialogCinematic(m_pGuiManager);
        if (g_bCreateAllGUIs)
        {
            m_pComputerDialog = new CSWGuiDialogComputer(m_pGuiManager);
        }
        m_pComputerScreen = new CSWGuiDialogComputerCamera(m_pGuiManager);
        m_pDialogTop = new CSWGuiDialogLetterbox(m_pGuiManager);
        if (m_pMessageBox == NULL)
            m_pMessageBox = new CSWGuiMessageBox(m_pGuiManager);
        if (m_pDatapad == NULL)
            m_pDatapad = new CSWGuiMessageBox(m_pGuiManager, 1);
        if (m_pSkillInfoBox == NULL)
            m_pSkillInfoBox = new CSWGuiSkillInfoBox(m_pGuiManager);
        if (m_pTutorialBox == NULL)
            m_pTutorialBox = new CSWGuiTutorialBox(m_pGuiManager);
        if (m_pControllerLossBox == NULL)
            m_pControllerLossBox = new CSWGuiControllerLossBox(m_pGuiManager);

        pClient = g_pAppManager->GetClientExoApp();
        pClient->SetLoadBarProgress((int)(pClient->GetLoadStep(1) +
            (pClient->GetLoadStep(0) + pClient->GetLoadStep(3) * 0.4f)), TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);

        m_pDialogLetterbox = new CSWGuiDialogLetterbox(m_pGuiManager);
        m_pDialogFade = new CSWGuiDialogLetterbox(m_pGuiManager);
        m_pGlobalFade = new CSWGuiFade(m_pGuiManager);
        m_pInGameMenu = new CSWGuiInGameMenu(m_pGuiManager);
        m_pPausePanel = new CSWGuiInGamePause(m_pGuiManager);
        m_pSoloModeQuery = new CSWGuiInGameSoloModeQuery(m_pGuiManager);
        m_pAreaTransition = new CSWGuiInGameAreaTransition(m_pGuiManager);
        if (m_bFadeUntilScript)
        {
            m_pGuiManager->AddPanel(m_pGlobalFade, SWGUI_PANEL_MODE_OVERLAY, TRUE);
            m_pGlobalFade->SetVisible(TRUE);
            m_pGlobalFade->SetFade(FALSE, 0.0f, 0.1f, Vector());
        }
        if (g_bCreateAllGUIs)
        {
            m_pMessagesPanel = new CSWGuiInGameMessages(m_pGuiManager);
            m_pStorePanel = new CSWGuiStore(m_pGuiManager);
            m_apScreenPanels[SCREEN_EQUIP] = new CSWGuiInGameEquip(m_pGuiManager);
            m_apScreenPanels[SCREEN_INVENTORY] = new CSWGuiInGameInventory(m_pGuiManager);
        }

        pClient = g_pAppManager->GetClientExoApp();
        pClient->SetLoadBarProgress((int)(pClient->GetLoadStep(0) +
            (pClient->GetLoadStep(1) + pClient->GetLoadStep(3) * 0.6f)), TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);

        if (g_bCreateAllGUIs)
        {
            m_apScreenPanels[SCREEN_CHARACTER] = new CSWGuiInGameCharacter(m_pGuiManager);
        }
        m_pStatusSummary = new CSWGuiStatusSummary(m_pGuiManager);
        if (m_pPendingStatusSummary != NULL)
        {
            m_pStatusSummary->m_cStatusSummary = *m_pPendingStatusSummary;
        }
        m_pMainInterface = new CSWGuiMainInterface(m_pGuiManager);

        pClient = g_pAppManager->GetClientExoApp();
        pClient->SetLoadBarProgress((int)(pClient->GetLoadStep(1) +
            (pClient->GetLoadStep(0) + pClient->GetLoadStep(3) * 0.8f)), TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);

        if (g_bCreateAllGUIs)
        {
            m_apScreenPanels[SCREEN_MAP] = new CSWGuiInGameMap(m_pGuiManager);
            m_apScreenPanels[SCREEN_ABILITIES] = new CSWGuiInGameAbilities(m_pGuiManager);
            m_apScreenPanels[SCREEN_JOURNAL] = new CSWGuiInGameJournal(m_pGuiManager);
            m_apScreenPanels[SCREEN_OPTIONS] = new CSWGuiInGameOptions(m_pGuiManager);
            m_apScreenPanels[IN_GAME_SCREEN_PARTY_SELECTION] = new CSWGuiPartySelection(m_pGuiManager);
            m_pGalaxyMap = new CSWGuiInGameGalaxyMap(m_pGuiManager);
        }

        g_pAppManager->GetClientExoApp()->SetLoadBarProgress((int)(
            (float)g_pAppManager->GetClientExoApp()->GetLoadStep(3) +
            (float)g_pAppManager->GetClientExoApp()->GetLoadStep(1) +
            (float)g_pAppManager->GetClientExoApp()->GetLoadStep(0)), TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
        m_pDialog = m_pCameraDialog;
        m_bItemCreateMenuAvailable = TRUE;
    }
    return m_bItemCreateMenuAvailable;
}
// PC 0x00686840 GOG 0x006865B0 Xbox 0x0005A820
BOOL CGuiInGame::InitializeDialogAnimationData(unsigned long nAnimations)
{
    BOOL bResult = FALSE;

    if (GUIINGAME_DEBUG)
    {
        ClearDialogNonDependantList();
    }

    StoreLastDialogAnimationData();
    ClearDialogAnimationData();
    if (nAnimations != 0)
    {
        m_nDialogAnimations = nAnimations;
        m_pDialogAnimations = new OBJECT_ID[nAnimations];
        m_pDialogAnimationFlags = new unsigned short[m_nDialogAnimations];
        if (m_pDialogAnimations != NULL && m_pDialogAnimationFlags != NULL)
        {
            bResult = TRUE;
        }
        else
        {
            delete m_pDialogAnimations;
            delete m_pDialogAnimationFlags;
            bResult = FALSE;
        }
    }
    return bResult;
}
// PC 0x00686900 GOG 0x00686670 Xbox 0x0005A8E0
void CGuiInGame::UpdateShotCamera(unsigned long nShot, int nCamera,
                                 float fPitch, float fHeight,
                                 unsigned long nWaitFlags, int nVideoEffect)
{
    if (GUIINGAME_DEBUG)
    {
        ClearDialogNonDependantList();
    }
    OBJECT_ID oidPrevious = m_oidPreviousDialogObject1;
    CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidPrevious);
    if (pObject != NULL && pObject->AsSWCCreature() != NULL)
        pObject->AsSWCCreature()->LookAt(OBJECT_INVALID, 0.0f);
    oidPrevious = m_oidPreviousDialogObject2;
    pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidPrevious);
    if (pObject != NULL && pObject->AsSWCCreature() != NULL)
        pObject->AsSWCCreature()->LookAt(OBJECT_INVALID, 0.0f);

    if (nShot == DIALOG_SHOT_KEEP && m_oidPreviousDialogObject1 != OBJECT_INVALID)
    {
        m_oidDialogObject1 = m_oidPreviousDialogObject1;
        m_oidDialogObject2 = m_oidPreviousDialogObject2;
    }

    BOOL bAnimatedCut = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bAnimatedCut;
    if (bAnimatedCut == 0 && m_pDialog != m_pComputerDialog)
    {
        OBJECT_ID oidFirst = m_oidDialogObject1;
#ifdef _XBOX
        CSWCObject* pXboxFirst = g_pAppManager->GetClientExoApp()->GetGameObject(oidFirst);
        EXOXBOXASSERT(pXboxFirst);
        CSWCObject* pFirst = pXboxFirst->AsSWCObject();
#else
        CSWCObject* pFirst = g_pAppManager->GetClientExoApp()->GetGameObject(oidFirst)->AsSWCObject();
#endif
        OBJECT_ID oidSecond = m_oidDialogObject2;
#ifdef _XBOX
        CSWCObject* pXboxSecond = g_pAppManager->GetClientExoApp()->GetGameObject(oidSecond);
        EXOXBOXASSERT(pXboxSecond);
        CSWCObject* pSecond = pXboxSecond->AsSWCObject();
#else
        CSWCObject* pSecond = g_pAppManager->GetClientExoApp()->GetGameObject(oidSecond)->AsSWCObject();
#endif
        if (pFirst != NULL && pSecond != NULL)
        {
            Vector vDirection = normalize(pFirst->m_vPosition - pSecond->m_vPosition);
            Vector vOrientation = pSecond->m_vOrientation;
            if (GetCanOrientInDialog(pSecond->GetId()) &&
                pSecond->AsSWCCreature() != NULL &&
                pSecond->AsSWCCreature()->m_fWalkSpeed > 0.0f)
            {
                BOOL bHeadFollow = TRUE;
                if (GetCanHeadFollowInDialog(pSecond->GetId()))
                {
                    Vector vTarget = normalize(pFirst->m_vPosition - pSecond->m_vPosition);
                    Vector vFacing = normalize(pSecond->m_vOrientation);
                    float fDot = max(-1.0f, min(1.0f, vTarget * vFacing));
                    float fAngle = (float)acos(fDot) * RAD_TO_DEG;
                    float fHeadTurn = pSecond->AsSWCCreature()->GetHeadTurnHorizontal();
                    if (!_finite(fAngle))
                        fAngle = 0.0f;
                    if (fAngle > fHeadTurn)
                    {
                        fAngle -= (fHeadTurn + 1.0f);
                        Vector vCross = cross(vFacing, Vector(0.0f, 0.0f, 1.0f));
                        fDot = vCross * vTarget;
                        if (fDot > 0.0f)
                            fAngle *= -1.0f;
                        Quaternion qRotation(Vector(0.0f, 0.0f, 1.0f),
                            fAngle * DEG_TO_RAD);
                        vOrientation = qRotation * vFacing;
                    }
                }
                else
                    bHeadFollow = FALSE;

                pSecond->AsSWCCreature()->SetLockOrientationToObject(OBJECT_INVALID, FALSE);
                OBJECT_ID oidServer = g_pAppManager->GetServerExoApp()->
                    ClientToServerObjectId(pSecond->GetId());
                CGameObject* pServerObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidServer);
                if (pServerObject != NULL && pServerObject->AsSWSCreature() != NULL)
                    pServerObject->AsSWSCreature()->SetLockOrientationToObject(OBJECT_INVALID, FALSE);
                if (bHeadFollow && pSecond->AsSWCCreature()->LookAt(pFirst->GetId(), 10.0f))
                {
                    if (pServerObject != NULL && pServerObject->AsSWSCreature() != NULL)
                        pServerObject->AsSWSCreature()->SetOrientation(vOrientation);
                    pSecond->AsSWCCreature()->SetDesiredStationaryOrientation(vOrientation);
                    pSecond->AsSWCCreature()->SetOrientation(vOrientation);
                }
                else
                {
                    if (pServerObject != NULL && pServerObject->AsSWSCreature() != NULL)
                        pServerObject->AsSWSCreature()->SetOrientation(vDirection);
                    pSecond->AsSWCCreature()->SetDesiredStationaryOrientation(vDirection);
                    pSecond->AsSWCCreature()->SetOrientation(vDirection);
                }
            }

            vOrientation = pFirst->m_vOrientation;
            if (GetCanOrientInDialog(pFirst->GetId()) &&
                pFirst->AsSWCCreature() != NULL &&
                pFirst->AsSWCCreature()->m_fWalkSpeed > 0.0f)
            {
                BOOL bHeadFollow = TRUE;
                if (GetCanHeadFollowInDialog(pFirst->GetId()))
                {
                    Vector vTarget = normalize(pSecond->m_vPosition - pFirst->m_vPosition);
                    Vector vFacing = normalize(pFirst->m_vOrientation);
                    float fDot = max(-1.0f, min(1.0f, vTarget * vFacing));
                    float fAngle = (float)acos(fDot) * RAD_TO_DEG;
                    float fHeadTurn = pFirst->AsSWCCreature()->GetHeadTurnHorizontal();
                    if (!_finite(fAngle))
                        fAngle = 0.0f;
                    if (fAngle > fHeadTurn)
                    {
                        fAngle -= (fHeadTurn + 1.0f);
                        Vector vCross = cross(vFacing, Vector(0.0f, 0.0f, 1.0f));
                        fDot = vCross * vTarget;
                        if (fDot > 0.0f)
                            fAngle *= -1.0f;
                        Quaternion qRotation(Vector(0.0f, 0.0f, 1.0f),
                            fAngle * DEG_TO_RAD);
                        vOrientation = qRotation * vFacing;
                    }
                }
                else
                    bHeadFollow = FALSE;

                pFirst->AsSWCCreature()->SetLockOrientationToObject(OBJECT_INVALID, FALSE);
                OBJECT_ID oidServer = g_pAppManager->GetServerExoApp()->
                    ClientToServerObjectId(pFirst->GetId());
                CGameObject* pServerObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidServer);
                if (pServerObject != NULL && pServerObject->AsSWSCreature() != NULL)
                    pServerObject->AsSWSCreature()->SetLockOrientationToObject(OBJECT_INVALID, FALSE);
                if (bHeadFollow && pFirst->AsSWCCreature()->LookAt(pSecond->GetId(), 10.0f))
                {
                    if (pServerObject != NULL && pServerObject->AsSWSCreature() != NULL)
                        pServerObject->AsSWSCreature()->SetOrientation(vOrientation);
                    pFirst->AsSWCCreature()->SetDesiredStationaryOrientation(vOrientation);
                    pFirst->AsSWCCreature()->SetOrientation(vOrientation);
                }
                else
                {
                    if (pServerObject != NULL && pServerObject->AsSWSCreature() != NULL)
                        pServerObject->AsSWSCreature()->SetOrientation(-vDirection);
                    pFirst->AsSWCCreature()->SetDesiredStationaryOrientation(-vDirection);
                    pFirst->AsSWCCreature()->SetOrientation(-vDirection);
                }
            }
        }
    }

    if (nShot != DIALOG_SHOT_KEEP)
    {
        CSWBehaviorCameraDialog* pCamera = reinterpret_cast<CSWBehaviorCameraDialog*>(
            g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->
                GetBehavior(AUR_BEHAVIOR_CAMERA_DIALOG));
        if (nShot != DIALOG_SHOT_COMPUTER)
        {
            if (pCamera != NULL)
            {
                float fPullBackRange = 0.0f;
                if (nShot == DIALOG_SHOT_CLOSEUP)
                {
                    unsigned short nAnimation = 10038;
                    for (int nIndex = 0; nIndex < m_nDialogAnimations; nIndex++)
                    {
                        OBJECT_ID oidAnimation = m_pDialogAnimations[nIndex];
                        unsigned short nDialogAnimation = m_pDialogAnimationFlags[nIndex];
                        OBJECT_ID oidDialogObject = m_oidDialogObject1;
                        if (oidAnimation == oidDialogObject)
                        {
                            nAnimation = nDialogAnimation;
                            break;
                        }
                    }
                    CGuiInGame* pInGameGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
                    if (pInGameGui->IsFireForgetDialogAnimation(nAnimation) ||
                        pInGameGui->IsLoopingDialogAnimation(nAnimation))
                    {
                        if (!g_pRules->Get2DArrays()->GetDialogAnimations()->GetFLOATEntry(
                                nAnimation - SERVER_ANIMATION_FIRST,
                                "CU_PB_Range", &fPullBackRange))
                            fPullBackRange = 0.0f;
                        if (fPullBackRange < 0.001 && fPullBackRange > -0.001)
                            fPullBackRange = 0.0f;
                        OBJECT_ID oidCreature = m_oidDialogObject1;
                        CSWCCreature* pCreature =
                            g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidCreature);
                        if (pCreature != NULL && pCreature->GetAppearance()->m_nAppearance == CCAppearanceInfo::APPEARANCE_GRAN_01)
                            fPullBackRange += DIALOG_CAMERA_GRAN_PULLBACK_OFFSET;
                        if (fPullBackRange == 0.0f)
                            m_fDialogCameraPullBackRange = 0.0f;
                    }
                    if (m_fDialogCameraPullBackRange > 0.0f)
                        fPullBackRange = m_fDialogCameraPullBackRange;
                    else
                        m_fDialogCameraPullBackRange = fPullBackRange;
                }
                else
                    m_fDialogCameraPullBackRange = 0.0f;
                pCamera->SetShot(m_oidDialogObject1, m_oidDialogObject2,
                    nShot, fPitch, fHeight, fPullBackRange);
                if (nVideoEffect != CAMERA_VIDEO_EFFECT_DEFAULT &&
                    nVideoEffect != CAMERA_VIDEO_EFFECT_UNCHANGED)
                    g_pAppManager->GetClientExoApp()->EnableVideoEffect(nVideoEffect);
                else if (!m_bVideoEffectEnabled)
                    g_pAppManager->GetClientExoApp()->DisableVideoEffect();
            }
        }
        else if (pCamera != NULL)
        {
            BOOL bFound = FALSE;
            int nIndex;
            for (nIndex = 0; nIndex < m_nPlaceableCameras; nIndex++)
            {
                if (m_aPlaceableCameras[nIndex].m_nCameraID == nCamera)
                {
                    bFound = TRUE;
                    break;
                }
            }
            Vector vPosition;
            Quaternion qOrientation;
            float fFieldOfView = GUI_COMPUTER_CAMERA_DEFAULT_FOV;
            float fMicRange = 0.0f;
            if (bFound)
            {
                vPosition = m_aPlaceableCameras[nIndex].m_vPosition;
                vPosition.m_fZ += m_aPlaceableCameras[nIndex].m_fHeight;
                qOrientation = m_aPlaceableCameras[nIndex].m_qOrientation;
                qOrientation = YawPitchRoll(Yaw(qOrientation),
                    Pitch(qOrientation) + m_aPlaceableCameras[nIndex].m_fPitch,
                    Roll(m_aPlaceableCameras[nIndex].m_qOrientation));
                fFieldOfView = m_aPlaceableCameras[nIndex].m_fFieldOfView;
                fMicRange = m_aPlaceableCameras[nIndex].m_fMicRange;
            }
            pCamera->SetShot(CSWBehaviorCameraDialog::FIXED_CAMERA_SHOT,
                vPosition, qOrientation, fFieldOfView);
            m_bComputerCameraShot = TRUE;
            m_vComputerCameraShot = vPosition;
            m_fComputerCameraMicRange = fMicRange;
            if (nVideoEffect != CAMERA_VIDEO_EFFECT_DEFAULT &&
                nVideoEffect != CAMERA_VIDEO_EFFECT_UNCHANGED)
                g_pAppManager->GetClientExoApp()->EnableVideoEffect(nVideoEffect);
            else if (!m_bVideoEffectEnabled)
                g_pAppManager->GetClientExoApp()->DisableVideoEffect();
        }
    }
    m_nComputerCameraWaitFlags = nWaitFlags;
    m_bDialogSoundQueried = FALSE;
}
// PC 0x006878E0 GOG 0x00687650 Xbox 0x0005D270
BOOL CGuiInGame::CloseDialog()
{
    if (m_bItemCreateMenuAvailable)
    {
#ifdef _XBOX
        ClearDialogReplyText();
#endif
        g_pAppManager->GetClientExoApp()->DisableVideoEffect();
        ClearDialogNonDependantList();
        m_bUsePartyCharacterForDialog = FALSE;
        if (m_oidPostDialogCharacterSwitch != OBJECT_INVALID)
        {
            if (m_pGuiManager->PanelExists(m_apScreenPanels[IN_GAME_SCREEN_PARTY_SELECTION]) == 0)
            {
                for (int nCharacter = 0;
                     nCharacter < g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters;
                     nCharacter++)
                {
                    CSWCCreature* pCharacter =
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
                    if (pCharacter != NULL)
                    {
                        OBJECT_ID oidCharacter = pCharacter->GetId();
                        if (g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidCharacter)
                            == m_oidPostDialogCharacterSwitch)
                            break;
                    }
                    g_pAppManager->GetClientExoApp()->ChangeCharacter(CSWParty::LEADER_NEXT, FALSE);
                }
            }
            m_oidPostDialogCharacterSwitch = OBJECT_INVALID;
        }

        OBJECT_ID oidObject = m_oidDialogObject1;
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject != NULL && pObject->AsSWCCreature() != NULL)
            pObject->AsSWCCreature()->LookAt(OBJECT_INVALID, 0.0f);
        oidObject = m_oidDialogObject2;
        pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject != NULL && pObject->AsSWCCreature() != NULL)
            pObject->AsSWCCreature()->LookAt(OBJECT_INVALID, 0.0f);

        m_oidPreviousDialogObject1 = m_oidDialogObject1;
        m_oidDialogObject1 = OBJECT_INVALID;
        m_oidPreviousDialogObject2 = m_oidDialogObject2;
        m_oidDialogObject2 = OBJECT_INVALID;
        ResetDialogAnimations();
        ResetTalkAnimations();
        m_bDialogEntryShown = FALSE;
        SetGlobalDialogState(0);
        if (m_pDialog == m_pComputerDialog)
        {
            if (!g_bCreateAllGUIs)
            {
                CSWGuiDialog* pDialog = m_pDialog;
                pDialog->m_bDeferredRemoval = 1;
                pDialog->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
                m_pComputerDialog = NULL;
            }
            else
            {
                m_pDialog->SetToBeRemoved(TRUE);
                m_pComputerDialog = NULL;
            }
        }
        else
            m_pGuiManager->RemovePanel(m_pDialog);
        m_pGuiManager->RemovePanel(m_pComputerScreen);
        m_bDialogScrollFinished = FALSE;
        if (m_pDialog == m_pCameraDialog)
        {
            if (!bDisableLetterbox)
            {
                m_pGuiManager->RemovePanel(m_pDialogTop);
                m_pGuiManager->RemovePanel(m_pDialogLetterbox);
                m_pGuiManager->RemovePanel(m_pDialogFade);
            }
            CSWGuiDialogLetterbox* pLetterbox = m_pDialogTop;
            pLetterbox->m_bDone = FALSE;
            pLetterbox->ResetFade();
            pLetterbox = m_pDialogLetterbox;
            pLetterbox->m_bDone = FALSE;
            pLetterbox->ResetFade();
            pLetterbox = m_pDialogFade;
            pLetterbox->m_bDone = FALSE;
            pLetterbox->ResetFade();
        }
        m_pDialog->EndDialog();
        m_pDialog = m_pCameraDialog;
        EndDialogCamera();
        UnloadStuntModelsForDialog();
        ClearRepliesData();
        ClearDialogAnimationData();
        ClearLastDialogAnimationData();
        m_nDialogSpanningTextRemaining = 0;
        m_nDialogSpanningTextCount = 0;
        if (g_pAppManager->GetClientExoApp()->GetInputClass() == INPUT_CLASS_DIALOG)
        {
            if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_MINIGAME, TRUE);
            else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
        }
        g_pAppManager->GetClientExoApp()->ResetDriveAcceleration();
#ifdef _XBOX
        g_pExoInput->CoolDownEvent(GUIEVENT_ACTIVATE, 1000);
#endif
        if (m_bPendingDialogBark)
        {
            CResRef cSound;
            if (m_bItemCreateMenuAvailable)
            {
                m_pBarkBubble->SetBark(OBJECT_INVALID, m_sPendingDialogBark, cSound, FALSE);
                m_pGuiManager->AddPanel(m_pBarkBubble, SWGUI_PANEL_MODE_OVERLAY, TRUE);
            }
            m_bPendingDialogBark = FALSE;
            m_sPendingDialogBark = "";
        }
#ifndef _XBOX
        g_pAppManager->GetClientExoApp()->SetLastClickedOnTarget(OBJECT_INVALID);
#endif
        return m_bDialogEntryShown;
    }
    return FALSE;
}
// PC 0x00684F00 GOG 0x00684CA0 Xbox 0x00059E00
void CGuiInGame::ClearDialogNonDependantList()
{
    while (m_lDialogNonDependantList.GetHeadPos() != NULL)
    {
        CExoString* pName =
            m_lDialogNonDependantList.RemoveHead();
        if (pName != NULL)
        {
            delete pName;
        }
    }
}
// PC 0x00687CB0 GOG 0x00687A20 Xbox 0x0005B900
void CGuiInGame::SetDialogAnimations()
{
    int i;

    if (GUIINGAME_DEBUG)
    {
        CloseDialog();
    }

    for (i = 0; i < 3; i++)
    {
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(m_aDialogParticipants[i]);
        if (pObject != NULL && pObject->AsSWCCreature() != NULL)
        {
            CSWCCreature* pCreature = pObject->AsSWCCreature();
            pCreature->m_pAnimBase->SetInCutscene(FALSE);
            m_aDialogParticipants[i] = OBJECT_INVALID;
        }
    }

    BOOL bPreviousSpeaker = FALSE;
    BOOL bPreviousListener = FALSE;
    for (i = 0; i < m_nLastDialogAnimations; i++)
    {
        OBJECT_ID oidObject = m_pLastDialogAnimations[i];
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject == NULL)
            continue;
        BOOL bFound = FALSE;
        for (int j = 0; j < m_nDialogAnimations; j++)
        {
            if (oidObject == m_pDialogAnimations[j])
            {
                bFound = TRUE;
                break;
            }
        }
        if (oidObject == m_oidPreviousDialogObject2)
            bPreviousListener = TRUE;
        if (oidObject == m_oidPreviousDialogObject1)
            bPreviousSpeaker = TRUE;
        if (!bFound)
        {
            if (pObject->AsSWCCreature() != NULL)
            {
                CSWCCreature* pCreature = pObject->AsSWCCreature();
                OBJECT_ID oidCreature = pCreature->GetId();
                if (CanPlayDialogAnimations(oidCreature) && pCreature != NULL)
                {
                    pCreature->m_bPlayedOutOfPlace = FALSE;
                    if (pCreature->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                        pCreature->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                    pCreature->m_pAnimBase->SetInCutscene(FALSE);
                }
            }
            if (pObject->AsSWCPlaceable() != NULL)
            {
                CSWCPlaceable* pPlaceable = pObject->AsSWCPlaceable();
                CSWSPlaceable* pServerPlaceable = pPlaceable->GetServerPlaceable();
                if (pPlaceable != NULL)
                {
                    pPlaceable->m_bPlayedOutOfPlace = FALSE;
                    pPlaceable->SetAnimation(pServerPlaceable->GetAnimation(), 0, 0);
                    pPlaceable->m_pAnimBase->SetInCutscene(FALSE);
                }
#ifdef _XBOX
                else
                {
                    EXOXBOXASSERT(0);
                }
#endif
            }
        }
    }

    if (!bPreviousListener)
    {
        OBJECT_ID oidObject = m_oidPreviousDialogObject2;
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject != NULL && pObject->AsSWCObject() != NULL)
        {
            if (pObject->AsSWCCreature() != NULL)
            {
                if (CanPlayDialogAnimations(pObject->AsSWCCreature()->GetId()))
                {
                    if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                        pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                    CSWCObject* pCutsceneObject = pObject->AsSWCObject();
                    pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
                }
            }
            else
            {
                if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE &&
                    pObject->AsSWCDoor() == NULL)
                    pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                CSWCObject* pCutsceneObject = pObject->AsSWCObject();
                pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
            }
        }
    }
    if (!bPreviousSpeaker)
    {
        OBJECT_ID oidObject = m_oidPreviousDialogObject1;
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject != NULL && pObject->AsSWCObject() != NULL)
        {
            if (pObject->AsSWCCreature() != NULL)
            {
                if (CanPlayDialogAnimations(pObject->AsSWCCreature()->GetId()))
                {
                    if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                        pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                    CSWCObject* pCutsceneObject = pObject->AsSWCObject();
                    pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
                }
            }
            else
            {
                if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE &&
                    pObject->AsSWCDoor() == NULL)
                    pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                CSWCObject* pCutsceneObject = pObject->AsSWCObject();
                pCutsceneObject->m_pAnimBase->SetInCutscene(FALSE);
            }
        }
    }

    BOOL bListener = FALSE;
    BOOL bSpeaker = FALSE;
    for (i = 0; i < m_nDialogAnimations; i++)
    {
        OBJECT_ID oidObject = m_pDialogAnimations[i];
        unsigned short nAnimation = m_pDialogAnimationFlags[i];
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject == NULL)
            continue;
        BOOL bFound = FALSE;
        unsigned short nPreviousAnimation;
        for (int j = 0; j < m_nLastDialogAnimations; j++)
        {
            if (oidObject == m_pLastDialogAnimations[j])
            {
                bFound = TRUE;
                nPreviousAnimation = m_pLastDialogAnimationFlags[j];
                break;
            }
        }
        if (oidObject == m_oidDialogObject2)
            bListener = TRUE;
        if (oidObject == m_oidDialogObject1)
            bSpeaker = TRUE;
        if (!bFound || nAnimation != nPreviousAnimation)
        {
            if (pObject->AsSWCCreature() != NULL)
            {
                CSWCCreature* pCreature = pObject->AsSWCCreature();
                if (pCreature != NULL)
                {
                    if (CanPlayDialogAnimations(pCreature->GetId()))
                    {
                        if (IsLoopingDialogAnimation(nAnimation))
                        {
                            pCreature->m_bPlayedOutOfPlace = FALSE;
                            pCreature->m_pAnimBase->SetInCutscene(TRUE);
                            pCreature->LookAt(OBJECT_INVALID, 0.0f);
                            if (pCreature->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                            {
                                if (IsOverlayDialogAnimation(nAnimation))
                                    pCreature->AbortFireForgetAnimation(FALSE);
                                pCreature->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                            }
                            pCreature->SetAnimation(nAnimation, 0, 0);
                        }
                        if (IsFireForgetDialogAnimation(nAnimation))
                        {
                            pCreature->m_bPlayedOutOfPlace = FALSE;
                            pCreature->m_pAnimBase->SetInCutscene(TRUE);
                            pCreature->LookAt(OBJECT_INVALID, 0.0f);
                            if (pCreature->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                                pCreature->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
                            if (nAnimation >= CUTSCENE_ANIMATION_FIRST && nAnimation <= CUTSCENE_ANIMATION_W_LAST)
                            {
                                pCreature->AbortFireForgetAnimation(FALSE);
                                pCreature->RemoveAllFireForgetAnimations();
                                pCreature->AddFireForgetAnimation(nAnimation, NULL);
                                pCreature->AnimateFireAndForget();
                            }
                            else
                                pCreature->AddFireForgetAnimation(nAnimation, NULL);
                        }
                    }
                }
#ifdef _XBOX
                else
                {
                    EXOXBOXASSERT(0);
                }
#endif
            }
            if (pObject->AsSWCPlaceable() != NULL)
            {
                CSWCPlaceable* pPlaceable = pObject->AsSWCPlaceable();
                if (pPlaceable != NULL)
                {
                    if (IsLoopingDialogAnimation(nAnimation))
                    {
                        pPlaceable->m_bPlayedOutOfPlace = FALSE;
                        pPlaceable->m_pAnimBase->SetInCutscene(TRUE);
                        if (pPlaceable->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                            pPlaceable->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 0);
                        pPlaceable->SetAnimation(nAnimation, 0, 0);
                    }
                    if (IsFireForgetDialogAnimation(nAnimation))
                    {
                        pPlaceable->m_bPlayedOutOfPlace = FALSE;
                        pPlaceable->m_pAnimBase->SetInCutscene(TRUE);
                        if (pPlaceable->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
                            pPlaceable->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 0);
                        if (nAnimation >= CUTSCENE_ANIMATION_FIRST && nAnimation <= CUTSCENE_ANIMATION_W_LAST)
                        {
                            pPlaceable->AbortFireForgetAnimation(FALSE);
                            pPlaceable->RemoveAllFireForgetAnimations();
                            pPlaceable->AddFireForgetAnimation(nAnimation, NULL);
                        }
                        else
                            pPlaceable->AddFireForgetAnimation(nAnimation, NULL);
                    }
                }
#ifdef _XBOX
                else
                {
                    EXOXBOXASSERT(0);
                }
#endif
            }
        }
    }

    if (!bListener)
    {
        OBJECT_ID oidObject = m_oidDialogObject2;
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject != NULL && pObject->AsSWCObject() != NULL && pObject->AsSWCCreature() != NULL &&
            CanPlayDialogAnimations(pObject->AsSWCCreature()->GetId()))
        {
            CSWCObject* pCutsceneObject = pObject->AsSWCObject();
            pCutsceneObject->m_pAnimBase->SetInCutscene(TRUE);
            if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
            {
                pObject->AsSWCObject()->AbortFireForgetAnimation(FALSE);
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
            }
            if (!pObject->AsSWCCreature()->IsInjured())
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_DIALOG_LISTEN, 0, 0);
            else
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_DIALOG_LISTEN_INJURED, 0, 0);
        }
    }
    if (!bSpeaker)
    {
        OBJECT_ID oidObject = m_oidDialogObject1;
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject != NULL && pObject->AsSWCObject() != NULL && pObject->AsSWCCreature() != NULL &&
            CanPlayDialogAnimations(pObject->AsSWCCreature()->GetId()))
        {
            CSWCObject* pCutsceneObject = pObject->AsSWCObject();
            pCutsceneObject->m_pAnimBase->SetInCutscene(TRUE);
            if (pObject->AsSWCObject()->GetCurrentAnimation() != CREATURE_ANIMATION_LOOPING_PAUSE)
            {
                pObject->AsSWCObject()->AbortFireForgetAnimation(FALSE);
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 1);
            }
            if (!pObject->AsSWCCreature()->IsInjured())
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_DIALOG_SPEAK, 0, 0);
            else
                pObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_DIALOG_SPEAK_INJURED, 0, 0);
        }
    }
    for (i = 0; i < 3; i++)
    {
        CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(i);
        if (pCharacter != NULL)
        {
            pCharacter->m_pAnimBase->SetInCutscene(TRUE);
            m_aDialogParticipants[i] = pCharacter->GetId();
        }
        else
            m_aDialogParticipants[i] = OBJECT_INVALID;
    }
}
// PC 0x006884E0 GOG 0x00688250 Xbox 0x0005C560
BOOL CGuiInGame::HandleDialogEntry(
    unsigned long nPlayerId, OBJECT_ID oidTarget,
    OBJECT_ID oidSpeaker, OBJECT_ID oidListener,
    OBJECT_ID oidCamera, unsigned char nGender,
    const CExoString& sText, unsigned long nAnimations,
    OBJECT_ID* pAnimationObjects, unsigned short* pAnimations,
    unsigned long nCameraAngle, int nCameraId, float fCameraHeight,
    float fTargetHeight, unsigned long nWaitFlags,
    unsigned short nCameraAnimation, float fFieldOfView, int nVideoEffect,
    unsigned char nFadeType, const Vector& vFadeColor,
    float fFadeDelay, float fFadeLength, BOOL bSoundActive)
{
    CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pGui->GetHoldWorldFadeInForDialog())
    {
        pGui->m_bHoldWorldFadeInForDialog = FALSE;
        pGui->StartGlobalFade(TRUE, 0.0f, 1.0f, Vector());
    }

    InitializeDialogAnimationData(nAnimations);
    for (unsigned long i = 0; i < nAnimations; i++)
        SetDialogAnimationData(i, pAnimationObjects[i], pAnimations[i]);

    CExoString sMessage(sText);
    OBJECT_ID oidPlayer =
        g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
    OBJECT_ID oidPC = pPlayer->m_oidPCObject;
    OBJECT_ID oidClient =
        g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidPC);
    CSWCObject* pObject =
        g_pAppManager->GetClientExoApp()->GetGameObject(oidClient);
    g_pSWTlkTable->ParseStr(sMessage, pObject, nGender, 0);
    sMessage = DialogNodeSpanningTextParse(sMessage);
    AppendToDialogBuffer(sMessage, oidSpeaker);
    CleanUpReplyNode();

    if (!g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bSubtitles)
    {
        if (g_bDisableSound)
            m_nDialogScrollWait = 1;
        else if (!m_bAnimatedCut)
        {
            if (m_pDialog != NULL && m_pDialog == m_pCameraDialog)
                m_nDialogScrollWait = bSoundActive;
            else
                m_nDialogScrollWait = 1;
        }
    }
    ShowDialogEntry(sMessage, oidTarget, oidSpeaker);
    UnlockDialogParticipantOrientations();

    if (GetDialogCamera() == OBJECT_INVALID)
    {
        m_oidDialogCamera = oidCamera;
        if (oidListener == OBJECT_INVALID)
        {
            m_oidPreviousDialogObject2 = m_oidDialogObject2;
            m_oidDialogObject2 = oidCamera;
        }
        else
        {
            m_oidPreviousDialogObject2 = m_oidDialogObject2;
            m_oidDialogObject2 = oidListener;
        }
    }
    else if (oidListener == OBJECT_INVALID)
    {
        if (oidSpeaker == m_oidDialogObject1)
        {
            m_oidPreviousDialogObject2 = m_oidDialogObject2;
            m_oidDialogObject2 = oidCamera;
        }
        else
        {
            m_oidPreviousDialogObject2 = m_oidDialogObject2;
            m_oidDialogObject2 = m_oidDialogObject1;
        }
    }
    else
    {
        m_oidPreviousDialogObject2 = m_oidDialogObject2;
        m_oidDialogObject2 = oidListener;
    }
    m_oidPreviousDialogObject1 = m_oidDialogObject1;
    m_oidDialogObject1 = oidSpeaker;
    SetDialogAnimations();

    if (nFadeType != DIALOG_FADE_NONE)
    {
        BOOL bFadeIn = TRUE;
        if (nFadeType == DIALOG_FADE_OUT_ALTERNATE || nFadeType == DIALOG_FADE_OUT)
            bFadeIn = FALSE;
        if (m_pDialogFade != NULL)
            m_pDialogFade->SetFade(bFadeIn, fFadeDelay, fFadeLength, vFadeColor);
    }
    if (m_pDialog != NULL && m_pDialog == m_pCameraDialog)
    {
        if (!SetAnimatedCamera(nCameraAnimation, fFieldOfView))
        {
            InitializeShotCamera();
            UpdateShotCamera(nCameraAngle, nCameraId, fCameraHeight,
                             fTargetHeight, nWaitFlags, nVideoEffect);
        }
    }
    else if (nCameraAngle == DIALOG_SHOT_COMPUTER)
    {
        InitializeShotCamera();
        SetComputerCameraShot(nCameraId, nWaitFlags, nVideoEffect);
        reinterpret_cast<CSWBehaviorCameraDialog*>(
            g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->
                GetBehavior(AUR_BEHAVIOR_CAMERA_DIALOG))->ApplyCameraShot();
    }
    return TRUE;
}
// PC 0x006888C0 GOG 0x00688630 Xbox 0x0005CBA0
void CGuiInGame::AddToDialogNonDependantList(const CExoString& sName)
{
    if (GUIINGAME_DEBUG)
    {
        CloseDialog();
    }
    if (!sName.CompareNoCase("") && !sName.IsEmpty() &&
        !IsOnDialogNonDependantList(sName))
    {
        CExoString* pName = new CExoString;
        *pName = sName;
        m_lDialogNonDependantList.AddHead(pName);
    }
}
// PC 0x00688960 GOG 0x006886D0 Xbox 0x000E65B0
BOOL CGuiInGame::UnpackQuickSaveGame(unsigned long nSaveGame,
                                  const CExoString& sSaveName)
{
    if (CopyQuickSaveGameToFutureGame(nSaveGame, sSaveName))
    {
        CExoString sCurrentPath = g_pExoBase->m_pcExoAliasList->ResolveFileName(
            "GAMEINPROGRESS:", 0xFFFF);
        CExoString sFuturePath = g_pExoBase->m_pcExoAliasList->ResolveFileName(
            "FUTUREGAME:", 0xFFFF);
        g_pExoResMan->NukeDirectory("GAMEINPROGRESS:", TRUE, TRUE);
        sFuturePath = sFuturePath.Left(sFuturePath.GetLength() - 1);
        sCurrentPath = sCurrentPath.Left(sCurrentPath.GetLength() - 1);
        rename(sFuturePath.CStr(), sCurrentPath.CStr());
        return TRUE;
    }
    else
    {
        CExoString sDirectory;
        CExoString sSavePath;
        if (nSaveGame != SAVEGAME_UNNUMBERED)
        {
            sDirectory.Format("%06d - %s", nSaveGame, sSaveName.CStr());
        }
        else
        {
            sDirectory = sSaveName;
        }
        sSavePath = "SAVES:";
        sSavePath = sSavePath + sDirectory;
        g_pAppManager->GetClientExoApp()->HideLoadScreen(FALSE, TRUE);
        CExoFile cFile(sSavePath + "\\" + "CORRUPT", 0, "wb+");
        cFile.Write("CORRUPT");
        cFile.Flush();
        return FALSE;
    }
}
// PC 0x00688CF0 GOG 0x00688A60 Xbox 0x0005D6A0
void CGuiInGame::HandleDialogSelection(int nReply, BOOL bSelected)
{
    m_bDialogReplySelected = FALSE;
    if (nReply != DIALOG_SELECTION_CLOSE)
    {
        int nReplyIndex;
        if (nReply >= 0)
            nReplyIndex = m_pDialog->GetReplyIndex(nReply);
        else
            nReplyIndex = DIALOG_REPLY_INDEX_NONE;
        BOOL bEscape = nReply == DIALOG_REPLY_ESCAPE;
        CSWCMessage cMessage;
        OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
        OBJECT_ID oidDialogOwner = m_pDialog->m_nOwner;
        OBJECT_ID oidOwner = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidDialogOwner);
        CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidOwner);
        m_pDialog->SetDialogMessage(m_asReplyText[nReply]);
        if (bSelected)
            InitializeDialogAnimationData(m_pnReplyAnimations[nReply]);
        for (int nAnimation = 0; nAnimation < m_pnReplyAnimations[nReply]; nAnimation++)
        {
            SetDialogAnimationData(nAnimation,
                m_ppnReplyAnimationIDs[nReply][nAnimation],
                m_ppnReplyAnimationFlags[nReply][nAnimation]);
        }

        unsigned char nFade = m_pnReplyFadeType[nReply];
        if (nFade != DIALOG_FADE_NONE)
        {
            BOOL bFadeIn = TRUE;
            if (nFade == DIALOG_FADE_OUT_ALTERNATE || nFade == DIALOG_FADE_OUT)
                bFadeIn = FALSE;
            const Vector& vColor = m_pvReplyFadeColor[nReply];
            float fLength = m_pfReplyFadeLength[nReply];
            float fDelay = m_pfReplyFadeDelay[nReply];
            if (m_pDialogFade != NULL)
                m_pDialogFade->SetFade(bFadeIn, fDelay, fLength, vColor);
        }

        if (bSelected)
        {
            UnlockDialogParticipantOrientations();
            OBJECT_ID oidListener = m_poidReplyListener[nReply];
            if (oidListener == OBJECT_INVALID)
            {
                m_oidPreviousDialogObject2 = m_oidDialogObject2;
                m_oidDialogObject2 = m_oidDialogObject1;
            }
            else
            {
                m_oidPreviousDialogObject2 = m_oidDialogObject2;
                m_oidDialogObject2 = oidListener;
            }
            OBJECT_ID oidSpeaker = m_oidDialogCamera;
            m_oidPreviousDialogObject1 = m_oidDialogObject1;
            m_oidDialogObject1 = oidSpeaker;
            SetDialogAnimations();
            if (m_pDialog != NULL && m_pDialog == m_pCameraDialog)
            {
                BOOL bAnimated = SetAnimatedCamera(m_pnReplyCameraAnimation[nReply], m_pfReplyFieldOfView[nReply]);
                if (!bAnimated)
                {
                    if (!m_bShotCameraInitialized)
                        InitializeShotCamera();
                    UpdateShotCamera(m_pnReplyCameraAngle[nReply], m_pnReplyCameraId[nReply],
                                     m_pfReplyCameraHeight[nReply], m_pfReplyTargetHeight[nReply],
                                     m_pnReplyWaitFlags[nReply], m_pnReplyVideoEffect[nReply]);
                }
            }
            else if (m_pnReplyCameraAngle[nReply] == DIALOG_SHOT_COMPUTER)
            {
                if (!m_bShotCameraInitialized)
                    InitializeShotCamera();
                SetComputerCameraShot(m_pnReplyCameraId[nReply], m_pnReplyWaitFlags[nReply],
                                      m_pnReplyVideoEffect[nReply]);
                CSWBehaviorCameraDialog* pBehavior = reinterpret_cast<CSWBehaviorCameraDialog*>(
                    g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->
                        GetBehavior(AUR_BEHAVIOR_CAMERA_DIALOG));
                pBehavior->ApplyCameraShot();
            }
        }
        if (bEscape)
            CloseDialog();
        if (pObject != NULL && pObject->AsSWSObject() != NULL)
        {
            unsigned long nReplyContext = m_pDialog->m_nReplyContext;
            unsigned long nPlayerId = pPlayer->GetPlayerId();
            pObject->AsSWSObject()->ReplyDialog(nPlayerId, nReplyIndex,
                                              bEscape, nReplyContext, FALSE);
        }
    }
    else
        CloseDialog();
}
// PC 0x00689080 GOG 0x00688DF0 Xbox 0x0005D9E0
void CGuiInGame::UpdateDialog()
{
    if (m_nGlobalDialogState == 0)
        return;
    if (m_bDeferredFOVCall == TRUE)
    {
        CAurCamera* pCamera = g_pAppManager->GetClientExoApp()->GetModule()->GetCamera();
        if (pCamera != NULL)
        {
            pCamera->SetViewAngle(m_fDeferredFieldOfView);
            m_bDeferredFOVCall = FALSE;
        }
    }
    if (!m_bDialogReplySelected)
        return;
    OBJECT_ID oidTarget = m_oidDialogObject1;
    int nReply = m_nDialogReply;
    if (m_poidReplyListener == NULL)
        return;
    if (m_poidReplyListener[nReply] != OBJECT_INVALID)
        oidTarget = m_poidReplyListener[nReply];
    OBJECT_ID oidSpeaker = m_oidDialogCamera;
    CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidTarget);
    if (pObject == NULL || pObject->AsSWCObject() == NULL)
        return;
    pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidSpeaker);
    if (pObject == NULL || pObject->AsSWCObject() == NULL)
        return;
    for (int i = 0; i < m_pnReplyAnimations[nReply]; i++)
    {
        OBJECT_ID oidAnimation = m_ppnReplyAnimationIDs[nReply][i];
        pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidAnimation);
        if (pObject == NULL || pObject->AsSWCObject() == NULL)
            return;
    }
    AppendToDialogBuffer(m_asReplyText[m_nDialogReply], oidSpeaker);
    if (m_nDialogReplySelection != 0)
    {
        int nReplyIndex;
        if (m_nDialogReply >= 0)
            nReplyIndex = m_pDialog->GetReplyIndex(m_nDialogReply);
        else
            nReplyIndex = -1;
        BOOL bEscape = m_nDialogReply == DIALOG_REPLY_ESCAPE;
        OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
        OBJECT_ID oidDialogOwner = m_pDialog->m_nOwner;
        OBJECT_ID oidOwner = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidDialogOwner);
        CGameObject* pServerObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidOwner);
        if (!m_bAnimatedCut)
        {
            int nAnimations = m_pnReplyAnimations[nReply];
            InitializeDialogAnimationData(nAnimations);
            for (int i = 0; i < nAnimations; i++)
                SetDialogAnimationData(i, m_ppnReplyAnimationIDs[nReply][i],
                                       m_ppnReplyAnimationFlags[nReply][i]);
            SetDialogAnimations();
        }
        if (pServerObject != NULL && pServerObject->AsSWSObject() != NULL)
        {
            unsigned long nReplyContext = m_pDialog->m_nReplyContext;
            unsigned long nPlayerId = pPlayer->GetPlayerId();
            pServerObject->AsSWSObject()->ReplyDialog(nPlayerId,
                nReplyIndex, bEscape, nReplyContext, TRUE);
        }
        m_bDialogReplySelected = FALSE;
    }
    else
        HandleDialogSelection(m_nDialogReply, m_nDialogReplyCount);
}
// PC 0x00689310 GOG 0x00689080 Xbox 0x0005E1D0
void CGuiInGame::ShowStatusSummary()
{
    if (m_pStatusSummary != NULL)
    {
        if (m_pStatusSummary->m_cStatusSummary.m_bDisplaySPending &&
            g_pAppManager->GetClientExoApp()->GetClientOptions()
                ->m_bStatusSummary)
        {
            m_pStatusSummary->m_bWasPaused =
                m_bPaused ||
                g_pAppManager->GetClientExoApp()->GetTogglePauseAtEndOfFrame();
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, 6, FALSE);
            m_pGuiManager->AddPanel(m_pStatusSummary, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
#ifdef _XBOX
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, FALSE);
#endif
        }
        else
        {
            m_pStatusSummary->HandleAlignmentMovie();
            m_pStatusSummary->HandleLevelUpDLG();
            m_aItemsReceived.RemoveAll(FALSE);
            m_pStatusSummary->DisplayStatus();
        }
    }
}
// PC 0x006893F0 GOG 0x00689160
void CGuiInGame::DoQuickLoad()
{
    CExoArrayList<CExoString> lstSaves;
    CExoString sSaveName;

    g_pExoBase->GetDirectoryList(&lstSaves, "SAVES:", RESTYPE_INVALID, TRUE, 1);
    if (!g_pExoResMan->CreateDirectory2("TEMP:"))
    {
        g_pExoResMan->CleanDirectory("TEMP:", FALSE, FALSE);
    }

    for (int nSave = 0; nSave < lstSaves.num; nSave++)
    {
        CSWGuiSaveLoadEntry* pEntry = new CSWGuiSaveLoadEntry;
        pEntry->LoadData(lstSaves[nSave]);
        if (pEntry->m_nSaveGame == CSWGuiSaveLoadEntry::SAVE_SLOT_QUICK)
        {
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
            g_pAppManager->GetClientExoApp()->BusyWaitMuteSound();
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();

            if (pEntry->m_bMissingLiveContent && !g_bEnableLiveContentIgnore)
            {
                CSWGuiMessageBox* pMessageBox = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                pMessageBox->SetAllowCancel(FALSE);
                pMessageBox->SetCallback(NULL, NULL, NULL);
                CExoString sMessage;
                sMessage = g_pTlkTable->GetSimpleString(CSWGuiSaveLoad::STRREF_MISSING_LIVE_CONTENT);
                g_pTlkTable->SetCustomToken(CSWGuiSaveLoad::MISSING_LIVE_CONTENT_TOKEN,
                                           pEntry->m_sMissingLiveContent);
                g_pTlkTable->ParseStr(sMessage);
                pMessageBox->SetMessage(sMessage);
                m_pGuiManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
                return;
            }

            CSWPartyTable::ResetCurrentSessionStartTime();
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalUnpauseableState(TRUE);
            pClient->SetLoadScreenByModuleName(pEntry->m_sLastModule);
            pClient->SetLoadMusic("");
            pClient->ShowLoadScreen(FALSE, TRUE, FALSE);
            unsigned char nGameplayHint = pEntry->m_nGameplayHint;
            pClient->SetGamePlayHint(nGameplayHint);
            for (int nArea = 0; nArea < CSWGuiSaveLoadEntry::STORY_HINT_AREAS; nArea++)
            {
                unsigned char nStoryHint = pEntry->GetStoryHint(nArea);
                pClient->SetStoryHint(nStoryHint, nArea);
            }
            pClient->SetLoadScreenHint(pClient->GetNextLoadScreenHintSTRREF(
                pEntry->m_sLastModule, CClientExoAppInternal::LOAD_SCREEN_HINT_STORY));
            pClient->SetLoadScreenHintUpdateTimer(0);

            unsigned long nSaveGame = pEntry->m_nSaveGame;
            if (!UnpackQuickSaveGame(nSaveGame, pEntry->m_sGameName))
            {
                return;
            }
            while (m_pGuiManager->m_lModalPanels.num != 0)
            {
                m_pGuiManager->PopModalPanel();
            }
#ifdef _XBOX
            pClient->GetInGameGui()->HideSWInGameGui();
#else
            pClient->GetInGameGui()->HideSWInGameGui(TRUE);
#endif
            g_pAppManager->GetServerExoApp()->SetLoadFromSaveGame(TRUE);
            nSaveGame = pEntry->m_nSaveGame;
            g_pAppManager->GetClientExoApp()->SendLoadGameRequest(
                nSaveGame, pEntry->m_sGameName, pEntry->m_sLastModule);
            delete pEntry;
            return;
        }
        delete pEntry;
    }
    g_pExoResMan->RemoveResourceDirectory("TEMP:");
}
// PC 0x00689860 GOG 0x006895D0 Xbox 0x0005DC70
void CGuiInGame::ShowDialogReplies(unsigned long nStartIndex,
                                  unsigned long nReplyContext)
{
#ifndef _XBOX
    if (m_nReplies > 1u ||
        (m_nReplies > 0u && m_asReplyText[0] != ""))
    {
        g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->ShowMouse(MOUSE_HIDE_ALL);
    }
#endif
    if (m_pDialog != NULL)
    {
        OBJECT_ID oidServerPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
        CSWSPlayer* pServerPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidServerPlayer);
        OBJECT_ID oidServerCreature = pServerPlayer->m_oidPCObject;
        OBJECT_ID oidPlayer = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidServerCreature);
        if (m_nReplies == 1 && m_asReplyText[0] == "")
        {
            m_pDialog->SetReplies(m_nReplies, m_asReplyText, m_pnReplyIndex,
                                  nStartIndex, FALSE);
            m_pDialog->m_nReplyContext = nReplyContext;
            int nReplyCount = 1;
            m_pDialog->SetDialogMessage(m_asReplyText[0]);
            if (m_asReplyText[0].IsEmpty())
                nReplyCount = 0;
            m_nDialogReply = 0;
            m_nDialogReplyCount = nReplyCount;
            m_nDialogReplySelection = 0;
            m_bDialogReplySelected = TRUE;
            UpdateDialog();
            m_pDialog->SetActiveControl(NULL, FALSE);
            return;
        }
        m_pDialog->SetReplies(m_nReplies, m_asReplyText, m_pnReplyIndex,
                              nStartIndex, TRUE);
        m_pDialog->m_nReplyContext = nReplyContext;
        UnlockDialogParticipantOrientations();
        BOOL bPlayerInParty = FALSE;
        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidPlayer);
        if (pPlayer != NULL && pPlayer->m_bInParty)
            bPlayerInParty = TRUE;
        m_oidPreviousDialogObject2 = m_oidDialogObject2;
        m_oidDialogObject2 = m_oidDialogObject1;
        CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
        if (bPlayerInParty && !m_bUsePartyCharacterForDialog)
        {
            m_oidPreviousDialogObject1 = m_oidDialogObject1;
            m_oidDialogObject1 = oidPlayer;
        }
        else if (pCharacter != NULL)
        {
            OBJECT_ID oidCharacter = pCharacter->GetObjectId();
            m_oidPreviousDialogObject1 = m_oidDialogObject1;
            m_oidDialogObject1 = oidCharacter;
        }
        else
        {
            m_oidPreviousDialogObject1 = m_oidDialogObject1;
            m_oidDialogObject1 = oidPlayer;
        }
        if (m_pDialog != NULL && m_pDialog == m_pCameraDialog)
        {
            if (!m_bShotCameraInitialized)
                InitializeShotCamera();
            UpdateShotCamera(m_pnReplyCameraAngle[0], m_pnReplyCameraId[0],
                             m_pfReplyCameraHeight[0], m_pfReplyTargetHeight[0],
                             m_pnReplyWaitFlags[0], m_pnReplyVideoEffect[0]);
        }
    }
}
// PC 0x00689AC0 GOG 0x00689830 Xbox 0x0005DE90
BOOL CGuiInGame::HandleDialogReplies(
    unsigned long nPlayerId, OBJECT_ID oidSpeaker,
    unsigned char nComputerType, CExoString* psText,
    unsigned long* pnReplyIndex, OBJECT_ID* poidListener,
    unsigned long* pnCameraAngle, int* pnCameraId, float* pfCameraHeight,
    float* pfTargetHeight, unsigned long* pnWaitFlags, unsigned short* pnCameraAnimation,
    float* pfFieldOfView, int* pnVideoEffect, unsigned char* pnFadeType,
    Vector* pvFadeColor, float* pfFadeDelay, float* pfFadeLength,
    unsigned long nEntries, unsigned long nReplies,
    unsigned long nReplyContext, unsigned long* pnAnimations,
    OBJECT_ID** ppnAnimationIDs, unsigned short** ppnAnimationFlags,
    BOOL bEndOfDialog)
{
    unsigned long nTotalReplies = nEntries + nReplies;
    if (nTotalReplies > 0)
    {
        CExoString sReply;
        InitializeRepliesData(nTotalReplies);
        for (unsigned long nReply = 0; nReply < nTotalReplies; nReply++)
        {
            sReply = psText[nReply];
            if (!sReply.IsEmpty())
            {
                OBJECT_ID oidPC = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
                CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPC);
                OBJECT_ID oidServer = pPlayer->m_oidPCObject;
                OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidServer);
                CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidClient);
                g_pSWTlkTable->ParseStr(sReply, pObject,
                                       nReply > nEntries, 0);
                while (sReply.GetLength() > 0 && sReply[0] == ' ')
                    sReply = sReply.SubString(1, sReply.GetLength() - 1);
                while (sReply.GetLength() > 0 && sReply[sReply.GetLength() - 1] == ' ')
                    sReply = sReply.SubString(0, sReply.GetLength() - 1);
            }

            SetReplyData(nReply, sReply, pnReplyIndex[nReply], poidListener[nReply],
                         pnCameraAngle[nReply], pnCameraId[nReply], pfCameraHeight[nReply],
                         pfTargetHeight[nReply], pnWaitFlags[nReply], pnCameraAnimation[nReply],
                         pfFieldOfView[nReply], pnVideoEffect[nReply], pnFadeType[nReply],
                         pvFadeColor[nReply], pfFadeDelay[nReply], pfFadeLength[nReply],
                         pnAnimations[nReply], ppnAnimationIDs[nReply],
                         ppnAnimationFlags[nReply]);
        }
    }
    CleanUpEntryNode();
    ShowDialogReplies(nReplies, nReplyContext);
    return TRUE;
}

// PC 0x00684F40 GOG 0x00684CE0
BOOL CGuiInGame::CopyQuickSaveGameToFutureGame(unsigned long nSaveGame,
                                            const CExoString& sSaveName)
{
    CExoString sSavePath;
    CExoString sDirectory;
    CExoString sFileName;
    CExoString sTemp;

    if (nSaveGame != SAVEGAME_UNNUMBERED)
    {
        sDirectory.Format("%06d - %s", nSaveGame, sSaveName.CStr());
    }
    else
    {
        sDirectory = sSaveName;
    }
    sSavePath = "SAVES:";
    sSavePath = sSavePath + sDirectory;
    g_pExoResMan->CreateDirectory2("FUTUREGAME:");
    g_pExoResMan->CleanDirectory("FUTUREGAME:", FALSE, FALSE);
    sFileName = sSavePath + "\\" + "SAVEGAME";

    CERFFile* pERF = new CERFFile;
    pERF->Read(sFileName);
    pERF->ReadHeaderVariance(sFileName);
    pERF->ExportFilesFromERF(
        sFileName, "FUTUREGAME:", (void*)-1, LoadScreenUpdate, 0,
        g_pAppManager->GetClientExoApp()->GetLoadStep(0));
    delete pERF;
    return TRUE;
}

#ifdef _XBOX

void CGuiInGame::ClearDialogReplyText()  // Xbox 0x00054D00
{
    CExoString sBlank(" ");
    EXOLOG("%s\n", sBlank.CStr());
    for (int i = 0; i < 5; i++)
    {
        EXOLOG("%s\n", sBlank.CStr());
    }
    m_nDialogReplyRow = 16;
}
#endif

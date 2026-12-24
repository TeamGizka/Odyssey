#include <aurlist.h>
#include "clientexoappinternal.h"
#include "swbehaviorcamera.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "gameobjectarray.h"
#include "guiingame.h"
#include "exobase.h"
#include "nwcjournal.h"
#include "nwcmodule.h"
#include "nwmessage.h"
#include "swparty.h"
#include "swplayercontrol.h"
#include "swguiloadscreen.h"
#include "swguimaininterfacepc2.h"
#include "swguilegalscreen.h"
#include "serverexoapp.h"
#include "swgui.h"
#include "nwccreature.h"
#include "nwccreatureappearance.h"
#include "nwsobject.h"
#include "nwsplayer.h"
#include "nwsdialog.h"
#include "math3d.h"
#include "nwtlktable.h"
#include "serverinfo.h"
#include <stdlib.h>
#include <math.h>
#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif
#include "aurora.h"
#include "aurinternal.h"
#include "exoinput.h"
#include "exobase.h"
#include "nwreentrantserver.h"
#include "nwcarea.h"
#include "swcroom.h"
#include "aurscene.h"
#include "partytables.h"
#include "nwcitem.h"
#include "nwcanimbase.h"
#include "nwscript.h"
#include "nwitem.h"
#include "pathfindinfo.h"
#include "swguiingame.h"
#include "nwcambientsound.h"
#include "swmain.h"
#include "swguimainmenu.h"
#include "aurcamera.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "swguipazaak.h"
#include "swpattern.h"
#include "aurtexman.h"
#include "swminigame.h"
#include "nwcvisualeffect.h"
#include "nwcdoor.h"
#include "nwcplaceable.h"
#include "nwctrigger.h"
#include "nwsdoor.h"
#include "nwsplaceable.h"
#include "clientaimaster.h"
#include "soundset.h"
#include "netlayer.h"
#include <locale.h>
#include <time.h>
#include "swguiingametutorialbox.h"
#include "nwsmodule.h"
#include "nwsarea.h"
#include "nwscreature.h"
#include "nwdoorsurfacemesh.h"
#include "nwspell.h"
#include "nwfeat.h"
#include "nwskill.h"
#include "swguistartscreen.h"

#define CLIENTEXOAPPINTERNAL_DEBUG 0

#ifdef _XBOX

#define VIDEO_DEFAULT_DYNAMIC_LIGHTS 8
#define OPTIONS_SIGNATURE_SIZE 20
#include "exoinputinternal.h"
#include "clientexoappinternalinl.h"

enum
{
    MOVIE_SKIP_COOLDOWN = 250,
    INPUT_CLASS_MOVIE = 5,
    STRREF_MOVIE_LOADING = 47863,
    STRREF_MOVIE_SKIPPING = 47864
};
#endif

FILE* eventDumpFile = NULL;
BOOL g_bLoggedIn = FALSE;

int enabletilefade = 0;
BOOL g_bEnableScreenCapture = TRUE;
BOOL g_bUseJoystick = TRUE;
static int printanimqueue = 1;

int printanimqueueoffset = 3;
float printanimqueuestringlife = 3.0f;
BOOL g_bFirst = TRUE;
static float g_fMicPosFromCam = 0.75f;
int g_nSetMovieFrameRate = 0;
float g_AIUpdateTime = 0;
float g_AnimationUpdateTime = 0;
float g_RenderUpdateTime = 0;
float g_GuiUpdateTime = 0;
float g_SndUpdateTime = 0;
int SlowGame = 0;
BOOL g_bCritFileFail = FALSE;
int CameraVertAxisFlip = 1;
BOOL g_bShowIndicator = TRUE;
int CameraHorzAxisFlip = 0;
OBJECT_ID LockRenderDev = 0;

BOOL g_bAcceptCorruptDownloads = FALSE;

int g_nConnectType = CNetLayer::CONNECTTYPE_PLAYER;

static unsigned __int64 g_starttime;
static unsigned __int64 g_endtime;
CExoString g_sErrorString;
// PC 0x00640B60 GOG 0x00640A10 Xbox 0x00021CF0
BOOL CClientExoAppInternal::Initialize()
{
#ifndef _XBOX
    if (m_pGuiLoadScreen == NULL)
    {
        m_pGuiLoadScreen = new CSWGuiLoadScreen(m_pSWGuiManager);
    }
#endif

    if (g_pRules == NULL)
    {
        g_pRules = new CSWRules();
    }

    if (g_pRules != NULL)
    {
        for (unsigned char nMaterial = 0;
             nMaterial < g_pRules->Get2DArrays()->GetSurfaceMaterial()->GetNumRows();
             nMaterial++)
        {
            BOOL bWalk;
            g_pRules->Get2DArrays()->GetSurfaceMaterial()->GetINTEntry(nMaterial, "Walk", &bWalk);
            m_nHitCheckMaterialMask |= bWalk << nMaterial;
        }
    }

    m_pGuiInGame->InitializeGlobal();
    SetEventDescriptions();

    if (m_pMoviePlayer != NULL && m_pMoviePlayer->IsMoviePlaying())
    {
        m_pGuiInGame->SetGlobalUnpauseableState(TRUE);
        g_pExoInput->ClearEvents();
#ifdef _XBOX
        g_pExoInput->CoolDownEvent(INPUT_EVENT_MOVIE_BACK_BUTTON, MOVIE_SKIP_COOLDOWN);
        g_pExoInput->CoolDownEvent(INPUT_EVENT_MOVIE_B_BUTTON, MOVIE_SKIP_COOLDOWN);
#endif
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
    }

#ifdef _XBOX
    m_nSuperModelSet = 1;
    g_pExoResMan->AddEncapsulatedResourceFile("SUPERMODELS:smseta", 1);
#endif
    m_bClientInitialized = TRUE;
    return TRUE;
}
// PC 0x00643930 GOG 0x006437E0 Xbox 0x000240D0
CWorldTimer* CClientExoAppInternal::GetActiveTimer(OBJECT_ID oidObject)
{
    if (oidObject != OBJECT_INVALID && GetActivePauseState() > 0)
    {
        if (GetActivePauseState() == PAUSE_STATE_COMBAT)
        {
            if (IsOnExclusionList(oidObject) == TRUE)
                return m_pPauseTimer;
        }
        else if (GetActivePauseState() == PAUSE_STATE_PAUSED)
        {
            if (IsOnExclusionList(oidObject) == TRUE)
                return m_pCombatTimer;
        }
        else
            return NULL;
    }
    return m_pWorldTimer;
}
// PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
CGuiAreaLoadscreen* CClientExoAppInternal::StartLoadBar(int, char*, BOOL)
{
    return NULL;
}
// PC 0x00406600 GOG 0x004065D0 Xbox 0x0015DF20
CSWCModule* CClientExoAppInternal::GetModule()
{
    return m_pModule;
}
#ifndef _XBOX
// PC 0x006396D0 GOG 0x006395D0
CExoString CSWCModule::GetModuleTitle()
{
    return m_sModuleTitle;
}
#endif
// PC 0x006396F0 GOG 0x006395F0
inline CExoImeUI::CExoImeUI()
    : m_sResult(),
      m_sComposition(),
      m_sCandidate()
{
    m_nCompositionActive = 0;
    m_nPreviousKeyboardLayout = 0;
}
// PC 0x00639770 GOG 0x00639670 Xbox 0x0001B500
void CSWCPlayer::SetPrimaryPCPortraitResRef(CResRef cPortrait)
{
    m_cPrimaryPCPortrait.CResRef::operator=(cPortrait);
}
// PC 0x00639790 GOG 0x00639690 Xbox 0x0001B590
char* SetFramesPerSecond(char* szFrameRate)
{
    int nFrameRate = atoi(szFrameRate);

    if (nFrameRate != 0)
    {
        g_pAppManager->GetClientExoApp()->GetWorldTimer()->SetFixedSnapshotRate(
            TRUE, nFrameRate);
        g_pAppManager->GetClientExoApp()->GetPauseTimer()->SetFixedSnapshotRate(
            TRUE, nFrameRate);
        g_pAppManager->GetClientExoApp()->GetAnimationTimer()
            ->SetFixedSnapshotRate(TRUE, nFrameRate);
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->SetFixedSnapshotRate(
            TRUE, nFrameRate);
        g_pAppManager->GetServerExoApp()->GetPauseTimer()->SetFixedSnapshotRate(
            TRUE, nFrameRate);

        return "Frame rate set.";
    }

    g_pAppManager->GetClientExoApp()->GetWorldTimer()->SetFixedSnapshotRate(FALSE, 0);
    g_pAppManager->GetClientExoApp()->GetPauseTimer()->SetFixedSnapshotRate(FALSE, 0);
    g_pAppManager->GetClientExoApp()->GetAnimationTimer()->SetFixedSnapshotRate(
        FALSE, 0);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SetFixedSnapshotRate(FALSE, 0);
    g_pAppManager->GetServerExoApp()->GetPauseTimer()->SetFixedSnapshotRate(FALSE, 0);

    return "Fixed frame rate off.";
}
// PC 0x006398B0 GOG 0x006397B0 Xbox 0x0001B6B0
void CSWCPlayer::SetPrimaryPCPortraitId(unsigned short nPortraitId)
{
    CExoString sPrefix;
    CExoString sBaseResRef;

    if (nPortraitId != PORTRAIT_ID_CUSTOM)
    {
        sPrefix = "po_";
        {
            CExoString sColumn("BaseResRef");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPortraits = p2DArrays->m_pPortrait;
            pPortraits->GetCExoStringEntry(nPortraitId, sColumn, &sBaseResRef);
        }
        sBaseResRef = sPrefix + sBaseResRef;
#ifdef _XBOX
        SetPrimaryPCPortraitResRef(sBaseResRef.CStr());
#else
        {
            CResRef cPortrait(sBaseResRef.CStr());
            m_cPrimaryPCPortrait.CResRef::operator=(cPortrait);
        }
#endif
    }

    m_nPrimaryPCPortraitId = nPortraitId;
}
// PC 0x006399E0 GOG 0x006398E0 Xbox 0x0001B7F0
CAurCamera* CClientExoAppInternal::GetModuleCamera()
{
    if (m_pModule != NULL)
    {
        return m_pModule->GetCamera();
    }

    return NULL;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::ShutDownLegalScreen()  // Xbox 0x0001B790
{
    if (m_pLegalScreen != NULL)
    {
        m_pLegalScreen->SetImage("");
        m_pSWGuiManager->RemovePanel(m_pLegalScreen);
        if (m_pLegalScreen != NULL)
        {
            delete m_pLegalScreen;
        }
        m_pLegalScreen = NULL;
    }
}
// PC 0x006399F0 GOG 0x006398F0 Xbox 0x0001B800
int CClientExoAppInternal::HandleMessage(unsigned long nPlayerId,
                                         unsigned char* pMessage,
                                         unsigned long nSize, BOOL bGuaranteed)
{
    if (g_pAppManager->GetClientExoApp()->GetCaptureEvents() != 0 &&
        g_pAppManager->GetClientExoApp()->GetCaptureEventFile() != NULL)
    {
        CExoString sEvent;

        sEvent.Format("%d %c %d %d %d ",
                      (unsigned int)(g_pAppManager->GetClientExoApp()
                                         ->GetWorldTimer()
                                         ->GetSnapshotTime() /
                                     1000),
                      'M', nPlayerId, bGuaranteed, nSize);
        g_pAppManager->GetClientExoApp()->GetCaptureEventFile()->Write(sEvent);
        g_pAppManager->GetClientExoApp()->GetCaptureEventFile()->Write(
            pMessage, nSize, 1);
        sEvent.Format("\n");
        g_pAppManager->GetClientExoApp()->GetCaptureEventFile()->Write(sEvent);
    }

    if (!bGuaranteed)
    {
        if (*pMessage == 'P')
        {
            m_pSWCMessage->HandleServerToPlayerMessage(pMessage, nSize);
        }
        if (*pMessage == 'S')
        {
            m_pClientMsgSysAdmin->HandleServerToSysAdminMessage(pMessage, nSize);
        }
    }
    return 1;
}
// PC 0x00639B50 GOG 0x00639A50 Xbox 0x0001B930
void CClientExoAppInternal::UpdateRoom(const Vector& vPosition)
{
    if (m_pModule != NULL)
    {
        CSWCArea* pArea = m_pModule->m_pArea;
        if (pArea != NULL)
        {
            CAurScene* pScene = pArea->m_pScene;
            if (pScene != NULL && !pScene->GetIgnoreVisibilityGraph())
            {
                int nRoom = pArea->GetRoomIndex(vPosition, FALSE);
                CSWCRoom* pRoom = pArea->GetRoom(nRoom);

                if (nRoom < 0)
                {
                    g_pAppManager->GetClientExoApp()->GetInGameGui();
                    return;
                }

#ifdef _XBOX
                int nXboxRoomIndex = pRoom->m_nRoomIndex;
                EXOXBOXASSERT(nXboxRoomIndex >= 0);
                pScene->SetCurrentRoom(nXboxRoomIndex);
#else
                pScene->SetCurrentRoom(pRoom->m_nRoomIndex);
#endif
                if (pRoom != NULL)
                {
                    g_pExoSound->SetDesiredEnvironment(pRoom->m_nEnvAudio);
                    float fScale = pRoom->m_fEnvAudioVolume;
                    g_pExoSound->SetDesiredAmbientScale(fScale);
                }
            }
        }
    }
}
// PC 0x00639BE0 GOG 0x00639AE0 Xbox 0x0001B9D0
BOOL CClientExoAppInternal::GetPauseState(unsigned char nPauseType)
{
    return nPauseType & m_PauseState.m_nPauseState;
}
// PC 0x00639C00 GOG 0x00639B00 Xbox 0x0001B9F0
unsigned char CClientExoAppInternal::GetActivePauseState()
{
    if (GetPauseState(PAUSE_TYPE_COMBAT_MASK))
        return PAUSE_STATE_COMBAT;
    else if (GetPauseState(PAUSE_TYPE_PAUSED_MASK))
        return PAUSE_STATE_PAUSED;
    return 0;
}
// PC 0x0065D0F0 GOG 0x0065CF00 Xbox 0x000A7970
BOOL CClientExoAppInternal::ContinueMessageProcessing()
{
    return TRUE;
}
// PC 0x00639C10 GOG 0x00639B10
void CClientExoAppInternal::CreateQuestJournal()
{
    if (m_pQuestJournal == NULL)
    {
        m_pQuestJournal = new CSWCJournal;
    }
}
// PC 0x00639C80 GOG 0x00639B80
void CClientExoAppInternal::CreateWorldJournal()
{
    if (m_pWorldJournal == NULL)
    {
        m_pWorldJournal = new CSWCWorldJournal;
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::DestroyWorldJournal()
{
    if (m_pWorldJournal != NULL)
    {
        delete m_pWorldJournal;
        m_pWorldJournal = NULL;
    }
}
// PC 0x00639CF0 GOG 0x00639BF0 Xbox 0x0001BA00
void CClientExoAppInternal::JournalUpdated(BOOL bFromServer, BOOL bActive,
                                           const CExoString& sName)
{
    if (m_pQuestJournal != NULL)
    {
        m_pQuestJournal->JournalUpdated(bFromServer, bActive, sName);
    }
}

#ifndef _XBOX
void CClientExoAppInternal::ExitProgram()  // PC 0x00639D00 GOG 0x00639C00
{
    PostQuitMessage(0);
}
#endif
// PC 0x00639D10 GOG 0x00639C10 Xbox 0x0001BA10
CSWCModule* CClientExoAppInternal::CreateModule()
{
    return m_pModule = new CSWCModule;
}

#ifdef _XBOX
BOOL CClientExoAppInternal::SendSaveGameRequest(unsigned long nPlayerId,  // Xbox 0x0001BA40
                                                const CExoString& sSaveName)
{
    if (m_pSWCMessage != NULL)
    {
        return m_pSWCMessage->SendPlayerToServerModule_SaveGame(
            nPlayerId, sSaveName);
    }

    return FALSE;
}
#else
BOOL CClientExoAppInternal::SendSaveGameRequest(unsigned long nPlayerId,  // PC 0x00639D80 GOG 0x00639C80
                                                const CExoString& sSaveName,
                                                const CExoString& sSaveDir)
{
    if (m_pSWCMessage != NULL)
    {
        return m_pSWCMessage->SendPlayerToServerModule_SaveGame(
            nPlayerId, sSaveName, sSaveDir);
    }

    return FALSE;
}
#endif
// PC 0x00639DA0 GOG 0x00639CA0 Xbox 0x0001BA60
BOOL CClientExoAppInternal::SendLoadGameRequest(unsigned long nPlayerId,
                                                const CExoString& sSaveName,
                                                const CExoString& sSaveDir)
{
    if (m_pSWCMessage != NULL)
    {
        return m_pSWCMessage->SendPlayerToServerModule_LoadGame(
            nPlayerId, sSaveName, sSaveDir);
    }

    return FALSE;
}

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::SendCharacterResponse(BOOL bAccept)
{
    if (m_pSWCMessage != NULL)
    {
        return m_pSWCMessage->SendPlayerToServerLogin_CharacterResponse(bAccept);
    }
    return FALSE;
}

// Dead code: not in the PC executable
CSWGuiStore* CClientExoAppInternal::GetStorePanel()
{
    return m_pGuiInGame->m_pStorePanel;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::PlayerListChange(unsigned long nPlayerId, BOOL bAdded, BOOL bGuaranteed)
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::OnCDChange()
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::OnExit()
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::OnGainFocus()
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::OnLostFocus()
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::OnPlayModulePanelExit(BOOL bExit)
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::OnVideoChange()
{
}
// PC 0x00639DC0 GOG 0x00639CC0 Xbox 0x0001BA80
void CClientExoAppInternal::ServerModeChange(unsigned char nServerMode)
{
    m_nServerMode = nServerMode;
}
// PC 0x00639DD0 GOG 0x00639CD0
void CClientExoAppInternal::SetCaptureEventPlayBackRate(int nRate)
{
    m_nCaptureEventPlayBackRate = nRate;
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();

    pClientExoApp->GetWorldTimer()->SetFixedSnapshotRate(TRUE, nRate);
}
#ifndef _XBOX
// PC 0x00639E00 GOG 0x00639D00
void CClientExoAppInternal::SetEventDescriptions()
{
    g_pExoInput->ClearAllInputEventDescriptions();
    g_pExoInput->CreateNewEvent(GUIEVENT_KEY_RETURN, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_RETURN, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_KEY_RETURN, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_KEY_RETURN, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_KEY_RETURN, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(GUIEVENT_KEY_UP, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_UP_ARROW, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_KEY_UP, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_KEY_UP, INPUT_CONTEXT_DIALOG);
    g_pExoInput->CreateNewEvent(GUIEVENT_KEY_DOWN, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_DOWN_ARROW, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_KEY_DOWN, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_KEY_DOWN, INPUT_CONTEXT_DIALOG);
    g_pExoInput->CreateNewEvent(GUIEVENT_KEY_LEFT, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_LEFT_ARROW, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_KEY_LEFT, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_KEY_LEFT, INPUT_CONTEXT_DIALOG);
    g_pExoInput->CreateNewEvent(GUIEVENT_KEY_RIGHT, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_RIGHT_ARROW, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_KEY_RIGHT, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_KEY_RIGHT, INPUT_CONTEXT_DIALOG);
#ifndef _XBOX
    g_pExoInput->CreateNewEvent(GUIEVENT_KEY_NUMPADENTER, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_NUMPADENTER, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_KEY_NUMPADENTER, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_KEY_NUMPADENTER, INPUT_CONTEXT_DIALOG);
#endif
    g_pExoInput->CreateNewEvent(INPUT_EVENT_SCREENSHOT, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_PRINTSCREEN, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_Y, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_Y, INPUT_CONTEXT_PC);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_Y, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_Y_BUTTON, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_Y_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_X, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_X, INPUT_CONTEXT_PC);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_X, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_X_BUTTON, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_X_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_SLIDER0, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER0, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER0, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_SLIDER0, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_SLIDER1, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER1, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER1, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_SLIDER1, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_EXIT, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON8, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_EXIT, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_EXIT, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_MOUSE_X, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_MOUSE_X, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_MOUSE_Y, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_MOUSE_Y, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_FIRE, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_BUTTON0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_FIRE, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_FIRE_SECONDARY, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_BUTTON1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_FIRE_SECONDARY, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOUSE_X, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_X, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_X, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_X, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_X, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOUSE_Y, CExoInput::EVENT_TYPE_RELATIVE,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_Y, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_Y, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_Y, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_Y, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOUSE_LEFT, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_BUTTON0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_LEFT, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_LEFT, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_LEFT, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_LEFT, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOUSE_RIGHT, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_BUTTON1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_RIGHT, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_RIGHT, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_RIGHT, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_RIGHT, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOUSE_MIDDLE, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_BUTTON2, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_MIDDLE, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_MIDDLE, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_MIDDLE, INPUT_CONTEXT_PC);
#ifndef _XBOX
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOUSE_WHEEL, CExoInput::EVENT_TYPE_BUTTON,
        CExoInput::INPUTDEVICE_MOUSE, CExoInput::MOUSE_ZAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_WHEEL, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_WHEEL, INPUT_CONTEXT_PC);
#endif
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_WHEEL, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(INPUT_EVENT_MOUSE_WHEEL, INPUT_CONTEXT_FREE_LOOK);

    CExoIni cIni;
    CExoString sAction;
    CExoString sKey;
    CExoString sLanguage;
    int anKeysUsed[256];
    memset(anKeysUsed, 0, sizeof(anKeysUsed));
    int nKey;
    int nValue;
    int nKey2;
    int nRepeatWait;
    int nRepeatRate;
    float fScaleMag;
    float fScaleExp;

    C2DA* pKeymap;
    if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL)
    {
        int nLanguage = m_nClientLanguage;
        sLanguage = CExoString("Language") + nLanguage;
        int nAction = INPUT_ACTION_FIRST;
        while (1)
        {
            sAction = CExoString("Action") + nAction;
            bool bDisabled = (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Disabled", &nKey) && nKey == 1;
            if (!bDisabled && (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, sLanguage, &nKey) && nKey >= 0)
                break;
            nAction++;
            if (nAction > INPUT_ACTION_LAST)
            {
                CExoString sNumber(0);
                sLanguage = CExoString("Language") + sNumber;
                break;
            }
        }
    }

    for (unsigned long nAction = INPUT_ACTION_FIRST; nAction <= INPUT_ACTION_LAST; nAction++)
    {
        sAction = CExoString("Action") + nAction;
        bool bDisabled = (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Disabled", &nKey) && nKey == 1;
        if (!bDisabled)
        {
            if (cIni.ReadIniEntry(sKey, ".\\swkotor2.ini", "Keymapping", sAction))
            {
                nKey = sKey.AsINT() & CExoInput::INPUT_CONTROL_INDEX_MASK;
                if (anKeysUsed[nKey] == 0 || nKey == 0)
                {
                    int nEventType = 0;
                    if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL)
                    {
                        if (!(pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "EventType", &nEventType))
                            nEventType = 0;
                    }
                    if (nEventType == 1)
                        g_pExoInput->CreateNewEvent(nAction, CExoInput::EVENT_TYPE_POLLED,
                            CExoInput::INPUTDEVICE_KEYBOARD, nKey, CExoInput::INPUT_CONTROL_NONE);
                    else
                        g_pExoInput->CreateNewEvent(nAction, CExoInput::EVENT_TYPE_BUTTON,
                            CExoInput::INPUTDEVICE_KEYBOARD, nKey, CExoInput::INPUT_CONTROL_NONE);
                }
            }
            else if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL &&
                     (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, sLanguage, &nKey) && nKey >= 0)
            {
                if (anKeysUsed[nKey] == 0 || nKey == 0)
                {
                    int nEventType = 0;
                    if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL)
                    {
                        if (!(pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "EventType", &nEventType))
                            nEventType = 0;
                    }
                    if (nEventType == 1)
                        g_pExoInput->CreateNewEvent(nAction, CExoInput::EVENT_TYPE_POLLED,
                            CExoInput::INPUTDEVICE_KEYBOARD, nKey, CExoInput::INPUT_CONTROL_NONE);
                    else
                        g_pExoInput->CreateNewEvent(nAction, CExoInput::EVENT_TYPE_BUTTON,
                            CExoInput::INPUTDEVICE_KEYBOARD, nKey, CExoInput::INPUT_CONTROL_NONE);
                    if (nKey == 0)
                        continue;
                }
                sKey.Format("%d", nKey);
                cIni.WriteIniEntry(sKey, ".\\swkotor2.ini", "Keymapping", sAction);
            }
        }
    }

    for (unsigned long nAction = INPUT_PAIRED_ACTION_FIRST; nAction <= INPUT_PAIRED_ACTION_LAST; nAction++)
    {
        sAction = CExoString("Action") + nAction + CExoString("A");
        bool bDisabled = (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Disabled", &nKey) && nKey == 1;
        if (!bDisabled)
        {
            BOOL bReadKey = cIni.ReadIniEntry(sKey, ".\\swkotor2.ini", "Keymapping", sAction);
            nKey = -1;
            if (bReadKey)
                nKey = sKey.AsINT() & CExoInput::INPUT_CONTROL_INDEX_MASK;
            else if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL)
            {
                (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, sLanguage, &nKey);
                if (nKey != 0)
                {
                    sKey.Format("%d", nKey);
                    cIni.WriteIniEntry(sKey, ".\\swkotor2.ini", "Keymapping", sAction);
                }
            }
            nKey2 = -1;
            sAction = CExoString("Action") + nAction + CExoString("B");
            if (cIni.ReadIniEntry(sKey, ".\\swkotor2.ini", "Keymapping", sAction))
                nKey2 = sKey.AsINT() & CExoInput::INPUT_CONTROL_INDEX_MASK;
            else if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL)
            {
                (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, sLanguage, &nKey2);
                if (nKey2 != 0)
                {
                    sKey.Format("%d", nKey2);
                    cIni.WriteIniEntry(sKey, ".\\swkotor2.ini", "Keymapping", sAction);
                }
            }
            if (nKey >= 0 && nKey2 >= 0 &&
                ((anKeysUsed[nKey] == 0 && anKeysUsed[nKey2] == 0 && nKey != nKey2) ||
                 (nKey == 0 && nKey2 == 0)))
                g_pExoInput->CreateNewEvent(nAction, CExoInput::EVENT_TYPE_PAIR,
                    CExoInput::INPUTDEVICE_KEYBOARD, nKey2, nKey);
        }
    }

    for (unsigned long nAction = INPUT_ACTION_FIRST; nAction <= INPUT_ACTION_LAST; nAction++)
    {
        sAction = CExoString("Action") + nAction;
        bool bDisabled = (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Disabled", &nKey) && nKey == 1;
        if (!bDisabled && g_pExoInput->EventExists(nAction))
        {
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICPC", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_PC);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICMiniGame", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_MINIGAME);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICPCGUI", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_PC_GUI);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICDialog", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_DIALOG);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICFreeLook", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_FREE_LOOK);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICMovie", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_MOVIE);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Repeatable", &nValue) && nValue)
            {
                if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "RepeatWait", &nRepeatWait) &&
                    (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "RepeatRate", &nRepeatRate))
                    g_pExoInput->SetEventRepeatable(nAction, nRepeatWait, nRepeatRate);
            }
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Scale", &nValue) && nValue)
            {
                if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetFLOATEntry(sAction, "ScaleMag", &fScaleMag) &&
                    (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetFLOATEntry(sAction, "ScaleExp", &fScaleExp))
                    g_pExoInput->ScaleEvent(nAction, fScaleMag, fScaleExp);
            }
        }
    }

    for (unsigned long nAction = INPUT_PAIRED_ACTION_FIRST; nAction <= INPUT_PAIRED_ACTION_LAST; nAction++)
    {
        sAction = CExoString("Action") + nAction + CExoString("A");
        bool bDisabled = (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Disabled", &nKey) && nKey == 1;
        if (!bDisabled && g_pExoInput->EventExists(nAction))
        {
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICPC", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_PC);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICMiniGame", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_MINIGAME);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICPCGUI", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_PC_GUI);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICDialog", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_DIALOG);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICFreeLook", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_FREE_LOOK);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "ICMovie", &nValue) && nValue)
                g_pExoInput->AddEvent(nAction, INPUT_CONTEXT_MOVIE);
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Repeatable", &nValue) && nValue)
            {
                if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "RepeatWait", &nRepeatWait) &&
                    (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "RepeatRate", &nRepeatRate))
                    g_pExoInput->SetEventRepeatable(nAction, nRepeatWait, nRepeatRate);
            }
            if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Scale", &nValue) && nValue)
            {
                if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetFLOATEntry(sAction, "ScaleMag", &fScaleMag) &&
                    (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetFLOATEntry(sAction, "ScaleExp", &fScaleExp))
                    g_pExoInput->ScaleEvent(nAction, fScaleMag, fScaleExp);
            }
        }
    }
}
#endif
// Dead code: not in the PC executable
static CResRef* AllocateResRefArray(int nCount)
{
    return new CResRef[nCount];
}
// PC 0x0063BE40 GOG 0x0063BD40 Xbox 0x0001C7F0
void CClientExoAppInternal::LoadItemDropSoundList()
{
    if (m_pItemDropSounds != NULL)
        return;

    C2DA* pInventorySounds = new C2DA("inventorysnds", FALSE);
    if (pInventorySounds == NULL)
        return;
    if (!pInventorySounds->Load2DArray())
        return;

    CExoString sInventorySound;
    m_pItemDropSounds = new CResRef[pInventorySounds->GetNumRows()];
    for (unsigned char nRow = 0; nRow < pInventorySounds->GetNumRows(); nRow++)
    {
        if (pInventorySounds->GetCExoStringEntry(nRow, "InventorySound",
                                               &sInventorySound))
        {
            m_pItemDropSounds[nRow] = sInventorySound.CStr();
        }
    }
    delete pInventorySounds;
}
#ifndef _XBOX
// PC 0x00640D20 GOG 0x00640BD0
void CClientExoAppInternal::UpdateSoundEngine()
{
    if (GetModule() != NULL)
    {
        CAurCamera* pCamera = m_pModule->GetCamera();
        CSWCCreature* pCreature = GetPlayerCreature();
        if (pCamera != NULL)
        {
            CSWMiniGame* pMiniGame = m_pModule->GetMiniGame();
            if (pMiniGame != NULL && pMiniGame->GetPlayer() != NULL)
            {
                Vector vPlayerPosition = pMiniGame->GetPlayer()->GetPosition();
            }
            else if (pCreature == NULL)
                goto RenderSound;

            Vector vPosition;
            Vector vDirection;
            Quaternion qOrientation;
            vPosition = pCamera->GetPosition();
            qOrientation = pCamera->GetOrientation();

            if (g_fMicPosFromCam < 0.0f)
                g_fMicPosFromCam = 0.0f;
            else if (g_fMicPosFromCam > 1.0f)
                g_fMicPosFromCam = 1.0f;

            if (pCamera != NULL)
            {
                CSWCameraOnAStick* pCameraOnAStick =
                    (CSWCameraOnAStick*)pCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK);
                if (pCameraOnAStick != NULL)
                {
                    Vector vTarget;
                    vTarget = pCameraOnAStick->GetTargetHeadPosition();
                    vPosition += g_fMicPosFromCam * (vTarget - vPosition);
                }
                else if (pCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_COMBAT) != NULL)
                {
                    CSWCCreature* pCharacter = m_pSWParty->GetCharacter(0);
                    Vector vTarget = pCharacter->m_vPosition;
                    vTarget.m_fZ += pCharacter->GetHeadHeightOffset();
                    vPosition += (vTarget - vPosition) * g_fMicPosFromCam;
                }
                else if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState &&
                         g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bComputerCameraShot)
                {
                    vPosition -= qOrientation.zdir() *
                        (1.0f * g_pAppManager->GetClientExoApp()->GetInGameGui()->m_fComputerCameraMicRange);
                }
            }

            g_pExoSound->SetListenerPosition(vPosition);
            vDirection = qOrientation.zdir();
            vDirection.m_fX *= -1.0f;
            vDirection.m_fY *= -1.0f;
            vDirection.m_fZ *= -1.0f;
            g_pExoSound->SetListenerOrientation(vDirection, qOrientation.ydir());
        }
    }
RenderSound:

    g_pExoSound->Render();
}

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::AdmitNetworkAddress(unsigned long nAddress, const CExoString& sAddress)
{
    return TRUE;
}
#endif

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::IsValidResolution(unsigned long nWidth,
                                          unsigned long nHeight)
{
    if (nWidth != VIDEO_FALLBACK_WIDTH && nWidth != VIDEO_XGA_WIDTH &&
        nWidth != VIDEO_SXGA_WIDTH && nWidth != VIDEO_UXGA_WIDTH)
        return FALSE;
    if (nHeight != VIDEO_FALLBACK_HEIGHT && nHeight != VIDEO_XGA_HEIGHT &&
        nHeight != VIDEO_SXGA_4_3_HEIGHT && nHeight != VIDEO_SXGA_HEIGHT &&
        nHeight != VIDEO_UXGA_HEIGHT)
        return FALSE;
    return TRUE;
}
#ifndef _XBOX
// PC 0x0063BFD0 GOG 0x0063BED0
BOOL CClientExoAppInternal::ReadVideoModeSettings(unsigned long* pnWidth,
                                               unsigned long* pnHeight,
                                               unsigned char* pnBitsPerPixel,
                                               unsigned long* pnRefreshRate)
{
    CExoString sValue;
    CExoIni cIni;
    BOOL bReadSettings = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini",
                                         "Graphics Options", "Width");
    *pnWidth = sValue.AsINT();
    cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "Height");
    *pnHeight = sValue.AsINT();
    *pnBitsPerPixel = VIDEO_BITS_PER_PIXEL;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "RefreshRate"))
    {
        g_nDesiredFullScreenRefreshRate = sValue.AsINT();
        *pnRefreshRate = g_nDesiredFullScreenRefreshRate;
    }
    else
    {
        *pnRefreshRate = g_nDesiredFullScreenRefreshRate;
    }

    if ((*pnWidth != VIDEO_FALLBACK_WIDTH && *pnWidth != VIDEO_XGA_WIDTH &&
         *pnWidth != VIDEO_SXGA_WIDTH && *pnWidth != VIDEO_UXGA_WIDTH) ||
        (*pnHeight != VIDEO_FALLBACK_HEIGHT && *pnHeight != VIDEO_XGA_HEIGHT &&
         *pnHeight != VIDEO_SXGA_4_3_HEIGHT && *pnHeight != VIDEO_SXGA_HEIGHT &&
         *pnHeight != VIDEO_UXGA_HEIGHT))
    {
        *pnWidth = VIDEO_FALLBACK_WIDTH;
        *pnHeight = VIDEO_FALLBACK_HEIGHT;
    }
    if (*pnBitsPerPixel != VIDEO_BITS_PER_PIXEL)
        *pnBitsPerPixel = VIDEO_BITS_PER_PIXEL;
    if (*pnRefreshRate < VIDEO_REFRESH_RATE)
        *pnRefreshRate = VIDEO_REFRESH_RATE;

    return bReadSettings;
}
#endif
void CClientExoAppInternal::StopMovie()  // PC 0x004015A0 GOG 0x004015A0
{
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CClientExoAppInternal::EndLoadBar()
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::HandleLoadBarExit(BOOL bExit)
{
}
// PC 0x00641090 GOG 0x00640F40 Xbox 0x00022330
BOOL CClientExoAppInternal::IsOnExclusionList(OBJECT_ID oidObject)
{
    if (m_pPauseExclusionList == NULL)
    {
        return TRUE;
    }

    CExoLinkedListNode* pNode = m_pPauseExclusionList->GetHeadPos();

    while (pNode != NULL)
    {
        if ((OBJECT_ID)m_pPauseExclusionList->GetAtPos(pNode) == oidObject)
        {
            return TRUE;
        }

        m_pPauseExclusionList->GetNext(pNode);
    }

    return FALSE;
}
// PC 0x00641100 GOG 0x00640FB0
void CClientExoAppInternal::SetCaptureEvents(const CExoString& sFileName)
{
    m_nCaptureEvents = 1;
    if (m_nCaptureEventPlayBack == 1)
    {
        m_nCaptureEvents = 0;
        return;
    }
    if (sFileName == "")
    {
        m_nCaptureEvents = 0;
        return;
    }
    if (m_pCaptureEventFile != NULL)
    {
        delete m_pCaptureEventFile;
        m_pCaptureEventFile = NULL;
    }
    CExoString sPath;
    sPath.Format("HD0:%s", sFileName.CStr());
    m_pCaptureEventFile = new CExoFile(sPath, RESTYPE_TXT, "wb");
    if (m_pCaptureEventFile != NULL)
    {
        if (m_pCaptureEventFile->FileOpened())
        {
            unsigned long nTime = (unsigned long)(
                g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
            CExoString sEvent;
            sEvent.Format("Start: %d\n", nTime);
            m_pCaptureEventFile->Write(sEvent);
        }
        else
        {
            delete m_pCaptureEventFile;
            m_pCaptureEventFile = NULL;
        }
    }
}
// PC 0x006412F0 GOG 0x006411A0
void CClientExoAppInternal::SetCaptureEventPlayBack(const CExoString& sFileName)
{
    m_nCaptureEventPlayBack = 1;
    if (m_nCaptureEvents == 1)
    {
        m_nCaptureEventPlayBack = 0;
        return;
    }
    if (m_pCaptureEventFile != NULL)
    {
        delete m_pCaptureEventFile;
        m_pCaptureEventFile = NULL;
        while (m_lstPlayBackEvents.GetHeadPos() != NULL)
            m_lstPlayBackEvents.RemoveTail();
    }
    CExoString sPath;
    sPath.Format("HD0:%s", sFileName.CStr());
    m_pCaptureEventFile = new CExoFile(sPath, RESTYPE_TXT, "rb");
    if (m_pCaptureEventFile != NULL)
    {
        if (m_pCaptureEventFile->FileOpened())
        {
            ReadPlayBackInputEvents();
            g_pAppManager->GetClientExoApp()->GetWorldTimer()->SetFixedSnapshotRate(
                TRUE, m_nCaptureEventPlayBackRate);
        }
        else
        {
            delete m_pCaptureEventFile;
            m_pCaptureEventFile = NULL;
        }
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
unsigned long CClientExoAppInternal::GetNearestVideoMode(unsigned long nWidth, unsigned long nHeight,
                                                         unsigned char nBitsPerPixel,
                                                         unsigned long nRefreshRate)
{
    if (nWidth == 0)
        nWidth = g_nScreenWidth;
    if (nHeight == 0)
        nHeight = g_nScreenHeight;
    if (nBitsPerPixel == 0)
        nBitsPerPixel = g_nBitsPerPixel;
    if (nRefreshRate == 0)
        nRefreshRate = g_nDesiredFullScreenRefreshRate;
    DWORD nNearestMode = CAuroraInterface::GetNearestVideoMode(nWidth, nHeight, nBitsPerPixel, nRefreshRate);
    DEVMODE cDevMode;
    memset(&cDevMode, 0, sizeof(cDevMode));
    cDevMode.dmSize = sizeof(cDevMode);
    if (!EnumDisplaySettings(NULL, nNearestMode, &cDevMode))
    {
        return -1;
    }
    if (cDevMode.dmBitsPerPel != nBitsPerPixel)
    {
        return -1;
    }
    return nNearestMode;
}

// Dead code: not in the PC executable
unsigned long CClientExoAppInternal::GetVideoMode(unsigned long nWidth, unsigned long nHeight,
                                                  unsigned char nBitsPerPixel,
                                                  unsigned long nRefreshRate)
{
    return CAuroraInterface::GetExactVideoMode(nWidth, nHeight, nBitsPerPixel, nRefreshRate);
}
#endif

#ifdef _XBOX

void CClientExoAppInternal::ReadAndSetVideoMode(BOOL bStartup, BOOL bFullScreen)  // Xbox 0x000223A0
{
    CExoString sValue;
    CExoIni cIni;

    cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options", "Width");
    unsigned long nWidth = sValue.AsINT();
    cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options", "Height");
    unsigned long nHeight = sValue.AsINT();
    cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options", "BitsPerPixels");
    unsigned char nBitsPerPixel = sValue.AsINT();
    cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options", "RefreshRate");
    unsigned long nRefreshRate = sValue.AsINT();

    BOOL bFound = cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "NumDynamicLights");
    if (!bFound)
    {
        sValue.Format("%d", VIDEO_DEFAULT_DYNAMIC_LIGHTS);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "NumDynamicLights");
    }

    m_pClientOptions->SetFullScreenEnabled(bFullScreen);
    CAuroraInterface::GetExactVideoMode(nWidth, nHeight, nBitsPerPixel, nRefreshRate);
}
#else
void CClientExoAppInternal::ReadAndSetVideoMode(BOOL bStartup, BOOL bFullScreen)  // PC 0x00641490 GOG 0x00641340
{
    unsigned long nWidth = 0;
    unsigned long nHeight = 0;
    unsigned long nRefreshRate = 0;
    unsigned char nBitsPerPixel = 0;
    CExoString sValue;
    CExoIni cIni;
    BOOL bReadSettings = ReadVideoModeSettings(&nWidth, &nHeight,
                                             &nBitsPerPixel, &nRefreshRate);
    m_pClientOptions->SetFullScreenEnabled(bFullScreen);
    if (bStartup)
    {
        nWidth = VIDEO_STARTUP_WIDTH;
        nHeight = VIDEO_STARTUP_HEIGHT;
        nBitsPerPixel = VIDEO_BITS_PER_PIXEL;
        g_fullScreenDesired = 1;
    }
    unsigned long nVideoMode = CAuroraInterface::GetExactVideoMode(
        nWidth, nHeight, nBitsPerPixel, nRefreshRate);
    if ((!bReadSettings && !bStartup) || nVideoMode == -1)
    {
        nVideoMode = GetNearestVideoMode(VIDEO_FALLBACK_WIDTH, VIDEO_FALLBACK_HEIGHT,
                                         VIDEO_BITS_PER_PIXEL, VIDEO_REFRESH_RATE);
    }
    if (bFullScreen)
        SetVideoMode(nVideoMode, VIDEO_MODE_FULLSCREEN);
    else
        SetVideoMode(nVideoMode, VIDEO_MODE_WINDOWED);
    if (bStartup)
    {
        ReadVideoModeSettings(&nWidth, &nHeight, &nBitsPerPixel, &nRefreshRate);
        g_nScreenWidth = nWidth;
        g_nScreenHeight = nHeight;
        g_nBitsPerPixel = nBitsPerPixel;
    }
}
#endif
#ifndef _XBOX
void CClientExoAppInternal::StopServices()  // PC 0x00650110 GOG 0x0064FFC0
{
#ifndef _XBOX
    UnloadSuperModelSet();
    ShutDownMoviePlayer();
#endif
    if (m_pSWGuiManager->PanelExists(m_pMainMenu))
        delete m_pMainMenu;
    m_pMainMenu = NULL;
    if (m_pStartupPanel != NULL)
    {
        delete m_pStartupPanel;
        m_pStartupPanel = NULL;
    }
    if (m_pSoundSetList != NULL)
    {
        delete m_pSoundSetList;
        m_pSoundSetList = NULL;
    }
    if (m_pItemDropSounds != NULL)
    {
        delete m_pItemDropSounds;
        m_pItemDropSounds = NULL;
    }
    if (m_pModule != NULL)
    {
        delete m_pModule;
        m_pModule = NULL;
    }
    if (m_pGameObjectArray != NULL)
    {
        delete m_pGameObjectArray;
        m_pGameObjectArray = NULL;
    }
    DestroyWorldJournal();
    if (m_pImeUI != NULL)
    {
        delete m_pImeUI;
        m_pImeUI = NULL;
    }
    if (m_pGuiInGame != NULL)
    {
        m_pGuiInGame->ShutDown();
        delete m_pGuiInGame;
        m_pGuiInGame = NULL;
    }
    if (m_pSWGuiManager != NULL)
    {
        delete m_pSWGuiManager;
        m_pSWGuiManager = NULL;
    }
    if (m_pClientAIMaster != NULL)
    {
        delete m_pClientAIMaster;
        m_pClientAIMaster = NULL;
    }
    while (m_lstPlayerList.m_pcExoLinkedListInternal->m_pHead != NULL)
    {
        CSWCPlayer* pPlayer = m_lstPlayerList.RemoveHead();
        if (pPlayer != NULL)
            delete pPlayer;
    }
    if (m_pServerInfo != NULL)
    {
        delete m_pServerInfo;
        m_pServerInfo = NULL;
    }
    if (m_pNetLayer != NULL)
    {
        m_pNetLayer->ShutDown();
        delete m_pNetLayer;
        m_pNetLayer = NULL;
    }
    if (g_pExoInput != NULL)
    {
        delete g_pExoInput;
        g_pExoInput = NULL;
    }
    if (m_pMenuMusic != NULL)
    {
        delete m_pMenuMusic;
        m_pMenuMusic = NULL;
    }
    if (m_pLoadMusic != NULL)
    {
        delete m_pLoadMusic;
        m_pLoadMusic = NULL;
    }
    if (g_pExoSound != NULL)
    {
        delete g_pExoSound;
        g_pExoSound = NULL;
    }
    if (m_pSWCMessage != NULL)
    {
        delete m_pSWCMessage;
        m_pSWCMessage = NULL;
    }
    if (g_pTlkTable != NULL)
    {
        delete g_pTlkTable;
        g_pTlkTable = NULL;
    }
    if (m_pSoundSetList != NULL)
    {
        delete m_pSoundSetList;
        m_pSoundSetList = NULL;
    }
    if (g_pAuroraInterface != NULL)
    {
        delete g_pAuroraInterface;
        g_pAuroraInterface = NULL;
    }
    if (g_pAurora != NULL)
    {
        DestroyCAurora();
        g_pAurora = NULL;
    }
    if (g_pExoResMan != NULL)
    {
        g_pExoResMan->RemoveResourceDirectory("PORTRAITS:");
        g_pExoResMan->RemoveResourceDirectory("SERVERVAULT:");
        g_pExoResMan->RemoveFixedKeyTableFile("HD0:CHITIN");
        g_pExoResMan->RemoveResourceDirectory("OVERRIDE:");
        g_pExoResMan->RemoveResourceDirectory("HD0:MOVIES");
        g_pExoResMan->RemoveResourceDirectory("HD0:STREAMMUSIC");
        g_pExoResMan->RemoveResourceDirectory("HD0:STREAMVOICE");
        g_pExoResMan->RemoveResourceDirectory("TEMPCLIENT:");
        if (g_pExoResMan->Exists("GLOBAL", RESTYPE_RIM))
            g_pExoResMan->RemoveResourceImageFile("RIMS:GLOBAL");
        g_pExoResMan->RemoveResourceDirectory("RIMS:");
        if (g_pExoResMan != NULL)
        {
            delete g_pExoResMan;
            g_pExoResMan = NULL;
        }
    }
    if (m_pWorldTimer != NULL)
    {
        delete m_pWorldTimer;
        m_pWorldTimer = NULL;
    }
    if (m_pCombatTimer != NULL)
    {
        delete m_pCombatTimer;
        m_pCombatTimer = NULL;
    }
    if (m_pPauseTimer != NULL)
    {
        delete m_pPauseTimer;
        m_pPauseTimer = NULL;
    }
    if (m_pAnimationTimer != NULL)
    {
        delete m_pAnimationTimer;
        m_pAnimationTimer = NULL;
    }
    if (CLIENTEXOAPPINTERNAL_DEBUG)
    {
        delete m_pPauseExclusionList;
        m_pPauseExclusionList = NULL;
    }
    if (m_pClientOptions != NULL)
    {
        delete m_pClientOptions;
        m_pClientOptions = NULL;
    }
    if (m_pClientMsgSysAdmin != NULL)
    {
        delete m_pClientMsgSysAdmin;
        m_pClientMsgSysAdmin = NULL;
    }
    if (m_pPlayerControl != NULL)
        delete m_pPlayerControl;
#ifdef _XBOX
    if (m_pMoviePlayer != NULL)
    {
        delete m_pMoviePlayer;
        m_pMoviePlayer = NULL;
    }
#endif
    DestroyQuestJournal();
    if (m_pCharacterFile != NULL)
    {
        delete[] m_pCharacterFile;
        m_pCharacterFile = NULL;
    }
    m_nCharacterFileSize = 0;
    m_bCharacterFileSubDir = FALSE;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::ResetCharacterFile()
{
    if (m_pCharacterFile != NULL)
    {
        delete[] m_pCharacterFile;
        m_pCharacterFile = NULL;
    }
    m_nCharacterFileSize = 0;
    m_bCharacterFileSubDir = FALSE;
}
#endif

// PC 0x00641650 GOG 0x00641500 Xbox 0x000226D0
CSWCPlayer* CClientExoAppInternal::GetPlayerByPlayerID(unsigned long nPlayerId)
{
    CExoLinkedListNode* pNode = m_lstPlayerList.GetHeadPos();
    void* pData = m_lstPlayerList.GetHead();
    CSWCPlayer* pPlayer = (CSWCPlayer*)pData;

    while (pPlayer != NULL)
    {
        if (pPlayer->m_nPlayerId == nPlayerId)
        {
            return pPlayer;
        }

        pPlayer = m_lstPlayerList.GetNext(pNode);
    }

    return NULL;
}

// Dead code: not in the PC executable
CSWCPlayer* CClientExoAppInternal::GetPlayerByPlayerName(const CExoString& sPlayerName)
{
    CExoLinkedListNode* pNode = m_lstPlayerList.GetHeadPos();
    void* pData = m_lstPlayerList.GetHead();
    CSWCPlayer* pPlayer = (CSWCPlayer*)pData;

    while (pPlayer != NULL)
    {
        if (pPlayer->m_sPlayerName == sPlayerName)
        {
            return pPlayer;
        }

        pPlayer = m_lstPlayerList.GetNext(pNode);
    }

    return NULL;
}
CSWCPlayer* CClientExoAppInternal::GetPlayerByGameObjectID(OBJECT_ID oidObject)  // PC 0x00641690 GOG 0x00641540 Xbox 0x00022710
{
    CExoLinkedListNode* pNode = m_lstPlayerList.GetHeadPos();
    void* pData = m_lstPlayerList.GetHead();
    CSWCPlayer* pPlayer = (CSWCPlayer*)pData;

    while (pPlayer != NULL)
    {
        if (pPlayer->m_oidControlledObject == oidObject)
        {
            return pPlayer;
        }

        pPlayer = m_lstPlayerList.GetNext(pNode);
    }

    return NULL;
}

// Dead code: not in the PC executable
CSWCStore* CClientExoAppInternal::GetStoreByGameObjectID(OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_STORE)
    {
        return pObject->AsSWCStore();
    }

    return NULL;
}
// PC 0x006416D0 GOG 0x00641580 Xbox 0x00022750
void CClientExoAppInternal::AttachPlayerGameObjectToArea()
{
    CSWCCreature* pCreature = GetPlayerCreature();
    if (pCreature != NULL)
    {
        CSWCModule* pModule = m_pModule;
        pCreature->AttachToScene(pModule->m_pArea->m_pScene);
        if (enablemodelrequest)
        {
            if (pCreature->m_nCameraFollowDelay > 0)
            {
                pCreature->m_bCameraFollowPending = TRUE;
                pCreature->m_bCameraFollowSnap = TRUE;
            }
        }
        else
        {
            OBJECT_ID nId = pCreature->m_nId;
            m_pModule->SetCameraFollow(nId, TRUE);
        }

        if (m_pPlayerControl != NULL)
        {
            m_pPlayerControl->SetPlayer(pCreature->GetId());
            m_pPlayerControl->SetCamera(m_pModule->GetCamera());
        }
        else
        {
            m_pPlayerControl = new CSWPlayerControlCamRelative(
                pCreature->GetObjectId(), m_pModule->GetCamera());
        }
    }
}
#ifndef _XBOX
// PC 0x006417F0 GOG 0x006416A0
void CClientExoAppInternal::UpdateCamera(float fDeltaTime)
{
    if (m_pModule == NULL)
        return;

    float fTimeStep = (float)(__int64)g_pAppManager->GetClientExoApp()
                         ->GetPauseTimer()->GetSnapshotTimeDifference() /
                     1000000.0f;
    bool bKeepHistory = g_bKeepHistory;
    g_bKeepHistory = false;
    CAurCamera* pCamera = m_pModule->GetCamera();
    float fMouseSensitivity =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->GetMouseSenSetting();
    float fMouseX = 0.0f;
    float fMouseY = 0.0f;
#ifndef _XBOX
    g_pExoInput->GetMouseDelta(&fMouseX, &fMouseY);
#endif
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bReverseIngame)
        fMouseY *= -1.0f;

    float fTurn = min(1.0f, max(-1.0f, g_pExoInput->PollInput(INPUT_EVENT_CAMERA_ROTATE, INPUT_CLASS_GAME)));
    int nWidth = g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth;
    int nBorder = max(CAMERA_EDGE_MIN_PIXELS,
                      (int)(nWidth * ScreenFramePercentage));
#ifndef _XBOX
    BOOL bLeft = g_pGuiMan->m_nMouseX <= nBorder;
    BOOL bRight = g_pGuiMan->m_nMouseX >= nWidth - nBorder;
    int nHeight = g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight;
    int nBorderY = max(CAMERA_EDGE_MIN_PIXELS,
                       (int)(nHeight * ScreenFramePercentage));
    BOOL bTop = g_pGuiMan->m_nMouseY <= nBorderY;
    BOOL bBottom = g_pGuiMan->m_nMouseY >= nHeight - nBorderY;
#endif
    BOOL bMouseTurn = g_bMouseCameraRotateToggle;
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMouseLook)
        bMouseTurn = (bMouseTurn == FALSE);

    if (fTurn != 0.0f)
        m_pModule->AcclTurnCamera((CameraHorzAxisFlip ? 1 : -1) * (0.0f - fTurn),
                                 fDeltaTime);
#ifndef _XBOX
    else if ((bLeft || bRight || bTop || bBottom) && !bMouseTurn &&
             g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                 CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
    {
        if (bLeft || bRight)
            m_pModule->AcclTurnCamera((bLeft ? 1 : -1) *
                                     (CameraHorzAxisFlip ? 1 : -1), fDeltaTime);
        if (bTop || bBottom)
            m_pModule->AcclTiltCamera((bTop ? 1 : -1) *
                                     (CameraVertAxisFlip ? 1 : -1));
    }
#endif
    else if (!bMouseTurn &&
             g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                 CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
        m_pModule->TurnCamera(0.0f, fDeltaTime);
    else
    {
        m_pModule->TurnCamera((CameraHorzAxisFlip ? 1 : -1) *
                             (fMouseX * fMouseSensitivity), fDeltaTime);
        int nFlip = CameraHorzAxisFlip ? 1 : -1;
        m_pModule->TiltCamera(nFlip * (fMouseY * fMouseSensitivity * 0.1f));
    }

    if (m_fCameraZoom != 0.0f)
    {
        CSWCModule* pModule = m_pModule;
        pModule->m_bCameraZoomChanged = TRUE;
    }
    if (pCamera != NULL)
    {
        float fExpansion = pCamera->GetDist() * 2.0f / 150.0f;
        g_HitCheckBoxExpansion.m_fX = fExpansion;
        g_HitCheckBoxExpansion.m_fY = fExpansion;
        g_HitCheckBoxExpansion.m_fZ = fExpansion;
    }
    Vector vPosition = pCamera->GetPosition();
    Vector vScroll;
    if (m_nCameraScrollX != 0)
        vScroll.m_fX = m_nCameraScrollX * pCamera->MouseDir(CAMERA_SCROLL_PIXELS, 0).m_fX;
    if (m_nCameraScrollY != 0)
        vScroll.m_fY = m_nCameraScrollY * pCamera->MouseDir(0, CAMERA_SCROLL_PIXELS).m_fY;
    m_pModule->ScrollCamera(vScroll);
    g_bKeepHistory = bKeepHistory;

    GetPlayerCreature();
    m_pModule->UpdateCameraBumpAndShake(fTimeStep);
    if (m_nCombatMode == 0)
        m_pModule->UpdateCameraFollow(fTimeStep);
    m_fCameraZoom = m_pModule->UpdateCameraCollision(fTimeStep, m_fCameraZoom);
    if (fabs(m_fCameraZoom) > CLIENT_CAMERA_ZOOM_THRESHOLD)
        m_pModule->ZoomCamera(m_fCameraZoom);

    if (g_pAppManager->GetClientExoApp()->GetCaptureEvents() == CAPTURE_EVENTS_RECORD &&
        m_pModule->m_bCameraMoved == TRUE)
    {
        float fDistance = pCamera->GetDist();
        float fPitch = pCamera->GetPitch();
        float fYaw = pCamera->GetYaw();
        CExoString sEvent;
        sEvent.Format("%d %c %f %f %f\n",
            (unsigned int)(g_pAppManager->GetClientExoApp()->GetWorldTimer()
                               ->GetSnapshotTime() / 1000),
            CPlayBackEventNode::CAMERA, fDistance, fPitch, fYaw);
        g_pAppManager->GetClientExoApp()->GetCaptureEventFile()->Write(sEvent);
        CSWCModule* pModule = m_pModule;
        pModule->m_bCameraMoved = FALSE;
    }
    m_fCameraZoom = 0.0f;
    m_fCameraYawDelta = 0.0f;
    m_fCameraPitchDelta = 0.0f;
    m_pModule->m_bCameraMoved = FALSE;
}
#endif
void CClientExoAppInternal::AddObjectToHitcheckIgnoreList(  // PC 0x00641E20 GOG 0x00641CD0 Xbox 0x00022BD0
    OBJECT_ID oidObject)
{
    CExoLinkedListNode* pNode = m_lstHitcheckIgnoreList.GetHeadPos();
    OBJECT_ID* pOid = m_lstHitcheckIgnoreList.GetHead();

    while (pNode != NULL)
    {
        if (pOid != NULL && *pOid == oidObject)
        {
            return;
        }

        pOid = m_lstHitcheckIgnoreList.GetNext(pNode);
    }

    OBJECT_ID* pNew = new OBJECT_ID;
    *pNew = oidObject;
    m_lstHitcheckIgnoreList.AddTail(pNew);
}
// PC 0x00641E80 GOG 0x00641D30 Xbox 0x00022C30
void CClientExoAppInternal::RemoveObjectFromHitcheckIgnoreList(
    OBJECT_ID oidObject)
{
    CExoLinkedListNode* pNode = m_lstHitcheckIgnoreList.GetHeadPos();
    OBJECT_ID* pOid = m_lstHitcheckIgnoreList.GetHead();

    while (pNode != NULL)
    {
        if (pOid != NULL && *pOid == oidObject)
        {
            m_lstHitcheckIgnoreList.m_pcExoLinkedListInternal->Remove(pNode);
            delete pOid;
            return;
        }

        pOid = m_lstHitcheckIgnoreList.GetNext(pNode);
    }
}
// PC 0x00643990 GOG 0x00643840 Xbox 0x00024130
void CClientExoAppInternal::ClearPauseExclusionList()
{
    while (m_pPauseExclusionList->GetHead() != NULL)
    {
        OBJECT_ID oidObject = (OBJECT_ID)m_pPauseExclusionList->RemoveHead();
        CGameObject* pObject;
        m_pGameObjectArray->GetGameObject(oidObject, &pObject);
        if (pObject != NULL)
        {
            unsigned long nDay;
            unsigned long nTime;
            GetActiveTimer(pObject->GetId())->GetWorldTime(&nDay, &nTime);
            pObject->ResetUpdateTimes(nDay, nTime);
            pObject->AsSWCObject()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)
                ->DisableForceAnimations();
        }
    }
}
// PC 0x00643A80 GOG 0x00643930 Xbox 0x00024220
void CClientExoAppInternal::AddToPauseExclusionList(OBJECT_ID oidObject)
{
    CGameObject* pObject;
    m_pGameObjectArray->GetGameObject(oidObject, &pObject);

    if (pObject != NULL)
    {
        pObject->AsSWCObject()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)
            ->EnableForceAnimations();
        m_pPauseExclusionList->AddTail((OBJECT_ID*)oidObject);

        unsigned long nDay;
        unsigned long nTime;
        OBJECT_ID oidTimerObject = pObject->GetId();
        GetActiveTimer(oidTimerObject)->GetWorldTime(&nDay, &nTime);
        ((CSWCObject*)pObject)->ResetUpdateTimes(nDay, nTime);
    }
}

// PC 0x00643B10 GOG 0x006439C0 Xbox 0x000242B0
void CClientExoAppInternal::SetPauseState(unsigned char nPauseState, BOOL bPause,
                                        CExoLinkedList<OBJECT_ID>* pExclusionList)
{
    CWorldTimer* pTimer;
    if (GetPauseState(nPauseState) != bPause)
    {
        if (bPause == TRUE)
        {
            m_PauseState.m_nPauseState |= nPauseState;
            m_pWorldTimer->PauseWorldTimer();
            m_pWorldTimer->SetSnapshotTime();
            m_pWorldTimer->SetSnapshotTime();
            if (GetActivePauseState() == PAUSE_STATE_COMBAT)
            {
                m_pCombatTimer->PauseWorldTimer();
                m_pCombatTimer->SetSnapshotTime();
                m_pCombatTimer->SetSnapshotTime();
            }
            if (g_pAppManager->GetClientExoApp()->GetModule())
            {
                CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
                if (pModule->m_pArea && pModule->m_pArea->m_pScene)
                    pModule->m_pArea->m_pScene->DisableAnimations();
            }
        }
        else
        {
            m_PauseState.m_nPauseState &= ~nPauseState;
            if (nPauseState == PAUSE_TYPE_COMBAT_MASK)
            {
                m_pPauseTimer->PauseWorldTimer();
                m_pAnimationTimer->PauseWorldTimer();
                m_pPauseTimer->ResetTimer(m_pCombatTimer);
                m_pAnimationTimer->ResetTimer(m_pCombatTimer);
                m_pPauseTimer->SetSnapshotTime();
                m_pAnimationTimer->SetSnapshotTime();
                m_pCombatTimer->SetSnapshotTime();
                pTimer = m_pPauseTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pAnimationTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pCombatTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                if (GetActivePauseState() != PAUSE_STATE_PAUSED)
                {
                    m_pWorldTimer->SetSnapshotTime();
                    pTimer = m_pWorldTimer;
                    pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                    m_pWorldTimer->UnpauseWorldTimer();
                    if (m_pModule && m_pModule->m_pArea && m_pModule->m_pArea->m_pScene)
                        m_pModule->m_pArea->m_pScene->EnableAnimations();
                }
                m_pCombatTimer->UnpauseWorldTimer();
                m_pPauseTimer->UnpauseWorldTimer();
                m_pAnimationTimer->UnpauseWorldTimer();
            }
            else if (nPauseState == PAUSE_TYPE_PAUSED_MASK)
            {
                m_pCombatTimer->PauseWorldTimer();
                m_pPauseTimer->PauseWorldTimer();
                m_pAnimationTimer->PauseWorldTimer();
                m_pCombatTimer->ResetTimer(m_pWorldTimer);
                m_pPauseTimer->ResetTimer(m_pWorldTimer);
                m_pAnimationTimer->PauseWorldTimer();
                m_pWorldTimer->SetSnapshotTime();
                m_pCombatTimer->SetSnapshotTime();
                m_pPauseTimer->SetSnapshotTime();
                m_pAnimationTimer->SetSnapshotTime();
                pTimer = m_pPauseTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pAnimationTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pCombatTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pWorldTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                m_pWorldTimer->UnpauseWorldTimer();
                m_pCombatTimer->UnpauseWorldTimer();
                m_pPauseTimer->UnpauseWorldTimer();
                m_pAnimationTimer->UnpauseWorldTimer();
                if (m_pModule && m_pModule->m_pArea && m_pModule->m_pArea->m_pScene)
                    m_pModule->m_pArea->m_pScene->EnableAnimations();
            }
        }
        ClearPauseExclusionList();
        if (pExclusionList)
        {
            CExoLinkedListNode* pNode = pExclusionList->GetHeadPos();
            while (pNode)
            {
                AddToPauseExclusionList((OBJECT_ID)pExclusionList->GetAtPos(pNode));
                pExclusionList->GetNext(pNode);
            }
            delete pExclusionList;
        }
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::ReprocessExclusionList()
{
    CExoLinkedListNode* pNode = m_pPauseExclusionList->GetHeadPos();

    while (pNode != NULL)
    {
        OBJECT_ID oidObject = (OBJECT_ID)m_pPauseExclusionList->GetAtPos(pNode);
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        GetActiveTimer(oidObject)->GetWorldTime(&nCalendarDay, &nTimeOfDay);

        CGameObject* pObject;
        m_pGameObjectArray->GetGameObject(oidObject, &pObject);
        pObject->ResetUpdateTimes(nCalendarDay, nTimeOfDay);

        m_pPauseExclusionList->GetNext(pNode);
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::CleanUpModuleServices()
{
    m_pWalkToRingVFX = NULL;
    if (m_pWorldJournal != NULL)
        m_pWorldJournal->DeleteAllEntries();
    if (m_pQuestJournal != NULL)
        m_pQuestJournal->ClearAll();
    if (m_pGuiInGame != NULL)
        m_pGuiInGame->ShutDown();
    if (m_pPlayerControl != NULL)
        m_pPlayerControl->Initialize();
}
// PC 0x00643E00 GOG 0x00643CB0 Xbox 0x000245A0
void CClientExoAppInternal::UnloadModule()
{
    SetClearColor("0 0 0");
    m_nPlayerCreatureId = CGameObjectArray::INVALIDOBJID;
    if (m_pSWParty != NULL)
        m_pSWParty->AddCharacter(m_nPlayerCreatureId);

    SetPausedByCombat(FALSE, 0, FALSE);
    SetPauseState(PAUSE_STATE_COMBAT, FALSE, NULL);
    SetPauseState(PAUSE_STATE_PAUSED, FALSE, NULL);
    ClearPauseExclusionList();
    if (m_pModule != NULL)
    {
        delete m_pModule;
        m_pModule = NULL;
        g_pAppManager->GetObjectTableManager(0)->RemovePlayer(0);
        delete m_pGameObjectArray;
        CleanUpModuleServices();
        m_pGameObjectArray = new CGameObjectArray(TRUE);
        g_pAppManager->GetClientExoApp()->SetAreaNotReadyToDisplay(TRUE);
        m_fEnemyAutoPauseDelay = 0.0f;
        m_fEnemyAutoPauseTimer = 0.0f;
        m_fCombatAutoPauseTimer = 0.0f;
        m_fMineSightedTime = 0;
        m_nDelayedAutoPauseType = AUTO_PAUSE_TYPE_UNSET;
#ifdef _XBOX
        m_PauseFlags.m_Bits.m_bAutoPaused = 0;
#else
        m_AutoPauseFlags.m_Bits.m_bAutoPaused = 0;
#endif
        m_bEnemySighted = FALSE;
        m_bMineSighted = FALSE;
        m_nCombatMode = 0;
    }
}
// PC 0x00643FE0 GOG 0x00643E90 Xbox 0x00024710
int CClientExoAppInternal::Uninitialize()
{
    CSWCVisualEffect::UnloadCachedVFX();
    m_pWalkToRingVFX = NULL;

    while (m_lstPlayerAnimations.m_pcExoLinkedListInternal->m_pHead != NULL)
    {
        CQueuedAnim* pAnimation = (CQueuedAnim*)m_lstPlayerAnimations.RemoveHead();
        if (pAnimation != NULL)
        {
            delete pAnimation;
        }
    }

    EmptyHitcheckIgnoreList();

    if (g_pDialogIconModel != NULL)
    {
        delete g_pDialogIconModel;
        g_pDialogIconModel = NULL;
    }
    if (g_pGroundRing != NULL)
    {
        delete g_pGroundRing;
        g_pGroundRing = NULL;
    }
    if (g_pRules != NULL)
    {
        delete g_pRules;
        g_pRules = NULL;
    }
    if (m_pGuiLoadScreen != NULL)
    {
        delete m_pGuiLoadScreen;
        m_pGuiLoadScreen = NULL;
    }
    if (m_pLegalScreen != NULL)
    {
        delete m_pLegalScreen;
        m_pLegalScreen = NULL;
    }

    return SetTexturePack(0xFF, TRUE);
}
// PC 0x00641EF0 GOG 0x00641DA0 Xbox 0x00022CA0
void CClientExoAppInternal::EmptyHitcheckIgnoreList()
{

    while (m_lstHitcheckIgnoreList.GetHeadPos() != NULL)
    {
        OBJECT_ID* pOid = m_lstHitcheckIgnoreList.RemoveHead();

        if (pOid != NULL)
        {
            delete pOid;
        }
    }
}

#ifndef _XBOX
BOOL CClientExoAppInternal::StartServices(BOOL bPlayLoadMusic,  // PC 0x006440C0 GOG 0x00643F70
                                        const CExoString& sModule,
                                        const CExoString& sLoadMusic,
                                        const CExoString& sLoadScreen,
                                        unsigned long nPlayerId)
{
    CExoIni cIni;
    CExoString sValue;
    CExoString sDialogFile;

    m_pClientMsgSysAdmin = new CClientMsgSysAdmin;
    m_pWorldTimer = new CWorldTimer;
    m_pCombatTimer = new CWorldTimer;
    m_pPauseTimer = new CWorldTimer;
    m_pAnimationTimer = new CWorldTimer;
    m_pGameObjectArray = new CGameObjectArray(TRUE);
    g_pExoResMan = new CExoResMan;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "AllowWindowedMode"))
        g_bAllowWindowedMode = sValue.AsINT() != 0;
    g_pAurora = NewCAurora();
    CreateWorldJournal();
    m_pNetLayer = new CNetLayer;
    if (m_pServerInfo == NULL)
        m_pServerInfo = new CServerInfo;
    m_pSWCMessage = new CSWCMessage;
    m_pClientAIMaster = new CClientAIMaster;
    m_pClientAIMaster->SetExoAppInternal(this);

    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "EnableReleaseLogging"))
        g_pExoBase->m_pcExoDebug->SetEnabled(sValue.AsINT() != 0);
    g_bExtendedResourceTracking = false;
    g_pExoBase->m_pcExoDebug->OpenLogFiles("swc");

    g_pExoResMan->AddResourceDirectory("TEMPCLIENT:");
    g_pExoResMan->AddResourceDirectory("OVERRIDE:");
    g_pSWTlkTable = new CSWTlkTable;
    g_pTlkTable = g_pSWTlkTable;
    if (!bPlayLoadMusic)
    {
        g_pExoResMan->CacheResource("HD0:DATAXBOX\\templates", RESTYPE_BIF);
        g_pExoResMan->CacheResource("HD0:DATAXBOX\\gui", RESTYPE_BIF);
    }
    g_pExoResMan->AddFixedKeyTableFile("HD0:CHITIN");
    g_pExoResMan->AddResourceDirectory("RIMS:");
    g_pAuroraInterface = new CAuroraInterface;
    g_pExoResMan->AddEncapsulatedResourceFile("HD0:patch", 1);
    InitializeSoundOptions();
    g_pExoResMan->AddResourceDirectory("HD0:MOVIES");
    if (g_pExoResMan->Exists("GLOBAL", RESTYPE_RIM))
        g_pExoResMan->AddResourceImageFile("RIMS:GLOBAL");

    if (bPlayLoadMusic)
    {
        m_sLoadMusic = sLoadMusic;
        StartLoadMusic();
    }
    sDialogFile = g_pExoResMan->CacheResource("HD0:DIALOG", RESTYPE_TLK);
    g_pTlkTable->OpenFile(sDialogFile);
    AddDownloadedResources();
    m_pNetLayer->Initialize(g_pAppManager->GetClientExoApp());
    srand(GetTickCount());
    m_pModule = new CSWCModule;
    if (m_pModule != NULL)
    {
        BOOL bTextureQuality = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini",
                                               "Graphics Options", "Texture Quality");
        int nTextureQuality = sValue.AsINT();
        if (bTextureQuality && nTextureQuality < CClientOptions::TEXTURE_QUALITY_COUNT)
            SetTexturePack(nTextureQuality, FALSE);
        else
            SetTexturePack(0, TRUE);

        WIN32_FIND_DATA cFindData;
        memset(&cFindData, 0, sizeof(cFindData));
        HANDLE hFind = FindFirstFile("d:\\guilocal.erf", &cFindData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            g_pExoResMan->AddEncapsulatedResourceFile(
                g_pExoResMan->CacheResource("HD0:guilocal", RESTYPE_ERF), 2);
        }
        FindClose(hFind);

        BOOL bFullScreen;
        if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "FullScreen"))
            bFullScreen = sValue.AsINT();
        else
        {
            bFullScreen = FALSE;
            sValue.Format("%d", bFullScreen);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "FullScreen");
        }
        if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "Disable Movies"))
            m_bMovieDisabled = sValue.AsINT();
        else
            m_bMovieDisabled = FALSE;
        m_bSkipIntro = FALSE;
        BOOL bPlayMovies = m_bMovieDisabled == FALSE;
        m_pClientOptions->SetDefaultOptions();
        LoadOptions(FALSE);
        ReadAndSetVideoMode(bPlayMovies && bFullScreen, bFullScreen);

        BOOL bReadEntry = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "V-Sync");
        if (bReadEntry &&
            g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetVSync(sValue.AsINT());
        bReadEntry = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "Anisotropy");
        if (bReadEntry &&
            g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetAnisotropy(sValue.AsINT());
        bReadEntry = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "Anti Aliasing");
        if (bReadEntry &&
            g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetAntiAlias(sValue.AsINT());
            if (sValue.AsINT() > 0 && (!bPlayMovies || !bFullScreen))
                ReInitAurora(g_nScreenWidth, g_nScreenHeight, g_nBitsPerPixel,
                             g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bFullScreen, TRUE);
        }
        m_sClientName = g_pTlkTable->GetSimpleString(0);
        m_nClientLanguage = g_pTlkTable->GetLanguageVersion();
        if (m_nClientLanguage == CTlkTable::LANGUAGE_POLISH)
            setlocale(LC_CTYPE, "Polish_Poland.1250");
        if (m_nClientLanguage >= CTlkTable::LANGUAGE_ASIAN_START)
        {
            m_bClientImeUI = TRUE;
            m_pImeUI = new CExoImeUI;
        }
        CreateQuestJournal();
        m_pSoundSetList = new CSoundSetList;
        LoadItemDropSoundList();
        InitializeClientOptions();
        m_pSWGuiManager = new CSWGuiManager;
#ifndef _XBOX
        m_pSWGuiManager->SetSize(g_nScreenWidth, g_nScreenHeight);
#endif
        if (g_pExoInput != NULL)
        {
            g_pExoInput->SetMousePos(g_nScreenWidth / 2, g_nScreenHeight / 2, false);
            if (g_pExoInput->GetMouseMode() == CExoInput::MOUSE_MODE_SOFTWARE)
                m_pSWGuiManager->ActivateSoftwareMouse();
        }
        SetMouseCursor(CSWGuiManager::CURSOR_DEFAULT, FALSE, FALSE);
        m_pSWGuiManager->LoadGuiSounds();
        m_pGuiInGame = new CGuiInGame;
        if (m_pGuiInGame != NULL)
            InitializeMoviePlayer();
    }
    return FALSE;
}
#endif

// Dead code: not in the PC executable
void CClientExoAppInternal::DoDownloadedResourceDirectories(DoDLResDirParam nParam, BOOL bFlag)
{
}
// PC 0x00645160 GOG 0x00645010
void CClientExoAppInternal::SetHitcheckIgnoreList(List<CAurObject*>* pIgnoreList)
{
    CExoLinkedListNode* pNode = m_lstHitcheckIgnoreList.GetHeadPos();
    OBJECT_ID* pOid = m_lstHitcheckIgnoreList.GetHead();

    while (pNode != NULL)
    {
        if (pOid != NULL)
        {
            CGameObject* pGameObject = GetGameObject(*pOid);
            if (pGameObject != NULL)
            {
                CSWCObject* pObject = pGameObject->AsSWCObject();
                if (pObject != NULL)
                {
                    CSWCCreature* pCreature = pObject->AsSWCCreature();
                    CSWCItem* pItem = pObject->AsSWCItem();

                    if (pObject->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
                    {
                        pIgnoreList->Add(pObject->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
                    }

                    if (pCreature != NULL)
                    {
                        CSWCCreatureAppearance* pAppearance = pCreature->GetAppearance();
                        if (pAppearance != NULL)
                        {
                            pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                pAppearance->m_oidHeadItem);
                            if (pItem != NULL &&
                                pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
                            {
                                pIgnoreList->Add(pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
                            }
                            if (pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE) != NULL)
                            {
                                pIgnoreList->Add(pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE));
                            }
                            if (pAppearance->m_oidHeadItem == CGameObjectArray::INVALIDOBJID)
                            {
                                if (pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE) != NULL)
                                {
                                    pIgnoreList->Add(pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE));
                                }
                            }
                            else
                            {
                                pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                    pAppearance->m_oidHeadItem);
                                if (pItem != NULL &&
                                    pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
                                {
                                    pIgnoreList->Add(pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
                                }
                            }
                        }

                        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                            pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
                        if (pItem != NULL)
                        {
                            CSWBaseItem* pBaseItem = g_pRules->GetBaseItemArray()->GetBaseItem(
                                pItem->GetBaseItemType());
                            if (pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
                            {
                                pIgnoreList->Add(pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
                            }
                        }

                        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                            pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
                        if (pItem != NULL &&
                            pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
                        {
                            pIgnoreList->Add(pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
                        }
                    }
                }
            }
        }
        pOid = m_lstHitcheckIgnoreList.GetNext(pNode);
    }

    if (m_pModule != NULL && m_pModule->m_pArea != NULL)
    {
        CExoLinkedList<CAurObject>* pIgnoreObjects = &m_pModule->m_pArea->m_lstHitCheckIgnoreObjects;
        CExoLinkedListNode* pAreaNode = pIgnoreObjects->GetHeadPos();
        CAurObject* pIgnoreObject = pIgnoreObjects->GetHead();
        while (pAreaNode != NULL)
        {
            if (pIgnoreObject != NULL)
            {
                pIgnoreList->Add(pIgnoreObject);
            }
            pIgnoreObject = pIgnoreObjects->GetNext(pAreaNode);
        }
    }
}

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::GetDebugMode()
{
    return m_nDebugMode;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::SetViewTriggers(BOOL bViewTriggers)
{
    m_bViewTriggers = bViewTriggers;
}

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::GetViewTriggers()
{
    return m_bViewTriggers;
}

#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CClientExoAppInternal::GetVideoModeSpec(unsigned long nVideoMode, unsigned long* pnWidth,
                                             unsigned long* pnHeight, unsigned char* pnBitsPerPixel,
                                             unsigned long* pnRefreshRate)
{
    DEVMODE cDevMode;
    memset(&cDevMode, 0, sizeof(cDevMode));
    cDevMode.dmSize = sizeof(cDevMode);
    if (!EnumDisplaySettings(NULL, nVideoMode, &cDevMode))
    {
        return FALSE;
    }

    if (pnWidth != NULL)
    {
        *pnWidth = cDevMode.dmPelsWidth;
    }
    if (pnHeight != NULL)
    {
        *pnHeight = cDevMode.dmPelsHeight;
    }
    if (pnBitsPerPixel != NULL)
    {
        *pnBitsPerPixel = cDevMode.dmBitsPerPel;
    }
    if (pnRefreshRate != NULL)
    {
        *pnRefreshRate = cDevMode.dmDisplayFrequency;
    }
    return TRUE;
}
#endif

#ifndef _XBOX
void CClientExoAppInternal::RestartMoviesIfNecessary()  // PC 0x00645490 GOG 0x00645340
{
    if (m_pMoviePlayer != NULL &&
        (unsigned long)m_pMoviePlayer->GetNumberOfMoviesToPlay() > 0)
    {
        HideMouse(8);
        ChangeResolutionForMovie();
        m_pMoviePlayer->RestartMoviesAsync();
        WaitForMovie(1);
        RestoreResolutionFromMovie();
        ShowMouse(8);

        m_pMoviePlayer->HideFadePanel();
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::ClearMovies()
{
    if (m_pMoviePlayer != NULL)
    {
        m_pMoviePlayer->ClearMovies();
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::InformMoviePlayerOfWindowsPosChanging(long nPosition)
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::InformMoviePlayerOfWindowsPosChanged()
{
    if (m_pMoviePlayer != NULL)
    {
        m_pMoviePlayer->WindowsPosChanged();
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::ReloadDynamicEventDescriptions()
{
    SetEventDescriptions();
}
#endif
// PC 0x006454F0 GOG 0x006453A0 Xbox 0x000247F0
void CClientExoAppInternal::AddCreatureModelDirectlyToIgnoreList(
    OBJECT_ID oidCreature, List<CAurObject*>* pIgnoreList)
{
    CSWCCreature* pCreature = GetCreatureByGameObjectID(oidCreature);

    if (pCreature != NULL)
    {
        CAurObject* pModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
        if (pModel != NULL)
        {
            pIgnoreList->Add(pModel);
        }

        pModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE);
        if (pModel != NULL)
        {
            pIgnoreList->Add(pModel);
        }

        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(
            pCreature->GetEquippedItemID(INVENTORY_SLOT_HEAD));
        if (pItem != NULL)
        {
            pModel = pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
            if (pModel != NULL)
            {
                pIgnoreList->Add(pModel);
            }
        }

        pClientExoApp = g_pAppManager->GetClientExoApp();
        pItem = pClientExoApp->GetItemByGameObjectID(
            pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
        if (pItem != NULL)
        {
            for (unsigned char nModel = CSWCAnimBase::MODEL_SLOT_MAIN;
                 nModel >= CSWCAnimBase::MODEL_SLOT_ITEM_IGNORE_MIN; nModel--)
            {
                pModel = pItem->GetModel(nModel, TRUE);
                if (pModel != NULL)
                {
                    pIgnoreList->Add(pModel);
                }
            }
        }

        pClientExoApp = g_pAppManager->GetClientExoApp();
        pItem = pClientExoApp->GetItemByGameObjectID(
            pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
        if (pItem != NULL)
        {
            for (unsigned char nModel = CSWCAnimBase::MODEL_SLOT_MAIN;
                 nModel >= CSWCAnimBase::MODEL_SLOT_ITEM_IGNORE_MIN; nModel--)
            {
                pModel = pItem->GetModel(nModel, TRUE);
                if (pModel != NULL)
                {
                    pIgnoreList->Add(pModel);
                }
            }
        }
    }
}
// PC 0x00645700 GOG 0x006455B0 Xbox 0x00024A00
void CClientExoAppInternal::AddItemModelDirectlyToIgnoreList(
    OBJECT_ID oidItem, List<CAurObject*>* pIgnoreList)
{
    CSWCItem* pItem = GetItemByGameObjectID(oidItem);

    if (pItem != NULL)
    {
        for (unsigned char nModel = CSWCAnimBase::MODEL_SLOT_MAIN;
             nModel >= 251; nModel--)
        {
            CAurObject* pModel = pItem->GetModel(nModel, TRUE);

            if (pModel != NULL)
            {
                pIgnoreList->Add(pModel);
            }
        }
    }
}
// PC 0x006457B0 GOG 0x00645660 Xbox 0x00024AB0
void CClientExoAppInternal::AddSimpleObjectModelDirectlyToIgnoreList(
    OBJECT_ID oidObject, List<CAurObject*>* pIgnoreList)
{
    CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
    CSWCObject* pObject = pClientApp->GetGameObject(oidObject);

    if (pObject != NULL)
    {
        pObject = pObject->AsSWCObject();

        if (pObject != NULL)
        {
            CAurObject* pModel = pObject->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);

            if (pModel != NULL)
            {
                pIgnoreList->Add(pModel);
            }
        }
    }
}
// PC 0x00645800 GOG 0x006456B0 Xbox 0x00024B00
void CClientExoAppInternal::StartMenuMusic(BOOL bCultTheme, int nVolume,
                                        int nPriorityGroup)
{
    CExoString sMusic("mus_sion");
    BOOL bChangeMusic = m_pMenuMusic != NULL &&
                      m_pMenuMusic->GetFilePlaying() != sMusic;

    if (m_bStartMenuMusicOnMovieEnd || bChangeMusic)
    {
        m_bStartMenuMusicOnMovieEnd = FALSE;
        if (bChangeMusic)
        {
            StopMenuMusic();
        }

        if (m_pMenuMusic == NULL)
        {
            m_pMenuMusic = new CExoStreamingSoundSource;
            m_pMenuMusic->SetLooping(TRUE);
            m_pMenuMusic->SetVolume(nVolume);
            m_pMenuMusic->SetPriorityGroup(nPriorityGroup);
#ifdef _XBOX

#define RESTYPE_XBOX_STREAM 11
            CExoString sFileName;
            sFileName.Format("HD0:STREAMMUSIC\\%s", sMusic.CStr());
            g_pExoResMan->CacheResource(sFileName, RESTYPE_XBOX_STREAM);
            m_pMenuMusic->Play(sMusic, RESTYPE_XBOX_STREAM, FALSE, 1, TRUE);
        }
        else if (!m_pMenuMusic->IsPlaying())
        {
            CExoString sFileName;
            sFileName.Format("HD0:STREAMMUSIC\\%s", sMusic.CStr());
            g_pExoResMan->CacheResource(sFileName, RESTYPE_XBOX_STREAM);
            m_pMenuMusic->Play(sMusic, RESTYPE_XBOX_STREAM, FALSE, 1, TRUE);
        }
#else
            CResRef cMusic(sMusic);
            m_pMenuMusic->Play(cMusic, RESTYPE_MP3, FALSE, TRUE, FALSE);
        }
        else if (!m_pMenuMusic->IsPlaying())
        {
            CResRef cMusic(sMusic);
            m_pMenuMusic->Play(cMusic, RESTYPE_MP3, FALSE, TRUE, TRUE);
        }
#endif
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::DestroyMainMenuPanel()
{
}
// PC 0x00641F20 GOG 0x00641DD0 Xbox 0x00022CD0
void CClientExoAppInternal::StopMenuMusic()
{
    if (m_pMenuMusic != NULL)
    {
        FadeAndStopStreamingSoundSource(m_pMenuMusic, 500);
        delete m_pMenuMusic;
        m_pMenuMusic = NULL;
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::RenderTilePathNodes(BOOL bRender)
{
}

// Dead code: not in the PC executable
CSWCPlayer* CClientExoAppInternal::GetPlayerByCreatureName(const CExoString& sCreatureName)
{
    CExoLinkedListNode* pNode = m_lstPlayerList.GetHeadPos();
    void* pData = m_lstPlayerList.GetHead();
    CSWCPlayer* pPlayer = (CSWCPlayer*)pData;

    while (pNode != NULL)
    {
        if (pPlayer != NULL && pPlayer->m_sPrimaryPCName == sCreatureName)
        {
            return pPlayer;
        }

        pPlayer = m_lstPlayerList.GetNext(pNode);
    }

    return NULL;
}
// PC 0x00641F60 GOG 0x00641E10 Xbox 0x00022D10
void CClientExoAppInternal::StartLoadMusic()
{
    StopMenuMusic();

    if (g_pExoSound != NULL && m_aMoveToModuleMovies.num == 0)
    {
        if (m_pLoadMusic == NULL)
        {
            if (m_sLoadMusic != "")
            {
                m_pLoadMusic = new CExoStreamingSoundSource(TRUE);
                m_pLoadMusic->SetLooping(TRUE);
                m_pLoadMusic->SetPriorityGroup(
                    CExoStreamingSoundSource::PRIORITY_GROUP_MUSIC);
#ifdef _XBOX
                CExoString sFileName;
                CExoString sCachedFile;
                sFileName.Format("HD0:STREAMMUSIC\\%s", m_sLoadMusic.CStr());
                g_pExoResMan->CacheResource(sFileName, RESTYPE_XBOX_STREAM);
                m_pLoadMusic->Play(m_sLoadMusic, RESTYPE_XBOX_STREAM, FALSE, 1, TRUE);
#else
                m_pLoadMusic->Play(m_sLoadMusic, RESTYPE_MP3, FALSE, TRUE, FALSE);
#endif
            }
            else
            {
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
            }
        }
        else if (!m_pLoadMusic->IsPlaying())
        {
            m_pLoadMusic->Resume();
        }
    }
}
// PC 0x006420C0 GOG 0x00641F70 Xbox 0x00022E90
BOOL CClientExoAppInternal::GetObjectName(OBJECT_ID oidObject, CExoString& sName)
{
    CExoLinkedListNode* pNode;
    int nStrRef;
    STR_RES strRes;
    CGameObject* pObject = GetGameObject(oidObject);

    if (pObject == NULL)
    {
        pNode = m_lstPlayerList.GetHeadPos();
        while (pNode != NULL)
        {
            CSWCPlayer* pPlayer = m_lstPlayerList.GetAtPos(pNode);
            if (pPlayer != NULL && pPlayer->GetPrimaryPC() == oidObject)
            {
                sName = pPlayer->m_sPrimaryPCName;
                return TRUE;
            }
            m_lstPlayerList.GetNext(pNode);
        }
        sName = "";
        return FALSE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        sName = pObject->AsSWCCreature()->GetStats()->m_sFirstName;
        return TRUE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        if (pObject->AsSWCPlaceable()->GetName() == "")
        {
            int nAppearance = pObject->AsSWCPlaceable()->m_nAppearance;
            g_pRules->Get2DArrays()->m_pPlaceables->GetINTEntry(
                nAppearance,
                CTwoDimArrays::COL2DA_PLACEABLES_STRREF, &nStrRef);
            g_pTlkTable->Fetch(nStrRef, strRes);
            sName = strRes.m_sString;
        }
        else
        {
            sName = pObject->AsSWCPlaceable()->GetName();
        }
        return TRUE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        sName = pObject->AsSWCDoor()->GetName();
        return TRUE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        sName = pObject->AsSWCItem()->GetName();
        return TRUE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        sName = pObject->AsSWCTrigger()->GetName();
        if (sName == "")
        {
            STR_RES strMine;
            g_pTlkTable->Fetch(CSWCTrigger::STRREF_MINE, strMine);
            sName = strMine.m_sString;
        }
    }
    else
    {
        sName = "";
        return FALSE;
    }
    return TRUE;
}

// PC 0x0063C370 GOG 0x0063C270 Xbox 0x0001C920
CSWCItem* CClientExoAppInternal::GetItemByGameObjectID(OBJECT_ID nId)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(nId, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        return pObject->AsSWCItem();
    }

    return NULL;
}

// Dead code: not in the PC executable
CSWCModule* CClientExoAppInternal::GetModuleByGameObjectID(OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_MODULE)
    {
        return pObject->AsSWCModule();
    }

    return NULL;
}

#ifndef _XBOX
void CClientExoAppInternal::QueryExitProgram()  // PC 0x006423C0 GOG 0x00642270
{
    if (g_pAppManager->GetClientExoApp() == NULL
        || g_pAppManager->GetClientExoApp()->GetInGameGui() == NULL
        || g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bAnimatedCut)
    {
        return;
    }

    g_pAppManager->GetClientExoApp()->StopMovie();

    if (m_pClientOptions->m_nCameraMode ==
        CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
    {
        if (GetPlayerCreature() != NULL
            && GetPlayerCreature()->m_nCombatState == 0
            && m_nGameOver == 0
            && m_pModule != NULL)
        {
            g_bShowIndicator = TRUE;
            m_pModule->RestoreCamera();
            SetInputClass(INPUT_CLASS_GAME, TRUE);
        }
    }

#ifdef _XBOX
    if (m_PauseFlags.m_Bits.m_bAutoPaused == 0)
#else
    if (m_AutoPauseFlags.m_Bits.m_bAutoPaused == 0)
#endif
    {
        if (m_pGuiInGame->m_nGlobalDialogState == 0)
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            int nPauseState;
            if (pServerExoApp != NULL)
            {
                nPauseState = pServerExoApp->GetPauseState(PAUSE_STATE_COMBAT);
            }
            else
            {
                nPauseState = 0;
            }
            if (m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame == 0
                && nPauseState != PAUSE_STATE_PAUSED)
            {
                m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame = 1;
                m_nTogglePauseType = 4;
                m_bTogglePause = TRUE;
                g_pExoInput->PauseRumble();
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE);
                m_nSoundPausedByCombat = 1;
            }
        }

        SetAutoPaused(TRUE, 0);
    }

    if (m_pModule != NULL && m_pModule->GetMiniGame() != NULL)
    {
        ShowMouse(MOUSE_HIDE_MINIGAME);
    }

    CSWGuiMessageBox* pMessageBox =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
    pMessageBox->SetAllowCancel(TRUE);
    pMessageBox->SetMessage(0xA56C);
    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
        pMessageBox, 1, TRUE);
    pMessageBox->SetCallback(
        pMessageBox, (CSWGuiHandler)&CClientExoAppInternal::HandleExitGameButton, NULL);
    g_pExoInput->SetActive(TRUE);
    g_pAppManager->GetClientExoApp()->EnableInput();
    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
}
#endif
// PC 0x00642580 GOG 0x00642430 Xbox 0x00023160
void CClientExoAppInternal::SetInputActive(BOOL bActive, BOOL bClearEvents)
{
    if (g_pExoInput != NULL)
    {
        g_pExoInput->SetActive(bActive);
    }

    if (!bActive)
    {
        TurnOffKeyboardModal();
    }

    if (bClearEvents)
    {
        g_pExoInput->ClearEvents();
    }

#ifndef _XBOX
    if (bActive)
    {
        ShowMouse(0);
    }
#endif
}
// PC 0x006425D0 GOG 0x00642480 Xbox 0x0001F100
void CClientExoAppInternal::ChangeCharacter(int nCharacter, BOOL bPlaySound)
{
    CSWCCreature* pCharacter = m_pSWParty->GetPlayerCharacter();
    m_pSWParty->SetLeader(nCharacter);
    if (pCharacter != m_pSWParty->GetPlayerCharacter())
    {
        pCharacter = m_pSWParty->GetPlayerCharacter();
        Vector vPosition = pCharacter->m_vPosition;
        m_pSWParty->ResetAllFollowData(vPosition, Yaw(pCharacter->m_vOrientation), TRUE);
        CSWSCreature* pServerCreature = pCharacter->GetServerCreature();
        if (pServerCreature != NULL)
        {
            pServerCreature->m_pcPathfindInformation->m_oidIgnoreCreature = OBJECT_INVALID;
            pServerCreature->RemoveAction(CSWSObject::ACTION_FOLLOW_LEADER);
            if (pServerCreature->GetDead() || pServerCreature->GetDeadTemp())
            {
                bPlaySound = FALSE;
            }
        }
        m_pModule->SetCameraFollow(pCharacter->GetId(), TRUE);
        if (bPlaySound)
        {
#ifdef _XBOX
            int nRoll = rand() % 3;
            if (nRoll == 0)
            {
                pCharacter->PlaySoundSetSound(7, TRUE);
            }
            else if (nRoll == 1)
            {
                pCharacter->PlaySoundSetSound(8, TRUE);
            }
            else
            {
                pCharacter->PlaySoundSetSound(9, TRUE);
            }
#else
            PlayCharacterSelectSound(pCharacter);
#endif
        }
        if (m_pPlayerControl != NULL)
        {
            m_pPlayerControl->ResetDriveAcceleration();
        }
        m_bCharacterChangeInProgress = TRUE;
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::NextPartyFormation()
{
    m_pSWParty->SetFormation(CSWParty::FORMATION_NEXT);
}

static inline int GetHostileHiliteCount(CExoArrayList<CHostileHilite>* pList)
{
    return pList->num;
}
// PC 0x00645960 GOG 0x00645810 Xbox 0x00025170
void CClientExoAppInternal::ShowObject(CSWCObject* pObject, BOOL bLookAt,
                                      BOOL bMoveCamera, BOOL bUserAction)
{
    IndicateObject(pObject, 0);
    if (pObject == NULL)
    {
        CSWCCreature* pPlayer = m_pSWParty->GetCharacter(0);
        if (pPlayer != NULL)
            pPlayer->LookAt(OBJECT_INVALID, CLIENT_OBJECT_LOOK_DURATION);
        return;
    }

    if (bLookAt)
    {
        CSWCCreature* pPlayer = m_pSWParty->GetCharacter(0);
        if (pPlayer != NULL)
            pPlayer->LookAt(pObject->GetId(), CLIENT_OBJECT_LOOK_DURATION);
        if (bMoveCamera || m_nCombatMode)
        {
            CSWCameraOnAStick* pCamera = (CSWCameraOnAStick*)
                GetModule()->GetCamera()->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK);
            if (pCamera != NULL)
                pCamera->SetLookAtTarget(pObject);
            if (m_nCombatMode && pObject->AsSWCCreature() != NULL &&
                pObject->AsSWCCreature()->IsHostile())
            {
                BOOL bFound = FALSE;
                pObject->Hilite(CGuiInGame::COLOR_RED,
                                CSWCObject::HILITE_CHANNEL_HOSTILE, 0.0f, TRUE);
                for (int i = 0; i < GetHostileHiliteCount(&m_aHostileHilites) && !bFound; i++)
                {
                    if (m_aHostileHilites[i].m_oidObject == pObject->GetId())
                    {
                        m_aHostileHilites[i].m_fTimeRemaining =
                            CLIENT_HOSTILE_HILITE_DURATION;
                        bFound = TRUE;
                    }
                }
                if (!bFound)
                {
                    int nIndex = m_aHostileHilites.num;
                    m_aHostileHilites.SetSize(nIndex + 1);
                    m_aHostileHilites[nIndex].m_oidObject = pObject->GetId();
                    m_aHostileHilites[nIndex].m_fTimeRemaining =
                        CLIENT_HOSTILE_HILITE_DURATION;
                }
            }
        }
    }

    if (RenderDEV)
    {
        CSWSObject* pServer = pObject->GetServerObject();
        if (LockRenderDev != 0)
        {
            if (LockRenderDev == CLIENT_RENDER_LOCK_PLAYER)
                LockRenderDev = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
            CGameObject* pLocked = g_pAppManager->GetServerExoApp()
                                      ->GetGameObject(LockRenderDev);
            if (pLocked != NULL && pLocked->AsSWSObject() != NULL)
                pServer = pLocked->AsSWSObject();
        }
        if (pServer != NULL)
        {
            pServer->m_sTag.CStr();
            CSWSCreature* pCreature = pServer->AsSWSCreature();
            if (pCreature != NULL)
            {
                int nPoints = pCreature->m_pcPathfindInformation->m_nWayPointCount / 2;
#ifdef _XBOX
                if (pCreature->GetPathfindInformation()->m_nWayPointCount > 0)
                    EXOLOG("CClientExoAppInternal::ShowObject() path points %d\n", nPoints);
#endif
                float* pPoints = pCreature->m_pcPathfindInformation->m_pWayPoints;
                if (ShowPath && pPoints != NULL)
                {

                    static int nPathNumbers[CLIENT_DEBUG_PATH_SQUARES];
                    static int InitArray = 1;
                    for (int i = 0; i < CLIENT_DEBUG_PATH_SQUARES; i++)
                    {
                        if (InitArray)
                            nPathNumbers[i] = -1;
                        AurRemoveDrawableSquare(nPathNumbers[i]);
                        nPathNumbers[i] = -1;
                    }
                    InitArray = 0;
                    Vector vStart(pPoints[0], pPoints[1], 0.0f);
                    vStart.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
                        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
                        vStart, FALSE);
                    for (int i = 1; i < nPoints; i++)
                    {
                        Vector vEnd(pPoints[i * 2], pPoints[i * 2 + 1], 0.0f);
                        vEnd.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
                            g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
                            vEnd, FALSE);
                        Vector avSquare[4] = {vStart, vStart, vEnd, vEnd};
                        nPathNumbers[i - 1] = (AurAddDrawableSquare)((float*)avSquare, AUR_DRAWABLE_COLOR_WHITE,
#ifdef _XBOX
                                                                     "clientexoappinternal.cpp", 13196);
#else
                                                                     "clientexoappinternal.cpp", 13250);
#endif
                    }
                }
                if (pCreature->m_lQueuedActions.GetHeadPos() != NULL)
                {
                    CExoLinkedListNode* pNode = pCreature->m_lQueuedActions.GetHeadPos();
                    int nActions = 0;
                    while (pNode != NULL)
                    {
                        CSWSObjectActionNode* pAction = pCreature->m_lQueuedActions.GetAtPos(pNode);
                        pCreature->m_lQueuedActions.GetNext(pNode);
                        if (++nActions > 5)
                            break;
                    }
                }
                pCreature->GetSpotCheckDistance();
                pCreature->GetListenCheckDistance();
                CSWSCreature* pPlayer = g_pAppManager->GetClientExoApp()
                    ->GetSWParty()->GetCharacter(0)->GetServerCreature();
                magnitude(pCreature->m_vPosition - pPlayer->m_vPosition);
                pCreature->GetLockOrientationToObject();
                pCreature->GetClientCreature()->GetCurrentAnimation();
                if (pCreature->m_bInParty)
                {
                    OBJECT_ID oidCreature = pCreature->GetId();
#ifdef _XBOX
                    int nXboxIndex = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(
                        g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
                            oidCreature));
                    g_pAppManager->GetClientExoApp()->GetSWParty();
                    EXOXBOXASSERT(nXboxIndex >= 0 && nXboxIndex < 3);
#else
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(
                        g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
                            oidCreature));
                    g_pAppManager->GetClientExoApp()->GetSWParty();
#endif
                }
            }
            CSWSPlaceable* pPlaceable = pServer->AsSWSPlaceable();
            if (pPlaceable != NULL)
            {
                {
                    Vector vPoint1 = pPlaceable->m_cSurfaceMesh.GetActionPoint(0);
                    Vector vPoint2 = pPlaceable->m_cSurfaceMesh.GetActionPoint(0);
                }
                {
                    Vector vPoint1 = pPlaceable->m_cSurfaceMesh.GetActionPoint(1);
                    Vector vPoint2 = pPlaceable->m_cSurfaceMesh.GetActionPoint(1);
                }
            }
            CSWSDoor* pDoor = pServer->AsSWSDoor();
            if (pDoor != NULL)
            {
                {
                    Vector vPoint1 = pDoor->m_apCollisionMesh[0]->LocalToWorld(pDoor->m_apCollisionMesh[0]->m_avUsePoints[0]);
                    Vector vPoint2 = pDoor->m_apCollisionMesh[0]->LocalToWorld(pDoor->m_apCollisionMesh[0]->m_avUsePoints[0]);
                    Vector vPoint3 = pDoor->m_apCollisionMesh[0]->LocalToWorld(pDoor->m_apCollisionMesh[0]->m_avUsePoints[0]);
                }
                {
                    Vector vPoint1 = pDoor->m_apCollisionMesh[0]->LocalToWorld(pDoor->m_apCollisionMesh[0]->m_avUsePoints[1]);
                    Vector vPoint2 = pDoor->m_apCollisionMesh[0]->LocalToWorld(pDoor->m_apCollisionMesh[0]->m_avUsePoints[1]);
                    Vector vPoint3 = pDoor->m_apCollisionMesh[0]->LocalToWorld(pDoor->m_apCollisionMesh[0]->m_avUsePoints[1]);
                }
                {
                    Vector vPoint1 = pDoor->m_apCollisionMesh[1]->LocalToWorld(pDoor->m_apCollisionMesh[1]->m_avUsePoints[0]);
                    Vector vPoint2 = pDoor->m_apCollisionMesh[1]->LocalToWorld(pDoor->m_apCollisionMesh[1]->m_avUsePoints[0]);
                    Vector vPoint3 = pDoor->m_apCollisionMesh[1]->LocalToWorld(pDoor->m_apCollisionMesh[1]->m_avUsePoints[0]);
                }
                {
                    Vector vPoint1 = pDoor->m_apCollisionMesh[1]->LocalToWorld(pDoor->m_apCollisionMesh[1]->m_avUsePoints[1]);
                    Vector vPoint2 = pDoor->m_apCollisionMesh[1]->LocalToWorld(pDoor->m_apCollisionMesh[1]->m_avUsePoints[1]);
                    Vector vPoint3 = pDoor->m_apCollisionMesh[1]->LocalToWorld(pDoor->m_apCollisionMesh[1]->m_avUsePoints[1]);
                }
                {
                    Vector vPoint1 = pDoor->m_apCollisionMesh[2]->LocalToWorld(pDoor->m_apCollisionMesh[2]->m_avUsePoints[0]);
                    Vector vPoint2 = pDoor->m_apCollisionMesh[2]->LocalToWorld(pDoor->m_apCollisionMesh[2]->m_avUsePoints[0]);
                    Vector vPoint3 = pDoor->m_apCollisionMesh[2]->LocalToWorld(pDoor->m_apCollisionMesh[2]->m_avUsePoints[0]);
                }
                {
                    Vector vPoint1 = pDoor->m_apCollisionMesh[2]->LocalToWorld(pDoor->m_apCollisionMesh[2]->m_avUsePoints[1]);
                    Vector vPoint2 = pDoor->m_apCollisionMesh[2]->LocalToWorld(pDoor->m_apCollisionMesh[2]->m_avUsePoints[1]);
                    Vector vPoint3 = pDoor->m_apCollisionMesh[2]->LocalToWorld(pDoor->m_apCollisionMesh[2]->m_avUsePoints[1]);
                }
            }
        }
    }
    if (RenderQA)
    {
        CSWSObject* pServer = pObject->GetServerObject();
        if (pServer != NULL)
        {
            pServer->m_sTag.CStr();
            CExoString sDialog;
            pServer->GetDialogResref().CopyToString(sDialog);
            sDialog.CStr();
            if (pServer->AsSWSCreature() != NULL)
            {
                pServer->AsSWSCreature()->m_nCurrentAction;
                CSWSCreature* pVarOwner = pServer->AsSWSCreature();
                pVarOwner->m_lVarTable.GetLocalBoolean(62);
                pServer->AsSWSCreature()->GetUserActionsPending();
                pServer->AsSWSCreature()->m_nCurrentHitPoints;
                pServer->AsSWSCreature()->GetStats()->GetCurrentForcePoints();
                pServer->AsSWSCreature()->GetMaxForcePoints();
                for (int i = 0; i < g_pRules->m_pSpellArray->GetNumSpells(); i++)
                {
                    if (pServer->AsSWSCreature()->GetStats()->HasSpell(0, i, TRUE) &&
                        g_pRules->m_pSpellArray->GetSpell(i) != NULL)
                    {
                        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(i);
                        pSpell->m_sLabel.CStr();
                    }
                }
                for (int i = 0; i < g_pRules->m_nNumFeats; i++)
                {
                    if (pServer->AsSWSCreature()->GetStats()->HasFeat(i) &&
                        g_pRules->GetFeat(i) != NULL)
                        g_pRules->GetFeat(i)->GetNameText().CStr();
                }
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_COMPUTER_USE, NULL);
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_DEMOLITIONS, NULL);
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_STEALTH, NULL);
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_AWARENESS, NULL);
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_PERSUADE, NULL);
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_REPAIR, NULL);
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_SECURITY, NULL);
                pServer->AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_TREAT_INJURY, NULL);
            }
            if (pServer->AsSWSDoor() != NULL)
                pServer->AsSWSDoor()->m_nOpenState;
        }
    }
}
// PC 0x006462B0 GOG 0x00646160 Xbox 0x00025A90
void CClientExoAppInternal::DoPassiveSelection(float fDeltaTime)
{
    CSWCCreature* pPlayer = m_pSWParty->GetPlayerCharacter();
    BOOL bShown = FALSE;
    if (pPlayer != NULL)
    {
        CSWSCreature* pServerCreature = pPlayer->GetServerCreature();
        if (pServerCreature != NULL)
        {
            CExoArrayList<OBJECT_ID> aForward;
            CExoArrayList<OBJECT_ID> aNearest;
            pServerCreature->GetNearestObjects(CLIENT_PASSIVE_SELECTION_RANGE,
                CLIENT_PASSIVE_SELECTION_HEIGHT, aForward, aNearest);
            int nObjects = aNearest.num;
            m_aNearestObjects.num = 0;
            m_aNearestObjects.SetSize(nObjects);
            if (nObjects != 0)
            {
                int i;
                BOOL bLastTargetFound = FALSE;
                BOOL bNewTarget = FALSE;
                BOOL bHostileCreature = FALSE;
                BOOL bNoEnemy = TRUE;
                BOOL bNoMine = TRUE;
                for (i = 0; i < nObjects; i++)
                {
#ifndef _XBOX
                    m_aNearestObjects[i].m_bInFront = aForward.Contains(aNearest[i]);
#endif
                    aNearest[i] = ServerToClientObjectId(aNearest[i]);
                    m_aNearestObjects[i].m_oidObject = aNearest[i];
                    m_aNearestObjects[i].m_nCanSee = CNearestStruct::CAN_SEE_UNKNOWN;
                    if (!bHostileCreature)
                    {
                        CGameObject* pObject = GetGameObject(m_aNearestObjects[i].m_oidObject);
                        if (pObject != NULL)
                        {
                            if (pObject->AsSWCCreature() != NULL &&
                                pObject->AsSWCCreature()->IsHostile())
                            {
                                bNoEnemy = FALSE;
                                bHostileCreature = TRUE;
                            }
                            else if (pObject->AsSWCTrigger() != NULL &&
                                     pObject->AsSWCTrigger()->IsHostile())
                            {
                                bNoMine = FALSE;
                            }
                        }
                    }
                    if (m_aNearestObjects[i].m_oidObject == m_nLastTarget)
                        bLastTargetFound = TRUE;
                }

                if (bHostileCreature && m_nCombatMode && !bLastTargetFound)
                {
                    if (m_fTargetChanging <= 0.0f)
                    {
                        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                        CSWSCreature* pTarget = pServer->GetCreatureByGameObjectID(
                            pServer->ClientToServerObjectId(m_nLastTarget));
                        if (pTarget != NULL && (pTarget->GetDead() || pTarget->GetDeadTemp()))
                        {

                            m_fTargetChanging = CLIENT_TARGET_CHANGE_DELAY;
                            bLastTargetFound = TRUE;
                        }
                    }
                    else if ((m_fTargetChanging -= fDeltaTime) > 0.0f)
                    {
                        CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                            g_pAppManager->GetServerExoApp()->ClientToServerObjectId(m_nLastTarget));
                        if (pTarget != NULL && (pTarget->GetDead() || pTarget->GetDeadTemp()))
                            bLastTargetFound = TRUE;
                        else
                            m_fTargetChanging = 0.0f;
                    }
                }
                else
                    m_fTargetChanging = 0.0f;

                BOOL bEnemyVisible = FALSE;
                BOOL bMineVisible = FALSE;
                if (!bNoEnemy || !bNoMine)
                {
                    for (i = 0; i < m_aNearestObjects.num; i++)
                    {
                        CGameObject* pObject = GetGameObject(m_aNearestObjects[i].m_oidObject);
                        if (pObject != NULL && pObject->AsSWCObject() != NULL &&
                            pObject->AsSWCObject()->IsHostile())
                        {
                            if (m_aNearestObjects[i].m_nCanSee == CNearestStruct::CAN_SEE_UNKNOWN)
                                m_aNearestObjects[i].m_nCanSee = pPlayer->CanSee(pObject->AsSWCObject());
                            if (m_aNearestObjects[i].m_nCanSee)
                            {
                                if (pObject->AsSWCTrigger() != NULL && pObject->AsSWCTrigger()->m_bTrap)
                                    bMineVisible = TRUE;
                                else
                                    bEnemyVisible = TRUE;
                                if (!GetPausedByCombat() && m_nDelayedAutoPauseType == AUTO_PAUSE_TYPE_UNSET)
                                {
                                    if (pObject->AsSWCTrigger() != NULL && pObject->AsSWCTrigger()->m_bTrap)
                                    {
                                        bNoMine = TRUE;
                                        if (!m_bMineSighted)
                                        {
                                            CClientOptions* pOptions = m_pClientOptions;
                                            if (pOptions->m_bAutopauseMineSighted && !m_nCombatMode)
                                                SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_MINE_SIGHTED);
                                            m_nLastTarget = m_aNearestObjects[i].m_oidObject;
                                            bLastTargetFound = TRUE;
                                            bNewTarget = TRUE;
                                            break;
                                        }
                                    }
                                    else
                                    {
                                        bNoEnemy = TRUE;
                                        if (!m_bEnemySighted)
                                        {
                                            g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
                                                CClientExoApp::TUTORIAL_HOSTILE_CREATURE_ENCOUNTERED, OBJECT_INVALID, OBJECT_INVALID, 0);
                                            CClientOptions* pOptions = m_pClientOptions;
                                            if (pOptions->m_bAutopauseEnemySighted && !m_nCombatMode)
                                                SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ENEMY_SIGHTED);
                                            m_nLastTarget = m_aNearestObjects[i].m_oidObject;
                                            bLastTargetFound = TRUE;
                                            bNewTarget = TRUE;
                                            break;
                                        }
                                    }
                                }
                                if (bNoEnemy && bNoMine)
                                    break;
                            }
                        }
                    }
                }
                if (!m_bEnemySighted || bEnemyVisible)
                {
                    m_bEnemySighted = bEnemyVisible;
                    m_fCombatAutoPauseTimer = CLIENT_SIGHTED_LINGER_TIME;
                }
                else if (m_fCombatAutoPauseTimer < 0.0f)
                    m_bEnemySighted = FALSE;
                else
                    m_fCombatAutoPauseTimer -= fDeltaTime;
                if (!m_bMineSighted || bMineVisible)
                {
                    m_bMineSighted = bMineVisible;
                    m_fMineSightedTime = CLIENT_SIGHTED_LINGER_TIME;
                }
                else if (m_fMineSightedTime < 0.0f)
                    m_bMineSighted = FALSE;
                else
                    m_fMineSightedTime -= fDeltaTime;

                if (bLastTargetFound)
                {
                    CGameObject* pObject = GetGameObject(m_nLastTarget);
                    if (pObject != NULL)
                    {
                        int nIndex = aNearest.IndexOf((OBJECT_ID)m_nLastTarget);
                        if (nIndex != -1 && m_aNearestObjects[nIndex].m_nCanSee == CNearestStruct::CAN_SEE_UNKNOWN)
                            m_aNearestObjects[nIndex].m_nCanSee = pPlayer->CanSee(pObject->AsSWCObject());
                        BOOL bCanSee;
                        if (nIndex == -1)
                            bCanSee = pPlayer->CanSee(pObject->AsSWCObject());
                        else
                            bCanSee = m_aNearestObjects[nIndex].m_nCanSee;
                        if (bCanSee)
                        {
                            m_fTargetInvisibleTime = 0.0f;
                            ShowObject(pObject->AsSWCObject(), bNewTarget || m_PauseFlags.m_Bits.m_bLastTargetChanged,
                                       bNewTarget, FALSE);
                            bShown = TRUE;
                        }
                        else
                        {
                            m_fTargetInvisibleTime += fDeltaTime;
                            if (m_fTargetInvisibleTime < CLIENT_TARGET_INVISIBLE_LIMIT)
                            {
                                ShowObject(pObject->AsSWCObject(), FALSE, FALSE, FALSE);
                                bShown = TRUE;
                            }
                            else
                                m_fTargetInvisibleTime = 0.0f;
                        }
                    }
                }
                if (!bShown)
                {
                    if (m_nCombatMode && bHostileCreature)
                    {
                        CGameObject* pNonHostile = NULL;
                        for (i = 0; i < aForward.num; i++)
                        {
                            aForward[i] = ServerToClientObjectId(aForward[i]);
                            CGameObject* pObject = GetGameObject(aForward[i]);
                            if (pObject != NULL && pObject->AsSWCObject() != NULL)
                            {
                                if (pObject->AsSWCObject()->IsHostile())
                                {
                                    int nIndex = aNearest.IndexOf(aForward[i]);
                                    if (m_aNearestObjects[nIndex].m_nCanSee == CNearestStruct::CAN_SEE_UNKNOWN)
                                        m_aNearestObjects[nIndex].m_nCanSee = pPlayer->CanSee(pObject->AsSWCObject());
                                    if (m_aNearestObjects[nIndex].m_nCanSee)
                                    {
                                        m_nLastTarget = aForward[i];
                                        ShowObject(pObject->AsSWCObject(), TRUE, FALSE, FALSE);
                                        bShown = TRUE;
                                        break;
                                    }
                                }
                                else if (pNonHostile == NULL)
                                    pNonHostile = pObject;
                            }
                        }
                        if (!bShown)
                        for (i = 0; i < m_aNearestObjects.num; i++)
                        {
                            CGameObject* pObject = GetGameObject(m_aNearestObjects[i].m_oidObject);
                            if (pObject != NULL && pObject->AsSWCObject() != NULL && pObject->AsSWCObject()->IsHostile())
                            {
                                if (m_aNearestObjects[i].m_nCanSee == CNearestStruct::CAN_SEE_UNKNOWN)
                                    m_aNearestObjects[i].m_nCanSee = pPlayer->CanSee(pObject->AsSWCObject());
                                if (m_aNearestObjects[i].m_nCanSee)
                                {
                                    m_nLastTarget = m_aNearestObjects[i].m_oidObject;
                                    ShowObject(pObject->AsSWCObject(), TRUE, FALSE, FALSE);
                                    bShown = TRUE;
                                    break;
                                }
                            }
                        }
                        if (!bShown && pNonHostile != NULL)
                        {
                            m_nLastTarget = pNonHostile->GetId();
                            ShowObject(pNonHostile->AsSWCObject(), TRUE, FALSE, FALSE);
                            bShown = TRUE;
                        }
                    }
                    else
                    {
                        for (i = 0; i < aForward.num; i++)
                        {
                            aForward[i] = ServerToClientObjectId(aForward[i]);
                            CGameObject* pObject = GetGameObject(aForward[i]);
                            if (pObject != NULL)
                            {
                                int nIndex = aNearest.IndexOf(aForward[i]);
                                if (m_aNearestObjects[nIndex].m_nCanSee == CNearestStruct::CAN_SEE_UNKNOWN)
                                    m_aNearestObjects[nIndex].m_nCanSee = pPlayer->CanSee(pObject->AsSWCObject());
                                if (m_aNearestObjects[nIndex].m_nCanSee)
                                {
                                    m_nLastTarget = aForward[i];
                                    ShowObject(pObject->AsSWCObject(), TRUE, FALSE, FALSE);
                                    bShown = TRUE;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!bShown)
    {
        m_nLastTarget = OBJECT_INVALID;
        ShowObject(NULL, FALSE, FALSE, FALSE);
    }
    if (m_pSWParty != NULL)
        m_pSWParty->m_aPartyMemberData[0].m_oidCombatTarget = m_nLastTarget;
    m_PauseFlags.m_Bits.m_bLastTargetChanged = 0;
}
// PC 0x00646D20 GOG 0x00646BD0
CSWCObject* CClientExoAppInternal::SelectNearestObject(BOOL bNext,
                                                       unsigned char nFilter)
{
    ShowTutorialWindow(TUTORIAL_USE_TRIGGERS_TO_CYCLE_THROUGH_TARGETS, OBJECT_INVALID, OBJECT_INVALID, 0);

    if (m_aNearestObjects.num == 0)
    {
        return NULL;
    }

    CSWCObject* pObject;
    if (nFilter != 0)
    {
        BOOL bHostileVisible = FALSE;
        for (int i = m_aNearestObjects.num - 1; i >= 0; i--)
        {
            CGameObject* pGameObject =
                GetGameObject(m_aNearestObjects[i].m_oidObject);
            if (pGameObject != NULL)
            {
                pObject = pGameObject->AsSWCObject();
                if (pObject != NULL)
                {
                    if (m_aNearestObjects[i].m_nCanSee ==
                        CNearestStruct::CAN_SEE_UNKNOWN)
                    {
                        m_aNearestObjects[i].m_nCanSee =
                            m_pSWParty->GetPlayerCharacter()->CanSee(pObject);
                    }

                    if (m_aNearestObjects[i].m_nCanSee)
                    {
                        if (pObject->AsSWCCreature() != NULL &&
                            pObject->IsHostile())
                        {
                            bHostileVisible = TRUE;
                            break;
                        }
                        continue;
                    }
                }
            }
            else
            {
                pObject = NULL;
            }

            m_aNearestObjects.DelIndex(i);
        }

        if (!bHostileVisible)
        {
            nFilter = 0;
        }
    }

    int nIndex;
    if (m_nLastTarget != OBJECT_INVALID &&
        (nIndex = m_aNearestObjects.IndexOf((void*)m_nLastTarget,
                                            TestNearestStruct)) >= 0 &&
        nIndex < m_aNearestObjects.num)
    {
        if (bNext)
        {
            if (nIndex != 0)
                nIndex--;
            else
                nIndex = m_aNearestObjects.num - 1;
        }
        else
        {
            if (nIndex < m_aNearestObjects.num - 1)
                nIndex++;
            else
                nIndex = 0;
        }
    }
    else if (bNext)
    {
        nIndex = m_aNearestObjects.num - 1;
    }
    else
    {
        nIndex = 0;
    }

    int nCount = m_aNearestObjects.num;
    BOOL bFound = FALSE;
    while (!bFound && m_aNearestObjects.num != 0 && nCount != 0)
    {
        pObject = NULL;
        CGameObject* pGameObject =
            GetGameObject(m_aNearestObjects[nIndex].m_oidObject);
        BOOL bKeep = FALSE;
        if (pGameObject != NULL &&
            (pObject = pGameObject->AsSWCObject()) != NULL)
        {
            bKeep = TRUE;
            if (nFilter == 0 || (nFilter == 1 && !pObject->IsHostile()) ||
                (nFilter == 2 && pObject->AsSWCCreature() != NULL &&
                 pObject->IsHostile()))
            {
                if (m_aNearestObjects[nIndex].m_nCanSee ==
                    CNearestStruct::CAN_SEE_UNKNOWN)
                {
                    m_aNearestObjects[nIndex].m_nCanSee =
                        m_pSWParty->GetPlayerCharacter()->CanSee(pObject);
                }

                if (m_aNearestObjects[nIndex].m_nCanSee)
                    bFound = TRUE;
                else
                    bKeep = FALSE;
            }
        }

        if (!bKeep)
        {
            m_aNearestObjects.DelIndex(nIndex);
            if (bNext)
            {
                nIndex--;
                if (nIndex < 0 || nIndex >= m_aNearestObjects.num)
                    nIndex = m_aNearestObjects.num - 1;
            }
            else if (nIndex >= m_aNearestObjects.num)
            {
                nIndex = 0;
            }
        }
        else if (bNext)
        {
            nIndex--;
            if (nIndex < 0 || nIndex >= m_aNearestObjects.num)
                nIndex = m_aNearestObjects.num - 1;
        }
        else
        {
            nIndex++;
            if (nIndex >= m_aNearestObjects.num)
                nIndex = 0;
        }

        nCount--;
    }

    if (bFound)
    {
        m_nLastTarget = pObject->GetId();
        ShowObject(pObject, TRUE, TRUE, TRUE);
    }
    else if (m_aNearestObjects.num == 0)
    {
        m_nLastTarget = OBJECT_INVALID;
        ShowObject(NULL, TRUE, FALSE, TRUE);
    }

    return pObject;
}
// PC 0x00647090 GOG 0x00646F40 Xbox 0x000267B0
void CClientExoAppInternal::SetLoadBarProgress(int nProgress, BOOL bUpdateHint)
{
    g_pExoInput->UpdateJoysticks();

    if (m_pGuiLoadScreen != NULL)
    {
        if (bUpdateHint && nProgress < CLIENT_LOAD_HINT_PROGRESS_LIMIT)
            UpdateLoadingScreenHint();

        CSWGuiLoadScreen* pLoadScreen = m_pGuiLoadScreen;
        pLoadScreen->m_pbProgress.SetCurValue(nProgress);

        CExoString sProgress;
        sProgress.Format("Load Bar = %d", nProgress);
#ifdef _XBOX
        m_pMoviePlayer->HideFadePanel(TRUE);
#endif
    }
}

// Dead code: not in the PC executable
int CClientExoAppInternal::GetLoadBarProgress()
{
    if (m_pGuiLoadScreen != NULL)
    {
        return m_pGuiLoadScreen->m_pbProgress.m_nCurValue;
    }

    return 0;
}
// PC 0x00647130 GOG 0x00646FE0 Xbox 0x00026830
BOOL CClientExoAppInternal::PlayRumblePattern(int nPattern)
{
    if (nPattern < 0 || nPattern >= m_aRumblePatterns.num)
    {
        return FALSE;
    }

    int nInstance = m_aRumbleInstances.num;
    if (m_aRumblePatterns.element[nPattern].m_bLoop)
    {
        for (int i = 0; i < nInstance; i++)
        {
            if (m_aRumbleInstances.element[i].m_nPattern == nPattern)
            {
                return FALSE;
            }
        }
    }

    m_aRumbleInstances.SetSize(nInstance + 1);
    m_aRumbleInstances.element[nInstance].m_nPattern = nPattern;
    m_aRumbleInstances.element[nInstance].m_fTime = 0.0f;
    m_aRumbleInstances.element[nInstance].m_bFirstUpdate = TRUE;
    return TRUE;
}
// PC 0x006471E0 GOG 0x00647090 Xbox 0x000268F0
CExoString CClientExoAppInternal::GetGUIString(unsigned long nStrRef)
{
    int nLow = 0;
    int nCount = m_aGuiStrings.num;
    int nHigh = nCount - 1;
    int nMid = 0;
    BOOL bFound = FALSE;
    CExoString sString;

    while (nLow < nHigh && !bFound)
    {
        nMid = nLow + (nHigh - nLow) / 2;

        if (m_aGuiStrings[nMid].m_nStrRef == nStrRef)
        {
            sString = m_aGuiStrings[nMid].m_sString;
            bFound = TRUE;
        }
        else if (m_aGuiStrings[nMid].m_nStrRef < nStrRef)
        {
            nHigh = nMid;
        }
        else
        {
            nLow = nMid + 1;
        }
    }

    if (!bFound)
    {
        CGuiStringStruct stGuiString;

        sString = g_pTlkTable->GetSimpleString(nStrRef);
        stGuiString.m_nStrRef = nStrRef;
        stGuiString.m_sString = sString;

        if (m_aGuiStrings.num > 0 &&
            m_aGuiStrings[nMid].m_nStrRef < nStrRef)
        {
            nMid++;
        }

        m_aGuiStrings.Insert(stGuiString, nMid);
    }

    g_pTlkTable->ParseStr(sString);

    return sString;
}
// PC 0x00647380 GOG 0x00647230 Xbox 0x00027990
BOOL CClientExoAppInternal::CrownFutureLeader()
{
    if (m_oidFutureLeader != OBJECT_INVALID)
    {
        int nIndex = m_pSWParty->GetIndex(m_oidFutureLeader);
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSCreature* pNewLeader = pServer->GetCreatureByGameObjectID(
            pServer->ClientToServerObjectId(m_oidFutureLeader));
        OBJECT_ID oidOldLeader = m_nPlayerCreatureId;

        if (nIndex > 0)
        {
            m_pSWParty->SetLeader(nIndex);
        }
        else if (nIndex == 0)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pServer->GetPlayerList()->GetHead();
            SetPlayerCreature(m_oidFutureLeader);
            pPlayer->SetGameObject(pNewLeader);
        }

        if (oidOldLeader != m_oidFutureLeader)
        {
            CSWSCreature* pOldLeader = pServer->GetCreatureByGameObjectID(
                pServer->ClientToServerObjectId(oidOldLeader));
            CExoArrayList<CSWVisibilityNode*> lstVisibility;
            CExoArrayList<CSWVisibilityNode*>& lstOldVisibility = pOldLeader->m_lstVisibilityList;
            lstVisibility.SetSize(lstOldVisibility.num);
            for (int i = 0; i < lstOldVisibility.num; i++)
            {
                lstVisibility[i] = lstOldVisibility[i];
            }

            lstOldVisibility.num = 0;
            lstOldVisibility.SetSize(pNewLeader->m_lstVisibilityList.num);
            for (int j = 0; j < pNewLeader->m_lstVisibilityList.num; j++)
            {
                lstOldVisibility[j] = pNewLeader->m_lstVisibilityList[j];
            }

            pNewLeader->m_lstVisibilityList.num = 0;
            pNewLeader->m_lstVisibilityList.SetSize(lstVisibility.num);
            for (int k = 0; k < lstVisibility.num; k++)
            {
                pNewLeader->m_lstVisibilityList[k] = lstVisibility[k];
            }
        }

        m_pPlayerControl->SetPlayer(m_oidFutureLeader);
        m_oidFutureLeader = OBJECT_INVALID;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00647600 GOG 0x006474B0 Xbox 0x00027BE0
void CClientExoAppInternal::LookUpAndPerformRumbleWithCutOff(
    int nEntry, unsigned char nTable, const Vector& vPosition)
{
    C2DA* p2DA;
    int nRow;
    BOOL bUseRowLabel;
    CExoString sRowLabel;

    switch (nTable)
    {
    case CClientExoApp::RUMBLE_TABLE_FOOTSTEPSOUNDS:
#ifdef _XBOX
        p2DA = g_pRules->Get2DArrays()->GetFootstepSounds();
#else
        p2DA = g_pRules->Get2DArrays()->m_pFootstepSounds;
#endif
        bUseRowLabel = FALSE;
        nRow = nEntry;
        break;
    case CClientExoApp::RUMBLE_TABLE_VISUALEFFECTS:
        p2DA = g_pRules->Get2DArrays()->m_pVisualEffect;
        bUseRowLabel = TRUE;
        sRowLabel = CExoString(nEntry);
        break;
    default:
        return;
    }

    if (p2DA == NULL)
    {
        return;
    }

    int nRumblePattern;
    if (bUseRowLabel)
    {
        if (!p2DA->GetINTEntry(sRowLabel, "RumblePattern",
                               &nRumblePattern))
        {
            return;
        }
    }
    else
    {
        if (!p2DA->GetINTEntry(nRow, "RumblePattern",
                               &nRumblePattern))
        {
            return;
        }
    }

    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pCreature == NULL)
    {
        return;
    }

    float fRumbleCutOff;
    if (bUseRowLabel)
    {
        if (!p2DA->GetFLOATEntry(sRowLabel, "RumbleCutOff",
                                 &fRumbleCutOff))
        {
            fRumbleCutOff = CLIENT_RUMBLE_DEFAULT_CUTOFF;
        }
    }
    else
    {
        if (!p2DA->GetFLOATEntry(nRow, "RumbleCutOff",
                                 &fRumbleCutOff))
        {
            fRumbleCutOff = CLIENT_RUMBLE_DEFAULT_CUTOFF;
        }
    }

    Vector vListener;
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState)
    {
        g_pExoSound->GetListenerPosition(&vListener);
    }
    else
    {
        vListener = pCreature->m_vPosition;
    }

    Vector vDelta;
    vDelta = vListener - vPosition;
    if (vDelta * vDelta > fRumbleCutOff * fRumbleCutOff)
    {
        return;
    }

    PlayRumblePattern(nRumblePattern);
}

// Dead code: not in the PC executable
unsigned char CClientExoAppInternal::CanFlourish()
{
    CSWCCreature* pCreature = GetPlayerCreature();

    if (pCreature != NULL)
    {
        CSWSCreature* pServerCreature = pCreature->GetServerCreature();

        if (pServerCreature != NULL && !pServerCreature->GetDead() &&
            !pServerCreature->GetDeadTemp())
        {
            if (pServerCreature->GetArea()->GetPlayerRestrictMode() != 0)
            {
                return 0;
            }

            switch (pServerCreature->GetClientCreature()->GetAnimationBase()
                        ->m_nWieldClass)
            {
            case CSWCAnimBase::WIELD_CLASS_1:
            case CSWCAnimBase::WIELD_CLASS_UNARMED:
                return 0;
            }
        }
    }

    return 1;
}

#ifndef _XBOX
// PC 0x00647890 GOG 0x00647740
BOOL CClientExoAppInternal::AddMovieToExoArrayList(
    const CExoString& sMovie, CExoArrayList<CExoString>& lstMovies)
{
    if (sMovie != "")
    {
        int nAlias = sMovie.Find(":");
        if (nAlias != -1)
        {
            lstMovies.AddUnique(sMovie);
            return TRUE;
        }

        CExoString sFileName;
        CExoString sAlias;
        sFileName.Format("MOVIES:%s", sMovie.CStr());
        BOOL bFound = FALSE;
        CExoFile* pFile = new CExoFile(sFileName, RESTYPE_BIK, "rb");

        if (pFile->FileOpened())
        {
            bFound = TRUE;
        }
        else
        {
            for (int nPackage = 1; nPackage < CTlkTable::NUM_CONTENT_PKGS; nPackage++)
            {
                if (pFile != NULL)
                {
                    delete pFile;
                    pFile = NULL;
                }

                sAlias.Format("LIVE%d", nPackage);
                if (g_pExoBase->m_pcExoAliasList->GetAliasPath(sAlias).GetLength())
                {
                    sFileName.Format("LIVE%d:movies\\%s", nPackage, sMovie.CStr());
                    pFile = new CExoFile(sFileName, RESTYPE_BIK, "rb");
                    if (pFile->FileOpened())
                    {
                        bFound = TRUE;
                        break;
                    }
                }
            }
        }

        if (pFile != NULL)
        {
            delete pFile;
        }

        if (bFound)
        {
            sFileName = g_pExoBase->m_pcExoAliasList->ResolveFileName(sFileName, RESTYPE_BIK);
            lstMovies.AddUnique(sFileName);
            m_pClientOptions->SetMovieShown(sFileName, TRUE);
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00647C00 GOG 0x00647AB0
BOOL CClientExoAppInternal::AddMovieToMovieQueue(const CExoString& sMovie,
                                                 int nFlags)
{
    m_aMovieQueueFlags.Add(nFlags);

    return AddMovieToExoArrayList(sMovie, m_aMovieQueue);
}

// Dead code: not in the PC executable
void CClientExoAppInternal::HandleIntroDelete()
{
}
#endif

template <class T> inline void ExoArrayListCheck(T* pElement)
{
    T cElement;
}

template <class T> inline void ExoArrayListRelease(T*& pElement)  // Xbox 0x00027FB0
{
    delete[] pElement;
    pElement = NULL;
}
// PC 0x00647C60 GOG 0x00647B10
template <> inline CExoArrayList<CSWRumblePattern>::~CExoArrayList()
{
    if (CLIENTEXOAPPINTERNAL_DEBUG)
    {
        ExoArrayListCheck(element);
    }
    ExoArrayListRelease(element);
}
// PC 0x00647C90 GOG 0x00647B40
template <> inline CExoArrayList<CSWGuiInterfaceAction>::~CExoArrayList()
{
    delete[] element;
    element = NULL;
}

template <> inline CExoArrayList<CSWGuiInterfaceAction>::CExoArrayList(int nSize)
{
    num = 0;
    array_size = 0;
    element = NULL;
    if (nSize != 0)
    {
        Allocate(nSize);
    }
}
// PC 0x00647CC0 GOG 0x00647B70 Xbox 0x00028080
CClientExoAppInternal::CClientExoAppInternal()
{
    m_bStartMenuMusicOnMovieEnd = TRUE;
    m_bViewTriggers = TRUE;
    m_bAreaSoundsHeld = FALSE;
    m_bClientInitialized = FALSE;
    m_nDebugMode = 0;
    m_nDebugTarget = 0;
    m_nPlayerCreatureId = OBJECT_INVALID;
    m_oidReattachedCreature = OBJECT_INVALID;
    m_nMainMenuPanel = 0;
    m_pMainMenu = NULL;
    m_pStartupPanel = NULL;
    m_nLoadGamePanel = 0;
    m_nSaveGamePanel = 0;
    m_nPlayModulePanel = 0;
    m_pModule = NULL;
    m_nLoadModulePanel = 0;
    m_nSplashPanel = 0;
    m_pSWCMessage = NULL;
    m_pQuestJournal = NULL;
    m_pWorldJournal = NULL;
    m_pCharGenPanel = NULL;
    m_bSuppressLoadBar = FALSE;
    m_bLoadBarState = FALSE;
    m_pSWGuiManager = NULL;
    m_pGuiLoadScreen = NULL;
    m_pLegalScreen = NULL;
    m_pServerInfo = NULL;
    m_nInputClass = INPUT_CLASS_GAME;
    m_bPlayBackInputEnd = 0;
    m_bInputDisabled = FALSE;
    m_nCombatMode = 0;
    m_bEnemySighted = FALSE;
    m_bMineSighted = FALSE;
    m_nInputHistoryCount = 0;
    m_nHitCheckMaterialMask = 0;
    memset(m_anKeyboardModal, 0, sizeof(m_anKeyboardModal));
    m_nDriveTimeLow = 0;
    m_nDriveTimeHigh = 0;
    m_nDriveStopTimeLow = 0;
    m_nDriveStopTimeHigh = 0;
    m_nDriveInputTimeLow = 0;
    m_nDriveInputTimeHigh = 0;
#ifdef _XBOX
    m_AnalogMove.Clear();
    m_fAnalogTurn = 0.0f;
#else
    m_AnalogInput.Clear();
#endif
    m_nCameraScrollX = 0;
    m_nCameraScrollY = 0;
    m_bClientImeUI = FALSE;
    m_pImeUI = NULL;
    m_bScreenShot = FALSE;
    m_pCaptureEventFile = NULL;
    m_nCaptureEvents = 0;
    m_nCaptureEventPlayBack = 0;
    m_nCaptureEventPlayBackRate = CAPTURE_PLAYBACK_DEFAULT_RATE;
    m_pGuiInGame = NULL;
    m_oidContainerOpened = CGameObjectArray::INVALIDOBJID;
    m_oidPlayerAnimationTarget = CGameObjectArray::INVALIDOBJID;
    m_nPlayerAnimation = 0;
    m_nPlayerAnimationFlags = 0;
    m_nPlayerAnimationState = 0;
    m_fPlayerAnimationTime = 0.0f;
    m_nVideoMode = VIDEO_MODE_UNSET;
    m_nTexturePack = TEXTURE_PACK_UNSET;
    m_pCharacterFile = NULL;
    m_nCharacterFileSize = 0;
    m_bCharacterFileSubDir = FALSE;
    m_pSoundSetList = NULL;
    m_pItemDropSounds = NULL;
    m_PauseState.m_nPauseState = 0;
    m_pPauseExclusionList = new CExoLinkedList<OBJECT_ID>;
    m_pWorldTimer = NULL;
    m_pCombatTimer = NULL;
    m_pPauseTimer = NULL;
    m_pAnimationTimer = NULL;
    m_pMoviePlayer = NULL;
    m_bEnableMouseAtEndOfLoadModuleMovie = FALSE;
    m_nPageInternet = 0;
    m_bApplicationIdsMatch = FALSE;
    m_bInStartNewModule = FALSE;
    m_bSendAreaLoadedMessageAfterMovie = FALSE;
    m_fCameraZoom = 0.0f;
    m_fCameraYawDelta = 0.0f;
    m_fCameraPitchDelta = 0.0f;
    m_oidLastDialogSpeaker = CGameObjectArray::INVALIDOBJID;
    m_pMenuMusic = NULL;
    m_pLoadMusic = NULL;
    m_bRenderTilePathNodes = FALSE;
    m_bSaveStallEventSuppressed = FALSE;
    m_pWalkToRingVFX = NULL;
    m_bModuleServicesPending = FALSE;
    m_bExitGame = FALSE;
    m_bExitGamePending = FALSE;
    m_bReachedMainMenu = FALSE;
    m_bShowWalkToRingVFX = FALSE;
#ifdef _XBOX
    m_nCodeWord = 0;
#endif
    m_bEndGamePending = FALSE;
    m_bShowEndGameDeathMessage = TRUE;
    m_nCharacterExportState = CHARACTER_EXPORT_IDLE;
    m_bShutDownToMainMenuPending = FALSE;
    m_bOptionsPanelOpen = FALSE;
    m_pMiniGameObjectArray = new CSWMiniGameObjectArray;
    m_pSWParty = new CSWParty;
    m_nAreaNotReadyToDisplay = 1;
    m_fDriveActionDelay = -1.0f;
    m_pPlayerControl = NULL;
    m_nControlType = 1;
    m_nGameOver = 0;
    m_bGameOverPending = TRUE;
    m_nDeathSequenceLastTime = (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    m_fDeathSequenceElapsed = 0.0f;
    m_fDeathSequenceScale = 0.0f;
    m_oidLastPartyMemberTempKilled = OBJECT_INVALID;
    m_nLastTarget = OBJECT_INVALID;
#ifndef _XBOX
    m_oidLastClickedOnTarget = OBJECT_INVALID;
#endif
    m_bCanSendDialog = FALSE;
    m_nCanSendDialogTime = 0;
    m_bDialogSent = FALSE;
    m_bDialogModelsSent = FALSE;
    m_sLoadScreenImage = "";
    m_bShowLoadScreen = FALSE;
    m_nLoadFromIFO = 0;
    m_bRunScript = FALSE;
    m_bGuiGameSlow = FALSE;
#ifdef _XBOX
    m_bMinGlobalRim = FALSE;
#endif
    m_nLoadingSaveGame = 0;
    m_oidFutureLeader = OBJECT_INVALID;
    m_oidInvisibleTarget = OBJECT_INVALID;
    m_fTargetInvisibleTime = 0;
    m_fMovingTargetTime = 0.0f;
    m_fStatusSummaryDelay = 0.0f;
    m_fEndGamePendingDelay = 0.0f;
    m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame = 0;
#ifndef _XBOX
    m_bTogglePause = FALSE;
#endif
#ifdef _XBOX
    m_PauseFlags.m_Bits.m_bAutoPaused = 0;
#else
    m_AutoPauseFlags.m_Bits.m_bAutoPaused = 0;
#endif
    m_fEnemyAutoPauseDelay = 0.0f;
    m_fEnemyAutoPauseTimer = 0.0f;
    m_fCombatAutoPauseTimer = 0.0f;
    m_fMineSightedTime = 0;
    m_nDelayedAutoPauseType = AUTO_PAUSE_TYPE_UNSET;
    m_fEnemyAutoPauseCooldown = 0.0f;
    m_nEnemyAutoPauseCount = 0;
    m_nVideoEffect = CLIENT_VIDEO_EFFECT_DISABLED;
    m_oidTutorialInstigator = OBJECT_INVALID;
    m_oidTutorialTarget = OBJECT_INVALID;
    m_nTutorialActionParam = 0;
    m_nTutorialReason = TUTORIAL_REASON_UNSET;
    m_oidCachedCreature = OBJECT_INVALID;
    m_pCachedCreature = NULL;
#ifndef _XBOX
    m_nLastMouseY = 0;
    m_nLastMouseX = 0;
    m_nMouseY = 0;
    m_nMouseX = 0;
    m_nMouseHidden = 0;
    m_fMouseHideTime = -1.0f;
#endif
    m_nAttackMashTutorialTimer = 0;
    memset(m_aLoadSteps, 0, 5);
    memset(m_aLiveContentNames, 0, sizeof(m_aLiveContentNames));
    m_nLoadScreenHintUpdateTimer = 0;
    m_nLoadScreenStartTime = 0;
    m_nGamePlayHint = 0;
    memset(m_anStoryHint, 0, sizeof(m_anStoryHint));
    m_bMainMenuTransition = FALSE;
    m_PauseFlags.m_Bits.m_bLastTargetChanged = 0;
    m_PauseFlags.m_Bits.m_bAnyButtonSkipsMovie = 0;
    m_fTargetChanging = 0.0f;
    m_pClientOptions = new CClientOptions;
    m_nModuleResourcesLoaded = 0;
    m_bEndGameInputLocked = FALSE;
    m_nEndGameInputLockTime = 0;
    m_pEvilEndingHackSound = NULL;
#ifndef _XBOX
    m_oidMouseOverTarget = OBJECT_INVALID;
    m_bCharacterChangeInProgress = FALSE;
    m_bCreditSequenceInProgress = FALSE;
    m_bEvilEndingHackInProgress = FALSE;
    m_nSuperModelSet = 1;
    m_nSoundPausedByCombat = 0;
#else
    m_bCharacterChangeInProgress = FALSE;
    m_nSuperModelSet = 1;
    m_nSoundPausedByCombat = 0;
#endif
}
// PC 0x006483D0 GOG 0x00648280 Xbox 0x00028720
CClientExoAppInternal::~CClientExoAppInternal()
{
    if (m_pSWParty != NULL)
    {
        delete m_pSWParty;
        m_pSWParty = NULL;
    }
    if (m_pPauseExclusionList != NULL)
    {
        delete m_pPauseExclusionList;
    }
    if (m_pMiniGameObjectArray != NULL)
    {
        delete m_pMiniGameObjectArray;
        m_pMiniGameObjectArray = NULL;
    }
    if (m_pEvilEndingHackSound != NULL)
    {
        delete m_pEvilEndingHackSound;
        m_pEvilEndingHackSound = NULL;
    }
}
#ifndef _XBOX
void CClientExoAppInternal::DisplayMainMenu(BOOL bScanContent)  // PC 0x00648720 GOG 0x006485D0
{
    if (m_pMainMenu != NULL && m_pSWGuiManager->PanelExists(m_pMainMenu))
    {
        return;
    }

    if (m_pStartupPanel != NULL)
    {
        if (m_pSWGuiManager->PanelExists(m_pStartupPanel))
        {
            CSWGuiPanel* pPanel = m_pStartupPanel;
            pPanel->m_bDeferredRemoval = 0;
            pPanel->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
        }
        else
        {
            delete m_pStartupPanel;
        }
        m_pStartupPanel = NULL;
    }

    if (m_pMainMenu != NULL)
    {
        m_pMainMenu->SetToBeRemoved(FALSE);
        CSWGuiPanel* pPanel = m_pMainMenu;
        pPanel->m_bDeferredRemoval = 0;
        pPanel->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
        m_pMainMenu = NULL;
    }

    m_pMainMenu = new CSWGuiMainMenu(m_pSWGuiManager);
    SetInputClass(INPUT_CLASS_GUI, TRUE);
    m_pSWGuiManager->AddPanel(m_pMainMenu,
                             SWGUI_PANEL_FLAG_MODAL, TRUE);
    StartMenuMusic(TRUE, MENU_MUSIC_VOLUME, MENU_MUSIC_PRIORITY_GROUP);
    if (m_bMainMenuTransition == TRUE)
    {
        m_bMainMenuTransition = FALSE;
    }
    m_pGuiInGame->SetGlobalUnpauseableState(FALSE);
}
#endif

// Dead code: not in the PC executable
void CClientExoAppInternal::DisplayStartScreen()  // Xbox 0x00028BC0
{
#ifdef _XBOX
    int nMovieResult;

#endif
    if (m_pStartupPanel == NULL)
    {
        m_pStartupPanel = new CSWGuiStartScreen(m_pSWGuiManager);
    }

#ifdef _XBOX
    if (m_pLegalScreen != NULL)
    {
        m_pLegalScreen->SetImage("");
        m_pSWGuiManager->RemovePanel(m_pLegalScreen);
        if (m_pLegalScreen != NULL)
        {
            delete m_pLegalScreen;
        }
        m_pLegalScreen = NULL;
        g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:LEGAL");
        g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:LEGALDX");
    }

    PlayMovie("Trailer", nMovieResult, TRUE, FALSE);
#endif
    m_pSWGuiManager->AddPanel(m_pStartupPanel,
                              SWGUI_PANEL_FLAG_MODAL, TRUE);
    SetInputClass(INPUT_CLASS_GUI, TRUE);
    StartMenuMusic(TRUE, MENU_MUSIC_VOLUME, MENU_MUSIC_PRIORITY_GROUP);
}

// Dead code: not in the PC executable
void CClientExoAppInternal::HandleCDKeyPanelExit(BOOL bExit)
{
}
#include "nwcjournalinl.h"
// PC 0x0064ECB0 GOG 0x0064EB60 Xbox 0x0002F4F0
void CClientExoAppInternal::StallServerCode()
{
    CSWReentrantServerStats* pStats = g_pAppManager->m_pReentrantServerStats;

    if (pStats->m_bOperationStartPending == TRUE)
    {
        pStats->m_bOperationStartPending = FALSE;
    }
    else if (pStats->m_bOperationEndPending == TRUE)
    {
        pStats->m_bOperationEndPending = FALSE;
        pStats = g_pAppManager->m_pReentrantServerStats;
        pStats->m_bOperationActive = FALSE;
        pStats->m_nOperation = 0;

        if (m_bShutDownToMainMenuPending)
        {
            ShutDownToMainMenu();
        }

        m_bShutDownToMainMenuPending = FALSE;
    }
}
// PC 0x00648910 GOG 0x006487C0 Xbox 0x00028D00
void CClientExoAppInternal::ShutDownToMainMenu()
{
    CGameObject* pObject = NULL;

    if (m_bExitGamePending)
    {
        m_bExitGame = TRUE;
    }

    g_pAppManager->DestroyServer();

    if (m_pModule != NULL)
    {
        CSWCArea* pArea = m_pModule->m_pArea;
        if (pArea != NULL)
        {
            m_pGameObjectArray->Delete(pArea->GetId(), &pObject);
            pArea->UnloadArea();
        }

        UnloadModule();
    }

    if (!m_bExitGamePending)
    {
        DisplayMainMenu(FALSE);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
        m_bStartMenuMusicOnMovieEnd = TRUE;
        StartMenuMusic(TRUE, MENU_MUSIC_VOLUME, MENU_MUSIC_PRIORITY_GROUP);

        if (m_bLoadBarState)
        {
            g_pAppManager->m_pReentrantServerStats->m_bOperationEndPending = FALSE;
            CSWReentrantServerStats* pStats =
                g_pAppManager->m_pReentrantServerStats;
            pStats->m_bOperationActive = FALSE;
            pStats->m_nOperation = 0;
            m_bLoadBarState = FALSE;
        }
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::ShowServerMem()
{
    if (m_pSWCMessage != NULL)
    {
        m_pSWCMessage->SendPlayerToServerCheat_ShowServerMem();
    }
}

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::IsHostingServer()
{
    return TRUE;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::AddQueuedAnim(const CExoString& sObject, unsigned short nAnimation, float fSpeed, BOOL bLoop)
{
    CQueuedAnim* pAnim = new CQueuedAnim;
    pAnim->sAnimation = sObject;
    pAnim->fDuration = fSpeed;
    pAnim->bLooping = bLoop;
    pAnim->nAnimation = nAnimation;
    m_lstPlayerAnimations.AddTail(pAnim);
}
// PC 0x006489E0 GOG 0x00648890 Xbox 0x00028DD0
void CClientExoAppInternal::AddObjectModelDirectlyToIgnoreList(
    OBJECT_ID oidObject, List<CAurObject*>* pIgnoreList)
{
    CGameObject* pObject = GetGameObject(oidObject);

    if (pObject != NULL)
    {
        switch (pObject->m_nObjectType)
        {
        case SW_OBJECT_TYPE_CREATURE:
            AddCreatureModelDirectlyToIgnoreList(oidObject, pIgnoreList);
            break;
        case SW_OBJECT_TYPE_ITEM:
            AddItemModelDirectlyToIgnoreList(oidObject, pIgnoreList);
            break;
        default:
            AddSimpleObjectModelDirectlyToIgnoreList(oidObject, pIgnoreList);
            break;
        }
    }
}
// PC 0x00648A50 GOG 0x00648900 Xbox 0x00028E40
void CClientExoAppInternal::AddFeedbackMessage(unsigned short nType,
                                               CSWCCMessageData* pMessageData,
                                               const CExoString& sMessage)
{
    OBJECT_ID oidObject;
    CExoString sObjectName;
    BOOL bCombatMessage = FALSE;
    CExoString sFeedback("");
    CGuiInGame* pGuiInGame = m_pGuiInGame;
    CSWCCreature* pCreature = GetPlayerCreature();
    switch (nType)
    {
        case CSWSCreature::FEEDBACK_CANNOT_USE_SKILL:
        {
            sFeedback = GetGUIString(0x59Bu);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_COOLDOWN:
        {
            int nValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(0, CExoString(nValue));
            sFeedback = g_pSWTlkTable->Fetch(0x59Cu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_ANIMALEMPATHY_VALID_TARGETS:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_TAUNT_VALID_TARGETS:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_TAUNT_TARGET_IMMUNE:
        {
            sFeedback = GetGUIString(0);
            bCombatMessage = TRUE;
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_ITEM_TEXT:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, pMessageData->GetString(0));
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_ITEM_NOTICE:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, pMessageData->GetString(0));
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_COUNT:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nTokenValue = pMessageData->GetInteger(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(1, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(1, sObjectName);
            }
            g_pTlkTable->SetCustomToken(0, CExoString(nTokenValue));
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_PICKPOCKET_ATTEMPTING_TO_STEAL:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_PICKPOCKET_ATTEMPT_DETECTED:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_PICKPOCKET_STOLE_GOLD_TARGET:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SKILL_PICKPOCKET_TARGET_BROKE:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_HEAL_NO_AFFLICTION:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_HEAL_ALREADY_FULL:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_STEALTH_IN_COMBAT:
        {
            sFeedback = GetGUIString(0x5ACu);
            break;
        }
        case CSWSCreature::FEEDBACK_TARGET_MUST_BE_AWARE:
        {
            sFeedback = GetGUIString(0x594u);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_MOVE:
        {
            sFeedback = GetGUIString(0x595u);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_ATTACK_FRIEND:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_ATTACK_LINE_OF_SIGHT_BLOCKED:
        {
            sFeedback = GetGUIString(0x5ECu);
            break;
        }
        case CSWSCreature::FEEDBACK_WEIGHT_TOO_ENCUMBERED_TO_RUN:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_WEIGHT_TOO_ENCUMBERED_WALK_SLOW:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEVEL_UP:
        {
            sFeedback = GetGUIString(0x59Eu);
            break;
        }
        case CSWSCreature::FEEDBACK_INVENTORY_FULL:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CONTAINER_FULL:
        {
            sFeedback = GetGUIString(0x5EBu);
            break;
        }
        case FEEDBACK_TRAP_TRIGGERED:
        {
            sFeedback = GetGUIString(0x5B5u);
            break;
        }
        case CSWSCreature::FEEDBACK_HEALED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            int nTokenValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(1, nTokenValue);
            sFeedback = g_pSWTlkTable->Fetch(0x5D7u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_FORCE_POINTS_REGAINED:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            int nTokenValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(1, nTokenValue);
            sFeedback = g_pSWTlkTable->Fetch(0x407u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_GAINED:
        {
            int nAmount = pMessageData->GetInteger(0);
            sFeedback.Format("%s %i", GetGUIString(1536).CStr(), nAmount);
            break;
        }
        case CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_LOST:
        {
            int nAmount = pMessageData->GetInteger(0);
            sFeedback.Format("%s %i", GetGUIString(1537).CStr(), nAmount);
            break;
        }
        case FEEDBACK_MESSAGE_JOURNAL_UPDATED:
        {
            CExoString sItem = pMessageData->GetString(0);
            sFeedback.Format("%s %s", GetGUIString(CSWCJournal::STRREF_CSWCJOURNAL_QUESTENTRYADDED).CStr(), sItem.CStr());
            break;
        }
        case CSWSCreature::FEEDBACK_COMBAT_MODE_WEAPON_INVALID:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_LOCKED:
        {
            oidObject = pMessageData->GetObjectID(0);
            CExoString sSound;
            CSWCDoor* pDoor = g_pAppManager->GetClientExoApp()->GetDoorByGameObjectID(oidObject);
            CSWCPlaceable* pPlaceable = g_pAppManager->GetClientExoApp()->GetPlaceableByGameObjectID(oidObject);
            int nSoundAppearance;
            if (pDoor != NULL)
            {
                int nAppearance = pDoor->m_nAppearanceType;
                if (nAppearance == 0)
                {
                    int nGenericType = pDoor->m_nGenericType;
                    g_pRules->Get2DArrays()->m_pGenericDoors->GetINTEntry(nGenericType,
                        CTwoDimArrays::COL2DA_GENERICDOORS_SOUNDAPPTYPE, &nSoundAppearance);
                }
                else
                    g_pRules->Get2DArrays()->m_pDoorTypes->GetINTEntry(nAppearance,
                        CTwoDimArrays::COL2DA_DOORTYPES_SOUNDAPPTYPE, &nSoundAppearance);
                C2DA* pSoundTable = g_pRules->Get2DArrays()->m_pPlaceableSounds;
                pSoundTable->GetCExoStringEntry(nSoundAppearance,
                    CTwoDimArrays::COL2DA_PLACEABLESOUNDS_LOCKED, &sSound);
                if (sSound.GetLength() > 0)
                    g_pExoSound->Play3DOneShotSound(sSound, pDoor->m_vPosition,
                        1.5f, CExoSound::PRIORITY_GROUP_DOOR, 0, 0, 0.0f, 0.0f);
                pDoor->SetFeedbackInfo(GetGUIString(1439));
            }
            else if (pPlaceable != NULL)
            {
                int nAppearance = pPlaceable->m_nAppearance;
                g_pRules->Get2DArrays()->m_pPlaceables->GetINTEntry(nAppearance,
                    CTwoDimArrays::COL2DA_PLACEABLES_SOUNDAPPTYPE, &nSoundAppearance);
                C2DA* pSoundTable = g_pRules->Get2DArrays()->m_pPlaceableSounds;
                pSoundTable->GetCExoStringEntry(nSoundAppearance,
                    CTwoDimArrays::COL2DA_PLACEABLESOUNDS_LOCKED, &sSound);
                if (sSound.GetLength() > 0)
                    g_pExoSound->Play3DOneShotSound(sSound, pPlaceable->m_vPosition,
                        0.0f, CExoSound::PRIORITY_GROUP_DOOR, 0, 0, 0.0f, 0.0f);
                pPlaceable->SetFeedbackInfo(GetGUIString(1439));
            }
        }
        sFeedback = GetGUIString(1437);
        break;
        case CSWSCreature::FEEDBACK_OBJECT_ALREADY_UNLOCKED:
        {
            sFeedback = GetGUIString(0x596u);
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_KEY_REQUIRED:
        {
            sFeedback = GetGUIString(0x597u);
            break;
        }
        case CSWSCreature::FEEDBACK_KEY_USED:
        {
            sFeedback = GetGUIString(0x598u);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_EXCITED_CANT_REST:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_BEGINNING_REST:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_FINISHED_REST:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_CANCEL_REST:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_NOT_ALLOWED_IN_AREA:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_NOT_ALLOWED_ENEMIES:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_CANT_UNDER_THIS_EFFECT:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_TARGET_NOT_VISIBLE:
        {
            sFeedback = GetGUIString(0x599u);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_CNTRSPELL_TARGET_LOST_TARGET:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_CNTRSPELL_TARGET_ARCANE_SPELL_FAILURE:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_CANT_CAST:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_ARCANE_SPELL_FAILURE:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_ENTANGLE_CONCENTRATION_FAILURE:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_CNTRSPELL_TARGET_ENTANGLE_CONCENTRATION_FAILURE:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_SPELL_INTERRUPTED:
        {
            if (pCreature != NULL)
            {
                if (GetObjectName(pCreature->GetId(), sObjectName))
                    g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            else
            {
                sObjectName = sFeedback = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_USE_HANDS:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CAST_USE_MOUTH:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_NO_USES:
        {
            sFeedback = GetGUIString(0x59Au);
            break;
        }
        case CSWSCreature::FEEDBACK_DIALOG_TARGET_TOO_FAR:
        {
            sFeedback = GetGUIString(0x5ABu);
            break;
        }
        case CSWSCreature::FEEDBACK_DIALOG_TARGET_BUSY:
        {
            sFeedback = GetGUIString(0x593u);
            break;
        }
        case CSWSCreature::FEEDBACK_CONVERSATION_IN_COMBAT:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CHARACTER_INTRANSIT:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CHARACTER_OUTTRANSIT:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_COUNTER_PAIR:
        {
            int nValue = pMessageData->GetInteger(0);
            int nTokenValue = pMessageData->GetInteger(1);
            g_pTlkTable->SetCustomToken(0, nTokenValue);
            g_pTlkTable->SetCustomToken(1, nValue);
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_EQUIP_UNIDENTIFIED:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_EQUIP_MONK_ABILITIES:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_LEVEL_RESTRICTION:
        {
            sFeedback = GetGUIString(0x5BEu);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_PROFICIENCY_REQUIRED:
        {
            sFeedback = GetGUIString(0x5C3u);
            break;
        }
        case CSWSCreature::FEEDBACK_EQUIP_WEAPON_TOO_LARGE:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_ALIGNMENT_RESTRICTION:
        {
            sFeedback = GetGUIString(0x5E8u);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_CLASS_RESTRICTION:
        {
            sFeedback = GetGUIString(0x5E9u);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_RACE_RESTRICTION:
        {
            sFeedback = GetGUIString(0x5EAu);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_FEAT_RESTRICTION:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_GENDER_RESTRICTION:
        {
            sFeedback = GetGUIString(47993);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_ATTRIBUTE_RESTRICTION:
        {
            sFeedback = GetGUIString(117590);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_CNPC_RESTRICTION:
        {
            sFeedback = GetGUIString(130591);
            break;
        }
        case CSWSCreature::FEEDBACK_WEAPON_EQUIPPED_ONE_HANDED:
        {
            sFeedback = GetGUIString(0x5C5u);
            break;
        }
        case CSWSCreature::FEEDBACK_WEAPON_EQUIPPED_TWO_HANDED:
        {
            sFeedback = GetGUIString(0x5C4u);
            break;
        }
        case CSWSCreature::FEEDBACK_EQUIPPED_ITEM_SWAPPED:
        {
            sFeedback = GetGUIString(0x5C6u);
            break;
        }
        case CSWSCreature::FEEDBACK_EQUIP_ONE_CHAIN_WEAPON:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_AC_NATURAL_BONUS_ACTIVE:
        {
            sFeedback = GetGUIString(0x5DEu);
            break;
        }
        case CSWSCreature::FEEDBACK_AC_ARMOUR_BONUS_ACTIVE:
        {
            sFeedback = GetGUIString(0x5DFu);
            break;
        }
        case CSWSCreature::FEEDBACK_AC_SHIELD_BONUS_ACTIVE:
        {
            sFeedback = GetGUIString(0x5E0u);
            break;
        }
        case CSWSCreature::FEEDBACK_AC_DEFLECTION_BONUS_ACTIVE:
        {
            sFeedback = GetGUIString(0x5E1u);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_EQUIP_ARMOUR_IN_COMBAT:
        {
            sFeedback = GetGUIString(0x5E2u);
            break;
        }
        case CSWSCreature::FEEDBACK_EQUIP_RANGER_ABILITIES:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_DROP_ARMOUR_IN_COMBAT:
        {
            sFeedback = GetGUIString(0x5E3u);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_SELL_CONTAINER:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_SELL_PLOT_ITEM:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CANNOT_SELL_ITEM:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_NOT_ENOUGH_GOLD:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_TRANSACTION_SUCCEEDED:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY:
        {
            CExoString sDamage;
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            int nDamage = pMessageData->GetInteger(0);
            unsigned short nDamageType = (unsigned short)pMessageData->GetInteger(1);
            if ((nDamageType & DAMAGE_TYPE_BLUDGEONING) ||
                (nDamageType & DAMAGE_TYPE_PIERCING) ||
                (nDamageType & DAMAGE_TYPE_SLASHING))
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1423, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_UNIVERSAL)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1422, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_ACID)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1440, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_COLD)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1441, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_LIGHT_SIDE)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1442, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_ELECTRICAL)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1443, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_FIRE)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1444, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_DARK_SIDE)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1445, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_SONIC)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1446, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_ION)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1447, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_BLASTER)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(1448, NULL, 0, 0);
            }
            else if (nDamageType & DAMAGE_TYPE_POISON)
            {
                g_pTlkTable->SetCustomToken(0, "");
                sDamage = g_pSWTlkTable->Fetch(41902, NULL, 0, 0);
            }
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, sDamage);
            sFeedback = g_pSWTlkTable->Fetch(1458, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_RESISTED:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nTokenValue = pMessageData->GetInteger(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, CExoString(nTokenValue));
            sFeedback = g_pSWTlkTable->Fetch(0x5AEu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_RESISTANCE_REMAINING:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nTokenValue = pMessageData->GetInteger(0);
            int nTokenValue2 = pMessageData->GetInteger(1);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, CExoString(nTokenValue));
            g_pTlkTable->SetCustomToken(2, CExoString(nTokenValue2));
            sFeedback = g_pSWTlkTable->Fetch(0x5B0u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_REDUCTION:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nTokenValue = pMessageData->GetInteger(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, CExoString(nTokenValue));
            sFeedback = g_pSWTlkTable->Fetch(0x5AFu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_REDUCTION_REMAINING:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nTokenValue = pMessageData->GetInteger(0);
            int nTokenValue2 = pMessageData->GetInteger(1);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, CExoString(nTokenValue));
            g_pTlkTable->SetCustomToken(2, CExoString(nTokenValue2));
            sFeedback = g_pSWTlkTable->Fetch(0x5B1u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_ATTRIBUTE_REDUCED:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nAbility = pMessageData->GetInteger(0);
            int nAmount = pMessageData->GetInteger(1);
            float fDuration = pMessageData->GetFloat(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            unsigned long nStrRef = 0;
            switch (nAbility)
            {
                case CSWCCreatureStats::ABILITY_STRENGTH: nStrRef = 211; break;
                case CSWCCreatureStats::ABILITY_DEXTERITY: nStrRef = 212; break;
                case CSWCCreatureStats::ABILITY_CONSTITUTION: nStrRef = 213; break;
                case CSWCCreatureStats::ABILITY_WISDOM: nStrRef = 214; break;
                case CSWCCreatureStats::ABILITY_INTELLIGENCE: nStrRef = 215; break;
                case CSWCCreatureStats::ABILITY_CHARISMA: nStrRef = 216; break;
            }
            CExoString sAbility = g_pSWTlkTable->Fetch(nStrRef, NULL, 0, 0);
            g_pTlkTable->SetCustomToken(1, sAbility);
            g_pTlkTable->SetCustomToken(2, nAmount);
            g_pTlkTable->SetCustomToken(3, (int)fDuration);
            sFeedback = g_pSWTlkTable->Fetch(42408, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SPELL_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pMessageData->GetInteger(0));
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, pSpell->GetSpellNameText());
            sFeedback = g_pSWTlkTable->Fetch(1458, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_COUNTER:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nTokenValue = pMessageData->GetInteger(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pSWTlkTable->SetCustomToken(1, CExoString(nTokenValue));
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_COUNTER_REMAINING:
        {
            oidObject = pMessageData->GetObjectID(0);
            int nTokenValue = pMessageData->GetInteger(0);
            int nTokenValue2 = pMessageData->GetInteger(1);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pSWTlkTable->SetCustomToken(1, CExoString(nTokenValue));
            g_pSWTlkTable->SetCustomToken(2, CExoString(nTokenValue2));
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_WEAPON_INEFFECTIVE:
        {
            sFeedback = GetGUIString(0x5C1u);
            break;
        }
        case CSWSCreature::FEEDBACK_FEAT_USES_EXHAUSTED:
        {
            sFeedback = GetGUIString(0x5E6u);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_LEADER_CHANGED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x592u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_MEMBER_KICKED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_KICKED_YOU:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_ALREADY_CONSIDERING:
        {
            oidObject = pMessageData->GetObjectID(0);
            if ( GetObjectName(oidObject, sObjectName) )
            {
              g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            else
            {
            sObjectName = GetGUIString(649);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_ALREADY_INVOLVED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_SENT_INVITATION:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_RECEIVED_INVITATION:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_MEMBER_JOINED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x591u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_INVITATION_IGNORED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_YOU_IGNORED_INVITATION:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_INVITATION_REJECTED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_YOU_REJECTED_INVITATION:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_INVITATION_EXPIRED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_MEMBER_LEFT:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x590u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_YOU_LEFT:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_CANNOT_LEAVE_THE_ONE_PARTY:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_CANNOT_KICK_FROM_THE_ONE_PARTY:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_YOU_INVITED_NON_SINGLETON:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_NOT_SCROLL:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_CANT_LEARN_CLASS:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_CANT_LEARN_DIVINE:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_CANT_LEARN_LEVEL:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_CANT_LEARN_ABILITY:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_CANT_LEARN_OPPOSITION:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_CANT_LEARN_POSSESS:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_LEARN_SCROLL_CANT_LEARN_KNOWN:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_FORCE_POWER_NAME:
        {
            CExoString sSpell;
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pMessageData->GetInteger(0));
            if (pSpell != NULL)
                sSpell = pSpell->GetSpellNameText();
            g_pTlkTable->SetCustomToken(0, sSpell);
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_FLOATY_DATA:
        {
            int nValue = pMessageData->GetInteger(0);
            sFeedback = g_pSWTlkTable->Fetch(nValue, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_FLOATY_STRING:
        {
            sFeedback = pMessageData->GetString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_CUSTOM_STRING:
        {
            sFeedback = pMessageData->GetString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_RECEIVED:
        {
            int nValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(0, nValue);
            sFeedback = g_pSWTlkTable->Fetch(0xA5C6u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CHAT_TELL_PLAYER_NOT_FOUND:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_RECEIVED:
        {
            g_pTlkTable->SetCustomToken(0, pMessageData->GetString(0));
            sFeedback = g_pSWTlkTable->Fetch(0x5A9u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_LOST:
        {
            g_pTlkTable->SetCustomToken(0, pMessageData->GetString(0));
            sFeedback = g_pSWTlkTable->Fetch(0x5AAu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_INVENTORY_ITEM_DROPPED:
        {
            sFeedback = GetGUIString(0x5BCu);
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_USE_UNIDENTIFIED:
        {
            sFeedback = GetGUIString(0);
            break;
        }
        case CSWSCreature::FEEDBACK_GOLD_ADDED:
        {
            int nValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(0, CExoString(nValue));
            sFeedback = g_pSWTlkTable->Fetch(0x5D5u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_COMPONENTS_ADDED:
        {
            int nValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(0, CExoString(nValue));
            sFeedback = g_pSWTlkTable->Fetch(128117, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CHEMICALS_ADDED:
        {
            int nValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(0, CExoString(nValue));
            sFeedback = g_pSWTlkTable->Fetch(128118, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_GOLD_REMOVED:
        {
            int nValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(0, CExoString(nValue));
            sFeedback = g_pSWTlkTable->Fetch(0x5D6u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_ALIGNMENT_SHIFT:
        {
            int nShift = pMessageData->GetInteger(1);
            unsigned long nStrRef;
            if (nShift >= 10)
                nStrRef = 41921;
            else if (nShift >= 5)
                nStrRef = 41922;
            else
                nStrRef = 41923;
            CExoString sShift = GetGUIString(nStrRef);
            g_pTlkTable->SetCustomToken(0, sShift);
            CExoString sAlignment;
            switch (pMessageData->GetInteger(0))
            {
                case ALIGNMENT_LIGHT_SIDE:
                    sAlignment = GetGUIString(41924);
                    break;
                default:
                    sAlignment = GetGUIString(41925);
                    break;
            }
            g_pTlkTable->SetCustomToken(1, sAlignment);
            sFeedback = g_pSWTlkTable->Fetch(1471, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DISEASE_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5C7u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CRITICAL_HITS_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5C8u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DEATH_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_FEAR_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5C9u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_HORRIFIED_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0xA623u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CAu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARALYSIS_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CBu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_NEGATIVE_LEVEL_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CCu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_MIND_SPELLS_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CDu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_POISON_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CEu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SNEAK_ATTACK_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CFu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SLEEP_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D0u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DAZED_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CONFUSED_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D1u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_STUN_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D2u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_BLINDNESS_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DEAFNESS_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CURSED_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_ENTANGLE_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D3u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SILENCE_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SLOW_IMMUNITY:
        {
            bCombatMessage = TRUE;
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D4u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SCRIPT_REPORT:
        {
            CExoString sReport;
            CExoString sTag;
            oidObject = pMessageData->GetObjectID(0);
            sReport = pMessageData->GetString(0);
            sTag = pMessageData->GetString(1);
            CExoString sReason = GetGUIString(pMessageData->GetInteger(0));
            CExoString sObject;
            sObject.Format("OID: %08x, Tag: %s, %s", oidObject, sTag.CStr(), sReason.CStr());
            g_pTlkTable->SetCustomToken(0, sObject);
            g_pTlkTable->SetCustomToken(1, sReport);
            sFeedback = g_pSWTlkTable->Fetch(1496, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_ACTION_LIST_OVERFLOW:
        case CSWSCreature::FEEDBACK_ACTION_LIST_ERASED:
        {
            CExoString sObjectName;
            CExoString sTag;
            oidObject = pMessageData->GetObjectID(0);
            sTag = pMessageData->GetString(1);
            int nCount = pMessageData->GetInteger(0);
            int nLimit = pMessageData->GetInteger(1);
            CExoString sDetails;
            sDetails.Format("(%d > %d) OID: %08x, Tag: %s", nCount, nLimit, oidObject, sTag.CStr());
            g_pTlkTable->SetCustomToken(0, sDetails);
            if (nType == CSWSCreature::FEEDBACK_ACTION_LIST_ERASED)
                sFeedback = g_pSWTlkTable->Fetch(1500, NULL, 0, 0);
            else
                sFeedback = g_pSWTlkTable->Fetch(1497, NULL, 0, 0);
            sFeedback.CStr();

            goto FeedbackDone;
        }
        case CSWSCreature::FEEDBACK_EFFECT_LIST_OVERFLOW:
        case CSWSCreature::FEEDBACK_EFFECT_LIST_ERASED:
        {
            CExoString sObjectName;
            CExoString sTag;
            oidObject = pMessageData->GetObjectID(0);
            sTag = pMessageData->GetString(1);
            int nCount = pMessageData->GetInteger(0);
            int nLimit = pMessageData->GetInteger(1);
            CExoString sDetails;
            sDetails.Format("(%d > %d) OID: %08x, Tag: %s", nCount, nLimit, oidObject, sTag.CStr());
            g_pTlkTable->SetCustomToken(0, sDetails);
            if (nType == CSWSCreature::FEEDBACK_EFFECT_LIST_ERASED)
                sFeedback = g_pSWTlkTable->Fetch(1501, NULL, 0, 0);
            else
                sFeedback = g_pSWTlkTable->Fetch(1498, NULL, 0, 0);
            sFeedback.CStr();
            sFeedback.CStr();
            sDetails.CStr(); sFeedback.CStr();
            sDetails.CStr();
            goto FeedbackDone;
        }
        case CSWSCreature::FEEDBACK_AI_UPDATE_TIME_OVERFLOW:
        {
            CExoString sEvent;
            CExoString sTag;
            CExoString sScripts;
            oidObject = pMessageData->GetObjectID(0);
            sTag = pMessageData->GetString(1);
            sScripts = pMessageData->GetString(2);
            int nCount = pMessageData->GetInteger(0);
            int nLimit = pMessageData->GetInteger(1);
            int nAction = pMessageData->GetInteger(2);
            int nFlags = pMessageData->GetInteger(3);
            CExoString sDetails;
            sDetails.Format("(%d > %d) Scripts: (%s), Action: %d [Flags: %02x], OID: %08x, Tag: %s",
                nCount, nLimit, sScripts.CStr(), nAction, nFlags, oidObject, sTag.CStr());
            g_pTlkTable->SetCustomToken(0, sDetails);
            sFeedback = g_pSWTlkTable->Fetch(1499, NULL, 0, 0);
            sFeedback.CStr();
            goto FeedbackDone;
        }
        case CSWSCreature::FEEDBACK_GUI_ONLY_PARTY_LEADER_MAY_CLICK:
        {
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PAUSED:
        {
            sFeedback = g_pSWTlkTable->Fetch(0x5E4u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_UNPAUSED:
        {
            sFeedback = g_pSWTlkTable->Fetch(0x5E5u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SAVE_GAME_STARTED:
        {
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SAVE_GAME_FINISHED:
        {
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_REST_YOU_MAY_NOT_AT_THIS_TIME:
        {
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_GUI_CHAR_EXPORT_REQUEST_SENT:
        {
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case FEEDBACK_MESSAGE_CHARACTER_EXPORT_SUCCESS:
        {
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case FEEDBACK_MESSAGE_CHARACTER_EXPORT_FAILED:
        {
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
    }
    if (!sFeedback.IsEmpty())
    {
        sFeedback = sMessage + sFeedback;
        if (bCombatMessage)
            pGuiInGame->AppendToCombatBuffer(sFeedback, 0x80, 0);
        else
            pGuiInGame->AppendToMsgBuffer(sFeedback, 0x80, 0);
    }
FeedbackDone:
    delete pMessageData;
}
// PC 0x0064E670 GOG 0x0064E520 Xbox 0x0002D7C0
BOOL CClientExoAppInternal::PlayLoadModuleMovies()
{
#ifdef _XBOX
    if (m_pMoviePlayer == NULL)
    {
        return FALSE;
    }
#else
    if (m_pMoviePlayer == NULL || m_bMovieDisabled)
    {
        return FALSE;
    }
#endif

    CExoArrayList<CExoString> lstMovies(
        *g_pAppManager->GetClientExoApp()->GetMoveToModuleMovies());

    if (lstMovies.num > 0)
    {
        if (g_pAppManager->GetServerExoApp() != NULL)
        {
            g_pAppManager->GetClientExoApp()->GetWorldTimer()->PauseWorldTimer();
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->PauseWorldTimer();
            m_pGuiInGame->SetGlobalUnpauseableState(TRUE);
            g_pExoInput->ClearEvents();
#ifdef _XBOX
            g_pExoInput->CoolDownEvent(INPUT_EVENT_MOVIE_BACK_BUTTON, MOVIE_SKIP_COOLDOWN);
            g_pExoInput->CoolDownEvent(INPUT_EVENT_MOVIE_B_BUTTON, MOVIE_SKIP_COOLDOWN);
#endif
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
        }

#ifdef _XBOX
        ShowLoadScreen(TRUE, TRUE, FALSE);
        m_pMoviePlayer->ShowFadePanel();
        m_pMoviePlayer->PlayMoviesAsync(lstMovies, 0);
#else
        ChangeResolutionForMovie();
        ShowLoadScreen(TRUE, TRUE, FALSE);
        m_pMoviePlayer->ShowFadePanel();
        m_pMoviePlayer->PlayMoviesAsync(lstMovies, 0, NULL);
#endif
        Sleep(0);
        m_bEnableMouseAtEndOfLoadModuleMovie = TRUE;
        return TRUE;
    }

    return FALSE;
}
// PC 0x006426F0 GOG 0x006425A0 Xbox 0x000231A0
void CClientExoAppInternal::ShowLoadScreen(BOOL bFade, BOOL bPlayMusic, BOOL bSaving)
{
    if (g_pExoSound != NULL)
    {
        if (bSaving)
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
        else if (m_sLoadMusic != "")
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);
    }

    if (m_bShowLoadScreen && m_sLoadScreenImage.GetLength())
    {
        if (m_pGuiLoadScreen == NULL)
            m_pGuiLoadScreen = new CSWGuiLoadScreen(m_pSWGuiManager);

#ifdef _XBOX
        m_pGuiLoadScreen->SetImage(m_sLoadScreenImage);
#else
        CResRef cImage(m_sLoadScreenImage);
        m_pGuiLoadScreen->SetImage(cImage);
#endif
        m_pGuiLoadScreen->SetSaving(bSaving);

        if (m_pSWGuiManager != NULL && !m_pSWGuiManager->PanelExists(m_pGuiLoadScreen))
        {
            m_nLoadScreenStartTime = g_pExoBase->m_pcExoTimers->GetLowResolutionTimer();
            if (bFade && m_pGuiInGame != NULL)
            {
                Vector vBlack(0.0f, 0.0f, 0.0f);
                m_pGuiInGame->StartGlobalFade(FALSE, 0.0f, 0.0f, vBlack);
            }
            m_pSWGuiManager->AddPanel(m_pGuiLoadScreen, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }

        SetInputActive(FALSE, FALSE);
#ifndef _XBOX
        HideMouse(CLIENT_MOUSE_HIDE_LOAD_SCREEN);
#endif
        if (bPlayMusic)
            StartLoadMusic();
    }
}

#ifdef _XBOX
void CClientExoAppInternal::HideLoadScreen(BOOL bFade, BOOL bStopLoadMusic)  // Xbox 0x00023340
{
#else
void CClientExoAppInternal::HideLoadScreen(BOOL bFade, BOOL bStopLoadMusic,
                                           BOOL bUpdateScreen)  // PC 0x006428D0 GOG 0x00642780
{
    ShowMouse(CLIENT_MOUSE_HIDE_LOAD_SCREEN);
#endif

    if (m_pGuiLoadScreen != NULL && m_pSWGuiManager != NULL)
    {
        if (bFade)
        {
            Vector vBlack(0.0f, 0.0f, 0.0f);
            m_pGuiInGame->StartGlobalFade(FALSE, 0.0f, 0.0f, vBlack);
        }

        m_pSWGuiManager->PopModalPanel();
#ifdef _XBOX
        m_pSWGuiManager->RemovePanel(m_pGuiLoadScreen);
#else
        if (m_pSWGuiManager->RemovePanel(m_pGuiLoadScreen))
        {
            m_pGuiLoadScreen->AddHintToMessageBuffer();
        }
#endif

        m_pGuiLoadScreen->m_pbProgress.SetCurValue(0);
        m_pGuiLoadScreen->SetBackground("");
#ifdef _XBOX
        if (g_pExoInput != NULL)
        {
            g_pExoInput->SetActive(TRUE);
        }
#else
        SetInputActive(TRUE, FALSE);
#endif

#ifdef _XBOX
        if (!bFade)
#else
        if (!bFade && bUpdateScreen)
#endif
        {
            float afClearColor[4];
            AurGetClearColor(afClearColor);
            AurSetClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
            AurSetClearColor(afClearColor[0], afClearColor[1], afClearColor[2],
                             afClearColor[3]);
        }
    }
}

#ifdef _XBOX

BOOL CClientExoAppInternal::AddMoveToModuleMovie(const CExoString& sMovie)  // Xbox 0x00024CC0
{
    if (sMovie != "")
    {
        int nAlias = sMovie.Find(":");
        if (nAlias != -1)
        {
            m_aMoveToModuleMovies.AddUnique(sMovie);
            return TRUE;
        }

        CExoString sFileName;
        CExoString sAlias;
        sFileName.Format("MOVIES:%s", sMovie.CStr());
        BOOL bFound = FALSE;
        CExoFile* pFile = new CExoFile(sFileName, RESTYPE_BIK, "rb");

        if (!pFile->FileOpened())
        {
            for (int nPackage = 1; nPackage < CTlkTable::NUM_CONTENT_PKGS; nPackage++)
            {
                if (pFile != NULL)
                {
                    delete pFile;
                    pFile = NULL;
                }

                sAlias.Format("LIVE%d", nPackage);
                if (g_pExoBase->m_pcExoAliasList->GetAliasPath(sAlias).GetLength())
                {
                    sFileName.Format("LIVE%d:movies\\%s", nPackage, sMovie.CStr());
                    pFile = new CExoFile(sFileName, RESTYPE_BIK, "rb");
                    if (pFile->FileOpened())
                    {
                        bFound = TRUE;
                        break;
                    }
                }
            }
        }
        else
        {
            bFound = TRUE;
        }

        if (pFile != NULL)
        {
            delete pFile;
        }

        if (bFound)
        {
            sFileName = g_pExoBase->m_pcExoAliasList->ResolveFileName(sFileName, RESTYPE_BIK);
            m_aMoveToModuleMovies.AddUnique(sFileName);
            m_pClientOptions->SetMovieShown(sMovie, TRUE);
            return TRUE;
        }
    }
    return FALSE;
}
#else
BOOL CClientExoAppInternal::AddMoveToModuleMovie(const CExoString& sMovie)  // PC 0x0064E7C0 GOG 0x0064E670
{
    return AddMovieToExoArrayList(sMovie, m_aMoveToModuleMovies);
}
#endif
// PC 0x0064E7E0 GOG 0x0064E690 Xbox 0x0002D8E0
void CClientExoAppInternal::AddFloatyText(OBJECT_ID oidObject,
                                        unsigned char nType, int nValue)
{
    CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions == NULL || pOptions->m_bFloatingNumbers)
    {
        Vector vColor;
        CExoString sText;
        float fDuration;
        switch (nType)
        {
        case FLOATY_TEXT_HEAL:
            sText = nValue;
            vColor = CGuiInGame::COLOR_GREEN;
            fDuration = 1.5f;
            break;
        case FLOATY_TEXT_DAMAGE:
            sText = nValue;
            vColor = CGuiInGame::COLOR_RED;
            fDuration = 1.5f;
            break;
        case FLOATY_TEXT_MISS:
            sText = GetGUIString(STRREF_FLOATY_MISS);
            vColor = CGuiInGame::COLOR_WHITE;
            fDuration = 1.5f;
            break;
        case FLOATY_TEXT_XP:
            sText.Format("%s %d", GetGUIString(STRREF_FLOATY_XP).CStr(), nValue);
            vColor = CGuiInGame::COLOR_PURPLE;
            fDuration = 3.0f;
            break;
        case FLOATY_TEXT_LEVEL:
            sText.Format("%s %d", GetGUIString(STRREF_FLOATY_LEVEL).CStr(), nValue);
            vColor = CGuiInGame::COLOR_ORANGE;
            fDuration = 3.0f;
            break;
        case FLOATY_TEXT_SNEAK_ATTACK:
            sText = GetGUIString(STRREF_FLOATY_SNEAK_ATTACK);
            vColor = CGuiInGame::COLOR_WHITE;
            fDuration = 1.5f;
            break;
        case FLOATY_TEXT_SPOTTED:
            sText = GetGUIString(STRREF_FLOATY_SPOTTED);
            vColor = CGuiInGame::COLOR_WHITE;
            fDuration = 1.5f;
            break;
        default:
            return;
        }
        m_pGuiInGame->AddFloatyText(oidObject, sText, vColor, fDuration);
    }
}

#ifdef _XBOX

int CClientExoAppInternal::PlayMovie(const CExoString& sMovie, int& nResult,  // Xbox 0x00024FA0
                                     BOOL bAnyButtonSkips, BOOL bNoMusic, int nSoundModeFlags)
{
    m_PauseFlags.m_Bits.m_bAnyButtonSkipsMovie = bAnyButtonSkips;

    if (!sMovie.CompareNoCase("XXX_PLAYMOVIEQUEUE") && !AddMoveToModuleMovie(sMovie))
    {
        return 0;
    }

    g_pExoInput->SetRumble(0, 0.0f, 0.0f, 500);
    AurReleaseFrameTexture();
    m_pGuiInGame->SetGlobalUnpauseableState(TRUE);
    nResult = 0;
    CExoString sRepeat("F0");
    CExoString sCurrent;
    BOOL bInputActive = g_pExoInput->GetActive();

    if (!bInputActive && g_pExoInput != NULL)
    {
        g_pExoInput->SetActive(TRUE);
    }

    g_pExoInput->ClearEvents();
    g_pExoInput->CoolDownEvent(INPUT_EVENT_MOVIE_BACK_BUTTON, MOVIE_SKIP_COOLDOWN);
    g_pExoInput->CoolDownEvent(INPUT_EVENT_MOVIE_B_BUTTON, MOVIE_SKIP_COOLDOWN);

    do
    {
        if (nSoundModeFlags)
        {
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL, nSoundModeFlags);
        }
        else
        {
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
        }
        m_pMoviePlayer->ShowFadePanel();
        m_pMoviePlayer->PlayMoviesAsync(m_aMoveToModuleMovies, 0);
        nResult = WaitForMovie();
    } while (sRepeat == sCurrent);

    if (!bInputActive)
    {
        if (g_pExoInput != NULL)
        {
            g_pExoInput->SetActive(FALSE);
        }
        TurnOffKeyboardModal();
    }

    m_pGuiInGame->SetGlobalUnpauseableState(FALSE);
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    m_pClientOptions->SetMovieShown(sMovie, TRUE);
    m_PauseFlags.m_Bits.m_bAnyButtonSkipsMovie = 0;
    return 1;
}

#else
int CClientExoAppInternal::PlayMovie(const CExoString& sMovie, int& nResult, BOOL bAnyButtonSkips,  // PC 0x0064ED10 GOG 0x0064EBC0
                                     BOOL bNoMusic, int nSoundModeFlags)
{
    if (m_bMovieDisabled)
    {
        return 0;
    }

    if (!AddMovieToExoArrayList(sMovie, m_aMoveToModuleMovies))
    {
        return 0;
    }

    return PlayMoviesInExoArrayList(m_aMoveToModuleMovies, nResult, 1, 0, NULL,
                                    nSoundModeFlags);
}

#ifndef _XBOX
int CClientExoAppInternal::PlayMovieQueue(int nFlags)  // PC 0x0064ED60 GOG 0x0064EC10
{
    int nMovie;
    int nResult = PlayMoviesInExoArrayList(m_aMovieQueue, nMovie, 0, nFlags,
                                           &m_aMovieQueueFlags, 0);
    int& nMovies = m_aMovieQueue.num;
    nMovies = 0;
    m_aMovieQueueFlags.num = 0;

    return nResult;
}

const unsigned long LEGAL_SCREEN_MIN_SHOW_TIME = 2000;

void CClientExoAppInternal::BeginIntro()  // PC 0x0064EDA0 GOG 0x0064EC50
{
    if (!m_bSkipIntro)
    {
        AddMovieToMovieQueue("leclogo", 1);
        AddMovieToMovieQueue("obsidianent", 1);
        int nMovie;
        CExoArrayList<int>* pFlags = &m_aMovieQueueFlags;
        CExoArrayList<CExoString>* pMovies = &m_aMovieQueue;
        PlayMoviesInExoArrayList(*pMovies, nMovie, 0, 1, pFlags, 0);
        pMovies->num = 0;
        pFlags->num = 0;

        if (m_pLegalScreen == NULL)
        {
            m_pLegalScreen = new CSWGuiLegalScreen(m_pSWGuiManager,
                                                   LEGAL_SCREEN_MIN_SHOW_TIME);
        }

        m_pSWGuiManager->AddPanel(m_pLegalScreen, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pLegalScreen->SetImage("legal");
        m_pLegalScreen->SetImage("");
        m_pSWGuiManager->RemovePanel(m_pLegalScreen);
        delete m_pLegalScreen;
        m_pLegalScreen = NULL;
    }
}
#endif
// PC 0x0064EB10 GOG 0x0064E9C0
int CClientExoAppInternal::PlayMoviesInExoArrayList(
    CExoArrayList<CExoString>& lstMovies, int& nResult, int nWait, int nMode,
    CExoArrayList<int>* lstSkippable, int nSoundModeFlags)
{
    if (m_bMovieDisabled)
    {
        return 0;
    }

    m_pGuiInGame->SetGlobalUnpauseableState(TRUE);
    nResult = 0;

    BOOL bInputActive = g_pExoInput->GetActive();

    if (!bInputActive)
    {
        if (g_pExoInput != NULL)
        {
            g_pExoInput->SetActive(TRUE);
        }

        ShowMouse(0);
    }

    g_pExoInput->ClearEvents();
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL,
                              nSoundModeFlags);
    HideMouse(8);
    ChangeResolutionForMovie();
    m_pMoviePlayer->ShowFadePanel();
    m_pMoviePlayer->PlayMoviesAsync(lstMovies, nMode, lstSkippable);
    Sleep(0);
    nResult = WaitForMovie(nWait);
    RestoreResolutionFromMovie();
    ShowMouse(8);
    m_pMoviePlayer->HideFadePanel();
    lstMovies.num = 0;

    if (lstSkippable != NULL)
    {
        lstSkippable->num = 0;
    }

    if (!bInputActive)
    {
        if (g_pExoInput != NULL)
        {
            g_pExoInput->SetActive(FALSE);
        }

        TurnOffKeyboardModal();
    }

    m_pGuiInGame->SetGlobalUnpauseableState(FALSE);

    return 1;
}
// PC 0x00642A00 GOG 0x006428B0
int CClientExoAppInternal::WaitForMovie(int nFlags)
{
    int nPumpCount = 0;
    BOOL bCancelled = FALSE;
    BOOL bInputActive = g_pExoInput->GetActive();
    BOOL bRenderWindowActive = g_bRenderWindowActive;

    SetInputActive(TRUE, FALSE);

    if (m_bEvilEndingHackInProgress)
    {
        if (m_pEvilEndingHackSound != NULL)
        {
            m_pEvilEndingHackSound->Stop();
            delete m_pEvilEndingHackSound;
        }

        CResRef cNoTrack("");
        g_pAppManager->GetClientExoApp()->GetInGameGui()->LoadAmbientTrackForDialog(cNoTrack);
        m_pEvilEndingHackSound = new CExoStreamingSoundSource;
        m_pEvilEndingHackSound->SetVolume(
            (unsigned char)(g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume * 1.27f));
        CResRef cEvilEnding("evil_ending");
        m_pEvilEndingHackSound->Play(cEvilEnding, RESTYPE_MP3, FALSE, TRUE, FALSE);
    }

    while (IsMoviePlaying() == TRUE)
    {
        if (nPumpCount == 500 && !bCancelled)
        {
            messagepump();
            if (m_bExitGamePending == TRUE)
            {
                if (m_pMoviePlayer != NULL)
                {
                    m_pMoviePlayer->CancelMovie(1, FALSE);
                }
                bCancelled = TRUE;
            }
            nPumpCount = 0;
        }
        else
        {
            nPumpCount++;
        }
    }

    if (nFlags)
    {
        g_pAppManager->GetClientExoApp()->RemoveMoveToModuleMovies();
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
        if (m_bEnableMouseAtEndOfLoadModuleMovie)
        {
            m_pGuiInGame->SetGlobalUnpauseableState(FALSE);
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
            CWorldTimer* pClientTimer = g_pAppManager->GetClientExoApp()->GetWorldTimer();
            pClientTimer->UnpauseWorldTimer();
            CWorldTimer* pServerTimer = g_pAppManager->GetServerExoApp()->GetWorldTimer();
            pServerTimer->UnpauseWorldTimer();
            m_bEnableMouseAtEndOfLoadModuleMovie = FALSE;
        }
    }

    if (g_bRenderWindowActive == bRenderWindowActive)
    {
        SetInputActive(bInputActive, FALSE);
    }

    ShowMouse(8);
    return 0;
}
// PC 0x00642C80 GOG 0x00642B30
void CClientExoAppInternal::ShutDownMoviePlayer()
{
    if (m_pMoviePlayer != NULL)
    {
        while (m_pMoviePlayer->IsMoviePlaying() == TRUE)
        {
            m_pMoviePlayer->CancelMovie(1, TRUE);
            Sleep(5);
        }

        delete m_pMoviePlayer;
        m_pMoviePlayer = NULL;
    }
}
#endif
// PC 0x00642CF0 GOG 0x00642BA0 Xbox 0x00023650
void CClientExoAppInternal::RunDeathSequence()
{
    m_nGameOver = 1;
    m_bGameOverPending = TRUE;
    m_pSWGuiManager->HideAllPanels();
    m_pGuiInGame->DisplayDeathMessage();

    CSWCCreature* pCreature =
        GetCreatureByGameObjectID(m_oidLastPartyMemberTempKilled);
    if (m_pModule != NULL && pCreature != NULL)
    {
        CAurCamera* pCamera = m_pModule->GetCamera();
        if (pCamera != NULL)
        {
            pCamera->SetBehavior(new CSWCameraDeath(
                pCamera->AsCAurObject(), pCreature->GetCameraFollowPart()));
        }
    }

    Vector vZero;
    m_pGuiInGame->StartGlobalFade(FALSE, 12.0f, 1.0f, vZero);
}

#ifndef _XBOX
#endif
// PC 0x00642E10 GOG 0x00642CC0 Xbox 0x00023740
int CClientExoAppInternal::StopRumblePattern(int nPattern)
{
    for (int i = 0; i < m_aRumbleInstances.num; i++)
    {
        if (m_aRumbleInstances.element[i].m_nPattern == nPattern)
        {
            m_aRumbleInstances.DelIndex(i);
            return 1;
        }
    }

    return 0;
}
#ifndef _XBOX
void CClientExoAppInternal::UpdateRumble(float fDeltaTime)  // PC 0x00642E60 GOG 0x00642D10
{
    float fLeftMagnitude = 0.0f;
    float fRightMagnitude = 0.0f;
    if (fDeltaTime > 0.0f && !m_nAreaNotReadyToDisplay &&
        !m_pGuiInGame->IsGlobalFadeObscuring() &&
        !m_pGuiInGame->IsGlobalFading() && !GetLoadScreenVisible())
    {
        for (int i = m_aRumbleInstances.num - 1; i >= 0; i--)
        {
            CSWRumbleInstance& cInstance = m_aRumbleInstances.element[i];
            if (cInstance.m_bFirstUpdate)
                cInstance.m_bFirstUpdate = FALSE;
            else
                cInstance.m_fTime += fDeltaTime;

            float fLeft;
            float fRight;
            if (!m_aRumblePatterns.element[cInstance.m_nPattern].GetMagnitudes(
                    cInstance.m_fTime, fLeft, fRight))
                m_aRumbleInstances.DelIndex(i);
            else
            {
                fLeftMagnitude = fLeftMagnitude > fLeft ? fLeftMagnitude : fLeft;
                fRightMagnitude = fRightMagnitude > fRight ? fRightMagnitude : fRight;
            }
        }
    }
    g_pExoInput->SetRumble(0, fLeftMagnitude, fRightMagnitude,
                          CLIENT_RUMBLE_DURATION);
}
#endif
void CClientExoAppInternal::UpdateHostileHilite(float fElapsedTime)  // PC 0x00642FA0 GOG 0x00642E50 Xbox 0x000238F0
{
    for (int i = m_aHostileHilites.num - 1; i >= 0; i--)
    {
        m_aHostileHilites[i].m_fTimeRemaining -= fElapsedTime;
        if (m_aHostileHilites[i].m_fTimeRemaining <= 0.0f)
        {
            CSWCCreature* pCreature =
                GetCreatureByGameObjectID(m_aHostileHilites[i].m_oidObject);
            if (pCreature != NULL)
            {
                pCreature->UnHilite(CSWCObject::HILITE_CHANNEL_HOSTILE);
            }
            m_aHostileHilites.DelIndex(i);
        }
    }
}
// PC 0x0063C3C0 GOG 0x0063C2C0 Xbox 0x0001C970
CSWCCreature* CClientExoAppInternal::GetCreatureByGameObjectID(
    OBJECT_ID nId)
{
    CGameObjectArray* pArray = m_pGameObjectArray;
    CGameObject* pObject = NULL;
    if (pArray->GetGameObject(nId, &pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        return pObject->AsSWCCreature();
    return NULL;
}
// PC 0x0063C410 GOG 0x0063C310 Xbox 0x0001C9C0
CSWCArea* CClientExoAppInternal::GetAreaByGameObjectID(OBJECT_ID nId)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(nId, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREA)
    {
        return pObject->AsSWCArea();
    }

    return NULL;
}
// PC 0x0063C460 GOG 0x0063C360 Xbox 0x0001CA10
CSWCTrigger* CClientExoAppInternal::GetTriggerByGameObjectID(
    OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        return pObject->AsSWCTrigger();
    }

    return NULL;
}

// PC 0x0063C4B0 GOG 0x0063C3B0 Xbox 0x0001CA60
CSWCProjectile* CClientExoAppInternal::GetProjectileByGameObjectID(
    OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;
    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PROJECTILE)
        return pObject->AsSWCProjectile();
    return NULL;
}
// PC 0x0063C500 GOG 0x0063C400 Xbox 0x0001CAB0
CSWCPlaceable* CClientExoAppInternal::GetPlaceableByGameObjectID(
    OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        return pObject->AsSWCPlaceable();
    }

    return NULL;
}
// PC 0x0063C550 GOG 0x0063C450 Xbox 0x0001CB00
CSWCDoor* CClientExoAppInternal::GetDoorByGameObjectID(OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        return pObject->AsSWCDoor();
    }

    return NULL;
}
// PC 0x0063C5A0 GOG 0x0063C4A0 Xbox 0x0001CB50
CSWCAreaOfEffectObject* CClientExoAppInternal::GetAreaOfEffectByGameObjectID(
    OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
    {
        return pObject->AsSWCAreaOfEffectObject();
    }

    return NULL;
}
// PC 0x0063C5F0 GOG 0x0063C4F0 Xbox 0x0001CBA0
CSWCSoundObject* CClientExoAppInternal::GetSoundObjectByGameObjectID(
    OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_SOUND)
    {
        return pObject->AsSWCSoundObject();
    }

    return NULL;
}
// PC 0x0063C640 GOG 0x0063C540 Xbox 0x0001CBF0
void CClientExoAppInternal::ResetDriveAcceleration()
{
    if (m_pPlayerControl != NULL)
    {
        m_pPlayerControl->ResetDriveAcceleration();
    }
}
// PC 0x0063C650 GOG 0x0063C550 Xbox 0x0001CC10
BOOL CClientExoAppInternal::InitializeInGameGUI()
{
    return m_pGuiInGame->Initialize();
}
// PC 0x0063C660 GOG 0x0063C560 Xbox 0x0001CC20
CSWCCreature* CClientExoAppInternal::GetPlayerCreature()
{
    if (m_oidCachedCreature == m_nPlayerCreatureId)
    {
        return m_pCachedCreature;
    }

    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    CSWCCreature* pCreature =
        pClientExoApp->GetCreatureByGameObjectID(m_nPlayerCreatureId);

    m_pCachedCreature = pCreature;
    m_oidCachedCreature = m_nPlayerCreatureId;

    return pCreature;
}
// PC 0x0063C6A0 GOG 0x0063C5A0 Xbox 0x0001CC60
int CClientExoAppInternal::ClearCachedCreatures(CSWCCreature* pCreature)
{
    int nCachedCreature = (int)m_pCachedCreature;

    if (m_pCachedCreature == pCreature)
    {
        m_oidCachedCreature = OBJECT_INVALID;
        m_pCachedCreature = NULL;
    }

    return nCachedCreature;
}
// PC 0x0063C6D0 GOG 0x0063C5D0 Xbox 0x0001CC90
int CClientExoAppInternal::SetDebugMode(int nDebugMode)
{
    m_nDebugMode = nDebugMode;
    return nDebugMode;
}

#ifndef _XBOX
int CClientExoAppInternal::SetTexturePack(unsigned char nTexturePack, BOOL bApplyNow)  // PC 0x0063C6E0 GOG 0x0063C5E0
{
    CExoString sTexture;
    CExoString sTexturePath;
    CExoString sGuiPath;
    CExoString sGui;
    BOOL bLocalTable = FALSE;
    float fDynMemRatio = 0.0f;
    int nMem = 0;

    if (nTexturePack == m_nTexturePack)
    {
        return 1;
    }

    m_nTexturePack = nTexturePack;
    C2DA* pTexPacks;
    if (g_pRules != NULL && g_pRules->m_p2DArrays != NULL)
    {
        pTexPacks = g_pRules->m_p2DArrays->m_pTexPacks;
    }
    else
    {
        bLocalTable = TRUE;
        pTexPacks = new C2DA("texpacks", TRUE);
        if (pTexPacks == NULL)
        {
            return 0;
        }
        if (!pTexPacks->Load2DArray())
        {
            delete pTexPacks;
            return 0;
        }
    }

    if (pTexPacks != NULL)
    {
        if (pTexPacks->GetNumRows() != 0 && nTexturePack < pTexPacks->GetNumRows())
        {
            pTexPacks->GetCExoStringEntry(nTexturePack, "Texture", &sTexture);
            pTexPacks->GetCExoStringEntry(nTexturePack, "Gui", &sGui);
            pTexPacks->GetFLOATEntry(nTexturePack, "DynMemRatio", &fDynMemRatio);
            pTexPacks->GetINTEntry(nTexturePack, "Mem", &nMem);

            AurTextureResetAll();
            CAuroraInterface::SetTexturePack(CAuroraInterface::TEXTURE_PACK_TEXTURE,
                                            CExoString("TEXTUREPACKS:") + sTexture);
            CAuroraInterface::SetTexturePack(CAuroraInterface::TEXTURE_PACK_GUI,
                                            CExoString("TEXTUREPACKS:") + sGui);
            AurTextureSetDynamicMemoryRatio(fDynMemRatio);
            AurTextureSetMem(nMem);

            if (bLocalTable)
            {
                pTexPacks->Unload2DArray();
                delete pTexPacks;
            }
            m_nTexturePack = nTexturePack;
            return 1;
        }
        pTexPacks->Unload2DArray();
        delete pTexPacks;
    }
    return 0;
}
#endif

#ifndef _XBOX
BOOL CClientExoAppInternal::SetVideoMode(unsigned long nVideoMode,  // PC 0x0063CA70 GOG 0x0063C970
                                      unsigned char nModeSelection)
{
    if (nVideoMode == m_nVideoMode)
        return TRUE;
    DEVMODE cDevMode;
    memset(&cDevMode, 0, sizeof(cDevMode));
    cDevMode.dmSize = sizeof(cDevMode);
    if (!EnumDisplaySettings(NULL, nVideoMode, &cDevMode))
        return FALSE;

    g_nScreenWidth = cDevMode.dmPelsWidth;
    g_nScreenHeight = cDevMode.dmPelsHeight;
    g_nBitsPerPixel = cDevMode.dmBitsPerPel;

    BOOL bFullScreen;
    if (nModeSelection == VIDEO_MODE_WINDOWED)
        bFullScreen = FALSE;
    else if (nModeSelection == VIDEO_MODE_FULLSCREEN)
        bFullScreen = TRUE;
    else
        bFullScreen = g_pAurora->FullScreen();

    int nWidth = g_nScreenWidth;
    int nHeight = g_nScreenHeight;
    if (g_nReInitializing == 1)
        g_pAurora->RestoreDesktopDisplayMode();
    g_nScreenWidth = nWidth;
    g_nScreenHeight = nHeight;

    RECT cDesktopRect;
    GetWindowRect(GetDesktopWindow(), &cDesktopRect);
    if (!g_bAllowWindowedMode)
        bFullScreen = TRUE;
    if (!bFullScreen &&
        (cDesktopRect.bottom <= VIDEO_WINDOW_HEIGHT_LIMIT ||
         cDesktopRect.right <= VIDEO_WINDOW_WIDTH_LIMIT))
        ReInitAurora(g_nScreenWidth, g_nScreenHeight,
                     g_nBitsPerPixel, 1, TRUE);
    else if (!bFullScreen &&
             (cDesktopRect.bottom <= g_nScreenHeight ||
              cDesktopRect.right <= g_nScreenWidth))
        ReInitAurora(g_nScreenWidth, g_nScreenHeight,
                     g_nBitsPerPixel, 1, TRUE);
    else
        ReInitAurora(g_nScreenWidth, g_nScreenHeight,
                     g_nBitsPerPixel, bFullScreen, TRUE);

    m_nVideoMode = nVideoMode;
    if (m_pSWGuiManager)
    {
        m_pSWGuiManager->SetSize(g_nScreenWidth, g_nScreenHeight);
        if (m_pMainMenu && m_pSWGuiManager->PanelExists(m_pMainMenu))
        {
            CSWGuiManager* pManager = m_pSWGuiManager;
            m_pMainMenu->LoadFromLayout(pManager);
        }
        if (m_pGuiLoadScreen)
        {
            delete m_pGuiLoadScreen;
            m_pGuiLoadScreen = new CSWGuiLoadScreen(m_pSWGuiManager);
        }
        if (m_pGuiInGame)
            m_pGuiInGame->ResetInterfaceForSize();
    }
    return TRUE;
}
#endif
// PC 0x0063CCD0 GOG 0x0063CBD0 Xbox 0x0001CD20
void CClientExoAppInternal::SetCharacterFile(unsigned long nDataSize,
                                             unsigned char* pCharacterData,
                                             BOOL bSubDir)
{
    if (m_pCharacterFile != NULL)
    {
        delete [] m_pCharacterFile;
        m_pCharacterFile = NULL;
    }

    if (pCharacterData != NULL)
    {
        m_pCharacterFile = new unsigned char[nDataSize + 1];
        memcpy(m_pCharacterFile, pCharacterData, nDataSize);
        m_pCharacterFile[nDataSize] = 0;
    }

    m_nCharacterFileSize = nDataSize;
    m_bCharacterFileSubDir = bSubDir;
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CClientExoAppInternal::PauseMovie()
{
    if (m_pMoviePlayer != NULL)
    {
        m_pMoviePlayer->PauseMovie();
    }
}

// Dead code: not in the PC executable
void CClientExoAppInternal::UnpauseMovie()
{
    if (m_pMoviePlayer != NULL)
    {
        m_pMoviePlayer->UnpauseMovie();
    }
}
#endif
// PC 0x0063CD60 GOG 0x0063CC60 Xbox 0x0001CDB0
void CClientExoAppInternal::FadeAndStopStreamingSoundSource(
    CExoStreamingSoundSource* pSource, unsigned long nFadeTime)
{
    unsigned long nStart =
        (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() /
                        1000);
    unsigned long nElapsed;

    pSource->FadeAndStop(nFadeTime);

    if (nFadeTime > 0)
    {
        do
        {
            g_pExoSound->Render();
            nElapsed = (unsigned long)(g_pExoBase->m_pcExoTimers
                                           ->GetHighResolutionTimer() /
                                       1000) -
                       nStart;
        } while (nElapsed < nFadeTime);
    }
}
// PC 0x0063CDD0 GOG 0x0063CCD0 Xbox 0x0001CE20
void CClientExoAppInternal::StopLoadMusic()
{
    if (m_pLoadMusic != NULL)
    {
        m_pLoadMusic->Stop();
        delete m_pLoadMusic;
        m_pLoadMusic = NULL;
    }
}
// PC 0x0063CE10 GOG 0x0063CD10 Xbox 0x0001CE60
CExoStreamingSoundSource* CClientExoAppInternal::AquireLoadMusic(const CResRef& cResRef)
{
    CExoStreamingSoundSource* pLoadMusic = NULL;
    if (m_pLoadMusic != NULL)
    {
        CExoString sLoadMusic;
        cResRef.CopyToString(sLoadMusic);
        if (sLoadMusic.CompareNoCase(m_sLoadMusic))
        {
            pLoadMusic = m_pLoadMusic;
            m_pLoadMusic = NULL;
        }
    }
    return pLoadMusic;
}

// PC 0x0063CEA0 GOG 0x0063CDA0 Xbox 0x0001D0A0
void CClientExoAppInternal::IndicateObject(CSWCObject* pObject, int nFlags)
{
    m_pGuiInGame->SetMainInterfaceTarget(
        pObject != NULL ? pObject->m_nId : OBJECT_INVALID, nFlags);
}

#ifndef _XBOX
void CClientExoAppInternal::HandleExitGameButton(CSWGuiControl* pControl)  // PC 0x0063CED0 GOG 0x0063CDD0
{
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox->m_bAccepted)
    {
        m_bExitGame = TRUE;
        m_bExitGamePending = TRUE;
        PostQuitMessage(0);
    }
}
#endif

#ifndef _XBOX
// PC 0x0063CF20 GOG 0x0063CE20
void CClientExoAppInternal::InitializeClientOptions()
{
    CExoIni cIni;
    CExoString sValue;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                         "TooltipDelay Sec"))
    {
        if (sValue.AsINT() <= 0)
        {
            sValue.Format("1");
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "TooltipDelay Sec");
        }
    }
    else
    {
        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                           "TooltipDelay Sec");
    }

    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                         "EnableHardwareMouse"))
    {
        m_pClientOptions->SetEnableHardwareMouseCursor(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetEnableHardwareMouseCursor(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                           "EnableHardwareMouse");
    }
}
#endif

#ifndef _XBOX
#define DEFAULT_SOUND_VOICES 64
void CClientExoAppInternal::InitializeSoundOptions()  // PC 0x0063D280 GOG 0x0063D180
{
    CExoIni cIni;
    CExoString sSound;
    CExoString sValue;
    int nEAXMode = CExoSound::EAX_MODE_DEFAULT;
    BOOL bForceSoftware = FALSE;
    BOOL bSoundInit = FALSE;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Sound Init"))
    {
        bSoundInit = sValue.AsINT();
    }
    sValue.Format("%d", 1);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Sound Init");

    unsigned char n2DVoices = DEFAULT_SOUND_VOICES;
    unsigned char n3DVoices = DEFAULT_SOUND_VOICES;
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Number 2D Voices"))
    {
        n2DVoices = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Number 3D Voices"))
    {
        n3DVoices = sValue.AsINT();
    }

    if (bSoundInit)
    {
        nEAXMode = CExoSound::EAX_MODE_DISABLED;
        bForceSoftware = TRUE;
    }
    else
    {
        if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "EAX"))
        {
            nEAXMode = sValue.AsINT();
        }
        if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Force Software"))
        {
            bForceSoftware = sValue.AsINT();
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bForceSoftware = bForceSoftware;
        }
    }

    g_pExoSound = new CExoSound(n2DVoices, n3DVoices, nEAXMode, !bForceSoftware);

    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Environment Effects Nonstreaming"))
    {
        g_pExoSound->EnableNonStreamingEnvironmentEffects(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Environment Effects Streaming"))
    {
        g_pExoSound->EnableStreamingEnvironmentEffects(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "2D3D Bias"))
    {
        g_pExoSound->Set2D3DBias(sValue.AsFLOAT());
    }

    sValue.Format("%d", g_pExoSound->GetEAX());
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "EAX");
    g_pAppManager->GetClientExoApp()->GetClientOptions()->SetEAXMode((unsigned char)g_pExoSound->GetEAX());

    sValue.Format("%d", bForceSoftware);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Force Software");
    sValue.Format("%.2f", g_pExoSound->Get2D3DBias());
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "2D3D Bias");
    sValue.Format("%d", g_pExoSound->GetNumber2DVoices());
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Number 2D Voices");
    sValue.Format("%d", g_pExoSound->GetNumber3DVoices());
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Number 3D Voices");
    sValue.Format("%d", 0);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Sound Init");
}
#endif
#ifndef _XBOX
void CClientExoAppInternal::TurnOffKeyboardModal()  // PC 0x0063DD00 GOG 0x0063DC00
{
    for (unsigned int i = 0; i < 7; i++)
    {
        if (m_anKeyboardModal[i] != 0)
        {
            memset(m_anKeyboardModal, 0, sizeof(m_anKeyboardModal));
            m_bDriveAborted = TRUE;
            m_nDriveInputTimeLow = 0;
            m_nDriveInputTimeHigh = 0;
            m_pSWCMessage->SendPlayerToServerInput_AbortDriveControl();
            break;
        }
    }

    if (m_pModule != NULL && m_pModule->m_pArea != NULL)
    {
        m_pModule->m_pArea->HiliteAreaObjects(FALSE);
    }
}
#endif
void CClientExoAppInternal::ShutDownLoadGameLoadBar()  // PC 0x0063DD70 GOG 0x0063DC70 Xbox 0x0001F0D0
{
    if (m_bLoadBarState)
    {
        g_pAppManager->m_pReentrantServerStats->m_bOperationEndPending = FALSE;

        CSWReentrantServerStats* pStats =
            g_pAppManager->m_pReentrantServerStats;
        pStats->m_bOperationActive = FALSE;
        pStats->m_nOperation = 0;
        m_bLoadBarState = FALSE;
    }
}
// PC 0x0063DDA0 GOG 0x0063DCA0 Xbox 0x0001F240
void CClientExoAppInternal::TogglePartyFollow()
{
    CExoString sSoloModeScript("k_sup_solo");

    BOOL bSoloMode =
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bSoloMode;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pServer->GetPartyTable()->SetSoloMode(!bSoloMode, TRUE);
    g_pVirtualMachine->RunScript(&sSoloModeScript, OBJECT_INVALID, FALSE);
}
// PC 0x0063DE40 GOG 0x0063DD40 Xbox 0x0001F2B0
int CClientExoAppInternal::ServerToClientObjectId(OBJECT_ID oidServerObject)
{
    if (oidServerObject != OBJECT_INVALID)
    {
        return oidServerObject | 0x80000000;
    }

    return OBJECT_INVALID;
}
// PC 0x0063DE60 GOG 0x0063DD60 Xbox 0x0001F2D0
BOOL CClientExoAppInternal::GetLoadScreenVisible()
{
    if (m_pGuiLoadScreen != NULL && m_pSWGuiManager != NULL)
    {
        return m_pSWGuiManager->PanelExists(m_pGuiLoadScreen);
    }

    return FALSE;
}
// PC 0x0063DE80 GOG 0x0063DD80 Xbox 0x0001F2F0
CExoString& CClientExoAppInternal::SetPlayerCharacterName(
    const CExoString& sName)
{
    CExoString& sPlayerCharacterName = m_sPlayerCharacterName = sName;
    m_bPlayerCharacterNameSet = TRUE;

    return sPlayerCharacterName;
}
// PC 0x0063DEB0 GOG 0x0063DDB0 Xbox 0x0001F320
CExoString& CClientExoAppInternal::GetPlayerCharacterName()
{
    m_bPlayerCharacterNameSet = FALSE;

    return m_sPlayerCharacterName;
}
// PC 0x0063DED0 GOG 0x0063DDD0 Xbox 0x0001F340
BOOL CClientExoAppInternal::IsPlayerCreature(CSWCCreature* pCreature)
{
    if (pCreature == NULL)
    {
        return FALSE;
    }

    OBJECT_ID oidPlayer = m_nPlayerCreatureId;

    if (oidPlayer != OBJECT_INVALID)
    {
        return pCreature->m_nId == oidPlayer;
    }

    OBJECT_ID oidServer =
        g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    return pCreature->m_nId == pClientExoApp->ServerToClientObjectId(oidServer);
}

#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CClientExoAppInternal::StartMovie(const CResRef& cMovie)
{
    if (m_pMoviePlayer != NULL)
    {
        CExoString sMovie;
        cMovie.CopyToString(sMovie);
        return m_pMoviePlayer->StartMovie(sMovie);
    }
    return FALSE;
}
#endif
// PC 0x0063DF30 GOG 0x0063DE30 Xbox 0x0001F3A0
int CClientExoAppInternal::SetPlayerCreature(OBJECT_ID oidCreature)
{
    m_nPlayerCreatureId = oidCreature;

    if (m_pSWParty != NULL)
    {
        return m_pSWParty->AddCharacter(oidCreature);
    }

    return oidCreature;
}
// PC 0x0063DF50 GOG 0x0063DE50 Xbox 0x0001F3C0
BOOL CClientExoAppInternal::IsMoviePlaying()
{
    if (m_pMoviePlayer == NULL)
    {
        return FALSE;
    }

    return m_pMoviePlayer->IsMoviePlaying();
}
// PC 0x0063DF70 GOG 0x0063DE70
void CClientExoAppInternal::InitializeMoviePlayer()
{
    m_pMoviePlayer = NULL;
    m_pMoviePlayer = new CExoMoviePlayer();
#ifdef _XBOX
    if (g_pExoSound != NULL)
    {
        m_pMoviePlayer->Initialize((void*)g_pExoSound->GetEAX());
    }
#else
    m_pMoviePlayer->Initialize(NULL);
#endif
}

// Dead code: not in the PC executable
void CClientExoAppInternal::UpdateMoviePlayer()
{
}
// PC 0x0063DFE0 GOG 0x0063DEE0 Xbox 0x0001F3F0
void CClientExoAppInternal::BarkString(OBJECT_ID oidObject,
                                      const CExoString& sText,
                                      const CResRef& cSound, BOOL bForceVisible)
{
    CSWCObject* pObject =
        g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);

    if (pObject != NULL)
    {
        pObject->AsSWCObject()->BarkString(oidObject, sText, cSound,
                                                  bForceVisible);
        return;
    }

    m_pGuiInGame->ShowBarkBubble(OBJECT_INVALID, sText, cSound, bForceVisible);
}
inline CExoStreamingSoundSource* GetDialogSound(CGuiInGame* pGuiInGame)
{
    return pGuiInGame->m_pDialogSound;
}
// PC 0x0063E050 GOG 0x0063DF50 Xbox 0x0001F460
BOOL CClientExoAppInternal::IsSoundPlayingInDialog()
{
    BOOL bPlaying = FALSE;

    if (m_pGuiInGame->m_bDialogSoundQueried)
    {
        CGameObject* pGameObject = GetGameObject(m_pGuiInGame->m_oidDialogSoundObject);

        CSWCObject* pObject = pGameObject != NULL ? pGameObject->AsSWCObject() : NULL;
        if (pObject != NULL && m_pGuiInGame->m_pDialogSound != NULL)
        {
#ifndef _XBOX
            if (g_bVODebugEnabled)
            {
                char szSound[17];
                CExoStreamingSoundSource* pDialogSound =
                    m_pGuiInGame->m_pDialogSound;
                pDialogSound->GetFilePlaying().CopyToString(szSound);
                EXOLOG("IsSoundPlayingInDialog: %s mode %d\n", szSound,
                       g_pExoSound->GetSoundMode());
            }
#endif

            bPlaying = m_pGuiInGame->m_pDialogSound->IsPlaying();
        }
    }
    else
    {
#ifndef _XBOX
        if (g_bVODebugEnabled)
        {
            char szSound[17];
            if (m_pGuiInGame->m_pDialogSound != NULL)
            {
                GetDialogSound(m_pGuiInGame)->GetFilePlaying().CopyToString(szSound);
            }
            EXOLOG("IsSoundPlayingInDialog: %s mode %d\n", szSound,
                   g_pExoSound->GetSoundMode());
        }
#endif

        m_pGuiInGame->m_bDialogSoundQueried = TRUE;
        bPlaying = TRUE;
    }

    return bPlaying;
}
// PC 0x0063E150 GOG 0x0063DFC0 Xbox 0x0001F4D0
void CClientExoAppInternal::StopSoundPlayingInDialog()
{
    CGameObject* pGameObject =
        GetGameObject(m_pGuiInGame->m_oidDialogSoundObject);

    if (pGameObject == NULL)
    {
        return;
    }

    CSWCObject* pObject = pGameObject->AsSWCObject();

    if (pObject == NULL)
    {
        return;
    }

    if (pObject->AsSWCCreature() != NULL)
    {
        pObject->AsSWCCreature()->StopLipSync();
    }

    if (m_pGuiInGame->m_pDialogSound != NULL)
    {
        m_pGuiInGame->m_pDialogSound->Stop();
    }
}
// PC 0x0063E1C0 GOG 0x0063E030 Xbox 0x0001F540
BOOL CClientExoAppInternal::GetPausedByCombat()
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();

    if (pServerExoApp != NULL)
    {
        return pServerExoApp->GetPauseState(PAUSE_STATE_COMBAT);
    }

    return FALSE;
}
// PC 0x0063E1E0 GOG 0x0063E050 Xbox 0x0001F560
void CClientExoAppInternal::SetPausedByCombat(BOOL bPaused,
                                            unsigned char nPauseType,
                                            BOOL bForce)
{
    if ((m_pGuiInGame->m_nGlobalDialogState == 1 && !bPaused) ||
        (m_pGuiInGame->m_nGlobalDialogState == 0 || bForce == TRUE))
    {
        BOOL bCurrentlyPaused = GetPausedByCombat();
        if (!m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame &&
            bCurrentlyPaused != bPaused)
        {
            m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame = 1;
            m_nTogglePauseType = nPauseType;
#ifndef _XBOX
            m_bTogglePause = bPaused;
#endif
            if (nPauseType == CGuiInGame::PAUSE_REASON_CONTAINER)
                return;
            if (bPaused == TRUE)
            {
                g_pExoInput->PauseRumble();
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE);
                m_nSoundPausedByCombat = 1;
            }
            else
            {
                g_pExoInput->UnpauseRumble();
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
                m_nSoundPausedByCombat = 0;
            }
        }
    }
}
// PC 0x0063E2B0 GOG 0x0063E120 Xbox 0x0001F610
BOOL CClientExoAppInternal::GetControlledCharacterDead()
{
    CSWCCreature* pCharacter =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    CSWSCreature* pServerCreature;

    if (pCharacter != NULL &&
        (pServerCreature = pCharacter->GetServerCreature()) != NULL)
    {
        return pServerCreature->GetDeadTemp();
    }

    return FALSE;
}
// PC 0x0063E300 GOG 0x0063E170 Xbox 0x0001F660
BOOL CClientExoAppInternal::SetGameOver(BOOL bGameOver)
{
    m_nGameOver = bGameOver;
    m_bGameOverPending = TRUE;

    return bGameOver;
}

#ifndef _XBOX
void CClientExoAppInternal::UpdateDeathSequence()  // PC 0x0063E320 GOG 0x0063E190
{
    unsigned long nTime = (unsigned long)(
        g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    unsigned long nElapsed = nTime - m_nDeathSequenceLastTime;
    m_nDeathSequenceLastTime = nTime;

    if (m_nGameOver)
    {
        m_fDeathSequenceElapsed += nElapsed * 0.001f;
        if (m_bGameOverPending)
        {
            m_bGameOverPending = FALSE;
            m_fDeathSequenceScale =
                (float)(-log(m_fDeathSequenceElapsed /
                             CLIENT_DEATH_SEQUENCE_DURATION) /
                        (1.0 - CLIENT_DEATH_SEQUENCE_MIN_SPEED));
        }
    }
}
#endif
// PC 0x0063E3C0 GOG 0x0063E230 Xbox 0x0001F720
void CClientExoAppInternal::HurryDeathSequence()
{
    Vector vZero;

    m_pGuiInGame->StartGlobalFade(FALSE, 0.0f, 0.5f, vZero);
}
// PC 0x0063E400 GOG 0x0063E270 Xbox 0x0001F760
void CClientExoAppInternal::SetGameSpeed(float fSpeed)
{
    if (g_pAppManager != NULL)
    {
        if (g_pAppManager->GetClientExoApp() != NULL)
        {
            g_pAppManager->GetClientExoApp()->GetWorldTimer()->SetSnapshotScale(
                fSpeed);
            g_pAppManager->GetClientExoApp()->GetPauseTimer()->SetSnapshotScale(
                fSpeed);
            g_pAppManager->GetClientExoApp()->GetAnimationTimer()
                ->SetSnapshotScale(fSpeed);
        }

        if (g_pAppManager->GetServerExoApp() != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->SetSnapshotScale(
                fSpeed);
            g_pAppManager->GetServerExoApp()->GetPauseTimer()->SetSnapshotScale(
                fSpeed);
        }
    }
}
// PC 0x0063E480 GOG 0x0063E2F0 Xbox 0x0001F7E0
void CClientExoAppInternal::SetLastPartyMemberTempKilled(
    OBJECT_ID oidObject)
{
    if (oidObject != OBJECT_INVALID)
    {
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidObject);

        if (pCreature != NULL && pCreature->m_bInParty)
        {
            m_oidLastPartyMemberTempKilled =
                g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
                    oidObject);
        }
    }
}
// PC 0x0063E4D0 GOG 0x0063E340 Xbox 0x0001F830
void CClientExoAppInternal::SetCanSendDialog(BOOL bCanSend)
{
    m_bCanSendDialog = bCanSend;
    m_nCanSendDialogTime =
        (int)((__int64)g_pAppManager->m_pClientExoApp->m_pcExoAppInternal
                  ->m_pPauseTimer->GetSnapshotTime() /
              1000);
}
// PC 0x0063E510 GOG 0x0063E380 Xbox 0x0001F870
BOOL CClientExoAppInternal::GetCanSendDialog(
    OBJECT_ID oidSpeaker, OBJECT_ID oidListener, CSWSDialog* pDialog)
{
    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidListener);
    if (pObject != NULL && pObject->AsSWSCreature() != NULL &&
        !g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bKeepStealthInDialog)
    {
        pObject->AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, 1);
    }
    pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidSpeaker);
    if (pObject != NULL && pObject->AsSWSCreature() != NULL &&
        !g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bKeepStealthInDialog)
    {
        pObject->AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, 1);
    }

#ifdef _XBOX
    if (GetPausedByCombat() || m_PauseFlags.m_Bits.m_bAutoPaused)
#else
    if (GetPausedByCombat() || m_AutoPauseFlags.m_Bits.m_bAutoPaused)
#endif
        return FALSE;
    if (m_bDialogSent)
        return TRUE;
    if (!m_bCanSendDialog)
        return FALSE;
    if (!m_nCanSendDialogTime)
        return FALSE;

    CWorldTimer* pPauseTimer = g_pAppManager->GetClientExoApp()
        ->m_pcExoAppInternal->m_pPauseTimer;
    unsigned long nTime = (unsigned long)((__int64)
        pPauseTimer->GetSnapshotTime() / WORLD_TIMER_SNAPSHOT_TICKS_PER_MILLISECOND);
    if (nTime - m_nCanSendDialogTime <= CLIENT_DIALOG_SEND_WAIT_INTERVAL)
        return FALSE;
    m_nCanSendDialogTime = nTime - CLIENT_DIALOG_SEND_RETRY_BACKDATE;

    if (oidSpeaker != OBJECT_INVALID)
    {
        OBJECT_ID oidClient =
            g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidSpeaker);
        CSWCObject* pClientObject =
            g_pAppManager->GetClientExoApp()->GetGameObject(oidClient);
        if (pClientObject == NULL || pClientObject->AsSWCObject() == NULL)
            return FALSE;
    }
    if (oidListener != OBJECT_INVALID)
    {
        OBJECT_ID oidClient =
            g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidListener);
        CSWCObject* pClientObject =
            g_pAppManager->GetClientExoApp()->GetGameObject(oidClient);
        if (pClientObject == NULL || pClientObject->AsSWCObject() == NULL)
            return FALSE;
    }

    if (!m_bDialogModelsSent)
    {
        BOOL bNonDependant;
        for (int i = 0; i < pDialog->m_nStunts; i++)
        {
            OBJECT_ID oidModel = pDialog->GetDialogModel(i, bNonDependant);
            if (!bNonDependant)
            {
                CSWCObject* pClientObject =
                    g_pAppManager->GetClientExoApp()->GetGameObject(oidModel);
                if (pClientObject == NULL || pClientObject->AsSWCObject() == NULL)
                    return FALSE;
            }
        }
        OBJECT_ID oidPlayer =
            g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
        CSWSPlayer* pPlayer =
            g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
        OBJECT_ID oidOwner = pDialog->m_oidDialogOwner;
        CGameObject* pOwner =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidOwner);
        if (pOwner == NULL || pOwner->AsSWSObject() == NULL)
            return FALSE;
        CSWSObject* pDialogOwner = pOwner->AsSWSObject();
        pDialog->SendDialogModels(pDialogOwner, pPlayer->GetPlayerId());
        if (!m_bDialogModelsSent)
            return FALSE;
    }
    m_bDialogSent = TRUE;
    return TRUE;
}
// PC 0x0063E7B0 GOG 0x0063E620 Xbox 0x0001FB10
int CClientExoAppInternal::GetClientMeleeAnimation(
    OBJECT_ID oidAttacker, OBJECT_ID oidTarget,
    unsigned short nAnimation, int nAttack, BOOL bOverride,
    int nOverrideAnimation)
{
    CSWCCreature* pAttacker = GetCreatureByGameObjectID(
        ServerToClientObjectId(oidAttacker));
    CSWCCreature* pTarget = GetCreatureByGameObjectID(
        ServerToClientObjectId(oidTarget));

    int nResult = 0;
    if (pAttacker != NULL)
    {
        if (bOverride)
        {
            nResult = nOverrideAnimation;
            pAttacker->m_nAttackAnimationOverride = nOverrideAnimation;
        }
        else
        {
            unsigned char nWieldClass =
                pAttacker->GetAnimationBase()->m_nWieldClass;
            BOOL bInCombat = pAttacker->InCreatureCombat(pTarget);
            pAttacker->ResolveAttackIndex(nAnimation, bInCombat, -1);
            return pAttacker->UpdateMeleeAttackData(
                nAnimation, nAttack, bInCombat, nWieldClass);
        }
    }
    return nResult;
}
// PC 0x0063E8C0 GOG 0x0063E730 Xbox 0x0001FC20
int CClientExoAppInternal::GetClientRangedAnimation(OBJECT_ID oidAttacker, int nAttackType,
                                                    BOOL bOverride, int nOverrideAnimation)
{
    OBJECT_ID oidObject;
    if (oidAttacker != OBJECT_INVALID)
    {
        oidObject = oidAttacker | 0x80000000;
    }
    else
    {
        oidObject = OBJECT_INVALID;
    }

    CGameObject* pObject = NULL;
    CSWCCreature* pCreature;

    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        pCreature = pObject->AsSWCCreature();
    }
    else
    {
        pCreature = NULL;
    }

    int nResult = 0;
    if (pCreature != NULL)
    {
        if (bOverride)
        {
            nResult = nOverrideAnimation;
            pCreature->m_nAttackAnimationOverride = nOverrideAnimation;
        }
        else
        {
            CSWCAnimBase* pAnimBase = pCreature->GetAnimationBase();
            return pCreature->UpdateRangedAttackData(nAttackType,
                                                     pAnimBase->m_nWieldClass);
        }
    }
    return nResult;
}
// PC 0x0063E950 GOG 0x0063E7C0 Xbox 0x0001FCB0
void CClientExoAppInternal::SetLoadScreenByModuleName(const CExoString& sModule)
{
    CExoString sBMPResRef;
    if (sModule.GetLength() == 0)
    {
        m_sLoadScreenImage = "";
        m_bShowLoadScreen = TRUE;
        return;
    }

    bool bMissingImage;
    {
        CExoString sColumn("BMPResRef");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pLoadscreens = p2DArrays->m_pAreaTransition;
        bMissingImage = pLoadscreens->GetCExoStringEntry(
            sModule, sColumn, &sBMPResRef) == FALSE;
    }
    if (bMissingImage)
    {
        sBMPResRef.Format("load_%s", sModule);
        BOOL bResourceExists;
        bResourceExists = g_pExoResMan->Exists(sBMPResRef, RESTYPE_TGA);
        if (!bResourceExists)
        {
#ifdef _XBOX
            bResourceExists = g_pExoResMan->Exists(sBMPResRef, RESTYPE_TPC);
#else
            CResRef cImage(sBMPResRef);
            CExoResMan* pResMan = g_pExoResMan;
            bResourceExists = pResMan->Exists(cImage, RESTYPE_TPC);
#endif
        }
        if (!bResourceExists)
        {
            CExoString sColumn("BMPResRef");
            CExoString sDefault("DEFAULT");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pLoadscreens = p2DArrays->m_pAreaTransition;
            pLoadscreens->GetCExoStringEntry(
                sDefault, sColumn, &sBMPResRef);
        }
    }
    if (!m_sLoadScreenImage.CompareNoCase(sBMPResRef))
    {
        m_sLoadScreenImage = sBMPResRef;
        m_bShowLoadScreen = TRUE;
    }
}
// PC 0x0063EB30 GOG 0x0063E9A0 Xbox 0x0001FE40
CExoString CClientExoAppInternal::GetLoadMusicByModuleName(const CExoString& sModule)
{
    CExoString sMusicResRef;
    if (sModule.GetLength() == 0)
    {
        sMusicResRef = "";
        return sMusicResRef;
    }

    bool bMissingMusic;
    {
        CExoString sColumn("MusicResRef");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pLoadscreens = p2DArrays->m_pAreaTransition;
        bMissingMusic = pLoadscreens->GetCExoStringEntry(
            sModule, sColumn, &sMusicResRef) == FALSE;
    }
    if (bMissingMusic)
    {
        sMusicResRef.Format("load_%s", sModule);
        BOOL bResourceExists;
        bResourceExists = g_pExoResMan->Exists(sMusicResRef, RESTYPE_MP3);
        if (!bResourceExists)
        {
            CExoString sColumn("MusicResRef");
            CExoString sDefault("DEFAULT");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pLoadscreens = p2DArrays->m_pAreaTransition;
            pLoadscreens->GetCExoStringEntry(
                sDefault, sColumn, &sMusicResRef);
        }
    }
    return sMusicResRef;
}
void CClientExoAppInternal::SetLoadScreenHint(unsigned long nHint)  // PC 0x0063ECE0 GOG 0x0063EB50 Xbox 0x0001FF80
{
    if (m_pGuiLoadScreen != NULL)
    {
        m_pGuiLoadScreen->SetHint(nHint);
    }
}

// Dead code: not in the PC executable
unsigned long CClientExoAppInternal::GetLoadScreenHint()  // Xbox 0x0001FFA0
{
    if (m_pGuiLoadScreen != NULL)
    {
        return m_pGuiLoadScreen->m_nHintStrRef;
    }
    return 0;
}
// PC 0x0063ED00 GOG 0x0063EB70
void CClientExoAppInternal::StartPazaakGame(int nSideDeck, const CExoString& sEndScript,
                                         int nWager, BOOL bTutorial, OBJECT_ID oidOpponent)
{
    if (m_PazaakState.m_bIsRunning)
        return;

    m_PazaakState.m_bIsRunning = TRUE;
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    OBJECT_ID oidPlayer = pPlayer->GetId();
    oidPlayer = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidPlayer);
    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidPlayer);
    if (pCreature != NULL && nWager > 0)
    {
        int nGold = pCreature->GetGold();
        nWager = nWager < nGold ? nWager : nGold;
    }
    m_PazaakState.m_nResult = 0;
    m_PazaakState.m_nWager = nWager;
    m_PazaakState.m_sEndScript = sEndScript;
    m_PazaakState.m_nSideDeck = nSideDeck;
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL_BUT_MUSIC);

    CSWGuiPazaakStart* pPanel = new CSWGuiPazaakStart(m_pSWGuiManager, nWager, nSideDeck,
                                                   bTutorial, oidOpponent);
    SetInputClass(INPUT_CLASS_GUI, TRUE);
    m_pSWGuiManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    m_pSWGuiManager->PlayGuiSound(CSWGuiManager::GUISOUND_FULLSCREEN_PANEL_ADDED);
}
// PC 0x0063EE40 GOG 0x0063ECB0 Xbox 0x000200C0
void CClientExoAppInternal::EndPazaakGame(int nResult, int nWager,
                                        BOOL bPlayAgain, OBJECT_ID oidOpponent)
{
    m_PazaakState.m_nResult = nResult;
    m_PazaakState.m_nWager = nWager;
    SetInputClass(INPUT_CLASS_GAME, TRUE);
    m_PazaakState.m_bIsRunning = FALSE;

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    OBJECT_ID oidPlayer = pPlayer->GetId();
    oidPlayer = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidPlayer);
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidPlayer);
    if (pCreature != NULL && nWager > 0)
    {
        int nOldGold = pCreature->GetGold();
        if (nResult == 0)
        {
            nWager = nOldGold - nWager > 0 ? nOldGold - nWager : 0;
        }
        else
        {
            nWager = nOldGold + nWager;
        }
        if (nWager != nOldGold)
        {
            pCreature->SetGold(nWager);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(GUI_STATUS_CREDITS, nWager - nOldGold);
        }
    }

    if (bPlayAgain)
    {
        StartPazaakGame(m_PazaakState.m_nSideDeck, m_PazaakState.m_sEndScript, 0, TRUE, oidOpponent);
        return;
    }
    if (g_pVirtualMachine != NULL && m_PazaakState.m_sEndScript[0] != 0)
        g_pVirtualMachine->RunScript(&m_PazaakState.m_sEndScript, OBJECT_INVALID, FALSE);
    m_pSWGuiManager->PlayGuiSound(CSWGuiManager::GUISOUND_FULLSCREEN_PANEL_REMOVED);
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
}
// PC 0x0063EF70 GOG 0x0063EDE0 Xbox 0x000201F0
void CClientExoAppInternal::SetCombatMode(int nMode)
{
    if (nMode == 0)
    {
        m_nAttackMashTutorialTimer = 0;
    }

    if (m_nCombatMode != nMode)
    {
        m_nCombatMode = nMode;
        m_pGuiInGame->RePopulateMainInterface();

        if (m_pModule != NULL)
        {
            if (m_nCombatMode != 0)
            {
                m_pModule->SetCombatCamera();
            }
            else
            {
                m_pModule->RestoreCamera();
            }
        }
    }
}
// PC 0x0063EFC0 GOG 0x0063EE30 Xbox 0x00020240
void CClientExoAppInternal::UpdateCombatMode()
{
    CSWCObject* pTargetObject = NULL;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    for (int i = 0; i < m_pSWParty->GetNumCharacters(); i++)
    {
        CSWCCreature* pCharacter = m_pSWParty->GetCharacter(i);
        if (pCharacter == NULL)
            continue;

        if (pCharacter->m_bCombatMode)
        {
            EXOXBOXASSERT(i >= 0 && i < 3);
            CSWCCreature* pTarget = GetCreatureByGameObjectID(
                m_pSWParty->m_aPartyMemberData[i].m_oidCombatTarget);
            if (pTarget == NULL)
            {
                CGameObject* pObject = GetGameObject(
                    m_pSWParty->m_aPartyMemberData[i].m_oidCombatTarget);
                if (pObject != NULL)
                    pTargetObject = pObject->AsSWCObject();
            }
            if (i == 0 && m_fTargetChanging > 0.0f)
                continue;
            if (pTarget != NULL && pTarget->IsHostile())
                continue;
            if (pTargetObject != NULL)
            {
                if (pTargetObject->AsSWCDoor() != NULL &&
                    pTargetObject->AsSWCDoor()->GetServerDoor() != NULL &&
                    pTargetObject->AsSWCDoor()->GetServerDoor()->m_bLocked)
                    continue;
                if (pTargetObject->AsSWCPlaceable() != NULL &&
                    pTargetObject->AsSWCPlaceable()->GetServerPlaceable() != NULL &&
                    pTargetObject->AsSWCPlaceable()->GetServerPlaceable()->m_bLocked)
                    continue;
            }

            CSWSCreature* pServerCreature = pCharacter->GetServerCreature();
            if (pServerCreature != NULL)
            {
                OBJECT_ID oidAttackTarget = pServerCreature->m_oidAttemptedAttackTarget;
                OBJECT_ID oidSpellTarget = pServerCreature->m_oidAttemptedSpellTarget;
                OBJECT_ID oidAttacker = pServerCreature->m_oidGoingToBeAttackedBy;
                if (oidAttackTarget != OBJECT_INVALID)
                {
                    CGameObject* pObject = pServer->GetGameObject(oidAttackTarget);
                    if (pObject != NULL && pObject->AsSWSObject() != NULL &&
                        !pObject->AsSWSObject()->GetDead())
                        continue;
                }
                if (oidSpellTarget != OBJECT_INVALID && oidSpellTarget != oidAttackTarget)
                {
                    CGameObject* pObject = pServer->GetGameObject(oidSpellTarget);
                    if (pObject != NULL && pObject->AsSWSObject() != NULL &&
                        !pObject->AsSWSObject()->GetDead())
                        continue;
                }
                if (oidAttacker != OBJECT_INVALID && oidAttacker != oidAttackTarget &&
                    oidAttacker != oidSpellTarget)
                {
                    CGameObject* pObject = pServer->GetGameObject(oidAttacker);
                    if (pObject != NULL && pObject->AsSWSObject() != NULL &&
                        !pObject->AsSWSObject()->GetDead())
                    {
                        if (pObject->AsSWSCreature() == NULL)
                            continue;
                        CSWCCreature* pClientCreature = pObject->AsSWSCreature()->GetClientCreature();
                        if (pClientCreature == NULL || pClientCreature->IsHostile())
                            continue;
                    }
                }
            }
            m_fCombatAutoPauseTimer = -1.0f;
            pCharacter->SetCombatMode(FALSE);
        }
        else
        {
            CSWSCreature* pServerCreature = pCharacter->GetServerCreature();
            if (pServerCreature != NULL)
            {
                OBJECT_ID oidAttackTarget = pServerCreature->m_oidAttemptedAttackTarget;
                OBJECT_ID oidSpellTarget = pServerCreature->m_oidAttemptedSpellTarget;
                if (oidAttackTarget != OBJECT_INVALID)
                {
                    CGameObject* pObject = pServer->GetGameObject(oidAttackTarget);
                    if (pObject != NULL && pObject->AsSWSObject() != NULL &&
                        !pObject->AsSWSObject()->GetDead())
                    {
                        pCharacter->SetCombatMode(TRUE);
                        continue;
                    }
                }
                if (oidSpellTarget != OBJECT_INVALID && oidSpellTarget != pServerCreature->GetId() &&
                    oidSpellTarget != oidAttackTarget)
                {
                    CGameObject* pObject = pServer->GetGameObject(oidSpellTarget);
                    if (pObject != NULL && pObject->AsSWSObject() != NULL &&
                        !pObject->AsSWSObject()->GetDead())
                        pCharacter->SetCombatMode(TRUE);
                }
            }
        }
    }

    if (GetPlayerCreature() != NULL && GetPlayerCreature()->m_bCombatMode)
    {
        int nIndex = m_pSWParty->GetIndex(m_nPlayerCreatureId);
        if (nIndex >= 0)
        {
            unsigned long nMessage = m_pSWParty->GetMemberData(nIndex)->m_nCombatMessage;
            if (nMessage != CSWGuiMainInterface::STRREF_COMBAT_MODE_ENGAGED)
                m_pGuiInGame->SetCombatMessage(nMessage);
        }
    }
}
// PC 0x0063F400
CClientExoAppInternal::CPazaakData::~CPazaakData()
{
}
// PC 0x0063F410 GOG 0x0063F270 Xbox 0x000206C0
void CClientExoAppInternal::SetAutoPaused(BOOL bAuto, unsigned char nPauseType)
{
#ifdef _XBOX
    if (m_PauseFlags.m_Bits.m_bAutoPaused != bAuto)
#else
    if (m_AutoPauseFlags.m_Bits.m_bAutoPaused != bAuto)
#endif
    {
        if (bAuto)
        {
            if (GetPausedByCombat())
            {
                return;
            }

            if (m_fEnemyAutoPauseDelay > 0.0f)
            {
                m_fEnemyAutoPauseTimer = 1.0f;
                m_fEnemyAutoPauseDelay = 0.0f;
                m_nDelayedAutoPauseType = nPauseType;
                return;
            }

            if (m_pGuiInGame->m_nGlobalDialogState != 0)
            {
                return;
            }

            if (nPauseType == CClientExoApp::AUTOPAUSE_PARTY_MEMBER_KILLED)
            {
                if (m_fEnemyAutoPauseCooldown > 0.0f)
                {
                    return;
                }
                m_fEnemyAutoPauseCooldown = 2.0f;
            }

#ifdef _XBOX
            m_PauseFlags.m_Bits.m_bAutoPaused = 1;
#else
            m_AutoPauseFlags.m_Bits.m_bAutoPaused = 1;
#endif
            SetPausedByCombat(TRUE, nPauseType, FALSE);
        }
        else
        {
#ifdef _XBOX
            m_PauseFlags.m_Bits.m_bAutoPaused = 0;
#else
            m_AutoPauseFlags.m_Bits.m_bAutoPaused = 0;
#endif
            if (GetPausedByCombat())
            {
                SetPausedByCombat(FALSE, 0, FALSE);
            }
        }
    }
}
// PC 0x00643070 GOG 0x00642F20 Xbox 0x000239C0
void CClientExoAppInternal::EnableVideoEffect(int nEffect)
{
    BOOL bReadEntry;
    float fSaturation = 0.0f;
    Vector vModulation;
    int nEnableSaturation = 0;
    int nEnableScanNoise = 0;
    int nEnableClairvoyance = 0;
    int nEnableForceSight = 0;
    int nEnableClairvoyanceFull = 0;
    int nEnableFury = 0;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pVideoEffects);
    C2DA* pVideoEffects = p2DArrays->m_pVideoEffects;

    DisableVideoEffect();
    if (pVideoEffects != NULL && nEffect >= 0)
    {
        bReadEntry = pVideoEffects->GetINTEntry(nEffect, "EnableScanNoise",
                                               &nEnableScanNoise);
        if (bReadEntry)
        {
            if (nEnableScanNoise)
            {
                m_nVideoEffect = nEffect;
                AurEnableScanNoise();
            }
        }
        bReadEntry = pVideoEffects->GetINTEntry(nEffect, "EnableSaturation",
                                               &nEnableSaturation);
        if (bReadEntry)
        {
            if (nEnableSaturation)
            {
                m_nVideoEffect = nEffect;
#ifdef _XBOX
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationRed_XBox",
                                             &vModulation.m_fX);
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationGreen_XBox",
                                             &vModulation.m_fY);
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationBlue_XBox",
                                             &vModulation.m_fZ);
                pVideoEffects->GetFLOATEntry(nEffect, "Saturation_XBox",
                                             &fSaturation);
#else
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationRed_PC",
                                             &vModulation.m_fX);
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationGreen_PC",
                                             &vModulation.m_fY);
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationBlue_PC",
                                             &vModulation.m_fZ);
                pVideoEffects->GetFLOATEntry(nEffect, "Saturation_PC",
                                             &fSaturation);
#endif
                AurEnableSaturation();
                AurSetSaturationParams(vModulation, fSaturation);
            }
        }
        bReadEntry = pVideoEffects->GetINTEntry(nEffect, "EnableClairvoyance",
                                               &nEnableClairvoyance);
        if (bReadEntry)
        {
            if (nEnableClairvoyance)
            {
                m_nVideoEffect = nEffect;
                AurEnableClairvoyance(true);
            }
        }
        bReadEntry = pVideoEffects->GetINTEntry(nEffect, "EnableForceSight",
                                               &nEnableForceSight);
        if (bReadEntry)
        {
            if (nEnableForceSight)
            {
                m_nVideoEffect = nEffect;
                AurEnableForceSight();
            }
        }
        bReadEntry = pVideoEffects->GetINTEntry(nEffect,
                                               "EnableClairvoyanceFull",
                                               &nEnableClairvoyanceFull);
        if (bReadEntry)
        {
            if (nEnableClairvoyanceFull)
            {
                m_nVideoEffect = nEffect;
                AurEnableClairvoyance(false);
            }
        }
        bReadEntry = pVideoEffects->GetINTEntry(nEffect, "EnableFury",
                                               &nEnableFury);
        if (bReadEntry)
        {
            if (nEnableFury)
            {
                m_nVideoEffect = nEffect;
                AurEnableForceFury(nEnableFury);
            }
        }
    }
}
// PC 0x0063F600 GOG 0x0063F460 Xbox 0x00020890
void CClientExoAppInternal::DisableVideoEffect()
{
    m_nVideoEffect = -2;
    AurDisableSaturation();
    AurDisableScanNoise();
    AurDisableClairvoyance();
    AurDisableForceSight();
    AurEnableForceFury(0);
}
// PC 0x0063F630 GOG 0x0063F490 Xbox 0x000208C0
void CClientExoAppInternal::DelayNextEnemyAutoPause()
{
    if (m_fEnemyAutoPauseTimer <= 0.0f)
    {
        m_fEnemyAutoPauseDelay = 5.0f;
    }
}
// PC 0x0063F650 GOG 0x0063F4B0 Xbox 0x000208E0
BOOL CClientExoAppInternal::ShowTutorialWindow(unsigned char nTutorial,
                                               OBJECT_ID oidInstigator,
                                               OBJECT_ID oidTarget, unsigned long nActionParam)
{
    if (!m_pGuiInGame->TutorialReasonWillShowWindow((unsigned char)nTutorial))
    {
        return FALSE;
    }

    if (!m_pGuiInGame->SetTutorialReason((unsigned char)nTutorial))
    {
        return FALSE;
    }

    m_oidTutorialInstigator = oidInstigator;
    m_oidTutorialTarget = oidTarget;
    m_nTutorialActionParam = nActionParam;
    m_nTutorialReason = (unsigned char)nTutorial;

    return TRUE;
}

void CClientExoAppInternal::AddDownloadedResources()  // PC 0x0063F6B0 GOG 0x0063F510 Xbox 0x00020940
{
    EXOXBOXASSERT(g_pExoResMan);
    CExoString sResourceName;
    CExoString sAlias;
    for (int nPackage = 1; nPackage < CTlkTable::NUM_CONTENT_PKGS; nPackage++)
    {
        sResourceName.Format("live%d", nPackage);
        sAlias.Format("LIVE%d", nPackage);
        if (g_pExoBase->m_pcExoAliasList->GetAliasPath(sAlias).GetLength())
        {
            if (g_pExoResMan->Exists(sResourceName, RESTYPE_TLK))
            {
                sAlias.Format("LIVE%d:live%d", nPackage, nPackage);
                g_pTlkTable->AddFile(sAlias, nPackage);
            }
            if (g_pExoResMan->Exists(sResourceName, RESTYPE_KEY))
            {
                sAlias.Format("LIVE%d:live%d", nPackage, nPackage);
                g_pExoResMan->AddFixedKeyTableFile(sAlias);
            }
            if (g_pExoResMan->Exists(sResourceName, RESTYPE_RIM))
            {
                sAlias.Format("LIVE%d:RIMSXBOX\\live%d", nPackage, nPackage);
                g_pExoResMan->AddResourceImageFile(sAlias);
            }
            if (g_pExoResMan->Exists(sResourceName, RESTYPE_MOD))
            {
                sAlias.Format("LIVE%d:live%d", nPackage, nPackage);
                g_pExoResMan->AddEncapsulatedResourceFile(sAlias, 2);
            }
            CExoString sDXResourceName = sResourceName + "DX";
            if (g_pExoResMan->Exists(sResourceName, RESTYPE_RIM))
            {
                sAlias.Format("LIVE%d:RIMSXBOX\\live%ddx", nPackage, nPackage);
                g_pExoResMan->AddResourceImageFile(sAlias);
            }
            sAlias.Format("LIVE%d:OVERRIDE\\textures", nPackage);
            g_pExoResMan->AddEncapsulatedResourceFile(sAlias, 1);
        }
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CClientExoAppInternal::AttachPatchFiles(BOOL bAttach)
{
    return TRUE;
}
#endif
// PC 0x0063F9A0 GOG 0x0063F800 Xbox 0x00020BE0
void CClientExoAppInternal::PlayerFlourishWeapons()
{
    CSWCCreature* pPlayerCreature = GetPlayerCreature();
    if (pPlayerCreature->m_nWeaponSwitchDelay > 0)
    {
        return;
    }

    GetPlayerCreature()->ComputeWeaponOverlays(FALSE, TRUE);

    CSWSCreature* pServerCreature = GetPlayerCreature()->GetServerCreature();

    if (pServerCreature != NULL && !pServerCreature->GetDead() &&
        !pServerCreature->GetDeadTemp())
    {
        if (pServerCreature->GetArea()->GetPlayerRestrictMode() != 0)
        {
            return;
        }

        switch (pServerCreature->GetClientCreature()->GetAnimationBase()
                    ->m_nWieldClass)
        {
        case CSWCAnimBase::WIELD_CLASS_1:
        case CSWCAnimBase::WIELD_CLASS_UNARMED:
            return;
        }

        OBJECT_ID oidWeapon =
            GetPlayerCreature()->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);

        if (oidWeapon != OBJECT_INVALID)
        {
            CSWCObject* pWeaponObject =
                g_pAppManager->GetClientExoApp()->GetGameObject(oidWeapon);

            if (pWeaponObject != NULL && pWeaponObject->AsSWCItem() != NULL)
            {
                pWeaponObject->AsSWCItem()->PowerItem(TRUE, FALSE, TRUE, FALSE);
            }
        }

        oidWeapon =
            GetPlayerCreature()->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND);

        if (oidWeapon != OBJECT_INVALID)
        {
            CSWCObject* pWeaponObject =
                g_pAppManager->GetClientExoApp()->GetGameObject(oidWeapon);

            if (pWeaponObject != NULL && pWeaponObject->AsSWCItem() != NULL)
            {
                pWeaponObject->AsSWCItem()->PowerItem(TRUE, FALSE, TRUE, FALSE);
            }
        }

        pServerCreature->SetCombatState(TRUE, CSWSCreature::COMBAT_STATE_EQUIPMENT);
    }

    if (GetPlayerMovementInput())
    {
        GetPlayerCreature()->GetAnimationBase()->SetOverlayAnimation(
            GetPlayerCreature()->GetAnimationBase()->ServerToClientAnimation(
                10157),
            TRUE);
    }
    else
    {
        GetPlayerCreature()->InsertFireForgetAnimation(10158, 1500, 1.0f,
                                                       NULL, 0);
    }
    pPlayerCreature->m_nWeaponSwitchDelay = 1000;
}

#ifdef _XBOX

int CClientExoAppInternal::SaveOptions()  // Xbox 0x00020E40
{
    unsigned char aSignature[OPTIONS_SIGNATURE_SIZE];
    CResStruct cStruct;

    g_pExoResMan->AddResourceDirectory("OPTIONS:");
    CResGFF* pGFF = new CResGFF;
    CExoString sFile = CExoString("OPTIONS:") + "opt";

    if (!pGFF->CreateGFFFile(&cStruct, "OPT ", "V3.2"))
    {
        g_pExoResMan->RemoveResourceDirectory("OPTIONS:");
        return 0;
    }

    g_pAppManager->GetClientExoApp()->GetClientOptions()->SaveToGFF(pGFF, &cStruct);
    pGFF->WriteGFFFile(sFile.CStr(), 0);
    if (pGFF != NULL)
    {
        delete pGFF;
    }
    g_pExoResMan->CreateSignatureFile(sFile.CStr(), 0, 0, aSignature, 1);
    g_pExoResMan->WriteSignatureFile(sFile.CStr(), aSignature);
    g_pExoResMan->RemoveResourceDirectory("OPTIONS:");
    return 1;
}

int CClientExoAppInternal::LoadOptions()  // Xbox 0x00021070
{
    unsigned char aSignature[OPTIONS_SIGNATURE_SIZE];
    CResStruct cStruct;
    CExoString sFile = CExoString("OPTIONS:") + "opt";

    g_pExoResMan->AddResourceDirectory("OPTIONS:");
    if (!g_pExoResMan->Exists("opt", 0))
    {
        m_pClientOptions->SetDefaultOptions();
        SaveOptions();
        g_pExoResMan->RemoveResourceDirectory("OPTIONS:");
        return 1;
    }

    g_pExoResMan->CreateSignatureFile(sFile.CStr(), 0, 0, aSignature, 1);
    if (!g_pExoResMan->VerifySignatureFile(sFile.CStr(), aSignature))
    {

        m_bMainMenuTransition = TRUE;
        m_pClientOptions->SetDefaultOptions();
        SaveOptions();
        g_pExoResMan->RemoveResourceDirectory("OPTIONS:");
        return 0;
    }

    CResGFF* pGFF = new CResGFF(0, "OPT ", "opt");
    pGFF->GetTopLevelStruct(&cStruct);
    g_pAppManager->GetClientExoApp()->GetClientOptions()->LoadFromGFF(pGFF, &cStruct);
    g_pAurora->ResetGammaRamp(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->GetGammaSetting(), FALSE);
    if (pGFF != NULL)
    {
        delete pGFF;
    }
    g_pExoResMan->RemoveResourceDirectory("OPTIONS:");
    return 1;
}
#else
int CClientExoAppInternal::SaveOptions()  // PC 0x0063FC00 GOG 0x0063FA60
{
    CClientOptions* pClientOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();

    return pClientOptions->SaveOptions();
}
// PC 0x0063FC20 GOG 0x0063FA80
int CClientExoAppInternal::LoadOptions(BOOL bSetAntiAliasing)
{
    CClientExoApp* pClientExoApp;

    if (!m_pClientOptions->LoadOptions(bSetAntiAliasing))
    {
        m_pClientOptions->SetDefaultOptions();
    }

    pClientExoApp = g_pAppManager->GetClientExoApp();

    g_pAurora->ResetGammaRamp(
        pClientExoApp->GetClientOptions()->GetGammaSetting(), FALSE);

    return 1;
}
#endif
// PC 0x00643450 GOG 0x00643300 Xbox 0x000212E0
BOOL CClientExoAppInternal::ChangeCharacterToNextLivingPartyMember(
    BOOL bCheckDead, BOOL bPlaySound, unsigned char nPartyMembers)
{
    if (nPartyMembers == 0)
    {
        return TRUE;
    }

    if (g_pAppManager->GetServerExoApp() == NULL)
    {
        return FALSE;
    }

    OBJECT_ID oidPlayerCreature =
        g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                              ->GetClientObjectByObjectId(oidPlayerCreature);
    BOOL bFoundLiving = FALSE;
    if (pPlayer != NULL)
    {
        OBJECT_ID oidOriginalCharacter =
            m_pSWParty->GetPlayerCharacter()->GetObjectId();
        CSWSCreature* pPlayerServerCreature;
        if (bCheckDead)
        {
            OBJECT_ID oidPCObject = pPlayer->m_oidPCObject;
            pPlayerServerCreature = g_pAppManager->GetServerExoApp()
                                        ->GetCreatureByGameObjectID(
                                            oidPCObject);
            if (pPlayerServerCreature != NULL)
            {
                if (!pPlayerServerCreature->GetDead() &&
                    !pPlayerServerCreature->GetDeadTemp())
                {
                    bFoundLiving = TRUE;
                }
            }
        }

        CSWCCreature* pCharacter;
        unsigned char nScanned = 0;
        int nTries = nPartyMembers * 3;
        while (nScanned != nPartyMembers && nTries > 0)
        {
            ChangeCharacter(CSWParty::LEADER_NEXT, FALSE);
            CSWParty* pParty = m_pSWParty;
            pCharacter = pParty->GetPlayerCharacter();
            if (pCharacter != NULL)
            {
                BOOL bDead = pCharacter->GetServerCreature()->GetDead();
                BOOL bDeadTemp = pCharacter->GetServerCreature()->GetDeadTemp();
                if (bDead || bDeadTemp)
                {
                    nTries--;
                }
                if (!bDead && !bDeadTemp &&
                    (!bFoundLiving ||
                     pPlayerServerCreature->GetId() == pPlayer->m_oidPCObject))
                {
                    nScanned++;
                }
            }
        }

        if (nScanned == nPartyMembers && nTries > 0)
        {
            if (oidOriginalCharacter !=
                m_pSWParty->GetPlayerCharacter()->GetObjectId())
            {
                if (bPlaySound)
                {
                    PlayCharacterSelectSound(pCharacter);
                }
                return TRUE;
            }
            return FALSE;
        }
        if (nTries == 0)
        {
            return FALSE;
        }
        OBJECT_ID oidPCObject = pPlayer->m_oidPCObject;
        int nIndex = g_pAppManager->GetClientExoApp()->GetSWParty()
                         ->GetIndex(oidPCObject);
        ChangeCharacter(nIndex, FALSE);
        return FALSE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::DisplayOptionsLoadError()
{
}
// PC 0x00643630 GOG 0x006434E0 Xbox 0x00023CF0
void CClientExoAppInternal::UpdateLoadingScreenHint()
{
    if (GetLoadScreenHint() != 0)
    {
        unsigned long nTime = g_pExoBase->m_pcExoTimers->GetLowResolutionTimer();
        unsigned long nLastTime = m_nLoadScreenStartTime;
        if (nLastTime == 0)
            nLastTime = nTime;
        unsigned long nElapsed = nTime - nLastTime;
        m_nLoadScreenStartTime = nTime;
        nTime = m_nLoadScreenHintUpdateTimer;
        m_nLoadScreenHintUpdateTimer = nTime + nElapsed;
        if (m_nLoadScreenHintUpdateTimer >= LOAD_SCREEN_HINT_INTERVAL)
        {
            m_nLoadScreenHintUpdateTimer = 0;
            if (g_pAppManager->GetServerExoApp() == NULL ||
                g_pAppManager->GetServerExoApp()->GetModuleName().GetLength() <= 0)
            {
                CExoString sModule("");
                SetLoadScreenHint(GetNextLoadScreenHintSTRREF(
                    sModule, LOAD_SCREEN_HINT_GAMEPLAY));
            }
            else
            {
                SetLoadScreenHint(GetNextLoadScreenHintSTRREF(
                    g_pAppManager->GetServerExoApp()->GetModuleName(),
                    LOAD_SCREEN_HINT_STORY));
            }
        }
    }
}
#ifdef _XBOX
#define GAMEPLAY_HINT_COLUMN "GamePlayHintXBox"
#else
#define GAMEPLAY_HINT_COLUMN "GamePlayHint"
#endif
// PC 0x0063FC80 GOG 0x0063FAE0 Xbox 0x00021510
int CClientExoAppInternal::GetNextLoadScreenHintSTRREF(
    const CExoString& sModule, unsigned char nHintType)
{
    if (!sModule.IsEmpty())
    {
        char cArea = sModule[0];
        unsigned char nArea = cArea - '0';
        if (!sModule.CompareNoCase("950COR") && nArea < STORY_HINT_AREAS)
        {
            CExoIni cIni;
            CExoString sValue;
#ifdef _XBOX
            CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
            CClientOptions* pOptions = pClientExoApp->GetClientOptions();
            int nUnlocked = pOptions->m_nUnlockedSongs;
            nUnlocked |= 1 << nArea;
            pClientExoApp = g_pAppManager->GetClientExoApp();
            pOptions = pClientExoApp->GetClientOptions();
            pOptions->m_nUnlockedSongs = nUnlocked;
#else
            cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                              "UnlockedPlanetSongs");
            int nUnlocked = sValue.AsINT();
            nUnlocked |= 1 << nArea;
            cIni.WriteIniEntry(CExoString(nUnlocked), ".\\swkotor2.ini",
                               "Game Options", "UnlockedPlanetSongs");
#endif
        }
    }

    int nStrRef = 0;
    int nHint = 0;
    BOOL bStoryHint;
    switch (nHintType)
    {
    case LOAD_SCREEN_HINT_GAMEPLAY:
        bStoryHint = FALSE;
        break;
    case LOAD_SCREEN_HINT_STORY:
        bStoryHint = TRUE;
        break;
    default:
        if (g_pAppManager->GetServerExoApp() == NULL ||
            g_pAppManager->GetServerExoApp()->m_pcExoAppInternal == NULL)
            bStoryHint = FALSE;
        else
            bStoryHint = g_pAppManager->GetServerExoApp()->GetModulePreviouslyVisited(sModule);
        break;
    }
    if (!bStoryHint)
    {
        C2DA* pHints = new C2DA("loadscreenhints", FALSE);
        if (pHints == NULL)
            return 0;
        if (!pHints->Load2DArray())
        {
            delete pHints;
            return 0;
        }
        if (pHints->GetINTEntry(m_nGamePlayHint, GAMEPLAY_HINT_COLUMN, &nHint))
        {
            nStrRef = nHint;
            m_nGamePlayHint++;
        }
        else
        {
            m_nGamePlayHint = 0;
            if (pHints->GetINTEntry(m_nGamePlayHint, GAMEPLAY_HINT_COLUMN, &nHint))
            {
                nStrRef = nHint;
                m_nGamePlayHint++;
            }
        }
        pHints->Unload2DArray();
        delete pHints;
    }
    else
    {
        C2DA* pStoryHints = new C2DA("loadstoryhints", FALSE);
        if (pStoryHints == NULL)
            return 0;
        if (!pStoryHints->Load2DArray())
        {
            delete pStoryHints;
            return 0;
        }
        unsigned char nArea = sModule[0] - '0';
        if (nArea <= STORY_HINT_AREAS)
        {
            int nRows = pStoryHints->GetNumRows() + 1;
            int nTry = 0;
            CExoString sAreaNumber("AreaNumber");
            while (TRUE)
            {
                if (!pStoryHints->GetINTEntry(m_anStoryHint[nArea], sAreaNumber, &nHint))
                {
                    m_anStoryHint[nArea] = 0;
                    if (++nTry > nRows)
                        break;
                }
                else if (nHint != nArea)
                {
                    m_anStoryHint[nArea]++;
                    if (++nTry > nRows)
                        break;
                }
                else
                {
                    unsigned char bNoHint =
                        pStoryHints->GetINTEntry(m_anStoryHint[nArea], "StoryHint", &nHint) == FALSE;
                    nStrRef = bNoHint ? 0 : nHint;
                    m_anStoryHint[nArea]++;
                    break;
                }
            }
            pStoryHints->Unload2DArray();
            delete pStoryHints;
        }
        else
        {
            pStoryHints->Unload2DArray();
            delete pStoryHints;
            return 0;
        }
    }
    return nStrRef;
}
// PC 0x00640190 GOG 0x0063FFF0
void CClientExoAppInternal::SetMouseMode(unsigned char nMode)
{
#ifndef _XBOX
    HideMouse(4);
    g_pExoInput->SetMouseMode(nMode);
#endif

    if (m_pSWGuiManager != NULL)
    {
        if (nMode == 1)
        {
#ifndef _XBOX
            m_pSWGuiManager->ActivateSoftwareMouse();
#endif
        }
        else
        {
#ifndef _XBOX
            m_pSWGuiManager->DeactivateSoftwareMouse();
#endif
        }
    }

#ifndef _XBOX
    ShowMouse(4);
#endif
}
// PC 0x006401E0 GOG 0x00640040
void CClientExoAppInternal::CancelMovie()
{
    if (m_pMoviePlayer != NULL)
    {
#ifdef _XBOX
        m_pMoviePlayer->CancelMovie();
#else
        m_pMoviePlayer->CancelMovie(1, FALSE);
#endif
    }
}
// PC 0x00640200 GOG 0x00640060 Xbox 0x00021850
void CClientExoAppInternal::SetLastTarget(OBJECT_ID oidObject, BOOL bChanged)
{
    m_PauseFlags.m_Bits.m_bLastTargetChanged =
        (m_nLastTarget == oidObject) ? 0 : bChanged;
    m_nLastTarget = oidObject;
}
// PC 0x00640240 GOG 0x006400A0 Xbox 0x00021890
void CClientExoAppInternal::BusyWaitMenuMusic()
{
    unsigned long nStart =
        (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() /
                        1000);
    unsigned long nElapsed;

    if (m_pMenuMusic != NULL)
    {
        m_pMenuMusic->FadeAndStop(2500);
    }

    do
    {
        g_pExoSound->Render();
        nElapsed =
            (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() /
                            1000) -
            nStart;
    } while (nElapsed < 750);

    if (m_pMenuMusic != NULL)
    {
        m_pMenuMusic->Stop();
    }
}
// PC 0x006402C0 GOG 0x00640120 Xbox 0x00021910
void CClientExoAppInternal::BusyWaitMuteSound()
{
    unsigned long nStart =
        (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() /
                        1000);
    unsigned long nElapsed;

    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_MUTE);

    do
    {
        g_pExoSound->Render();
        nElapsed =
            (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() /
                            1000) -
            nStart;
    } while (nElapsed < 500);
}
// PC 0x00640330 GOG 0x00640190
void CClientExoAppInternal::DoQuickSave()
{
    CExoString sSaveDir("QUICKSAVE");
    CExoString sSaveName("QUICKSAVE");

    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();

#ifdef _XBOX
    pClientExoApp->SendSaveGameRequest(0, sSaveName);
#else
    pClientExoApp->SendSaveGameRequest(0, sSaveName, sSaveDir);
#endif
}

#ifndef _XBOX
void CClientExoAppInternal::SetToolTipInstantMode(BOOL bInstant)  // PC 0x006403C0 GOG 0x00640220
{
    if (m_pGuiInGame != NULL)
    {
        if (bInstant)
        {
            g_pGuiMan->m_fToolTipDelay = 0.0f;

            if (m_pGuiInGame->m_pMainInterface != NULL)
            {
                m_pGuiInGame->m_pMainInterface->DisplayToolTipMessage();
            }
        }
        else
        {
            double fToolTipDelay =
                g_pAppManager->GetClientExoApp()->GetClientOptions()->m_fToolTipDelay;

            g_pGuiMan->m_fToolTipDelay = fToolTipDelay;

            if (m_pGuiInGame->m_pMainInterface != NULL)
            {
                m_pGuiInGame->m_pMainInterface->RemoveToolTipMessage();
            }
        }
    }
}
#endif
// PC 0x00640430 GOG 0x00640290
void CClientExoAppInternal::HideMovieFadePanel()
{
    if (m_pMoviePlayer != NULL)
    {
#ifdef _XBOX
        m_pMoviePlayer->HideFadePanel(FALSE);
#else
        m_pMoviePlayer->HideFadePanel();
#endif
    }
}
// PC 0x00640440 GOG 0x006402A0
void CClientExoAppInternal::PauseAllSoundsForMovieLostFocus()
{
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_LOSTFOCUS, FALSE);
}
// PC 0x00640460 GOG 0x006402C0
void CClientExoAppInternal::ResumeStreamMusicForMovie()
{
    g_pExoSound->ResumeAllStreamingMusicForMovie();
}
#ifndef _XBOX
void CClientExoAppInternal::StartCreditSequence(const Vector& vColor,  // PC 0x00640470 GOG 0x006402D0
                                              const CExoString& sMusic)
{
    if (!m_bCreditSequenceInProgress)
    {
#ifdef _XBOX
        CSWGuiInGameCredits* pCredits = new CSWGuiInGameCredits(g_pGuiMan);
#else
        CSWGuiInGameCredits* pCredits = new CSWGuiInGameCredits(g_pGuiMan, sMusic);
#endif
        if (pCredits != NULL)
        {
            if (!g_pGuiMan->PanelExists(pCredits))
            {
                if (m_bEvilEndingHackInProgress)
                {
                    g_pGuiMan->AddPanel(pCredits, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
                }
                else
                {
                    g_pGuiMan->AddPanel(pCredits, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
                }
            }
            pCredits->m_vColor = vColor;
            if (m_pModule != NULL && m_pModule->m_pArea != NULL &&
                m_pModule->m_pArea->m_pAmbientSound != NULL)
            {
                m_pModule->m_pArea->m_pAmbientSound->StopSounds(FALSE);
            }
            m_bCreditSequenceInProgress = TRUE;
        }
    }
}
// PC 0x00640560 GOG 0x006403C0
void CClientExoAppInternal::StopCreditSequence()
{
    m_bCreditSequenceInProgress = FALSE;
}
#endif
void CClientExoAppInternal::PlayCharacterSelectSound(CSWCCreature* pCreature)  // PC 0x00640570 GOG 0x006403D0
{
    int nRoll = rand() % 3;

    if (nRoll == 0)
    {
        pCreature->PlaySoundSetSound(7, TRUE);
        return;
    }

    if (nRoll == 1)
    {
        pCreature->PlaySoundSetSound(8, TRUE);
        return;
    }

    pCreature->PlaySoundSetSound(9, TRUE);
}
// PC 0x006405C0 GOG 0x00640420
void CClientExoAppInternal::EnableMouseAtEndOfLoadModuleMovie()
{
    if (m_pMoviePlayer == NULL || !m_pMoviePlayer->IsMoviePlaying())
    {
        if (m_bEnableMouseAtEndOfLoadModuleMovie)
        {
            m_bEnableMouseAtEndOfLoadModuleMovie = FALSE;
#ifndef _XBOX
            ShowMouse(8);
#endif
        }
    }
}
// PC 0x00640600 GOG 0x00640460
CExoString CClientExoAppInternal::GetDisplayCharacterForKey(int nKey)
{
#ifndef _XBOX
    if (nKey >= CExoInput::KEYBOARD_START &&
        nKey < CExoInput::JOYSTICK_START)
    {
        return g_pExoInput->GetDisplayCharacterForKey(nKey);
    }
#endif
    return g_pTlkTable->GetSimpleString(48724);
}
#ifndef _XBOX
void CClientExoAppInternal::SetEvilEndingHackInProgress(BOOL bInProgress)  // PC 0x00640660 GOG 0x006404C0
{
    m_bEvilEndingHackInProgress = bInProgress;

    if (!bInProgress && m_pEvilEndingHackSound != NULL)
    {
        m_pEvilEndingHackSound->Stop();
        delete m_pEvilEndingHackSound;
        m_pEvilEndingHackSound = NULL;
    }
}
void CClientExoAppInternal::RestoreMousePositionTo(int nX, int nY)  // PC 0x006406B0 GOG 0x00640510
{
    m_nMouseX = nX;
    m_nMouseY = nY;
}
#endif
// PC 0x006406D0 GOG 0x00640530 Xbox 0x00021980
void CClientExoAppInternal::DoScreenShot()
{
    WIN32_FIND_DATA cFindData;
    HANDLE hFind;
    for (int nIndex = 0; nIndex < SCREENSHOT_MAX_INDEX; nIndex++)
    {
#ifdef _XBOX
        sprintf(m_szScreenShot, "T:\\K2_%05i.tga", nIndex);
#else
        sprintf(m_szScreenShot, "K2_%05i.tga", nIndex);
#endif
        hFind = FindFirstFile(m_szScreenShot, &cFindData);
        if (hFind == INVALID_HANDLE_VALUE)
            break;
        FindClose(hFind);
    }
    if (hFind == INVALID_HANDLE_VALUE)
        FindClose(hFind);
    m_bScreenShot = TRUE;
}
// PC 0x00640750 GOG 0x006405B0 Xbox 0x00021A00
void CClientExoAppInternal::UnloadSuperModelSet()
{
    switch (m_nSuperModelSet)
    {
    case 1:
        g_pExoResMan->RemoveEncapsulatedResourceFile("SUPERMODELS:smseta");
        break;
    case 2:
        g_pExoResMan->RemoveEncapsulatedResourceFile("SUPERMODELS:smsetb");
        break;
    case 3:
        g_pExoResMan->RemoveEncapsulatedResourceFile("SUPERMODELS:smsetc");
        break;
    }
}

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::DontUseThisSetPlayerCreature(OBJECT_ID oidObject)
{
    OBJECT_ID oidNormalized;

    if (oidObject != OBJECT_INVALID)
    {
        oidNormalized = oidObject | OBJECT_CLIENT_ID_MASK;
    }
    else
    {
        oidNormalized = OBJECT_INVALID;
    }

    CSWCCreature* pCreature = GetCreatureByGameObjectID(oidNormalized);

    if (pCreature != NULL)
    {
        m_oidCachedCreature = oidObject;
        m_nPlayerCreatureId = oidObject;
        m_pCachedCreature = pCreature;
        return TRUE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::ClearCameraInput()
{
    m_pModule->TurnCamera(0.0f, 0.0f);
    m_pModule->AcclTurnCamera(0.0f, 0.0f);
}

inline void CSWGuiManager::SetGuiScale(float fScale)
{
    m_fGuiScale = fScale;
}

#include "guiingameinl.h"

#ifndef _XBOX
BOOL CClientExoAppInternal::MainLoop()  // PC 0x0064EF30 GOG 0x0064EDE0
{
    BOOL bAreaReady = FALSE;
    static int a;

    if (m_pGuiInGame != NULL)
        m_pGuiInGame->SetAreaTransition(OBJECT_INVALID, Vector(0.0f, 0.0f, 0.0f));

    if (GetAreaNotReadyToDisplay() != 0 && m_pModule != NULL && GetPlayerCreature() != NULL)
    {
        if (!m_pModule->GetMiniGame() && m_oidFutureLeader != OBJECT_INVALID)
            CrownFutureLeader();
        else
        {
            if (m_pModule->GetMiniGame())
                SetInputClass(INPUT_CLASS_MINIGAME, TRUE);
            else
            {
                SetInputClass(INPUT_CLASS_GAME, TRUE);
                if (m_pPlayerControl != NULL)
                    m_pPlayerControl->SetEnabled(TRUE);
                if (m_pGuiInGame != NULL)
                    m_pGuiInGame->SetSWGuiStatus(CGuiInGame::GUISTATUS_SHOW_MAIN_INTERFACE, TRUE);
                m_pGuiInGame->InitializeMap();
            }
            EnableInput();
            m_pModule->GetModuleTitle();
#ifdef _XBOX
            WaitForMovie();
#else
            WaitForMovie(1);
            if (IsMoviePlaying() ||
                g_bRenderWindowActive)
                HideLoadScreen(TRUE, TRUE, TRUE);
            if (IsMoviePlaying() == TRUE)
                WaitForMovie(1);
            else
                m_aMoveToModuleMovies.RemoveAll(FALSE);
            if (!m_pModule->GetMiniGame())
                ShowMouse(MOUSE_HIDE_MINIGAME);
            RestoreResolutionFromMovie();
            m_pMoviePlayer->HideFadePanel();
#endif
            if (g_bRenderWindowActive || m_pModule->GetMiniGame())
            {
#ifdef _XBOX
                HideLoadScreen(1);
#else
                HideLoadScreen(TRUE, TRUE, TRUE);
#endif
                m_pCombatTimer->PauseWorldTimer();
                m_pPauseTimer->PauseWorldTimer();
                m_pAnimationTimer->PauseWorldTimer();
                m_pCombatTimer->ResetTimer(GetWorldTimer());
                m_pPauseTimer->ResetTimer(GetWorldTimer());
                m_pAnimationTimer->ResetTimer(GetWorldTimer());
                m_pWorldTimer->SetSnapshotTime();
                m_pCombatTimer->SetSnapshotTime();
                m_pPauseTimer->SetSnapshotTime();
                m_pAnimationTimer->SetSnapshotTime();
                CWorldTimer* pTimer = m_pPauseTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pAnimationTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pCombatTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                pTimer = m_pWorldTimer;
                pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
                m_pWorldTimer->UnpauseWorldTimer();
                m_pCombatTimer->UnpauseWorldTimer();
                m_pPauseTimer->UnpauseWorldTimer();
                m_pAnimationTimer->UnpauseWorldTimer();
                g_pAppManager->GetServerExoApp()->GetWorldTimer()->SetSnapshotTime();
                g_pAppManager->GetServerExoApp()->GetWorldTimer()->UnpauseWorldTimer();
                if (!g_pAppManager->GetServerExoApp()->GetAutoSavePending())
                {
                    m_pModule->m_pArea->StartSounds();
                    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState ||
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bHoldWorldFadeInForDialog)
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bHoldWorldFadeInForDialog = TRUE;
                    else
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->StartGlobalFade(
                            TRUE, 0.5f, 1.0f, Vector(0.0f, 0.0f, 0.0f));
                    SetCanSendDialog(TRUE);
                    g_pExoInput->EndAttemptedBind();
                    m_pGuiInGame->SetGlobalUnpauseableState(FALSE);
                    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
                }
                bAreaReady = TRUE;
                DumpLogCounters(NULL);
            }
        }
    }

    if (GetActivePauseState() == 0)
        m_pWorldTimer->SetSnapshotTime();
    if (GetActivePauseState() != PAUSE_STATE_COMBAT)
        m_pCombatTimer->SetSnapshotTime();
    m_pPauseTimer->SetSnapshotTime();
    CSWReentrantServerStats* pStats = g_pAppManager->m_pReentrantServerStats;
    if (pStats->m_bOperationActive == TRUE)
    {
        if (!g_pAppManager->GetClientExoApp()->GetCaptureEventPlayBack())
        {
            m_pNetLayer->ProcessReceivedFrames();
            m_pNetLayer->UpdateStatusLoop(CNetLayer::APPLICATION_CLIENT);
        }
        StallServerCode();
        pStats = g_pAppManager->m_pReentrantServerStats;
        if (pStats->m_bOperationActive &&
            (pStats->m_nOperation == CSWReentrantServerStats::OPERATION_LOAD_MODULE ||
             g_pAppManager->m_pReentrantServerStats->m_nOperation == CSWReentrantServerStats::OPERATION_LOAD_GAME))
        {
            m_nAreaNotReadyToDisplay = 1;
            if (g_pAppManager->m_pReentrantServerStats->m_nError == 4)
            {
                DeltaT = (int)m_pWorldTimer->GetSnapshotTimeDifference() / 1000000.0f;
                ProcessInput(DeltaT);
            }
            return m_bExitGame && m_bExitGamePending;
        }
    }
    DeltaT = (int)m_pWorldTimer->GetSnapshotTimeDifference() / 1000000.0f;
    g_pExoResMan->Update(0);
    if (m_pSWParty != NULL && m_pModule != NULL && m_pModule->m_pArea != NULL)
        m_pSWParty->Update(DeltaT);
    AurMakeCurrent();
    ProcessInput(DeltaT);
    UpdateDeathSequence();
    if (m_bEndGamePending &&
        !g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bControllerPauseActive)
    {
        if (m_fEndGamePendingDelay > 0.0f)
        {
            if (!m_pSWGuiManager->PanelExists(m_pGuiInGame->GetDeathDisplay()) &&
                m_bShowEndGameDeathMessage)
            {
                CGuiInGame* pGui = m_pGuiInGame;
                pGui->DisplayDeathMessage();
            }
        }
        else if (!m_nGameOver)
        {
#ifndef _XBOX
            m_pGuiInGame->RemoveDeathMessage(true);
            m_pGuiInGame->HideSWInGameGui(FALSE);
#endif
            if (g_pAppManager->GetServerExoApp() != NULL)
                g_pAppManager->GetServerExoApp()->UnloadModule();
            g_pAppManager->DestroyServer();
            DisplayMainMenu(FALSE);
            m_pGuiInGame->ShutDown();
            m_bEndGamePending = FALSE;
            m_fEndGamePendingDelay = 0.0f;
            m_bShowEndGameDeathMessage = TRUE;
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
            m_bStartMenuMusicOnMovieEnd = TRUE;
            StartMenuMusic(TRUE, MENU_MUSIC_VOLUME, MENU_MUSIC_PRIORITY_GROUP);
            m_pGuiInGame->SetSWGuiStatus(CGuiInGame::GUISTATUS_DIALOG, TRUE);
        }
    }
    BOOL bSlowMotion = m_bGuiGameSlow;
    if (bSlowMotion || SlowGame)
        SetGameSpeed(0.25f);
    else
        SetGameSpeed(1.0f);
    if (!g_pAppManager->GetClientExoApp()->GetCaptureEventPlayBack())
    {
        m_pNetLayer->ProcessReceivedFrames();
        m_pNetLayer->UpdateStatusLoop(CNetLayer::APPLICATION_CLIENT);
    }
    if (m_bRunScript)
    {
        g_pVirtualMachine->RunScript(&m_sRunScript, 0, FALSE);
        m_bRunScript = FALSE;
    }
    if (GetPlayerCreature() != NULL &&
        GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
    {
        if (m_fPlayerAnimationTime <= DeltaT)
        {
            m_fPlayerAnimationTime = 0.0f;
            if (m_lstPlayerAnimations.GetHeadPos() == NULL)
                a = 0;
            else
            {
                CExoString sAnimation;
                CQueuedAnim* pAnimation = m_lstPlayerAnimations.RemoveHead();
                float fTime;
                float fLength;
                if (pAnimation != NULL)
                {
                    if (pAnimation->sAnimation.GetLength() > 0)
                        GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->GetAnimation(
                            pAnimation->sAnimation.CStr(), &fTime, &fLength);
                    else
                    {
                        sAnimation = GetPlayerCreature()->GetAnimationBase()->GetAnimationName(pAnimation->nAnimation);
                        GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->GetAnimation(
                            sAnimation.CStr(), &fTime, &fLength);
                    }
                    while (m_lstPlayerAnimations.GetHeadPos() != NULL &&
                           fLength == Gob::ANIMATION_LENGTH_NOT_FOUND)
                    {
                        pAnimation = m_lstPlayerAnimations.RemoveHead();
                        if (pAnimation != NULL)
                            GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->GetAnimation(
                                pAnimation->sAnimation.CStr(), &fTime, &fLength);
                    }
                    if (pAnimation != NULL)
                    {
                        if (printanimqueue)
                        {
                            CExoString sText;
                            if (pAnimation->sAnimation.GetLength() > 0)
                                sText.Format("Playing next anim in queue: %s", pAnimation->sAnimation.CStr());
                            else
                                sText.Format("Playing next anim in queue: %s", sAnimation.CStr());
                            AurPostString(sText.CStr(), 0, printanimqueueoffset + a++ % 5, printanimqueuestringlife);
                        }
                        if (pAnimation->sAnimation.GetLength() > 0)
                        {
                            if (fLength > 0.0f)
                            {
                                if (pAnimation->bLooping)
                                {
                                    GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->PlayAnimation(
                                        pAnimation->sAnimation.CStr(), 1.0f, 0, 0.0f);
                                    m_fPlayerAnimationTime = pAnimation->fDuration;
                                }
                                else
                                {
                                    GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->PlayAnimation(
                                        pAnimation->sAnimation.CStr(), 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f);
                                    m_fPlayerAnimationTime = fLength;
                                }
                            }
                        }
                        else if (GetPlayerCreature()->AnimationLooping(pAnimation->nAnimation))
                        {
                            GetPlayerCreature()->SetAnimation(pAnimation->nAnimation, 0, 0);
                            m_fPlayerAnimationTime = pAnimation->fDuration;
                        }
                        else
                        {
                            GetPlayerCreature()->AddFireForgetAnimation(pAnimation->nAnimation, NULL);
                            m_fPlayerAnimationTime = GetPlayerCreature()->GetAnimationBase()->GetAnimationLength(
                                pAnimation->nAnimation) * 0.001f;
                        }
                    }
                }
            }
        }
        else
            m_fPlayerAnimationTime -= DeltaT;
    }

    CSWCCreature* pCharacter = m_pSWParty->GetCharacter(0);
    CSWCModule* pModule = m_pModule;
    unsigned long nDay;
    unsigned long nTime;
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    if (pModule != NULL && pModule->m_pArea != NULL)
    {
        CSWCArea* pArea = pModule->m_pArea;
        if (!m_bAreaSoundsHeld && m_bSuppressLoadBar)
            m_bAreaSoundsHeld = TRUE;
        else if (m_bAreaSoundsHeld && !m_bSuppressLoadBar)
        {
            pArea->StartSounds();
            m_bAreaSoundsHeld = FALSE;
        }
        CAurScene* pScene = pArea->m_pScene;
        if (pScene != NULL && pCharacter != NULL)
        {
            if (!m_pGuiInGame->m_nGlobalDialogState)
                pScene->SetSceneFocus(pCharacter->m_vPosition);
            else
                pScene->SetSceneFocus(m_pGuiInGame->GetDialogCameraPosition(TRUE));
        }
        CGuiInGame* pGui = m_pGuiInGame;
        CSWGuiTutorialBox* pTutorialBox = pGui->m_pTutorialBox;
        BOOL bTutorial = m_pSWGuiManager->PanelExists(pTutorialBox);
        if (!g_pAppManager->GetClientExoApp()->GetCaptureEventPlayBack() &&
            m_nInputClass != INPUT_CLASS_MINIGAME && !bTutorial)
            UpdateCamera(DeltaT);
        if (bTutorial)
        {
            ClearCameraInput();
        }
        g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
        m_pClientAIMaster->UpdateState();
        g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
        g_AIUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode == CClientOptions::CAMERA_MODE_NAVIGATE &&
            g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
            g_pAppManager->GetClientExoApp()->GetModule()->GetCamera() != NULL)
            UpdateRoom(g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->GetPosition());
        else if (pCharacter != NULL)
        {
            if (!m_pGuiInGame->m_nGlobalDialogState)
                UpdateRoom(pCharacter->m_vDesiredPosition);
            else
                UpdateRoom(m_pGuiInGame->GetDialogCameraPosition(FALSE));
        }
    }
    if (m_pGuiInGame != NULL && m_pGuiInGame->m_oidCameraAnimationObject != OBJECT_INVALID &&
        g_pAppManager->GetServerExoApp() != NULL)
    {
        OBJECT_ID oidServerObject =
            g_pAppManager->GetServerExoApp()->ClientToServerObjectId(m_pGuiInGame->m_oidCameraAnimationObject);
        CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidServerObject);
        if (pObject != NULL && pObject->AsSWSObject() != NULL)
        {
            pObject->AsSWSObject()->UpdateDialog();
            if (pObject->AsSWSObject()->m_bDialogEnded)
                pObject->AsSWSObject()->DeleteDialog();
        }
    }
    if (m_pGuiInGame != NULL)
    {
        m_pGuiInGame->UpdateDialog();
        m_pGuiInGame->UpdateAreaTransitionGUI();
    }
    if ((m_nInputClass == INPUT_CLASS_GAME || m_nInputClass == INPUT_CLASS_FREE_LOOK) &&
        !m_nAreaNotReadyToDisplay && !m_pGuiInGame->IsGlobalFading() &&
        !m_pGuiInGame->IsGlobalFadeObscuring())
    {
        DoPassiveSelection(DeltaT);
        UpdateCombatMode();
    }
    UpdateHostileHilite((__int64)g_pAppManager->m_pClientExoApp->m_pcExoAppInternal->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f);
    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    if (m_pGuiInGame->GetPendingStatusSummary() && m_nInputClass == INPUT_CLASS_GAME &&
        !m_nAreaNotReadyToDisplay && !m_pGuiInGame->m_bHoldWorldFadeInForDialog &&
        !m_pGuiInGame->m_nGlobalDialogState && !m_pGuiInGame->IsGlobalFading() &&
        !m_pGuiInGame->IsGlobalFadeObscuring())
    {
        if (m_fStatusSummaryDelay == 0.0f)
            m_fStatusSummaryDelay = 0.25f;
        else
        {
            if (DeltaT < 0.25f)
                m_fStatusSummaryDelay -= DeltaT;
            if (m_fStatusSummaryDelay <= 0.0f)
            {
                m_fStatusSummaryDelay = 0.0f;
                m_pGuiInGame->ShowStatusSummary();
            }
        }
    }
    else if (m_fStatusSummaryDelay != 0.0f)
        m_fStatusSummaryDelay = 0.0f;
    m_pSWGuiManager->Update(DeltaT);
    bool bForceSight = g_ForceSight;
    g_ForceSight = false;
    m_pSWGuiManager->SetGuiScale(DeltaT);
    DeltaT = (__int64)g_pAppManager->m_pClientExoApp->m_pcExoAppInternal->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f;
    if (m_fMouseHideTime > 0.0f)
    {
        m_fMouseHideTime -= DeltaT;
        if (m_fMouseHideTime <= 0.0f)
            ShowMouse(0);
    }
    m_pSWGuiManager->Draw(DeltaT);
    if (!m_pSWGuiManager->PanelExists(m_pGuiInGame->GetMainInterface()))
        m_pGuiInGame->RePopulateMainInterface();
    DeltaT = m_pSWGuiManager->m_fGuiScale;
    g_ForceSight = bForceSight;
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_GuiUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    UpdateRumble(DeltaT);
    if ((g_pAppManager->GetServerExoApp() != NULL &&
         !g_pAppManager->GetServerExoApp()->GetMoveToModulePending()) ||
        g_pAppManager->GetServerExoApp() == NULL)
        m_pGuiInGame->UpdateControllerPauseState();
    if (m_nAttackMashTutorialTimer > 0)
    {
        unsigned long nElapsed = (unsigned long)(DeltaT * 1000.0f);
        if (m_nAttackMashTutorialTimer <= nElapsed)
            m_nAttackMashTutorialTimer = 0;
        else
            m_nAttackMashTutorialTimer -= nElapsed;
    }
    if (g_pExoSound != NULL)
        UpdateSoundEngine();
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_SndUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
    if (m_bScreenShot && g_bEnableScreenCapture)
    {
        AurSnapshot(m_szScreenShot);
        m_bScreenShot = FALSE;
    }
    if (bAreaReady)
        m_nAreaNotReadyToDisplay = 0;
    if (m_fEnemyAutoPauseTimer > 0.0f)
    {
        m_fEnemyAutoPauseTimer -= DeltaT;
        if (m_fEnemyAutoPauseTimer <= 0.0f && !m_nCombatMode)
        {
#ifdef _XBOX
            SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ENEMY_SIGHTED);
#else
            SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ENEMY_SIGHTED);
            SetAutoPaused(TRUE, m_nDelayedAutoPauseType);
            m_nDelayedAutoPauseType = AUTO_PAUSE_TYPE_UNSET;
#endif
        }
    }
    else if (m_fEnemyAutoPauseDelay > 0.0f)
        m_fEnemyAutoPauseDelay -= DeltaT;
    if (m_fEnemyAutoPauseCooldown > 0.0f)
        m_fEnemyAutoPauseCooldown -= DeltaT;
    if (m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame)
    {
#ifdef _XBOX
        m_pSWCMessage->SendPlayerToServerInput_TogglePauseRequest();
        m_pGuiInGame->SetPaused(GetPausedByCombat(), m_nTogglePauseType);
#else
        CSWSArea* pServerArea;
        if (m_pModule == NULL || m_pModule->m_pArea == NULL ||
            (pServerArea = m_pModule->m_pArea->GetServerArea()) == NULL ||
            !pServerArea->m_bTransitionPending)
        {
            if (GetPausedByCombat() != m_bTogglePause)
                m_pSWCMessage->SendPlayerToServerInput_TogglePauseRequest();
            m_pGuiInGame->SetPaused(GetPausedByCombat(), m_nTogglePauseType);
        }
#endif
        m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame = 0;
    }
    if (m_nTutorialReason != TUTORIAL_REASON_UNSET)
    {
        m_pGuiInGame->ShowTutorialWindow(m_nTutorialReason, m_oidTutorialInstigator, m_oidTutorialTarget, m_nTutorialActionParam);
        m_nTutorialReason = TUTORIAL_REASON_UNSET;
    }
    return m_bExitGame && m_bExitGamePending;
}
#endif
// Dead code: not in the PC executable
void CClientExoAppInternal::DestroyQuestJournal()  // Xbox 0x00030800
{
    if (m_pQuestJournal != NULL)
    {
        delete m_pQuestJournal;
        m_pQuestJournal = NULL;
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
const char* testmovie(char* sCommand)
{

    CClientExoAppInternal* pInternal = g_pAppManager->m_pClientExoApp->m_pcExoAppInternal;
    pInternal->m_aMovieQueueFlags.Add(0);
    pInternal->AddMovieToExoArrayList(CExoString("55"), pInternal->m_aMovieQueue);
    pInternal = g_pAppManager->m_pClientExoApp->m_pcExoAppInternal;
    pInternal->m_aMovieQueueFlags.Add(1);
    pInternal->AddMovieToExoArrayList(CExoString("credits"), pInternal->m_aMovieQueue);
    g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->PlayMovieQueue(1);
    return "Success";
}
#endif

#ifdef _XBOX

BOOL CClientExoAppInternal::ChangeCharacterToNextLivingPartyMember(  // Xbox 0x000212E0
    BOOL bCheckDead, BOOL bPlaySound)
{
    OBJECT_ID oidPlayerCreature =
        g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                              ->GetClientObjectByObjectId(oidPlayerCreature);
    BOOL bFoundLiving = FALSE;
    BOOL bSelectingTarget = m_pGuiInGame->m_pMainInterface->m_bSelectingUseItemTarget;
    CSWCCreature* pLeader = m_pSWParty->GetCharacter(0);
    if (pLeader != NULL)
    {
        CSWSCreature* pLeaderServerCreature = pLeader->GetServerCreature();
        if (pLeaderServerCreature != NULL &&
            (pLeaderServerCreature->GetDead() || pLeaderServerCreature->GetDeadTemp()))
        {
            bSelectingTarget = FALSE;
        }
    }
    if (pPlayer != NULL && !bSelectingTarget)
    {
        if (bCheckDead != FALSE)
        {
            OBJECT_ID oidPCObject = pPlayer->m_oidPCObject;
            CSWSCreature* pPlayerServerCreature =
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                    oidPCObject);
            if (pPlayerServerCreature != NULL &&
                !pPlayerServerCreature->GetDead() &&
                !pPlayerServerCreature->GetDeadTemp())
            {
                bFoundLiving = TRUE;
            }
        }

        for (unsigned char nMember = 0;
             nMember < m_pSWParty->GetNumCharacters(); nMember++)
        {
            ChangeCharacter(CSWParty::LEADER_NEXT, bPlaySound);
            CSWCCreature* pCharacter = m_pSWParty->GetPlayerCharacter();
            if (pCharacter != NULL)
            {
                OBJECT_ID oidServer =
                    g_pAppManager->GetServerExoApp()->ClientToServerObjectId(
                        pCharacter->GetObjectId());
                CSWSCreature* pServerCreature =
                    g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                        oidServer);
                if (!pServerCreature->GetDead() &&
                    !pServerCreature->GetDeadTemp() &&
                    (!bFoundLiving ||
                     pServerCreature->GetId() == pPlayer->m_oidPCObject))
                {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
#endif

#ifdef _XBOX

int CClientExoAppInternal::WaitForMovie()  // Xbox 0x00023440
{
    int nPumpCount = 0;
    BOOL bInputActive = g_pExoInput->GetActive();
    BOOL bCancelled = FALSE;

    if (g_pExoInput != NULL)
    {
        g_pExoInput->SetActive(TRUE);
    }

    if (IsMoviePlaying())
    {
        m_pMoviePlayer->SetFadeMsg(STRREF_MOVIE_LOADING);
    }

    while (IsMoviePlaying())
    {
        if (nPumpCount == 500 && !bCancelled)
        {
            Sleep(0);
            int nEvents;
            CExoArrayList<CExoInputEvent> aEvents = g_pExoInput->GetEvents(nEvents, INPUT_CLASS_MOVIE);
            if (nEvents)
            {
                for (int i = 0; i < nEvents; i++)
                {
                    unsigned long nEvent = aEvents[i].m_pDesc->m_nEvent;
                    if (aEvents[i].m_nValue &&
                        (nEvent == INPUT_EVENT_MOVIE_BACK_BUTTON || nEvent == INPUT_EVENT_MOVIE_B_BUTTON ||
                         (m_PauseFlags.m_Bits.m_bAnyButtonSkipsMovie &&
                          (nEvent == INPUT_EVENT_MOVIE_A_BUTTON || nEvent == INPUT_EVENT_MOVIE_START_BUTTON))))
                    {
                        m_pMoviePlayer->SetFadeMsg(STRREF_MOVIE_SKIPPING);
                        while (m_pMoviePlayer->IsMoviePlaying())
                        {
                            m_pMoviePlayer->CancelMovie();
                            Sleep(0);
                        }
                        g_pExoInput->ClearEvents();
                        bCancelled = TRUE;
                        break;
                    }
                }
            }
            nPumpCount = 0;
        }
        else
        {
            nPumpCount++;
        }
    }

    m_pMoviePlayer->HideFadePanel(FALSE);
    g_pAppManager->GetClientExoApp()->RemoveMoveToModuleMovies();
    if (m_bEnableMouseAtEndOfLoadModuleMovie)
    {
        m_pGuiInGame->SetGlobalUnpauseableState(FALSE);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
        CWorldTimer* pClientTimer = g_pAppManager->GetClientExoApp()->GetWorldTimer();
        pClientTimer->UnpauseWorldTimer();
        CWorldTimer* pServerTimer = g_pAppManager->GetServerExoApp()->GetWorldTimer();
        pServerTimer->UnpauseWorldTimer();
    }

    if (g_pExoInput != NULL)
    {
        g_pExoInput->SetActive(bInputActive);
    }
    if (!bInputActive)
    {
        TurnOffKeyboardModal();
    }

    m_pMoviePlayer->SetFadeMsg(0);
    return bCancelled;
}
#endif

#ifdef _XBOX

void CClientExoAppInternal::StartServices(BOOL bPlayLoadMusic,  // Xbox 0x0002DBA0
                                        const CExoString& sModule,
                                        const CExoString& sLoadMusic,
                                        const CExoString& sLoadScreen,
                                        unsigned long nPlayerId)
{
    CExoIni cIni;
    CExoString sValue;
    CExoString sFileName;
    int nLegalDisplayMinimum = 0;

    m_pClientMsgSysAdmin = new CClientMsgSysAdmin();
    m_pWorldTimer = new CWorldTimer;
    m_pCombatTimer = new CWorldTimer;
    m_pPauseTimer = new CWorldTimer;
    m_pAnimationTimer = new CWorldTimer;
    m_pGameObjectArray = new CGameObjectArray(TRUE);
    g_pExoResMan = new CExoResMan;
    if (!bPlayLoadMusic)
    {
        char szCacheFile[32];
        WIN32_FIND_DATA cFindData;
        sprintf(szCacheFile, "z:\\cache\\_build_%s_.res", g_sBuildNumber.CStr());
        HANDLE hFind = FindFirstFile(szCacheFile, &cFindData);
        if (hFind == INVALID_HANDLE_VALUE)
        {
            g_pExoResMan->CleanDirectory("CACHE:", TRUE, TRUE);
            HANDLE hFile = CreateFile(szCacheFile, GENERIC_WRITE,
                                      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                      NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
            DWORD nWritten;
            WriteFile(hFile, &nWritten, sizeof(nWritten), &nWritten, NULL);
            CloseHandle(hFile);
        }
        CloseHandle(hFind);
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options",
                          "AllowWindowedMode"))
        g_bAllowWindowedMode = sValue.AsINT() != 0;
    g_pAurora = NewCAurora();
    g_pExoInput = new CExoInput;
    CreateWorldJournal();
    m_pNetLayer = new CNetLayer;
    if (m_pServerInfo == NULL)
        m_pServerInfo = new CServerInfo;
    m_pSWCMessage = new CSWCMessage;
    m_pClientAIMaster = new CClientAIMaster;
    m_pClientAIMaster->SetExoAppInternal(this);

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Game Options",
                          "EnableReleaseLogging"))
        g_pExoBase->m_pcExoDebug->SetEnabled(sValue.AsINT() != 0);
    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Game Options",
                          "ExtendedResourceTracking"))
        g_bExtendedResourceTracking = sValue.AsINT() > 0;
    else
        g_bExtendedResourceTracking = false;
    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Game Options",
                          "LegalDisplayMinimum"))
        nLegalDisplayMinimum = sValue.AsINT();
    g_pExoBase->m_pcExoDebug->OpenLogFiles("swc");

    g_pExoResMan->AddResourceDirectory("TEMPCLIENT:");
    g_pExoResMan->AddResourceDirectory("OVERRIDE:");
    g_pSWTlkTable = new CSWTlkTable;
    g_pTlkTable = g_pSWTlkTable;
    if (bPlayLoadMusic)
    {
        MountDownloadedContent(FALSE, FALSE);
    }
    else
    {
        g_pExoResMan->CacheResource("HD0:DATAXBOX\\templates", RESTYPE_BIF);
        g_pExoResMan->CacheResource("HD0:DATAXBOX\\gui", RESTYPE_BIF);
    }
    g_pExoResMan->AddResourceDirectory("RIMSXBOX:");
    g_pAuroraInterface = new CAuroraInterface;
    ReInitAurora(g_nScreenWidth, g_nScreenHeight, g_nBitsPerPixel, g_nReInitializing == 2);
    if (bPlayLoadMusic)
    {
        g_pAurora->ResetGammaRamp(
            g_pAppManager->GetClientExoApp()->GetClientOptions()->GetGammaSetting(), FALSE);
    }
    else
    {
        g_pAppManager->GetClientExoApp()->GetClientOptions()->SetDefaultOptions();
        g_pAppManager->GetClientExoApp()->LoadOptions();
    }
    BOOL bMissing = m_bMissingFilePending;
    if (bMissing == TRUE)
        g_pExoResMan->ReportMissingFile("", 0xffff, TRUE);
    m_pSWGuiManager = new CSWGuiManager;
    m_pSWGuiManager->SetSize(g_nScreenWidth, g_nScreenHeight);
    if (!bPlayLoadMusic)
    {
        if (g_pExoResMan->Exists("LEGAL", RESTYPE_RIM))
            g_pExoResMan->AddResourceImageFile("RIMSXBOX:LEGAL");
        if (g_pExoResMan->Exists("LEGALDX", RESTYPE_RIM))
            g_pExoResMan->AddResourceImageFile("RIMSXBOX:LEGALDX");
        m_pLegalScreen = new CSWGuiLegalScreen(m_pSWGuiManager, nLegalDisplayMinimum);
        m_pSWGuiManager->AddPanel(m_pLegalScreen, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        (m_pLegalScreen)->SetImage("leclogo");
        g_pExoResMan->CacheResource("HD0:DATAXBOX\\dialogs", RESTYPE_BIF);
    }
    InitializeMoviePlayer();
    g_pExoResMan->AddFixedKeyTableFile("HD0:CHITIN");
    if (!bPlayLoadMusic)
    {
        WIN32_FIND_DATA cFindData;
        HANDLE hFind;
        memset(&cFindData, 0, sizeof(cFindData));
        cFindData.dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;
#define XBOX_CHECK_DATA_DIRECTORY(sDirectory)                                  \
        hFind = FindFirstFile("d:\\" sDirectory, &cFindData);                  \
        if (hFind == INVALID_HANDLE_VALUE)                                     \
            g_pExoResMan->ReportMissingFile(sDirectory, RESTYPE_INVALID, 1);   \
        CloseHandle(hFind)
        XBOX_CHECK_DATA_DIRECTORY("dataxbox");
        XBOX_CHECK_DATA_DIRECTORY("lips");
        XBOX_CHECK_DATA_DIRECTORY("Modules");
        XBOX_CHECK_DATA_DIRECTORY("Movies");
        XBOX_CHECK_DATA_DIRECTORY("rimsxbox");
        XBOX_CHECK_DATA_DIRECTORY("StreamMusic");
        XBOX_CHECK_DATA_DIRECTORY("StreamSounds");
        XBOX_CHECK_DATA_DIRECTORY("StreamVoice");
        XBOX_CHECK_DATA_DIRECTORY("SuperModels");
#undef XBOX_CHECK_DATA_DIRECTORY
    }
    sFileName = g_pExoResMan->CacheResource("HD0:DIALOG", RESTYPE_TLK);
    if (!g_pTlkTable->OpenFile(sFileName))
        g_pExoResMan->ReportMissingFile("dialog", RESTYPE_TLK, TRUE);
    InitializeSoundOptions();
    if (bPlayLoadMusic)
    {
        if (m_pGuiLoadScreen == NULL)
        {
            m_pGuiLoadScreen = new CSWGuiLoadScreen(m_pSWGuiManager);
            m_sLoadScreenImage = sModule;
            m_bShowLoadScreen = TRUE;
            ShowLoadScreen(TRUE, TRUE, FALSE);
            if (m_pGuiLoadScreen != NULL)
                m_pGuiLoadScreen->SetHint(nPlayerId);
            unsigned char nLoadStep = m_aLoadSteps[0];
            SetLoadBarProgress(nLoadStep - 5, TRUE);
            if (m_aMoveToModuleMovies.num == 0)
                m_pGuiLoadScreen->Draw(1.0f / 30.0f);
        }
        PlayLoadModuleMovies();
    }
    g_pExoResMan->AddResourceDirectory("HD0:MOVIES");
    if (sLoadScreen == "" && sModule != "")
    {
        SetLoadBarProgress(20, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    else if (sLoadScreen != "" && sModule != "")
    {
        SetLoadBarProgress(3, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    if (!bPlayLoadMusic)
    {
        g_pExoResMan->CacheResource("HD0:DATAXBOX\\2DA", RESTYPE_BIF);
        (m_pLegalScreen)->SetImage("obsidianlogo");
    }
    g_pExoResMan->CacheResource("HD0:gui", RESTYPE_ERF);
    g_pExoResMan->CacheResource("HD0:DATAXBOX\\scripts", RESTYPE_BIF);
    if (sLoadScreen == "" && sModule != "")
    {
        SetLoadBarProgress(30, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    else if (sLoadScreen != "" && sModule != "")
    {
        SetLoadBarProgress(5, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    if (sLoadScreen == "" && sModule != "")
    {
        SetLoadBarProgress(40, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    else if (sLoadScreen != "" && sModule != "")
    {
        SetLoadBarProgress(10, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    if (bPlayLoadMusic)
    {
        m_sLoadMusic = sLoadMusic;
        StartLoadMusic();
    }
    AddDownloadedResources();
    if (sLoadScreen == "" && sModule != "")
    {
        SetLoadBarProgress(50, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    m_pNetLayer->Initialize(g_pAppManager->GetClientExoApp());
    srand(GetTickCount());
    m_pModule = new CSWCModule;
    if (m_pModule != NULL)
    {
        if (sLoadScreen == "" && sModule != "")
        {
            SetLoadBarProgress(60, TRUE);
            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
        }
        BOOL bTexturePack = cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini",
                                            "Display Options", "TexturePack");
        int nTexturePack = sValue.AsINT();
        if (bTexturePack && nTexturePack < 4)
            SetTexturePack(nTexturePack, FALSE);
        else
            SetTexturePack(3, TRUE);

        WIN32_FIND_DATA cFindData;
        memset(&cFindData, 0, sizeof(cFindData));
        HANDLE hFind = FindFirstFile("d:\\guilocal.erf", &cFindData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            g_pExoResMan->AddEncapsulatedResourceFile(
                g_pExoResMan->CacheResource("HD0:guilocal", RESTYPE_ERF), 2);
        }
        FindClose(hFind);

        AddPatchFiles(FALSE);

        BOOL bFullScreen;
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options", "FullScreen"))
            bFullScreen = sValue.AsINT();
        else
        {
            bFullScreen = FALSE;
            sValue.Format("%d", bFullScreen);
            cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Display Options", "FullScreen");
        }
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options", "Disable Movies"))
            m_bMovieDisabled = sValue.AsINT();
        else
            m_bMovieDisabled = FALSE;
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Display Options",
                              "Disable Intro Movies"))
            m_bSkipIntro = sValue.AsINT();
        else
            m_bSkipIntro = FALSE;
        m_nCodeWord = g_pAppManager->GetCodeWord();
        if (sLoadScreen == "" && sModule != "")
        {
            SetLoadBarProgress(70, TRUE);
            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
        }
        ReadAndSetVideoMode(TRUE, bFullScreen);
        if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Profile", "Player Name") == TRUE)
            m_sClientName = sValue;
        else
            m_sClientName = g_pTlkTable->GetSimpleString(0);
        m_nClientLanguage = g_pTlkTable->GetLanguageVersion();
        if (m_nClientLanguage >= CTlkTable::LANGUAGE_ASIAN_START)
            m_bClientImeUI = TRUE;
        CreateQuestJournal();
        m_pSoundSetList = new CSoundSetList;
        LoadItemDropSoundList();
        if (sLoadScreen == "" && sModule != "")
        {
            SetLoadBarProgress(80, TRUE);
            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
        }
        InitializeClientOptions();
        m_pSWGuiManager->LoadGuiSounds();
        m_pGuiInGame = new CGuiInGame;
        if (m_pGuiInGame != NULL)
        {
            C2DA* pRumble = new C2DA("rumble", FALSE);
            pRumble->Load2DArray();
            m_aRumblePatterns.SetSize(pRumble->GetNumRows());
            for (int nRow = 0; nRow < pRumble->GetNumRows(); nRow++)
                m_aRumblePatterns[nRow].LoadPattern(nRow, pRumble);
            delete pRumble;
            if (!bPlayLoadMusic)
            {
                if (m_pGuiLoadScreen == NULL)
                    m_pGuiLoadScreen = new CSWGuiLoadScreen(m_pSWGuiManager);
            }
            else
            {
                if (sLoadScreen == "" && sModule != "")
                {
                    SetLoadBarProgress(90, TRUE);
                    UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
                }
                else
                {
                    unsigned char nLoadStep = m_aLoadSteps[0];
                    SetLoadBarProgress(nLoadStep, TRUE);
                }
            }
        }
    }

}

void CClientExoAppInternal::SetEventDescriptions()  // Xbox 0x0001BA90
{
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_Y, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_Y, INPUT_CONTEXT_PC);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_Y, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_Y_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_Y_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_X, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_X, INPUT_CONTEXT_PC);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_X, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_X_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_X_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_SLIDER0, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER0, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER0, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_SLIDER0, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_JOYSTICK_SLIDER1, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER1, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_JOYSTICK_SLIDER1, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->ScaleEvent(INPUT_EVENT_JOYSTICK_SLIDER1, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_RIGHT_TRIGGER, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON7, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_RIGHT_TRIGGER, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_A_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_A_BUTTON, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_B_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_B_BUTTON, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_X_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON2, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_X_BUTTON, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_Y_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON3, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_Y_BUTTON, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_LEFT_TRIGGER, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON6, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_LEFT_TRIGGER, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_DPAD_UP, CExoInput::EVENT_TYPE_POLLED, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON12, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_DPAD_UP, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_DPAD_DOWN, CExoInput::EVENT_TYPE_POLLED, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON13, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_DPAD_DOWN, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_DPAD_RIGHT, CExoInput::EVENT_TYPE_POLLED, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON11, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_DPAD_RIGHT, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_DPAD_LEFT, CExoInput::EVENT_TYPE_POLLED, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON10, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_DPAD_LEFT, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_JOYSTICK_SLIDER1, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_JOYSTICK_SLIDER1, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->ScaleEvent(INPUT_EVENT_MINIGAME_JOYSTICK_SLIDER1, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_JOYSTICK_SLIDER0, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_JOYSTICK_SLIDER0, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->ScaleEvent(INPUT_EVENT_MINIGAME_JOYSTICK_SLIDER0, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_JOYSTICK_X, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_JOYSTICK_X, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->ScaleEvent(INPUT_EVENT_MINIGAME_JOYSTICK_X, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_JOYSTICK_Y, CExoInput::EVENT_TYPE_RELATIVE, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_JOYSTICK_Y, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->ScaleEvent(INPUT_EVENT_MINIGAME_JOYSTICK_Y, 1.0f, 1.0f);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_EXIT, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON8, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_EXIT, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_EXIT, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_PAUSE, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON5, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_PAUSE, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_PAUSE, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_WHITE_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON5, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_WHITE_BUTTON, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MINIGAME_START_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON8, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MINIGAME_START_BUTTON, INPUT_CONTEXT_MINIGAME);
    g_pExoInput->CreateNewEvent(GUIEVENT_START_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON8, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_START_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_START_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOVIE_BACK_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON9, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOVIE_BACK_BUTTON, INPUT_CONTEXT_MOVIE);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOVIE_B_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOVIE_B_BUTTON, INPUT_CONTEXT_MOVIE);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOVIE_A_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOVIE_A_BUTTON, INPUT_CONTEXT_MOVIE);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_MOVIE_START_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON8, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_MOVIE_START_BUTTON, INPUT_CONTEXT_MOVIE);
    g_pExoInput->CreateNewEvent(GUIEVENT_DPAD_LEFT, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON10, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_LEFT, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_LEFT, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_LEFT, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_LEFT, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->SetEventRepeatable(GUIEVENT_DPAD_LEFT, 500, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_DPAD_RIGHT, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON11, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_RIGHT, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_RIGHT, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_RIGHT, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_RIGHT, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->SetEventRepeatable(GUIEVENT_DPAD_RIGHT, 500, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_DPAD_UP, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON12, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_UP, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_UP, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_UP, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_UP, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->SetEventRepeatable(GUIEVENT_DPAD_UP, 500, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_DPAD_DOWN, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON13, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_DOWN, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_DOWN, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_DOWN, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_DPAD_DOWN, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->SetEventRepeatable(GUIEVENT_DPAD_DOWN, 500, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_LEFT_STICK_Y, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_YAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_LEFT_STICK_Y, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_LEFT_STICK_Y, INPUT_CONTEXT_DIALOG);
    g_pExoInput->SetEventRepeatable(GUIEVENT_LEFT_STICK_Y, 500, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_LEFT_STICK_X, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_XAXIS, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_LEFT_STICK_X, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_LEFT_STICK_X, INPUT_CONTEXT_DIALOG);
    g_pExoInput->SetEventRepeatable(GUIEVENT_LEFT_STICK_X, 500, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_RIGHT_STICK_Y, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_RIGHT_STICK_Y, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_RIGHT_STICK_Y, INPUT_CONTEXT_DIALOG);
    g_pExoInput->SetEventRepeatable(GUIEVENT_RIGHT_STICK_Y, 250, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_RIGHT_STICK_X, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_SLIDER1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_RIGHT_STICK_X, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_RIGHT_STICK_X, INPUT_CONTEXT_DIALOG);
    g_pExoInput->SetEventRepeatable(GUIEVENT_RIGHT_STICK_X, 500, 20);
    g_pExoInput->CreateNewEvent(GUIEVENT_A_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON0, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_A_BUTTON, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_A_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_A_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_A_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(GUIEVENT_B_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON1, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_B_BUTTON, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_B_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_B_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_B_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(GUIEVENT_X_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON2, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_X_BUTTON, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_X_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_X_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_X_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(GUIEVENT_Y_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON3, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_Y_BUTTON, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(GUIEVENT_Y_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_Y_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->AddEvent(GUIEVENT_Y_BUTTON, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(GUIEVENT_BLACK_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON4, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_BLACK_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_BLACK_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->CreateNewEvent(GUIEVENT_WHITE_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON5, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_WHITE_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_WHITE_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->CreateNewEvent(GUIEVENT_BACK_BUTTON, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON9, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_BACK_BUTTON, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_BACK_BUTTON, INPUT_CONTEXT_DIALOG);
    g_pExoInput->CreateNewEvent(GUIEVENT_LEFT_TRIGGER, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON6, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_LEFT_TRIGGER, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_LEFT_TRIGGER, INPUT_CONTEXT_DIALOG);
    g_pExoInput->SetEventRepeatable(GUIEVENT_LEFT_TRIGGER, 500, 40);
    g_pExoInput->CreateNewEvent(GUIEVENT_RIGHT_TRIGGER, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON7, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(GUIEVENT_RIGHT_TRIGGER, INPUT_CONTEXT_PC_GUI);
    g_pExoInput->AddEvent(GUIEVENT_RIGHT_TRIGGER, INPUT_CONTEXT_DIALOG);
    g_pExoInput->SetEventRepeatable(GUIEVENT_RIGHT_TRIGGER, 500, 40);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_RESTORE_CAMERA, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON14, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_FREE_LOOK, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON15, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_FREE_LOOK, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_FREE_LOOK, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_NEXT_CHARACTER, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON4, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_NEXT_CHARACTER, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_NEXT_CHARACTER, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_SOLO_MODE, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON9, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_SOLO_MODE, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_SOLO_MODE, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_PREVIOUS_TARGET, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON6, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_PREVIOUS_TARGET, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_PREVIOUS_TARGET, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->SetEventRepeatable(INPUT_EVENT_PREVIOUS_TARGET, 500, 60);
    g_pExoInput->CreateNewEvent(INPUT_EVENT_NEXT_TARGET, CExoInput::EVENT_TYPE_BUTTON, CExoInput::INPUTDEVICE_JOYSTICKSTART, CExoInput::JOYSTICK_BUTTON7, CExoInput::INPUT_CONTROL_NONE);
    g_pExoInput->AddEvent(INPUT_EVENT_NEXT_TARGET, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_NEXT_TARGET, INPUT_CONTEXT_FREE_LOOK);
    g_pExoInput->SetEventRepeatable(INPUT_EVENT_NEXT_TARGET, 500, 60);
}

int CClientExoAppInternal::SetTexturePack(unsigned char nTexturePack, BOOL bApplyNow)  // Xbox 0x0001CCA0
{
    switch (nTexturePack)
    {
    case 0:
    case 1:
        AurTextureSetDynamicMemoryRatio(0.625f);
        AurTextureSetMem(0xe00000);
        break;
    case 2:
        AurTextureSetDynamicMemoryRatio(0.75f);
        AurTextureSetMem(0x1e00000);
        break;
    case 3:
        AurTextureSetDynamicMemoryRatio(0.625f);
        AurTextureSetMem(0x6000000);
        break;
    default:
        return 0;
    }
    m_nTexturePack = nTexturePack;
    return 1;
}

BOOL CClientExoAppInternal::AddPatchFiles(BOOL bRemoveFirst)  // Xbox 0x0001CED0
{
    CExoIni cIni;
    CExoString sValue;
    CExoString sKey;
    CExoString sFile;
    BOOL bResult = TRUE;
    int nIndex;

    sKey.Format("%s%03i", "PatchFile", 0);
    nIndex = 1;
    while (cIni.ReadIniEntry(sValue, "d:\\nwnpatch.ini", "Patch", sKey))
    {
        sFile = "PATCH:";
        sFile = sFile + sValue;
        if (bRemoveFirst)
            bResult &= g_pExoResMan->RemoveEncapsulatedResourceFile(sFile);
        bResult &= g_pExoResMan->AddEncapsulatedResourceFile(sFile, 2);
        sKey.Format("%s%03i", "PatchFile", nIndex);
        nIndex++;
    }
    return bResult;
}

void CClientExoAppInternal::InitializeClientOptions()  // Xbox 0x0001D0D0
{
    CExoIni cIni;
    CExoString sValue;

    if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Level") == TRUE)
    {
        if (sValue.AsINT() != 0)
        {
          if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Access") == TRUE)
          {
            switch (sValue.AsINT())
            {
            case 0:
                m_pClientOptions->SetGoreLevel(0);
                break;
            case 1:
                m_pClientOptions->SetGoreLevel(1);
                break;
            case 2:
                m_pClientOptions->SetGoreLevel(2);
                break;
            default:
                m_pClientOptions->SetGoreLevel(0);
                sValue.Format("%d", 0);
                cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Access");
                break;
            }
          }
          else
          {
            m_pClientOptions->SetGoreLevel(0);
          }
        }
        else
        {
            m_pClientOptions->SetGoreLevel(0);
        }
    }
    else
    {
        if (g_pTlkTable != NULL)
        {
            if (g_pTlkTable->GetLanguageVersion() == 0)
            {
                sValue.Format("%d", 1);
                cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Level");
                sValue.Format("%d", 1);
                cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Access");
                m_pClientOptions->SetGoreLevel(1);
            }
            else
            {
                sValue.Format("%d", 0);
                cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Level");
                sValue.Format("%d", 0);
                cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Access");
                m_pClientOptions->SetGoreLevel(0);
            }
        }
        else
        {
            sValue.Format("%d", 0);
            cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Level");
            sValue.Format("%d", 0);
            cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Memory Access");
            m_pClientOptions->SetGoreLevel(0);
        }
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "Zoom Speed"))
    {
        float fValue = sValue.AsFLOAT();
        if (fValue >= 1.0f && fValue <= 10.0f)
        {
            m_pClientOptions->SetZoomSpeed(fValue);
        }
        else
        {
            m_pClientOptions->SetZoomSpeed(3.0f);
        }
    }
    else
    {
        sValue.Format("%f", 3.0);
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "Zoom Speed");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "CameraTurnSpeed"))
    {
        float fValue = sValue.AsFLOAT();
        if (fValue >= 1.0f && fValue <= 10.0f)
        {
            m_pClientOptions->SetCameraTurnSpeed(fValue);
        }
        else
        {
            m_pClientOptions->SetCameraTurnSpeed(1.0f);
        }
    }
    else
    {
        sValue.Format("%f", 1.0);
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "CameraTurnSpeed");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "TooltipDelay uSec"))
    {
        if (sValue.AsINT() <= 0)
        {
            sValue.Format("1");
            cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "TooltipDelay uSec");
        }
    }
    else
    {
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "TooltipDelay uSec");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Hide SecondStoryTiles"))
    {
        int nValue = sValue.AsINT();
        if (nValue >= 0 && nValue <= 2)
        {
            m_pClientOptions->SetHideFadeGeometryMode(nValue);
        }
        else
        {
            m_pClientOptions->SetHideFadeGeometryMode(0);
            sValue.Format("%d", 0);
            cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Hide SecondStoryTiles");
        }
    }
    else
    {
        m_pClientOptions->SetHideFadeGeometryMode(0);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Game Options", "Hide SecondStoryTiles");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "AntiAliasing Mode"))
    {
        int nValue = sValue.AsINT();
        if (nValue >= 0 && nValue <= 4)
        {
            m_pClientOptions->SetAntiAlias(nValue);
        }
        else
        {
            m_pClientOptions->SetAntiAlias(0);
            sValue.Format("%d", 0);
            cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "AntiAliasing Mode");
        }
    }
    else
    {
        m_pClientOptions->SetAntiAlias(0);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "AntiAliasing Mode");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "Enable VSync"))
    {
        m_pClientOptions->SetVSyncEnabled(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetVSyncEnabled(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "Enable VSync");
    }

    if (m_pClientOptions->GetShinyWaterAvailable())
    {
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "ShinyWater"))
        {
            m_pClientOptions->SetEnableShinyWater(sValue.AsINT() != 0);
        }
        else
        {
            m_pClientOptions->SetEnableShinyWater(FALSE);
            sValue.Format("%d", 0);
            cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "ShinyWater");
        }
    }
    else
    {
        m_pClientOptions->SetEnableShinyWater(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "ShinyWater");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "NumShadowCastingLights"))
    {
        int nValue = sValue.AsINT();
        if (nValue >= 1 && nValue <= 3)
        {
            m_pClientOptions->SetNumShadowLights(nValue);
        }
        else
        {
            m_pClientOptions->SetNumShadowLights(3);
            sValue.Format("%d", 3);
            cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "NumShadowCastingLights");
        }
    }
    else
    {
        m_pClientOptions->SetNumShadowLights(3);
        sValue.Format("%d", 3);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "NumShadowCastingLights");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "EnableVisualEffectsHigh"))
    {
        m_pClientOptions->SetVisualEffectsHigh((sValue.AsINT() != 0));
    }
    else
    {
        m_pClientOptions->SetVisualEffectsHigh(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "EnableVisualEffectsHigh");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "Enable Truform"))
    {
        m_pClientOptions->SetTruform(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetTruform(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "Enable Truform");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "Enable AnisotropicFiltering"))
    {
        m_pClientOptions->SetAnisotropicFiltering(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetAnisotropicFiltering(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "Enable AnisotropicFiltering");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "CreatureWindSetting"))
    {
        int nWind = sValue.AsINT();
        switch (nWind)
        {
        case 0:
            break;
        case CClientOptions::WIND_PLAYER:
            break;
        case CClientOptions::WIND_ALL:
            break;
        default:
            nWind = CClientOptions::WIND_PLAYER;
            sValue.Format("%d", CClientOptions::WIND_PLAYER);
            cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "CreatureWindSetting");
            break;
        }
        m_pClientOptions->SetCreatureWindMode(nWind);
    }
    else
    {
        m_pClientOptions->SetCreatureWindMode(CClientOptions::WIND_PLAYER);
        sValue.Format("%d", CClientOptions::WIND_PLAYER);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "CreatureWindSetting");
    }

    if (!cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Profile", "ShowMessageOfTheDay"))
    {
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Profile", "ShowMessageOfTheDay");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "Enable ScreenEdgeCameraTurn"))
    {
        m_pClientOptions->SetScreenEdgeCameraTurn((sValue.AsINT() != 0));
    }
    else
    {
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "Enable ScreenEdgeCameraTurn");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "EnableGrass"))
    {
        m_pClientOptions->SetEnableGrass(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetEnableGrass(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "EnableGrass");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "EnableFastGrass"))
    {
        m_pClientOptions->SetEnableFastGrass(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetEnableFastGrass(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "EnableFastGrass");
    }
}

#include "aurconsole.h"
#include "LaunchData.h"
#define KOTOR_XBOX_TITLE_ID 0x4c410014
#define CONTENT_SIGNATURE_SIZE 20
#define XBOX_SCAN_CONTENT_DIRECTORIES 1
#define STRREF_CHECKING_CONTENT 47939
#ifdef _DEBUG
ConsoleFunc ConVg_bAcceptCorruptDownloads("g_bAcceptCorruptDownloads", &g_bAcceptCorruptDownloads);
#endif
void CClientExoAppInternal::MountDownloadedContent(BOOL bRemove, BOOL bShowProgress)  // Xbox 0x00026A40
{
    HRESULT hr = S_OK;
    CExoString sValue;
    CExoIni cIni;
    int nProgress = 0;
    HANDLE hFind;
    char szPath[128];
    char szName[128];
    WIN32_FIND_DATA cFindData;
    XCONTENT_FIND_DATA cContentData;
    BYTE aSignature[2000];

    BOOL bLocal = cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Game Options", "UseLocalContent");
    if (bLocal && sValue.AsINT())
    {
        hFind = FindFirstFile("d:\\live*", &cFindData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                CExoString sAlias("DOWNLOADS:");
                g_pExoBase->m_pcExoAliasList->ChangePath("DOWNLOADS", "d:\\");
                CExoString sDirectory = sAlias + cFindData.cFileName;
                sprintf(szPath, "D:\\%s", cFindData.cFileName);
                if (bRemove == TRUE)
                {
                    g_pExoResMan->RemoveResourceDirectory(sDirectory);
                }
                else
                {
                    g_pExoResMan->AddResourceDirectory(sDirectory);
                    CExoArrayList<CExoString> lstDirectories;
                    g_pExoBase->GetDirectoryList(&lstDirectories, sDirectory, 0xffff, TRUE, 0);
                    for (int nDirectory = 0; nDirectory < lstDirectories.num; nDirectory++)
                    {
                        if (!lstDirectories[nDirectory].CompareNoCase("modules"))
                        {
                            g_pExoResMan->AddResourceDirectory(sDirectory + "\\" +
                                                               lstDirectories[nDirectory]);
                        }
                    }
                    CExoString sLive = CExoString("Live") + sDirectory.Right(1);
                    g_pExoBase->m_pcExoAliasList->Add(sLive, szPath);
                    int nPackage = atoi(sDirectory.Right(1).CStr());
                    m_aLiveContentNames[nPackage].m_bCorrupt = FALSE;
                    m_aLiveContentNames[nPackage].m_bExists = TRUE;
                    m_aLiveContentNames[nPackage].m_sName = sLive;
                }
            } while (FindNextFile(hFind, &cFindData));
            FindClose(hFind);
        }
    }
    else
    {
        hFind = XFindFirstContent("T:\\", 0xFFFFFFFF, &cContentData);
        if (hFind == INVALID_HANDLE_VALUE)
        {
            hr = HRESULT_FROM_WIN32(GetLastError());
        }
        else
        {
            if (bShowProgress)
            {
                SetLoadBarProgress(0, FALSE);
                SetLoadScreenByModuleName("default");
                if (m_pGuiLoadScreen != NULL)
                {
                    m_pGuiLoadScreen->SetHint(STRREF_CHECKING_CONTENT);
                }
                ShowLoadScreen(TRUE, FALSE, FALSE);
            }
            do
            {
                int nPackage = (int)(cContentData.qwOfferingId & 0xf);
                if (bShowProgress)
                {
                    nProgress = 0;
                    SetLoadBarProgress(0, FALSE);
                    UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
                }
                BOOL bCorrupt = TRUE;
                int nVerified = 0;
                int nFailed = 0;
                if (!XGetContentInstallLocationFromIDs(KOTOR_XBOX_TITLE_ID, cContentData.qwOfferingId, szPath))
                {
                    hr = HRESULT_FROM_WIN32(GetLastError());
                }
                if (SUCCEEDED(hr))
                {
                    HANDLE hSignatures = XLoadContentSignatures(szPath);
                    if (hSignatures == NULL)
                    {
                        hr = HRESULT_FROM_WIN32(GetLastError());
                    }
                    else
                    {
                        CExoString sAlias("DOWNLOADS:");
                        CExoString sRoot("T:\\");
                        if (_strnicmp(szPath, sRoot.CStr(), sRoot.GetLength()) == 0)
                        {
                            CExoString sDirectory = sAlias + (szPath + 3);
                            if (bRemove == TRUE)
                            {
                                g_pExoResMan->RemoveResourceDirectory(sDirectory);
                            }
                            else
                            {
                                g_pExoResMan->AddResourceDirectory(sDirectory);
                                CExoArrayList<CExoString> lstFiles;
                                g_pExoBase->GetDirectoryList(&lstFiles, sDirectory, 0xffff, FALSE, 0);
                                CExoArrayList<CExoString> lstDirectories;
                                g_pExoBase->GetDirectoryList(&lstDirectories, sDirectory, 0xffff, TRUE, 0);
                                int nDirectory;
                                if (XBOX_SCAN_CONTENT_DIRECTORIES)
                                {
                                    for (nDirectory = 0; nDirectory < lstDirectories.num; nDirectory++)
                                    {
                                        if (XBOX_SCAN_CONTENT_DIRECTORIES)
                                        {
                                            CExoArrayList<CExoString> lstSubFiles;
                                            if (bShowProgress)
                                            {
                                                nProgress += 30 / lstDirectories.num;
                                                SetLoadBarProgress(nProgress, FALSE);
                                                UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
                                            }
                                            if (g_pExoBase->GetDirectoryList(
                                                    &lstSubFiles,
                                                    sDirectory + "\\" + lstDirectories[nDirectory], 0xffff,
                                                    FALSE, 0))
                                            {
                                                for (int nSubFile = 0; nSubFile < lstSubFiles.num; nSubFile++)
                                                {
                                                    lstFiles.Add(lstDirectories[nDirectory] + "\\" +
                                                                 lstSubFiles[nSubFile]);
                                                }
                                            }
                                        }
                                    }
                                }
                                if (g_nBootFlags & (1 << nPackage))
                                {
                                    nFailed = 1;
                                }
                                if (bShowProgress)
                                {
                                    for (int nFile = 0; nFile < lstFiles.num; nFile++)
                                    {
                                        if (!lstFiles[nFile].CompareNoCase("contentmeta.xbx"))
                                        {
                                            nProgress += 70 / lstFiles.num;
                                            SetLoadBarProgress(nProgress, FALSE);
                                            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
                                            CExoFile cFile(sDirectory + "\\" + lstFiles[nFile], 0xffff,
                                                           "rb");
                                            int nSize = cFile.GetSize();
                                            LPBYTE pFileSignature = NULL;
                                            DWORD nFileSignatureSize = CONTENT_SIGNATURE_SIZE;
                                            if (nSize < 0 ||
                                                !XLocateSignatureByName(hSignatures,
                                                                        lstFiles[nFile].CStr(), 0, 0,
                                                                        &pFileSignature, &nFileSignatureSize))
                                            {
                                                GetLastError();
                                                nFailed++;
                                                break;
                                            }
                                            LPBYTE pData = new BYTE[nSize];
                                            cFile.Read(pData, nSize, 1);
                                            DWORD nSignatureSize = CONTENT_SIGNATURE_SIZE;
                                            BOOL bCalculated =
                                                XCalculateContentSignature(pData, nSize, aSignature, &nSignatureSize);
                                            if (!bCalculated || nSignatureSize != CONTENT_SIGNATURE_SIZE)
                                            {
                                                GetLastError();
                                            }
                                            delete[] pData;
                                            if (!bCalculated || nSignatureSize != nFileSignatureSize ||
                                                memcmp(aSignature, pFileSignature, nSignatureSize) != 0)
                                            {
                                                nFailed++;
                                                break;
                                            }
                                            nVerified++;
                                        }
                                    }
                                    if (!nFailed)
                                    {

                                        LPBYTE pExtraSignature = NULL;
                                        DWORD nExtraSignatureSize = CONTENT_SIGNATURE_SIZE;
                                        if (XLocateSignatureByIndex(hSignatures, nVerified, &pExtraSignature,
                                                                    &nExtraSignatureSize))
                                        {
                                            nFailed = 1;
                                        }
                                    }
                                }
                                if (nFailed && !g_bAcceptCorruptDownloads)
                                {
                                    g_pExoResMan->RemoveResourceDirectory(sDirectory);
                                }
                                else
                                {
                                    bCorrupt = FALSE;
                                    for (nDirectory = 0; nDirectory < lstDirectories.num; nDirectory++)
                                    {
                                        if (!lstDirectories[nDirectory].CompareNoCase("modules"))
                                        {
                                            g_pExoResMan->AddResourceDirectory(
                                                sDirectory + "\\" + lstDirectories[nDirectory]);
                                        }
                                    }
                                    CExoString sLive = CExoString("Live") + sDirectory.Right(1);
                                    g_pExoBase->m_pcExoAliasList->Add(sLive, szPath);
                                }
                            }
                        }
                        XCloseContentSignatures(hSignatures);
                    }
                }
                if (bRemove != TRUE)
                {
                    int nLength = wcslen(cContentData.szDisplayName);
                    unsigned int nOut = 0;
                    for (int nChar = 0; nChar < nLength && nOut < sizeof(szName) - 1; nChar++)
                    {
                        int nBytes = wctomb(&szName[nOut], cContentData.szDisplayName[nChar]);
                        if (nBytes >= 0)
                        {
                            nOut += nBytes;
                        }
                        else
                        {
                            szName[nOut++] = 1;
                        }
                    }
                    szName[nOut] = 0;
                    m_aLiveContentNames[nPackage].m_bCorrupt = bCorrupt;
                    m_aLiveContentNames[nPackage].m_bExists = TRUE;
                    m_aLiveContentNames[nPackage].m_sName.Format("%s", szName);
                }
                g_nBootFlags |= (unsigned char)bCorrupt << nPackage;
                if (bShowProgress)
                {
                    SetLoadBarProgress(100, FALSE);
                    UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
                }
            } while (XFindNextContent(hFind, &cContentData));
            CloseHandle(hFind);
            if (bShowProgress)
            {
                HideLoadScreen(TRUE, TRUE);
            }
        }
    }
}

#define XBOX_DEFAULT_SOUND_VOICES 64
void CClientExoAppInternal::InitializeSoundOptions()  // Xbox 0x0001E990
{
    CExoIni cIni;
    CExoString sProvider;
    CExoString sVolume;
    CExoString s3DVoices;
    CExoString s2DVoices;
    CExoString sSpeakerType;
    CExoString sEnvironmentEffects;
    CExoString sEnvironmentEffectsLevel;
    CExoString s2D3DBias;
    unsigned char n2DVoices = XBOX_DEFAULT_SOUND_VOICES;
    unsigned char n3DVoices = XBOX_DEFAULT_SOUND_VOICES;

    if (cIni.ReadIniEntry(s2DVoices, "d:\\swkotor2.ini", "Sound Options", "Number 2D Voices"))
        n2DVoices = s2DVoices.AsINT();
    if (cIni.ReadIniEntry(s3DVoices, "d:\\swkotor2.ini", "Sound Options", "Number 3D Voices"))
        n3DVoices = s3DVoices.AsINT();

    BOOL bProvider = cIni.ReadIniEntry(sProvider, "d:\\swkotor2.ini", "Sound Options", "3D Provider");
    if (bProvider)
        g_pExoSound = new CExoSound(n2DVoices, n3DVoices, sProvider);
    else
        g_pExoSound = new CExoSound(n2DVoices, n3DVoices, "DirectSound3D Hardware Support");

    if (cIni.ReadIniEntry(sVolume, "d:\\swkotor2.ini", "Sound Options", "Voice Volume"))
        g_pExoSound->SetDialogVolume(sVolume.AsFLOAT());
    if (cIni.ReadIniEntry(sVolume, "d:\\swkotor2.ini", "Sound Options", "Music Volume"))
        g_pExoSound->SetMusicVolume(sVolume.AsFLOAT(), FALSE);
    if (cIni.ReadIniEntry(sVolume, "d:\\swkotor2.ini", "Sound Options", "SoundFX Volume"))
        g_pExoSound->SetSoundEffectVolume(sVolume.AsFLOAT());
    if (cIni.ReadIniEntry(sSpeakerType, "d:\\swkotor2.ini", "Sound Options", "Speaker Type"))
        g_pExoSound->SetSpeakerType(sSpeakerType.AsINT());
    if (cIni.ReadIniEntry(sEnvironmentEffects, "d:\\swkotor2.ini", "Sound Options",
                          "Environment Effects"))
        g_pExoSound->EnableEnvironmentEffects(sEnvironmentEffects.AsINT());
    if (cIni.ReadIniEntry(sEnvironmentEffectsLevel, "d:\\swkotor2.ini", "Sound Options",
                          "Environment Effects Level"))
        g_pExoSound->SetEnvironmentEffectLevel(sEnvironmentEffectsLevel.AsFLOAT());
    if (cIni.ReadIniEntry(s2D3DBias, "d:\\swkotor2.ini", "Sound Options", "2D3D Bias"))
        g_pExoSound->Set2D3DBias(s2D3DBias.AsFLOAT());
}

#include "LaunchData.h"
void ExoXboxLaunch(KOTOR_LAUNCH_DATA* pParams, const char* pszModuleName);

#define XBOX_DEATH_SEQUENCE_SPEED_RANGE 0.8f
void CClientExoAppInternal::UpdateDeathSequence()  // Xbox 0x0001F680
{
    unsigned long nTime = (unsigned long)(
        g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    unsigned long nElapsed = nTime - m_nDeathSequenceLastTime;
    m_nDeathSequenceLastTime = nTime;

    if (m_nGameOver)
    {
        m_fDeathSequenceElapsed += nElapsed * 0.001f;
        if (m_bGameOverPending)
        {
            m_bGameOverPending = FALSE;
            m_fDeathSequenceScale =
                (float)(-log(m_fDeathSequenceElapsed /
                             CLIENT_DEATH_SEQUENCE_DURATION) /
                        XBOX_DEATH_SEQUENCE_SPEED_RANGE);
        }
    }
}
#endif
#ifdef _XBOX

enum
{
    STRREF_XBOX_MAIN_MENU_MESSAGE = 0xBAF4,
    STRREF_XBOX_CORRUPT_CONTENT = 0xBB02
};

void CClientExoAppInternal::AddCorruptContentMessage()  // Xbox 0x00021490
{
    EXOXBOXASSERT(m_pMainMenu != NULL);
    CSWGuiMainMenu::CErrorMessageData cMessage;
    cMessage.m_sMessage = g_pTlkTable->GetSimpleString(STRREF_XBOX_MAIN_MENU_MESSAGE);
    m_pMainMenu->DisplayErrorMessage(cMessage);
}

void CClientExoAppInternal::DisplayMainMenu(BOOL bScanContent)  // Xbox 0x000288E0
{
    if (m_pMainMenu != NULL && m_pSWGuiManager->PanelExists(m_pMainMenu))
    {
        EXOXBOXASSERT(m_pMainMenu->m_nExitState != CSWGuiPanel::EXITSTATE_DELETE);
        return;
    }

    if (m_pStartupPanel != NULL)
    {
        if (m_pSWGuiManager->PanelExists(m_pStartupPanel))
        {
            CSWGuiPanel* pPanel = m_pStartupPanel;
            pPanel->m_bDeferredRemoval = 0;
            pPanel->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
        }
        else
        {
            delete m_pStartupPanel;
        }
        m_pStartupPanel = NULL;
    }

    if (m_pMainMenu != NULL)
    {
        m_pMainMenu->SetToBeRemoved(FALSE);
        CSWGuiPanel* pPanel = m_pMainMenu;
        pPanel->m_bDeferredRemoval = 0;
        pPanel->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
        m_pMainMenu = NULL;
    }

    m_pMainMenu = new CSWGuiMainMenu(m_pSWGuiManager);
    SetInputClass(INPUT_CLASS_GUI);
    m_pSWGuiManager->AddPanel(m_pMainMenu,
                             SWGUI_PANEL_FLAG_MODAL, TRUE);
    if (bScanContent)
    {
        MountDownloadedContent(FALSE, bScanContent);
        unsigned char nCorrupt = 0;
        CExoString sCorruptContent;
        for (int nPackage = 1; nPackage < CTlkTable::NUM_CONTENT_PKGS; nPackage++)
        {
            if (g_pAppManager->GetClientExoApp()->GetLiveContentExists(nPackage) &&
                g_pAppManager->GetClientExoApp()->GetLiveContentCorrupt(nPackage))
            {
                if (nCorrupt)
                {
                    sCorruptContent = sCorruptContent + ", ";
                }
                sCorruptContent = sCorruptContent + g_pAppManager->GetClientExoApp()->GetLiveContentName(nPackage);
                nCorrupt++;
            }
        }
        if (nCorrupt > 0)
        {
            CSWGuiMainMenu::CErrorMessageData cMessage;
            g_pTlkTable->SetCustomToken(0, sCorruptContent);
            cMessage.m_sMessage = g_pTlkTable->GetSimpleString(STRREF_XBOX_CORRUPT_CONTENT);
            g_pTlkTable->ParseStr(cMessage.m_sMessage);
            m_pMainMenu->DisplayErrorMessage(cMessage);
        }
    }
    StartMenuMusic(TRUE, MENU_MUSIC_VOLUME, MENU_MUSIC_PRIORITY_GROUP);
    if (m_bMainMenuTransition == TRUE)
    {
        AddCorruptContentMessage();
        m_bMainMenuTransition = FALSE;
    }
    m_pGuiInGame->SetGlobalUnpauseableState(FALSE);
}
#endif
#ifdef _XBOX

void CClientExoAppInternal::TurnOffKeyboardModal()  // Xbox 0x0001F050
{
    for (unsigned int i = 0; i < 7; i++)
    {
        if (m_anKeyboardModal[i] != 0)
        {
            for (unsigned int j = 0; j < 7; j++)
                m_anKeyboardModal[j] = 0;
            m_bDriveAborted = TRUE;
            m_nDriveInputTimeLow = 0;
            m_nDriveInputTimeHigh = 0;
            m_pSWCMessage->SendPlayerToServerInput_AbortDriveControl();
            break;
        }
    }

    if (m_pModule != NULL && m_pModule->m_pArea != NULL)
    {
        m_pModule->m_pArea->HiliteAreaObjects(FALSE);
    }
}
#endif
#ifdef _XBOX

extern BOOL g_bMissingFileDeferred;
extern CExoString g_sMissingFileDeferred;

inline CSWGuiTutorialBox* GetTutorialBox(CGuiInGame* pGui)
{
    return pGui->m_pTutorialBox;
}

#define XBOX_END_GAME_INPUT_LOCK_MS 500
BOOL CClientExoAppInternal::MainLoop()  // Xbox 0x0002F550
{
    if (m_bMissingFilePending == TRUE || g_bMissingFileDeferred)
    {
        g_pExoResMan->ReportMissingFile(g_sMissingFileDeferred.CStr(), 0xffff, TRUE);
    }
    BOOL bAreaReady = FALSE;
    static int a;

    if (m_pGuiInGame != NULL)
        m_pGuiInGame->HideAreaTransition();

    if (GetAreaNotReadyToDisplay() != 0 && m_pModule != NULL && GetPlayerCreature() != NULL)
    {
        if (!m_pModule->GetMiniGame() && m_oidFutureLeader != OBJECT_INVALID)
            CrownFutureLeader();
        else
        {
            if (m_pModule->GetMiniGame())
                SetInputClass(INPUT_CLASS_MINIGAME, TRUE);
            else
            {
                SetInputClass(INPUT_CLASS_GAME, TRUE);
                if (m_pPlayerControl != NULL)
                    m_pPlayerControl->SetEnabled(TRUE);
                if (m_pGuiInGame != NULL)
                    m_pGuiInGame->SetSWGuiStatus(CGuiInGame::GUISTATUS_SHOW_MAIN_INTERFACE, TRUE);
                m_pGuiInGame->InitializeMap();
            }
            EnableInput();
            m_pModule->GetModuleTitle();
            WaitForMovie();
            HideLoadScreen(TRUE, TRUE);
            m_pCombatTimer->PauseWorldTimer();
            m_pPauseTimer->PauseWorldTimer();
            m_pAnimationTimer->PauseWorldTimer();
            m_pCombatTimer->ResetTimer(GetWorldTimer());
            m_pPauseTimer->ResetTimer(GetWorldTimer());
            m_pAnimationTimer->ResetTimer(GetWorldTimer());
            m_pWorldTimer->SetSnapshotTime();
            m_pCombatTimer->SetSnapshotTime();
            m_pPauseTimer->SetSnapshotTime();
            m_pAnimationTimer->SetSnapshotTime();
            CWorldTimer* pTimer = m_pPauseTimer;
            pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
            pTimer = m_pAnimationTimer;
            pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
            pTimer = m_pCombatTimer;
            pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
            pTimer = m_pWorldTimer;
            pTimer->m_nPreviousSnapshotTime = pTimer->GetSnapshotTime();
            m_pWorldTimer->UnpauseWorldTimer();
            m_pCombatTimer->UnpauseWorldTimer();
            m_pPauseTimer->UnpauseWorldTimer();
            m_pAnimationTimer->UnpauseWorldTimer();
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->SetSnapshotTime();
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->UnpauseWorldTimer();
            if (!g_pAppManager->GetServerExoApp()->GetAutoSavePending())
            {
                m_pModule->m_pArea->StartSounds();
                if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState ||
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bHoldWorldFadeInForDialog)
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bHoldWorldFadeInForDialog = TRUE;
                else
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->StartGlobalFade(
                        TRUE, 0.5f, 1.0f, Vector(0.0f, 0.0f, 0.0f));
                SetCanSendDialog(TRUE);
                g_pExoInput->EndAttemptedBind();
                m_pGuiInGame->SetGlobalUnpauseableState(FALSE);
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
            }
            bAreaReady = TRUE;
            DumpLogCounters(NULL);
        }
    }

    if (GetActivePauseState() == 0)
        m_pWorldTimer->SetSnapshotTime();
    if (GetActivePauseState() != PAUSE_STATE_COMBAT)
        m_pCombatTimer->SetSnapshotTime();
    m_pPauseTimer->SetSnapshotTime();
    CSWReentrantServerStats* pStats = g_pAppManager->m_pReentrantServerStats;
    if (pStats->m_bOperationActive == TRUE)
    {
        if (!g_pAppManager->GetClientExoApp()->GetCaptureEventPlayBack())
        {
            m_pNetLayer->ProcessReceivedFrames();
            m_pNetLayer->UpdateStatusLoop(CNetLayer::APPLICATION_CLIENT);
        }
        StallServerCode();
        pStats = g_pAppManager->m_pReentrantServerStats;
        if (pStats->m_bOperationActive &&
            (pStats->m_nOperation == CSWReentrantServerStats::OPERATION_LOAD_MODULE ||
             pStats->m_nOperation == CSWReentrantServerStats::OPERATION_LOAD_GAME))
        {
            m_nAreaNotReadyToDisplay = 1;
            if (g_pAppManager->m_pReentrantServerStats->m_nError == 4)
            {
                DeltaT = (int)m_pWorldTimer->GetSnapshotTimeDifference() / 1000000.0f;
                ProcessInput(DeltaT);
            }
            return m_bExitGame && m_bExitGamePending;
        }
    }
    DeltaT = (int)m_pWorldTimer->GetSnapshotTimeDifference() / 1000000.0f;
    g_pExoResMan->Update(0);
    if (m_pSWParty != NULL && m_pModule != NULL && m_pModule->m_pArea != NULL)
        m_pSWParty->Update(DeltaT);
    AurMakeCurrent();
    ProcessInput(DeltaT);
    UpdateDeathSequence();
    BOOL bEndGameReady = TRUE;
    if (m_bEndGamePending && m_fEndGamePendingDelay <= 0.0f)
    {
        if (!m_bEndGameInputLocked)
        {
            m_bEndGameInputLocked = TRUE;
            bEndGameReady = FALSE;
            g_pExoInput->SetActive(FALSE);
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_MUTE);
            m_nEndGameInputLockTime = (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
        }
        else
        {
            bEndGameReady = (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000) -
                            m_nEndGameInputLockTime > XBOX_END_GAME_INPUT_LOCK_MS;
            g_pExoInput->UpdateJoysticks();
            if ((g_pAppManager->GetServerExoApp() != NULL &&
                 !g_pAppManager->GetServerExoApp()->GetMoveToModulePending()) ||
                g_pAppManager->GetServerExoApp() == NULL)
                g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateControllerPauseState();
        }
    }
    if (m_bEndGamePending && bEndGameReady == TRUE &&
        !g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bControllerPauseActive)
    {
        if (m_fEndGamePendingDelay > 0.0f)
        {
            if (!m_pSWGuiManager->PanelExists(m_pGuiInGame->GetDeathDisplay()) &&
                m_bShowEndGameDeathMessage)
            {
                CGuiInGame* pGui = m_pGuiInGame;
                pGui->DisplayDeathMessage();
            }
        }
        else
        {
            KOTOR_LAUNCH_DATA cParams;
            cParams.m_nModuleTrans = KOTOR_LAUNCH_DATA::MODULETRANS_NONE;
            cParams.m_nAutoCalInfo = g_pExoInput->GetAutoCalInfo();
            cParams.m_nPortBinding = g_pExoInput->GetPortBinding();
            cParams.SetRenderQA(RenderQA);

            KOTOR_LAUNCH_OPTIONS_DATA cOptionsData;
            g_pAppManager->GetClientExoApp()->GetClientOptions()->GetOptionsData(&cOptionsData);
            cParams.SetOptionsData(cOptionsData);

            SetLoadScreenByModuleName("default");
            SetLoadMusic("");
            SetLoadBarProgress(0, TRUE);
            if (m_pGuiLoadScreen != NULL)
            {
                m_pGuiLoadScreen->SetHint(0);
            }
            ShowLoadScreen(TRUE, TRUE, FALSE);
            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);

            cParams.SetLoadScreen("load_default");
            cParams.m_nLoadScreenHint = 0;
            AurPersistDisplay();
            ExoXboxLaunch(&cParams, g_pAppManager->GetServerExoApp()->GetModuleName().CStr());
        }
    }
    BOOL bSlowMotion = m_bGuiGameSlow;
    if (bSlowMotion || SlowGame)
        SetGameSpeed(0.25f);
    else
        SetGameSpeed(1.0f);
    if (!g_pAppManager->GetClientExoApp()->GetCaptureEventPlayBack())
    {
        m_pNetLayer->ProcessReceivedFrames();
        m_pNetLayer->UpdateStatusLoop(CNetLayer::APPLICATION_CLIENT);
    }
    if (m_bRunScript)
    {
        g_pVirtualMachine->RunScript(&m_sRunScript, 0, FALSE);
        m_bRunScript = FALSE;
    }
    if (GetPlayerCreature() != NULL &&
        GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
    {
        if (m_fPlayerAnimationTime <= DeltaT)
        {
            m_fPlayerAnimationTime = 0.0f;
            if (m_lstPlayerAnimations.GetHeadPos() == NULL)
                a = 0;
            else
            {
                CExoString sAnimation;
                CQueuedAnim* pAnimation = m_lstPlayerAnimations.RemoveHead();
                float fTime;
                float fLength;
                if (pAnimation != NULL)
                {
                    if (pAnimation->sAnimation.GetLength() > 0)
                        GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->GetAnimation(
                            pAnimation->sAnimation.CStr(), &fTime, &fLength);
                    else
                    {
                        sAnimation = GetPlayerCreature()->GetAnimationBase()->GetAnimationName(pAnimation->nAnimation);
                        GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->GetAnimation(
                            sAnimation.CStr(), &fTime, &fLength);
                    }
                    while (m_lstPlayerAnimations.GetHeadPos() != NULL &&
                           fLength == Gob::ANIMATION_LENGTH_NOT_FOUND)
                    {
                        pAnimation = m_lstPlayerAnimations.RemoveHead();
                        if (pAnimation != NULL)
                            GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->GetAnimation(
                                pAnimation->sAnimation.CStr(), &fTime, &fLength);
                    }
                    if (pAnimation != NULL)
                    {
                        if (printanimqueue)
                        {
                            CExoString sMessage;
                            if (pAnimation->sAnimation.GetLength() > 0)
                                sMessage.Format("Playing next anim in queue: %s", pAnimation->sAnimation.CStr());
                            else
                                sMessage.Format("Playing next anim in queue: %s", sAnimation.CStr());
                            AurPostString(sMessage.CStr(), 0, a++ % 5 + printanimqueueoffset, printanimqueuestringlife);
                        }
                        if (pAnimation->sAnimation.GetLength() > 0)
                        {
                            if (fLength > 0.0f)
                            {
                                if (pAnimation->bLooping)
                                {
                                    GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->PlayAnimation(
                                        pAnimation->sAnimation.CStr(), 1.0f, 0, 0.0f);
                                    m_fPlayerAnimationTime = pAnimation->fDuration;
                                }
                                else
                                {
                                    GetPlayerCreature()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->PlayAnimation(
                                        pAnimation->sAnimation.CStr(), 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f);
                                    m_fPlayerAnimationTime = fLength;
                                }
                            }
                        }
                        else if (GetPlayerCreature()->AnimationLooping(pAnimation->nAnimation))
                        {
                            GetPlayerCreature()->SetAnimation(pAnimation->nAnimation, 0, 0);
                            m_fPlayerAnimationTime = pAnimation->fDuration;
                        }
                        else
                        {
                            GetPlayerCreature()->AddFireForgetAnimation(pAnimation->nAnimation, NULL);
                            m_fPlayerAnimationTime = GetPlayerCreature()->GetAnimationBase()->GetAnimationLength(
                                pAnimation->nAnimation) * 0.001f;
                        }
                    }
                }
            }
        }
        else
            m_fPlayerAnimationTime -= DeltaT;
    }

    CSWCCreature* pCharacter = m_pSWParty->GetCharacter(0);
    CSWCModule* pModule = m_pModule;
    unsigned long nDay;
    unsigned long nTime;
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    if (pModule != NULL && pModule->m_pArea != NULL)
    {
        CSWCArea* pArea = pModule->m_pArea;
        if (!m_bAreaSoundsHeld && m_bSuppressLoadBar)
            m_bAreaSoundsHeld = TRUE;
        else if (m_bAreaSoundsHeld && !m_bSuppressLoadBar)
        {
            pArea->StartSounds();
            m_bAreaSoundsHeld = FALSE;
        }
        CAurScene* pScene = pArea->m_pScene;
        if (pScene != NULL && pCharacter != NULL)
        {
            if (!m_pGuiInGame->m_nGlobalDialogState)
                pScene->SetSceneFocus(pCharacter->m_vPosition);
            else
                pScene->SetSceneFocus(m_pGuiInGame->GetDialogCameraPosition(TRUE));
        }
        if (!g_pAppManager->GetClientExoApp()->GetCaptureEventPlayBack() &&
            m_nInputClass != INPUT_CLASS_MINIGAME &&
            !m_pSWGuiManager->PanelExists(GetTutorialBox(m_pGuiInGame)))
            UpdateCamera(DeltaT);
        g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
        m_pClientAIMaster->UpdateState();
        g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
        g_AIUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode == CClientOptions::CAMERA_MODE_NAVIGATE &&
            g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
            g_pAppManager->GetClientExoApp()->GetModule()->GetCamera() != NULL)
            UpdateRoom(g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->GetPosition());
        else if (pCharacter != NULL)
        {
            if (!m_pGuiInGame->m_nGlobalDialogState)
                UpdateRoom(pCharacter->m_vDesiredPosition);
            else
                UpdateRoom(m_pGuiInGame->GetDialogCameraPosition(FALSE));
        }
    }
    if (m_pGuiInGame != NULL && m_pGuiInGame->m_oidCameraAnimationObject != OBJECT_INVALID &&
        g_pAppManager->GetServerExoApp() != NULL)
    {
        OBJECT_ID oidServerObject =
            g_pAppManager->GetServerExoApp()->ClientToServerObjectId(m_pGuiInGame->m_oidCameraAnimationObject);
        CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidServerObject);
        if (pObject != NULL && pObject->AsSWSObject() != NULL)
        {
            pObject->AsSWSObject()->UpdateDialog();
            if (pObject->AsSWSObject()->m_bDialogEnded)
                pObject->AsSWSObject()->DeleteDialog();
        }
    }
    if (m_pGuiInGame != NULL)
        m_pGuiInGame->UpdateDialog();
    if ((m_nInputClass == INPUT_CLASS_GAME || m_nInputClass == INPUT_CLASS_FREE_LOOK) &&
        !m_nAreaNotReadyToDisplay && !m_pGuiInGame->IsGlobalFading() &&
        !m_pGuiInGame->IsGlobalFadeObscuring())
    {
        DoPassiveSelection(DeltaT);
        UpdateCombatMode();
    }
    UpdateHostileHilite((__int64)g_pAppManager->m_pClientExoApp->m_pcExoAppInternal->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f);
    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    if (m_pGuiInGame->GetPendingStatusSummary() && m_nInputClass == INPUT_CLASS_GAME &&
        !m_nAreaNotReadyToDisplay && !m_pGuiInGame->m_bHoldWorldFadeInForDialog &&
        !m_pGuiInGame->m_nGlobalDialogState && !m_pGuiInGame->IsGlobalFading() &&
        !m_pGuiInGame->IsGlobalFadeObscuring())
    {
        if (m_fStatusSummaryDelay == 0.0f)
            m_fStatusSummaryDelay = 0.25f;
        else
        {
            if (DeltaT < 0.25f)
                m_fStatusSummaryDelay -= DeltaT;
            if (m_fStatusSummaryDelay <= 0.0f)
            {
                m_fStatusSummaryDelay = 0.0f;
                m_pGuiInGame->ShowStatusSummary();
            }
        }
    }
    else if (m_fStatusSummaryDelay != 0.0f)
        m_fStatusSummaryDelay = 0.0f;
    m_pSWGuiManager->Update(DeltaT);
    bool bForceSight = g_ForceSight;
    g_ForceSight = false;
    m_pSWGuiManager->SetGuiScale(DeltaT);
    DeltaT = (__int64)g_pAppManager->m_pClientExoApp->m_pcExoAppInternal->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f;
    m_pSWGuiManager->Draw(DeltaT);
    DeltaT = m_pSWGuiManager->m_fGuiScale;
    g_ForceSight = bForceSight;
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_GuiUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    UpdateRumble(DeltaT);
    if ((g_pAppManager->GetServerExoApp() != NULL &&
         !g_pAppManager->GetServerExoApp()->GetMoveToModulePending()) ||
        g_pAppManager->GetServerExoApp() == NULL)
        m_pGuiInGame->UpdateControllerPauseState();
    if (m_nAttackMashTutorialTimer > 0)
    {
        unsigned long nElapsed = (unsigned long)(DeltaT * 1000.0f);
        if (m_nAttackMashTutorialTimer <= nElapsed)
            m_nAttackMashTutorialTimer = 0;
        else
            m_nAttackMashTutorialTimer -= nElapsed;
    }
    if (g_pExoSound != NULL)
        UpdateSoundEngine();
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_SndUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
    if (m_bScreenShot && g_bEnableScreenCapture)
    {

        AurSnapshot(m_szScreenShot);
        m_bScreenShot = FALSE;
    }
    if (bAreaReady)
        m_nAreaNotReadyToDisplay = 0;
    if (m_fEnemyAutoPauseTimer > 0.0f)
    {
        m_fEnemyAutoPauseTimer -= DeltaT;
        if (m_fEnemyAutoPauseTimer <= 0.0f && !m_nCombatMode)
        {
            SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ENEMY_SIGHTED);
            SetAutoPaused(TRUE, m_nDelayedAutoPauseType);
            m_nDelayedAutoPauseType = AUTO_PAUSE_TYPE_UNSET;
        }
    }
    else if (m_fEnemyAutoPauseDelay > 0.0f)
        m_fEnemyAutoPauseDelay -= DeltaT;
    if (m_fEnemyAutoPauseCooldown > 0.0f)
        m_fEnemyAutoPauseCooldown -= DeltaT;
    if (m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame)
    {
        m_pSWCMessage->SendPlayerToServerInput_TogglePauseRequest();
        m_pGuiInGame->SetPaused(GetPausedByCombat(), m_nTogglePauseType);
        m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame = 0;
    }
    if (m_nTutorialReason != TUTORIAL_REASON_UNSET)
    {
        m_pGuiInGame->ShowTutorialWindow(m_nTutorialReason, m_oidTutorialInstigator, m_oidTutorialTarget, m_nTutorialActionParam);
        m_nTutorialReason = TUTORIAL_REASON_UNSET;
    }
    return m_bExitGame && m_bExitGamePending;
}
#endif
#ifdef _XBOX

#define XBOX_CAMERA_TILT_DEAD_ZONE 0.94f
void CClientExoAppInternal::UpdateCamera(float fDeltaTime)  // Xbox 0x00022840
{
    if (m_pModule == NULL)
        return;

    float fTimeStep = (float)(__int64)g_pAppManager->GetClientExoApp()
                         ->GetPauseTimer()->GetSnapshotTimeDifference() /
                     1000000.0f;
    bool bKeepHistory = g_bKeepHistory;
    g_bKeepHistory = false;
    CAurCamera* pCamera = m_pModule->GetCamera();
    float fTilt = g_pExoInput->PollInput(INPUT_EVENT_JOYSTICK_SLIDER0, m_nInputClass);
    if (fTilt > -XBOX_CAMERA_TILT_DEAD_ZONE && fTilt < XBOX_CAMERA_TILT_DEAD_ZONE)
        fTilt = 0.0f;
    if (fTilt != 0.0f)
        m_bCameraTiltActive = TRUE;
    else
        m_bCameraTiltActive = FALSE;
    m_pModule->TiltCamera((CameraHorzAxisFlip ? 1 : -1) * fTilt);
    float fTurn = -g_pExoInput->PollInput(INPUT_EVENT_JOYSTICK_SLIDER1, m_nInputClass);
    m_pModule->TurnCamera((CameraVertAxisFlip ? 1 : -1) * fTurn, fDeltaTime);

    if (m_fCameraZoom != 0.0f)
    {
        CSWCModule* pModule = m_pModule;
        pModule->m_bCameraZoomChanged = TRUE;
    }
    if (pCamera != NULL)
    {
        float fExpansion = pCamera->GetDist() * 2.0f / 150.0f;
        g_HitCheckBoxExpansion.m_fX = fExpansion;
        g_HitCheckBoxExpansion.m_fY = fExpansion;
        g_HitCheckBoxExpansion.m_fZ = fExpansion;
    }
    Vector vPosition = pCamera->GetPosition();
    Vector vScroll;
    if (m_nCameraScrollX != 0)
        vScroll.m_fX = m_nCameraScrollX * pCamera->MouseDir(CAMERA_SCROLL_PIXELS, 0).m_fX;
    if (m_nCameraScrollY != 0)
        vScroll.m_fY = m_nCameraScrollY * pCamera->MouseDir(0, CAMERA_SCROLL_PIXELS).m_fY;
    m_pModule->ScrollCamera(vScroll);
    g_bKeepHistory = bKeepHistory;

    GetPlayerCreature();
    m_pModule->UpdateCameraBumpAndShake(fTimeStep);
    if (m_nCombatMode == 0)
        m_pModule->UpdateCameraFollow(fTimeStep);
    m_fCameraZoom = m_pModule->UpdateCameraCollision(fTimeStep, m_fCameraZoom);
    if (fabs(m_fCameraZoom) > CLIENT_CAMERA_ZOOM_THRESHOLD)
        m_pModule->ZoomCamera(m_fCameraZoom);

    if (g_pAppManager->GetClientExoApp()->GetCaptureEvents() == CAPTURE_EVENTS_RECORD &&
        m_pModule->m_bCameraMoved == TRUE)
    {
        float fDistance = pCamera->GetDist();
        float fPitch = pCamera->GetPitch();
        float fYaw = pCamera->GetYaw();
        CExoString sEvent;
        sEvent.Format("%d %c %f %f %f\n",
            (unsigned int)(g_pAppManager->GetClientExoApp()->GetWorldTimer()
                               ->GetSnapshotTime() / 1000),
            CPlayBackEventNode::CAMERA, fDistance, fPitch, fYaw);
        g_pAppManager->GetClientExoApp()->GetCaptureEventFile()->Write(sEvent);
        CSWCModule* pModule = m_pModule;
        pModule->m_bCameraMoved = FALSE;
    }
    m_fCameraZoom = 0.0f;
    m_fCameraYawDelta = 0.0f;
    m_fCameraPitchDelta = 0.0f;
    m_pModule->m_bCameraMoved = FALSE;
}
#endif
#ifdef _XBOX

void CClientExoAppInternal::UpdateRumble(float fDeltaTime)  // Xbox 0x00023790
{
    float fLeftMagnitude = 0.0f;
    float fRightMagnitude = 0.0f;
    CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (fDeltaTime > 0.0f && pOptions != NULL && pOptions->m_bRumble &&
        !m_nAreaNotReadyToDisplay &&
        !m_pGuiInGame->IsGlobalFadeObscuring() &&
        !m_pGuiInGame->IsGlobalFading() && !GetLoadScreenVisible())
    {
        for (int i = m_aRumbleInstances.num - 1; i >= 0; i--)
        {
            CSWRumbleInstance& cInstance = m_aRumbleInstances[i];
            if (cInstance.m_bFirstUpdate)
                cInstance.m_bFirstUpdate = FALSE;
            else
                cInstance.m_fTime += fDeltaTime;

            float fLeft;
            float fRight;
            if (!m_aRumblePatterns[cInstance.m_nPattern].GetMagnitudes(
                    cInstance.m_fTime, fLeft, fRight))
                m_aRumbleInstances.DelIndex(i);
            else
            {
                fLeftMagnitude = fLeftMagnitude > fLeft ? fLeftMagnitude : fLeft;
                fRightMagnitude = fRightMagnitude > fRight ? fRightMagnitude : fRight;
            }
        }
    }
    g_pExoInput->SetRumble(0, fLeftMagnitude, fRightMagnitude,
                          CLIENT_RUMBLE_DURATION);
}
#endif
#ifdef _XBOX

void CClientExoAppInternal::StopServices()  // Xbox 0x00030860
{
    UnloadSuperModelSet();
    if (m_pMoviePlayer != NULL)
    {
        delete m_pMoviePlayer;
        m_pMoviePlayer = NULL;
    }
    if (m_pSWGuiManager->PanelExists(m_pMainMenu))
        delete m_pMainMenu;
    m_pMainMenu = NULL;
    if (m_pStartupPanel != NULL)
    {
        delete m_pStartupPanel;
        m_pStartupPanel = NULL;
    }
    if (m_pSoundSetList != NULL)
    {
        delete m_pSoundSetList;
        m_pSoundSetList = NULL;
    }
    if (m_pItemDropSounds != NULL)
    {
        delete m_pItemDropSounds;
        m_pItemDropSounds = NULL;
    }
    if (m_pModule != NULL)
    {
        delete m_pModule;
        m_pModule = NULL;
    }
    if (m_pGameObjectArray != NULL)
    {
        delete m_pGameObjectArray;
        m_pGameObjectArray = NULL;
    }
    DestroyWorldJournal();
    if (m_pImeUI != NULL)
    {

        m_pImeUI = NULL;
    }
    if (m_pGuiInGame != NULL)
    {
        m_pGuiInGame->ShutDown();
        delete m_pGuiInGame;
        m_pGuiInGame = NULL;
    }
    if (m_pSWGuiManager != NULL)
    {
        delete m_pSWGuiManager;
        m_pSWGuiManager = NULL;
    }
    if (m_pClientAIMaster != NULL)
    {
        delete m_pClientAIMaster;
        m_pClientAIMaster = NULL;
    }
    while (m_lstPlayerList.m_pcExoLinkedListInternal->m_pHead != NULL)
    {
        CSWCPlayer* pPlayer = m_lstPlayerList.RemoveHead();
        if (pPlayer != NULL)
            delete pPlayer;
    }
    if (m_pServerInfo != NULL)
    {
        delete m_pServerInfo;
        m_pServerInfo = NULL;
    }
    if (m_pNetLayer != NULL)
    {
        m_pNetLayer->ShutDown();
        delete m_pNetLayer;
        m_pNetLayer = NULL;
    }
    if (g_pExoInput != NULL)
    {
        delete g_pExoInput;
        g_pExoInput = NULL;
    }
    if (m_pMenuMusic != NULL)
    {
        delete m_pMenuMusic;
        m_pMenuMusic = NULL;
    }
    if (m_pLoadMusic != NULL)
    {
        delete m_pLoadMusic;
        m_pLoadMusic = NULL;
    }
    if (g_pExoSound != NULL)
    {
        delete g_pExoSound;
        g_pExoSound = NULL;
    }
    if (m_pSWCMessage != NULL)
    {
        delete m_pSWCMessage;
        m_pSWCMessage = NULL;
    }
    if (g_pTlkTable != NULL)
    {
        delete g_pTlkTable;
        g_pTlkTable = NULL;
    }
    if (m_pSoundSetList != NULL)
    {
        delete m_pSoundSetList;
        m_pSoundSetList = NULL;
    }
    if (g_pAuroraInterface != NULL)
    {
        delete g_pAuroraInterface;
        g_pAuroraInterface = NULL;
    }
    if (g_pAurora != NULL)
    {
        DestroyCAurora();
        g_pAurora = NULL;
    }
    if (g_pExoResMan != NULL)
    {
        g_pExoResMan->RemoveResourceDirectory("PORTRAITS:");
        g_pExoResMan->RemoveResourceDirectory("SERVERVAULT:");
        g_pExoResMan->RemoveFixedKeyTableFile("HD0:CHITIN");
        MountDownloadedContent(TRUE, FALSE);
        g_pExoResMan->RemoveResourceDirectory("OVERRIDE:");
        g_pExoResMan->RemoveResourceDirectory("HD0:MOVIES");
        g_pExoResMan->RemoveResourceDirectory("HD0:STREAMMUSIC");
#ifdef _XBOX
        g_pExoResMan->RemoveResourceDirectory("HD0:STREAMVOICE");
#else
        g_pExoResMan->RemoveResourceDirectory("HD0:STREAMWAVES");
#endif
        g_pExoResMan->RemoveResourceDirectory("TEMPCLIENT:");
        if (g_pExoResMan->Exists("GLOBAL", RESTYPE_RIM))
            g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:GLOBAL");
        if (g_pExoResMan->Exists("GLOBALDX", RESTYPE_RIM))
            g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:GLOBALDX");
        if (g_pExoResMan->Exists("SUBGLOBAL", RESTYPE_RIM))
            g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:SUBGLOBAL");
        if (g_pExoResMan->Exists("SUBGLOBAL", RESTYPE_RIM))
            g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:SUBGLOBALDX");
        g_pExoResMan->RemoveResourceDirectory("RIMSXBOX:");
        if (g_pExoResMan != NULL)
        {
            delete g_pExoResMan;
            g_pExoResMan = NULL;
        }
    }
    if (m_pWorldTimer != NULL)
    {
        delete m_pWorldTimer;
        m_pWorldTimer = NULL;
    }
    if (m_pCombatTimer != NULL)
    {
        delete m_pCombatTimer;
        m_pCombatTimer = NULL;
    }
    if (m_pPauseTimer != NULL)
    {
        delete m_pPauseTimer;
        m_pPauseTimer = NULL;
    }
    if (m_pAnimationTimer != NULL)
    {
        delete m_pAnimationTimer;
        m_pAnimationTimer = NULL;
    }
    if (m_pClientOptions != NULL)
    {
        delete m_pClientOptions;
        m_pClientOptions = NULL;
    }
    if (m_pClientMsgSysAdmin != NULL)
    {
        delete m_pClientMsgSysAdmin;
        m_pClientMsgSysAdmin = NULL;
    }
    if (m_pPlayerControl != NULL)
        delete m_pPlayerControl;
    DestroyQuestJournal();
    if (m_pCharacterFile != NULL)
    {
        delete[] m_pCharacterFile;
        m_pCharacterFile = NULL;
    }
    m_nCharacterFileSize = 0;
    m_bCharacterFileSubDir = FALSE;
}
#endif
#ifdef _XBOX

void CClientExoAppInternal::UpdateSoundEngine()  // Xbox 0x00021E70
{
    if (m_pModule != NULL)
    {
        CAurCamera* pCamera = m_pModule->GetCamera();
        CSWCCreature* pCreature = GetPlayerCreature();
        if (pCamera != NULL)
        {
            CSWMiniGame* pMiniGame = m_pModule->GetMiniGame();
            if (pMiniGame != NULL && pMiniGame->GetPlayer() != NULL)
            {
                Vector vPlayerPosition = pMiniGame->GetPlayer()->GetPosition();
            }
            else if (pCreature == NULL)
                goto RenderSound;

            {
                Vector vPosition;
                Vector vDirection;
                Vector vTarget;
                Quaternion qOrientation;
                vPosition = pCamera->GetPosition();
                qOrientation = pCamera->GetOrientation();

                if (g_fMicPosFromCam < 0.0f)
                    g_fMicPosFromCam = 0.0f;
                else if (g_fMicPosFromCam > 1.0f)
                    g_fMicPosFromCam = 1.0f;

                if (pCamera != NULL)
                {
                    CSWCameraOnAStick* pCameraOnAStick =
                        (CSWCameraOnAStick*)pCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK);
                    if (pCameraOnAStick != NULL)
                    {
                        vTarget = pCameraOnAStick->GetTargetHeadPosition();
                        vPosition += g_fMicPosFromCam * (vTarget - vPosition);
                    }
                    else if (pCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_COMBAT) != NULL)
                    {
                        CSWCCreature* pCharacter = m_pSWParty->GetCharacter(0);
                        vTarget = pCharacter->m_vPosition;
                        vTarget.m_fZ += pCharacter->GetHeadHeightOffset();
                        vPosition += (vTarget - vPosition) * g_fMicPosFromCam;
                    }
                    else if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState &&
                             g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bComputerCameraShot)
                    {
                        float fMicRange =
                            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_fComputerCameraMicRange;
                        vPosition -= qOrientation.zdir() * fMicRange;
                    }
                }

                g_pExoSound->SetListenerPosition(vPosition);
                vDirection = qOrientation.zdir();
                vDirection *= - 1.0f;
                g_pExoSound->SetListenerOrientation(vDirection, qOrientation.ydir());
            }
        }
    }
RenderSound:

    g_pExoSound->Render();
}
#endif

#if defined(_XBOX) && defined(_DEBUG)

#include "aurconsole.h"

void soundrolloff(char* szArgs)
{
    float fFactor = (float)atof(szArgs);
    g_pExoSound->SetRollOffFactor(fFactor);
}
ConsoleFunc ConFsoundrolloff("soundrolloff", soundrolloff);
ConsoleFunc ConFSetFramesPerSecond("SetFramesPerSecond", SetFramesPerSecond);

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* SetMovieFrameRate(char* szArgs)
{
    int nFrameRate = atoi(szArgs);
    if (nFrameRate != 0)
    {
        g_nSetMovieFrameRate = nFrameRate;
        return "Frame rate will be set after the next module load.";
    }
    g_nSetMovieFrameRate = 0;
    return "Frame rate returned to normal.";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFSetMovieFrameRate("SetMovieFrameRate", SetMovieFrameRate);

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* MarkLog(char* szArgs)
{
    g_pExoBase->m_pcExoDebug->WriteToScriptLogFile(g_pExoBase->m_pcExoDebug->m_sLogString);
    g_pExoBase->m_pcExoDebug->FlushScriptLogFile();
    return "Log has been duly noted!";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
// Dead code: not in the PC executable
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
void rendertilepathnodes(char* szArgs)
{
    g_pAppManager->GetClientExoApp()->RenderTilePathNodes(atoi(szArgs) != 0);
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFMarkLog("MarkLog", MarkLog);

#include "nwsmodule.h"
#include "nwsarea.h"

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* SpawnChar(char* szArgs)
{
    CSWSCreature* pPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        Vector vPosition = pPlayer->m_vPosition + pPlayer->m_vOrientation * 5.0f;
        CSWSCreature* pCreature = new CSWSCreature(OBJECT_INVALID, FALSE);
        if (pCreature->LoadFromTemplate(szArgs, FALSE) == TRUE)
        {
            g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->ComputeSafeLocation(
                vPosition, 10.0f, pCreature->GetPathfindInformation(), TRUE, &vPosition);
            pCreature->AddToArea(g_pAppManager->GetServerExoApp()->GetModule()->GetArea(),
                                 vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ, TRUE);
            return "SUCCESS!";
        }
        return "ERROR: Failed to load template.";
    }
    return "ERROR: No player creature present.";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFSpawnChar("SpawnChar", SpawnChar);
#endif

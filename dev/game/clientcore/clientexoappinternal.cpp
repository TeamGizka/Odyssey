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
#ifdef _XBOX

#define VIDEO_DEFAULT_DYNAMIC_LIGHTS 8
#define OPTIONS_SIGNATURE_SIZE 20
#include "exoinputinternal.h"

#define RESTYPE_XMV 13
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
BOOL g_bShowIndicator = TRUE;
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
int CameraVertAxisFlip = 1;
int CameraHorzAxisFlip = 0;
OBJECT_ID LockRenderDev = 0;

BOOL g_bAcceptCorruptDownloads = FALSE;

int g_nConnectType = CNetLayer::CONNECTTYPE_PLAYER;

static unsigned __int64 g_starttime;
static unsigned __int64 g_endtime;
extern CExoString g_sErrorString;
// PC 0x005F51C0  Xbox 0x00023A50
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

    m_bClientInitialized = TRUE;
    return TRUE;
}
// PC 0x005F7DC0  Xbox 0x000267B0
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
// PC 0x0066B360
CGuiAreaLoadscreen* CClientExoAppInternal::StartLoadBar(int, char*, BOOL)
{
    return NULL;
}
// PC 0x00644760
CSWCModule* CClientExoAppInternal::GetModule()
{
    return m_pModule;
}
// PC 0x005EE390  Xbox 0x0001C440
CExoString CSWTlkTable::Fetch(unsigned long nStrRef, CGameObject* pObject,
                              int nGender, int nFlags)
{
    m_pTokenObject = pObject;
    m_currentGender = GetObjectGender();
    m_bFlag = nFlags;

    return g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef);
}
// PC 0x005EE3E0  Xbox 0x0001C490
CExoString CSWCModule::GetModuleTitle()
{
    return m_sModuleTitle;
}
// PC 0x005EE400
inline CExoImeUI::CExoImeUI()
    : m_sResult(),
      m_sComposition(),
      m_sCandidate()
{
    m_nCompositionActive = 0;
    m_nPreviousKeyboardLayout = 0;
}
// PC 0x005EE480  Xbox 0x0001C4B0
void CSWCPlayer::SetPrimaryPCPortrait(CResRef cPortrait)
{
    m_cPrimaryPCPortrait.CResRef::operator=(cPortrait);
}
// PC 0x005EE4A0  Xbox 0x0001C590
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
// PC 0x005EE5C0  Xbox 0x0001C710
void CSWCPlayer::SetPrimaryPCPortraitId(unsigned short nPortraitId)
{
    CExoString sPrefix;
    CExoString sBaseResRef;

    if (nPortraitId != PORTRAIT_ID_RESERVED_FFFF)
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
        SetPrimaryPCPortrait(sBaseResRef.CStr());
#else
        {
            CResRef cPortrait(sBaseResRef.CStr());
            m_cPrimaryPCPortrait.CResRef::operator=(cPortrait);
        }
#endif
    }

    m_nPrimaryPCPortraitId = nPortraitId;
}
// PC 0x005EE6F0  Xbox 0x0001C8B0
CAurCamera* CClientExoAppInternal::GetModuleCamera()
{
    if (m_pModule != NULL)
    {
        return m_pModule->GetCamera();
    }

    return NULL;
}

// Dead code: not in the PC executable
// Xbox 0x0001C840
void CClientExoAppInternal::ShutDownLegalScreen()
{
    if (m_pLegalScreen != NULL)
    {
        ((CSWGuiLegalScreen*)m_pLegalScreen)->SetImage("");
        m_pSWGuiManager->RemovePanel(m_pLegalScreen);
        if (m_pLegalScreen != NULL)
        {
            delete m_pLegalScreen;
        }
        m_pLegalScreen = NULL;
    }
}
// PC 0x005EE700  Xbox 0x0001C8C0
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
// PC 0x005EE860  Xbox 0x0001CA20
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
// PC 0x005EE8F0  Xbox 0x0001CAC0
BOOL CClientExoAppInternal::GetPauseState(unsigned char nPauseType)
{
    return nPauseType & m_PauseState.m_nPauseState;
}
// PC 0x005EE910  Xbox 0x0001CAE0
unsigned char CClientExoAppInternal::GetActivePauseState()
{
    if (GetPauseState(PAUSE_TYPE_COMBAT_MASK))
        return PAUSE_STATE_COMBAT;
    else if (GetPauseState(PAUSE_TYPE_PAUSED_MASK))
        return PAUSE_STATE_PAUSED;
    return 0;
}
// PC 0x0063E7A0
BOOL CClientExoAppInternal::ContinueMessageProcessing()
{
    return TRUE;
}
// PC 0x005EE920  Xbox 0x0001CAF0
void CClientExoAppInternal::CreateQuestJournal()
{
    if (m_pQuestJournal == NULL)
    {
        m_pQuestJournal = new CSWCJournal;
    }
}
// PC 0x005EE990  Xbox 0x0001CB60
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
// PC 0x005EEA00  Xbox 0x0001CBD0
void CClientExoAppInternal::JournalUpdated(BOOL bFromServer, BOOL bActive,
                                           const CExoString& sName)
{
    if (m_pQuestJournal != NULL)
    {
        m_pQuestJournal->JournalUpdated(bFromServer, bActive, sName);
    }
}

#ifndef _XBOX
void CClientExoAppInternal::ExitProgram()  // PC 0x005EEA10
{
    PostQuitMessage(0);
}
#endif
// PC 0x005EEA20  Xbox 0x0001CBE0
CSWCModule* CClientExoAppInternal::CreateModule()
{
    return m_pModule = new CSWCModule;
}

#ifdef _XBOX
BOOL CClientExoAppInternal::SendSaveGameRequest(unsigned long nPlayerId,  // Xbox 0x0001CC50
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
BOOL CClientExoAppInternal::SendSaveGameRequest(unsigned long nPlayerId,  // PC 0x005EEA90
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
// PC 0x005EEAB0  Xbox 0x0001CC70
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
void CClientExoAppInternal::PlayerListChange(unsigned long nPlayerId, int nAdded, int nRemoved)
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
void CClientExoAppInternal::OnPlayModulePanelExit(int nResult)
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::OnVideoChange()
{
}

// PC 0x005EEAD0  Xbox 0x0001CC90
void CClientExoAppInternal::ServerModeChange(unsigned char nServerMode)
{
    m_nServerMode = nServerMode;
}
// PC 0x005EEAE0  Xbox 0x0001CCA0
void CClientExoAppInternal::SetCaptureEventPlayBackRate(int nRate)
{
    m_nCaptureEventPlayBackRate = nRate;
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();

    pClientExoApp->GetWorldTimer()->SetFixedSnapshotRate(TRUE, nRate);
}
#ifndef _XBOX
// PC 0x005EEB10  Xbox 0x0001CCD0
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
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bEnableScreenShot)
    {
        g_pExoInput->CreateNewEvent(INPUT_EVENT_SCREENSHOT, CExoInput::EVENT_TYPE_BUTTON,
            CExoInput::INPUTDEVICE_KEYBOARD, CExoInput::KEYBOARD_PRINTSCREEN, CExoInput::INPUT_CONTROL_NONE);
        g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_PC);
        g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_PC_GUI);
        g_pExoInput->AddEvent(INPUT_EVENT_SCREENSHOT, INPUT_CONTEXT_FREE_LOOK);
    }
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
        sLanguage = CExoString("Language") + m_nClientLanguage;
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
            if (cIni.ReadIniEntry(sKey, ".\\swkotor.ini", "Keymapping", sAction))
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
                cIni.WriteIniEntry(sKey, ".\\swkotor.ini", "Keymapping", sAction);
            }
        }
    }

    for (unsigned long nAction = INPUT_PAIRED_ACTION_FIRST; nAction <= INPUT_PAIRED_ACTION_LAST; nAction++)
    {
        sAction = CExoString("Action") + nAction + CExoString("A");
        bool bDisabled = (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, "Disabled", &nKey) && nKey == 1;
        if (!bDisabled)
        {
            BOOL bReadKey = cIni.ReadIniEntry(sKey, ".\\swkotor.ini", "Keymapping", sAction);
            nKey = -1;
            if (bReadKey)
                nKey = sKey.AsINT() & CExoInput::INPUT_CONTROL_INDEX_MASK;
            else if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL)
            {
                (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, sLanguage, &nKey);
                if (nKey != 0)
                {
                    sKey.Format("%d", nKey);
                    cIni.WriteIniEntry(sKey, ".\\swkotor.ini", "Keymapping", sAction);
                }
            }
            nKey2 = -1;
            sAction = CExoString("Action") + nAction + CExoString("B");
            if (cIni.ReadIniEntry(sKey, ".\\swkotor.ini", "Keymapping", sAction))
                nKey2 = sKey.AsINT() & CExoInput::INPUT_CONTROL_INDEX_MASK;
            else if ((pKeymap = g_pRules->Get2DArrays()->m_pKeymap) != NULL)
            {
                (pKeymap = g_pRules->Get2DArrays()->m_pKeymap)->GetINTEntry(sAction, sLanguage, &nKey2);
                if (nKey2 != 0)
                {
                    sKey.Format("%d", nKey2);
                    cIni.WriteIniEntry(sKey, ".\\swkotor.ini", "Keymapping", sAction);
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
static CResRef* AllocateResRefArray(int nCount)
{
    return new CResRef[nCount];
}
// PC 0x005F0AD0  Xbox 0x0001DA50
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
// Dead code: not in the PC executable
CResRef CClientExoAppInternal::GetItemDropSound(unsigned char nType)
{
    if (m_pItemDropSounds != NULL)
    {
        return m_pItemDropSounds[nType];
    }
    return CResRef("");
}
#ifndef _XBOX
// PC 0x005F5370  Xbox 0x00023C00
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
#endif
// PC 0x005F0C60
BOOL CClientExoAppInternal::IsValidResolution(unsigned long nWidth,
                                          unsigned long nHeight)
{
    if (nWidth == VIDEO_FALLBACK_WIDTH && nHeight == VIDEO_FALLBACK_HEIGHT)
        return TRUE;
    else if (nWidth == VIDEO_XGA_WIDTH && nHeight == VIDEO_XGA_HEIGHT)
        return TRUE;
    else if (nWidth == VIDEO_SXGA_WIDTH &&
             (nHeight == VIDEO_SXGA_4_3_HEIGHT || nHeight == VIDEO_SXGA_HEIGHT))
        return TRUE;
    else if (nWidth == VIDEO_UXGA_WIDTH && nHeight == VIDEO_UXGA_HEIGHT)
        return TRUE;
    return FALSE;
}
#ifndef _XBOX
// PC 0x005F0CE0
BOOL CClientExoAppInternal::ReadVideoModeSettings(unsigned long* pnWidth,
                                               unsigned long* pnHeight,
                                               unsigned char* pnBitsPerPixel,
                                               unsigned long* pnRefreshRate)
{
    CExoString sValue;
    CExoIni cIni;
    BOOL bReadSettings = cIni.ReadIniEntry(sValue, ".\\swkotor.ini",
                                         "Graphics Options", "Width");
    *pnWidth = sValue.AsINT();
    cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "Height");
    *pnHeight = sValue.AsINT();
    *pnBitsPerPixel = VIDEO_BITS_PER_PIXEL;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options",
                         "AllowHighMonitorFrequency"))
        m_bAllowHighMonitorFrequency = sValue.AsINT() != 0;
    else
        m_bAllowHighMonitorFrequency = FALSE;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "RefreshRate"))
    {
        g_nDesiredFullScreenRefreshRate = sValue.AsINT();
        *pnRefreshRate = g_nDesiredFullScreenRefreshRate;
    }
    else
        *pnRefreshRate = g_nDesiredFullScreenRefreshRate;

    if (!IsValidResolution(*pnWidth, *pnHeight))
    {
        *pnWidth = VIDEO_FALLBACK_WIDTH;
        *pnHeight = VIDEO_FALLBACK_HEIGHT;
    }
    if (*pnBitsPerPixel != VIDEO_BITS_PER_PIXEL)
        *pnBitsPerPixel = VIDEO_BITS_PER_PIXEL;
    if (*pnRefreshRate < VIDEO_REFRESH_RATE)
        *pnRefreshRate = VIDEO_REFRESH_RATE;
    if (!m_bAllowHighMonitorFrequency &&
        *pnRefreshRate > VIDEO_MAX_STANDARD_REFRESH_RATE)
        *pnRefreshRate = VIDEO_REFRESH_RATE;

    return bReadSettings;
}
#endif
void CClientExoAppInternal::StopMovie()  // PC 0x004015A0
{
}
// PC 0x004015A0
void CClientExoAppInternal::EndLoadBar()
{
}

// Dead code: not in the PC executable
void CClientExoAppInternal::HandleLoadBarExit(int nResult)
{
}

// PC 0x005F56B0  Xbox 0x00024030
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
// PC 0x005F5720  Xbox 0x000240A0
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
// PC 0x005F5910  Xbox 0x00024290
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
// PC 0x005F5AB0  Xbox 0x00024430
void CClientExoAppInternal::ReadAndSetVideoMode(BOOL bStartup, BOOL bFullScreen)
{
    CExoString sValue;
    CExoIni cIni;

    cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options", "Width");
    unsigned long nWidth = sValue.AsINT();
    cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options", "Height");
    unsigned long nHeight = sValue.AsINT();
    cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options", "BitsPerPixels");
    unsigned char nBitsPerPixel = sValue.AsINT();
    cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options", "RefreshRate");
    unsigned long nRefreshRate = sValue.AsINT();

    if (!cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "NumDynamicLights"))
    {
        sValue.Format("%d", VIDEO_DEFAULT_DYNAMIC_LIGHTS);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "NumDynamicLights");
    }

    m_pClientOptions->SetFullScreenEnabled(bFullScreen);
    CAuroraInterface::GetExactVideoMode(nWidth, nHeight, nBitsPerPixel, nRefreshRate);
}
#else
void CClientExoAppInternal::ReadAndSetVideoMode(BOOL bStartup, BOOL bFullScreen)  // PC 0x005F5AB0  Xbox 0x00024430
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
void CClientExoAppInternal::StopServices()  // PC 0x00604130  Xbox 0x00034000
{
#ifndef _XBOX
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
        g_pGuiMan = NULL;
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
        g_pExoResMan->RemoveResourceDirectory("HD0:STREAMWAVES");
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
#endif

CSWCPlayer* CClientExoAppInternal::GetPlayerByPlayerID(unsigned long nPlayerId)  // PC 0x005F5C70  Xbox 0x00024820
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
    CSWCPlayer* pPlayer = m_lstPlayerList.GetHead();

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
CSWCPlayer* CClientExoAppInternal::GetPlayerByGameObjectID(OBJECT_ID oidObject)  // PC 0x005F5CB0  Xbox 0x00024860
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
// PC 0x005F5CF0  Xbox 0x000248A0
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
// PC 0x005F5E10  Xbox 0x000249C0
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
    m_pModule->TiltCamera((CameraVertAxisFlip ? 1 : -1) *
                         (fMouseY * fMouseSensitivity));

    float fTurn = min(1.0f, max(-1.0f, g_pExoInput->PollInput(INPUT_EVENT_CAMERA_ROTATE, INPUT_CLASS_GAME)));
    int nWidth = g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth;
    int nBorder = max(CAMERA_EDGE_MIN_PIXELS,
                      (int)(nWidth * ScreenFramePercentage));
#ifndef _XBOX
    BOOL bLeft = g_pGuiMan->m_nMouseX <= nBorder;
    BOOL bRight = g_pGuiMan->m_nMouseX >= nWidth - nBorder;
#endif
    BOOL bMouseTurn = g_bMouseCameraRotateToggle;
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMouseLook)
        bMouseTurn = (bMouseTurn == FALSE);

    if (fTurn != 0.0f)
        m_pModule->AcclTurnCamera((CameraHorzAxisFlip ? 1 : -1) * (0.0f - fTurn),
                                 fDeltaTime);
#ifndef _XBOX
    else if ((bLeft || bRight) && !bMouseTurn &&
             g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                 CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
        m_pModule->AcclTurnCamera((bLeft ? 1 : -1) *
                                 (CameraHorzAxisFlip ? 1 : -1), fDeltaTime);
#endif
    else if (!bMouseTurn &&
             g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                 CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
        m_pModule->TurnCamera(0.0f, fDeltaTime);
    else
        m_pModule->TurnCamera((CameraHorzAxisFlip ? 1 : -1) *
                             (fMouseX * fMouseSensitivity), fDeltaTime);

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
void CClientExoAppInternal::AddObjectToHitcheckIgnoreList(  // PC 0x005F6340  Xbox 0x00024D20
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
// PC 0x005F63A0  Xbox 0x00024D80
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
// PC 0x005F7E20  Xbox 0x00026810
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
// PC 0x005F7F10  Xbox 0x00026900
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

inline void ClientExoAppInternalReleaseList(CExoLinkedList<unsigned long>* pList)
{
    delete pList;
}

inline void ClientExoAppInternalReserveActions(CExoArrayList<CSWGuiInterfaceAction>* pActions, int nSize)
{
    pActions->Allocate(nSize);
}
// PC 0x005F7FA0  Xbox 0x00026990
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
        unsigned long nDay;
        unsigned long nTime;
        GetActiveTimer(oidObject)->GetWorldTime(&nDay, &nTime);
        CGameObject* pObject;
        m_pGameObjectArray->GetGameObject(oidObject, &pObject);
        pObject->ResetUpdateTimes(nDay, nTime);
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
// PC 0x005F8290  Xbox 0x00026C80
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
#ifndef _XBOX
        m_fMineSightedTime = 0;
        m_nDelayedAutoPauseType = AUTO_PAUSE_TYPE_UNSET;
        m_AutoPauseFlags.m_Bits.m_bAutoPaused = 0;
#else
        m_PauseFlags.m_Bits.m_bAutoPaused = 0;
#endif
        m_bEnemySighted = FALSE;
#ifndef _XBOX
        m_bMineSighted = FALSE;
#endif
        m_nCombatMode = 0;
    }
}
// PC 0x005F8470  Xbox 0x00026E10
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
// PC 0x005F6410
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
BOOL CClientExoAppInternal::StartServices(BOOL bPlayLoadMusic,  // PC 0x005F8550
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

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options",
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

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Game Options",
                          "EnableReleaseLogging"))
        g_pExoBase->m_pcExoDebug->SetEnabled(sValue.AsINT() != 0);
    g_bExtendedResourceTracking = false;
    g_pExoBase->m_pcExoDebug->OpenLogFiles("swc");

    g_pExoResMan->AddResourceDirectory("TEMPCLIENT:");
    g_pExoResMan->AddResourceDirectory("OVERRIDE:");
    g_pExoResMan->AddResourceDirectory("ERRORTEX:");
    g_pSWTlkTable = new CSWTlkTable;
    g_pTlkTable = g_pSWTlkTable;
    g_pExoResMan->CacheResource("HD0:DATAXBOX\\items", RESTYPE_BIF);
    g_pExoResMan->CacheResource("HD0:DATAXBOX\\scripts", RESTYPE_BIF);
    g_pExoResMan->CacheResource("HD0:DATAXBOX\\gui", RESTYPE_BIF);
    g_pExoResMan->AddFixedKeyTableFile("HD0:CHITIN");
    g_pExoResMan->AddResourceDirectory("RIMS:");
    g_pAuroraInterface = new CAuroraInterface;
    g_pExoResMan->AddResourceDirectory("SERVERVAULT:");
    g_pExoResMan->AddResourceDirectory("PORTRAITS:");
    g_pExoResMan->AddEncapsulatedResourceFile("OVERRIDE:textures", 1);
    g_pExoResMan->AddEncapsulatedResourceFile("HD0:patch", 1);
    g_pExoResMan->AddResourceDirectory("HD0:MOVIES");
    g_pExoResMan->AddResourceDirectory("HD0:STREAMWAVES");
    g_pExoResMan->AddResourceDirectory("HD0:STREAMMUSIC");
    if (g_pExoResMan->Exists("GLOBAL", RESTYPE_RIM))
        g_pExoResMan->AddResourceImageFile("RIMS:GLOBAL");

    InitializeSoundOptions();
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
        BOOL bTextureQuality = cIni.ReadIniEntry(sValue, ".\\swkotor.ini",
                                               "Graphics Options", "Texture Quality");
        int nTextureQuality = sValue.AsINT();
        if (bTextureQuality && nTextureQuality < CClientOptions::TEXTURE_QUALITY_COUNT)
            SetTexturePack(nTextureQuality, FALSE);
        else
            SetTexturePack(0, TRUE);

        BOOL bFullScreen;
        if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "FullScreen"))
            bFullScreen = sValue.AsINT();
        else
        {
            bFullScreen = FALSE;
            sValue.Format("%d", bFullScreen);
            cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "FullScreen");
        }
        if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Game Options", "Disable Movies"))
            m_bMovieDisabled = sValue.AsINT();
        else
            m_bMovieDisabled = FALSE;
        m_bSkipIntro = FALSE;
        BOOL bPlayMovies = m_bMovieDisabled == FALSE;
        m_pClientOptions->SetDefaultOptions();
        LoadOptions();
        ReadAndSetVideoMode(bPlayMovies && bFullScreen, bFullScreen);

        BOOL bReadEntry = cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "V-Sync");
        if (bReadEntry &&
            g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetVSync(sValue.AsINT());
        bReadEntry = cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "Anisotropy");
        if (bReadEntry &&
            g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetAnisotropy(sValue.AsINT());
        bReadEntry = cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "Anti Aliasing");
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
            g_pExoInput->SetMousePos(g_nScreenWidth / 2, g_nScreenHeight / 2);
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
// Dead code: not in the PC executable
void CClientExoAppInternal::DoDownloadedResourceDirectories(DoDLResDirParam nParam, BOOL bFlag)
{
}
#endif
// PC 0x005F94D0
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
                        if (pCreature->GetAppearance() != NULL)
                        {
                            pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                pCreature->GetAppearance()->m_oidHeadItem);
                            if (pItem != NULL &&
                                pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE) != NULL)
                            {
                                pIgnoreList->Add(pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
                            }
                            if (pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE) != NULL)
                            {
                                pIgnoreList->Add(pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE));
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

#ifndef _XBOX
void CClientExoAppInternal::RestartMoviesIfNecessary()  // PC 0x005F9780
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

#endif
// Dead code: not in the PC executable
void CClientExoAppInternal::ReloadDynamicEventDescriptions()
{
    SetEventDescriptions();
}
// PC 0x005F97E0  Xbox 0x00026EF0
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
// PC 0x005F99F0  Xbox 0x00027100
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
// PC 0x005F9AA0  Xbox 0x000271B0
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
// PC 0x005F9AF0  Xbox 0x00024DF0
void CClientExoAppInternal::StartMenuMusic(BOOL bCultTheme, int nVolume,
                                        int nPriorityGroup)
{
    CExoString sMusic(bCultTheme ? "mus_theme_cult" : "mus_theme_rep");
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
            sFileName.Format("HD0:STREAMMUSIC\%s", sMusic.CStr());
            g_pExoResMan->CacheResource(sFileName, RESTYPE_XBOX_STREAM);
            m_pMenuMusic->Play(sMusic, RESTYPE_XBOX_STREAM, FALSE, 1, TRUE);
        }
        else if (!m_pMenuMusic->IsPlaying())
        {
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
// PC 0x005F6440  Xbox 0x0001E110
void CClientExoAppInternal::StopMenuMusic()
{
    if (m_pMenuMusic != NULL)
    {
#ifdef _XBOX
        unsigned long nStart =
            (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() /
                            1000);
        m_pMenuMusic->FadeAndStop(500);
        do
        {
            g_pExoSound->Render();
        } while ((unsigned long)(g_pExoBase->m_pcExoTimers
                                     ->GetHighResolutionTimer() /
                                 1000) -
                     nStart <
                 500);
#else
        FadeAndStopStreamingSoundSource(m_pMenuMusic, 500);
#endif
        delete m_pMenuMusic;
        m_pMenuMusic = NULL;
    }
}
// PC 0x005F6480  Xbox 0x0001E1B0
void CClientExoAppInternal::StartLoadMusic()
{
#ifdef _XBOX
    if (m_pMenuMusic != NULL)
    {
        StopMenuMusic();
    }
#else
    StopMenuMusic();
#endif

    if (g_pExoSound != NULL && m_aMoveToModuleMovies.num == 0)
    {
        if (m_pLoadMusic == NULL)
        {
            if (m_sLoadMusic != "")
            {
                CExoString sFileName;
                sFileName.Format("HD0:STREAMMUSIC\\%s", m_sLoadMusic.CStr());
                {
                    g_pExoResMan->CacheResource(sFileName, RESTYPE_WAV);
                }

                m_pLoadMusic = new CExoStreamingSoundSource;
                m_pLoadMusic->SetLooping(TRUE);
                m_pLoadMusic->SetPriorityGroup(
                    CExoStreamingSoundSource::PRIORITY_GROUP_MUSIC);
#ifdef _XBOX
                m_pLoadMusic->Play(m_sLoadMusic, RESTYPE_WAV, FALSE, 1, TRUE);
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
// PC 0x005F6640  Xbox 0x00024FB0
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
        sName = pObject->AsSWCCreature()->GetStats()->GetFullName();
        return TRUE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        if (pObject->AsSWCPlaceable()->GetName() == "")
        {
            unsigned char nAppearance = pObject->AsSWCPlaceable()->m_nAppearance;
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
// PC 0x005F10F0  Xbox 0x0001DC40
CGameObject* CClientExoAppInternal::GetGameObject(OBJECT_ID oidObject)
{
    CGameObjectArray* pArray = m_pGameObjectArray;
    CGameObject* pGameObject = NULL;

    if (pArray->GetGameObject(oidObject, &pGameObject) ==
        CGameObjectArray::SUCCESS)
    {
        return pGameObject;
    }

    return NULL;
}

// Dead code: not in the PC executable
CSWCStore* CClientExoAppInternal::GetStoreByGameObjectID(OBJECT_ID nId)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(nId, &pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_STORE)
        {
            return pObject->AsSWCStore();
        }
        return NULL;
    }
    return NULL;
}

// PC 0x005F1130  Xbox 0x0001DC80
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

#ifndef _XBOX
void CClientExoAppInternal::QueryExitProgram()  // PC 0x005F6960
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
// PC 0x005F6B10  Xbox 0x000252D0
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
// PC 0x005F6B60  Xbox 0x00020CA0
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
                pCharacter->PlaySoundSetSound(7, 1);
            }
            else if (nRoll == 1)
            {
                pCharacter->PlaySoundSetSound(8, 1);
            }
            else
            {
                pCharacter->PlaySoundSetSound(9, 1);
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

static inline int ClientexoappinternalHiliteCount(CExoArrayList<CHostileHilite>* pList)
{
    return pList->num;
}
// PC 0x005F9C60  Xbox 0x00027910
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
                for (int i = 0; i < ClientexoappinternalHiliteCount(&m_aHostileHilites) && !bFound; i++)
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
                        nPathNumbers[i - 1] = AurAddDrawableSquare((float*)avSquare, AUR_DRAWABLE_COLOR_WHITE);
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
                    Vector vPoint1 = pPlaceable->m_cSurfaceMesh.GetUsePoint(0);
                    Vector vPoint2 = pPlaceable->m_cSurfaceMesh.GetUsePoint(0);
                }
                {
                    Vector vPoint1 = pPlaceable->m_cSurfaceMesh.GetUsePoint(1);
                    Vector vPoint2 = pPlaceable->m_cSurfaceMesh.GetUsePoint(1);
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
                        g_pRules->m_pSpellArray->GetSpell(i)->m_sLabel.CStr();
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
// PC 0x005FA5A0  Xbox 0x000282C0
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
                CLIENT_PASSIVE_SELECTION_RANGE, aForward, aNearest);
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
                    m_aNearestObjects[i].m_bInFront = aForward.Contains(aNearest[i]);
                    aNearest[i] = ServerToClientObjectId(aNearest[i]);
                    m_aNearestObjects[i].m_oidObject = aNearest[i];
                    m_aNearestObjects[i].m_nCanSee = CNearestStruct::CAN_SEE_UNKNOWN;
                    if (!bHostileCreature || bNoEnemy || bNoMine)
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
                        CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                            g_pAppManager->GetServerExoApp()->ClientToServerObjectId(m_nLastTarget));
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
#ifdef _XBOX
                                if (!GetPausedByCombat())
#else
                                if (!GetPausedByCombat() && m_nDelayedAutoPauseType == AUTO_PAUSE_TYPE_UNSET)
#endif
                                {
                                    if (pObject->AsSWCTrigger() != NULL && pObject->AsSWCTrigger()->m_bTrap)
                                    {
                                        bNoMine = TRUE;
#ifndef _XBOX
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
#endif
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
#ifndef _XBOX
                if (!m_bMineSighted || bMineVisible)
                {
                    m_bMineSighted = bMineVisible;
                    m_fMineSightedTime = CLIENT_SIGHTED_LINGER_TIME;
                }
                else if (m_fMineSightedTime < 0.0f)
                    m_bMineSighted = FALSE;
                else
                    m_fMineSightedTime -= fDeltaTime;
#endif

                if (bLastTargetFound)
                {
                    CGameObject* pObject = GetGameObject(m_nLastTarget);
                    if (pObject != NULL)
                    {
                        int nIndex = aNearest.IndexOf((OBJECT_ID)m_nLastTarget);
                        BOOL bCanSee;
                        if (nIndex != -1 &&
                            m_aNearestObjects[nIndex].m_nCanSee == CNearestStruct::CAN_SEE_UNKNOWN)
                            m_aNearestObjects[nIndex].m_nCanSee = pPlayer->CanSee(pObject->AsSWCObject());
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
// PC 0x005FB050  Xbox 0x00028B80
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
// PC 0x005FB3F0  Xbox 0x00028F00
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
// PC 0x005FB490  Xbox 0x00028FB0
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
// PC 0x005FB540  Xbox 0x00029070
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
// PC 0x005FB6E0  Xbox 0x0002A360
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
// PC 0x005FB960  Xbox 0x0002A5E0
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

#ifndef _XBOX
// PC 0x005FBBF0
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
// PC 0x005FBF50
BOOL CClientExoAppInternal::AddMovieToMovieQueue(const CExoString& sMovie,
                                                 int nFlags)
{
    m_aMovieQueueFlags.Add(nFlags);

    return AddMovieToExoArrayList(sMovie, m_aMovieQueue);
}
#endif
// PC 0x005FBFB0  Xbox 0x00048660
template <> inline CExoArrayList<CSWGuiInterfaceAction>::~CExoArrayList()
{
    delete[] element;
    element = NULL;
}
// PC 0x005FBFE0  Xbox 0x00026100
CClientExoAppInternal::CClientExoAppInternal()
{
    m_bStartMenuMusicOnMovieEnd = TRUE;
    m_bViewTriggers = TRUE;
#ifndef _XBOX
    m_bAllowHighMonitorFrequency = FALSE;
#endif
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
#ifndef _XBOX
    m_bMineSighted = FALSE;
#endif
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
    m_fLeftX = 0.0f;
    m_fLeftY = 0.0f;
    m_fRightX = 0.0f;
    m_fRightY = 0.0f;
#else
    m_nLeftX = 0;
    m_nLeftY = 0;
    m_nRightX = 0;
    m_nRightY = 0;
#endif
    m_nCameraScrollX = 0;
    m_nCameraScrollY = 0;
    m_bClientImeUI = FALSE;
    m_pImeUI = NULL;
    m_bScreenShot = FALSE;
    m_nScreenShot = 0;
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
#ifndef _XBOX
    m_fMineSightedTime = 0;
    m_nDelayedAutoPauseType = AUTO_PAUSE_TYPE_UNSET;
#endif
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
    m_nStoryHint = 0;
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
#endif
    m_bCharacterChangeInProgress = FALSE;
#ifndef _XBOX
    m_bCreditSequenceInProgress = FALSE;
    m_bEvilEndingHackInProgress = FALSE;
#endif
    m_nSoundPausedByCombat = 0;
#ifndef _XBOX
#endif
}
// PC 0x005FC6F0  Xbox 0x0002A920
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
void CClientExoAppInternal::DisplayMainMenu(BOOL bScanContent)  // PC 0x005FCA30  Xbox 0x0002ABE0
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
// Xbox 0x0002AEF0
void CClientExoAppInternal::DisplayStartScreen()
{
#ifdef _XBOX
    BOOL bSkipped = FALSE;

#endif
    if (m_pStartupPanel == NULL)
    {
        m_pStartupPanel = new CSWGuiStartScreen(m_pSWGuiManager);
    }

#ifdef _XBOX
    if (m_pLegalScreen != NULL)
    {
        ((CSWGuiLegalScreen*)m_pLegalScreen)->SetImage("");
        m_pSWGuiManager->RemovePanel(m_pLegalScreen);
        if (m_pLegalScreen != NULL)
        {
            delete m_pLegalScreen;
        }
        m_pLegalScreen = NULL;
        g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:LEGAL");
        g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:LEGALDX");
    }

    PlayMovie("sizzle2", bSkipped, TRUE, FALSE);
    if (!bSkipped)
    {
        m_pSWGuiManager->AddPanel(m_pStartupPanel,
                                  SWGUI_PANEL_FLAG_MODAL, TRUE);
        SetInputClass(INPUT_CLASS_GUI, TRUE);
        StartMenuMusic(TRUE, MENU_MUSIC_VOLUME, MENU_MUSIC_PRIORITY_GROUP);
    }
    else
    {
        DisplayMainMenu(TRUE);
    }
#else
    m_pSWGuiManager->AddPanel(m_pStartupPanel,
                              SWGUI_PANEL_FLAG_MODAL, TRUE);
    SetInputClass(INPUT_CLASS_GUI, TRUE);
    StartMenuMusic(TRUE, MENU_MUSIC_VOLUME, MENU_MUSIC_PRIORITY_GROUP);
#endif
}

// Dead code: not in the PC executable
void CClientExoAppInternal::HandleCDKeyPanelExit(int nResult)
{
}

// PC 0x00602C10  Xbox 0x00031540
inline CSWCJournal::~CSWCJournal()
{
}
// PC 0x00602C90  Xbox 0x00032D50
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
// PC 0x005FCBD0  Xbox 0x0002B130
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
void CClientExoAppInternal::AddQueuedAnim(const CExoString& sAnimation, unsigned short nAnimation,
                                          float fDuration, BOOL bLooping)
{
    CQueuedAnim* pAnim = new CQueuedAnim;
    pAnim->sAnimation = sAnimation;
    pAnim->nAnimation = nAnimation;
    pAnim->bLooping = bLooping;
    pAnim->fDuration = fDuration;
    m_lstPlayerAnimations.AddTail(pAnim);
}

// PC 0x005FCC90  Xbox 0x0002B1F0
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
// PC 0x005FCD10  Xbox 0x0002B270
void CClientExoAppInternal::AddFeedbackMessage(unsigned short nType,
                                               CSWCCMessageData* pMessageData,
                                               const CExoString& sMessage)
{
    OBJECT_ID oidObject;
    CExoString sObjectName;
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
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_ITEM_TEXT:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            int nTokenValue = pMessageData->GetInteger(0);
            g_pTlkTable->SetCustomToken(1, nTokenValue);
            sFeedback = g_pSWTlkTable->Fetch(0x5D7u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_FORCE_POINTS_REGAINED:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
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
                sObjectName = sFeedback = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
            oidObject = pMessageData->GetObjectID(0);
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pMessageData->GetInteger(0));
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
            sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
                sObjectName = GetGUIString(0);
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
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5C7u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CRITICAL_HITS_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5C8u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DEATH_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_FEAR_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5C9u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_HORRIFIED_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0xA623u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CAu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_PARALYSIS_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CBu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_NEGATIVE_LEVEL_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CCu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_MIND_SPELLS_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CDu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_POISON_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CEu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SNEAK_ATTACK_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5CFu, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SLEEP_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D0u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DAZED_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CONFUSED_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D1u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_STUN_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D2u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_BLINDNESS_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_DEAFNESS_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_CURSED_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_ENTANGLE_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0x5D3u, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SILENCE_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            sFeedback = g_pSWTlkTable->Fetch(0, NULL, 0, 0);
            break;
        }
        case CSWSCreature::FEEDBACK_SLOW_IMMUNITY:
        {
            oidObject = pMessageData->GetObjectID(0);
            if (GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = GetGUIString(0);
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
        pGuiInGame->AppendToMsgBuffer(sFeedback, 0x80, 0);
    }
FeedbackDone:
    delete pMessageData;
}
// PC 0x00602650  Xbox 0x00030D80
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
        Sleep(2);
        m_bEnableMouseAtEndOfLoadModuleMovie = TRUE;
        return TRUE;
    }

    return FALSE;
}
// PC 0x005F6C60  Xbox 0x00025310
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
void CClientExoAppInternal::HideLoadScreen(BOOL bFade)
{
#else
void CClientExoAppInternal::HideLoadScreen(BOOL bFade, BOOL bUpdateScreen)  // PC 0x005F6E20  Xbox 0x000254D0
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
        SetInputActive(TRUE, FALSE);
        StopLoadMusic();

#ifdef _XBOX
        if (!bFade)
#else
        if (!bFade && bUpdateScreen)
#endif
        {
            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
        }
    }
}

#ifdef _XBOX
// PC 0x006027A0  Xbox 0x00027200
BOOL CClientExoAppInternal::AddMoveToModuleMovie(const CExoString& sMovie)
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
        CExoFile* pFile = new CExoFile(sFileName, RESTYPE_XMV, "rb");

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
                    pFile = new CExoFile(sFileName, RESTYPE_XMV, "rb");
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
            sFileName = g_pExoBase->m_pcExoAliasList->ResolveFileName(sFileName, RESTYPE_XMV);
            m_aMoveToModuleMovies.AddUnique(sFileName);
            m_pClientOptions->SetMovieShown(sMovie, TRUE);
            return TRUE;
        }
    }
    return FALSE;
}
#else
BOOL CClientExoAppInternal::AddMoveToModuleMovie(const CExoString& sMovie)  // PC 0x006027A0  Xbox 0x00027200
{
    return AddMovieToExoArrayList(sMovie, m_aMoveToModuleMovies);
}
#endif
// PC 0x006027C0  Xbox 0x00031210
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
// PC 0x00602CF0  Xbox 0x00027580
int CClientExoAppInternal::PlayMovie(const CExoString& sMovie, int& nResult,
                                     BOOL bAnyButtonSkips, BOOL bNoMusic)
{

    m_PauseFlags.m_Bits.m_bAnyButtonSkipsMovie = bAnyButtonSkips;
    BOOL bPlayMusic = FALSE;

    if (!bNoMusic && sMovie.CompareNoCase("55"))
    {
        bPlayMusic = TRUE;
        if (m_pEvilEndingHackSound != NULL)
        {
            delete m_pEvilEndingHackSound;
            m_pEvilEndingHackSound = NULL;
        }

        m_pModule->GetArea()->GetAmbientSound()->StopSounds(TRUE);
        m_pGuiInGame->LoadAmbientTrackForDialog(CResRef());
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
        m_pEvilEndingHackSound = new CExoStreamingSoundSource;
        m_pEvilEndingHackSound->SetPriorityGroup(8);

#define XB7_MOVIE_VOLUME max(0.0f, g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume * 127.0f)
        m_pEvilEndingHackSound->SetVolume(
            (unsigned char)((XB7_MOVIE_VOLUME > 127.0f) ? 127.0f : XB7_MOVIE_VOLUME));
#undef XB7_MOVIE_VOLUME

        m_pEvilEndingHackSound->Play("evil_end", 11, TRUE, 1, TRUE);
        m_pGuiInGame->SetPlayCreditsMusic(FALSE);
    }

    if (!sMovie.CompareNoCase("XXX_PLAYMOVIEQUEUE") && !AddMoveToModuleMovie(sMovie))
    {
        return 0;
    }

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
        if (!bPlayMusic)
        {
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
        }
        m_pMoviePlayer->PlayMoviesAsync(m_aMoveToModuleMovies, bPlayMusic);
        m_pMoviePlayer->ShowFadePanel();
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
    if (!bPlayMusic)
    {
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    }
    m_pClientOptions->SetMovieShown(sMovie, TRUE);
    m_PauseFlags.m_Bits.m_bAnyButtonSkipsMovie = 0;
    return 1;
}

#else
int CClientExoAppInternal::PlayMovie(const CExoString& sMovie, int& nResult, BOOL bAnyButtonSkips,  // PC 0x00602CF0  Xbox 0x00027580
                                     BOOL bNoMusic)
{
    if (m_bMovieDisabled)
    {
        return 0;
    }

    if (!AddMovieToExoArrayList(sMovie, m_aMoveToModuleMovies))
    {
        return 0;
    }

    return PlayMoviesInExoArrayList(m_aMoveToModuleMovies, nResult, 1, 0, NULL);
}

#ifndef _XBOX
int CClientExoAppInternal::PlayMovieQueue(int nFlags)  // PC 0x00602D40
{
    if (m_aMovieQueue.Contains(".\\movies\\55.bik"))
    {
        SetEvilEndingHackInProgress(TRUE);
        HideMouse(CLIENT_MOUSE_HIDE_EVIL_ENDING);
    }

    int nMovie;
    int nResult = PlayMoviesInExoArrayList(m_aMovieQueue, nMovie, 0, nFlags,
                                           &m_aMovieQueueFlags);
    int& nMovies = m_aMovieQueue.num;
    nMovies = 0;
    m_aMovieQueueFlags.num = 0;

    return nResult;
}

// Dead code: not in the PC executable
void CClientExoAppInternal::HandleIntroDelete()
{
}
#endif
// PC 0x00602AF0
int CClientExoAppInternal::PlayMoviesInExoArrayList(
    CExoArrayList<CExoString>& lstMovies, int& nResult, int nWait, int nMode,
    CExoArrayList<int>* lstSkippable)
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
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
    HideMouse(8);
    ChangeResolutionForMovie();
    m_pMoviePlayer->ShowFadePanel();
    m_pMoviePlayer->PlayMoviesAsync(lstMovies, nMode, lstSkippable);
    Sleep(2);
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
// PC 0x005F6F20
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
// PC 0x005F7190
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
// PC 0x005F7200  Xbox 0x000257F0
void CClientExoAppInternal::RunDeathSequence()
{
    m_nGameOver = 1;
    m_bGameOverPending = TRUE;
    m_pSWGuiManager->HideAllPanels();
    m_pGuiInGame->m_pMessageBox->DisplayDeathMessage();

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
void CClientExoAppInternal::UpdateDeathSequence()  // PC 0x005F7330  Xbox 0x00030F10
{
    unsigned long nTime = (unsigned long)(
        g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    unsigned long nElapsed = nTime - m_nDeathSequenceLastTime;
    m_nDeathSequenceLastTime = nTime;

    if (m_nGameOver)
    {
        m_fDeathSequenceElapsed += nElapsed * 0.001f;
        float fElapsed = m_fDeathSequenceElapsed;
        float fScale = m_fDeathSequenceScale;
        float fSpeed = CLIENT_DEATH_SEQUENCE_MIN_SPEED;
        if (m_bGameOverPending)
        {
            m_bGameOverPending = FALSE;
            fScale = m_fDeathSequenceScale = (float)(-log(fElapsed / CLIENT_DEATH_SEQUENCE_DURATION) /
                (1.0 - CLIENT_DEATH_SEQUENCE_MIN_SPEED));
        }
        if (m_fDeathSequenceElapsed <= CLIENT_DEATH_SEQUENCE_DURATION)
        {
            fSpeed = -(float)log(fElapsed / CLIENT_DEATH_SEQUENCE_DURATION);
            fSpeed /= fScale;
            fSpeed += CLIENT_DEATH_SEQUENCE_MIN_SPEED;
        }
        SetGameSpeed(fSpeed);

        if ((!m_pGuiInGame->IsGlobalFading() || m_bEndGamePending) &&
            m_fEndGamePendingDelay <= 0.0f)
        {
            SetGameSpeed(1.0f);
            m_nGameOver = 0;
            m_bGameOverPending = TRUE;
            m_pGuiInGame->StopGlobalFade();
            m_bEndGamePending = TRUE;
            m_fEndGamePendingDelay = 0.0f;
            m_bShowEndGameDeathMessage = TRUE;
            CSWGuiPanel* pPanel = m_pGuiInGame->m_pMessageBox;
            g_pGuiMan->PopModalPanel();
            g_pGuiMan->RemovePanel(pPanel);
        }
    }
}
#endif
// PC 0x005F74B0  Xbox 0x00025920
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
void CClientExoAppInternal::UpdateRumble(float fDeltaTime)  // PC 0x005F7500  Xbox 0x00025970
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
void CClientExoAppInternal::UpdateHostileHilite(float fElapsedTime)  // PC 0x005F7640  Xbox 0x00025AD0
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
// PC 0x005F1180  Xbox 0x0001DCD0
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

// Dead code: not in the PC executable
CSWCModule* CClientExoAppInternal::GetModuleByGameObjectID(OBJECT_ID nId)
{
    CGameObject* pObject = NULL;

    if (m_pGameObjectArray->GetGameObject(nId, &pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_MODULE)
        {
            return pObject->AsSWCModule();
        }
        return NULL;
    }
    return NULL;
}

// PC 0x005F11D0  Xbox 0x0001DD20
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
// PC 0x005F1220  Xbox 0x0001DD70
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

inline BOOL CClientExoAppInternal::GetPlayerMovementInput()
{
    if (m_pPlayerControl == NULL)
    {
        return FALSE;
    }

    if (m_pPlayerControl->GetLeftRight() != 0.0f ||
        m_pPlayerControl->GetUpDown() != 0.0f)
    {
        return TRUE;
    }

    return FALSE;
}
// PC 0x005F1270  Xbox 0x0001DDC0
CSWCProjectile* CClientExoAppInternal::GetProjectileByGameObjectID(
    OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;
    if (m_pGameObjectArray->GetGameObject(oidObject, &pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PROJECTILE)
        return pObject->AsSWCProjectile();
    return NULL;
}
// PC 0x005F12C0  Xbox 0x0001DE10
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
// PC 0x005F1310  Xbox 0x0001DE60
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
// PC 0x005F1360  Xbox 0x0001DEB0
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
// PC 0x005F13B0  Xbox 0x0001DF00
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
// PC 0x005F1400  Xbox 0x0001DF50
void CClientExoAppInternal::ResetDriveAcceleration()
{
    if (m_pPlayerControl != NULL)
    {
        m_pPlayerControl->ResetDriveAcceleration();
    }
}
// PC 0x005F1410  Xbox 0x0001DF70
BOOL CClientExoAppInternal::InitializeInGameGUI()
{
    return m_pGuiInGame->Initialize();
}
// PC 0x005F1420  Xbox 0x0001DF80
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
// PC 0x005F1460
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
// PC 0x005F1490
int CClientExoAppInternal::SetDebugMode(int nDebugMode)
{
    m_nDebugMode = nDebugMode;
    return nDebugMode;
}

// Dead code: not in the PC executable
int CClientExoAppInternal::GetDebugMode()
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
int CClientExoAppInternal::SetTexturePack(unsigned char nTexturePack, BOOL bApplyNow)  // PC 0x005F14A0  Xbox 0x0001E000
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
BOOL CClientExoAppInternal::SetVideoMode(unsigned long nVideoMode,  // PC 0x005F1830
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
// PC 0x005F1A90  Xbox 0x0001E080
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
// PC 0x005F1B20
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
// PC 0x005F1B90  Xbox 0x0001E340
void CClientExoAppInternal::StopLoadMusic()
{
    if (m_pLoadMusic != NULL)
    {
        m_pLoadMusic->Stop();
        delete m_pLoadMusic;
        m_pLoadMusic = NULL;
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
    CSWCPlayer* pPlayer = m_lstPlayerList.GetHead();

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

#ifndef _XBOX
void CClientExoAppInternal::HandleExitGameButton(CSWGuiControl* pControl)  // PC 0x005F1BD0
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
// PC 0x005F1C20  Xbox 0x0001E600
void CClientExoAppInternal::InitializeClientOptions()
{
    CExoIni cIni;
    CExoString sValue;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Game Options",
                         "TooltipDelay Sec"))
    {
        if (sValue.AsINT() <= 0)
        {
            sValue.Format("1");
            cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Game Options",
                               "TooltipDelay Sec");
        }
    }
    else
    {
        cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Game Options",
                           "TooltipDelay Sec");
    }

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Graphics Options",
                         "EnableHardwareMouse"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetEnableHardwareMouseCursor(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetEnableHardwareMouseCursor(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Graphics Options",
                           "EnableHardwareMouse");
    }
}
#endif

#ifndef _XBOX
void CClientExoAppInternal::InitializeSoundOptions()  // PC 0x005F1F70  Xbox 0x000203B0
{
    CExoIni cIni;
    CExoString sSound;
    CExoString sValue;
    int nEAXMode = CExoSound::EAX_MODE_DEFAULT;
    BOOL bForceSoftware = FALSE;
    BOOL bSoundInit = FALSE;

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Sound Init"))
    {
        bSoundInit = sValue.AsINT();
    }
    sValue.Format("%d", 1);
    cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Sound Init");

    unsigned char n2DVoices = CExoSound::DEFAULT_2D_VOICES;
    unsigned char n3DVoices = CExoSound::DEFAULT_3D_VOICES;
    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Number 2D Voices"))
    {
        n2DVoices = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Number 3D Voices"))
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
        if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "EAX"))
        {
            nEAXMode = sValue.AsINT();
        }
        if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Force Software"))
        {
            bForceSoftware = sValue.AsINT();
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bForceSoftware = bForceSoftware;
        }
    }

    g_pExoSound = new CExoSound(n2DVoices, n3DVoices, nEAXMode, !bForceSoftware);

    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Environment Effects Nonstreaming"))
    {
        g_pExoSound->EnableNonStreamingEnvironmentEffects(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Environment Effects Streaming"))
    {
        g_pExoSound->EnableStreamingEnvironmentEffects(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "2D3D Bias"))
    {
        g_pExoSound->Set2D3DBias(sValue.AsFLOAT());
    }

    sValue.Format("%d", g_pExoSound->GetEAX());
    cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "EAX");
    g_pAppManager->GetClientExoApp()->GetClientOptions()->SetEAXMode((unsigned char)g_pExoSound->GetEAX());

    sValue.Format("%d", bForceSoftware);
    cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Force Software");
    sValue.Format("%.2f", g_pExoSound->Get2D3DBias());
    cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "2D3D Bias");
    sValue.Format("%d", g_pExoSound->GetNumber2DVoices());
    cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Number 2D Voices");
    sValue.Format("%d", g_pExoSound->GetNumber3DVoices());
    cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Number 3D Voices");
    sValue.Format("%d", 0);
    cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Sound Options", "Sound Init");
}
#endif
#ifndef _XBOX
void CClientExoAppInternal::TurnOffKeyboardModal()  // PC 0x005F2980  Xbox 0x00020BF0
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
void CClientExoAppInternal::ShutDownLoadGameLoadBar()  // PC 0x005F29F0  Xbox 0x00020C70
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
// PC 0x005F2A20  Xbox 0x00020DC0
void CClientExoAppInternal::TogglePartyFollow()
{
    CExoString sSoloModeScript("k_sup_solo");

    BOOL bSoloMode =
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bSoloMode;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pServer->GetPartyTable()->SetSoloMode(!bSoloMode, TRUE);
    g_pVirtualMachine->RunScript(&sSoloModeScript, OBJECT_INVALID, FALSE);
}

// Dead code: not in the PC executable
void CClientExoAppInternal::NextPartyFormation()
{
    m_pSWParty->SetFormation(CSWParty::FORMATION_NEXT);
}
// PC 0x005F2AC0  Xbox 0x00020E60
int CClientExoAppInternal::ServerToClientObjectId(OBJECT_ID oidServerObject)
{
    if (oidServerObject != OBJECT_INVALID)
    {
        return oidServerObject | 0x80000000;
    }

    return OBJECT_INVALID;
}
// PC 0x005F2AE0  Xbox 0x00020E80
BOOL CClientExoAppInternal::GetLoadScreenVisible()
{
    if (m_pGuiLoadScreen != NULL && m_pSWGuiManager != NULL)
    {
        return m_pSWGuiManager->PanelExists(m_pGuiLoadScreen);
    }

    return FALSE;
}
// PC 0x005F2B00  Xbox 0x00020EA0
CExoString& CClientExoAppInternal::SetPlayerCharacterName(
    const CExoString& sName)
{
    CExoString& sPlayerCharacterName = m_sPlayerCharacterName = sName;
    m_bPlayerCharacterNameSet = TRUE;

    return sPlayerCharacterName;
}
// PC 0x005F2B30  Xbox 0x00020ED0
CExoString& CClientExoAppInternal::GetPlayerCharacterName()
{
    m_bPlayerCharacterNameSet = FALSE;

    return m_sPlayerCharacterName;
}
// PC 0x005F2B50  Xbox 0x00020EF0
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
// PC 0x005F2BB0  Xbox 0x00020F50
int CClientExoAppInternal::SetPlayerCreature(OBJECT_ID oidCreature)
{
    m_nPlayerCreatureId = oidCreature;

    if (m_pSWParty != NULL)
    {
        return m_pSWParty->AddCharacter(oidCreature);
    }

    return oidCreature;
}
// PC 0x005F2BD0  Xbox 0x00020F70
BOOL CClientExoAppInternal::IsMoviePlaying()
{
    if (m_pMoviePlayer == NULL)
    {
        return FALSE;
    }

    return m_pMoviePlayer->IsMoviePlaying();
}
// PC 0x005F2BF0  Xbox 0x00020F90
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
// PC 0x005F2C60  Xbox 0x00021020
void CClientExoAppInternal::IndicateObject(CSWCObject* pObject, int nFlags)
{
    m_pGuiInGame->SetMainInterfaceTarget(
        pObject != NULL ? pObject->m_nId : OBJECT_INVALID, nFlags);
}
// PC 0x005F2C90  Xbox 0x00021060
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
// PC 0x005F2D00  Xbox 0x000210D0
BOOL CClientExoAppInternal::IsSoundPlayingInDialog()
{
    BOOL bPlaying = FALSE;

    if (m_pGuiInGame->m_bDialogSoundQueried)
    {
        OBJECT_ID oidSoundObject = m_pGuiInGame->m_oidDialogSoundObject;
        CGameObjectArray* pObjectArray = m_pGameObjectArray;
        CGameObject* pGameObject = NULL;

        CSWCObject* pObject = NULL;
        if (pObjectArray->GetGameObject(oidSoundObject, &pGameObject) ==
                CGameObjectArray::SUCCESS && pGameObject != NULL)
        {
            pObject = pGameObject->AsSWCObject();
        }

        if (pObject != NULL && m_pGuiInGame->m_pDialogSound != NULL)
        {
            bPlaying = m_pGuiInGame->m_pDialogSound->IsPlaying();
        }
    }
    else
    {
        m_pGuiInGame->m_bDialogSoundQueried = TRUE;
        bPlaying = TRUE;
    }

    return bPlaying;
}
// PC 0x005F2D80  Xbox 0x00021150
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
// PC 0x005F2DF0  Xbox 0x000211C0
BOOL CClientExoAppInternal::GetPausedByCombat()
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();

    if (pServerExoApp != NULL)
    {
        return pServerExoApp->GetPauseState(PAUSE_STATE_COMBAT);
    }

    return FALSE;
}

// Dead code: not in the PC executable
BOOL CClientExoAppInternal::AdmitNetworkAddress(unsigned long nProtocol, const CExoString& sAddress)
{
    return TRUE;
}

// PC 0x005F2E10  Xbox 0x000211E0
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
// PC 0x005F2ED0  Xbox 0x00021290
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
// PC 0x005F2F00
BOOL CClientExoAppInternal::SetGameOver(BOOL bGameOver)
{
    m_nGameOver = bGameOver;
    m_bGameOverPending = TRUE;

    return bGameOver;
}
// PC 0x005F2F20  Xbox 0x000212C0
void CClientExoAppInternal::HurryDeathSequence()
{
    Vector vZero;

    m_pGuiInGame->StartGlobalFade(FALSE, 0.0f, 0.5f, vZero);
}
// PC 0x005F2F60  Xbox 0x00021300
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
// PC 0x005F2FE0  Xbox 0x00021380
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
// PC 0x005F3030  Xbox 0x000213D0
void CClientExoAppInternal::SetCanSendDialog(BOOL bCanSend)
{
    m_bCanSendDialog = bCanSend;
    m_nCanSendDialogTime =
        (int)((__int64)g_pAppManager->m_pClientExoApp->m_pcExoAppInternal
                  ->m_pPauseTimer->GetSnapshotTime() /
              1000);
}
// PC 0x005F3070  Xbox 0x00021410
BOOL CClientExoAppInternal::GetCanSendDialog(
    OBJECT_ID oidSpeaker, OBJECT_ID oidListener, CSWSDialog* pDialog)
{
    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidListener);
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, 1);
    }
    pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidSpeaker);
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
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
// PC 0x005F32E0  Xbox 0x00021600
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
// PC 0x005F33F0  Xbox 0x00021710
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
// PC 0x005F3480  Xbox 0x000217A0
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
#ifndef _XBOX
// PC 0x005F3650  Xbox 0x00021970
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
#endif
void CClientExoAppInternal::SetLoadScreenHint(unsigned long nHint)  // PC 0x005F37F0  Xbox 0x00021A50
{
    if (m_pGuiLoadScreen != NULL)
    {
        m_pGuiLoadScreen->SetHint(nHint);
    }
}
// Dead code: not in the PC executable
unsigned long CClientExoAppInternal::GetLoadScreenHint()
{
    if (m_pGuiLoadScreen != NULL)
    {
        return m_pGuiLoadScreen->m_nHintStrRef;
    }
    return 0;
}
// PC 0x005F3810  Xbox 0x00021A90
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
// PC 0x005F3950  Xbox 0x00021BC0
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
// PC 0x005F3A80  Xbox 0x00021CF0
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
// PC 0x005F3AD0  Xbox 0x00021D40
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
// PC 0x005F3F10  Xbox 0x000220F0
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
#ifdef _XBOX
                m_fEnemyAutoPauseTimer = 1.0f;
                m_fEnemyAutoPauseDelay = 0.0f;
#else
                m_fEnemyAutoPauseDelay = 0.0f;
                m_fEnemyAutoPauseTimer = 1.0f;
                m_nDelayedAutoPauseType = nPauseType;
#endif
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
// PC 0x005F7710  Xbox 0x00025BA0
void CClientExoAppInternal::EnableVideoEffect(int nEffect)
{
    BOOL bReadEntry;
    float fSaturation = 0.0f;
    Vector vModulation;
    int nEnableSaturation = 0;
    int nEnableScanNoise = 0;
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
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationRed",
                                             &vModulation.m_fX);
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationGreen",
                                             &vModulation.m_fY);
                pVideoEffects->GetFLOATEntry(nEffect, "ModulationBlue",
                                             &vModulation.m_fZ);
                pVideoEffects->GetFLOATEntry(nEffect, "Saturation",
                                             &fSaturation);
                AurEnableSaturation();
                AurSetSaturationParams(vModulation, fSaturation);
            }
        }
    }
}
// PC 0x005F40E0  Xbox 0x00022290
void CClientExoAppInternal::DisableVideoEffect()
{
    m_nVideoEffect = -2;
    AurDisableSaturation();
    AurDisableScanNoise();
}
// PC 0x005F4100  Xbox 0x000222B0
void CClientExoAppInternal::DelayNextEnemyAutoPause()
{
    if (m_fEnemyAutoPauseTimer <= 0.0f)
    {
        m_fEnemyAutoPauseDelay = 5.0f;
    }
}
// PC 0x005F4120  Xbox 0x000222D0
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

void CClientExoAppInternal::AddDownloadedResources()  // PC 0x005F4180  Xbox 0x00022330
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
// PC 0x005F4460  Xbox 0x00022620
void CClientExoAppInternal::PlayerFlourishWeapons()
{
    GetPlayerCreature()->ComputeWeaponOverlays(FALSE, TRUE);

    CSWSCreature* pServerCreature = GetPlayerCreature()->GetServerCreature();

    if (pServerCreature != NULL && !pServerCreature->GetDead() &&
        !pServerCreature->GetDeadTemp())
    {
        unsigned char nWieldClass =
            pServerCreature->GetClientCreature()->GetAnimationBase()
                ->m_nWieldClass;

        if (nWieldClass < 2 || nWieldClass > 4)
        {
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
}

#ifdef _XBOX
// PC 0x005F46F0  Xbox 0x000228C0
int CClientExoAppInternal::SaveOptions()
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
// PC 0x005F4710  Xbox 0x00022B80
int CClientExoAppInternal::LoadOptions()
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
int CClientExoAppInternal::SaveOptions()  // PC 0x005F46F0  Xbox 0x000228C0
{
    CClientOptions* pClientOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();

    return pClientOptions->SaveOptions();
}
// PC 0x005F4710  Xbox 0x00022B80
int CClientExoAppInternal::LoadOptions()
{
    CClientExoApp* pClientExoApp;

    if (!m_pClientOptions->LoadOptions())
    {
        m_pClientOptions->SetDefaultOptions();
    }

    pClientExoApp = g_pAppManager->GetClientExoApp();

    g_pAurora->ResetGammaRamp(
        pClientExoApp->GetClientOptions()->GetGammaSetting(), FALSE);

    return 1;
}
#endif
// PC 0x005F7960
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
            pCharacter = m_pSWParty->GetPlayerCharacter();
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

// Dead code: not in the PC executable
void CClientExoAppInternal::DestroyMainMenuPanel()
{
}

// PC 0x005F7B20  Xbox 0x00025E00
void CClientExoAppInternal::UpdateLoadingScreenHint()
{
    if (g_pAppManager->GetServerExoApp() != NULL &&
        g_pAppManager->GetServerExoApp()->m_pcExoAppInternal != NULL &&
        m_pGuiLoadScreen != NULL && m_pGuiLoadScreen->m_nHintStrRef != 0)
    {
        unsigned long nTime = g_pExoBase->m_pcExoTimers->GetLowResolutionTimer();
        unsigned long nElapsed = nTime - m_nLoadScreenStartTime;
        m_nLoadScreenStartTime = nTime;
        nTime = m_nLoadScreenHintUpdateTimer;
        m_nLoadScreenHintUpdateTimer = nTime + nElapsed;
        if (m_nLoadScreenHintUpdateTimer >= LOAD_SCREEN_HINT_INTERVAL)
        {
            m_nLoadScreenHintUpdateTimer = 0;
            CExoString sModule("");
            SetLoadScreenHint(GetNextLoadScreenHintSTRREF(sModule,
                                                        LOAD_SCREEN_HINT_STORY));
        }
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
// PC 0x005F4760  Xbox 0x00023070
int CClientExoAppInternal::GetNextLoadScreenHintSTRREF(
    const CExoString& sModule, unsigned char nHintType)
{
    int nStrRef = 0;
    int nHint = 0;
    C2DA* pHints = new C2DA("loadscreenhints", FALSE);
    if (pHints == NULL)
        return 0;
    if (!pHints->Load2DArray())
    {
        delete pHints;
        return 0;
    }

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
        if (g_pAppManager->GetServerExoApp() != NULL &&
            g_pAppManager->GetServerExoApp()->m_pcExoAppInternal != NULL)
            bStoryHint = g_pAppManager->GetServerExoApp()->GetModulePreviouslyVisited(sModule);
        break;
    }
    if (bStoryHint)
    {
        if (pHints->GetINTEntry(m_nStoryHint, "StoryHint", &nHint))
        {
            nStrRef = nHint;
            m_nStoryHint++;
        }
        else
        {
            m_nStoryHint = 0;
            if (pHints->GetINTEntry(m_nStoryHint, "StoryHint", &nHint))
            {
                nStrRef = nHint;
                m_nStoryHint++;
            }
        }
    }
    else
    {
        if (pHints->GetINTEntry(m_nGamePlayHint, "GamePlayHint", &nHint))
        {
            nStrRef = nHint;
            m_nGamePlayHint++;
        }
        else
        {
            m_nGamePlayHint = 0;
            if (pHints->GetINTEntry(m_nGamePlayHint, "GamePlayHint", &nHint))
            {
                nStrRef = nHint;
                m_nGamePlayHint++;
            }
        }
    }

    pHints->Unload2DArray();
    delete pHints;
    return nStrRef;
}
// PC 0x005F49B0
void CClientExoAppInternal::SetMouseMode(unsigned char nMode)
{
    HideMouse(4);
#ifndef _XBOX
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

    ShowMouse(4);
}
// PC 0x005F4A00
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
// PC 0x005F4A20  Xbox 0x00023470
void CClientExoAppInternal::SetLastTarget(OBJECT_ID oidObject, BOOL bChanged)
{
    m_PauseFlags.m_Bits.m_bLastTargetChanged =
        (m_nLastTarget == oidObject) ? 0 : bChanged;
    m_nLastTarget = oidObject;
}
// Dead code: not in the PC executable
void CClientExoAppInternal::SetRunScript(const CExoString& sScript)
{
    m_bRunScript = TRUE;
    m_sRunScript = sScript;
}
// PC 0x005F4A60  Xbox 0x000234B0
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
// PC 0x005F4AE0  Xbox 0x00023530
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
// PC 0x005F4B50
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
void CClientExoAppInternal::SetToolTipInstantMode(BOOL bInstant)  // PC 0x005F4BE0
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
// PC 0x005F4C50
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
#ifndef _XBOX
void CClientExoAppInternal::StartCreditSequence(const Vector& vColor,  // PC 0x005F4C60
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
// PC 0x005F4D50
void CClientExoAppInternal::StopCreditSequence()
{
    m_bCreditSequenceInProgress = FALSE;
}
#endif
void CClientExoAppInternal::PlayCharacterSelectSound(CSWCCreature* pCreature)  // PC 0x005F4D60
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
// PC 0x005F4DB0
void CClientExoAppInternal::EnableMouseAtEndOfLoadModuleMovie()
{
    if (m_pMoviePlayer == NULL || !m_pMoviePlayer->IsMoviePlaying())
    {
        if (m_bEnableMouseAtEndOfLoadModuleMovie)
        {
            m_bEnableMouseAtEndOfLoadModuleMovie = FALSE;
            ShowMouse(8);
        }
    }
}
// PC 0x005F4DF0
CExoString CClientExoAppInternal::GetDisplayCharacterForKey(int nKey)
{
#ifndef _XBOX
    if (nKey >= CExoInput::KEYBOARD_START &&
        nKey < CExoInput::JOYSTICK_START)
    {
        return g_pExoInput->GetDisplayCharacterForKey(nKey);
    }
#endif
    return g_pTlkTable->GetSimpleString(0xBC10);
}
#ifndef _XBOX
void CClientExoAppInternal::SetEvilEndingHackInProgress(BOOL bInProgress)  // PC 0x005F4E50
{
    m_bEvilEndingHackInProgress = bInProgress;

    if (!bInProgress && m_pEvilEndingHackSound != NULL)
    {
        m_pEvilEndingHackSound->Stop();
        delete m_pEvilEndingHackSound;
        m_pEvilEndingHackSound = NULL;
    }
}
#endif
void CClientExoAppInternal::RestoreMousePositionTo(int nX, int nY)  // PC 0x005F4EA0
{
    m_nMouseX = nX;
    m_nMouseY = nY;
}
// PC 0x005F4EC0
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

#ifndef _XBOX
void CClientExoAppInternal::BeginIntro()  // PC 0x00602DC0
{
    if (!m_bSkipIntro)
    {
        AddMovieToMovieQueue("leclogo", 1);
        AddMovieToMovieQueue("biologo", 1);
        AddMovieToMovieQueue("legal", 1);
        PlayMovieQueue(1);
    }
}
#endif

const unsigned long LEGAL_SCREEN_MIN_SHOW_TIME = 3000;
// Dead code: not in the PC executable
void ShowLegalScreen(CSWGuiManager* pGuiManager, const CResRef& cImage)
{
    CSWGuiLegalScreen* pLegalScreen = new CSWGuiLegalScreen(pGuiManager, LEGAL_SCREEN_MIN_SHOW_TIME);
    pLegalScreen->SetImage(cImage);
    pLegalScreen->SetImage(CResRef());
    delete pLegalScreen;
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

inline CSWGuiMainInterface* CGuiInGame::GetMainInterface()
{
    return m_pMainInterface;
}

inline CClientOptions* CClientExoAppInternal::GetClientOptions()
{
    return m_pClientOptions;
}
#ifndef _XBOX
BOOL CClientExoAppInternal::MainLoop()  // PC 0x00602EB0  Xbox 0x00032DB0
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
            if (IsMoviePlaying() ||
                g_bRenderWindowActive)
                HideLoadScreen(TRUE, TRUE);
            if (IsMoviePlaying() == TRUE)
                WaitForMovie(1);
            else
                m_aMoveToModuleMovies.RemoveAll(FALSE);
            if (!m_pModule->GetMiniGame())
                ShowMouse(MOUSE_HIDE_MINIGAME);
            RestoreResolutionFromMovie();
            m_pMoviePlayer->HideFadePanel();
#endif
            if (g_bRenderWindowActive)
            {
#ifdef _XBOX
                HideLoadScreen(TRUE);
#else
                HideLoadScreen(TRUE, TRUE);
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
                if (m_nInputClass == INPUT_CLASS_MINIGAME && GetPlayerCreature() != NULL)
                {
                    GetPlayerCreature()->AttachToScene(NULL);
                    m_oidReattachedCreature = GetPlayerCreature()->GetId();
                    SetPlayerCreature(OBJECT_INVALID);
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
            UpdateScreen(1.0f / 30.0f, FALSE, TRUE);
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
            if (m_pSWGuiManager->PanelExists(m_pGuiInGame->m_pMessageBox) ||
                !m_bShowEndGameDeathMessage)
                m_fEndGamePendingDelay -= DeltaT;
            else
            {
                CGuiInGame* pGui = m_pGuiInGame;
                pGui->m_pMessageBox->DisplayDeathMessage();
            }
        }
        else if (!m_nGameOver)
        {
#ifndef _XBOX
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
                            (pAnimation->sAnimation.GetLength() > 0 ? pAnimation->sAnimation : sAnimation).CStr();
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
    UpdateHostileHilite((__int64)g_pAppManager->GetClientExoApp()->GetExoAppInternal()->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f);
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
    m_pSWGuiManager->SetGuiScale(DeltaT);
    DeltaT = (__int64)g_pAppManager->GetClientExoApp()->GetExoAppInternal()->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f;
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
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_GuiUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    UpdateRumble(DeltaT);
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
#ifndef _XBOX
        bool bShowGui = GetClientOptions()->m_bGUIsInScreenShot || m_pSWGuiManager->m_nCountedPanels != 0;
#endif
#ifndef _XBOX
        AurSnapshot(m_szScreenShot, bShowGui);
#endif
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
#ifndef _XBOX
    if (!g_sErrorString.IsEmpty())
    {
        CExoFile cErrorFile("HD0:FILEERROR", 14, "a");
        if (cErrorFile.FileOpened())
        {
            if (cErrorFile.GetSize() == 0)
            {
                cErrorFile.Write("Star Wars Knights of the Old Republic Patch 2 Error Logging File\n");
                cErrorFile.Write("This file has been generated to help provide information on read/write irregularities\n");
            }
            char szDate[9];
            _strdate(szDate);
            g_sErrorString.Format("\n%s\n%s", szDate, g_sErrorString.CStr());
            cErrorFile.Write(g_sErrorString);
            g_sErrorString = "";
        }
        else
            g_sErrorString.Format("%sERROR - Failed to open error file\n");
    }
#endif
    return m_bExitGame && m_bExitGamePending;
}
#endif
// Dead code: not in the PC executable
void CClientExoAppInternal::DestroyQuestJournal()
{
    if (m_pQuestJournal != NULL)
    {
        delete m_pQuestJournal;
        m_pQuestJournal = NULL;
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
const char* playcredits(char* sCommand)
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
// Xbox 0x00022E90
BOOL CClientExoAppInternal::ChangeCharacterToNextLivingPartyMember(
    BOOL bCheckDead, BOOL bPlaySound)
{
    OBJECT_ID oidPlayerCreature =
        g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                              ->GetClientObjectByObjectId(oidPlayerCreature);
    BOOL bFoundLiving = FALSE;
    if (pPlayer != NULL)
    {
        if (bCheckDead)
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
// Xbox 0x000255B0
int CClientExoAppInternal::WaitForMovie()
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
            Sleep(2);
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
                        m_pMoviePlayer->CancelMovie();
                        while (m_pMoviePlayer->IsMoviePlaying())
                        {
                            Sleep(2);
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

inline void XboxSetGuiManagerSize(CSWGuiManager* pManager, int nWidth, int nHeight)
{
    pManager->m_nWidth = nWidth;
    pManager->m_nHeight = nHeight;
}
// Xbox 0x000315C0
void CClientExoAppInternal::StartServices(BOOL bPlayLoadMusic,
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

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options",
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

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Game Options",
                          "EnableReleaseLogging"))
        g_pExoBase->m_pcExoDebug->SetEnabled(sValue.AsINT() != 0);
    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Game Options",
                          "ExtendedResourceTracking"))
        g_bExtendedResourceTracking = sValue.AsINT() > 0;
    else
        g_bExtendedResourceTracking = false;
    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Game Options",
                          "LegalDisplayMinimum"))
        nLegalDisplayMinimum = sValue.AsINT();
    g_pExoBase->m_pcExoDebug->OpenLogFiles("swc");

    g_pExoResMan->AddResourceDirectory("TEMPCLIENT:");
    g_pExoResMan->AddResourceDirectory("OVERRIDE:");
    g_pExoResMan->AddResourceDirectory("ERRORTEX:");
    g_pSWTlkTable = new CSWTlkTable;
    g_pTlkTable = g_pSWTlkTable;
    if (bPlayLoadMusic)
        MountDownloadedContent(FALSE, FALSE);
    g_pExoResMan->CacheResource("HD0:DATAXBOX\\items", RESTYPE_BIF);
    g_pExoResMan->CacheResource("HD0:DATAXBOX\\scripts", RESTYPE_BIF);
    g_pExoResMan->CacheResource("HD0:DATAXBOX\\gui", RESTYPE_BIF);
    g_pExoResMan->AddResourceDirectory("RIMSXBOX:");
    if (g_pExoResMan->Exists("SUBGLOBAL", RESTYPE_RIM))
        g_pExoResMan->AddResourceImageFile("RIMSXBOX:SUBGLOBAL");
    if (g_pExoResMan->Exists("SUBGLOBAL", RESTYPE_RIM))
        g_pExoResMan->AddResourceImageFile("RIMSXBOX:SUBGLOBALDX");
    g_pAuroraInterface = new CAuroraInterface;
    g_pExoResMan->AddResourceDirectory("SERVERVAULT:");
    g_pExoResMan->AddResourceDirectory("PORTRAITS:");
    g_pExoResMan->AddEncapsulatedResourceFile("OVERRIDE:textures", 1);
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
    XboxSetGuiManagerSize(m_pSWGuiManager, g_nScreenWidth, g_nScreenHeight);
    if (!bPlayLoadMusic)
    {
        if (g_pExoResMan->Exists("LEGAL", RESTYPE_RIM))
            g_pExoResMan->AddResourceImageFile("RIMSXBOX:LEGAL");
        if (g_pExoResMan->Exists("LEGALDX", RESTYPE_RIM))
            g_pExoResMan->AddResourceImageFile("RIMSXBOX:LEGALDX");
        m_pLegalScreen = new CSWGuiLegalScreen(m_pSWGuiManager, nLegalDisplayMinimum);
        m_pSWGuiManager->AddPanel(m_pLegalScreen, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        ((CSWGuiLegalScreen*)m_pLegalScreen)->SetImage("leclogo");
    }
    InitializeMoviePlayer();
    sFileName = g_pExoResMan->CacheResource("HD0:DIALOG", RESTYPE_TLK);
    if (!g_pTlkTable->OpenFile(sFileName))
        g_pExoResMan->ReportMissingFile("dialog", RESTYPE_TLK, TRUE);
    g_pExoResMan->AddFixedKeyTableFile("HD0:CHITIN");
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
            {
                m_pGuiLoadScreen->Draw(1.0f / 30.0f);
                UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
            }
        }
        PlayLoadModuleMovies();
    }
    g_pExoResMan->AddResourceDirectory("HD0:MOVIES");
    g_pExoResMan->AddResourceDirectory("HD0:STREAMWAVES");
    g_pExoResMan->AddResourceDirectory("HD0:STREAMMUSIC");
    if (sLoadScreen == "" && sModule != "")
    {
        SetLoadBarProgress(20, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    if (m_bMinGlobalRim == TRUE)
    {
        if (g_pExoResMan->Exists("MINIGLOBAL", RESTYPE_RIM))
        {
            sFileName = g_pExoResMan->CacheResource("RIMSXBOX:MINIGLOBAL", RESTYPE_RIM);
            g_pExoResMan->AddResourceImageFile(sFileName);
        }
        if (g_pExoResMan->Exists("MINIGLOBALDX", RESTYPE_RIM))
        {
            sFileName = g_pExoResMan->CacheResource("RIMSXBOX:MINIGLOBALDX", RESTYPE_RIM);
            g_pExoResMan->AddResourceImageFile(sFileName);
        }
    }
    else
    {
        if (g_pExoResMan->Exists("GLOBAL", RESTYPE_RIM))
        {
            sFileName = g_pExoResMan->CacheResource("RIMSXBOX:GLOBAL", RESTYPE_RIM);
            g_pExoResMan->AddResourceImageFile(sFileName);
        }
        if (!bPlayLoadMusic)
            ((CSWGuiLegalScreen*)m_pLegalScreen)->SetImage("biowarelogo");
        if (g_pExoResMan->Exists("GLOBALDX", RESTYPE_RIM))
        {
            sFileName = g_pExoResMan->CacheResource("RIMSXBOX:GLOBALDX", RESTYPE_RIM);
            g_pExoResMan->AddResourceImageFile(sFileName);
        }
    }
    if (sLoadScreen == "" && sModule != "")
    {
        SetLoadBarProgress(30, TRUE);
        UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
    }
    InitializeSoundOptions();
    if (sLoadScreen == "" && sModule != "")
    {
        SetLoadBarProgress(40, TRUE);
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
        BOOL bTexturePack = cIni.ReadIniEntry(sValue, "d:\\swkotor.ini",
                                            "Display Options", "TexturePack");
        int nTexturePack = sValue.AsINT();
        if (bTexturePack && nTexturePack < 4)
            SetTexturePack(nTexturePack, FALSE);
        else
            SetTexturePack(3, TRUE);
        AddPatchFiles(FALSE);

        BOOL bFullScreen;
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options", "FullScreen"))
            bFullScreen = sValue.AsINT();
        else
        {
            bFullScreen = FALSE;
            sValue.Format("%d", bFullScreen);
            cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Display Options", "FullScreen");
        }
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options", "Disable Movies"))
            m_bMovieDisabled = sValue.AsINT();
        else
            m_bMovieDisabled = FALSE;
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Display Options",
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
                    SetLoadBarProgress(90, TRUE);
                else
                {
                    unsigned char nLoadStep = m_aLoadSteps[0];
                    SetLoadBarProgress(nLoadStep, TRUE);
                }
                UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
            }
        }
    }

}
// PC 0x005EEB10  Xbox 0x0001CCD0
void CClientExoAppInternal::SetEventDescriptions()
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
    g_pExoInput->AddEvent(INPUT_EVENT_RESTORE_CAMERA, INPUT_CONTEXT_PC);
    g_pExoInput->AddEvent(INPUT_EVENT_RESTORE_CAMERA, INPUT_CONTEXT_MINIGAME);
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
// PC 0x005F14A0  Xbox 0x0001E000
int CClientExoAppInternal::SetTexturePack(unsigned char nTexturePack, BOOL bApplyNow)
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
// Xbox 0x0001E380
BOOL CClientExoAppInternal::AddPatchFiles(BOOL bRemoveFirst)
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
// PC 0x005F1C20  Xbox 0x0001E600
void CClientExoAppInternal::InitializeClientOptions()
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

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "AntiAliasing Mode"))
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
            cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "AntiAliasing Mode");
        }
    }
    else
    {
        m_pClientOptions->SetAntiAlias(0);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "AntiAliasing Mode");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "Enable VSync"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetVSyncEnabled(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetVSyncEnabled(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "Enable VSync");
    }

    if (m_pClientOptions->GetShinyWaterAvailable())
    {
        if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "ShinyWater"))
        {
            CClientOptions* pClientOptions = m_pClientOptions;
            pClientOptions->SetEnableShinyWater(sValue.AsINT() != 0);
        }
        else
        {
            m_pClientOptions->SetEnableShinyWater(FALSE);
            sValue.Format("%d", 0);
            cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "ShinyWater");
        }
    }
    else
    {
        m_pClientOptions->SetEnableShinyWater(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "ShinyWater");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "NumShadowCastingLights"))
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
            cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "NumShadowCastingLights");
        }
    }
    else
    {
        m_pClientOptions->SetNumShadowLights(3);
        sValue.Format("%d", 3);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "NumShadowCastingLights");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "EnableVisualEffectsHigh"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetVisualEffectsHigh((sValue.AsINT() != 0));
    }
    else
    {
        m_pClientOptions->SetVisualEffectsHigh(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "EnableVisualEffectsHigh");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "Enable Truform"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetTruform(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetTruform(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "Enable Truform");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "Enable AnisotropicFiltering"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetAnisotropicFiltering(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetAnisotropicFiltering(FALSE);
        sValue.Format("%d", 0);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "Enable AnisotropicFiltering");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "CreatureWindSetting"))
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
            cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "CreatureWindSetting");
            break;
        }
        m_pClientOptions->SetCreatureWindMode(nWind);
    }
    else
    {
        m_pClientOptions->SetCreatureWindMode(CClientOptions::WIND_PLAYER);
        sValue.Format("%d", CClientOptions::WIND_PLAYER);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "CreatureWindSetting");
    }

    if (!cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Profile", "ShowMessageOfTheDay"))
    {
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Profile", "ShowMessageOfTheDay");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "Enable ScreenEdgeCameraTurn"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetScreenEdgeCameraTurn((sValue.AsINT() != 0));
    }
    else
    {
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swplayer.ini", "Control Options", "Enable ScreenEdgeCameraTurn");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "EnableGrass"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetEnableGrass(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetEnableGrass(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "EnableGrass");
    }

    if (cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "EnableFastGrass"))
    {
        CClientOptions* pClientOptions = m_pClientOptions;
        pClientOptions->SetEnableFastGrass(sValue.AsINT() != 0);
    }
    else
    {
        m_pClientOptions->SetEnableFastGrass(TRUE);
        sValue.Format("%d", 1);
        cIni.WriteIniEntry(sValue, "d:\\swkotor.ini", "Video Options", "EnableFastGrass");
    }
}

#include "aurconsole.h"
#include "LaunchData.h"
#define KOTOR_XBOX_TITLE_ID 0x4c410003
#define CONTENT_SIGNATURE_SIZE 20
#define STRREF_CHECKING_CONTENT 47939
ConsoleFunc ConVg_bAcceptCorruptDownloads("g_bAcceptCorruptDownloads", &g_bAcceptCorruptDownloads);
void CClientExoAppInternal::MountDownloadedContent(BOOL bRemove, BOOL bShowProgress)  // Xbox 0x00029210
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

    BOOL bLocal = cIni.ReadIniEntry(sValue, "d:\\swkotor.ini", "Game Options", "UseLocalContent");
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
                                for (nDirectory = 0; nDirectory < lstDirectories.num; nDirectory++)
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
                                        nFailed = XLocateSignatureByIndex(hSignatures, nVerified, &pExtraSignature,
                                                                          &nExtraSignatureSize);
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
                                    if (bShowProgress)
                                    {
                                        CExoString sResourceName;
                                        CExoString sTlkAlias;
                                        int nContentPkg = sDirectory.Right(1).AsINT();
                                        sResourceName.Format("live%d", nContentPkg);
                                        if (g_pExoResMan->Exists(sResourceName, RESTYPE_TLK))
                                        {
                                            sTlkAlias.Format("LIVE%d:live%d", nContentPkg, nContentPkg);
                                            g_pTlkTable->AddFile(sTlkAlias, nContentPkg);
                                        }
                                    }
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
                    m_aLiveContentNames[nPackage].m_bCorrupt = bCorrupt;
                    m_aLiveContentNames[nPackage].m_bExists = TRUE;
                    szName[nOut] = 0;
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
                HideLoadScreen(TRUE);
            }
        }
    }
}

#define XBOX_DEFAULT_SOUND_VOICES 64
void CClientExoAppInternal::InitializeSoundOptions()  // PC 0x005F1F70  Xbox 0x000203B0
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

    if (cIni.ReadIniEntry(s2DVoices, "d:\\swkotor.ini", "Sound Options", "Number 2D Voices"))
        n2DVoices = s2DVoices.AsINT();
    if (cIni.ReadIniEntry(s3DVoices, "d:\\swkotor.ini", "Sound Options", "Number 3D Voices"))
        n3DVoices = s3DVoices.AsINT();

    BOOL bProvider = cIni.ReadIniEntry(sProvider, "d:\\swkotor.ini", "Sound Options", "3D Provider");
    if (bProvider)
        g_pExoSound = new CExoSound(n2DVoices, n3DVoices, sProvider);
    else
        g_pExoSound = new CExoSound(n2DVoices, n3DVoices, "DirectSound3D Hardware Support");

    if (cIni.ReadIniEntry(sVolume, "d:\\swkotor.ini", "Sound Options", "Voice Volume"))
        g_pExoSound->SetDialogVolume(sVolume.AsFLOAT());
    if (cIni.ReadIniEntry(sVolume, "d:\\swkotor.ini", "Sound Options", "Music Volume"))
        g_pExoSound->SetMusicVolume(sVolume.AsFLOAT(), FALSE);
    if (cIni.ReadIniEntry(sVolume, "d:\\swkotor.ini", "Sound Options", "SoundFX Volume"))
        g_pExoSound->SetSoundEffectVolume(sVolume.AsFLOAT());
    if (cIni.ReadIniEntry(sSpeakerType, "d:\\swkotor.ini", "Sound Options", "Speaker Type"))
        g_pExoSound->SetSpeakerType(sSpeakerType.AsINT());
    if (cIni.ReadIniEntry(sEnvironmentEffects, "d:\\swkotor.ini", "Sound Options",
                          "Environment Effects"))
        g_pExoSound->EnableEnvironmentEffects(sEnvironmentEffects.AsINT());
    if (cIni.ReadIniEntry(sEnvironmentEffectsLevel, "d:\\swkotor.ini", "Sound Options",
                          "Environment Effects Level"))
        g_pExoSound->SetEnvironmentEffectLevel(sEnvironmentEffectsLevel.AsFLOAT());
    if (cIni.ReadIniEntry(s2D3DBias, "d:\\swkotor.ini", "Sound Options", "2D3D Bias"))
        g_pExoSound->Set2D3DBias(s2D3DBias.AsFLOAT());
}

#include "LaunchData.h"
void AurPersistDisplay();
void ExoXboxLaunch(KOTOR_LAUNCH_DATA* pParams, const char* pszModuleName);

#define XBOX_DEATH_SEQUENCE_SPEED_RANGE 0.8f
void CClientExoAppInternal::UpdateDeathSequence()  // PC 0x005F7330  Xbox 0x00030F10
{
    unsigned long nTime = (unsigned long)(
        g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    unsigned long nElapsed = nTime - m_nDeathSequenceLastTime;
    m_nDeathSequenceLastTime = nTime;

    if (m_nGameOver)
    {
        m_fDeathSequenceElapsed += nElapsed * 0.001f;
        float fElapsed = m_fDeathSequenceElapsed;
        float fScale = m_fDeathSequenceScale;
        float fSpeed = CLIENT_DEATH_SEQUENCE_MIN_SPEED;
        if (m_bGameOverPending)
        {
            m_bGameOverPending = FALSE;
            fScale = m_fDeathSequenceScale =
                (float)-(log(fElapsed / CLIENT_DEATH_SEQUENCE_DURATION) / XBOX_DEATH_SEQUENCE_SPEED_RANGE);
        }
        if (m_fDeathSequenceElapsed <= CLIENT_DEATH_SEQUENCE_DURATION)
        {
            fSpeed = -(float)log(fElapsed / CLIENT_DEATH_SEQUENCE_DURATION);
            fSpeed /= fScale;
            fSpeed += CLIENT_DEATH_SEQUENCE_MIN_SPEED;
        }
        SetGameSpeed(fSpeed);

        if (!m_pGuiInGame->IsGlobalFading() && m_fEndGamePendingDelay == 0.0f)
        {
            KOTOR_LAUNCH_DATA cParams;
            cParams.m_nModuleTrans = KOTOR_LAUNCH_DATA::MODULETRANS_NONE;
            cParams.m_nAutoCalInfo = g_pExoInput->GetAutoCalInfo();
            cParams.m_nPortBinding = g_pExoInput->GetPortBinding();
            cParams.m_bRenderQA = RenderQA;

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
}
#endif
#ifdef _XBOX

enum
{
    STRREF_XBOX_MAIN_MENU_MESSAGE = 0xBAF4,
    STRREF_XBOX_CORRUPT_CONTENT = 0xBB02
};
// Xbox 0x00022FC0
void CClientExoAppInternal::AddCorruptContentMessage()
{
    EXOXBOXASSERT(m_pMainMenu != NULL);
    CSWGuiMainMenu::CErrorMessageData cMessage;
    cMessage.m_sMessage = g_pTlkTable->GetSimpleString(STRREF_XBOX_MAIN_MENU_MESSAGE);
    m_pMainMenu->DisplayErrorMessage(cMessage);
}
// PC 0x005FCA30  Xbox 0x0002ABE0
void CClientExoAppInternal::DisplayMainMenu(BOOL bScanContent)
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
// PC 0x005F2980  Xbox 0x00020BF0
void CClientExoAppInternal::TurnOffKeyboardModal()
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
// PC 0x005F3650  Xbox 0x00021970
CExoString CClientExoAppInternal::GetLoadMusicByModuleName(const CExoString& sModule)
{
    CExoString sMusicResRef;
    {
        CExoString sColumn("MusicResRef");
        CExoString sDefault("DEFAULT");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pLoadscreens = p2DArrays->m_pAreaTransition;
        pLoadscreens->GetCExoStringEntry(sDefault, sColumn, &sMusicResRef);
    }
    return sMusicResRef;
}
#endif
#ifdef _XBOX

#define XBOX_END_GAME_INPUT_LOCK_MS 500
BOOL CClientExoAppInternal::MainLoop()  // PC 0x00602EB0  Xbox 0x00032DB0
{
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
            HideLoadScreen(TRUE);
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
            g_pExoInput->SetActive(FALSE);
            bEndGameReady = FALSE;
            g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_MUTE);
            m_nEndGameInputLockTime = (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
        }
        else
        {
            bEndGameReady = (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000) -
                            m_nEndGameInputLockTime > XBOX_END_GAME_INPUT_LOCK_MS;
            g_pExoInput->UpdateJoysticks();
            g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateControllerPauseState();
        }
    }
    if (m_bEndGamePending && bEndGameReady == TRUE &&
        !g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bControllerPauseActive)
    {
        if (m_fEndGamePendingDelay > 0.0f)
        {
            if (m_pSWGuiManager->PanelExists(m_pGuiInGame->m_pMessageBox) ||
                !m_bShowEndGameDeathMessage)
                m_fEndGamePendingDelay -= DeltaT;
            else
            {
                CGuiInGame* pGui = m_pGuiInGame;
                pGui->m_pMessageBox->DisplayDeathMessage();
            }
        }
        else
        {
            KOTOR_LAUNCH_DATA cParams;
            cParams.m_nModuleTrans = KOTOR_LAUNCH_DATA::MODULETRANS_NONE;
            cParams.m_nAutoCalInfo = g_pExoInput->GetAutoCalInfo();
            cParams.m_nPortBinding = g_pExoInput->GetPortBinding();
            cParams.m_bRenderQA = RenderQA;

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
            !m_pSWGuiManager->PanelExists(m_pGuiInGame->m_pTutorialBox))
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
    if (m_pGuiInGame != NULL && m_pGuiInGame->m_oidCameraAnimationObject != OBJECT_INVALID)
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
    UpdateHostileHilite((__int64)g_pAppManager->GetClientExoApp()->GetExoAppInternal()->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f);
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
    m_pSWGuiManager->SetGuiScale(DeltaT);
    DeltaT = (__int64)g_pAppManager->GetClientExoApp()->GetExoAppInternal()->m_pPauseTimer->GetSnapshotTimeDifference() / 1000000.0f;
    m_pSWGuiManager->Draw(DeltaT);
    DeltaT = m_pSWGuiManager->m_fGuiScale;
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_GuiUpdateTime = (int)(g_endtime - g_starttime) * 0.001f;
    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    UpdateRumble(DeltaT);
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
            SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ENEMY_SIGHTED);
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

void CClientExoAppInternal::UpdateCamera(float fDeltaTime)  // PC 0x005F5E10  Xbox 0x000249C0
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
    m_pModule->TiltCamera((CameraVertAxisFlip ? 1 : -1) * fTilt);
    float fTurn = -g_pExoInput->PollInput(INPUT_EVENT_JOYSTICK_SLIDER1, m_nInputClass);
    m_pModule->TurnCamera((CameraHorzAxisFlip ? 1 : -1) * fTurn, fDeltaTime);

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
// PC 0x005F7500  Xbox 0x00025970
void CClientExoAppInternal::UpdateRumble(float fDeltaTime)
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
// PC 0x00604130  Xbox 0x00034000
void CClientExoAppInternal::StopServices()
{
#ifndef _XBOX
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
        g_pExoResMan->RemoveResourceDirectory("HD0:STREAMWAVES");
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
#endif
#ifdef _XBOX
// PC 0x005F5370  Xbox 0x00023C00
void CClientExoAppInternal::UpdateSoundEngine()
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
                    float fMicRange =
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_fComputerCameraMicRange;
                    vPosition -= qOrientation.zdir() * fMicRange;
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
#endif

#ifdef _XBOX

#include "aurconsole.h"
// Xbox 0x0001C560
void soundrolloff(char* szArgs)
{
    float fFactor = (float)atof(szArgs);
    g_pExoSound->SetRollOffFactor(fFactor);
}
ConsoleFunc ConFsoundrolloff("soundrolloff", soundrolloff);
ConsoleFunc ConFSetFramesPerSecond("SetFramesPerSecond", SetFramesPerSecond);
#endif
// Dead code: not in the PC executable
// Xbox 0x0001C6B0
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
#ifdef _XBOX
ConsoleFunc ConFSetMovieFrameRate("SetMovieFrameRate", SetMovieFrameRate);
#endif
// Dead code: not in the PC executable
// Xbox 0x0001C6E0
char* MarkLog(char* szArgs)
{
    g_pExoBase->m_pcExoDebug->WriteToScriptLogFile(g_pExoBase->m_pcExoDebug->m_sLogString);
    g_pExoBase->m_pcExoDebug->FlushScriptLogFile();
    return "Log has been duly noted!";
}
#ifdef _XBOX
ConsoleFunc ConFMarkLog("MarkLog", MarkLog);

#include "nwsmodule.h"
#include "nwsarea.h"
#endif
// Dead code: not in the PC executable
void rendertilepathnodes(char* szArgs)
{
    g_pAppManager->GetClientExoApp()->RenderTilePathNodes(atoi(szArgs) != 0);
}

// Dead code: not in the PC executable
// Xbox 0x000232D0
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

#ifdef _XBOX
ConsoleFunc ConFSpawnChar("SpawnChar", SpawnChar);
#endif

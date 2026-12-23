#include "clientexoapp.h"
#include "appmanager.h"
#include "aurcamera.h"
#include "clientexoappinternal.h"
#include "nwcmodule.h"
#include "serverexoapp.h"
#include "swguimainmenu.h"
#include "swplayercontrol.h"

extern const int CLIENTEXOAPP_UNREFERENCED_128 = 128;

// PC 0x006384F0 GOG 0x006383E0 Xbox 0x0001A190
BOOL CClientExoAppInternal::GetPlayerMovementInput()
{
    if (m_pPlayerControl != NULL &&
        (m_pPlayerControl->GetLeftRight() != 0.0f ||
         m_pPlayerControl->GetUpDown() != 0.0f))
    {
        return TRUE;
    }

    return FALSE;
}

#ifndef _XBOX
void CClientExoApp::BeginIntro()  // PC 0x00638540 GOG 0x00638430
{
    m_pcExoAppInternal->BeginIntro();
}
#endif
// PC 0x0062B870 GOG 0x00638C70 Xbox 0x00171760
void CClientExoApp::EndLoadBar()
{
    m_pcExoAppInternal->EndLoadBar();
}

// Dead code: not in the PC executable
void CClientExoApp::CreateQuestJournal()
{
    m_pcExoAppInternal->CreateQuestJournal();
}
// PC 0x00638550 GOG 0x00638440 Xbox 0x0001A1E0
CSWCJournal* CClientExoApp::GetQuestJournal()
{
    return m_pcExoAppInternal->m_pQuestJournal;
}

// Dead code: not in the PC executable
void CClientExoApp::DestroyQuestJournal()
{
    m_pcExoAppInternal->DestroyQuestJournal();
}

// Dead code: not in the PC executable
void CClientExoApp::CreateWorldJournal()
{
    m_pcExoAppInternal->CreateWorldJournal();
}
// PC 0x00638560 GOG 0x00638450 Xbox 0x0001A1F0
CSWCWorldJournal* CClientExoApp::GetWorldJournal()
{
    return m_pcExoAppInternal->m_pWorldJournal;
}

// Dead code: not in the PC executable
void CClientExoApp::DestroyWorldJournal()
{
    m_pcExoAppInternal->DestroyWorldJournal();
}
// PC 0x00638570 GOG 0x00638460 Xbox 0x0001A200
void CClientExoApp::JournalUpdated(BOOL bFromServer, BOOL bActive,
                                   const CExoString& sName)
{
    m_pcExoAppInternal->JournalUpdated(bFromServer, bActive, sName);
}
// PC 0x00638580 GOG 0x00638470 Xbox 0x0001A210
BOOL CClientExoApp::GetObjectName(OBJECT_ID oidObject, CExoString& sName)
{
    return m_pcExoAppInternal->GetObjectName(oidObject, sName);
}
// PC 0x00638590 GOG 0x00638480 Xbox 0x0001A220
void CClientExoApp::AddFeedbackMessage(unsigned short nType,
                                       CSWCCMessageData* pMessage,
                                       const CExoString& sString)
{
    if (sString == "")
    {
        CExoString sEmpty("");
        m_pcExoAppInternal->AddFeedbackMessage(nType, pMessage, sEmpty);
    }
    else
    {
        m_pcExoAppInternal->AddFeedbackMessage(nType, pMessage, sString);
    }
}

// Dead code: not in the PC executable
unsigned char* CClientExoApp::GetCharacterFileBuffer()
{
    return m_pcExoAppInternal->m_pCharacterFile;
}

// Dead code: not in the PC executable
unsigned long CClientExoApp::GetCharacterFileSize()
{
    return m_pcExoAppInternal->m_nCharacterFileSize;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetCharacterFileSubDir()
{
    return m_pcExoAppInternal->m_bCharacterFileSubDir;
}

// Dead code: not in the PC executable
void CClientExoApp::ResetCharacterFile()
{
    if (m_pcExoAppInternal->m_pCharacterFile != NULL)
    {
        delete[] m_pcExoAppInternal->m_pCharacterFile;
        m_pcExoAppInternal->m_pCharacterFile = NULL;
    }
    m_pcExoAppInternal->m_nCharacterFileSize = 0;
    m_pcExoAppInternal->m_bCharacterFileSubDir = FALSE;
}

// PC 0x00638640 GOG 0x00638530 Xbox 0x0001A290
void CClientExoApp::SetCharacterFile(unsigned long nDataSize,
                                     unsigned char* pCharacterData,
                                     BOOL bSubDir)
{
    m_pcExoAppInternal->SetCharacterFile(nDataSize, pCharacterData,
                                       bSubDir);
}
// PC 0x00638650 GOG 0x00638540 Xbox 0x0001A2A0
void CClientExoApp::DisplayMainMenu(BOOL bScanContent)
{
    m_pcExoAppInternal->DisplayMainMenu(bScanContent);
}

// Dead code: not in the PC executable
void CClientExoApp::DestroyMainMenuPanel()
{
    m_pcExoAppInternal->DestroyMainMenuPanel();
}

#ifdef _XBOX
void CClientExoApp::DisplayStartScreen()  // Xbox 0x0001A2B0
{
    m_pcExoAppInternal->DisplayStartScreen();
}
#endif
// PC 0x00638660 GOG 0x00638550 Xbox 0x0001A2C0
void CClientExoApp::UnloadModule()
{
    m_pcExoAppInternal->UnloadModule();
}
// PC 0x00638670 GOG 0x00638560 Xbox 0x0001A2D0
CSWCModule* CClientExoApp::CreateModule()
{
    return m_pcExoAppInternal->CreateModule();
}

#ifndef _XBOX
void CClientExoApp::ExitProgram()  // PC 0x00638680 GOG 0x00638570
{
    m_pcExoAppInternal->ExitProgram();
}
#endif
// PC 0x00638690 GOG 0x00638580 Xbox 0x0001A2E0
CExoFile* CClientExoApp::GetCaptureEventFile()
{
    return m_pcExoAppInternal->m_pCaptureEventFile;
}
// PC 0x006386A0 GOG 0x00638590 Xbox 0x0001A2F0
int CClientExoApp::GetCaptureEvents()
{
    return m_pcExoAppInternal->m_nCaptureEvents;
}
// PC 0x006386B0 GOG 0x006385A0 Xbox 0x0001A300
int CClientExoApp::GetCaptureEventPlayBack()
{
    return m_pcExoAppInternal->m_nCaptureEventPlayBack;
}
// PC 0x006386C0 GOG 0x006385B0 Xbox 0x0001A310
CExoString CClientExoApp::GetClientName()
{
    return m_pcExoAppInternal->m_sClientName;
}

// Dead code: not in the PC executable
void CClientExoApp::SetClientName(const CExoString& sName)
{
    m_pcExoAppInternal->m_sClientName = sName;
}
// PC 0x006386F0 GOG 0x006385E0 Xbox 0x0001A330
int CClientExoApp::GetClientLanguage()
{
    return m_pcExoAppInternal->m_nClientLanguage;
}

// Dead code: not in the PC executable
void CClientExoApp::SetClientLanguage(int nLanguage)
{
    m_pcExoAppInternal->m_nClientLanguage = nLanguage;
}

// PC 0x00638700 GOG 0x006385F0
BOOL CClientExoApp::IsClientImeUI()
{
    return m_pcExoAppInternal->m_bClientImeUI;
}
// PC 0x00638710 GOG 0x00638600
CExoImeUI* CClientExoApp::GetImeUI()
{
    return m_pcExoAppInternal->m_pImeUI;
}
// PC 0x00638720 GOG 0x00638610 Xbox 0x0001A340
CWorldTimer* CClientExoApp::GetWorldTimer()
{
    return m_pcExoAppInternal->m_pWorldTimer;
}
// PC 0x00638730 GOG 0x00638620 Xbox 0x0001A350
CWorldTimer* CClientExoApp::GetPauseTimer()
{
    return m_pcExoAppInternal->m_pPauseTimer;
}
// PC 0x00638740 GOG 0x00638630 Xbox 0x0001A360
CWorldTimer* CClientExoApp::GetAnimationTimer()
{
    return m_pcExoAppInternal->m_pAnimationTimer;
}
// PC 0x00638750 GOG 0x00638640 Xbox 0x0001A370
CConnectionLib* CClientExoApp::GetConnectionLib()
{
    return m_pcExoAppInternal->m_pConnectionLib;
}
// PC 0x00638760 GOG 0x00638650 Xbox 0x0001A380
CSWCModule* CClientExoApp::GetModule()
{
    return m_pcExoAppInternal->GetModule();
}
// PC 0x004065A0 GOG 0x00406570 Xbox 0x00316120
CExoLocString* CClientExoApp::GetModuleDescription()
{
    return NULL;
}
// PC 0x00638770 GOG 0x00638660 Xbox 0x0001A390
CSWCCreature* CClientExoApp::GetPlayerCreature()
{
    return m_pcExoAppInternal->GetPlayerCreature();
}
// PC 0x00638780 GOG 0x00638670 Xbox 0x0001A3A0
OBJECT_ID CClientExoApp::GetPlayerCreatureId()
{
    return m_pcExoAppInternal->m_nPlayerCreatureId;
}
// PC 0x00638790 GOG 0x00638680 Xbox 0x0001A3B0
CAurCamera* CClientExoApp::GetModuleCamera()
{
    return m_pcExoAppInternal->GetModuleCamera();
}
// PC 0x006387A0 GOG 0x00638690 Xbox 0x0001A3C0
CGameObjectArray* CClientExoApp::GetGameObjectArray()
{
    return m_pcExoAppInternal->GetGameObjectArray();
}
// PC 0x006387B0 GOG 0x006386A0 Xbox 0x0001A3D0
CSWCObject* CClientExoApp::GetGameObject(OBJECT_ID oidObject)
{
    return (CSWCObject*)m_pcExoAppInternal->GetGameObject(oidObject);
}
// PC 0x006387E0 GOG 0x006386D0 Xbox 0x0001A400
CSWCPlayer* CClientExoApp::GetPlayerByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetPlayerByGameObjectID(oidObject);
}
// PC 0x006387F0 GOG 0x006386E0 Xbox 0x0001A410
CSWCItem* CClientExoApp::GetItemByGameObjectID(OBJECT_ID nId)
{
    return m_pcExoAppInternal->GetItemByGameObjectID(nId);
}
// PC 0x00638800 GOG 0x006386F0 Xbox 0x0001A420
CSWCCreature* CClientExoApp::GetCreatureByGameObjectID(OBJECT_ID nId)
{
    return m_pcExoAppInternal->GetCreatureByGameObjectID(nId);
}

// Dead code: not in the PC executable
CSWCModule* CClientExoApp::GetModuleByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetModuleByGameObjectID(oidObject);
}

// PC 0x00638810 GOG 0x00638700 Xbox 0x0001A430
CSWCArea* CClientExoApp::GetAreaByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetAreaByGameObjectID(oidObject);
}
// PC 0x00638820 GOG 0x00638710 Xbox 0x0001A440
CSWCTrigger* CClientExoApp::GetTriggerByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetTriggerByGameObjectID(oidObject);
}
// PC 0x00638830 GOG 0x00638720 Xbox 0x0001A450
CSWCProjectile* CClientExoApp::GetProjectileByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetProjectileByGameObjectID(oidObject);
}
// PC 0x00638840 GOG 0x00638730 Xbox 0x0001A460
CSWCPlaceable* CClientExoApp::GetPlaceableByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetPlaceableByGameObjectID(oidObject);
}
// PC 0x00638850 GOG 0x00638740 Xbox 0x0001A470
CSWCDoor* CClientExoApp::GetDoorByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetDoorByGameObjectID(oidObject);
}
// PC 0x00638860 GOG 0x00638750 Xbox 0x0001A480
CSWCAreaOfEffectObject* CClientExoApp::GetAreaOfEffectByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetAreaOfEffectByGameObjectID(oidObject);
}
// PC 0x00638870 GOG 0x00638760 Xbox 0x0001A490
CSWCSoundObject* CClientExoApp::GetSoundObjectByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetSoundObjectByGameObjectID(oidObject);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetInStartNewModule()
{
    return m_pcExoAppInternal->m_bInStartNewModule;
}
// PC 0x00638880 GOG 0x00638770 Xbox 0x0001A4A0
void CClientExoApp::SetInStartNewModule(BOOL bInStartNewModule)
{
    m_pcExoAppInternal->m_bInStartNewModule = bInStartNewModule;
}
// PC 0x00638890 GOG 0x00638780 Xbox 0x0001A4B0
BOOL CClientExoApp::GetPauseState(unsigned char nPauseType)
{
    return m_pcExoAppInternal->GetPauseState(nPauseType);
}
// PC 0x006388A0 GOG 0x00638790 Xbox 0x0001A4C0
void CClientExoApp::SetPauseState(unsigned char nPauseState, BOOL bPause,
                                 CExoLinkedList<OBJECT_ID>* pExclusionList)
{
    m_pcExoAppInternal->SetPauseState(nPauseState, bPause,
                                             pExclusionList);
}

// Dead code: not in the PC executable
void CClientExoApp::ReprocessExclusionList()
{
    m_pcExoAppInternal->ReprocessExclusionList();
}
// PC 0x006388B0 GOG 0x006387A0 Xbox 0x0001A4D0
CWorldTimer* CClientExoApp::GetActiveTimer(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetActiveTimer(oidObject);
}

// Dead code: not in the PC executable
void CClientExoApp::ClearPauseExclusionList()
{
    m_pcExoAppInternal->ClearPauseExclusionList();
}

// Dead code: not in the PC executable
void CClientExoApp::AddToPauseExclusionList(OBJECT_ID oidObject)
{
    m_pcExoAppInternal->AddToPauseExclusionList(oidObject);
}

#ifdef _XBOX
BOOL CClientExoApp::SendSaveGameRequest(unsigned long nPlayerId,  // Xbox 0x0001A4E0
                                        const CExoString& sSaveName)
{
    return m_pcExoAppInternal->SendSaveGameRequest(nPlayerId, sSaveName);
}
#else
BOOL CClientExoApp::SendSaveGameRequest(unsigned long nPlayerId,  // PC 0x006388C0 GOG 0x006387B0
                                        const CExoString& sSaveName,
                                        const CExoString& sSaveDir)
{
    return m_pcExoAppInternal->SendSaveGameRequest(nPlayerId, sSaveName,
                                                   sSaveDir);
}
#endif
// PC 0x006388D0 GOG 0x006387C0 Xbox 0x0001A4F0
BOOL CClientExoApp::SendLoadGameRequest(unsigned long nPlayerId,
                                        const CExoString& sSaveName,
                                        const CExoString& sSaveDir)
{
    return m_pcExoAppInternal->SendLoadGameRequest(nPlayerId, sSaveName,
                                                   sSaveDir);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::SendCharacterResponse(BOOL bAccept)
{
    return m_pcExoAppInternal->SendCharacterResponse(bAccept);
}

// Dead code: not in the PC executable
void CClientExoApp::AddCDKey(const CExoString& sCDKey)
{
    m_pcExoAppInternal->m_aCDKeys.Add(sCDKey.UpperCase());
}

// Dead code: not in the PC executable
CExoString CClientExoApp::GetCDKey(int nKey)
{
    return m_pcExoAppInternal->m_aCDKeys[nKey];
}

// Dead code: not in the PC executable
int CClientExoApp::GetNumCDKeys()
{
    return m_pcExoAppInternal->m_aCDKeys.num;
}

// Dead code: not in the PC executable
void CClientExoApp::ClearAllCDKeys()
{
    m_pcExoAppInternal->m_aCDKeys.RemoveAll();
}

// PC 0x006388E0 GOG 0x006387D0 Xbox 0x0001A500
CGuiInGame* CClientExoApp::GetInGameGui()
{
    return m_pcExoAppInternal->m_pGuiInGame;
}
// PC 0x006388F0 GOG 0x006387E0 Xbox 0x0001A510
int CClientExoApp::GetPlayModulePanel()
{
    return m_pcExoAppInternal->m_nPlayModulePanel;
}

// Dead code: not in the PC executable
int CClientExoApp::GetLoadModulePanel()
{
    return m_pcExoAppInternal->m_nLoadModulePanel;
}
// PC 0x00638900 GOG 0x006387F0 Xbox 0x0001A520
CClientAIMaster* CClientExoApp::GetClientAIMaster()
{
    return m_pcExoAppInternal->m_pClientAIMaster;
}
// PC 0x00638910 GOG 0x00638800 Xbox 0x0001A530
CExoLinkedList<CSWCPlayer>* CClientExoApp::GetPlayerList()
{
    return &m_pcExoAppInternal->m_lstPlayerList;
}
// PC 0x00638920 GOG 0x00638810 Xbox 0x0001A540
CSWCPlayer* CClientExoApp::GetPlayerByPlayerID(unsigned long nPlayerId)
{
    return m_pcExoAppInternal->GetPlayerByPlayerID(nPlayerId);
}

// Dead code: not in the PC executable
CSWCPlayer* CClientExoApp::GetPlayerByPlayerName(const CExoString& sPlayerName)
{
    return m_pcExoAppInternal->GetPlayerByPlayerName(sPlayerName);
}

// PC 0x00638930 GOG 0x00638820 Xbox 0x0001A550
CNetLayer* CClientExoApp::GetNetLayer()
{
    return m_pcExoAppInternal->m_pNetLayer;
}
// PC 0x00638940 GOG 0x00638830 Xbox 0x0001A560
CSWCMessage* CClientExoApp::GetSWCMessage()
{
    return m_pcExoAppInternal->m_pSWCMessage;
}
// PC 0x00638950 GOG 0x00638840 Xbox 0x0014DBD0
CClientOptions* CClientExoApp::GetClientOptions()
{
    return m_pcExoAppInternal->m_pClientOptions;
}
// PC 0x00638960 GOG 0x00638850 Xbox 0x0001A570
CServerInfo* CClientExoApp::GetServerInfo()
{
    return m_pcExoAppInternal->m_pServerInfo;
}
// PC 0x00638970 GOG 0x00638860 Xbox 0x0001A580
void CClientExoApp::AttachPlayerGameObjectToArea()
{
    m_pcExoAppInternal->AttachPlayerGameObjectToArea();
}
// PC 0x00638980 GOG 0x00638870 Xbox 0x0001A590
BOOL CClientExoApp::InitializeInGameGUI()
{
    return m_pcExoAppInternal->InitializeInGameGUI();
}
// PC 0x00638990 GOG 0x00638880 Xbox 0x0001A5A0
void CClientExoApp::ServerModeChange(unsigned char nServerMode)
{
    m_pcExoAppInternal->ServerModeChange(nServerMode);
}

// Dead code: not in the PC executable
short CClientExoApp::GetServerMode()
{
    return m_pcExoAppInternal->m_nServerMode;
}

// PC 0x006389A0 GOG 0x00638890 Xbox 0x0001A5B0
void CClientExoApp::AddObjectToHitcheckIgnoreList(OBJECT_ID oidObject)
{
    m_pcExoAppInternal->AddObjectToHitcheckIgnoreList(oidObject);
}
// PC 0x006389B0 GOG 0x006388A0 Xbox 0x0001A5C0
void CClientExoApp::RemoveObjectFromHitcheckIgnoreList(OBJECT_ID oidObject)
{
    m_pcExoAppInternal->RemoveObjectFromHitcheckIgnoreList(oidObject);
}
// PC 0x006389C0 GOG 0x006388B0 Xbox 0x0001A5D0
void CClientExoApp::EmptyHitcheckIgnoreList()
{
    m_pcExoAppInternal->EmptyHitcheckIgnoreList();
}
// PC 0x006389D0 GOG 0x006388C0 Xbox 0x0001A5E0
int CClientExoApp::SetPlayerCreature(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->SetPlayerCreature(oidObject);
}
// PC 0x006389E0 GOG 0x006388D0 Xbox 0x0001A5F0
int CClientExoApp::HandleMessage(unsigned long nPlayerId,
                                 unsigned char* pMessage, unsigned long nSize,
                                 BOOL bGuaranteed)
{
    return m_pcExoAppInternal->HandleMessage(nPlayerId, pMessage, nSize,
                                             bGuaranteed);
}
// PC 0x006389F0 GOG 0x006388E0 Xbox 0x0001A600
BOOL CClientExoApp::ContinueMessageProcessing()
{
    return m_pcExoAppInternal->ContinueMessageProcessing();
}
// PC 0x00638A00 GOG 0x006388F0 Xbox 0x0001A610
BOOL CClientExoApp::Initialize()
{
    return m_pcExoAppInternal->Initialize();
}
// PC 0x00638A10 GOG 0x00638900
BOOL CClientExoApp::IsClientInitialized()
{
    return m_pcExoAppInternal->m_bClientInitialized;
}
// PC 0x00638A20 GOG 0x00638910 Xbox 0x0001A620
BOOL CClientExoApp::MainLoop()
{
    return m_pcExoAppInternal->MainLoop();
}
// PC 0x00638A30 GOG 0x00638920 Xbox 0x0001A630
BOOL CClientExoApp::CreatureAcquireItem(OBJECT_ID oidObject,
                                        const CResRef& cResRef)
{
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    oidObject = pServer->ClientToServerObjectId(oidObject);
    pServer = g_pAppManager->m_pServerExoApp;
    return pServer->CreatureAcquireItem(oidObject, cResRef);
}

// Dead code: not in the PC executable
void CClientExoApp::OnCDChange()  // Xbox 0x0001A660
{
    m_pcExoAppInternal->OnCDChange();
}

// Dead code: not in the PC executable
void CClientExoApp::OnExit()
{
    m_pcExoAppInternal->OnExit();
}

// Dead code: not in the PC executable
void CClientExoApp::OnGainFocus()
{
    m_pcExoAppInternal->OnGainFocus();
}

// Dead code: not in the PC executable
void CClientExoApp::OnLostFocus()
{
    m_pcExoAppInternal->OnLostFocus();
}

// Dead code: not in the PC executable
void CClientExoApp::OnPlayModulePanelExit(BOOL bExit)
{
    m_pcExoAppInternal->OnPlayModulePanelExit(bExit);
}

// Dead code: not in the PC executable
void CClientExoApp::OnVideoChange()
{
    m_pcExoAppInternal->OnVideoChange();
}
// PC 0x00638A60 GOG 0x00638950 Xbox 0x0001A660
int CClientExoApp::Uninitialize()
{
    return m_pcExoAppInternal->Uninitialize();
}
// PC 0x00638A70 GOG 0x00638960
void CClientExoApp::SetCaptureEvents(const CExoString& sFileName)
{
    m_pcExoAppInternal->SetCaptureEvents(sFileName);
}
// PC 0x00638A80 GOG 0x00638970
void CClientExoApp::SetCaptureEventPlayBack(const CExoString& sFileName)
{
    m_pcExoAppInternal->SetCaptureEventPlayBack(sFileName);
}

// Dead code: not in the PC executable
void CClientExoApp::SetCaptureEventPlayBackRate(int nRate)
{
    m_pcExoAppInternal->SetCaptureEventPlayBackRate(nRate);
}
// PC 0x00638A90 GOG 0x00638980
void CClientExoApp::SetCaptureEventPlayBack(int nRate)
{
    m_pcExoAppInternal->SetCaptureEventPlayBackRate(nRate);
}
// PC 0x00638AA0 GOG 0x00638990 Xbox 0x0001A670
int CClientExoApp::SetDebugMode(int nDebugMode)
{
    return m_pcExoAppInternal->SetDebugMode(nDebugMode);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetDebugMode()
{
    return m_pcExoAppInternal->GetDebugMode();
}

// Dead code: not in the PC executable
void CClientExoApp::SetViewTriggers(BOOL bViewTriggers)
{
    m_pcExoAppInternal->SetViewTriggers(bViewTriggers);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetViewTriggers()
{
    return m_pcExoAppInternal->GetViewTriggers();
}
#ifndef _XBOX
BOOL CClientExoApp::StartServices(BOOL bPlayLoadMusic, const CExoString& sModule,  // PC 0x00638AB0 GOG 0x006389A0
                                  const CExoString& sLoadMusic,
                                  const CExoString& sLoadScreen, unsigned long nPlayerId)
{
    return m_pcExoAppInternal->StartServices(bPlayLoadMusic, sModule, sLoadMusic, sLoadScreen,
                                             nPlayerId);
}
#endif
void CClientExoApp::SetEventDescriptions()  // PC 0x00638AC0 GOG 0x006389B0
{
    m_pcExoAppInternal->SetEventDescriptions();
}
// PC 0x00638AD0 GOG 0x006389C0 Xbox 0x0001A690
void CClientExoApp::StopServices()
{
    m_pcExoAppInternal->StopServices();
}

// Dead code: not in the PC executable
void CClientExoApp::CleanUpModuleServices()
{
    m_pcExoAppInternal->CleanUpModuleServices();
}

// Dead code: not in the PC executable
void CClientExoApp::SetContainerOpened(OBJECT_ID oidContainer)
{
    m_pcExoAppInternal->m_oidContainerOpened = oidContainer;
}

#ifdef _XBOX
void CClientExoApp::ShutDownLegalScreen()  // Xbox 0x0001A6A0
{
    m_pcExoAppInternal->ShutDownLegalScreen();
}
#endif

// Dead code: not in the PC executable
OBJECT_ID CClientExoApp::GetContainerOpened()
{
    return m_pcExoAppInternal->m_oidContainerOpened;
}
// PC 0x00638AE0 GOG 0x006389D0 Xbox 0x0001A6B0
void CClientExoApp::ShutDownToMainMenu()
{
    m_pcExoAppInternal->ShutDownToMainMenu();
}
// Dead code: not in the PC executable
void CClientExoApp::ShowServerMem()
{
    m_pcExoAppInternal->ShowServerMem();
}

// Dead code: not in the PC executable
BOOL CClientExoApp::IsHostingServer()
{
    return m_pcExoAppInternal->IsHostingServer();
}
// PC 0x00638AF0 GOG 0x006389E0 Xbox 0x0001A6C0
void CClientExoApp::SetApplicationIdsMatch(BOOL bMatch)
{
    m_pcExoAppInternal->m_bApplicationIdsMatch = bMatch;
}
// PC 0x00638B00 GOG 0x006389F0 Xbox 0x0001A6D0
CSWParty* CClientExoApp::GetSWParty()
{
    return m_pcExoAppInternal->m_pSWParty;
}

// Dead code: not in the PC executable
void CClientExoApp::NextPartyFormation()
{
    m_pcExoAppInternal->NextPartyFormation();
}
// PC 0x00638B10 GOG 0x00638A00 Xbox 0x0001A6E0
int CClientExoApp::GetHitCheckMaterialMask()
{
    return m_pcExoAppInternal->m_nHitCheckMaterialMask;
}

#ifndef _XBOX
BOOL CClientExoApp::SetVideoMode(unsigned long nVideoMode)  // PC 0x00638B20 GOG 0x00638A10
{
    return m_pcExoAppInternal->SetVideoMode(nVideoMode, 0);
}

// Dead code: not in the PC executable
void CClientExoApp::ReadAndSetVideoMode(BOOL bStartup, BOOL bFullScreen)
{
    m_pcExoAppInternal->ReadAndSetVideoMode(bStartup, bFullScreen);
}

// Dead code: not in the PC executable
unsigned long CClientExoApp::GetCurrentVideoMode()
{
    return m_pcExoAppInternal->m_nVideoMode;
}

// Dead code: not in the PC executable
unsigned long CClientExoApp::GetNearestVideoMode(unsigned long nWidth, unsigned long nHeight,
                                                 unsigned char nBitsPerPixel, unsigned long nRefreshRate)
{
    return m_pcExoAppInternal->GetNearestVideoMode(nWidth, nHeight, nBitsPerPixel, nRefreshRate);
}

// Dead code: not in the PC executable
unsigned long CClientExoApp::GetVideoMode(unsigned long nWidth, unsigned long nHeight,
                                          unsigned char nBitsPerPixel, unsigned long nRefreshRate)
{
    return m_pcExoAppInternal->GetVideoMode(nWidth, nHeight, nBitsPerPixel, nRefreshRate);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetVideoModeSpec(unsigned long nVideoMode, unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnBitsPerPixel, unsigned long* pnRefreshRate)
{
    return m_pcExoAppInternal->GetVideoModeSpec(nVideoMode, pnWidth, pnHeight, pnBitsPerPixel, pnRefreshRate);
}
#endif
// PC 0x00638B40 GOG 0x00638A30
int CClientExoApp::SetTexturePack(unsigned char nTexturePack)
{
    return m_pcExoAppInternal->SetTexturePack(nTexturePack, TRUE);
}

// Dead code: not in the PC executable
unsigned char CClientExoApp::GetCurrentTexturePack()
{
    return m_pcExoAppInternal->m_nTexturePack;
}

// Dead code: not in the PC executable
CClientMsgSysAdmin* CClientExoApp::GetClientSysAdminMessenger()
{
    return m_pcExoAppInternal->m_pClientMsgSysAdmin;
}

// PC 0x00638B60 GOG 0x00638A50 Xbox 0x0001A6F0
CSoundSetList* CClientExoApp::GetSoundSetList()
{
    return m_pcExoAppInternal->m_pSoundSetList;
}
// PC 0x00638B70 GOG 0x00638A60 Xbox 0x0001A700
CResRef CClientExoApp::GetItemDropSound(unsigned char nType)
{
    CClientExoAppInternal* pInternal = m_pcExoAppInternal;
    if (pInternal->m_pItemDropSounds != NULL)
    {
        return pInternal->m_pItemDropSounds[nType];
    }
    return CResRef("");
}
// PC 0x00638BC0 GOG 0x00638AB0 Xbox 0x0001A750
BOOL CClientExoApp::GetLoadBarState()
{
    return m_pcExoAppInternal->m_bLoadBarState;
}

// Dead code: not in the PC executable
void CClientExoApp::SetEndMovie(const CExoString& sMovie)
{
    m_pcExoAppInternal->m_sEndMovie = sMovie;
}

// Dead code: not in the PC executable
CExoString CClientExoApp::GetEndMovie()
{
    return m_pcExoAppInternal->m_sEndMovie;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetDisableMovies()
{
    return m_pcExoAppInternal->m_bMovieDisabled;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetDisableIntroMovies()
{
    return m_pcExoAppInternal->m_bSkipIntro;
}

#ifndef _XBOX
void CClientExoApp::RestartMoviesIfNecessary()  // PC 0x00638BD0 GOG 0x00638AC0
{
    m_pcExoAppInternal->RestartMoviesIfNecessary();
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CClientExoApp::PauseMovie()
{
    m_pcExoAppInternal->PauseMovie();
}

// Dead code: not in the PC executable
void CClientExoApp::UnpauseMovie()
{
    m_pcExoAppInternal->UnpauseMovie();
}
#endif

// Dead code: not in the PC executable
void CClientExoApp::SetSendAreaLoadedMessageAfterMovie()
{
    m_pcExoAppInternal->m_bSendAreaLoadedMessageAfterMovie = TRUE;
}

// Dead code: not in the PC executable
void CClientExoApp::ReloadDynamicEventDescriptions()
{
    m_pcExoAppInternal->ReloadDynamicEventDescriptions();
}
#endif
// PC 0x00638BE0 GOG 0x00638AD0 Xbox 0x00171CC0
unsigned long CClientExoApp::GetApplicationId()
{
    return g_pAppManager->m_nApplicationId;
}

// Dead code: not in the PC executable
CGuiAreaLoadscreen* CClientExoApp::StartLoadBar(int nType, char* sImage, BOOL bShow)
{
    return m_pcExoAppInternal->StartLoadBar(nType, sImage, bShow);
}
// PC 0x00638BF0 GOG 0x00638AE0 Xbox 0x0001A760
void CClientExoApp::AddObjectModelDirectlyToIgnoreList(
    OBJECT_ID oidObject, List<CAurObject*>* pIgnoreList)
{
    m_pcExoAppInternal->AddObjectModelDirectlyToIgnoreList(oidObject,
                                                                  pIgnoreList);
}

// Dead code: not in the PC executable
OBJECT_ID CClientExoApp::GetLastDialogSpeaker()
{
    return m_pcExoAppInternal->m_oidLastDialogSpeaker;
}

// Dead code: not in the PC executable
void CClientExoApp::SetLastDialogSpeaker(OBJECT_ID oidSpeaker)
{
    m_pcExoAppInternal->m_oidLastDialogSpeaker = oidSpeaker;
}
// PC 0x00638C00 GOG 0x00638AF0 Xbox 0x0001A770
void CClientExoApp::StartMenuMusic(BOOL bCultTheme, int nVolume, int nPriorityGroup)
{
    m_pcExoAppInternal->StartMenuMusic(bCultTheme, nVolume, nPriorityGroup);
}
// PC 0x00638C10 GOG 0x00638B00 Xbox 0x0001A780
void CClientExoApp::StopMenuMusic()
{
    m_pcExoAppInternal->StopMenuMusic();
}
// PC 0x00638C20 GOG 0x00638B10 Xbox 0x0001A790
void CClientExoApp::StopLoadMusic()
{
    m_pcExoAppInternal->StopLoadMusic();
}
// PC 0x00638C30 GOG 0x00638B20 Xbox 0x0001A7A0
CExoStreamingSoundSource* CClientExoApp::AquireLoadMusic(const CResRef& cResRef)
{
    return m_pcExoAppInternal->AquireLoadMusic(cResRef);
}
// PC 0x00638C40 GOG 0x00638B30 Xbox 0x0001A7B0
void CClientExoApp::SetStartMenuMusicOnMovieEnd(BOOL bValue)
{
    m_pcExoAppInternal->m_bStartMenuMusicOnMovieEnd = bValue;
}

// Dead code: not in the PC executable
void CClientExoApp::RenderTilePathNodes(BOOL bRender)
{
    m_pcExoAppInternal->RenderTilePathNodes(bRender);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetRenderTilePathNodes()
{
    return m_pcExoAppInternal->m_bRenderTilePathNodes;
}

// Dead code: not in the PC executable
CSWCPlayer* CClientExoApp::GetPlayerByCreatureName(const CExoString& sCreatureName)
{
    return m_pcExoAppInternal->GetPlayerByCreatureName(sCreatureName);
}

// PC 0x00638C50 GOG 0x00638B40 Xbox 0x0001A7C0
unsigned char CClientExoApp::GetActivePauseState()
{
    return m_pcExoAppInternal->GetActivePauseState();
}

// Dead code: not in the PC executable
CSWCVisualEffect* CClientExoApp::GetWalkToRingVFX()
{
    return m_pcExoAppInternal->m_pWalkToRingVFX;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetShowWalkToRingVFX()
{
    return m_pcExoAppInternal->m_bShowWalkToRingVFX;
}

#ifndef _XBOX
void CClientExoApp::QueryExitProgram()  // PC 0x00638C60 GOG 0x00638B50
{
    m_pcExoAppInternal->QueryExitProgram();
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetQuitClicked()
{
    return m_pcExoAppInternal->m_bExitGame;
}

// Dead code: not in the PC executable
void CClientExoApp::SetQuitClicked(BOOL bQuitClicked)
{
    m_pcExoAppInternal->m_bExitGame = bQuitClicked;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetWMCLOSEQuery()
{
    return m_pcExoAppInternal->m_bExitGamePending;
}

// Dead code: not in the PC executable
void CClientExoApp::SetWMCLOSEQuery(BOOL bQuery)
{
    m_pcExoAppInternal->m_bExitGamePending = bQuery;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetReachedMainMenu()
{
    return m_pcExoAppInternal->m_bReachedMainMenu;
}
#endif
// PC 0x00638C70 GOG 0x00638B60 Xbox 0x0001A7D0
void CClientExoApp::SetInputActive(BOOL bActive, BOOL bClearEvents)
{
    m_pcExoAppInternal->SetInputActive(bActive, bClearEvents);
}

// Dead code: not in the PC executable
void CClientExoApp::InitializeClientOptions()
{
    m_pcExoAppInternal->InitializeClientOptions();
}

// Dead code: not in the PC executable
void CClientExoApp::SetOptionsPanelOpen(BOOL bOpen)
{
    m_pcExoAppInternal->m_bOptionsPanelOpen = bOpen;
}

// Dead code: not in the PC executable
void CClientExoApp::SetPointerToCharGenPanel(CCharacterGenerationPanel* pPanel)
{
    m_pcExoAppInternal->m_pCharGenPanel = pPanel;
}

// PC 0x00638C80 GOG 0x00638B70 Xbox 0x0001A7E0
void CClientExoApp::TurnOffKeyboardModal()
{
    m_pcExoAppInternal->TurnOffKeyboardModal();
}
// PC 0x00638C90 GOG 0x00638B80 Xbox 0x0001A7F0
BOOL CClientExoApp::IsPlayerCreature(CSWCCreature* pCreature)
{
    return m_pcExoAppInternal->IsPlayerCreature(pCreature);
}
// PC 0x00638CA0 GOG 0x00638B90 Xbox 0x0001A800
CSWGuiManager* CClientExoApp::GetSWGuiManager()
{
    return m_pcExoAppInternal->m_pSWGuiManager;
}
// PC 0x00638CB0 GOG 0x00638BA0 Xbox 0x0001A810
OBJECT_ID CClientExoApp::ServerToClientObjectId(OBJECT_ID oidServer)
{
    return m_pcExoAppInternal->ServerToClientObjectId(oidServer);
}

#ifndef _XBOX
// Dead code: not in the PC executable
int CClientExoApp::DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints)
{
    return g_pAppManager->GetServerExoApp()->DebugValidatePath(oidCreature, bTempWayPoints);
}
#endif

// Dead code: not in the PC executable
int CClientExoApp::DebugValidatePath_Point(CSWSArea* pArea, Vector vPoint)
{
    return g_pAppManager->GetServerExoApp()->DebugValidatePath_Point(pArea, vPoint);
}

// Dead code: not in the PC executable
int CClientExoApp::DebugValidatePath_Segment(CSWSArea* pArea, CPathfindInformation* pPathfind,
                                             Vector vStart, Vector vEnd)
{
    return g_pAppManager->GetServerExoApp()->DebugValidatePath_Segment(pArea, pPathfind,
                                                                       vStart, vEnd);
}

#ifdef _XBOX
void CClientExoApp::SetInputClass(int nClass)  // Xbox 0x0001A820
{
    m_pcExoAppInternal->SetInputClass(nClass);
}
#else
void CClientExoApp::SetInputClass(int nClass, BOOL bHideInterface)  // PC 0x00638CC0 GOG 0x00638BB0
{
    m_pcExoAppInternal->SetInputClass(nClass, bHideInterface);
}
#endif
// PC 0x00638CD0 GOG 0x00638BC0 Xbox 0x0001A830
int CClientExoApp::GetInputClass()
{
    return m_pcExoAppInternal->m_nInputClass;
}
// PC 0x00638CE0 GOG 0x00638BD0 Xbox 0x0001A840
void CClientExoApp::ShowLoadScreen(BOOL bFade, BOOL bPlayMusic, BOOL bSaving)
{
    m_pcExoAppInternal->ShowLoadScreen(bFade, bPlayMusic, bSaving);
}

#ifdef _XBOX
void CClientExoApp::HideLoadScreen(BOOL bFade, BOOL bStopLoadMusic)  // Xbox 0x0001A850
{
    m_pcExoAppInternal->HideLoadScreen(bFade, bStopLoadMusic);
}
#else

// Dead code: not in the PC executable
void CClientExoApp::HandleInputEvent(int nEvent, int nState)
{
    m_pcExoAppInternal->HandleInputEvent(nEvent, nState);
}
void CClientExoApp::HideLoadScreen(BOOL bFade, BOOL bStopLoadMusic,
                                   BOOL bUpdateScreen)  // PC 0x00638CF0 GOG 0x00638BE0
{
    m_pcExoAppInternal->HideLoadScreen(bFade, bStopLoadMusic, bUpdateScreen);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetLoadScreenVisible()
{
    return m_pcExoAppInternal->GetLoadScreenVisible();
}
#endif
// PC 0x00638D00 GOG 0x00638BF0 Xbox 0x0001A860
CExoString& CClientExoApp::SetPlayerCharacterName(const CExoString& sName)
{
    return m_pcExoAppInternal->SetPlayerCharacterName(sName);
}
// PC 0x00638D10 GOG 0x00638C00 Xbox 0x0001A870
CExoString& CClientExoApp::GetPlayerCharacterName()
{
    return m_pcExoAppInternal->GetPlayerCharacterName();
}
// PC 0x00638D20 GOG 0x00638C10 Xbox 0x0001A880
BOOL CClientExoApp::GetPlayerCharacterSet()
{
    return m_pcExoAppInternal->m_bPlayerCharacterNameSet;
}
// PC 0x00638D30 GOG 0x00638C20 Xbox 0x0001A890
int CClientExoApp::GetAreaNotReadyToDisplay()
{
    return m_pcExoAppInternal->m_nAreaNotReadyToDisplay;
}
// PC 0x00638D40 GOG 0x00638C30 Xbox 0x0001A8A0
void CClientExoApp::SetAreaNotReadyToDisplay(BOOL bNotReady)
{
    m_pcExoAppInternal->m_nAreaNotReadyToDisplay = bNotReady;
}
// PC 0x00638D50 GOG 0x00638C40 Xbox 0x0001A8B0
CSWMiniGameObjectArray* CClientExoApp::GetMGOArray()
{
    return m_pcExoAppInternal->m_pMiniGameObjectArray;
}
// PC 0x00638D60 GOG 0x00638C50 Xbox 0x0001A8C0
CSWMiniGame* CClientExoApp::GetMiniGame()
{
    CSWCModule* pModule = m_pcExoAppInternal->GetModule();
    if (pModule != NULL)
    {
        return pModule->GetMiniGame();
    }
    else
    {
        return NULL;
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CClientExoApp::StartMovie(const CResRef& cMovie)
{
    return m_pcExoAppInternal->StartMovie(cMovie);
}
#endif
// PC 0x00638D80 GOG 0x00638C80
BOOL CClientExoApp::PlayLoadModuleMovies()
{
    return m_pcExoAppInternal->PlayLoadModuleMovies();
}
// PC 0x00638D90 GOG 0x00638C90 Xbox 0x0001A8E0
int CClientExoApp::PlayMovie(const CExoString& sMovie, int& nResult, BOOL bAnyButtonSkips, BOOL bNoMusic,
                             int nSoundModeFlags)
{
    return m_pcExoAppInternal->PlayMovie(sMovie, nResult, bAnyButtonSkips, bNoMusic, nSoundModeFlags);
}
// PC 0x00638DA0 GOG 0x00638CA0 Xbox 0x0001A8F0
BOOL CClientExoApp::IsMoviePlaying()
{
    return m_pcExoAppInternal->IsMoviePlaying();
}
// PC 0x00638DB0 GOG 0x00638CB0 Xbox 0x0001A900
BOOL CClientExoApp::AddMoveToModuleMovie(const CExoString& sMovie)
{
    return m_pcExoAppInternal->AddMoveToModuleMovie(sMovie);
}
// PC 0x00638DC0 GOG 0x00638CC0 Xbox 0x0001A910
CExoArrayList<CExoString>* CClientExoApp::GetMoveToModuleMovies()
{
    return &m_pcExoAppInternal->m_aMoveToModuleMovies;
}
// PC 0x00638DD0 GOG 0x00638CD0 Xbox 0x0001A920
void CClientExoApp::IndicateObject(CSWCObject* pObject, int nFlags)
{
    m_pcExoAppInternal->IndicateObject(pObject, nFlags);
}

// Dead code: not in the PC executable
CSWCObject* CClientExoApp::SelectNearestObject(BOOL bNext)
{
    return m_pcExoAppInternal->SelectNearestObject(bNext, 0);
}
// PC 0x00638DE0 GOG 0x00638CE0 Xbox 0x0001A930
BOOL CClientExoApp::ReattachCreatureToScene(OBJECT_ID oidObject)
{
    return oidObject != m_pcExoAppInternal->m_oidReattachedCreature;
}
// PC 0x00638E00 GOG 0x00638D00 Xbox 0x0001A950
void CClientExoApp::ResetDriveAcceleration()
{
    m_pcExoAppInternal->ResetDriveAcceleration();
}
// PC 0x00638E10 GOG 0x00638D10 Xbox 0x0001A960
void CClientExoApp::BarkString(OBJECT_ID oidObject, const CExoString& sText,
                              const CResRef& cSound, BOOL bForceVisible)
{
    m_pcExoAppInternal->BarkString(oidObject, sText, cSound, bForceVisible);
}
// PC 0x00638E20 GOG 0x00638D20 Xbox 0x0001A970
BOOL CClientExoApp::IsSoundPlayingInDialog()
{
    return m_pcExoAppInternal->IsSoundPlayingInDialog();
}
// PC 0x00638E30 GOG 0x00638D30 Xbox 0x0001A980
void CClientExoApp::StopSoundPlayingInDialog()
{
    m_pcExoAppInternal->StopSoundPlayingInDialog();
}
// PC 0x00638E40 GOG 0x00638D40 Xbox 0x0001A990
void CClientExoApp::DisableInput()
{
    m_pcExoAppInternal->DisableInput();
}
// PC 0x00638E50 GOG 0x00638D50 Xbox 0x0001A9A0
void CClientExoApp::EnableInput()
{
    m_pcExoAppInternal->EnableInput();
}
// PC 0x00638E60 GOG 0x00638D60 Xbox 0x0001A9B0
BOOL CClientExoApp::DismissInGameGUI()
{
    return m_pcExoAppInternal->DismissInGameGUI();
}
// PC 0x00638E70 GOG 0x00638D70 Xbox 0x0001A9C0
BOOL CClientExoApp::GetPausedByCombat()
{
    return m_pcExoAppInternal->GetPausedByCombat();
}
// PC 0x00638E80 GOG 0x00638D80 Xbox 0x0001A9D0
void CClientExoApp::SetPausedByCombat(BOOL bPaused, unsigned char nPauseType, BOOL bForce)
{
    m_pcExoAppInternal->SetPausedByCombat(bPaused, nPauseType, bForce);
}
// PC 0x00638E90 GOG 0x00638D90 Xbox 0x0001A9E0
void CClientExoApp::ChangeCharacter(int nCharacter, BOOL bPlaySound)
{
    m_pcExoAppInternal->ChangeCharacter(nCharacter, bPlaySound);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetControlledCharacterDead()
{
    return m_pcExoAppInternal->GetControlledCharacterDead();
}
// PC 0x00638EA0 GOG 0x00638DA0 Xbox 0x0001A9F0
void CClientExoApp::RunDeathSequence()
{
    m_pcExoAppInternal->RunDeathSequence();
}
// PC 0x00638EB0 GOG 0x00638DB0 Xbox 0x0001AA00
BOOL CClientExoApp::SetGameOver(BOOL bGameOver)
{
    return m_pcExoAppInternal->SetGameOver(bGameOver);
}
// PC 0x00638EC0 GOG 0x00638DC0 Xbox 0x0001AA10
int CClientExoApp::GetGameOver()
{
    return m_pcExoAppInternal->m_nGameOver;
}

// Dead code: not in the PC executable
void CClientExoApp::SetGameSpeed(float fSpeed)
{
    m_pcExoAppInternal->SetGameSpeed(fSpeed);
}
// PC 0x00638ED0 GOG 0x00638DD0 Xbox 0x0001AA20
void CClientExoApp::SetLastPartyMemberTempKilled(OBJECT_ID oidObject)
{
    m_pcExoAppInternal->SetLastPartyMemberTempKilled(oidObject);
}

// Dead code: not in the PC executable
void CClientExoApp::HurryDeathSequence()
{
    m_pcExoAppInternal->HurryDeathSequence();
}
// PC 0x00638EE0 GOG 0x00638DE0 Xbox 0x0001AA30
void CClientExoApp::SetCanSendDialog(BOOL bCanSend)
{
    m_pcExoAppInternal->SetCanSendDialog(bCanSend);
}
// PC 0x00638EF0 GOG 0x00638DF0 Xbox 0x0001AA40
BOOL CClientExoApp::GetCanSendDialog(OBJECT_ID oidSpeaker, OBJECT_ID oidListener,
                                     CSWSDialog* pDialog)
{
    return m_pcExoAppInternal->GetCanSendDialog(oidSpeaker, oidListener, pDialog);
}
// PC 0x00638F00 GOG 0x00638E00 Xbox 0x0001AA50
void CClientExoApp::SetDialogSent(BOOL bSent)
{
    m_pcExoAppInternal->m_bDialogSent = bSent;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetDialogSent()
{
    return m_pcExoAppInternal->m_bDialogSent;
}
// PC 0x00638F10 GOG 0x00638E10 Xbox 0x0001AA60
void CClientExoApp::SetDialogModelsSent(BOOL bSent)
{
    m_pcExoAppInternal->m_bDialogModelsSent = bSent;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetDialogModelsSent()
{
    return m_pcExoAppInternal->m_bDialogModelsSent;
}
// PC 0x00638F20 GOG 0x00638E20 Xbox 0x0001AA70
int CClientExoApp::GetClientRangedAnimation(OBJECT_ID oidAttacker, int nAttackType, BOOL bOverride,
                                            int nOverrideAnimation)
{
    return m_pcExoAppInternal->GetClientRangedAnimation(oidAttacker, nAttackType, FALSE, 0);
}
// PC 0x00638F40 GOG 0x00638E40 Xbox 0x0001AA90
int CClientExoApp::GetClientMeleeAnimation(OBJECT_ID oidAttacker, OBJECT_ID oidTarget,
                                           unsigned short nAnimation, int nAttack, BOOL bOverride,
                                           int nOverrideAnimation)
{
    return m_pcExoAppInternal->GetClientMeleeAnimation(oidAttacker, oidTarget, nAnimation, nAttack, bOverride, nOverrideAnimation);
}
// PC 0x00638F50 GOG 0x00638E50 Xbox 0x0001AAA0
void CClientExoApp::SetLoadScreenByModuleName(const CExoString& sModule)
{
    m_pcExoAppInternal->SetLoadScreenByModuleName(sModule);
}
// PC 0x00638F60 GOG 0x00638E60 Xbox 0x0001AAB0
CExoString CClientExoApp::GetLoadMusicByModuleName(const CExoString& sModule)
{
    return m_pcExoAppInternal->GetLoadMusicByModuleName(sModule);
}
// PC 0x00638F90 GOG 0x00638E90 Xbox 0x0001AAD0
void CClientExoApp::SetLoadMusic(const CExoString& sMusic)
{
    m_pcExoAppInternal->m_sLoadMusic = sMusic;
}
// PC 0x00638FA0 GOG 0x00638EA0 Xbox 0x0001AAE0
void CClientExoApp::SetLoadBarProgress(int nProgress, BOOL bUpdateHint)
{
    m_pcExoAppInternal->SetLoadBarProgress(nProgress, bUpdateHint);
}

// Dead code: not in the PC executable
int CClientExoApp::GetLoadBarProgress()
{
    return m_pcExoAppInternal->GetLoadBarProgress();
}
// PC 0x00638FB0 GOG 0x00638EB0 Xbox 0x0001AAF0
void CClientExoApp::SetLoadFromIFO(BOOL bValue)
{
    m_pcExoAppInternal->m_nLoadFromIFO = bValue;
}
// PC 0x00638FC0 GOG 0x00638EC0 Xbox 0x0001AB00
int CClientExoApp::GetLoadFromIFO()
{
    return m_pcExoAppInternal->m_nLoadFromIFO;
}
// PC 0x00638FD0 GOG 0x00638ED0 Xbox 0x0001AB10
void CClientExoApp::SetLastTarget(OBJECT_ID oidObject, BOOL bChanged)
{
    m_pcExoAppInternal->SetLastTarget(oidObject, bChanged);
}
// PC 0x00638FE0 GOG 0x00638EE0 Xbox 0x0001AB20
int CClientExoApp::GetLastTarget()
{
    return m_pcExoAppInternal->m_nLastTarget;
}
// PC 0x00638FF0 GOG 0x00638EF0 Xbox 0x0001AB30
void CClientExoApp::SetGuiGameSlow(BOOL bSlow)
{
    m_pcExoAppInternal->m_bGuiGameSlow = bSlow;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetGuiGameSlow()
{
    return m_pcExoAppInternal->m_bGuiGameSlow;
}

// Dead code: not in the PC executable
void CClientExoApp::SetRunScript(const CExoString& sScript)
{
    CClientExoAppInternal* pInternal = m_pcExoAppInternal;
    pInternal->m_bRunScript = TRUE;
    pInternal->m_sRunScript = sScript;
}
// PC 0x00639000 GOG 0x00638F00 Xbox 0x0001AB40
void CClientExoApp::UpdateRoom(const Vector& vPosition)
{
    m_pcExoAppInternal->UpdateRoom(vPosition);
}
// PC 0x00639010 GOG 0x00638F10 Xbox 0x0001AB50
void CClientExoApp::StartPazaakGame(int nSideDeck, const CExoString& sEndScript, int nWager, BOOL bTutorial,
                                   OBJECT_ID oidOpponent)
{
    m_pcExoAppInternal->StartPazaakGame(nSideDeck, sEndScript, nWager, bTutorial, oidOpponent);
}
// PC 0x00639020 GOG 0x00638F20 Xbox 0x0001AB60
void CClientExoApp::EndPazaakGame(int nResult, int nWager, BOOL bPlayAgain,
                                 OBJECT_ID oidOpponent)
{
    m_pcExoAppInternal->EndPazaakGame(nResult, nWager, bPlayAgain,
                                             oidOpponent);
}
// PC 0x00639030 GOG 0x00638F30 Xbox 0x0001AB70
int CClientExoApp::GetPazaakResults(int* pnResult, int* pnWager)
{
    CClientExoAppInternal* pInternal = m_pcExoAppInternal;
    int nWager;
    *pnResult = pInternal->m_PazaakState.m_nResult;
    nWager = pInternal->m_PazaakState.m_nWager;
    *pnWager = nWager;
    return nWager;
}
// PC 0x00639050 GOG 0x00638F50 Xbox 0x0001AB90
void CClientExoApp::SetFutureLeader(OBJECT_ID oidObject)
{
    m_pcExoAppInternal->m_oidFutureLeader = oidObject;
}

// Dead code: not in the PC executable
OBJECT_ID CClientExoApp::GetFutureLeader()
{
    return m_pcExoAppInternal->m_oidFutureLeader;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetEndGamePending()
{
    return m_pcExoAppInternal->m_bEndGamePending;
}
// PC 0x00639060 GOG 0x00638F60 Xbox 0x0001ABA0
void CClientExoApp::SetEndGamePending(BOOL bPending, float fDelay, BOOL bShowDeathMessage)
{
    CClientExoAppInternal* pInternal = m_pcExoAppInternal;
    pInternal->m_bEndGamePending = bPending;
    pInternal->m_fEndGamePendingDelay = fDelay;
    pInternal->m_bShowEndGameDeathMessage = bShowDeathMessage;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetDisplayEndGameGui()
{
    return m_pcExoAppInternal->m_bShowEndGameDeathMessage;
}
// PC 0x00639090 GOG 0x00638F90 Xbox 0x0001ABD0
BOOL CClientExoApp::PlayRumblePattern(int nPattern)
{
    return m_pcExoAppInternal->PlayRumblePattern(nPattern);
}
// PC 0x006390A0 GOG 0x00638FA0 Xbox 0x0001ABE0
int CClientExoApp::StopRumblePattern(int nPattern)
{
    return m_pcExoAppInternal->StopRumblePattern(nPattern);
}
// PC 0x006390B0 GOG 0x00638FB0 Xbox 0x0001ABF0
void CClientExoApp::TogglePartyFollow()
{
    m_pcExoAppInternal->TogglePartyFollow();
}
// PC 0x006390C0 GOG 0x00638FC0 Xbox 0x0001AC00
int CClientExoApp::GetCombatMode()
{
    return m_pcExoAppInternal->m_nCombatMode;
}
// PC 0x006390D0 GOG 0x00638FD0 Xbox 0x0001AC10
void CClientExoApp::SetCombatMode(int nMode)
{
    m_pcExoAppInternal->SetCombatMode(nMode);
}
// PC 0x006390E0 GOG 0x00638FE0 Xbox 0x0001AC20
void CClientExoApp::PlayerFlourishWeapons()
{
    m_pcExoAppInternal->PlayerFlourishWeapons();
}
// PC 0x006390F0 GOG 0x00638FF0 Xbox 0x0001AC30
void CClientExoApp::AddFloatyText(OBJECT_ID oidObject, unsigned char nType,
                               int nValue)
{
    m_pcExoAppInternal->AddFloatyText(oidObject, nType, nValue);
}
// PC 0x00639100 GOG 0x00639000 Xbox 0x0001AC40
CExoString CClientExoApp::GetGUIString(unsigned long nStrRef)
{
    return m_pcExoAppInternal->GetGUIString(nStrRef);
}
// PC 0x00639130 GOG 0x00639030 Xbox 0x0001AC60
void CClientExoApp::SetAutoPaused(BOOL bAuto, unsigned char nPauseType)
{
    m_pcExoAppInternal->SetAutoPaused(bAuto, nPauseType);
}
// PC 0x00639140 GOG 0x00639040 Xbox 0x0001AC70
BOOL CClientExoApp::GetAutoPaused()
{
#ifdef _XBOX
    return m_pcExoAppInternal->m_PauseFlags.m_Bits.m_bAutoPaused;
#else
    return m_pcExoAppInternal->m_AutoPauseFlags.m_Bits.m_bAutoPaused;
#endif
}
// PC 0x00639150 GOG 0x00639050 Xbox 0x0001AC80
void CClientExoApp::SetLoadScreenHint(unsigned long nHint)
{
    m_pcExoAppInternal->SetLoadScreenHint(nHint);
}

// Dead code: not in the PC executable
unsigned long CClientExoApp::GetLoadScreenHint()  // Xbox 0x0001AC90
{
    return m_pcExoAppInternal->GetLoadScreenHint();
}
// PC 0x00639160 GOG 0x00639060 Xbox 0x0001ACA0
void CClientExoApp::EnableVideoEffect(int nEffect)
{
    m_pcExoAppInternal->EnableVideoEffect(nEffect);
}
// PC 0x00639170 GOG 0x00639070 Xbox 0x0001ACB0
void CClientExoApp::DisableVideoEffect()
{
    m_pcExoAppInternal->DisableVideoEffect();
}
// PC 0x00639180 GOG 0x00639080 Xbox 0x0001ACC0
int CClientExoApp::GetVideoEffectType()
{
    return m_pcExoAppInternal->m_nVideoEffect;
}
// PC 0x00639190 GOG 0x00639090 Xbox 0x0001ACD0
void CClientExoApp::DelayNextEnemyAutoPause()
{
    m_pcExoAppInternal->DelayNextEnemyAutoPause();
}
// PC 0x006391A0 GOG 0x006390A0 Xbox 0x0001ACE0
BOOL CClientExoApp::ShowTutorialWindow(unsigned char nTutorial, OBJECT_ID oidInstigator,
                                       OBJECT_ID oidTarget, unsigned long nActionParam)
{
    return m_pcExoAppInternal->ShowTutorialWindow(nTutorial, oidInstigator, oidTarget, nActionParam);
}
// PC 0x006391B0 GOG 0x006390B0 Xbox 0x0001ACF0
int CClientExoApp::ClearCachedCreatures(CSWCCreature* pCreature)
{
    return m_pcExoAppInternal->ClearCachedCreatures(pCreature);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::CrownFutureLeader()
{
    return m_pcExoAppInternal->CrownFutureLeader();
}
// PC 0x006391C0 GOG 0x006390C0 Xbox 0x0001AD00
void CClientExoApp::LookUpAndPerformRumbleWithCutOff(int nEntry,
                                                     unsigned char nTable,
                                                     const Vector& vPosition)
{
    m_pcExoAppInternal->LookUpAndPerformRumbleWithCutOff(nEntry, nTable,
                                                         vPosition);
}
// PC 0x006391D0 GOG 0x006390D0 Xbox 0x0001AD10
BOOL CClientExoApp::GetPlayerMovementInput()
{
    return m_pcExoAppInternal->GetPlayerMovementInput();
}
// PC 0x00639220 GOG 0x00639120 Xbox 0x0001AD60
int CClientExoApp::SaveOptions()
{
    return m_pcExoAppInternal->SaveOptions();
}

// PC 0x00639230 GOG 0x00639130 Xbox 0x0001AD70
#ifdef _XBOX
int CClientExoApp::LoadOptions()  // Xbox 0x0001AD70
{
    return m_pcExoAppInternal->LoadOptions();
}
#else
int CClientExoApp::LoadOptions(BOOL bSetAntiAliasing)
{
    return m_pcExoAppInternal->LoadOptions(bSetAntiAliasing);
}
#endif
// PC 0x00639240 GOG 0x00639140 Xbox 0x0001AD80
BOOL CClientExoApp::ChangeCharacterToNextLivingPartyMember(BOOL bCheckDead, BOOL bPlaySound,
                                                           unsigned char nPartyMembers)
{
    return m_pcExoAppInternal->ChangeCharacterToNextLivingPartyMember(bCheckDead, bPlaySound,
                                                                      nPartyMembers);
}
// PC 0x0062B870 GOG 0x00638C70
void CClientExoApp::StopMovie()
{
    m_pcExoAppInternal->StopMovie();
}
// PC 0x00639250 GOG 0x00639150 Xbox 0x0001AD90
void CClientExoApp::SetAttackMashTutorialTimer(unsigned long nTimer)
{
    m_pcExoAppInternal->m_nAttackMashTutorialTimer = nTimer;
}
// PC 0x00639260 GOG 0x00639160 Xbox 0x0001ADA0
unsigned long CClientExoApp::GetAttackMashTutorialTimer()
{
    return m_pcExoAppInternal->m_nAttackMashTutorialTimer;
}

#ifdef _XBOX
void CClientExoApp::SetMinGlobalRim(BOOL bMinGlobalRim)  // Xbox 0x0001ADB0
{
    m_pcExoAppInternal->m_bMinGlobalRim = bMinGlobalRim;
}
#endif

// Dead code: not in the PC executable
int CClientExoApp::GetLoadingSaveGame()  // Xbox 0x0001ADC0
{
    return m_pcExoAppInternal->m_nLoadingSaveGame;
}
// PC 0x00639270 GOG 0x00639170 Xbox 0x0001ADD0
void CClientExoApp::SetLoadingSaveGame(BOOL bLoading)
{
    m_pcExoAppInternal->m_nLoadingSaveGame = bLoading;
}
// PC 0x00639280 GOG 0x00639180 Xbox 0x0001ADE0
void CClientExoApp::SetLoadStep(int nStep, unsigned char cValue)
{
    m_pcExoAppInternal->m_aLoadSteps[nStep] = cValue;
}
// PC 0x006392A0 GOG 0x006391A0 Xbox 0x0001AE00
unsigned char CClientExoApp::GetLoadStep(int nStep)
{
    return m_pcExoAppInternal->m_aLoadSteps[nStep];
}
// PC 0x006392C0 GOG 0x006391C0 Xbox 0x0001AE20
void CClientExoApp::ClearEnemySighted()
{
    m_pcExoAppInternal->m_bEnemySighted = FALSE;
}
// PC 0x006392D0 GOG 0x006391D0 Xbox 0x0001AE30
CExoString& CClientExoApp::GetLiveContentName(int nIndex)
{
    return m_pcExoAppInternal->m_aLiveContentNames[nIndex].m_sName;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetLiveContentExists(int nIndex)  // Xbox 0x0001AE50
{
    return m_pcExoAppInternal->m_aLiveContentNames[nIndex].m_bExists;
}

// Dead code: not in the PC executable
BOOL CClientExoApp::GetLiveContentCorrupt(int nIndex)  // Xbox 0x0001AE70
{
    return m_pcExoAppInternal->m_aLiveContentNames[nIndex].m_bCorrupt;
}

// Dead code: not in the PC executable
unsigned long CClientExoApp::GetLoadScreenHintUpdateTimer()  // Xbox 0x0001AE90
{
    return m_pcExoAppInternal->m_nLoadScreenHintUpdateTimer;
}
// PC 0x006392F0 GOG 0x006391F0 Xbox 0x0001AEA0
void CClientExoApp::SetLoadScreenHintUpdateTimer(unsigned long nTimer)
{
    m_pcExoAppInternal->m_nLoadScreenHintUpdateTimer = nTimer;
}
// PC 0x00639300 GOG 0x00639200 Xbox 0x0001AEB0
unsigned char CClientExoApp::GetGamePlayHint()
{
    return m_pcExoAppInternal->m_nGamePlayHint;
}
// PC 0x00639310 GOG 0x00639210 Xbox 0x0001AEC0
void CClientExoApp::SetGamePlayHint(unsigned char nHint)
{
    m_pcExoAppInternal->m_nGamePlayHint = nHint;
}
// PC 0x00639320 GOG 0x00639220 Xbox 0x0001AED0
unsigned char CClientExoApp::GetStoryHint(unsigned char nArea)
{
    return m_pcExoAppInternal->m_anStoryHint[nArea];
}
// PC 0x00639340 GOG 0x00639240 Xbox 0x0001AEF0
void CClientExoApp::SetStoryHint(unsigned char nHint, unsigned char nArea)
{
    m_pcExoAppInternal->m_anStoryHint[nArea] = nHint;
}
// PC 0x00639360 GOG 0x00639260 Xbox 0x0001AF10
int CClientExoApp::GetNextLoadScreenHintSTRREF(const CExoString& sModule,
                                               unsigned char nHintType)
{
    return m_pcExoAppInternal->GetNextLoadScreenHintSTRREF(sModule, nHintType);
}
// PC 0x00639370 GOG 0x00639270 Xbox 0x0001AF20
void CClientExoApp::SetModuleResourceLoaded(unsigned char nMask)
{
    m_pcExoAppInternal->m_nModuleResourcesLoaded |= nMask;
}
// PC 0x00639390 GOG 0x00639290 Xbox 0x0001AF40
void CClientExoApp::ResetModuleResourcesLoaded()
{
    m_pcExoAppInternal->m_nModuleResourcesLoaded = 0;
}
// PC 0x006393A0 GOG 0x006392A0 Xbox 0x0001AF50
BOOL CClientExoApp::GetModuleResourceLoaded(unsigned char nMask)
{
    unsigned char nLoaded =
        m_pcExoAppInternal->m_nModuleResourcesLoaded & nMask;
    return nLoaded > 0;
}
// PC 0x006393C0 GOG 0x006392C0 Xbox 0x0001AF70
BOOL CClientExoApp::GetTargetChanging()
{
    return m_pcExoAppInternal->m_fTargetChanging > 0.0f;
}
// PC 0x006393E0 GOG 0x006392E0 Xbox 0x0001AF90
BOOL CClientExoApp::GetTogglePauseAtEndOfFrame()
{
    return m_pcExoAppInternal->m_PauseFlags.m_Bits.m_bTogglePauseAtEndOfFrame !=
           0;
}
// PC 0x006393F0 GOG 0x006392F0 Xbox 0x0001AFA0
void CClientExoApp::BusyWaitMenuMusic()
{
    m_pcExoAppInternal->BusyWaitMenuMusic();
}
// PC 0x00639400 GOG 0x00639300 Xbox 0x0001AFB0
void CClientExoApp::BusyWaitMuteSound()
{
    m_pcExoAppInternal->BusyWaitMuteSound();
}
// PC 0x00639410 GOG 0x00639310 Xbox 0x0001AFD0
BOOL CClientExoApp::GetPazaakIsRunning()
{
    return m_pcExoAppInternal->m_PazaakState.m_bIsRunning;
}
// PC 0x00639420 GOG 0x00639320
void CClientExoApp::SetMouseMode(unsigned char nMode)
{
    m_pcExoAppInternal->SetMouseMode(nMode);
}
// PC 0x00639430 GOG 0x00639330
void CClientExoApp::CancelMovie()
{
    m_pcExoAppInternal->CancelMovie();
}
#ifndef _XBOX
// PC 0x00639440 GOG 0x00639340
void CClientExoApp::HideMouse(int nFlags)
{
    m_pcExoAppInternal->HideMouse(nFlags);
}
// PC 0x00639450 GOG 0x00639350
void CClientExoApp::ShowMouse(int nFlags)
{
    m_pcExoAppInternal->ShowMouse(nFlags);
}
#endif
BOOL CClientExoApp::GetCharacterChangeInProgress()  // PC 0x00639460 GOG 0x00639360 Xbox 0x0001AFE0
{
    return m_pcExoAppInternal->m_bCharacterChangeInProgress;
}
// PC 0x00639470 GOG 0x00639370 Xbox 0x0001AFF0
void CClientExoApp::SetCharacterChangeInProgress(BOOL bInProgress)
{
    m_pcExoAppInternal->m_bCharacterChangeInProgress = bInProgress;
}
void CClientExoApp::FadeAndStopStreamingSoundSource(  // PC 0x00639480 GOG 0x00639380
    CExoStreamingSoundSource* pSource, unsigned long nFadeTime)
{
    m_pcExoAppInternal->FadeAndStopStreamingSoundSource(pSource, nFadeTime);
}
#ifndef _XBOX
void CClientExoApp::StartCreditSequence(const Vector& vColor,  // PC 0x00639490 GOG 0x00639390
                                      const CExoString& sMusic)
{
    m_pcExoAppInternal->StartCreditSequence(vColor, sMusic);
}
// PC 0x006394A0 GOG 0x006393A0
void CClientExoApp::StopCreditSequence()
{
    m_pcExoAppInternal->StopCreditSequence();
}

// PC 0x006394B0 GOG 0x006393B0
BOOL CClientExoApp::GetCreditSequenceInProgress()
{
    return m_pcExoAppInternal->m_bCreditSequenceInProgress;
}

// Dead code: not in the PC executable
void CClientExoApp::SetCreditSequenceInProgress(BOOL bInProgress)
{
    m_pcExoAppInternal->m_bCreditSequenceInProgress = bInProgress;
}
#endif
void CClientExoApp::EnableMouseAtEndOfLoadModuleMovie()  // PC 0x006394C0 GOG 0x006393C0
{
    m_pcExoAppInternal->EnableMouseAtEndOfLoadModuleMovie();
}
#ifndef _XBOX
void CClientExoApp::SetLastClickedOnTarget(OBJECT_ID oidObject)  // PC 0x006394D0 GOG 0x006393D0
{
    m_pcExoAppInternal->m_oidLastClickedOnTarget = oidObject;
}

// Dead code: not in the PC executable
OBJECT_ID CClientExoApp::GetLastClickedOnTarget()
{
    return m_pcExoAppInternal->m_oidLastClickedOnTarget;
}

// Dead code: not in the PC executable
OBJECT_ID CClientExoApp::GetObjectMouseOver()
{
    return m_pcExoAppInternal->m_oidMouseOverTarget;
}
#endif
#ifndef _XBOX
BOOL CClientExoApp::AddMovieToMovieQueue(const CExoString& sMovie, int nFlags)  // PC 0x006394E0 GOG 0x006393E0
{
    return m_pcExoAppInternal->AddMovieToMovieQueue(sMovie, nFlags);
}
// PC 0x006394F0 GOG 0x006393F0
int CClientExoApp::PlayMovieQueue(int nFlags)
{
    return m_pcExoAppInternal->PlayMovieQueue(nFlags);
}
// PC 0x00639500 GOG 0x00639400
void CClientExoApp::PauseAllSoundsForMovieLostFocus()
{
    m_pcExoAppInternal->PauseAllSoundsForMovieLostFocus();
}
// PC 0x00639510 GOG 0x00639410
void CClientExoApp::ResumeStreamMusicForMovie()
{
    m_pcExoAppInternal->ResumeStreamMusicForMovie();
}
#endif

#ifdef _XBOX

#include "swplayercontrol.h"
BOOL CClientExoApp::GetInFreeLook()  // Xbox 0x0001AD10
{
    CClientExoAppInternal* pInternal = m_pcExoAppInternal;
    if (pInternal->m_pPlayerControl != NULL &&
        (pInternal->m_pPlayerControl->GetLeftRight() != 0.0f ||
         pInternal->m_pPlayerControl->GetUpDown() != 0.0f))
    {
        return TRUE;
    }
    return FALSE;
}
#else
BOOL CClientExoApp::GetInFreeLook()  // PC 0x00639520 GOG 0x00639420
{
    if (m_pcExoAppInternal->GetModule() == NULL ||
        m_pcExoAppInternal->GetModule()->m_pModuleCamera == NULL)
    {
        return FALSE;
    }
    CSWCModule* pModule = m_pcExoAppInternal->GetModule();
    return pModule->m_pModuleCamera->GetBehavior(
               AUR_BEHAVIOR_CAMERA_FREELOOK) != NULL;
}
#endif
// PC 0x00639570 GOG 0x00639470
CExoString CClientExoApp::GetDisplayCharacterForKey(int nKey)
{
    return m_pcExoAppInternal->GetDisplayCharacterForKey(nKey);
}

// Dead code: not in the PC executable
BOOL CClientExoApp::IsValidResolution(unsigned long nWidth,
                                      unsigned long nHeight)
{
    return m_pcExoAppInternal->IsValidResolution(nWidth, nHeight);
}
void CClientExoApp::PlayerListChange(unsigned long, BOOL, BOOL)  // PC 0x006009E0 GOG 0x006009C0 Xbox 0x0021F550
{
}
#ifndef _XBOX
int CClientExoApp::GetSoundPausedByCombat()  // PC 0x006395A0 GOG 0x006394A0
{
    return m_pcExoAppInternal->m_nSoundPausedByCombat;
}

// Dead code: not in the PC executable
void CClientExoApp::SetSoundPausedByCombat(int nPaused)
{
    m_pcExoAppInternal->m_nSoundPausedByCombat = nPaused;
}
#endif
// PC 0x006395B0 GOG 0x006394B0 Xbox 0x0001B000
void CClientExoApp::ClearMainMenuPointer()
{
    if (m_pcExoAppInternal != NULL)
    {
        m_pcExoAppInternal->m_pMainMenu = NULL;
    }
}
// PC 0x006395D0 GOG 0x006394D0 Xbox 0x0001B020
void CClientExoApp::EnableMainMenuIdleTimer()
{
    if (m_pcExoAppInternal != NULL && m_pcExoAppInternal->m_pMainMenu != NULL)
    {
        m_pcExoAppInternal->m_pMainMenu->m_bIdleTimerDisabled = FALSE;
    }
}
#ifdef _XBOX
// Xbox 0x0001B040
unsigned char CClientExoApp::GetSuperModelSet()
{
    if (m_pcExoAppInternal != NULL)
    {
        return m_pcExoAppInternal->m_nSuperModelSet;
    }
    return 1;
}
// Xbox 0x0001B060
void CClientExoApp::SetSuperModelSet(unsigned char nSuperModelSet)
{
    if (m_pcExoAppInternal != NULL)
    {
        m_pcExoAppInternal->m_nSuperModelSet = nSuperModelSet;
    }
}
#endif
// Dead code: not in the PC executable
BOOL CClientExoApp::DontUseThisSetPlayerCreature(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->DontUseThisSetPlayerCreature(oidObject);
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CClientExoApp::HandleExitGameButton()
{
    m_pcExoAppInternal->HandleExitGameButton(NULL);
}
#endif
// PC 0x006395F0 GOG 0x006394F0 Xbox 0x0001B080
CClientExoApp::CClientExoApp()
{
    m_pcExoAppInternal = new CClientExoAppInternal();
}
// PC 0x00639660 GOG 0x00639560 Xbox 0x0001B0D0
CClientExoApp::~CClientExoApp()
{
    if (m_pcExoAppInternal != NULL)
    {
        delete m_pcExoAppInternal;
    }
}
// PC 0x00639680 GOG 0x00639580 Xbox 0x0001B260
void CClientExoApp::RemoveMoveToModuleMovies()
{
    m_pcExoAppInternal->m_aMoveToModuleMovies.RemoveAll(FALSE);
}

#ifdef _XBOX
BOOL CClientExoApp::ChangeCharacterToNextLivingPartyMember(BOOL bCheckDead, BOOL bPlaySound)  // Xbox 0x0001AD80
{
    return m_pcExoAppInternal->ChangeCharacterToNextLivingPartyMember(bCheckDead, bPlaySound);
}
#endif

#ifdef _XBOX

void CClientExoApp::SetMissingFilePending(BOOL bPending)  // Xbox 0x0001AFC0
{
    m_pcExoAppInternal->m_bMissingFilePending = bPending;
}
#endif

#ifdef _XBOX

void CClientExoApp::StartServices(BOOL bPlayLoadMusic, const CExoString& sModule,  // Xbox 0x0001A680
                                  const CExoString& sLoadMusic,
                                  const CExoString& sLoadScreen, unsigned long nPlayerId)
{
    m_pcExoAppInternal->StartServices(bPlayLoadMusic, sModule, sLoadMusic, sLoadScreen, nPlayerId);
}
#endif

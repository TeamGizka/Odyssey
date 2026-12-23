#include "exobase.h"
#include "exoresman.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "nwsobject.h"
#include "nwsmodule.h"
#include "nwsarea.h"
#include "nwscombatround.h"
#include "partytables.h"
#include "nwsvartable.h"
#include "serverexoappinternal.h"
// PC 0x004AE6B0  Xbox 0x0015E4F0
CSWSModule* CServerExoApp::GetModule()
{
    return m_pcExoAppInternal->GetModule();
}
// PC 0x004AE6C0  Xbox 0x0015E500
CExoString CServerExoApp::GetModuleName()
{
    return m_pcExoAppInternal->GetModuleName();
}
// PC 0x004AE6E0  Xbox 0x0015E520
BOOL CServerExoApp::SaveGame(unsigned long nSlot, const CExoString& sName,
                             CSWSPlayer* pPlayer, BOOL bAutoSave)
{
    return m_pcExoAppInternal->SaveGame(nSlot, sName, pPlayer, bAutoSave);
}
// Dead code: not in the PC executable
BOOL CServerExoApp::SendCharacterQuery(CSWSPlayer* pPlayer)
{
    return m_pcExoAppInternal->SendCharacterQuery(pPlayer);
}
// PC 0x004AE6F0  Xbox 0x0015E530
BOOL CServerExoApp::LoadGame(unsigned long nSlot, const CExoString& sName,
                             const CExoString& sModule, CSWSPlayer* pPlayer)
{
    return m_pcExoAppInternal->LoadGame(nSlot, sName, sModule, pPlayer);
}
// Dead code: not in the PC executable
BOOL CServerExoApp::StartNewModule(const CExoString& sModule)
{
    return m_pcExoAppInternal->StartNewModule(sModule);
}
// PC 0x004AE700  Xbox 0x0015E540
BOOL CServerExoApp::LoadCharacterStart(unsigned char nType, CSWSPlayer* pPlayer,
                                       CResRef cResRef, void* pData,
                                       unsigned long nSize)
{
    return m_pcExoAppInternal->LoadCharacterStart(nType, pPlayer, cResRef,
                                                  pData, nSize);
}
// PC 0x004AE740  Xbox 0x0015E580
BOOL CServerExoApp::LoadCharacterFinish(CSWSPlayer* pPlayer, BOOL bSuccess)
{
    return m_pcExoAppInternal->LoadCharacterFinish(pPlayer, bSuccess);
}
// Dead code: not in the PC executable
BOOL CServerExoApp::LoadPrimaryPlayer(CSWSPlayer* pPlayer)
{
    return m_pcExoAppInternal->LoadPrimaryPlayer(pPlayer);
}
// PC 0x004AE750  Xbox 0x0015E590
CGameObject* CServerExoApp::GetGameObject(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetGameObject(oidObject);
}
// PC 0x004AE760  Xbox 0x0015E5A0
CSWSItem* CServerExoApp::GetItemByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetItemByGameObjectID(oidObject);
}
// PC 0x004AE770  Xbox 0x0015E5B0
CSWSCreature* CServerExoApp::GetCreatureByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetCreatureByGameObjectID(oidObject);
}
// Dead code: not in the PC executable
CSWSModule* CServerExoApp::GetModuleByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetModuleByGameObjectID(oidObject);
}
// PC 0x004AE780  Xbox 0x0015E5C0
CSWSArea* CServerExoApp::GetAreaByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetAreaByGameObjectID(oidObject);
}
// PC 0x004AE790  Xbox 0x0015E5D0
CSWSTrigger* CServerExoApp::GetTriggerByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetTriggerByGameObjectID(oidObject);
}
// PC 0x004AE7A0  Xbox 0x0015E5E0
CSWSPlaceable* CServerExoApp::GetPlaceableByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetPlaceableByGameObjectID(oidObject);
}
// PC 0x004AE7B0  Xbox 0x0015E5F0
CSWSStore* CServerExoApp::GetStoreByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetStoreByGameObjectID(oidObject);
}
// PC 0x004AE7C0  Xbox 0x0015E600
CSWSDoor* CServerExoApp::GetDoorByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetDoorByGameObjectID(oidObject);
}
// PC 0x004AE7D0  Xbox 0x0015E610
CSWSAreaOfEffectObject* CServerExoApp::GetAreaOfEffectByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetAreaOfEffectByGameObjectID(oidObject);
}
// PC 0x004AE7E0  Xbox 0x0015E620
CSWSWaypoint* CServerExoApp::GetWaypointByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetWaypointByGameObjectID(oidObject);
}
// PC 0x004AE7F0  Xbox 0x0015E630
CSWSEncounter* CServerExoApp::GetEncounterByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetEncounterByGameObjectID(oidObject);
}
// PC 0x004AE800  Xbox 0x0015E640
CSWSSoundObject* CServerExoApp::GetSoundObjectByGameObjectID(
    OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetSoundObjectByGameObjectID(oidObject);
}
// Dead code: not in the PC executable
unsigned long CServerExoApp::GetPlayerIDByGameObjectID(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetPlayerIDByGameObjectID(oidObject);
}
// PC 0x004AE810  Xbox 0x0015E650
int CServerExoApp::GetPlayerLanguage(unsigned long nPlayerId)
{
    return m_pcExoAppInternal->GetPlayerLanguage(nPlayerId);
}
// PC 0x004AE820  Xbox 0x0015E660
int CServerExoApp::GetModuleLanguage()
{
    return m_pcExoAppInternal->GetModuleLanguage();
}
// PC 0x004AE830  Xbox 0x0015E670
CWorldTimer* CServerExoApp::GetActiveTimer(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetActiveTimer(oidObject);
}
// PC 0x004AE840  Xbox 0x0015E680
int CServerExoApp::HandleMessage(unsigned long nPlayerId,
                                 unsigned char* pMessage, unsigned long nSize,
                                 BOOL bGuaranteed)
{
    return m_pcExoAppInternal->HandleMessage(nPlayerId, pMessage, nSize,
                                             bGuaranteed);
}
// PC 0x004AE850  Xbox 0x0015E690
void CServerExoApp::Initialize()
{
    m_pcExoAppInternal->Initialize();
}
// PC 0x004AE860  Xbox 0x0015E6A0
BOOL CServerExoApp::MainLoop()
{
    return m_pcExoAppInternal->MainLoop();
}
// PC 0x004AE870  Xbox 0x0015E6B0
void CServerExoApp::PlayerListChange(unsigned long nPlayerId, BOOL bAdded,
                                     BOOL bGuaranteed)
{
    m_pcExoAppInternal->PlayerListChange(nPlayerId, bAdded, bGuaranteed);
}

// Dead code: not in the PC executable
void CServerExoApp::DumpServerOptionsToLog()
{
    m_pcExoAppInternal->DumpServerOptionsToLog();
}
// PC 0x004AE880  Xbox 0x0015E6C0
BOOL CServerExoApp::ContinueMessageProcessing()
{
    return m_pcExoAppInternal->ContinueMessageProcessing();
}
// PC 0x004AE890  Xbox 0x0015E6D0
void CServerExoApp::Shutdown(BOOL bExit, BOOL bSave)
{
    m_pcExoAppInternal->Shutdown(bExit, bSave);
}
// PC 0x004AE8A0
BOOL CServerExoApp::UnloadModule()
{
    return m_pcExoAppInternal->UnloadModule();
}
// PC 0x004AE8B0  Xbox 0x0015E6E0
BOOL CServerExoApp::LoadModule(const CExoString& sModule, CSWSPlayer* pPlayer)
{
    return m_pcExoAppInternal->LoadModule(sModule, pPlayer);
}
// PC 0x004AE8C0  Xbox 0x0015E710
BOOL CServerExoApp::RunModule()
{
    return m_pcExoAppInternal->RunModule();
}
// PC 0x004AE8D0  Xbox 0x0015E720
CExoString CServerExoApp::GetPlayerListString()
{
    return m_pcExoAppInternal->GetPlayerListString();
}
// Dead code: not in the PC executable
void CServerExoApp::OnCDChange()
{
    m_pcExoAppInternal->OnCDChange();
}
// Dead code: not in the PC executable
void CServerExoApp::OnExit()
{
    m_pcExoAppInternal->OnExit();
}
// Dead code: not in the PC executable
void CServerExoApp::OnGainFocus()
{
    m_pcExoAppInternal->OnGainFocus();
}
// Dead code: not in the PC executable
void CServerExoApp::OnLostFocus()
{
    m_pcExoAppInternal->OnLostFocus();
}
// Dead code: not in the PC executable
void CServerExoApp::OnVideoChange()
{
    m_pcExoAppInternal->OnVideoChange();
}
// Dead code: not in the PC executable
void CServerExoApp::SetForceUpdate()
{
    m_pcExoAppInternal->m_bForceUpdate = TRUE;
}
// PC 0x004AE8F0  Xbox 0x0015E750
void CServerExoApp::StartServices(int nServices)
{
    m_pcExoAppInternal->StartServices(nServices);
}
// PC 0x004AE900  Xbox 0x0015E760
void CServerExoApp::StopServices()
{
    m_pcExoAppInternal->StopServices();
}
// PC 0x004AE910  Xbox 0x0015E770
CSWSPlayer* CServerExoApp::GetClientObjectByObjectId(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->GetClientObjectByObjectId(oidObject);
}
// PC 0x004AE920  Xbox 0x0015E780
CSWSPlayer* CServerExoApp::GetClientObjectByPlayerId(unsigned long nPlayerId,
                                                     unsigned char nGroup)
{
    return m_pcExoAppInternal->GetClientObjectByPlayerId(nPlayerId, nGroup);
}

// PC 0x004AE930  Xbox 0x0015E790
void CServerExoApp::InitiateModuleForPlayer(void* pData)
{
    m_pcExoAppInternal->InitiateModuleForPlayer(pData);
}
// PC 0x004AE940  Xbox 0x0015E7A0
void CServerExoApp::MovePlayerToArea(void* pData)
{
    m_pcExoAppInternal->MovePlayerToArea(pData);
}
// Dead code: not in the PC executable
BOOL CServerExoApp::GetIsControlledByPlayer(OBJECT_ID oidObject)
{
    return GetClientObjectByObjectId(oidObject) != NULL;
}
// PC 0x004AE950  Xbox 0x0015E7B0
BOOL CServerExoApp::GetFactionOfObject(OBJECT_ID oidObject, int* pnFaction)
{
    return m_pcExoAppInternal->GetFactionOfObject(oidObject, pnFaction);
}
// PC 0x004AE960  Xbox 0x0015E7C0
void CServerExoApp::TogglePauseState(unsigned char nPauseType)
{
    m_pcExoAppInternal->TogglePauseState(nPauseType);
}
// PC 0x004AE970  Xbox 0x0015E7D0
void CServerExoApp::SkipPastDialog(OBJECT_ID oidObject)
{
    m_pcExoAppInternal->SkipPastDialog(oidObject);
}
// PC 0x004AE980  Xbox 0x0015E7E0
BOOL CServerExoApp::GetPauseState(unsigned char nPauseType)
{
    return m_pcExoAppInternal->GetPauseState(nPauseType);
}
// PC 0x004AE990  Xbox 0x0015E7F0
unsigned char CServerExoApp::GetActivePauseState()
{
    return m_pcExoAppInternal->GetActivePauseState();
}
// PC 0x004AE9A0  Xbox 0x0015E800
void CServerExoApp::SetPauseState(unsigned char nPauseType, BOOL bPause)
{
    m_pcExoAppInternal->SetPauseState(nPauseType, bPause);
}
// PC 0x004AE9B0  Xbox 0x0015E810
void CServerExoApp::AddToExclusionList(OBJECT_ID oidObject,
                                      unsigned char nType)
{
    m_pcExoAppInternal->AddToExclusionList(oidObject, nType);
}
// PC 0x004AE9C0  Xbox 0x0015E820
void CServerExoApp::RemoveFromExclusionList(OBJECT_ID oidObject,
                                           unsigned char nType)
{
    m_pcExoAppInternal->RemoveFromExclusionList(oidObject, nType);
}
// PC 0x004AE9D0  Xbox 0x0015E830
CExoLinkedList<OBJECT_ID>* CServerExoApp::GetActiveExclusionList()
{
    return m_pcExoAppInternal->GetActiveExclusionList();
}
// Dead code: not in the PC executable
BOOL CServerExoApp::IsOnActiveExclusionList(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->IsOnActiveExclusionList(oidObject);
}
// PC 0x004AE9E0  Xbox 0x0015E840
unsigned long CServerExoApp::ResolvePlayerByFirstName(const CExoString& sFirstName)
{
    return m_pcExoAppInternal->ResolvePlayerByFirstName(sFirstName);
}
// PC 0x004AE9F0  Xbox 0x0015E850
int CServerExoApp::GetDifficultyOption(int nOption)
{
    return m_pcExoAppInternal->GetDifficultyOption(nOption);
}
// PC 0x004AEA00  Xbox 0x0015E860
void CServerExoApp::AddCharListRequest(unsigned long nPlayerId)
{
    m_pcExoAppInternal->AddCharListRequest(nPlayerId);
}
// Dead code: not in the PC executable
BOOL CServerExoApp::IsOnExclusionList(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->IsOnExclusionList(oidObject);
}
// PC 0x004AEA10  Xbox 0x0015E870
OBJECT_ID CServerExoApp::GetFirstPCObject()
{
    return m_pcExoAppInternal->GetFirstPCObject();
}
// PC 0x004AEA20  Xbox 0x0015E880
OBJECT_ID CServerExoApp::GetNextPCObject()
{
    return m_pcExoAppInternal->GetNextPCObject();
}
// PC 0x004AEA30  Xbox 0x0015E890
OBJECT_ID CServerExoApp::ClientToServerObjectId(OBJECT_ID oidClient)
{
    return m_pcExoAppInternal->ClientToServerObjectId(oidClient);
}
// PC 0x004AEA40  Xbox 0x0015E8B0
int CServerExoApp::GetPlayerCreatureId()
{
    return m_pcExoAppInternal->GetPlayerCreatureId();
}

// Dead code: not in the PC executable
void CServerExoApp::MoveCreatureToPosition(OBJECT_ID oidCreature, const Vector& vPosition,
                                           OBJECT_ID oidArea)
{
    m_pcExoAppInternal->MoveCreatureToPosition(oidCreature, vPosition, oidArea);
}
// PC 0x004AEA50  Xbox 0x0015E8C0
float CServerExoApp::ComputeHeight(const CResRef& cAreaResRef,
                                   const Vector& vPosition, BOOL bUseFace)
{
    if (m_pcExoAppInternal->GetModule() != NULL)
    {
        CSWSArea* pArea = m_pcExoAppInternal->GetModule()->GetArea();
        if (pArea != NULL)
        {
            return pArea->ComputeHeight(vPosition, bUseFace, NULL);
        }
    }

    return 0.0f;
}
// PC 0x004AEAA0  Xbox 0x0015E910
void CServerExoApp::UpDatePlayerPosition(OBJECT_ID oidObject,
                                         const Vector& vPosition,
                                         const Vector& vOrientation)
{
    OBJECT_ID oidServer =
        m_pcExoAppInternal->ClientToServerObjectId(oidObject);
    m_pcExoAppInternal->UpDatePlayerPosition(oidServer, vPosition,
                                             vOrientation);
}
// PC 0x004AEAD0  Xbox 0x0015E940
void CServerExoApp::UpdateSubareasOnMoveTo(OBJECT_ID oidObject,
                                           const Vector& vFrom,
                                           const Vector& vTo)
{
    m_pcExoAppInternal->UpdateSubareasOnMoveTo(oidObject, vFrom, vTo);
}
// PC 0x004AEAE0  Xbox 0x0015E950
BOOL CServerExoApp::IsActionsPending(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->IsActionsPending(oidObject);
}

// Dead code: not in the PC executable
CSWSRoom* CServerExoApp::GetRoom(const CResRef& cArea, const Vector& vPosition)
{
    return m_pcExoAppInternal->GetModule()->GetArea()->GetRoom(vPosition, NULL);
}
// PC 0x004AEAF0  Xbox 0x0015E960
int CServerExoApp::GetRoomIndex(const CResRef& cAreaResRef,
                                const Vector& vPosition, BOOL bAllMaterials)
{
    int nRoomIndex = -1;
    if (m_pcExoAppInternal->GetModule() != NULL)
    {
        CSWSArea* pArea = m_pcExoAppInternal->GetModule()->GetArea();
        if (pArea != NULL)
        {
            nRoomIndex = pArea->GetRoomIndex(vPosition, bAllMaterials);
        }
    }

    return nRoomIndex;
}
// PC 0x004AEB40  Xbox 0x0015E9B0
BOOL CServerExoApp::CreatureAcquireItem(OBJECT_ID oidObject,
                                        const CResRef& cResRef)
{
    return m_pcExoAppInternal->CreatureAcquireItem(oidObject, cResRef);
}
#ifndef _XBOX
BOOL CServerExoApp::TestSafeLocation(OBJECT_ID oidObject,  // PC 0x004AEB50
                                     const Vector& vPosition)
{
    return m_pcExoAppInternal->TestSafeLocation(oidObject, vPosition);
}
// PC 0x004AEB60
BOOL CServerExoApp::ComputeSafeLocation(const Vector& vPosition, float fRadius,
                                        OBJECT_ID oidObject, BOOL bCheckLine,
                                        Vector* pvSafe)
{
    return m_pcExoAppInternal->ComputeSafeLocation(vPosition, fRadius,
                                                   oidObject, bCheckLine, pvSafe);
}
// PC 0x004AEB70
Vector CServerExoApp::GetNormalOfPoint(const Vector& vPosition)
{
    return m_pcExoAppInternal->GetNormalOfPoint(vPosition);
}
#endif
void CServerExoApp::ClearLastModuleFound()  // PC 0x004AEB90  Xbox 0x0015EA60
{
    m_pcExoAppInternal->ClearLastModuleFound();
}
// PC 0x004AEBA0  Xbox 0x0015EA70
void CServerExoApp::ClearAreaCache()
{
    m_pcExoAppInternal->ClearAreaCache();
}
// PC 0x004AEBB0  Xbox 0x0015EA80
BOOL CServerExoApp::ShrinkLineByCreatures(const Vector& vStart,
                                          const Vector& vEnd, Vector& vResult)
{
    return m_pcExoAppInternal->ShrinkLineByCreatures(vStart, vEnd, vResult);
}
// PC 0x004AEBC0  Xbox 0x0015EA90
void CServerExoApp::SetMoveToWorldTime(
    unsigned long nCalendarDay, unsigned char nHour, unsigned char nMinute,
    unsigned char nSecond, unsigned short nMillisecond, unsigned short nYear,
    unsigned short nMonth)
{
    m_pcExoAppInternal->SetMoveToWorldTime(
        nCalendarDay, nHour, nMinute, nSecond, nMillisecond, nYear, nMonth);
}
// PC 0x004AEBD0  Xbox 0x0015EAA0
void CServerExoApp::GetMoveToWorldTime(
    unsigned long& nCalendarDay, unsigned char& nHour, unsigned char& nMinute,
    unsigned char& nSecond, unsigned short& nMillisecond, unsigned short& nYear,
    unsigned short& nMonth)
{
    m_pcExoAppInternal->GetMoveToWorldTime(
        nCalendarDay, nHour, nMinute, nSecond, nMillisecond, nYear, nMonth);
}

// Dead code: not in the PC executable
unsigned long CServerExoApp::GetAutoSaveTimer()
{
    return m_pcExoAppInternal->m_nAutoSaveCalendarDay;
}

// Dead code: not in the PC executable
void CServerExoApp::SetAutoSaveTimer(unsigned long nCalendarDay, int nElapsedTime)
{
    m_pcExoAppInternal->m_nAutoSaveCalendarDay = nCalendarDay;
    m_pcExoAppInternal->m_nAutoSaveElapsedTime = nElapsedTime;
}
// PC 0x004AEBE0  Xbox 0x0015EAB0
BOOL CServerExoApp::GetModulePreviouslyVisited(const CExoString& sModule)
{
    return m_pcExoAppInternal->GetModulePreviouslyVisited(sModule);
}

// Dead code: not in the PC executable
BOOL CServerExoApp::HasEnoughDiskSpaceForSaveGame()
{
    return m_pcExoAppInternal->HasEnoughDiskSpaceForSaveGame();
}
// PC 0x004AEBF0
BOOL CServerExoApp::ExecuteLoadModule(const CExoString& sModule)
{
    return m_pcExoAppInternal->ExecuteLoadModule(sModule);
}

inline void CServerExoApp::DestroyExoAppInternal()
{
    if (m_pcExoAppInternal != NULL)
    {
        delete m_pcExoAppInternal;
        m_pcExoAppInternal = NULL;
    }
}
// PC 0x004015A0
inline void CServerExoApp::ShutDownToMainMenu()
{
}
// PC 0x004AEC00  Xbox 0x0015EAF0
CServerExoApp::CServerExoApp()
{
    m_pcExoAppInternal = new CServerExoAppInternal;
}
// PC 0x004AEC70  Xbox 0x0015EB70
CServerExoApp::~CServerExoApp()
{
    if (m_pcExoAppInternal != NULL)
    {
        delete m_pcExoAppInternal;
    }
}
// PC 0x004AEC90  Xbox 0x0015EB90
CServerInfo* CServerExoApp::GetServerInfo()
{
    return m_pcExoAppInternal->m_pServerInfo;
}
// PC 0x004AECA0  Xbox 0x0015EBA0
CExoLocString* CServerExoApp::GetModuleDescription()
{
    if (GetModule() != NULL)
    {
        return &m_pcExoAppInternal->GetModule()->m_sDescription;
    }

    return NULL;
}
// PC 0x004AECC0  Xbox 0x0015EBC0
void CServerExoApp::SetMoveToModulePending(BOOL bPending)
{
    m_pcExoAppInternal->m_bMoveToModulePending = bPending;
}
// Dead code: not in the PC executable
BOOL CServerExoApp::GetMoveToModulePending()
{
    return m_pcExoAppInternal->m_bMoveToModulePending;
}
// PC 0x004AECD0  Xbox 0x0015EBD0
void CServerExoApp::SetMoveToModuleString(const CExoString& sModule)
{
    m_pcExoAppInternal->m_sMoveToModule = sModule;
}
// Dead code: not in the PC executable
CExoString CServerExoApp::GetMoveToModuleString()
{
    return m_pcExoAppInternal->m_sMoveToModule;
}

// Dead code: not in the PC executable
BOOL CServerExoApp::GetExportAllCharactersPending()
{
    return m_pcExoAppInternal->m_bExportAllCharactersPending;
}
// PC 0x004AECE0  Xbox 0x0015EBE0
void CServerExoApp::SetExportAllCharactersPending(BOOL bPending)
{
    m_pcExoAppInternal->m_bExportAllCharactersPending = bPending;
}
// Dead code: not in the PC executable
BOOL CServerExoApp::ExportAllPlayers()
{
    return m_pcExoAppInternal->ExportAllPlayers();
}
// PC 0x004AECF0  Xbox 0x0015EBF0
BOOL CServerExoApp::GetLoadingModule()
{
    return m_pcExoAppInternal->m_bLoadingModule;
}
// PC 0x004AED00  Xbox 0x0015EC00
void CServerExoApp::SetLoadingModule(BOOL bLoading)
{
    m_pcExoAppInternal->m_bLoadingModule = bLoading;
}
// PC 0x004AED10  Xbox 0x0015EC10
void CServerExoApp::SetAutoSavePending(BOOL bPending)
{
    m_pcExoAppInternal->m_bAutoSavePending = bPending;
}
// PC 0x004AED20  Xbox 0x0015EC20
BOOL CServerExoApp::GetAutoSavePending()
{
    return m_pcExoAppInternal->m_bAutoSavePending;
}
// PC 0x004AED30  Xbox 0x0015EC30
void CServerExoApp::SetMoveToModuleStartWaypoint(const CExoString& sWaypoint)
{
    m_pcExoAppInternal->m_sMoveToModuleStartWaypoint = sWaypoint;
}
// PC 0x004AED40
CExoString CServerExoApp::GetMoveToModuleStartWaypoint()
{
    return m_pcExoAppInternal->m_sMoveToModuleStartWaypoint;
}
// PC 0x004AED70  Xbox 0x0015EC40
CGameObjectArray* CServerExoApp::GetObjectArray()
{
    return m_pcExoAppInternal->m_pObjectArray;
}
// PC 0x004AED80  Xbox 0x0015EC50
CServerAIMaster* CServerExoApp::GetServerAIMaster()
{
    return m_pcExoAppInternal->m_pServerAIMaster;
}
// PC 0x004AED90  Xbox 0x0015EC60
CExoLinkedList<CSWSClient>* CServerExoApp::GetPlayerList()
{
    return m_pcExoAppInternal->m_pPlayerList;
}
// PC 0x004AEDA0  Xbox 0x0015EC70
CNetLayer* CServerExoApp::GetNetLayer()
{
    return m_pcExoAppInternal->m_pNetLayer;
}
// PC 0x004AEDB0  Xbox 0x0015EC80
CSWSMessage* CServerExoApp::GetSWSMessage()
{
    return m_pcExoAppInternal->m_pSWSMessage;
}
// PC 0x004AEDC0  Xbox 0x0015EC90
CExoLinkedList<CSWSClient>* CServerExoApp::GetSysAdminList()
{
    return m_pcExoAppInternal->m_pSysAdminList;
}
// PC 0x004AEDD0  Xbox 0x0015ECA0
short CServerExoApp::GetServerMode()
{
    return m_pcExoAppInternal->m_nServerMode;
}
// PC 0x004AEDE0  Xbox 0x0015ECB0
CWorldTimer* CServerExoApp::GetWorldTimer()
{
    return m_pcExoAppInternal->m_pWorldTimer;
}
// PC 0x004AEDF0  Xbox 0x0015ECC0
CWorldTimer* CServerExoApp::GetTimestopTimer()
{
    return m_pcExoAppInternal->m_pTimestopTimer;
}
// PC 0x004AEE00  Xbox 0x0015ECD0
CWorldTimer* CServerExoApp::GetPauseTimer()
{
    return m_pcExoAppInternal->m_pPauseTimer;
}
// PC 0x004AEE10  Xbox 0x0015ECE0
void CServerExoApp::SetDebugMode(int nDebugMode)
{
    m_pcExoAppInternal->m_nDebugMode = nDebugMode;
}
// PC 0x004AEE20  Xbox 0x0015ECF0
BOOL CServerExoApp::GetDebugMode()
{
    return m_pcExoAppInternal->m_nDebugMode;
}
// PC 0x004AEE30  Xbox 0x0015ED00
CConnectionLib* CServerExoApp::GetConnectionLib()
{
    return m_pcExoAppInternal->m_pConnectionLib;
}
// PC 0x004AEE40  Xbox 0x0015ED10
BOOL CServerExoApp::IsInjured(OBJECT_ID oidObject)
{
    OBJECT_ID oidServer =
        m_pcExoAppInternal->ClientToServerObjectId(oidObject);
    return m_pcExoAppInternal->IsInjured(oidServer);
}
// PC 0x004AEE60  Xbox 0x0015ED30
CSWGlobalVariableTable* CServerExoApp::GetGlobalVariableTable()
{
    return &m_pcExoAppInternal->m_globalVariableTable;
}

// Dead code: not in the PC executable
void CServerExoApp::DebugValidatePosition(OBJECT_ID oidArea, OBJECT_ID oidCreature,
                                          const Vector& vPosition)
{
    m_pcExoAppInternal->DebugValidatePosition(oidArea, oidCreature, vPosition);
}
// Dead code: not in the PC executable
void CServerExoApp::SetCreatureFollowing(OBJECT_ID oidCreature,
                                         OBJECT_ID oidTarget, BOOL bRun,
                                         const Vector& vDestination)
{
    CSWSCreature* pCreature =
        m_pcExoAppInternal->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->ClearAllActions(TRUE);
        if (m_pcExoAppInternal->GetGameObject(oidTarget) != NULL)
        {
            BOOL bStarted = FALSE;
            Vector vPosition = pCreature->m_vPosition;
            pCreature->AddAction(CSWSObject::ACTION_FORCE_FOLLOW_OBJECT,
                CSWSObject::ACTION_GROUP_NEW,
                CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                CSWSObject::ACTION_PARAM_INTEGER, &bRun,
                CSWSObject::ACTION_PARAM_FLOAT, (void*)&vDestination.m_fX,
                CSWSObject::ACTION_PARAM_FLOAT, (void*)&vDestination.m_fY,
                CSWSObject::ACTION_PARAM_INTEGER, &bStarted,
                CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fX,
                CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fY,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
    }
}
// PC 0x004AEE70  Xbox 0x0015ED40
CSWPartyTable* CServerExoApp::GetPartyTable()
{
    return &m_pcExoAppInternal->m_partyTable;
}
// PC 0x004AEE80  Xbox 0x0015ED50
int CServerExoApp::TestDirectLine(OBJECT_ID oidObject,
                                  const CResRef& cAreaResRef,
                                  const Vector& vStart, const Vector& vEnd,
                                  const float& fDistance, float fWidth,
                                  int nFlags, CWalkHitInfo* pWalkHitInfo)
{
    CSWSArea* pArea;
    if (m_pcExoAppInternal->GetModule() != NULL)
    {
        pArea = m_pcExoAppInternal->GetModule()->GetArea();
    }

    OBJECT_ID oidServer =
        m_pcExoAppInternal->ClientToServerObjectId(oidObject);
    CSWSCreature* pCreature =
        m_pcExoAppInternal->GetCreatureByGameObjectID(oidServer);
    if (pCreature != NULL && pArea != NULL)
    {
        pArea->m_pSearchInfo = pCreature->m_pcPathfindInformation;
        return pArea->TestDirectLine(vStart, vEnd, fDistance, fWidth, nFlags,
                                     pWalkHitInfo);
    }

    return 0;
}
// PC 0x004AEF10  Xbox 0x0015EDE0
CPathfindInformation* CServerExoApp::GetCreaturePathfindInformation(
    OBJECT_ID oidObject)
{
    OBJECT_ID oidServer =
        m_pcExoAppInternal->ClientToServerObjectId(oidObject);
    CSWSCreature* pCreature =
        m_pcExoAppInternal->GetCreatureByGameObjectID(oidServer);
    if (pCreature != NULL)
    {
        return pCreature->m_pcPathfindInformation;
    }

    return NULL;
}
// PC 0x004AEF40  Xbox 0x0015EE10
void CServerExoApp::ClearAllActions(OBJECT_ID oidObject)
{
    CSWSCreature* pCreature =
        m_pcExoAppInternal->GetCreatureByGameObjectID(oidObject);
    if (pCreature != NULL)
    {
        pCreature->ClearAllActions(TRUE);
        pCreature->m_pcCombatRound->RemoveAllActions();
        pCreature->m_pcCombatRound->m_oidRoundTarget = OBJECT_INVALID;
        pCreature->m_oidAttemptedAttackTarget = OBJECT_INVALID;
        pCreature->m_oidAttackTarget = OBJECT_INVALID;
        pCreature->m_oidAttemptedSpellTarget = OBJECT_INVALID;
        pCreature->m_oidSpellTarget = OBJECT_INVALID;
    }
}
// PC 0x004AEFA0  Xbox 0x0015EE70
void CServerExoApp::ClearAllQueuedCombatActions(OBJECT_ID oidObject)
{
    CSWSCreature* pCreature =
        m_pcExoAppInternal->GetCreatureByGameObjectID(oidObject);
    if (pCreature != NULL)
    {
        pCreature->m_pcCombatRound->RemoveAllActions();
    }
}
// PC 0x004AEFC0  Xbox 0x0015EE90
CFactionManager* CServerExoApp::GetFactionManager()
{
    return m_pcExoAppInternal->m_pFactionManager;
}
// PC 0x004AEFD0  Xbox 0x0015EEA0
void CServerExoApp::SetLastConversation(const CExoString& sConversation)
{
    m_pcExoAppInternal->m_sLastConversation = sConversation;
}
#ifndef _XBOX
CExoString CServerExoApp::GetLastConversation()  // PC 0x004AEFE0  Xbox 0x0015EEB0
{
    return m_pcExoAppInternal->m_sLastConversation;
}
#endif
void CServerExoApp::SetActionConversation(BOOL bActionConversation)  // PC 0x004AF010  Xbox 0x0015EED0
{
    m_pcExoAppInternal->m_nActionConversation = bActionConversation;
}
// PC 0x004AF020  Xbox 0x0015EEE0
int CServerExoApp::GetActionConversation()
{
    return m_pcExoAppInternal->m_nActionConversation;
}
// PC 0x004AF030  Xbox 0x0015EEF0
void CServerExoApp::SetIgnoreConversationStartRange(BOOL bIgnore)
{
    m_pcExoAppInternal->m_bIgnoreConversationStartRange = bIgnore;
}
// PC 0x004AF040  Xbox 0x0015EF00
BOOL CServerExoApp::GetIgnoreConversationStartRange()
{
    return m_pcExoAppInternal->m_bIgnoreConversationStartRange;
}

// Dead code: not in the PC executable
void CServerExoApp::RunDeathSequence()
{
    m_pcExoAppInternal->RunDeathSequence();
}

// Dead code: not in the PC executable
void CServerExoApp::KillActiveCharacter()
{
    m_pcExoAppInternal->KillActiveCharacter();
}
// PC 0x004AF050  Xbox 0x0015EF10
BOOL CServerExoApp::GetLoadFromSaveGame()
{
    return m_pcExoAppInternal->m_bLoadFromSaveGame;
}
// PC 0x004AF060  Xbox 0x0015EF20
void CServerExoApp::SetLoadFromSaveGame(BOOL bLoadFromSaveGame)
{
    m_pcExoAppInternal->m_bLoadFromSaveGame = bLoadFromSaveGame;
}
// PC 0x004AF070  Xbox 0x0015EF30
BOOL CServerExoApp::GetButtonMashCheck()
{
    return m_pcExoAppInternal->m_bButtonMashCheck;
}
// PC 0x004AF080  Xbox 0x0015EF40
void CServerExoApp::SetButtonMashCheck(BOOL bButtonMashCheck)
{
    m_pcExoAppInternal->m_bButtonMashCheck = bButtonMashCheck;
}
// PC 0x004AF090  Xbox 0x0015EF50
void CServerExoApp::SetDoingStartNewModule(BOOL bDoingStartNewModule)
{
    m_pcExoAppInternal->m_bDoingStartNewModule = bDoingStartNewModule;
}
// PC 0x004AF0A0  Xbox 0x0015EF60
void CServerExoApp::SetMoveToPausedCalendarDay(unsigned long nCalendarDay)
{
    m_pcExoAppInternal->m_nMoveToPausedCalendarDay = nCalendarDay;
}
// PC 0x004AF0B0  Xbox 0x0015EF70
unsigned long CServerExoApp::GetMoveToPausedCalendarDay()
{
    return m_pcExoAppInternal->m_nMoveToPausedCalendarDay;
}
// PC 0x004AF0C0  Xbox 0x0015EF80
void CServerExoApp::SetMoveToPausedTimeOfDay(unsigned long nTimeOfDay)
{
    m_pcExoAppInternal->m_nMoveToPausedTimeOfDay = nTimeOfDay;
}
// PC 0x004AF0D0  Xbox 0x0015EF90
unsigned long CServerExoApp::GetMoveToPausedTimeOfDay()
{
    return m_pcExoAppInternal->m_nMoveToPausedTimeOfDay;
}
// PC 0x004AF0E0
void CServerExoApp::SetSaveGameName(const CExoString& sName)
{
#ifndef _XBOX
    m_pcExoAppInternal->m_sSaveGameName = sName;
#endif
}
// PC 0x005ED310  Xbox 0x0015E740
void CServerExoApp::Uninitialize()
{
    m_pcExoAppInternal->Uninitialize();
}
// PC 0x005ED990
unsigned long CServerExoApp::GetApplicationId()
{
    return g_pAppManager->m_nApplicationId;
}

#ifdef _XBOX
// Xbox 0x0015EAC0
CExoString CServerExoAppInternal::GetLastConversation()
{
    return m_sLastConversation;
}
// PC 0x004AEFE0  Xbox 0x0015EEB0
CExoString CServerExoApp::GetLastConversation()
{
    return m_pcExoAppInternal->GetLastConversation();
}
// Xbox 0x0015E9C0
BOOL CServerExoApp::TestSafeLocation(OBJECT_ID oidObject, Vector vPosition)
{
    return m_pcExoAppInternal->TestSafeLocation(oidObject, vPosition);
}
// Xbox 0x0015E9F0
BOOL CServerExoApp::ComputeSafeLocation(Vector vPosition, float fRadius,
                                        OBJECT_ID oidObject, BOOL bCheckLine,
                                        Vector* pvSafe)
{
    return m_pcExoAppInternal->ComputeSafeLocation(vPosition, fRadius,
                                                   oidObject, bCheckLine, pvSafe);
}
// Xbox 0x0015EA30
Vector CServerExoApp::GetNormalOfPoint(Vector vPosition)
{
    return m_pcExoAppInternal->GetNormalOfPoint(vPosition);
}
// Xbox 0x0015E8A0
BOOL CServerExoApp::DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints)
{
    return m_pcExoAppInternal->DebugValidatePath(oidCreature, bTempWayPoints);
}
// Xbox 0x0015EFA0
void CServerExoApp::SetHintTimers(unsigned long nHintTimer1, unsigned long nHintTimer2)
{
    CServerExoAppInternal* pInternal = m_pcExoAppInternal;
    pInternal->m_nAutoSaveElapsedTime = nHintTimer1;
    pInternal->m_bAutoSaveTimerExpired = nHintTimer2;
}
#endif

#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CServerExoApp::DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints)
{
    return m_pcExoAppInternal->DebugValidatePath(oidCreature, bTempWayPoints);
}
#endif

// Dead code: not in the PC executable
BOOL CServerExoApp::DebugValidatePath_Point(CSWSArea* pArea, const Vector& vPoint)
{
    return m_pcExoAppInternal->DebugValidatePath_Point(pArea, vPoint);
}

// Dead code: not in the PC executable
BOOL CServerExoApp::DebugValidatePath_Segment(CSWSArea* pArea, CPathfindInformation* pPathfind,
                                              const Vector& vStart, const Vector& vEnd)
{
    return m_pcExoAppInternal->DebugValidatePath_Segment(pArea, pPathfind, vStart, vEnd);
}

// Dead code: not in the PC executable
BOOL CServerExoApp::ChangePlayerGameObject(OBJECT_ID oidObject)
{
    return m_pcExoAppInternal->ChangePlayerGameObject(oidObject);
}

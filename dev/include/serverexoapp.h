#ifndef __SERVEREXOAPP_H__
#define __SERVEREXOAPP_H__

class CSWSObject;
class Vector;
#include "exobase.h"
#include "math3d.h"
#include "gameobjectarray.h"
#include "netlayer.h"

class CServerExoAppInternal;
class CServerInfo;
class CGameObject;
class CSWPartyTable;
class CGameObjectArray;
class CWorldTimer;
class CResRef;
class CWalkHitInfo;
class CPathfindInformation;
class CSWSModule;
class CSWSMessage;
class CSWSPlayer;
class CSWSItem;
class CSWSCreature;
class CSWSArea;
class CSWSTrigger;
class CSWSPlaceable;
class CSWSAreaOfEffectObject;
class CSWSWaypoint;
class CSWSEncounter;
class CSWSStore;
class CSWSDoor;
class CSWSSoundObject;
class CServerAIMaster;
class CFactionManager;
class CNetLayer;
class CConnectionLib;
class CServerInfo;
class CSWGlobalVariableTable;

class CSWSClient;
class CExoString;

inline void ServerExoAppTrace(const void*)
{
}

class CServerExoApp : public CBaseExoApp
{
public:
    CServerExoApp();
    ~CServerExoApp();
    void DestroyExoAppInternal();

    virtual void PlayerListChange(unsigned long nPlayerId, BOOL bAdded,
                                  BOOL bGuaranteed);
    virtual int HandleMessage(unsigned long nPlayerId, unsigned char* pMessage,
                              unsigned long nSize, BOOL bGuaranteed);
    virtual float GetFPS()  // PC 0x004AEC60  Xbox 0x0015EB60
    {
        return 100.0f;
    }
    virtual BOOL ContinueMessageProcessing();
    virtual CNetLayer* GetNetLayer();

    virtual void ShutDownToMainMenu();

    virtual CConnectionLib* GetConnectionLib();
    virtual CExoLocString* GetModuleDescription();
    virtual unsigned long GetApplicationId();
    virtual void SetApplicationIdsMatch(BOOL bMatch)  // PC 0x0060E760
    {
    }

    void Initialize();
    void Uninitialize();
    void SetForceUpdate();
    void StartServices(int nServices);
    void StopServices();
    void TogglePauseState(unsigned char nPauseType);
    CGameObject* GetGameObject(unsigned long oidObject);
    unsigned char GetActivePauseState();
    CSWPartyTable* GetPartyTable();
    CSWSModule* GetModule();
    CExoString GetModuleName();
    BOOL SaveGame(unsigned long nSlot, const CExoString& sName,
                  CSWSPlayer* pPlayer, BOOL bAutoSave);
    BOOL LoadGame(unsigned long nSlot, const CExoString& sName,
                  const CExoString& sModule, CSWSPlayer* pPlayer);
    BOOL LoadCharacterStart(unsigned char nType, CSWSPlayer* pPlayer,
                            CResRef cResRef, void* pData, unsigned long nSize);
    BOOL LoadCharacterFinish(CSWSPlayer* pPlayer, BOOL bSuccess);
    CSWSItem* GetItemByGameObjectID(unsigned long oidObject);
    CSWSCreature* GetCreatureByGameObjectID(unsigned long oidObject);
    CSWSModule* GetModuleByGameObjectID(unsigned long oidObject);
    CSWSArea* GetAreaByGameObjectID(unsigned long oidObject);
    CSWSTrigger* GetTriggerByGameObjectID(unsigned long oidObject);
    CSWSPlaceable* GetPlaceableByGameObjectID(unsigned long oidObject);
    CSWSStore* GetStoreByGameObjectID(unsigned long oidObject);
    CSWSDoor* GetDoorByGameObjectID(unsigned long oidObject);
    CSWSAreaOfEffectObject* GetAreaOfEffectByGameObjectID(
        unsigned long oidObject);
    CSWSWaypoint* GetWaypointByGameObjectID(unsigned long oidObject);
    CSWSEncounter* GetEncounterByGameObjectID(unsigned long oidObject);
    CSWSSoundObject* GetSoundObjectByGameObjectID(unsigned long oidObject);
    unsigned long GetPlayerIDByGameObjectID(unsigned long oidObject);
    int GetPlayerLanguage(unsigned long nPlayerId);
    int GetModuleLanguage();
    CWorldTimer* GetActiveTimer(unsigned long nTimer);
    BOOL MainLoop();
    void Shutdown(BOOL bExit, BOOL bSave);
    BOOL UnloadModule();
    BOOL LoadModule(const CExoString& sModule, CSWSPlayer* pPlayer);
    BOOL RunModule();
    CExoString GetPlayerListString();

    BOOL SendCharacterQuery(CSWSPlayer* pPlayer);
    BOOL StartNewModule(const CExoString& sModule);
    BOOL LoadPrimaryPlayer(CSWSPlayer* pPlayer);
    void OnCDChange();
    void OnExit();
    void OnGainFocus();
    void OnLostFocus();
    void OnVideoChange();
    BOOL IsOnActiveExclusionList(unsigned long oidObject);
    BOOL GetMoveToModulePending();
    CExoString GetMoveToModuleString();
    BOOL ExportAllPlayers();
    CSWSPlayer* GetClientObjectByObjectId(unsigned long oidObject);
    CSWSPlayer* GetClientObjectByPlayerId(unsigned long nPlayerId,
                                          unsigned char nGroup);
    BOOL ValidatePlayerLogin(void* pPlayerData);
    void InitiateModuleForPlayer(void* pData);
    void MovePlayerToArea(void* pData);
    BOOL GetIsControlledByPlayer(unsigned long oidObject);
    BOOL GetFactionOfObject(unsigned long oidObject, int* pnFaction);
    void SkipPastDialog(unsigned long oidObject);
    BOOL GetPauseState(unsigned char nPauseType);
    void SetPauseState(unsigned char nPauseType, BOOL bPause);
    void AddToExclusionList(unsigned long oidObject, unsigned char nType);
    void RemoveFromExclusionList(unsigned long oidObject, unsigned char nType);
    CExoLinkedList<unsigned long>* GetActiveExclusionList();
    unsigned long ResolvePlayerByFirstName(const CExoString& sFirstName);
    int GetDifficultyOption(int nOption);
    void AddCharListRequest(unsigned long nPlayerId);
    BOOL IsOnExclusionList(unsigned long oidObject);
    unsigned long GetFirstPCObject();
    unsigned long GetNextPCObject();
    unsigned long ClientToServerObjectId(unsigned long oidClient);
    int GetPlayerCreatureId();
    float ComputeHeight(const CResRef& cAreaResRef, const Vector& vPosition,
                        int nRoomIndex);
    void UpDatePlayerPosition(unsigned long oidObject, const Vector& vPosition,
                              const Vector& vOrientation);
    void UpdateSubareasOnMoveTo(unsigned long oidObject, const Vector& vFrom,
                                const Vector& vTo);
    int IsActionsPending(unsigned long oidObject);
    int GetRoomIndex(const CResRef& cAreaResRef, const Vector& vPosition,
                     int nFlags);
    int CreatureAcquireItem(unsigned long oidObject, const CResRef& cResRef);
#ifdef _XBOX
    int TestSafeLocation(unsigned long oidObject, Vector vPosition); BOOL ComputeSafeLocation(Vector vPosition, float fRadius, unsigned long oidObject, int nFlags, Vector* pvSafe); Vector GetNormalOfPoint(Vector vPosition); int DebugValidatePath(unsigned long oidCreature, BOOL bTempWayPoints); void SetHintTimers(unsigned long nHintTimer1, unsigned long nHintTimer2);
#else
    int TestSafeLocation(unsigned long oidObject, const Vector& vPosition); BOOL ComputeSafeLocation(const Vector& vPosition, float fRadius, unsigned long oidObject, int nFlags, Vector* pvSafe); Vector GetNormalOfPoint(const Vector& vPosition);
#endif
    int GetSurfaceMaterial(const CResRef& cAreaResRef, Vector vPosition,
                           int nRoomIndex);
    void ClearLastModuleFound();
    void ClearAreaCache();
    int ShrinkLineByCreatures(const Vector& vStart, const Vector& vEnd,
                              Vector& vResult);
    void SetMoveToWorldTime(unsigned long nCalendarDay, unsigned char nHour,
                           unsigned char nMinute, unsigned char nSecond,
                           unsigned short nMillisecond, unsigned short nYear,
                           unsigned short nMonth);
    void GetMoveToWorldTime(unsigned long& nCalendarDay, unsigned char& nHour,
                            unsigned char& nMinute, unsigned char& nSecond,
                            unsigned short& nMillisecond, unsigned short& nYear,
                            unsigned short& nMonth);
    int GetModulePreviouslyVisited(const CExoString& sModule);
    int ExecuteLoadModule(const CExoString& sModule);
    CServerInfo* GetServerInfo();
    void SetMoveToModulePending(BOOL bPending);
    void SetMoveToModuleString(const CExoString& sModule);
    void SetExportAllCharactersPending(BOOL bPending);
    BOOL GetLoadingModule();
    void SetLoadingModule(BOOL bLoading);
    void SetAutoSavePending(BOOL bPending);
    BOOL GetAutoSavePending();
    void SetMoveToModuleStartWaypoint(const CExoString& sWaypoint);
    CExoString GetMoveToModuleStartWaypoint();
    CGameObjectArray* GetObjectArray();
    CServerAIMaster* GetServerAIMaster();
    CExoLinkedList<CSWSClient>* GetPlayerList();
    CSWSMessage* GetSWSMessage();
    CExoLinkedList<CSWSClient>* GetSysAdminList();
    short GetServerMode();
    CWorldTimer* GetWorldTimer();
    CWorldTimer* GetTimestopTimer();
    CWorldTimer* GetPauseTimer();
    void SetDebugMode(int nDebugMode);
    BOOL GetDebugMode();
    int IsInjured(unsigned long oidObject);
    CSWGlobalVariableTable* GetGlobalVariableTable();
    void SetCreatureFollowing(unsigned long oidCreature, unsigned long oidTarget,
                              BOOL bRun, const Vector& vDestination);
    int TestDirectLine(unsigned long oidObject, const CResRef& cAreaResRef,
                       const Vector& vStart, const Vector& vEnd,
                       const float& fDistance, float fWidth, int nFlags,
                       CWalkHitInfo* pWalkHitInfo);
    CPathfindInformation* GetCreaturePathfindInformation(
        unsigned long oidObject);
    void ClearAllActions(unsigned long oidObject);
    void ClearAllQueuedCombatActions(unsigned long oidObject);
    CFactionManager* GetFactionManager();
    void SetLastConversation(const CExoString& sConversation);
    CExoString GetLastConversation();
    void SetActionConversation(BOOL bActionConversation);
    int GetActionConversation();
    void SetIgnoreConversationStartRange(BOOL bIgnore);
    int GetIgnoreConversationStartRange();
    int GetLoadFromSaveGame();
    void SetLoadFromSaveGame(BOOL bLoadFromSaveGame);
    int GetButtonMashCheck();
    void SetButtonMashCheck(BOOL bButtonMashCheck);
    void SetDoingStartNewModule(BOOL bDoingStartNewModule);
    void SetMoveToPausedCalendarDay(unsigned long nCalendarDay);
    unsigned long GetMoveToPausedCalendarDay();
    void SetMoveToPausedTimeOfDay(unsigned long nTimeOfDay);
    unsigned long GetMoveToPausedTimeOfDay();
    void SetSaveGameName(const CExoString& sName);
    // PC 0x004B2820  Xbox 0x0001C420
    CSWSCreature* GetPlayerCreature()
    {
        ServerExoAppTrace(this);
        return GetCreatureByGameObjectID(GetPlayerCreatureId());
    }

    CServerExoAppInternal* GetExoAppInternal()
    {
        return m_pcExoAppInternal;
    }

    void SetReloadModuleWhenEmpty(BOOL bReload);
    CExoString GetBannedListString();
    void AddIPToBannedList(CExoString sIP);
    void AddPlayerNameToBannedList(CExoString sPlayerName);
    void AddCDKeyToBannedList(CExoString sCDKey);
    void RemoveIPFromBannedList(CExoString sIP);
    void RemovePlayerNameFromBannedList(CExoString sPlayerName);
    void RemoveCDKeyFromBannedList(CExoString sCDKey);

    CServerExoAppInternal* m_pcExoAppInternal;
};

extern int RenderPartyFollow;

#endif

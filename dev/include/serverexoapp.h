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

class CServerExoApp : public CBaseExoApp
{
public:
    CServerExoApp();
    ~CServerExoApp();
    void DestroyExoAppInternal();

    virtual void PlayerListChange(unsigned long nPlayerId, BOOL bAdded,
                                  BOOL bGuaranteed = FALSE);
    virtual int HandleMessage(unsigned long nPlayerId, unsigned char* pMessage,
                              unsigned long nSize, BOOL bGuaranteed);
    virtual float GetFPS()  // PC 0x004DC860 GOG 0x004DC520 Xbox 0x00171AB0
    {
        return 100.0f;
    }
    virtual BOOL ContinueMessageProcessing();
    virtual CNetLayer* GetNetLayer();

    virtual void ShutDownToMainMenu();

    virtual CConnectionLib* GetConnectionLib();
    virtual CExoLocString* GetModuleDescription();
    virtual unsigned long GetApplicationId();
    virtual void SetApplicationIdsMatch(BOOL bMatch)  // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    {
    }

    void Initialize();
    void Uninitialize();
    void RunDeathSequence();
    void SetForceUpdate();
    void StartServices(int nServices);
    void StopServices();
    void TogglePauseState(unsigned char nPauseType);
    CGameObject* GetGameObject(OBJECT_ID oidObject);
    unsigned char GetActivePauseState();
    CSWPartyTable* GetPartyTable();
    CSWSModule* GetModule();
    CExoString GetModuleName();
    BOOL SaveGame(unsigned long nSlot, const CExoString& sName,
                  CSWSPlayer* pPlayer, BOOL bAutoSave);
    BOOL LoadGame(unsigned long nSlot, const CExoString& sName,
                  const CExoString& sModule, CSWSPlayer* pPlayer = NULL);
    BOOL LoadCharacterStart(unsigned char nType, CSWSPlayer* pPlayer,
                            CResRef cResRef, void* pData = NULL, unsigned long nSize = 0);
    BOOL LoadCharacterFinish(CSWSPlayer* pPlayer, BOOL bSuccess);
    CSWSItem* GetItemByGameObjectID(OBJECT_ID oidObject);
    CSWSCreature* GetCreatureByGameObjectID(OBJECT_ID oidObject);
    CSWSModule* GetModuleByGameObjectID(OBJECT_ID oidObject);
    CSWSArea* GetAreaByGameObjectID(OBJECT_ID oidObject);
    CSWSTrigger* GetTriggerByGameObjectID(OBJECT_ID oidObject);
    CSWSPlaceable* GetPlaceableByGameObjectID(OBJECT_ID oidObject);
    CSWSStore* GetStoreByGameObjectID(OBJECT_ID oidObject);
    CSWSDoor* GetDoorByGameObjectID(OBJECT_ID oidObject);
    CSWSAreaOfEffectObject* GetAreaOfEffectByGameObjectID(
        OBJECT_ID oidObject);
    CSWSWaypoint* GetWaypointByGameObjectID(OBJECT_ID oidObject);
    CSWSEncounter* GetEncounterByGameObjectID(OBJECT_ID oidObject);
    CSWSSoundObject* GetSoundObjectByGameObjectID(OBJECT_ID oidObject);
    unsigned long GetPlayerIDByGameObjectID(OBJECT_ID oidObject);
    void ChangePlayerGameObject(OBJECT_ID oidObject);
    int GetPlayerLanguage(unsigned long nPlayerId);
    int GetModuleLanguage();
    CWorldTimer* GetActiveTimer(OBJECT_ID oidObject = OBJECT_INVALID);
    BOOL MainLoop();
    void Shutdown(BOOL bExit, BOOL bSave = FALSE);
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
    BOOL IsOnActiveExclusionList(OBJECT_ID oidObject);
    BOOL GetMoveToModulePending();
    unsigned __int64 GetSystemTimeAsDWORD64();
    CExoString GetMoveToModuleString();
    BOOL ExportAllPlayers();
    CSWSPlayer* GetClientObjectByObjectId(OBJECT_ID oidObject);
    CSWSPlayer* GetClientObjectByPlayerId(unsigned long nPlayerId,
                                          unsigned char nGroup);
    BOOL ValidatePlayerLogin(void* pPlayerData);
    void InitiateModuleForPlayer(void* pData);
    void MovePlayerToArea(void* pData);
    BOOL GetIsControlledByPlayer(OBJECT_ID oidObject);
    BOOL GetFactionOfObject(OBJECT_ID oidObject, int* pnFaction);
    void SkipPastDialog(OBJECT_ID oidObject);
    BOOL GetPauseState(unsigned char nPauseType);
    void SetPauseState(unsigned char nPauseType, BOOL bPause);
    void AddToExclusionList(OBJECT_ID oidObject, unsigned char nType);
    void RemoveFromExclusionList(OBJECT_ID oidObject, unsigned char nType);
    CExoLinkedList<OBJECT_ID>* GetActiveExclusionList();
    unsigned long ResolvePlayerByFirstName(const CExoString& sFirstName);
    int GetDifficultyOption(int nOption);
    void AddCharListRequest(unsigned long nPlayerId);
    BOOL IsOnExclusionList(OBJECT_ID oidObject);
    OBJECT_ID GetFirstPCObject();
    OBJECT_ID GetNextPCObject();
    OBJECT_ID ClientToServerObjectId(OBJECT_ID oidClient);
    int GetPlayerCreatureId();
    float ComputeHeight(const CResRef& cAreaResRef, const Vector& vPosition,
                        BOOL bUseFace);
    void UpDatePlayerPosition(OBJECT_ID oidObject, const Vector& vPosition,
                              const Vector& vOrientation);
    void UpdateSubareasOnMoveTo(OBJECT_ID oidObject, const Vector& vFrom,
                                const Vector& vTo);
    BOOL IsActionsPending(OBJECT_ID oidObject);
    class CSWSRoom* GetRoom(const CResRef& cAreaResRef, const Vector& vPosition);
    int GetRoomIndex(const CResRef& cAreaResRef, const Vector& vPosition,
                     BOOL bAllMaterials);
    BOOL CreatureAcquireItem(OBJECT_ID oidObject, const CResRef& cResRef);
    BOOL DebugValidatePath_Segment(CSWSArea* pArea, CPathfindInformation* pPathfind,
                                   const Vector& vStart, const Vector& vEnd);
#ifdef _XBOX
    BOOL TestSafeLocation(OBJECT_ID oidObject, const Vector& vPosition); BOOL ComputeSafeLocation(const Vector& vPosition, float fRadius, OBJECT_ID oidObject, BOOL bCheckLine, Vector* pvSafe); Vector GetNormalOfPoint(const Vector& vPosition); int DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints); void SetHintTimers(unsigned long nHintTimer1, unsigned long nHintTimer2);
#else
    BOOL TestSafeLocation(OBJECT_ID oidObject, const Vector& vPosition); BOOL ComputeSafeLocation(const Vector& vPosition, float fRadius, OBJECT_ID oidObject, BOOL bCheckLine, Vector* pvSafe); Vector GetNormalOfPoint(const Vector& vPosition); int DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints);
#endif
    int MoveCreatureToPosition(OBJECT_ID oidCreature, const Vector& vPosition, OBJECT_ID oidArea);
    int DebugValidatePosition(OBJECT_ID oidCreature, OBJECT_ID oidArea, const Vector& vPosition);
    void ClearLastModuleFound();
    BOOL DebugValidatePath_Point(CSWSArea* pArea, const Vector& vPoint);
    int GetCreatureMovedByPowerOrFeat(OBJECT_ID oidCreature, Vector& vPosition);
    BOOL GetExportAllCharactersPending();
    BOOL HasEnoughDiskSpaceForSaveGame();
    void ClearAreaCache();
    BOOL ShrinkLineByCreatures(const Vector& vStart, const Vector& vEnd,
                               Vector& vResult);
    void SetMoveToWorldTime(unsigned long nCalendarDay, unsigned char nHour,
                           unsigned char nMinute, unsigned char nSecond,
                           unsigned short nMillisecond, unsigned short nYear,
                           unsigned short nMonth);
    void GetMoveToWorldTime(unsigned long& nCalendarDay, unsigned char& nHour,
                            unsigned char& nMinute, unsigned char& nSecond,
                            unsigned short& nMillisecond, unsigned short& nYear,
                            unsigned short& nMonth);
    BOOL GetModulePreviouslyVisited(const CExoString& sModule);
    BOOL ExecuteLoadModule(const CExoString& sModule);
    CServerInfo* GetServerInfo();
    void SetMoveToModulePending(BOOL bPending);
    void SetMoveToModuleString(const CExoString& sModule);
    void SetExportAllCharactersPending(BOOL bPending);
    BOOL GetLoadingModule();
    void SetLoadingModule(BOOL bLoading);
    void SetAutoSavePending(BOOL bPending);
    BOOL GetAutoSavePending();
    unsigned long GetAutoSaveTimer();
    void SetAutoSaveTimer(unsigned long nTimer, BOOL bReset);
    void KillActiveCharacter();
    void DumpServerOptionsToLog();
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
    BOOL IsInjured(OBJECT_ID oidObject);
    CSWGlobalVariableTable* GetGlobalVariableTable();
    void SetCreatureFollowing(OBJECT_ID oidCreature, OBJECT_ID oidTarget,
                              BOOL bRun, const Vector& vDestination);
    int TestDirectLine(OBJECT_ID oidObject, const CResRef& cAreaResRef,
                       const Vector& vStart, const Vector& vEnd,
                       const float& fDistance, float fWidth, int nFlags,
                       CWalkHitInfo* pWalkHitInfo);
    CPathfindInformation* GetCreaturePathfindInformation(
        OBJECT_ID oidObject);
    void ClearAllActions(OBJECT_ID oidObject);
    void ClearAllQueuedCombatActions(OBJECT_ID oidObject);
    CFactionManager* GetFactionManager();
    void SetLastConversation(const CExoString& sConversation);
    CExoString GetLastConversation();
    void SetActionConversation(BOOL bActionConversation);
    int GetActionConversation();
    void SetIgnoreConversationStartRange(BOOL bIgnore);
    BOOL GetIgnoreConversationStartRange();
    BOOL GetLoadFromSaveGame();
    void SetLoadFromSaveGame(BOOL bLoadFromSaveGame);
    BOOL GetButtonMashCheck();
    void SetButtonMashCheck(BOOL bButtonMashCheck);
    void SetDoingStartNewModule(BOOL bDoingStartNewModule);
    void SetMoveToPausedCalendarDay(unsigned long nCalendarDay);
    unsigned long GetMoveToPausedCalendarDay();
    void SetMoveToPausedTimeOfDay(unsigned long nTimeOfDay);
    unsigned long GetMoveToPausedTimeOfDay();
    void SetSaveGameName(const CExoString& sName);
    // PC 0x004EA0F0 GOG 0x004EAE50 Xbox 0x0001B490
    CSWSCreature* GetPlayerCreature()
    {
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

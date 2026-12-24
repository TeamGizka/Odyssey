#ifndef __SERVEREXOAPPINTERNAL_H__
#define __SERVEREXOAPPINTERNAL_H__


#define SERVER_TEMP_DEATH_SAFE_RADIUS 5.0f
#define SERVER_TEMP_DEATH_MAX_DISTANCE_SQUARED 1600.0f

class C2DA;
class CResGFF;
class CResStruct;
class Vector;
#include "exobase.h"
#include "math3d.h"
#include "nwsvartable.h"
#include "partytables.h"
#include "gameobjectarray.h"

class CWorldTimer;
class CGameObjectArray;
class CGameObject;
class CResRef;
class CSWSModule;
class CSWSMessage;
class CSWSPlayer;
class CSWSItem;
class CSWSCreature;
class CSWSArea;
class CPathfindInformation;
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
class CServerInfo;
class CConnectionLib;
class CSWVirtualMachineCommands;




class CExoArrayList;
class CSWSClient;
class CExoString;
class CSWGlobalVariableTable;
class CSWPartyTable;

#ifndef _XBOX
#pragma pack(push, 4)
#endif

class CServerExoAppInternal
{
public:
    static const unsigned __int64 CCLIENTGAMEOBJECTUPDATETIME;
    static const int STRREF_DISCONNECT_SERVERSIDE;
    static const int STRREF_DISCONNECT_CLIENTSIDE;
    static const unsigned __int64 SHUTDOWN_TIMER_CLIENTCHARS;
    static const unsigned __int64 SHUTDOWN_TIMER_SERVERCHARS;
    static const unsigned __int64 SHUTDOWN_TIMER_WARNING1;
    static const unsigned __int64 SHUTDOWN_TIMER_WARNING2;
    static const int STRREF_LOGIN_FAIL_NOTALLOWLOCALVAULT;
    static const int STRREF_LOGIN_FAIL_NOTALLOWSERVERVAULT;
    static const int STRREF_LOGIN_FAIL_NOTALLOWEDTOUSECHAR;


    enum
    {
        DEFAULT_SAVE_SIZE = 3750000,
        DEFAULT_MODULE_SAVE_SIZE = 2500000
    };

    void SetEstimatedSaveSize(const CExoString& sModuleName, RESTYPE nModuleType);

    enum
    {
        PAUSE_STATE_PAUSED = 1,
        PAUSE_STATE_COMBAT = 2
    };



    enum
    {
        SHUTDOWN_CLIENT_LOOP_LIMIT = 256,
        SHUTDOWN_REPLY_TIMEOUT = 180000000,
        SHUTDOWN_IMMEDIATE_TIMEOUT = 1000000,


        SHUTDOWN_COMPLETE_TIMEOUT = 1,
        SHUTDOWN_MESSAGE_TIME_UNIT = 100000,


        SHUTDOWN_FIRST_WARNING_TIME = 60000000,
        SHUTDOWN_SECOND_WARNING_TIME = 30000000,
        SHUTDOWN_MICROSECONDS_PER_SECOND = 1000000
    };



    enum
    {
        PAUSE_TYPE_PAUSED_MASK = 0x01,
        PAUSE_TYPE_COMBAT_MASK = 0x02
    };

    struct SPauseStateFlags
    {
        unsigned char m_bPaused : 1;
        unsigned char m_bPausedByCombat : 1;
        unsigned char : 6;
    };

    union SPauseState
    {
        unsigned char m_nPauseState;
        SPauseStateFlags m_Flags;
    };




    enum
    {
        SERVER_MODE_IDLE = 0,
        SERVER_MODE_LOADING = 1,
        SERVER_MODE_RUNNING = 2
    };

    CServerExoAppInternal();
    ~CServerExoAppInternal();
    static CServerExoAppInternal* s_pServerExoAppInternal;

    CSWSModule* GetModule();
    CExoString GetModuleName();
    BOOL SaveGame(unsigned long nSlot, const CExoString& sName,
                  CSWSPlayer* pPlayer, BOOL bAutoSave);
    void StallEventSaveGame();
    BOOL LoadGame(unsigned long nSlot, const CExoString& sName,
                  const CExoString& sModule, CSWSPlayer* pPlayer = NULL);
    BOOL LoadCharacterStart(unsigned char nType, CSWSPlayer* pPlayer,
                            CResRef cResRef, void* pData = NULL, unsigned long nSize = 0);
    BOOL ValidatePlayerLogin(void* pPlayerData);
    BOOL LoadCharacterFinish(CSWSPlayer* pPlayer, BOOL bSuccess);
    BOOL LoadPrimaryPlayer(CSWSPlayer* pPlayer);
    CGameObject* GetGameObject(OBJECT_ID oidObject);





    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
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
    int GetPlayerLanguage(unsigned long nPlayerId);
    int GetModuleLanguage();
    BOOL AddPendingAuthorization(unsigned long nPlayerId);
    BOOL RemovePendingAuthorization(unsigned long nPlayerId);
    CWorldTimer* GetActiveTimer(OBJECT_ID oidObject = OBJECT_INVALID);
    int HandleMessage(unsigned long nPlayerId, unsigned char* pMessage,
                      unsigned long nSize, BOOL bGuaranteed);
    BOOL Initialize();
    BOOL CopyModuleToCurrentGame(const CExoString& sSource,
                                 const CExoString& sDestination,
                                 RESTYPE nFlags);
    void Uninitialize();
    void UpdateWindowTitle();
    BOOL MainLoop();
    void TempDeathUpdate();
    void PlayerListChange(unsigned long nPlayerId, BOOL bAdded, BOOL bGuaranteed);
    BOOL ContinueMessageProcessing();
    void Shutdown(BOOL bExit, BOOL bSave = FALSE);
    BOOL UnloadModule();
    BOOL LoadModule(const CExoString& sModule, CSWSPlayer* pPlayer);
    BOOL RunModule();


    enum
    {
        TEMP_DEATH_CHECK_INTERVAL = 1000,
        TEMP_DEATH_RECOVERY_DELAY = 5 * TEMP_DEATH_CHECK_INTERVAL
    };

    void SendExitingStartNewModuleMessage(BOOL bSuccess);
    BOOL SendEnteringStartNewModuleMessage();
    void SendStartStallEvent(unsigned long nEvent);
    void RunDeathSequence();
    CExoString GetPlayerListString();

    void InitializeNetLayer();
    void StartServices(int nServices);

    void StopServices();
    BOOL ExportAllPlayers();
    BOOL StorePlayerCharacters();
    unsigned long ValidateCreateServerCharacter(CSWSPlayer* pPlayer, void* pData, unsigned long nSize);
    BOOL StoreCurrentModule();
    void UpdateClientGameObjects(BOOL bForce);
    void MarkUpdateClientsForObject(OBJECT_ID oidObject);
    void UpdateClientGameObjectsForPlayer(CSWSPlayer* pPlayer, BOOL bForce,
                                          unsigned __int64 nTime = 0);
    void UpdateClientsForObject(OBJECT_ID oidObject);
    BOOL SendCharacterQuery(CSWSPlayer* pPlayer);
    CSWSPlayer* GetClientObjectByObjectId(OBJECT_ID oidObject);
    CSWSPlayer* GetClientObjectByPlayerId(unsigned long nPlayerId,
                                          unsigned char nGroup);
    void InitiateModuleForPlayer(void* pData);
    void MovePlayerToArea(void* pData);


    void OnCDChange();
    void OnExit();
    void OnGainFocus();
    void OnLostFocus();
    void OnVideoChange();
    BOOL GetFactionOfObject(OBJECT_ID oidObject, int* pnFaction);
    void TogglePauseState(unsigned char nPauseType);
    void SkipPastDialog(OBJECT_ID oidObject);
    BOOL GetPauseState(unsigned char nPauseType);
    unsigned char GetActivePauseState();
    void SetPauseState(unsigned char nPauseType, BOOL bPause);
    void ReprocessExclusionListActions(unsigned char nPauseType);
    void AddToExclusionList(OBJECT_ID oidObject, unsigned char nType);
    void RemoveFromExclusionList(OBJECT_ID oidObject, unsigned char nType);
    CExoLinkedList<OBJECT_ID>* GetActiveExclusionList();
    BOOL IsOnActiveExclusionList(OBJECT_ID oidObject);
    BOOL IsOnExclusionList(OBJECT_ID oidObject);
    unsigned long ResolvePlayerByFirstName(const CExoString& sFirstName);
    unsigned long GetPlayerIDByGameObjectID(OBJECT_ID oidObject);
    int GetDifficultyOption(int nOption);
    void AddCharListRequest(unsigned long nPlayerId);
    OBJECT_ID GetFirstPCObject();
    OBJECT_ID GetNextPCObject();
    OBJECT_ID ClientToServerObjectId(OBJECT_ID oidClient);
#ifdef _XBOX
    BOOL DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints); BOOL DebugValidatePath_Point(CSWSArea* pArea, Vector vPoint); BOOL DebugValidatePath_Segment(CSWSArea* pArea, CPathfindInformation* pPathfind, Vector vStart, Vector vEnd);
#else
    BOOL DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints); BOOL DebugValidatePath_Point(CSWSArea* pArea, const Vector& vPoint); BOOL DebugValidatePath_Segment(CSWSArea* pArea, CPathfindInformation* pPathfind, const Vector& vStart, const Vector& vEnd);
#endif
    int GetPlayerCreatureId();
    void UpDatePlayerPosition(OBJECT_ID oidObject, const Vector& vPosition,
                              const Vector& vOrientation);
    void UpdateSubareasOnMoveTo(OBJECT_ID oidObject, const Vector& vFrom,
                                const Vector& vTo);
    BOOL IsActionsPending(OBJECT_ID oidObject);
    BOOL CreatureAcquireItem(OBJECT_ID oidObject, const CResRef& cResRef);
    BOOL TestSafeLocation(OBJECT_ID oidObject, const Vector& vPosition); BOOL ComputeSafeLocation(const Vector& vPosition, float fRadius, OBJECT_ID oidObject, BOOL bCheckLine, Vector* pvSafe); Vector GetNormalOfPoint(const Vector& vPosition);
    void ClearLastModuleFound();
    void ClearAreaCache();
    BOOL ShrinkLineByCreatures(const Vector& vStart, const Vector& vEnd,
                               Vector& vResult);
    unsigned __int64 GetSystemTimeAsDWORD64();
    void SetMoveToWorldTime(unsigned long nCalendarDay, unsigned char nHour,
                           unsigned char nMinute, unsigned char nSecond,
                           unsigned short nMillisecond, unsigned short nYear,
                           unsigned short nMonth);
    void GetMoveToWorldTime(unsigned long& nCalendarDay, unsigned char& nHour,
                            unsigned char& nMinute, unsigned char& nSecond,
                            unsigned short& nMillisecond, unsigned short& nYear,
                            unsigned short& nMonth);
    BOOL GetModulePreviouslyVisited(const CExoString& sModule);
    void DoModuleEnterSaveCleanup(const CExoString& sModule, C2DA* p2DA);
    BOOL HasEnoughDiskSpaceForSaveGame();
    BOOL IncludeModuleInSave(const CExoString& sModule);
    BOOL ExecuteLoadModule(const CExoString& sModule);
    BOOL StartNewModule(const CExoString& sModule);
#ifdef _XBOX
    void DoPCAutosave(const CExoString& sModule, class KOTOR_LAUNCH_DATA& cLaunchData, C2DA* p2DA);
    BOOL IsMoveToModuleMinGlobalRim(); CExoString GetLastConversation();
#else
    void DoPCAutosave(const CExoString& sModule, C2DA* p2DA);
#endif
    BOOL IsInjured(OBJECT_ID oidObject);
    BOOL UpdateAutoSaveTimer();
    BOOL AutoSaveOnEnteringModule(const CExoString& sModule, C2DA* p2DA);
    BOOL UpdateLogHeartbeatTimer(unsigned __int64 nTime);
    int StartShutdownTimer(unsigned __int64 nTime, unsigned __int64 nDelay);
    BOOL UpdateShutdownTimer(unsigned __int64 nTime);
    void UpdateMapData();
    void ForceRunAreaOnExitScripts();
    void DumpServerOptionsToLog();

    void GetServerInfoFromIniFile();

    void DealWithLoadGameError(unsigned long nLoadErr);

    enum { LOAD_GAME_ERROR_COPY_MODULE = 5 };
    unsigned char m_aUnmapped0[0x10004];
    CServerInfo* m_pServerInfo;
    short m_nServerMode;

    CSWVirtualMachineCommands* m_pVirtualMachineCommands;
    CSWSMessage* m_pSWSMessage;

    BOOL m_bForceUpdate;

    unsigned long* m_pPendingAuthorization;

    CExoArrayList<unsigned long> m_lstClientDisconnectPending;

    unsigned __int64 m_nShutdownTimeout;
    unsigned __int64 m_nShutdownStartTime;
    unsigned __int64 m_nShutdownMessageDelay;
    CNetLayer* m_pNetLayer;
    CServerAIMaster* m_pServerAIMaster;
    CWorldTimer* m_pWorldTimer;
    CWorldTimer* m_pTimestopTimer;
    CWorldTimer* m_pPauseTimer;
    CFactionManager* m_pFactionManager;
    CConnectionLib* m_pConnectionLib;
    CGameObjectArray* m_pObjectArray;
    OBJECT_ID m_oidModule;
    CExoLinkedList<CSWSClient>* m_pPlayerList;
    CExoLinkedList<CSWSClient>* m_pSysAdminList;
    int m_nDebugMode;
    CExoLinkedList<OBJECT_ID>* m_pTimestopExclusionList;
    CExoLinkedList<OBJECT_ID>* m_pPauseExclusionList;
    SPauseState m_PauseState;
    BOOL m_bDoingStartNewModule;
    BOOL m_bMoveToModulePending;
    CExoString m_sMoveToModule;
    CExoString m_sMoveToModuleStartWaypoint;

    CExoString m_sModuleTransition;
    unsigned long m_nMoveToWorldCalendarDay;
    unsigned char m_nMoveToWorldHour;
    unsigned char m_nMoveToWorldMinute;
    unsigned char m_nMoveToWorldSecond;
    unsigned short m_nMoveToWorldMillisecond;
    unsigned short m_nMoveToWorldYear;
    unsigned short m_nMoveToWorldMonth;
    unsigned long m_nMoveToPausedTimeOfDay;
    unsigned long m_nMoveToPausedCalendarDay;
    BOOL m_bLoadingModule;
    BOOL m_bAutoSavePending;
    BOOL m_bExportAllCharactersPending;

    BOOL m_bNeedCharacterPending;
    BOOL m_bLoadFromSaveGame;

    unsigned long m_nEstimatedSaveSize;


    unsigned long m_nLastTempDeathUpdate;
    unsigned long m_nTempDeathCheckElapsed;
    unsigned long m_nTempDeathRecoveryElapsed;
    BOOL m_bButtonMashCheck;
    unsigned __int64 m_nMainLoopTimeBudget;
    unsigned __int64 m_nLastMainLoopTime;
    CExoArrayList<unsigned long> m_nCharListRequests;
    CExoLinkedListNode* m_pPCListPosition;
    CSWGlobalVariableTable m_globalVariableTable;
    CSWPartyTable m_partyTable;
    CExoString m_sLastConversation;
    int m_nActionConversation;
    BOOL m_bIgnoreConversationStartRange;
    OBJECT_ID m_oidLastModuleFound;
    CSWSModule* m_pLastModuleFound;
    OBJECT_ID m_oidAreaCache;
    CSWSArea* m_pAreaCache;



    unsigned long m_nAutoSaveCalendarDay;
    unsigned long m_nAutoSaveTimeOfDay;
    int m_nAutoSaveElapsedTime;
    int m_nAutoSaveLastTime;
    BOOL m_bAutoSaveTimerExpired;
#ifndef _XBOX
    CExoString m_sSaveGameName;
#endif
    void ChangePlayerGameObject(unsigned long);
    void DebugValidatePosition(unsigned long, unsigned long, const Vector&);
    BOOL GetLoadMinGlobalRim();
    void KillActiveCharacter();
    void MoveCreatureToPosition(unsigned long, const Vector&, unsigned long);
};

#ifndef _XBOX
#pragma pack(pop)
#endif

inline CGameObject* CServerExoAppInternal::GetGameObject(OBJECT_ID oidObject)
{
    CGameObject* pObject = NULL;
    m_pObjectArray->GetGameObject(oidObject, &pObject);
    return pObject;
}

class CStatusSummary
{
public:
    unsigned int m_bDisplaySPending : 1;
    unsigned int m_bSoundPending : 1;
    unsigned int m_bItemReceived : 1;
    unsigned int m_bItemLost : 1;
    unsigned int m_bJournal : 1;
    unsigned int m_bLevelUpSound : 1;
    unsigned int m_bNewQuestSound : 1;
    unsigned int m_bCompleteSound : 1;
    unsigned int m_bDarkAlignSound : 1;
    unsigned int m_bLightAlignSound : 1;
    unsigned int m_bCreditsNet : 1;
    unsigned int : 21;
    unsigned char m_nLightShift;
    unsigned char m_nDarkShift;
    int m_nCredits;
    int m_nExperience;
    int m_nStealthExperience;
    int m_nSuppressed;
    int m_nInfluenceGain;
    int m_nInfluenceLost;
    int m_nMaxForcePointsGain;
    int m_nMaxForcePointsLost;
    BOOL SaveToGFF(CResGFF* pRes, CResStruct& stStruct);
    int LoadFromGFF(CResGFF* pGFF, CResStruct& cStruct);
};

#endif

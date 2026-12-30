#ifndef _CCAMPAIGN_H_
#define _CCAMPAIGN_H_

#include "exobase.h"
#include "cobjectstorage.h"
#include "cvartable.h"

class CPlayerCreature;
class CArea;
class CMiniGame;
class CPathEngine;

// What the campaign is loading
#define CAMPAIGN_LOAD_NORMAL        0
#define CAMPAIGN_LOAD_JADEMASTER    1
#define CAMPAIGN_LOAD_NEW           2

// The save types of CCampaign::Save
#define SAVETYPE_NORMAL             0
#define SAVETYPE_PLOTPOINT          1
#define SAVETYPE_AUTOSAVE           2
#define SAVETYPE_COMBAT_RETRY       3
#define SAVETYPE_INPROGRESS         4

// The folder of the running game's files
#define CAMPAIGN_INPROGRESS         "INPROGRESS"

// The lines of conversation the campaign remembers
#define CAMPAIGN_MAX_CONVERSATION_HISTORY   100

// The effects and vectors of the area's visual settings a cutscene can change
#define CAMPAIGN_NUM_FX_FLOATS      26
#define CAMPAIGN_NUM_FX_VECTORS     5

class CGameEffect;
class CCreature;
class CCrowdObject;
class CAurCamera;
class CAurObject;
class Part;
class CCutsceneCamera;
class CInputTypeManager;
class CCutsceneStuntModelManager;
class Quaternion;

///////////////////////////////////////////////////////////////////////////////
//  CCombatRetryData
//
//  The campaign and area saved in memory before a fight, for a retry.
///////////////////////////////////////////////////////////////////////////////

class CCombatRetryData
{
public:
    CCombatRetryData()
    {
        m_pCampaignData = NULL;
        m_pAreaData = NULL;
        m_nAreaDataSize = 0;
        m_nCampaignDataSize = 0;
    }
    ~CCombatRetryData()
    {
        delete m_pAreaData;
        m_pAreaData = NULL;
        delete m_pCampaignData;
        m_pCampaignData = NULL;
    }

    void* m_pCampaignData;                  // +0
    void* m_pAreaData;                      // +4
    int m_nCampaignDataSize;                // +8
    int m_nAreaDataSize;                    // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CAreaCache
//
//  What the campaign keeps of an area it is not in: its tag, name and state.
///////////////////////////////////////////////////////////////////////////////

class CAreaCache
{
public:
    CAreaCache()
    {
        m_nState = 0;
        m_nVisits = 0;
        m_nHintsUsed = 0;
    }

    CResRef m_cResRef;                      // +0
    CExoString m_sTag;                      // +16
    CExoLocString m_lsName;                 // +28
    unsigned short m_nState;                // +48
    unsigned long m_nVisits;                // +52
    unsigned long m_nHintsUsed;             // +56
};

///////////////////////////////////////////////////////////////////////////////
//  CConversationHistoryElement
//
//  One line of conversation the player has heard.
///////////////////////////////////////////////////////////////////////////////

class CConversationHistoryElement
{
public:
    CExoLocString m_lsSpeaker;              // +0
    CExoLocString m_lsText;                 // +20
    CResRef m_cSoundBank;                   // +40
};

///////////////////////////////////////////////////////////////////////////////
//  CTagLookupEntry
//
//  One object of the tag lookup, sorted by the hash of its tag.
///////////////////////////////////////////////////////////////////////////////

class CTagLookupEntry
{
public:
    unsigned long m_nHash;                  // +0
    unsigned long m_oidObject;              // +4
    CExoString m_sTag;                      // +8
};

// Texts of the saved games, in the talk table
#define STRREF_AUTO_SAVE            57810
#define STRREF_SAVE_PLAYED_TIME     71143

///////////////////////////////////////////////////////////////////////////////
//  CCampaign
//
//  The running campaign: its areas, saves, cutscenes and minigames.
///////////////////////////////////////////////////////////////////////////////

class CCampaign : public CObjectStorage
{
public:
    void CutsceneCamExecuteScriptEvent(char* sEvent);
    CCampaign();
    ~CCampaign();
    int Load(const CExoString& sName);
    static int CopyToInProgress(const CExoString& sName, BOOL bCopy);
    BOOL LoadCampaignData(CResGFF* pGFF, const CExoString& sName);
    void SetMostRecentSavegame(char* sName);
    int LoadJadeMaster(const CExoString& sName);
    int New();
    CPlayerCreature* GetPlayerCreature();
    void DeactivateMiniGame();
    void DeactivateCurrentArea();
//
    void AddConversationString(const CExoLocString& lsSpeaker, CExoLocString lsText, const CResRef& cSoundBank);
    CArea* GetActiveArea();
    void SetRegisteredScript(const CResRef& cScript) { m_cRegisteredScript = cScript; }
    CPathEngine* GetPathEngine() { return m_pPathEngine; }
    BOOL SaveInProgress(int nSaveType);
    unsigned __int64 GetPlayedTime();
    BOOL DeleteOldestAutoSave(int& nNextNumber);
    BOOL Save(const CExoString& sName, int nSaveType);
    BOOL SaveGameExists(const wchar_t* sName);
    BOOL Delete(const wchar_t* sName);
    void GetFormattedPlayedTime(unsigned long* pHours, unsigned long* pMinutes, unsigned long* pSeconds);
    void OnDifficultyChange(unsigned long nDifficulty);
    BOOL SaveJadeMaster();
    void RunRegisteredScript();
    void CalculateRoom();
    void UpdateCamera();
    void CutsceneUnloadAnimatedCamera();
    void Update();
    void CutsceneWaitOnSoundReady(BOOL bWait);
    int GetAreaNumberByTag(const CExoString& sTag);
    void EndCutscene(BOOL bClearActions, BOOL bConversation, BOOL bKeepCamera);
    void SetActiveArea(unsigned long nArea, const CExoString& sWaypoint, unsigned long nStrRef);
    unsigned long GetHintsUsedByTag(const CExoString& sTag);
    void CreateStaticCResObjects(unsigned long nObjectType);
    void SetAreaVisitedByTag(const CExoString& sTag, unsigned long nVisits);
    CCreature* GetTotalCreature(unsigned long nIndex);
    CCrowdObject* GetCrowd(unsigned long nIndex);
    CArea* GetArea(unsigned long nIndex);
    unsigned short GetAreaStateByTag(const CExoString& sTag);
    unsigned long GetAreaVisitedByTag(const CExoString& sTag);
    void SetAreaStateByTag(const CExoString& sTag, unsigned short nState);
    void SetHintsUsedByTag(const CExoString& sTag, unsigned long nHintsUsed);
    void LaunchMiniGame(int nMissionGroup, int nWeapon1, int nWeapon2, bool bUnused1, int nUnused2, bool bUnused3, int* pStats, int nMission);
    void ActivateMiniGame(int nMissionGroup, bool bFromMenu, int nWeapon1, int nWeapon2, int nWeapon3);
    int GetLoadMovieID();
    void GetSavedGameImage(BOOL bFullScreen, BOOL bNow);
    void ActivateMiniGame(unsigned long nMissionGroup, CExoString& sAreaTag, CExoString& sWaypoint, bool bReserved, int nReserved, bool bFromMenu, int nWeapon1, int nWeapon2, int nWeapon3);
    void DeleteMiniGame();
    void AddObjectToTagLookup(const CExoString& sTag, unsigned long oidObject, unsigned long nGrowBy);
    void ClearTagLookup();
    unsigned long FindObjectInTagLookup(const CExoString& sTag, unsigned long nNth, int nObjectType);
    void StartCutscene(CObjectId oidConversationOwner, BOOL bConversation, BOOL bScript, float fSnapAngle, float fSnapRange, BOOL bEnableInput);
    CCutsceneCamera* GetCutsceneCameraBehavior();
    void CutscenePauseConversation();
    void CutsceneCameraAnimation(CExoString& sModel, CExoString& sAnimation, float fFOV, bool bLoopingAnimation, bool bPauseConversation);
    void CutsceneStuntModelAnimation(CObjectId& oidTarget, CExoString& sModel, CExoString& sAnimation, bool bLoopingAnimation, bool bMoveToOrigin, bool bPauseConversation, float fTargetScale);
    void StartPlayerIsDeadTimer();
    CGameEffect* Create2DAEffectByAnimation(int nAnimation, int nStyle);
    CGameEffect* Create2DAEffect(int n2DAEffect, int nRowIndex);
    float GetCurrentFXFloatValue(int nIndex);
    Vector GetCurrentFXVectorValue(int nIndex);
    void StoreFXStates();
    void RestoreFXStates(float fTime, int nBlendType);
    void CutscenePropLoad(CResRef& cResRef, CExoString& sPropTag);
    void CutscenePropUnload(CExoString& sPropTag);
    void CutscenePropAttach(CExoString& sPropTag, CExoString& sAttachTarget, CExoString& sPart);
    void CutscenePropDetach(CExoString& sPropTag);
    void CutscenePropSetPosition(CExoString& sPropTag, Vector vPosition);
    void CutscenePropSetOrientation(CExoString& sPropTag, const Quaternion& qOrientation);
    void CutscenePropPlayAnimation(CExoString& sPropTag, CExoString& sAnimation, BOOL bLooping);
    void CutsceneEnableAllTriggers(BOOL bEnable);
    void SetPendingNewArea(const CExoString& sAreaTag, const CExoString& sWayPoint);
    BOOL PolymorphPlayerToHenchman(int nHenchman);
    BOOL ImportPlayer(CExoString& sFileName, int nPolymorph);
    BOOL ExportPlayer(CExoString& sFileName);
    void StopLastConversationVO(unsigned short nAnimation);
    int GetDialogShotConstraintMinLength();
    void BeginLoadProgress();
    void Clean();
    void CutscenePropSetOrientation(CExoString&, Vector);
    void DestroyStaticCResObjects(unsigned long);
    void FinishedLoadProgress(); static CExoString GetLoadMovie();
    CExoString GetAreaNameByNumber(int);
    CExoString GetAreaNameByTag(CExoString&);
    unsigned short GetAreaStateByNumber(int);
    CExoString GetAreaTagByNumber(int);
    void PrepareSavedGameImage();
    void Restore();
    BOOL SaveCombatRetryToDisk(CExoString&);
    void SetAreaNameByNumber(int, CExoString&);
    void SetAreaStateByNumber(int, unsigned short);
    CScriptVarTable* GetVarTable() { return &m_cVarTable; }
    unsigned long GetActiveAreaIndex() { return m_oidActiveArea.GetIndex(); }
    CAurCamera* GetCamera() { return m_pCamera; }
    unsigned int GetTotalCreatureCount()
    {
        unsigned int nArea = m_oidActiveArea.GetArea();
        return GetListSize(nArea, OBJECT_TYPE_CREATURE, TRUE) + GetListSize(nArea, OBJECT_TYPE_CREATURE, FALSE);
    }

    static CExoString mruSave;

    CScriptVarTable m_cVarTable;            // +268
    unsigned char m_pReserved280[4];        // +280, not named yet
    CObjectId m_oidActiveArea;              // +284
    CMiniGame* m_pMiniGame;                 // +288
    CAurCamera* m_pCamera;                  // +292
    CResRef m_cResRef;                      // +296
    CResRef* m_pMiniGames;                  // +312, the minigames played
    unsigned long m_nNumMiniGames;          // +316
    int m_nHintNum;                         // +320
    int m_nLoadHintOverride;                // +324
    int m_nDeathHintOverride;               // +328
    CTagLookupEntry** m_pTagLookup;         // +332
    unsigned long m_nTagLookupSize;         // +336
    unsigned long m_nTagLookupAllocated;    // +340
    unsigned __int64 m_nStartTime;          // +344
    int GetChapter() { return m_nReserved416; }
    const CExoString& GetPendingAreaTag() { return m_sPendingAreaTag; }
    const CExoString& GetPendingWayPoint() { return m_sPendingWayPoint; }
    unsigned __int64 m_nTimePlayed;         // +352
    unsigned int m_nMinCombatDifficulty;    // +360
    int m_nReserved364;                     // +364, not named yet
    BOOL m_bAutoSavePlotPoint;               // +368
    BOOL m_bAutoSave;                        // +372
    BOOL m_bPendingNewArea;                  // +376
    CExoLocString m_lsAutoSavePlotPointName;    // +380
    CResRef m_cAutoSaveImage;               // +400
    int m_nReserved416;                     // +416, the chapter (GetChapter/SetChapter)
    int m_nPendingArea;                     // +420
    CExoString m_sPendingAreaTag;           // +424
    CExoString m_sPendingWayPoint;          // +436
    BOOL m_bLoadedFromAreaTransition;        // +448
    HANDLE m_hProgressThread;               // +452
    HANDLE m_hProgressEvent;                // +456
    int m_nReserved460;                     // +460, not named yet
    int m_nReserved464;                     // +464, not named yet
    int m_nReserved468;                     // +468, not named yet
    float m_fLoadProgress;                  // +472
    STRREF m_nLoadErrorStrRef;              // +476, the message of a failed load
    CPathEngine* m_pPathEngine;             // +480
    CGameObject* m_pConversationObject;     // +484, the object whose conversation runs
    float m_fViewAngle;                     // +488, the camera's view angle before the cutscene
    unsigned long m_nHexGridSize;           // +492, the cutscenes running
    unsigned long GetHexGridSize() const { return m_nHexGridSize; }
    unsigned int m_nConversationCutscenes;  // +496
    int m_nScriptCutscenes;                 // +500
    CExoLinkedList m_lDisabledTriggers;     // +504
    CAurObject* m_pAnimatedCamera;          // +516
    Part* m_pAnimatedCameraHook;            // +520
    CExoString m_sAnimatedCameraModel;      // +524
    float m_fAnimatedCameraTime;            // +536
    BOOL m_bAnimatedCameraPausedConversation;    // +540
    CExoArrayList<CAreaCache> m_aAreaCache; // +544
    BOOL m_bPlayerIsDeadTimer;               // +556
    unsigned __int64 m_nPlayerIsDeadTime;   // +560
    CInputTypeManager* m_pMiniGameInput;    // +568
    CInputTypeManager* m_pCutsceneInput;    // +572
    float m_pFXFloats[CAMPAIGN_NUM_FX_FLOATS];      // +576
    Vector m_pFXVectors[CAMPAIGN_NUM_FX_VECTORS];   // +680
    CExoArrayList<CConversationHistoryElement*> m_aConversationHistory; // +740
    int m_nConversationHistoryStart;        // +752
    int m_nLoadScreenIndex;                 // +756
    int m_nAreaTransitionMovie;             // +760
    CResRef m_cRegisteredScript;            // +764
    BOOL m_bRunningRegisteredScript;        // +780
    CCutsceneStuntModelManager* m_pStuntModelManager;   // +784
    CCombatRetryData* m_pCombatRetryData;   // +788
    BOOL m_bCombatStyleShoutOverride;        // +792
    int m_nCountYPound;                     // +796
    int m_nInGameLoopTab;                   // +800
    unsigned long m_oidLastConversationSpeaker; // +804
    CExoString m_sMostRecentSavePath;       // +808
    CExoString m_sMostRecentSave;           // +820
    int m_nDialogShotConstraint;            // +832
    BOOL m_bWaitOnSoundReady;                // +836
    unsigned __int64 m_nWaitOnSoundReadyTime;   // +840
    int m_nLoadType;                        // +848, CAMPAIGN_LOAD_
    BOOL m_bImportedPlayer;                  // +852
};

extern BOOL g_bInHenchmanPolymorph;

#endif

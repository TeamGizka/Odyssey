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

///////////////////////////////////////////////////////////////////////////////
//  CCampaign
//
//  The running campaign: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CGameEffect;
class CCreature;
class CAurCamera;
class CCutsceneCamera;
class Quaternion;

///////////////////////////////////////////////////////////////////////////////
//  CCombatRetryData
//
//  The campaign and area saved in memory before a fight, for a retry.
///////////////////////////////////////////////////////////////////////////////

class CCombatRetryData
{
public:
    ~CCombatRetryData();

    void* m_pCampaignData;                  // +0
    void* m_pAreaData;                      // +4
    int m_nCampaignDataSize;                // +8
    int m_nAreaDataSize;                    // +12
};

class CCampaign : public CObjectStorage
{
public:
    CPlayerCreature* GetPlayerCreature();
    void StoreFXStates();
    void SetPendingNewArea(const CExoString& sAreaTag, const CExoString& sWayPoint);
    CArea* GetActiveArea();
    unsigned short GetAreaStateByTag(CExoString& sAreaTag);
    void SetAreaStateByTag(const CExoString& sAreaTag, unsigned short nState);
    CCreature* GetTotalCreature(unsigned long nIndex);
    CGameEffect* Create2DAEffect(int n2DAEffect, int nRowIndex);
    void RunRegisteredScript();
    void OnDifficultyChange(unsigned int nDifficulty);
    unsigned __int64 GetPlayedTime();
    int GetAreaNumberByTag(const CExoString& sTag);
    BOOL Save(const CExoString& sName, int nSaveType);
    unsigned long FindObjectInTagLookup(const CExoString& sTag, unsigned long nNth, int nObjectType);
    void AddObjectToTagLookup(const CExoString& sTag, unsigned long oidObject, int bUnique);
    void ClearTagLookup();
    void EndCutscene(int bClearActions, int bSkipFade, int bResumeConversation);
    void StartCutscene(CObjectId oidConversationOwner, int bWideScreen, int bFade, float fSnapAngle, float fSnapRange, int bEnableInput);
    CCutsceneCamera* GetCutsceneCameraBehavior();
    void CutsceneWaitOnSoundReady(int bPause);
    void CutsceneEnableAllTriggers(int bEnable);
    void CutscenePropLoad(CResRef& cResRef, CExoString& sPropTag);
    void CutscenePropUnload(CExoString& sPropTag);
    void CutscenePropAttach(CExoString& sPropTag, CExoString& sAttachTarget, CExoString& sPart);
    void CutscenePropDetach(CExoString& sPropTag);
    void CutscenePropSetPosition(CExoString& sPropTag, Vector vPosition);
    void CutscenePropSetOrientation(CExoString& sPropTag, const Quaternion& qOrientation);
    void CutscenePropPlayAnimation(CExoString& sPropTag, CExoString& sAnimation, int bLooping);
    void CutsceneCameraAnimation(CExoString& sModel, CExoString& sAnimation, float fFOV, bool bLoopingAnimation, bool bPauseConversation);
    void CutsceneStuntModelAnimation(CObjectId& oidTarget, CExoString& sModel, CExoString& sAnimation, bool bLoopingAnimation, bool bMoveToOrigin, bool bPauseConversation, float fTargetScale);
    void AddConversationString(const CExoString& sSpeaker, CExoLocString lsText, const CResRef& cConversation);
    void AddConversationString(const CExoLocString& lsSpeaker, CExoLocString lsText, const CResRef& cConversation);
    void StopLastConversationVO(unsigned short nFadeTime);
    void PolymorphPlayerToHenchman(int nHenchman);
    void RestoreFXStates(float fTime, int nBlendType);
    void SaveJadeMaster();
    void ActivateMiniGame(unsigned int nMissionGroup, CExoString& sAreaTag, CExoString& sWaypoint, bool bUnused1, int nUnused2, bool bUnused3, int nWeapon1, int nWeapon2, int nWeapon3);
    CScriptVarTable* GetVarTable() { return &m_cVarTable; }

    CScriptVarTable m_cVarTable;            // +268
    unsigned char m_pReserved280[4];        // +280, not named yet
    CObjectId m_oidActiveArea;              // +284
    CMiniGame* m_pMiniGame;                 // +288
    CAurCamera* m_pCamera;                  // +292
    unsigned char m_pReserved296[28];       // +296, not named yet
    int m_nLoadHintOverride;                // +324
    int m_nDeathHintOverride;               // +328
    unsigned char m_pReserved332[36];       // +332, not named yet
    int m_bAutoSavePlotPoint;               // +368
    int m_bAutoSave;                        // +372
    unsigned char m_pReserved376[4];        // +376, not named yet
    CExoLocString m_lsAutoSavePlotPointName;    // +380
    CResRef m_cAutoSaveImage;               // +396
    int m_nReserved416;                     // +416, the chapter (GetChapter/SetChapter)
    unsigned char m_pReserved420[28];       // +420, not named yet
    int m_bLoadedFromAreaTransition;        // +448
    unsigned char m_pReserved452[28];       // +452, not named yet
    CPathEngine* m_pPathEngine;             // +480
    CGameObject* m_pConversationObject;     // +484, the object whose conversation runs
    unsigned char m_pReserved488[4];        // +488, not named yet
    unsigned long m_nHexGridSize;           // +492
    unsigned char m_pReserved496[4];        // +496, not named yet
    int m_nScriptCutscenes;                 // +500
    unsigned char m_pReserved504[12];       // +504, not named yet
    int m_bSkipConversationDelay;           // +516
    unsigned char m_pReserved520[240];      // +520, not named yet
    int m_nAreaTransitionMovie;             // +760
    CResRef m_cRegisteredScript;            // +764
    int m_nRunningRegisteredScript;         // +780
    unsigned char m_pReserved784[4];        // +784, not named yet
    CCombatRetryData* m_pCombatRetryData;   // +788
    int m_bCombatStyleShoutOverride;        // +792
    unsigned char m_pReserved796[4];        // +796, not named yet
    int m_nInGameLoopTab;                   // +800
    unsigned char m_pReserved804[28];       // +804, not named yet
    int m_nDialogShotConstraint;            // +832
    unsigned char m_pReserved836[12];       // +836, not named yet
    int m_nLoadType;                        // +848, CAMPAIGN_LOAD_
};

extern int g_bInHenchmanPolymorph;

#endif

#ifndef _CPLAYERCREATURE_H_
#define _CPLAYERCREATURE_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "CCreature.h"
#include "cstyledescriptor.h"
#include "camulet.h"
#include "cplayerstats.h"
#include "cjournal.h"
#include "cgem.h"

class CJournal;
class CArea;
class CTrigger;
class CCameraParameters;
class CActionTrigger;
class CGem;
class CStyleDescriptor;
class CCameraCombat;
class CAurBehavior;
class CInputTypeManager;
class CCamTransitionManager;
class CCameraKingdom;
class CCameraTrackFollower;
class CCameraFirstPerson;
class CFlyCamera;
class CCameraTransition;
class CCutsceneCamera;

#define PLAYER_NUM_HENCHMEN 13
#define HENCHMAN_NONE       255
// the player's own stats, after the creature's (STAT_)
#define STAT_BODY       4
#define STAT_MIND       5
#define STAT_SPIRIT     6

// the creature points one point of a player stat is worth
#define PLAYER_STAT_POINTS 10.0f

// the henchman whose quote depends on her form, and the quotes of her two forms
#define HENCHMAN_WILD_FLOWER                10
#define HENCHMAN_WILD_FLOWER_QUOTE          7
#define HENCHMAN_WILD_FLOWER_ALTERNATE_QUOTE 8
// the state types of a henchman (m_pStates, m_pAvailable)
#define HENCHMAN_NUM_STATE_TYPES 2U
// the states of a henchman, rows of henchstates.2da
#define HENCHMAN_STATE_UNAVAILABLE  0
#define HENCHMAN_STATE_AVAILABLE    1
#define HENCHMAN_STATE_LEFTPARTY    2
#define HENCHMAN_STATE_KIDNAPPED    3
#define HENCHMAN_STATE_DEFEATED     4
#define HENCHMAN_STATE_WAITING_OUTSIDE 5
// the tags of the henchmen's store and of the copy the player trades with
#define HENCHMAN_STORE_TAG          "j00h_henchstore"
#define HENCHMAN_STORE_COPY_TAG     "j00h_henchstorea"
// the combat log line of experience a script gives
#define COMBATLOG_MESSAGE_KILL_EXPERIENCE 13
#define COMBATLOG_MESSAGE_SCRIPT_EXPERIENCE 14
#define COMBATLOG_MESSAGE_MONEY 15

///////////////////////////////////////////////////////////////////////////////
//  CHenchmanInfo
//
//  What the player knows of one henchman.
///////////////////////////////////////////////////////////////////////////////

class CHenchmanInfo
{
public:




    CExoString m_sTag;                      // +0
    unsigned char m_pStates[4];             // +12, by henchman state type
    int m_pAvailable[2];                    // +16
    unsigned char m_nLevel;                 // +24
    unsigned char m_pReserved25[3];         // +25, not named yet
    CExoString m_sCombatScript;             // +28
    float m_fCombatTime;                    // +40
    int m_nCombatMode;                      // +44
    int m_nCombatModeType;                  // +48
    int m_nSupportEffect;                   // +52, of the level data
    int m_nSupportEffectParam;              // +56
    float m_fStatMax;                       // +60
    CObjectId m_oidHenchman;                // +64
    CResRef m_cTemplate;                    // +68
    int m_nPortraitType;                    // +84
    int m_nDescription;                     // +88
    STRREF m_nLockStrRef;                   // +92
    unsigned char m_nSubtype;               // +96
    unsigned char m_pReserved97[3];         // +97, not named yet
    BOOL m_bLevelDataPending;                // +100, the level data waits for the end of the combat
    CExoString m_sConversation;             // +104
    int m_nLeftPartyStrRef;                 // +116, why the henchman is away
    int m_nKidnappedStrRef;                 // +120
    int m_nDefeatedStrRef;                  // +124
    BOOL m_bDead;                            // +128, the henchman fell and waits to be raised
    BOOL m_bFollowPlayer;                    // +132
    int m_nAppearance;                      // +136
};

///////////////////////////////////////////////////////////////////////////////
//  CPlayerCreature
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//  CCamTransitionManager
//
//  The camera behaviours of the player and the moves between them.
///////////////////////////////////////////////////////////////////////////////

class CCamTransitionManager
{
public:
    CCamTransitionManager(CPlayerCreature* pPlayer);
    int GetCameraType() { return m_nCameraType; }
    ~CCamTransitionManager();

    void CleanTransitionInput();
    void CleanCameraPointer(int nType);
    void NewCameraPointer(int nType);
    void UpdateCameraPointers();
    void CheckPlayerIdle();
    void InitiateTransition(int nType, CCameraParameters* pParameters);
    void StartCombatEndTransition(CPlayerCreature* pPlayer);
    void SetPreviousPosition();
    float GetPreviousCameraPitch();
    float GetPreviousCameraYaw();
    void ReAttachPlayer();
    void EndTransition();
    int CheckCombatCamera(int nType, CPlayerCreature* pPlayer);
    void CleanCombatCameraShake();
    CCameraTransition* GetOrbitCamera() const { return m_pOrbitCamera; }

    int m_nCameraType;                      // +0, the BEHAVIOUR_TYPE_ in use
    int m_nPreviousCameraType;              // +4
    CCameraParameters* m_pParameters;       // +8
    bool m_bReserved12;                     // +12, not named yet
    bool m_bReserved13;                     // +13, not named yet
    bool m_bReserved14;                     // +14, not named yet
    CCameraCombat* m_pCombatCamera;         // +16
    CCameraCombat* GetCombatCamera() const { return m_pCombatCamera; }
    CCameraKingdom* m_pExploreCamera;       // +20
    CCameraKingdom* GetExploreCamera() const { return m_pExploreCamera; }
    CCameraTrackFollower* m_pTrackFollowerCamera;   // +24
    CCutsceneCamera* m_pDialogCamera;       // +28
    CCameraFirstPerson* m_pFirstPersonCamera;     // +32
    CFlyCamera* m_pFixedCamera;           // +36
    CCameraTransition* m_pOrbitCamera;           // +40
    CInputTypeManager* m_pTransitionInput;  // +44
    Vector m_vPreviousCameraPosition;       // +48
    Vector m_vPreviousPlayerPosition;       // +60
    float m_fPlayerAlpha;                   // +72
    float GetPlayerAlpha() const { return m_fPlayerAlpha; }
    int m_nReserved76;                      // +76, not named yet
    BOOL m_bInvulnerable;                    // +80
    int m_nReserved84;                      // +84, not named yet
    BOOL m_bLockCamera;                      // +88
    int m_nReserved92;                      // +92, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CFeedbackAccumulator
//
//  An amount gathered over several updates and shown in one floaty.
///////////////////////////////////////////////////////////////////////////////

class CFeedbackAccumulator
{
public:
    void ProcessFeedback(CCreature* pCreature);

    CFeedbackAccumulator() { m_nAmount = 0; }

    int m_nAmount;                          // +0
};

///////////////////////////////////////////////////////////////////////////////
//  CRewardFeedback
//
//  What the player gained and lost since the rewards were last shown.
///////////////////////////////////////////////////////////////////////////////

class CRewardFeedback
{
public:
    CFeedbackAccumulator m_cExperienceEarned;   // +0
    int GetExperienceEarned() const { return m_cExperienceEarned.m_nAmount; }
    int m_nMoneyEarned;                     // +4, the money gained outside the stores
    int GetMoneyEarned() const { return m_nMoneyEarned; }
    CExoArrayList<unsigned short> m_lAcquiredItems; // +8
    CExoArrayList<unsigned short> m_lLostItems;     // +20
    CExoArrayList<int> m_lNewStyles;               // +32

    void GetAcquiredItem(int nIndex, unsigned short& nItem, int& nCount);
    // PC 0x004A0A30
    void AddNewStyle(int nStyle)
    {
        m_lNewStyles.AddUnique(nStyle);
    }
    int GetNewStyle(int nIndex);
    void AddLostItem(unsigned short nItem)
    {
        m_lLostItems.Add(nItem);
    }
    int GetLostItem(int nIndex)
    {
        return m_lLostItems[nIndex];
    }
    void Clear()
    {
        m_cExperienceEarned.m_nAmount = 0;
        m_nMoneyEarned = 0;
        m_lAcquiredItems.RemoveAll(FALSE);
        m_lNewStyles.RemoveAll(FALSE);
        m_lLostItems.RemoveAll(FALSE);
    }
};

class CPlayerCreature : public CCreature
{
public:
    static const float IDLE_EFFECT_DELAY;   // the seconds the player idles before the alignment idle plays
    static const float COMBAT_RUN_OVERRIDE_MAX_DISTANCE;
    static const float COMBAT_RUN_OVERRIDE_MIN_DISTANCE;
    static const float COMBAT_RUN_OVERRIDE_TIME;

    CPlayerCreature();
    BOOL GetLevelUpDisabled() { return m_bLevelUpDisabled; }
    virtual ~CPlayerCreature();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual CCreature* AsCCreature() { return this; }
    virtual CPlayerCreature* AsCPlayerCreature() { return this; }
    virtual const CExoLocString& GetFullName() { return m_lsFullName; }  // PC 0x004EDAC0
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual void Deactivate(BOOL bKeepActive);
    virtual void SetDrunkBase(unsigned long nDrunk) { m_nDrunkBase = nDrunk; }  // PC 0x004EDAD0
    virtual unsigned long GetHealthBase() { return m_nHealthBase; }  // PC 0x004EDAE0
    virtual unsigned long GetChiBase() { return m_nChiBase; }  // PC 0x004EDAF0
    virtual void SetHealthBase(unsigned long nHealth);
    virtual void SetChiBase(unsigned long nChi);
    // PC 0x00423DE0
    unsigned long GetBody()
    {
        if (m_nBody < 1)
        {
            return 1;
        }
        return m_nBody;
    }
    // PC 0x00423E00
    unsigned long GetMind()
    {
        if (m_nMind < 1)
        {
            return 1;
        }
        return m_nMind;
    }
    // PC 0x00423E20
    unsigned long GetSpirit()
    {
        if (m_nSpirit < 1)
        {
            return 1;
        }
        return m_nSpirit;
    }
    virtual int GetCharm() { return m_nCharm + (int)ceil((GetBody() + GetMind()) * 0.5f); }  // PC 0x004EDB00
    // PC 0x004EDB80
    virtual int GetIntimidate()
    {
        return m_nIntimidate + (int)ceil((GetBody() + GetSpirit()) * 0.5f);
    }
    virtual void Transform(int nAppearance, int nHeadType);
    virtual int GetStatBase(int nStat);
    virtual void ModifyStatBase(int nStat, int nAmount, BOOL bForce);
    virtual void SetCombatState(int nCombatState);
    virtual BOOL GetUseCombatWalk();
    virtual void StyleSwitchProgression(int nStep, unsigned long nStyle, BOOL bForce);
    virtual BOOL CanAffordStyleSwitch(int nStyle, BOOL bForce);
    // PC 0x004EDC00
    virtual int GetIntuition()
    {
        return m_nIntuition + (int)ceil((GetSpirit() + GetMind()) * 0.5f);
    }
    virtual unsigned char GetGender() { return m_nGender; }  // PC 0x004EDC80
    virtual const CExoString& GetSoundSet() { return m_sSoundSet; }  // PC 0x004EDC90
    // PC 0x004EDCA0
    virtual CStyleDescriptor* GetCurrentStyleDescriptor()
    {
        return m_lStyles[m_nCurrentStyleIndex];
    }

    virtual BOOL ShouldPreventJitter() const;
    virtual Vector GetJitterPreviousMovement() const;
    virtual Vector GetJitterPreviousDesiredMovement() const;
    virtual int GetJitterFrameCount() const;
    virtual void ClearJittering();
    virtual void SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount);
    virtual void SetStuckThisFrame(BOOL bStuck);

    // PC 0x00426570
    CJournal* WipeJournal()
    {
        delete m_pJournal;
        m_pJournal = new CJournal(this);
        return m_pJournal;
    }
    void ClearPassiveSelection(BOOL bUpdatePanel);
    CObjectId GetSelectedObjectId();
    void OnExploreButtonAction();
    void RemoveBreadcrumbs();
    void ResetPhysicalStates();
    unsigned long GetMoney();
    void SetMoney(unsigned long nMoney, BOOL bFeedback);
    void AddMoney(unsigned long nMoney, BOOL bFeedback);
    void SubtractMoney(unsigned long nMoney);
    BOOL IsLevelUpPending();
    CExoString GetHenchmanBaseResref(int nHenchman);
    CExoString GetHenchmanResref(int nHenchman);
    BOOL GetHenchmanAvailable(int, int);
    void SetHenchmanLockStrRef(int nHenchman, unsigned long nStrRef);
    unsigned char GetHenchmanState(int, int);
    CExoString& GetHenchmanQuote(int nHenchman, BOOL bAlternate);
    int GetHenchmanLevel(int);
    BOOL IsValidCombatMode(int, int);
    int GetHenchmanCombatModeType(int);
    int GetHenchmanCombatMode(int);
    void SetHenchmanFollowPlayer(int nHenchman, BOOL bFollow);
    BOOL GetHenchmanFollowPlayer(int);
    void PlayHenchmanSupportTransitionAnimation(BOOL bEnter, CCreature* pHenchman);
    CResRef GetHenchmanPortrait(int nHenchman, int nSubtype);
    unsigned char GetCurrentHenchmanSubtype()
    {
        if (m_nCurrentHenchman != HENCHMAN_NONE)
        {
            return m_aHenchmen[m_nCurrentHenchman].m_nSubtype;
        }
        return 0;
    }
    // PC 0x004E6010
    BOOL IsCurrentHenchmanLocked() { return m_nCurrentHenchman != HENCHMAN_NONE ? m_bLockCurrentHenchman : FALSE; }
    int GetHenchmanDecription(int nHenchman);
    CObjectId GetCurrentHenchmenObjectId();
    void SetHenchmanPortraitType(int nHenchman, int nType);
    BOOL AcquireHenchmanStore();
    BOOL SaveHenchmanStore(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadHenchmanStore(CResGFF* pRes, CResStruct* pStruct);
    BOOL SetCombatCameraBehavior(int nBehavior);
    void SaveHenchmanData(CResGFF* pRes, CResStruct* pStruct);
    void LoadHenchmanData(CResGFF* pRes, CResStruct* pStruct);
    BOOL IsCurrentlySelectedHenchman(CCreature*);
    int GetHenchmanIndex(CCreature*);
    int GetHenchmanIndex(CExoString& sResRef);
    float GetCombatForwardRunOverrideFactor();
    CCreature* GetHenchmanObject(int nHenchman);
    CCreature* GetCurrentHenchmanObject() { return GetHenchmanObject(m_nCurrentHenchman); }
    void ControlPlayerAlpha();
    int GetAlignmentIdleEffect(int);
    CResRef GetAlignmentGuiRoom(int nAlignment);
    int GetAlignmentAnimation(int);
    void DoIdleEffect(int nAnimation);
    void SetTargetLock(BOOL bLock);
    void EnableCamAutoOrbit(int nOrbitTarget);
    void UpdateHeartbeatFeedback();
    void StopHeartbeatFeedback();
    void LockCurrentHenchman(BOOL bLock);
    // PC 0x0043F7A0
    BOOL GetHenchmanLevelDataPending(int nHenchman) { return nHenchman != HENCHMAN_NONE ? m_aHenchmen[nHenchman].m_bLevelDataPending : FALSE; }
    // PC 0x0043F7D0
    void SetHenchmanLevelDataPending(int nHenchman, BOOL bPending)
    {
        if (nHenchman != HENCHMAN_NONE)
        {
            m_aHenchmen[nHenchman].m_bLevelDataPending = bPending;
        }
    }
    void DoPassiveSelection();
    void UpdateBreadcrumbs();
    void DeactivateProjectiles();
    void DisplayRewards();
    CStyleDescriptor* GetMostPopularStyleDescriptor(int nType);
    int GetStyleIndexOfStyleID(unsigned long nStyleID);
    int CountGemsOfType(int);
    CAmulet& GetAmulet() { return m_cAmulet; }
    int GetGemIdFromItemId(int);
    CGem* RemoveGemFromRepository(int nIndex);
    CGem* GetGemFromRepository(int nGemId);
    CExoArrayList<CGem*>* GetGemRepository() { return &m_lGemRepository; }
    int GetIndexOfFirstGemFromRepository(int);
    BOOL IsGemRepositorySortedByPrice();
    BOOL CanEquipGem(int);
    int GetGemAlignmentStrRef(int);
    void InitHenchmen();
    void LoadHenchmanLevelData(int, CCreature*, BOOL);
    void SetHenchmanLevel(int nHenchman, int nLevel, BOOL bFeedback);
    void RestoreHenchmanStats(int nHenchman);
    void SetHenchmanLocationOnConversation(CObjectId oidSpeaker);
    void OverrideAllCombatAreas();
    int GetNumberOfHostilesInCombatArea();
    BOOL IsInCombatOverrideArea();
    float GetMaxDyingAnimLength();
    BOOL ShouldPlayCombatEndTransition();
    int GetUnlockedSpecialWeapons(int*);
    void StartCombatCameraTransition();
    void EndCombatCameraTransition();
    void PlayReadyToPauseAnimation();
    void PlaySoundSetOnHenchman(int nEntry);
    BOOL HandleHenchmanResurrection(CCreature* pHenchman);
    BOOL AdvanceLevelIfPossible();
    BOOL MoveGemFromAmuletToInventory(int nSlot);
    void FeedbackLostItem(unsigned short nItem, unsigned char nCount);
    void AddAcquiredItem(int nItemId) { m_cRewardFeedback.m_lAcquiredItems.Add(nItemId); }
    BOOL ActivateHenchman(int nHenchman, int nSubtype, Vector& vPosition, Vector& vOrientation, BOOL bCheckLine, CObjectId oidTarget, BOOL bNoEffect, BOOL bIgnoreLock);
    void CleanHenchmenCombatMode(int nHenchman, BOOL bPlayTransition);
    void CheckLevelUp();
    void UpdateHenchman();
    void AddCurrentExperience(unsigned long, int);
    void SetCurrentExperience(unsigned long nExperience);
    void SortGemRepositoryByPrice();
    BOOL MoveGemFromInventoryToAmulet(int nIndex, int nSlot);
    BOOL DeactivateHenchman(int nHenchman);
    void DeactivateAllHenchmen();
    void SetMiniGameAreaTag(const CExoString& sAreaTag) { m_sMiniGameAreaTag = sAreaTag; }
    void SetMiniGameWaypoint(const CExoString& sWaypoint) { m_sMiniGameWaypoint = sWaypoint; }
    void SetAreaFromTag(const CExoString& sAreaFromTag) { m_sAreaFromTag = sAreaFromTag; }  // name inferred: the setter form of SetMiniGameWaypoint beside it
    void ActivateHenchmenCombatMode(int nHenchman);
    void TransformHenchman(int nHenchman, int nNewHenchman);
    int SetCameraBehavior(int, CCameraParameters*);
    int RestoreDefRoomCameraBehavior();
    void SetCurrentlySelectedHenchman(unsigned char, unsigned char, CObjectId, CObjectId, BOOL);
    void Activate(CExoString const&);
    void MovePlayer(float fMoveX, float fMoveY, CActionTrigger const* pTrigger, BOOL bResetCamera);
    void HandleInputEvent(CActionTrigger* pTrigger);
    void SetHenchmanState(int nHenchman, int nType, int nState);
    void SetHenchmanCombatMode(int, int);
    void DoGUIEffect(int);
    int GetAlignmentGuiEffect(int);
    float GetCurrentCombatAreaCameraAngle();
    int GetHenchmanDefaultCombatMode(int);
    int GetHenchmanDefaultCombatModeType(int);
    int GetHenchmanLockStrRef(int);
    CExoString GetHenchmanRimName(int);
    float GetHenchmanStatMax(int);
    int GetHenchmanUnavailableMessage(int);
    int GetNumFollowersAttained();
    CStyleDescriptor* GetValidStyleDescriptor(int);
    // A stat log of the development builds; the body in the .cpp is compiled out.
    //
    void LogPlayerStat(const CExoString& sStat, int nValue);
    void RecommendedLevelUp(int);
    int RestorePrevCameraBehavior(CCameraParameters*);
    void SetExploreCombatState(int nCombatState);
    void SetHenchmanPortrait(int, CResRef);
    void SetHenchmanDead(int nHenchman) { m_aHenchmen[nHenchman].m_bDead = TRUE; }
    void SetHenchmanAppearance(int nHenchman, int nAppearance) { m_aHenchmen[nHenchman].m_nAppearance = nAppearance; }
    void UpdateCheckArea();
    class CPlayerControl* GetPlayerControl() { return (CPlayerControl*)m_pReserved2028; }
    void SetPlayerControl(CPlayerControl* pControl)
    {
        delete m_pReserved2028;
        m_pReserved2028 = (char*)pControl;
    }
    void SetAppearance(int nAppearance) { m_nAppearance = nAppearance; }
    void SetBody(int nBody) { m_nBody = nBody; }
    void SetMind(int nMind) { m_nMind = nMind; }
    void SetSpirit(int nSpirit) { m_nSpirit = nSpirit; }
    void SetCharm(int nCharm) { m_nCharm = nCharm; }
    void SetIntimidate(int nIntimidate) { m_nIntimidate = nIntimidate; }
    void SetIntuition(int nIntuition) { m_nIntuition = nIntuition; }
    void SetBonusStyle(int nStyleType, float fDamageModifier)
    {
        m_nBonusStyleType = nStyleType;
        m_fBonusStyleDamageModifier = fDamageModifier;
    }
    void SetFullName(const CExoString& sName) { m_lsFullName.SetString(sName); }
    void SetSoundSet(const CExoString& sSoundSet) { m_sSoundSet = sSoundSet; }
    CJournal* GetJournal() { return m_pJournal; }
    CPlayerStats* GetPlayerStats() { return &m_cPlayerStats; }
    CQuest* GetQuestByResRef(CResRef& cResRef)
    {
        if (m_pJournal != NULL)
        {
            return m_pJournal->GetQuestByResRef(cResRef);
        }
        return NULL;
    }

    CObjectId m_oidReserved2024;        // +2024, not named yet
    char* m_pReserved2028;              // +2028, not named yet
    CJournal* m_pJournal;               // +2032
    CExoLocString m_lsFullName;         // +2036
//
    unsigned long m_nExperience;        // +2056
    unsigned char m_nSkinColor, m_nHairColor, m_nTatoo1Color, m_nTatoo2Color; // +2060
    CStyleMapping m_cStyleMapping;      // +2064
    unsigned char m_pReserved2112[6];   // +2112, not named yet
    unsigned char m_nLevel;             // +2118
    unsigned char GetLevel() const { return m_nLevel; }
    unsigned char m_nClass;             // +2119
    unsigned char m_nDriveState;        // +2120
    int m_aEffectIcons[30][2];          // +2124, the flags and the count of each effect icon
    int m_nBody;                        // +2364
    int m_nMind;                        // +2368
    int m_nSpirit;                      // +2372
    int m_nHealthBase;                  // +2376
    int m_nChiBase;                     // +2380
    int m_nDrunkBase;                   // +2384
    int m_nReserved2388;                // +2388, not named yet
    unsigned int m_nUnspentStylePoints; // +2392
    unsigned char m_nGender;            // +2396
    int m_nMoney;                       // +2400
    CExoString m_sSoundSet;             // +2404
    int m_nExploreCombatState;          // +2416
    BOOL m_bTargetLock;                      // +2420
    BOOL GetTargetLock() const { return m_bTargetLock; }
    unsigned int m_nTargetFloaty;           // +2424
    unsigned int GetTargetFloaty() const { return m_nTargetFloaty; }
    int m_nReserved2428;                    // +2428, not named yet
    float m_fTurnInput, m_fLookInput, m_fPreviousTurnInput, m_fPreviousLookInput; // +2432, of the camera
    BOOL m_bInDialog;                    // +2448
    BOOL m_bRestoreCameraPending;        // +2452
    CAmulet m_cAmulet;                  // +2456
    CExoString m_sMiniGameAreaTag;      // +2524, the area a minigame returns to
    CExoString m_sMiniGameWaypoint;     // +2536
    CExoString m_sAreaFromTag;          // +2548
    BOOL m_bLevelUpFeedback;             // +2560, the level up floaty is still to show
    BOOL m_bLevelUpPending;              // +2564
    unsigned int m_nSelectionFloaty;    // +2568, the floaty element over the passive selection
    BOOL m_bSelectionFloaty;             // +2572
    CExoArrayList<CGem*> m_lGemRepository; // +2576
    CExoArrayList<unsigned long> m_lKnownRecipes; // +2588
    CHenchmanInfo m_aHenchmen[PLAYER_NUM_HENCHMEN]; // +2600
    unsigned char m_nCurrentHenchman;       // +4420
    unsigned char GetCurrentHenchman() const { return m_nCurrentHenchman; }
    unsigned char m_pReserved4421[3]; // +4421, not named yet
    CExoLinkedList m_lBreadcrumbs;      // +4424, the positions the henchman follows (Vector*)
    unsigned char m_pReserved4436[4];  // +4436, not named yet
    unsigned __int64 m_nLastBreadcrumbUpdate; // +4440
    unsigned __int64 m_nLastHenchmanUpdate; // +4448
    unsigned __int64 m_nCombatModeStartTime; // +4456, when the henchman took up the combat mode
    BOOL m_bLockCurrentHenchman;         // +4464
    unsigned char m_nPreviousHenchman;      // +4468, the henchman a support mode took the place of
    unsigned char GetPreviousHenchman() const { return m_nPreviousHenchman; }
    int m_nPreviousHenchmanSubtype;     // +4472
    CCamTransitionManager* m_pCamTransitionManager; // +4476
    CCamTransitionManager* GetCamTransitionManager() const { return m_pCamTransitionManager; }
    int m_nReserved4480;                // +4480, not named yet
    CPlayerStats m_cPlayerStats;        // +4484
    BOOL m_bCombatRetry;                 // +4548
    Vector m_vCombatRetryPosition;      // +4552
    Vector m_vCombatRetryOrientation;   // +4564
    CFeedbackAccumulator m_cExperienceFeedback; // +4576, the experience gained since the last feedback
    unsigned char m_pReserved4580[4];   // +4580, not named yet
    CRewardFeedback m_cRewardFeedback;  // +4584, the rewards since the last feedback
    int m_nBonusStyleType;              // +4628
    float m_fBonusStyleDamageModifier;  // +4632
    BOOL m_bPlaceableInUseRange;         // +4636
    int m_nRepeatedMoves;                   // +4640, the last move and how often it was repeated
    int m_nLastInput;                       // +4644
    int m_nLastAnimation;                   // +4648
    int m_nLastStyle;                       // +4652
    BOOL m_bLevelUpDisabled;             // +4656
    CObjectId m_oidSelectedObject;      // +4660
    int m_nSelectionNth;                    // +4664, which of the near objects is selected
    BOOL m_bSelectionCycled;                 // +4668
    BOOL m_bSelectHostile;                   // +4672
    BOOL m_bSelectionChanged;            // +4676
    float m_fRewardDelay;                   // +4680, the seconds before the rewards are shown
    float GetRewardDelay() const { return m_fRewardDelay; }
    int m_nIdleEffect;                      // +4684, the crust effect of the alignment idle
    int GetIdleEffect() const { return m_nIdleEffect; }
    int m_nIdleAnimation;               // +4688
    Vector m_vJitterPreviousMovement;   // +4692
    Vector m_vJitterPreviousDesiredMovement; // +4704
    int m_nJitterFrameCount;            // +4716
    BOOL m_bPreventJitter;               // +4720
    int m_nStuckFrames;                 // +4724
    BOOL m_bStuckWarped;                 // +4728
    CSoundCue m_cHeartbeatCue;          // +4732
    int m_nHeartbeatRumble;             // +4824
    int m_nReserved4828;                // +4828, not named yet
    int m_nReserved4832;                // +4832, not named yet
    BOOL m_bIgnoreCombatEndTransition;   // +4836
    int m_nAppearance;                  // +4840
    float m_fFocusTimeFactor;           // +4844, what the focus mode was entered with
};

#endif

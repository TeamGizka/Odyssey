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

class CJournal;
class CArea;
class CTrigger;
class CCameraParameters;
class CActionTrigger;
class CGem;
class CStyleDescriptor;
class CCameraCombat;

#define PLAYER_NUM_HENCHMEN 13

// the combat log line of experience a script gives
#define COMBATLOG_MESSAGE_SCRIPT_EXPERIENCE 14

///////////////////////////////////////////////////////////////////////////////
//  CHenchmanInfo
//
//  What the player knows of one henchman.
///////////////////////////////////////////////////////////////////////////////

class CHenchmanInfo
{
public:
    CHenchmanInfo()
    {
    }
    ~CHenchmanInfo()
    {
    }

    CExoString m_sTag;                      // +0
    unsigned char m_pReserved12[16];        // +12, not named yet
    CExoString m_sName;                     // +28
    unsigned char m_pReserved40[24];        // +40, not named yet
    CObjectId m_oidHenchman;                // +64
    CResRef m_cTemplate;                    // +68
    unsigned char m_pReserved84[12];        // +84, not named yet
    unsigned char m_nSubtype;               // +96
    unsigned char m_pReserved97[7];         // +97, not named yet
    CExoString m_sConversation;             // +104
    unsigned char m_pReserved116[20];       // +116, not named yet
    int m_nAppearance;                      // +136
};

///////////////////////////////////////////////////////////////////////////////
//  CPlayerCreature
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//  CPlayerCheats
//
//  The debug switches of the player: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CPlayerCheats
{
public:
    unsigned char m_pReserved0[16];         // +0, not named yet
    CCameraCombat* m_pCombatCamera;         // +16
    unsigned char m_pReserved20[60];        // +20, not named yet
    int m_bInvulnerable;                    // +80
    unsigned char m_pReserved84[4];         // +84, not named yet
    int m_bLockCamera;                      // +88
};

class CPlayerCreature : public CCreature
{
public:
    CPlayerCreature();
    virtual ~CPlayerCreature();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual CCreature* AsCCreature() { return this; }
    virtual CPlayerCreature* AsCPlayerCreature() { return this; }
    virtual const CExoString& GetFullName();
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual void Deactivate(int bKeepActive);
    virtual unsigned char GetGender();
    virtual unsigned long GetHealthBase();
    virtual unsigned long GetChiBase();
    virtual void SetHealthBase(unsigned int nHealth);
    virtual void SetChiBase(unsigned int nChi);
    virtual void SetDrunkBase(unsigned int nDrunk);
    virtual const CExoString& GetSoundSet();
    virtual void Transform(int nAppearance, int bInstant);
    virtual int GetStatBase(int nStat);
    virtual void ModifyStatBase(int nStat, int nAmount, int bForce);
    virtual void SetCombatState(int nCombatState);
    virtual BOOL GetUseCombatWalk();
    virtual BOOL StyleSwitchProgression(int nStep, unsigned long nStyle, int bForce);
    virtual BOOL CanAffordStyleSwitch(int nStyle, int bForce);
    virtual CStyleDescriptor* GetCurrentStyleDescriptor();
    virtual int GetCharm();
    virtual int GetIntimidate();
    virtual int GetIntuition();

    virtual BOOL ShouldPreventJitter() const;
    virtual Vector GetJitterPreviousMovement() const;
    virtual Vector GetJitterPreviousDesiredMovement() const;
    virtual int GetJitterFrameCount() const;
    virtual void ClearJittering();
    virtual void SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount);
    virtual void SetStuckThisFrame(int bStuck);

    CJournal* WipeJournal();
    int ClearPassiveSelection(int);
    CObjectId GetSelectedObjectId();
    void OnExploreButtonAction();
    int RemoveBreadcrumbs();
    int ResetPhysicalStates();
    int GetMoney();
    void SetMoney(unsigned long, int);
    int AddMoney(unsigned long, int);
    int SubtractMoney(unsigned long);
    BOOL IsLevelUpPending();
    CPlayerCreature* GetHenchmanBaseResref(int);
    CPlayerCreature* GetHenchmanResref(int);
    int GetHenchmanAvailable(int, int);
    int SetHenchmanLockStrRef(int, unsigned long);
    unsigned char GetHenchmanState(int, int);
    int GetHenchmanQuote(int, int);
    int GetHenchmanLevel(int);
    BOOL IsValidCombatMode(int, int);
    int GetHenchmanCombatModeType(int);
    int GetHenchmanCombatMode(int);
    int SetHenchmanFollowPlayer(int, int);
    int GetHenchmanFollowPlayer(int);
    int PlayHenchmanSupportTransitionAnimation(int, CCreature*);
    int GetHenchmanPortrait(int, int);
    int GetHenchmanDecription(int);
    CObjectId GetCurrentHenchmenObjectId();
    int SetHenchmanPortraitType(int, int);
    int AcquireHenchmanStore();
    int SaveHenchmanStore(CResGFF*, CResStruct*);
    int LoadHenchmanStore(CResGFF*, CResStruct*);
    int SetCombatCameraBehavior(int);
    unsigned char SaveHenchmanData(CResGFF*, CResStruct*);
    int LoadHenchmanData(CResGFF*, CResStruct*);
    BOOL IsCurrentlySelectedHenchman(CCreature*);
    int GetHenchmanIndex(CCreature*);
    int GetHenchmanIndex(CExoString&);
    float GetCombatForwardRunOverrideFactor();
    CCreature* GetHenchmanObject(int);
    int ControlPlayerAlpha();
    int GetAlignmentIdleEffect(int);
    int GetAlignmentGuiRoom(int);
    int GetAlignmentAnimation(int);
    unsigned char DoIdleEffect(int);
    int SetTargetLock(int);
    int EnableCamAutoOrbit(int);
    void UpdateHeartbeatFeedback();
    int StopHeartbeatFeedback();
    void LockCurrentHenchman(int);
    int DoPassiveSelection();
    unsigned char UpdateBreadcrumbs();
    CProjectile* DeactivateProjectiles();
    void DisplayRewards();
    int GetMostPopularStyleDescriptor(int);
    int GetStyleIndexOfStyleID(unsigned long);
    int CountGemsOfType(int);
    int GetGemIdFromItemId(int);
    int RemoveGemFromRepository(int);
    int GetGemFromRepository(int);
    int GetIndexOfFirstGemFromRepository(int);
    BOOL IsGemRepositorySortedByPrice();
    BOOL CanEquipGem(int);
    int GetGemAlignmentStrRef(int);
    void InitHenchmen();
    void LoadHenchmanLevelData(int, CCreature*, int);
    void SetHenchmanLevel(int, int, int);
    int RestoreHenchmanStats(int);
    int SetHenchmanLocationOnConversation(CObjectId);
    void OverrideAllCombatAreas();
    int GetNumberOfHostilesInCombatArea();
    BOOL IsInCombatOverrideArea();
    float GetMaxDyingAnimLength();
    BOOL ShouldPlayCombatEndTransition();
    int GetUnlockedSpecialWeapons(int*);
    void StartCombatCameraTransition();
    void EndCombatCameraTransition();
    int PlayReadyToPauseAnimation();
    int PlaySoundSetOnHenchman(int);
    int HandleHenchmanResurrection(CCreature*);
    int AdvanceLevelIfPossible();
    int MoveGemFromAmuletToInventory(int);
    int FeedbackLostItem(unsigned short, unsigned char); void AddAcquiredItem(int nItemId) { m_lAcquiredItems.Add(nItemId); }
    int ActivateHenchman(int, int, Vector&, Vector&, int, CObjectId, int, int);
    void CleanHenchmenCombatMode(int, int);
    void CheckLevelUp();
    unsigned char UpdateHenchman();
    void AddCurrentExperience(unsigned long, int);
    int SetCurrentExperience(unsigned long);
    void SortGemRepositoryByPrice();
    int MoveGemFromInventoryToAmulet(int, int);
    int DeactivateHenchman(int);
    int DeactivateAllHenchmen();
    void ActivateHenchmenCombatMode(int);
    int TransformHenchman(int, int);
    int SetCameraBehavior(int, CCameraParameters*);
    int RestoreDefRoomCameraBehavior();
    void SetCurrentlySelectedHenchman(unsigned char, unsigned char, CObjectId, CObjectId, int);
    void Activate(CExoString const&);
    void MovePlayer(float, float, CActionTrigger const*, int);
    int HandleInputEvent(CActionTrigger*);
    void SetHenchmanState(int, int, int);
    void SetHenchmanCombatMode(int, int);
    int DoGUIEffect(int);
    int GetAlignmentGuiEffect(int);
    int GetCurrentCombatAreaCameraAngle();
    int GetHenchmanDefaultCombatMode(int);
    int GetHenchmanDefaultCombatModeType(int);
    int GetHenchmanLockStrRef(int);
    int GetHenchmanRimName(int);
    int GetHenchmanStatMax(int);
    int GetHenchmanUnavailableMessage(int);
    int GetNumFollowersAttained();
    int GetValidStyleDescriptor(int);
    int LogPlayerStat(CExoString const&, int);
    int RecommendedLevelUp(int);
    int RestorePrevCameraBehavior(CCameraParameters*);
    int SetExploreCombatState(int);
    int SetHenchmanPortrait(int, CResRef);
    void SetHenchmanAppearance(int nHenchman, int nAppearance) { m_aHenchmen[nHenchman].m_nAppearance = nAppearance; }
    int GetBody() { return m_nBody < 1 ? 1 : m_nBody; }
    int GetMind() { return m_nMind < 1 ? 1 : m_nMind; }
    int GetSpirit() { return m_nSpirit < 1 ? 1 : m_nSpirit; }
    int UpdateCheckArea();
    void SetAppearance(int nAppearance) { m_nAppearance = nAppearance; }
    CQuest* GetQuestByResRef(CResRef& cResRef) { if (m_pJournal != NULL) { return m_pJournal->GetQuestByResRef(cResRef); } return NULL; }

    CObjectId m_oidSelectedObject;      // +2024
    unsigned char m_pReserved2028[4]; // +2028, not named yet
    CJournal* m_pJournal;               // +2032
    CExoString m_sFullName;             // +2036
    CObjectId m_oidPassiveSelection;    // +2048
    unsigned char m_pReserved2052[4]; // +2052, not named yet
    int m_nExperience;                  // +2056
    unsigned char m_pReserved2060[4]; // +2060, not named yet
    CStyleMapping m_cStyleMapping;      // +2064
    int m_nCombatStylePoints;           // +2108
    unsigned char m_pReserved2112[6];   // +2112, not named yet
    unsigned char m_nLevel;             // +2118
    unsigned char m_nClass;             // +2119
    unsigned char m_nDriveState;        // +2120
    unsigned char m_pReserved2121[243]; // +2121, not named yet
    int m_nBody;                        // +2364
    int m_nMind;                        // +2368
    int m_nSpirit;                      // +2372
    int m_nHealthBase;                  // +2376
    int m_nChiBase;                     // +2380
    int m_nDrunkBase;                   // +2384
    unsigned char m_pReserved2388[4]; // +2388, not named yet
    int m_nUnspentStylePoints;          // +2392
    unsigned char m_nGender;            // +2396
    int m_nMoney;                       // +2400
    CExoString m_sSoundSet;             // +2404
    unsigned char m_pReserved2416[8]; // +2416, not named yet
    CObjectId m_oidLastHenchman;        // +2424
    unsigned char m_pReserved2428[28]; // +2428, not named yet
    CAmulet m_cAmulet;                  // +2456
    CExoString m_sPortrait;             // +2524
    CExoString m_sHeadModel;            // +2536
    CExoString m_sAreaFromTag;          // +2548
    unsigned char m_pReserved2560[28]; // +2560, not named yet
    CExoArrayList<unsigned int> m_lKnownRecipes; // +2588
    CHenchmanInfo m_aHenchmen[PLAYER_NUM_HENCHMEN]; // +2600
    unsigned char m_nCurrentHenchman;   // +4420
    unsigned char m_pReserved4421[3]; // +4421, not named yet
    CExoLinkedList m_lFeedback;         // +4424
    unsigned char m_pReserved4436[28]; // +4436, not named yet
    int m_bLockCurrentHenchman;         // +4464
    unsigned char m_pReserved4468[8]; // +4468, not named yet
    CPlayerCheats* m_pCheats;           // +4476
    unsigned char m_pReserved4480[4]; // +4480, not named yet
    CPlayerStats m_cPlayerStats;        // +4484
    int m_bCombatRetry;                 // +4548
    Vector m_vCombatRetryPosition;      // +4552
    Vector m_vCombatRetryOrientation;   // +4564
    unsigned char m_pReserved4576[8]; // +4576, not named yet
    int m_nReserved4584;                // +4584, not named yet
    int m_nReserved4588;                // +4588, not named yet
    CExoArrayList<unsigned short> m_lAcquiredItems; // +4592, the items picked up since the last feedback
    CExoArrayList<unsigned short> m_lLostItems; // +4604, the items lost since the last feedback
    CExoArrayList<unsigned int> m_lNewStyles; // +4616, the styles learned since the last feedback
    int m_nBonusStyleType;              // +4628
    float m_fBonusStyleDamageModifier;  // +4632
    int m_bPlaceableInUseRange;         // +4636
    unsigned char m_pReserved4640[20]; // +4640, not named yet
    CObjectId m_oidCurrentHenchman;     // +4660
    unsigned char m_pReserved4664[28]; // +4664, not named yet
    Vector m_vJitterPreviousMovement;   // +4692
    Vector m_vJitterPreviousDesiredMovement; // +4704
    int m_nJitterFrameCount;            // +4716
    int m_bPreventJitter;               // +4720
    int m_nStuckFrames;                 // +4724
    int m_bStuckWarped;                 // +4728
    CSoundCue m_cVoiceCue;              // +4732
    unsigned char m_pReserved4824[12];    // +4824, not named yet
    int m_bIgnoreCombatEndTransition;   // +4836
    int m_nAppearance;                  // +4840
    unsigned char m_pReserved4844[4];     // +4844, not named yet
};

#endif

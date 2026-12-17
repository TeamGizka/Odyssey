#ifndef _CCREATURE_H_
#define _CCREATURE_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cgameobject.h"
#include "crescreature.h"
#include "crandomrewards.h"
#include "pathfind.h"
#include "cfocus.h"
#include "canimationcontroller.h"
#include "ctargetingsystem.h"

class CAurObject;
class CAurPart;
class CReplayAnimState;

// The stats of a creature, in the order of the damage types
#define STAT_HEALTH     0
#define STAT_CHI        1
#define STAT_FOCUS      2
#define STAT_DRUNK      3
class Part;
class CGameEffect;
class CForcedAction;
class CAnimation;
class CLIP;
class CBIP;
class C2DA;
class CStyleDescriptor;
class CStyleDescriptorSimple;
class CCreatureAppearance;
class CGem;
class CGroundPile;

enum ECreatureFootstep
{
    CREATURE_FOOTSTEP_LEFT = 0,
    CREATURE_FOOTSTEP_RIGHT = 1
};

enum ECreatureEmotions
{
    CREATURE_EMOTION_NONE = 0
};

///////////////////////////////////////////////////////////////////////////////
//  CCreature
///////////////////////////////////////////////////////////////////////////////

class CCreature : public CGameObject
{
public:
    CCreature();
    virtual ~CCreature();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual CCreature* AsCCreature() { return this; }
    virtual const CExoString& GetFullName();
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual int GetEffectResistance(unsigned long nEffectType, int nAmount, unsigned long oidCreator, int& nResisted);
    virtual void SetPositionFar(const Vector& vPosition, int bHeightCheck);
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CGameObject_Inventory* GetCGameObject_Inventory() { return &m_cInventory; }
    virtual CGameObject_AI* GetCGameObject_AI() { return &m_cAI; }
    virtual CGameObject_Effects* GetCGameObject_Effects() { return &m_cEffects; }
    virtual CGameObject_VisualEffects* GetCGameObject_VisualEffects() { return &m_cVisualEffects; }
    virtual CGameObject_SoundSource* GetCGameObject_SoundSource() { return &m_cSoundSource; }
    virtual void CreateStaticCResObject();
    virtual BOOL IsUpdateable();
    virtual BOOL IsActive();
    virtual void SetId(const CObjectId& oidSelf);
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual BOOL GetDead();
    virtual void Activate();
    virtual void Deactivate(int bKeepActive);
    virtual void Hilite();
    virtual void Unhilite();
    virtual CResRef* GetScript(int nScript);
    virtual unsigned char GetGender();
    virtual int GetAnimBase();
    virtual unsigned long GetAnimModFlags();
    virtual unsigned long GetAnimGroupsBlocked();
    virtual BOOL HasCollisionVolume();
    virtual float GetPersonalSpace();

    virtual int GetHealthBase();
    virtual int GetChiBase();
    virtual int GetFocusBase();
    virtual int GetDrunkBase();
    virtual void SetHealthBase(unsigned long nHealth);
    virtual void SetChiBase(unsigned long nChi);
    virtual void SetFocusBase(unsigned long nFocus);
    virtual void SetDrunkBase(unsigned long nDrunk);
    virtual const CExoString& GetSoundSet();
    virtual void Transform(int nAppearance, int bInstant);
    virtual CCreatureAppearance* LoadAnimBase(const CResRef& cResRef, unsigned char nAppearanceType);
    virtual int GetStatBase(int nStat);
    virtual void ModifyStatBase(int nStat, int nAmount, int bForce);
    virtual void SetCombatState(int nCombatState);
    virtual BOOL GetUseCombatWalk();
    virtual int GetCurrentStyle();
    virtual int GetCurrentStyleIndex();
    virtual unsigned char GetCurrentStyleLevel();
    virtual BOOL StartStyleSwitch(unsigned long nStyle, int bInstant, int bForce);
    virtual void FinishStyleSwitch(unsigned long nStyle);
    virtual BOOL StyleSwitchProgression(int nStep, unsigned long nStyle, int bForce);
    virtual void SetCurrentStyleLevel(unsigned char nLevel);
    virtual BOOL CanAffordStyleSwitch(int nStyle, int bForce);
    virtual CStyleDescriptor* GetCurrentStyleDescriptor();
    virtual void StartCombatMode();
    virtual BOOL LipSync(CLIP** ppLip, CBIP** ppBip);
    virtual int GetCharm();
    virtual int GetIntimidate();
    virtual int GetIntuition();
    virtual void UpdateIsAllowedToFade(bool bAllowed);

    int GetAppearanceType();
    int GetRank();
    int GetHeadType();
    int GetAutoBalance();
    static BOOL EnumWeapHooks(CAurPart*);
    void PlayLoopingSound(unsigned long, int);
    const Vector& GetDecalTint();
    void DeleteReplayModelAnimState();
    void SetOrientationFar(const Vector& vOrientation);
    int DeregisterCombatCallbacks();
    void SetAnimationSpeed(float, float);
    int GetFootPosition(ECreatureFootstep);
    int GetStat(int);
    BOOL IsStatChangeAllowed();
    static void CombatAnimationCallBack(CAurObject*, char*, void*, void*);
    void RemoveDyingEffect();
    void RemoveDeathEffect();
    static void EyeGlowCallBack(CAurObject*, char*, void*, void*);
    int GetUseRange(unsigned long, Vector&, float&);
    int SetAnimation(unsigned short, float, int, float, CAnimation*);
    int ForceMoveToPoint(CForcedAction*);
    BOOL IsLarge();
    void SetTimeFactorOverall(float);
    void SetTimeFactorProjectiles(float);
    BOOL IsTargetInYawRange(CGameObject*, int);
    int EndLookAt();
    int LookAt(unsigned long, float, int);
    int ModifyDamageChiGiven(int);
    int ModifyDamageFocusGiven(int);
    int ModifyDamageDrunkGiven(int);
    int ModifyDamageEffectGiven(int);
    int GetCurrentAnimation();
    int GetRequirementForStyle(int, int, int*);
    int DisableCreatureCombatAI(int);
    int DisableCreatureCombatAIFromScripting(int);
    float GetCombatProbabilities(int);
    void SetCombatProbabilities(float* pProbabilities);
    static int CompAurPart(void const*, void const*);
    int StopLipSync();
    int GetStatus(unsigned short);
    int GetStatus(unsigned short, unsigned long);
    int GetStatusFlag(unsigned short);
    int SetAggressivenessValue(unsigned short);
    int SetWalkAnimation();
    int AcquireWeapon(int, int, int);
    int GetFocusTimeMax();
    float GetFocusPacketsRemaining();
    int HealFocusToFull();
    int PlayHealSound();
    int PlayAttackSound();
    int SetEmotion(ECreatureEmotions, int, float);
    int DeleteAnimBaseSafe();
    void ResetAppearanceType();
    int SetCombatTemplate(unsigned short);
    BOOL GetIsNeutral();
    int DeactivateNeutralBehavior();
    BOOL GetNeutralCombatWalk();
    BOOL GetIsSelectedHenchman();
    BOOL GetIsHenchman();
    int CheckHexGrid();
    int RemoveStyleRIM(int);
    int SetPlotGiver(int);
    void SetTravelGiver(int);
    BOOL IsBossCreature();
    void ApplyPauseType();
    BOOL IsMoving();
    void ControlCreatureAlpha();
    int ResetHeight();
    int PlayAnimationBySpeed(int, int);
    int UnEquipWeapons();
    void ToggleWeaponStreak(int);
    void ModifyStyleResistanceBasedOnApperance();
    int LoadModelAnimState(CResGFF*, CResStruct*);
    int HandleLandingEvent();
    void HandleFootsteps(ECreatureFootstep, CAurObject*);
    BOOL IsInvulnerable(int);
    void SetChi(float, int);
    int SetFocus(float);
    int SetDrunk(float);
    int CheckPowerUps();
    static void CombatCollisionActivationCallBack(CAurObject*, char*, void*, void*);
    static void CombatCollisionDeactivationCallBack(CAurObject*, char*, void*, void*);
    int RemoveSlamVisualEffect();
    static int SlamVFXCallBack(CAurObject*, char*, void*, void*);
    BOOL SafePoint(Vector const&, int, unsigned long);
    int GetIsInUseRange(unsigned long, float, int, int);
    int ResolveBlockVisualEffects();
    void UpdateBlockVisualEffects();
    int ResolveBlockHitVisualEffect();
    int ResolveSound(int);
    BOOL IsValidCombatTarget(CCreature*);
    int LookAtNearestObject();
    int ModifyDamageHealthGiven(int);
    float ModifyDamageTaken(int, float, unsigned long, CObjectId, int, int, int&);
    int GetHasStyle(int);
    int GetStyleIndex(int);
    int GetStyle(int);
    int RemoveStyle(int);
    void SetCurrentStyle(int);
    int GetNumValidStyles();
    int UpdateCombatPosition(float);
    int SameCombatArea(CCreature*);
    int SameCombatArea(CObjectId);
    int SetStatus(unsigned short, int, unsigned long, float);
    void ClearEffect(int);
    int SetPauseAnimation(int);
    int AcquireMGWeapon(int, int, int);
    void AcquirePowerUp(int, int);
    int SetChiMode(int);
    float GetFocusTimeRemaining();
    int ResolveDamageAnimation(int, int, int, int, int*, int*);
    void RemoveNon2daStyles(int, C2DA*);
    int RemoveTemporaryStyle(int);
    int SetCombatForceAnimate(CCreature*, CCreature*);
    int SwitchToPreviousStyle();
    static int IlluminationCountR(Part*);
    static int IlluminationRestoreR(Part*, Vector*, unsigned long&);
    static void IlluminationSetR(Part*, Vector*, Vector*, unsigned long&);
    void IlluminationRestore();
    int IlluminationSet(Vector, float);
    void NormalizeHeight(float);
    int SetOrientation(Vector, int, int, float);
    int RegisterSoundCallbacks();
    unsigned char EquipWeapons(int);
    int LoadStyles(CResGFF*, CResStruct*);
    int SetAlignment(int);
    int UpdateSubareasOnJumpPosition(Vector, CObjectId);
    int UpdateSubareasOnMoveTo(Vector, Vector, int);
    CCreature* GetClosestTarget();
    int ResolveBlockEffects();
    void BreakBlock();
    int EndBlockEffects(int);
    int ResolveTextureReplace(int);
    int ResolveTransformation(int, int);
    BOOL IsStuntModelValid(CExoString const&, CAurObject*, int);
    int AddStyle(int, unsigned char);
    unsigned char ReorientToCombatTarget(CGameObject*, int, int);
    void StartCharging();
    int StopCharging();
    int AcquireGem(int, int, int);
    float GetMaxMovementSpeed(int);
    int DoEvasion(float, float, int);
    int AddStyleFrom2DA(int, C2DA*);
    BOOL IsPointInActiveCombatAreas(Vector);
    int SetOverrideBodyMaterial(int);
    int SetOverrideHeadMaterial(int);
    int ApplyEffect(CGameEffect*, int, int);
    int DecrementTemporaryStyleDuration();
    void LoadSharedCombatStuntmodel();
    int CleanTemporaryStyle(int);
    void UpdateFloatyIcons();
    int VerifyDyingIndex(CGameEffect*);
    BOOL AttachAreaStuntModel();
    int SetPosition(Vector const&, int);
    int UpdateOrientation();
    int SetPrecalculatedPosition(Vector const&, Vector*);
    int SaveStyles(CResGFF*, CResStruct*);
    void AnimateGob();
    int CheckScriptedAnimation();
    int SetHealth(float, int);
    int UpdateHenchmanHealth(float);
    int DoDeath();
    static void EvasionCallBack(CAurObject*, char*, void*, void*);
    static void SlamCallBack(CAurObject*, char*, void*, void*);
    int WalkUpdateLocation();
    int RemoveCombatStatus();
    int ExecuteScriptedMoveEffect();
    int ResolveHarmonicCombos(CObjectId const&, int, int);
    void DoTargettedCombatAI(CCreature*);
    void DoBackgroundCombatAI(CCreature*);
    CGameObject* DoNonTargetAI();
    void AcquireImprovement(int, int, int);
    void ApplyStyleLevelUpRow(CStyleDescriptorSimple*, int);
    int ActivateNeutralBehavior();
    int ModifyStat(int, float);
    int UpdateState();
    int DoDying(int, int, int);
    void EndCombatMode(int);
    void ResolveCastSpellEffects(int, CObjectId, int, int);
    BOOL CancelCombat(int);
    void DoCombatAI();
    void AcquireItem(int, int, int);
    void SetCombatNeutralBehavior(int);
    void CastSpell(int, CObjectId, int, int, float);
    int SurrenderToEnemies();
    int ApplyStyleLevelUp(CStyleDescriptorSimple*, CStyleDescriptorSimple*, C2DA*, int);
    void CheckForStyleInitialization();
    static int CombatSpellAnimationCallBack(CAurObject*, char*, void*, void*);
    int CheckStyleList();
    int RegisterCombatCallbacks();
    int AddCastSpellActions(unsigned long, unsigned long, unsigned char);
    int AddMoveToPointAction(unsigned short, Vector, unsigned long, int, float, float, int, int);
    int AddMoveToPointActionToFront(unsigned short, Vector, unsigned long, int, float, float, int, int);
    int AddPathfindingWaitActionToFront(unsigned short);
    int AIActionCastSpell(CAIActionNode*);
    int AIActionSetFacing(CAIActionNode*);
    int AIActionChangeFacingPoint(CAIActionNode*);
    int AIActionCheckMoveAwayFromLocation(CAIActionNode*);
    int AIActionCheckMoveAwayFromObject(CAIActionNode*);
    int AIActionCheckMoveToObjectRadius(CAIActionNode*);
    int AIActionPushbackToPoint(CAIActionNode*);
    int AIActionMoveToPoint(CAIActionNode*);
    int AIActionFollowCreature(CAIActionNode*);
    int AIActionCheckFollowCreature(CAIActionNode*);
    int AIActionJumpToObject(CAIActionNode*);
    int AIActionJumpToPoint(CAIActionNode*);
    int AIActionRandomWalk(CAIActionNode*);
    int GetExperienceValue();
    int AcquireJade(int, int, int);
    int AcquirePlotItem(int, int, int);
    int AcquireSpirit(int, int, int);
    int ApplyKnockbackInRadius(float, int, int);
    int ApplyStyleLevelUpChoice(CStyleDescriptorSimple*, int, int, C2DA*);
    int CastSpell(char*, CObjectId);
    int ClearAllStatusesWithReason(unsigned short);
    int CreateKnockbackEffect(int, CObjectId const&, int);
    int DestroyGem(int, int);
    int DestroyItem(int, int);
    int DestroyJade(int, int);
    int DestroyPlotItem(int, int);
    int DestroyPowerUp(int, int);
    int DestroySpirit(int, int);
    int DestroyWeapon(int, int);
    int DetermineRelativePlacement(CObjectId const&);
    int GetChiDeathPayoff();
    int GetChiEffectID();
    const CResRef& GetConversation();
    int GetCurrentStyleAnimation();
    int GetFocusDeathPayoff();
    int GetFocusPacketsMax();
    int GetStat_Real(int);
    BOOL HasConversation();
    BOOL IsDyingAnimationName(char*);
    BOOL IsObjectInRange(CObjectId const&, float);
    int ModifyChiUsed(int);
    int ModifyDrunkUsed(int);
    int ModifyFocusUsed(int);
    int ModifyHealthUsed(int);
    int ResetChiCharge();
    int ResetChiMode();
    int ResolveTransformationEffects();
    int SetAnimModBit(int, int);
    int SetJogAnimation();
    int UpdateStatusOnEffectRemoval(CGameEffect*, unsigned short);

    CGameObject_Positional m_cPositional; // +64
    CGameObject_Inventory m_cInventory; // +104
    CGameObject_AI m_cAI;               // +128
    CGameObject_Effects m_cEffects;     // +416
    CGameObject_VisualEffects m_cVisualEffects; // +488
    CGameObject_SoundSource m_cSoundSource; // +504
    unsigned char m_pReserved856[40]; // +856, not named yet
    float m_fPersonalSpace;             // +896
    unsigned char m_pReserved900[24]; // +900, not named yet
    CRandomRewards m_cRandomRewards;    // +924
    unsigned char m_pReserved992[12]; // +992, not named yet
    float m_fIlluminationDuration;      // +1004
    Vector m_vIlluminationColor;        // +1008
    unsigned char m_pReserved1020[4]; // +1020, not named yet
    CPathInfo m_cPathInfo;              // +1024
    unsigned char m_pReserved1100[24]; // +1100, not named yet
    CExoArrayList<CStyleDescriptor*> m_lStyles; // +1124
    unsigned char m_pReserved1136[20]; // +1136, not named yet
    CFocus m_cFocus;                    // +1156
    Vector m_vFarPosition;              // +1208
    unsigned char m_pReserved1220[4]; // +1220, not named yet
    int m_nMinimumHealth;               // +1224
    int m_nAppearance;                  // +1228
    int m_nHeadType;                    // +1232
    int m_bMaterialOverride;            // +1236
    int m_bPlotGiver;                   // +1240
    int m_bTravelGiver;                 // +1244
    int m_nOverrideBody;                // +1248
    int m_nOverrideHead;                // +1252
    int m_nAlignment;                   // +1256
    unsigned char m_pReserved1260[4]; // +1260, not named yet
    unsigned short m_nAggressiveness;   // +1264
    unsigned short m_nCombatTeam;       // +1266
    unsigned short m_nRecoveryTime;     // +1268
    unsigned short m_nCombatRound;      // +1270
    unsigned short m_nFavoredMove;      // +1272
    unsigned char m_pReserved1274[2]; // +1274, not named yet
    float m_fProbabilityAttack;         // +1276
    float m_fProbabilityBlock;          // +1280
    float m_fProbabilityHeal;           // +1284
    float m_fProbabilityMove;           // +1288
    float m_fProbabilitySwitchStyle;    // +1292
    float m_fProbabilityIdle;           // +1296
    unsigned char m_pReserved1300[12]; // +1300, not named yet
    int m_nAnimBase;                    // +1312
    unsigned char m_pReserved1316[4]; // +1316, not named yet
    CAnimationController m_cAnimationController; // +1320
    unsigned char m_pReserved1328[16]; // +1328, not named yet
    int m_nPauseType;                   // +1344
    unsigned char m_pReserved1348[8]; // +1348, not named yet
    CReplayAnimState* m_pReplayModelAnimState; // +1356
    unsigned char m_pReserved1360[4]; // +1360, not named yet
    CObjectId m_oidLookAtTarget;        // +1364
    unsigned char m_pReserved1368[12]; // +1368, not named yet
    CExoString m_sLookAtNode;           // +1380
    unsigned char m_pReserved1392[20]; // +1392, not named yet
    int m_nCurrentStyleIndex;           // +1412
    int m_nCombatState;                 // +1416
    CTargetingSystem m_cTargetingSystem; // +1420
    unsigned char m_pReserved1464[16]; // +1464, not named yet
    CObjectId m_oidLastAttacker;        // +1480
    CObjectId m_oidLastTarget;          // +1484
    unsigned char m_pReserved1488[120]; // +1488, not named yet
    int m_bObtainPowerUp;               // +1608
    int m_bUseDefaultStyleAI;           // +1612
    unsigned short m_nCombatTemplate;   // +1616
    unsigned char m_pReserved1618[14]; // +1618, not named yet
    int m_bDisableCombatAI;             // +1632
    unsigned char m_pReserved1636[20]; // +1636, not named yet
    CExoArrayList<CGroundPile*> m_lGroundPiles; // +1656
    unsigned char m_pReserved1668[4]; // +1668, not named yet
    CExoArrayList<CGem*> m_lGems;       // +1672
    unsigned char m_pReserved1684[4]; // +1684, not named yet
    CExoArrayList<CObjectId> m_lAttackers; // +1688
    CSoundCue m_aSoundCues[1];          // +1700
    unsigned char m_pReserved1792[8]; // +1792, not named yet
    int m_nCharm;                       // +1800
    int m_nIntimidate;                  // +1804
    int m_nIntuition;                   // +1808
    unsigned char m_pReserved1812[8]; // +1812, not named yet
    int m_bHilited;                     // +1820
    unsigned char m_pReserved1824[96]; // +1824, not named yet
    int m_nNeutralBehavior;             // +1920
    unsigned char m_pReserved1924[16]; // +1924, not named yet
    int m_bUseDefaultDeath;             // +1940
    int m_bIsHenchman;                  // +1944
    unsigned char m_pReserved1948[20]; // +1948, not named yet
    int m_bHealthOverride;              // +1968
    int m_nHealthOverride;              // +1972
    int m_bChiOverride;                 // +1976
    int m_nChiOverride;                 // +1980
    int m_bFocusOverride;               // +1984
    int m_nFocusOverride;               // +1988
    int m_bDrunkOverride;               // +1992
    int m_nDrunkOverride;               // +1996
    unsigned char m_pReserved2000[4]; // +2000, not named yet
    int m_bEnableOrientationChange;     // +2004
    unsigned char m_pReserved2008[16];    // +2008, not named yet
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// The template values of a creature, from its static resource
//
inline int CCreature::GetAppearanceType() { if (m_nAppearance < 0) { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetAppearanceType() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nAppearance; } return m_nAppearance; }

inline int CCreature::GetHeadType() { if (m_nHeadType < 0) { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetHeadType() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nHeadType; } return m_nHeadType; }

inline const Vector& CCreature::GetDecalTint() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetDecalTint() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_vDecalTint; }
inline unsigned char CCreature::GetGender() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetGender() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nGender; }

inline int CCreature::GetHealthBase() { if (m_bHealthOverride) return m_nHealthOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetHealthBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nHealth; }
inline int CCreature::GetChiBase() { if (m_bChiOverride) return m_nChiOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetChiBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nChi; }
inline int CCreature::GetFocusBase() { if (m_bFocusOverride) return m_nFocusOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetFocusBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nFocus; }
inline int CCreature::GetDrunkBase() { if (m_bDrunkOverride) return m_nDrunkOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetDrunkBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nDrunk; }





inline void CCreature::SetHealthBase(unsigned long nHealth) { m_bHealthOverride = TRUE; m_nHealthOverride = nHealth; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetHealthBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nHealth = nHealth; }
inline void CCreature::SetChiBase(unsigned long nChi) { m_bChiOverride = TRUE; m_nChiOverride = nChi; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetChiBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nChi = nChi; }
inline void CCreature::SetFocusBase(unsigned long nFocus) { m_bFocusOverride = TRUE; m_nFocusOverride = nFocus; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetFocusBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nFocus = nFocus; }
inline void CCreature::SetDrunkBase(unsigned long nDrunk) { m_bDrunkOverride = TRUE; m_nDrunkOverride = nDrunk; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetDrunkBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nDrunk = nDrunk; }

inline const CExoString& CCreature::GetFullName() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetFullName() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_sFullName; }
inline CResRef* CCreature::GetScript(int nScript) { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetScript() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_apScripts[nScript]; }

inline const CExoString& CCreature::GetSoundSet() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetSoundset() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->GetSoundSet(); }

inline int CCreature::GetExperienceValue() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetExperienceValue() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nExperienceValue; }
inline int CCreature::GetRank() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetRank() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nRank; }
inline int CCreature::GetAutoBalance() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetAutoBalance() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nAutoBalance; }




























inline const CResRef& CCreature::GetConversation() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetConversation() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_cConversation; }

#endif

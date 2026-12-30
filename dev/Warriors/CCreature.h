#ifndef _CCREATURE_H_
#define _CCREATURE_H_

#include "cstyledescriptor.h"
#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurlist.h"
#include "../Aurora/aurora.h"
#include "cgameobject.h"
#include "crescreature.h"
#include "crandomrewards.h"
#include "pathfind.h"
#include "cfocus.h"
#include "canimationcontroller.h"
#include "ctargetingsystem.h"
#include "cstatuslist.h"
#include "ctransformationlist.h"
#include "ccombatadvanimqueue.h"
#define TEMPORARY_STYLE_EXPIRED -10

class CAurObject;
class CAurPart;
class CReplayAnimState;
// The stats of a creature, in the order of the damage types
#define STAT_HEALTH     0
#define STAT_CHI        1
#define STAT_FOCUS      2
#define STAT_DRUNK      3
// The favored moves of a creature (m_nFavoredMove): none, attack, slam, clear
#define FAVORED_MOVE_COUNT  4
// The spawn and despawn animation SetObjectActive gives when the script names none
#define CREATURE_SPAWN_ANIMATION_DEFAULT    37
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


class CKnockbackInfo;
class CCombatAI;
class CCombatAnimation;
class StringCallBack;
class CTriggerList;
class CCdFighter;

enum ECreatureFootstep
{
    CREATURE_FOOTSTEP_LEFT = 0,
    CREATURE_FOOTSTEP_RIGHT = 1
};

enum ECreatureEmotions
{
    CREATURE_EMOTION_NONE = 0, CREATURE_EMOTION_RESET = 6
};

#define POWERUP_PICKUP_RANGE            0.5f
#define POWERUP_WAIT_FRAMES             165
#define CREATURE_USE_RANGE              0.6f
#define CREATURE_USE_RANGE_EXTRA        (CREATURE_USE_RANGE * 1.5f)
#define TRIGGER_USE_RANGE_EXTRA         0.5f
#define LIPSYNC_VISEME_TIME             (1.0f / 30.0f)

#define COMBAT_PROBABILITY_ATTACK   0
#define COMBAT_PROBABILITY_BLOCK    1
#define COMBAT_PROBABILITY_HEAL     2
#define COMBAT_PROBABILITY_MOVE     3
#define COMBAT_PROBABILITY_SWITCH   4
#define COMBAT_PROBABILITY_IDLE     5
#define COMBAT_PROBABILITY_NUM      6

// The directions of a combat movement (GetCombatMovementDirection, FindTargetOrientation)
#define COMBAT_DIRECTION_FORWARD        0
#define COMBAT_DIRECTION_BACK           1
#define COMBAT_DIRECTION_LEFT           2
#define COMBAT_DIRECTION_RIGHT          3
#define COMBAT_DIRECTION_FORWARD_LEFT   4
#define COMBAT_DIRECTION_FORWARD_RIGHT  5
#define COMBAT_DIRECTION_BACK_LEFT      6
#define COMBAT_DIRECTION_BACK_RIGHT     7

#define ANIMATION_PRIORITY_MOVEMENT_SNEAK 2
#define ANIMATION_PRIORITY_MOVEMENT_WALK 3
#define ANIMATION_PRIORITY_MOVEMENT_JOG 4
#define ANIMATION_PRIORITY_MOVEMENT_RUN 5
#define ANIMATION_PRIORITY_COMBATMOVE_SNEAK 17
#define ANIMATION_PRIORITY_COMBATMOVE_WALK 18
#define ANIMATION_PRIORITY_COMBATMOVE_JOG 19
#define ANIMATION_PRIORITY_COMBATMOVE_RUN 20

#define MOVESPEED_DEFAULT               -1
#define MOVESPEED_SNEAK                 0
#define MOVESPEED_WALK                  1
#define MOVESPEED_JOG                   2
#define MOVESPEED_RUN                   3

#define CREATURE_EMOTION_ANGRY          1
#define CREATURE_EMOTION_HAPPY          2
#define CREATURE_EMOTION_SAD            3
#define CREATURE_EMOTION_SCARED         4
#define CREATURE_EMOTION_SLUTTY         5

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CCreature
///////////////////////////////////////////////////////////////////////////////

class CCreature : public CGameObject
{
public:
    static const float CREATURE_MAX_PERSONAL_SPACE;
    static const float STOP_TO_FULL_WALK_MILLISECONDS;

    CCreature();
    virtual ~CCreature();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual CCreature* AsCCreature() { return this; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual int GetEffectResistance(unsigned long nEffectType, BOOL bIgnoreBlock, OBJECT_ID oidCreator, BOOL& bBlocked);
    virtual void SetPositionFar(const Vector& vPosition, BOOL bHeightCheck = TRUE);
    virtual float GetPersonalSpace() { return m_fPersonalSpace; }
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CGameObject_Inventory* GetCGameObject_Inventory() { return &m_cInventory; }
    // PC 0x004633A0
    virtual CGameObject_AI* GetCGameObject_AI() { return &m_cAI; }
    virtual CGameObject_Effects* GetCGameObject_Effects() { return &m_cEffects; }
    virtual CGameObject_VisualEffects* GetCGameObject_VisualEffects() { return &m_cVisualEffects; }
    virtual CGameObject_SoundSource* GetCGameObject_SoundSource() { return &m_cSoundSource; }
    virtual void CreateStaticCResObject();
    virtual void SetId(const CObjectId& oidSelf);
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual void Activate();
    virtual void Deactivate(BOOL bKeepActive = FALSE);
    virtual void Hilite();
    virtual void Unhilite();
    virtual unsigned long GetAnimModFlags();
    virtual unsigned long GetAnimGroupsBlocked();
    void SetTimeFactor(float fTimeFactor) { m_fTimeFactor = fTimeFactor; m_cAI.m_fTimeFactor = fTimeFactor; }
    void SetCharm(int nCharm) { m_nCharm = nCharm; }
    void SetIntimidate(int nIntimidate) { m_nIntimidate = nIntimidate; }
    void SetIntuition(int nIntuition) { m_nIntuition = nIntuition; }

    // The template values of a creature, from its static resource
    int GetAppearanceType() { if (m_nAppearance >= 0) { return m_nAppearance; } EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetAppearanceType() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nAppearance; }
    static BOOL EnumWeapHooks(CAurPart* pPart) { return strncmp("WeapHook", pPart->Name(), 8) == 0; }  // PC 0x004B6140
    int GetHeadType() { if (m_nHeadType >= 0) { return m_nHeadType; } EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetHeadType() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nHeadType; }
    void PlayLoopingSound(CSoundCue* pCue, const CExoString& sCue, unsigned long nFlags) { m_cSoundSource.PlayCue(pCue, sCue, nFlags, -1.0f, FALSE); }  // PC 0x004B6170
    const Vector& GetDecalTint() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetDecalTint() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_vDecalTint; }
    virtual unsigned char GetGender() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetGender() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nGender; }

    virtual unsigned long GetHealthBase() { if (m_bHealthOverride) return m_nHealthOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetHealthBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nHealth; }
    virtual unsigned long GetChiBase() { if (m_bChiOverride) return m_nChiOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetChiBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nChi; }
    virtual unsigned long GetFocusBase() { if (m_bFocusOverride) return m_nFocusOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetFocusBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nFocus; }
    virtual unsigned long GetDrunkBase() { if (m_bDrunkOverride) return m_nDrunkOverride; EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetDrunkBase() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nDrunk; }





    virtual void SetHealthBase(unsigned long nHealth) { m_bHealthOverride = TRUE; m_nHealthOverride = nHealth; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetHealthBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nHealth = nHealth; }
    virtual void SetChiBase(unsigned long nChi) { m_bChiOverride = TRUE; m_nChiOverride = nChi; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetChiBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nChi = nChi; }
    virtual void SetFocusBase(unsigned long nFocus) { m_bFocusOverride = TRUE; m_nFocusOverride = nFocus; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetFocusBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nFocus = nFocus; }
    virtual void SetDrunkBase(unsigned long nDrunk) { m_bDrunkOverride = TRUE; m_nDrunkOverride = nDrunk; EXOASSERTMSG(m_pStaticCResObject, "CCreature::SetDrunkBase() Static CResObject NULL"); ((CResCreature*)m_pStaticCResObject)->m_nDrunk = nDrunk; }
    // PC 0x004C6670
    virtual const CExoLocString& GetFullName() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetFullName() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_lsFullName; }
    virtual CResRef* GetScript(int nScript) { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetScript() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_aScripts.m_apScripts[nScript]; }

    virtual const CExoString& GetSoundSet() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetSoundset() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->GetSoundSet(); }

    int GetExperienceValue() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetExperienceValue() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nExperienceValue; }
    int GetRank() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetRank() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nRank; }
    int GetAutoBalance() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetAutoBalance() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_nAutoBalance; }
    virtual void Transform(int nAppearance, int nHeadType);
    virtual CCreatureAppearance* LoadAnimBase(const CResRef& cResRef, unsigned char nAppearanceType);
    virtual int GetStatBase(int nStat);
    virtual void ModifyStatBase(int nStat, int nAmount, BOOL bForce);
    virtual BOOL IsActive() { return GetActive() && m_pAnimBase; }
    virtual BOOL IsUpdateable() { return GetActive() != FALSE; }
    virtual CAnimBase* GetAnimBase() { return m_pAnimBase; }
    virtual void SetCombatState(int nCombatState) { m_nCombatState = nCombatState; }
    virtual bool HasCollisionVolume() { return m_pCdFighter != NULL; }
    BOOL GetCombatState() { return m_nCombatState; }
    virtual BOOL GetUseCombatWalk() { return m_nCombatState && !m_cStatusList.HasStatus(STATUS_NO_COMBAT_WALK) && GetNeutralCombatWalk(); }
    virtual int GetCurrentStyle();
    virtual int GetCurrentStyleIndex() { return m_nCurrentStyleIndex; }
    virtual unsigned char GetCurrentStyleLevel();
    virtual BOOL StartStyleSwitch(unsigned long nStyle, BOOL bInstant = FALSE, BOOL bForce = TRUE);
    virtual BOOL FinishStyleSwitch(unsigned long nStyle);
    virtual void StyleSwitchProgression(int nIndex, unsigned long nStyle, BOOL bForce);
    virtual void SetCurrentStyleLevel(unsigned char nLevel);
    virtual BOOL CanAffordStyleSwitch(int nStyle, BOOL bForce);
    virtual CStyleDescriptor* GetCurrentStyleDescriptor();
    virtual void StartCombatMode();
    virtual BOOL LipSync(CLIP** ppLip, CBIP** ppBip);
    virtual int GetCharm() { return m_nCharm; }
    virtual int GetIntimidate() { return m_nIntimidate; }
    virtual int GetIntuition() { return m_nIntuition; }
    virtual BOOL GetDead() { return m_cStatusList.HasStatus(STATUS_STUNNED); }
    virtual void UpdateIsAllowedToFade(bool bAllowed);

    const CResRef& GetConversation() { EXOASSERTMSG(m_pStaticCResObject, "CCreature::GetConversation() Static CResObject NULL"); return ((CResCreature*)m_pStaticCResObject)->m_cConversation; }
    void SetMinimumHealth(int nMinimumHealth) { AurPostString("Setting Min Health", 6, 6, 3.0f); m_nMinimumHealth = nMinimumHealth; }
    void SetFavoredMove(unsigned short nFavoredMove) { m_nFavoredMove = nFavoredMove; }
    CCombatAnimation* GetCombatAnimation() { return m_pCombatAnimation; }
    void SetRecoveryTime(unsigned short nRecoveryTime) { m_nRecoveryTime = nRecoveryTime; }
    void SetCombatTeam(unsigned short nCombatTeam) { m_nCombatTeam = nCombatTeam; }
    void SetObtainPowerUp(BOOL bObtainPowerUp) { m_bObtainPowerUp = bObtainPowerUp; }
    void SetStyleRIMLoaded(BOOL bStyleRIMLoaded) { m_bStyleRIMLoaded = bStyleRIMLoaded; }
    void SetBlockAnimation(unsigned short nBlockAnimation) { m_nBlockAnimation = nBlockAnimation; }
    void SetCurrentStyleIndex(int nStyleIndex) { m_nCurrentStyleIndex = nStyleIndex; }
    int GetPreviousStyle() { return m_nPreviousStyle; }
    void SetUseDefaultStyleAI(BOOL bUseDefaultStyleAI) { m_bUseDefaultStyleAI = bUseDefaultStyleAI; }
    void SetUseDefaultDeath(BOOL bUseDefaultDeath) { m_bUseDefaultDeath = bUseDefaultDeath; }
    void SetSpawnAnimation(unsigned short nAnimation) { m_nSpawnAnimation = nAnimation; }
    void SetDespawnAnimation(unsigned short nAnimation) { m_nDespawnAnimation = nAnimation; }
    void DeleteReplayModelAnimState();
    void SetOrientationFar(const Vector& vOrientation);
    void DeregisterCombatCallbacks();
    void SetAnimationSpeed(float fSpeed, float fStrafe = 0.0f);
    Vector GetFootPosition(ECreatureFootstep eFootstep);
    int GetStat(int);
    BOOL IsStatChangeAllowed();
    static void CombatAnimationCallBack(CAurObject*, char*, void*, void*);
    void RemoveDyingEffect();
    void RemoveDeathEffect();
    static void EyeGlowCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData);
    BOOL GetUseRange(OBJECT_ID oidObject, Vector& vUsePosition, float& fUseRange);
    BOOL SetAnimation(unsigned short, float, int, float = 0.0f, CAnimation* = NULL);
    BOOL ForceMoveToPoint(CForcedAction*);
    BOOL IsLarge();
    void SetTimeFactorOverall(float);
    void SetTimeFactorProjectiles(float);
    BOOL IsTargetInYawRange(CGameObject*, BOOL);
    void EndLookAt();
    BOOL LookAt(unsigned long, float, BOOL = FALSE);
    int ModifyDamageChiGiven(int);
    int ModifyDamageFocusGiven(int);
    int ModifyDamageDrunkGiven(int);
    int ModifyDamageEffectGiven(int);
    int GetCurrentAnimation();
    int GetRequirementForStyle(int, int, int*);
    void DisableCreatureCombatAI(BOOL);
    void DisableCreatureCombatAIFromScripting(BOOL);
    float GetCombatProbabilities(int);
    void SetCombatProbabilities(float* pProbabilities);
    static int CompAurPart(void const*, void const*);
    BOOL StopLipSync();
    BOOL GetStatus(unsigned short);
    BOOL GetStatus(unsigned short, unsigned long);
    BOOL GetIsStunnedOrKnockedDown();
    BOOL IsBlocking() { return GetStatus(STATUS_BLOCKING); }
    int GetStatusFlag(unsigned short);
    void SetAggressivenessValue(unsigned short);
    void SetWalkAnimation();
    void AcquireWeapon(int, int, BOOL);
    int GetFocusTimeMax();
    float GetFocusPacketsRemaining();
    void HealFocusToFull();
    void PlayHealSound();
    void PlayAttackSound();
    void SetEmotion(ECreatureEmotions, BOOL, float = 0.0f);
    void DeleteAnimBaseSafe();
    void ResetAppearanceType();
    void SetCombatTemplate(unsigned short);
    BOOL GetIsNeutral();
    void DeactivateNeutralBehavior();
    BOOL GetNeutralCombatWalk();
    BOOL GetIsSelectedHenchman();
    BOOL GetIsHenchman();
    BOOL CheckHexGrid();
    BOOL RemoveStyleRIM(int nStyle);
    void SetPlotGiver(BOOL);
    void SetTravelGiver(BOOL);
    BOOL IsBossCreature();
    void ApplyPauseType();
    BOOL IsMoving();
    CTriggerList* GetTriggerList() { return m_pTriggerList; }
    BOOL IsBadlyInjured() { return (float)GetHealth() / GetHealthBase() < 0.3f; }  // PC 0x00404FB0
    int GetHealth() { return (int)m_fHealth; }  // PC 0x00404E40
    int GetChi() { return (int)m_fChi; }  // PC 0x00423D40
    int GetDrunk() { return (int)m_fDrunk; }
    // PC 0x00448840
    int GetChiCharge() { return (int)m_fChiCharge; }
    void SetDestAlpha(float fAlpha) { m_fDestAlpha = fAlpha; }
    BOOL GetMaterialOverride() { return m_bMaterialOverride; }
    void ControlCreatureAlpha();
    void ResetHeight();
    BOOL PlayAnimationBySpeed(int, int);
    void UnEquipWeapons();
    void ToggleWeaponStreak(BOOL);
    void ModifyStyleResistanceBasedOnApperance();
    void LoadModelAnimState(CResGFF*, CResStruct*);
    void HandleLandingEvent();
    void HandleFootsteps(ECreatureFootstep, CAurObject*);
    BOOL IsInvulnerable(BOOL);
    void SetChi(float, BOOL = FALSE);
    void SetChi(int nChi, BOOL bForce) { SetChi((float)nChi, bForce); }
    void SetChi(unsigned int nChi, BOOL bForce) { SetChi((float)nChi, bForce); }
    void SetFocus(float);
    void SetFocus(int nFocus) { SetFocus((float)nFocus); }
    void SetDrunk(float);
    void CheckPowerUps();
    static void CombatCollisionActivationCallBack(CAurObject*, char*, void*, void*);
    static void CombatCollisionDeactivationCallBack(CAurObject*, char*, void*, void*);
    void RemoveSlamVisualEffect();
    static void SlamVFXCallBack(CAurObject*, char*, void*, void*);
    BOOL SafePoint(Vector const&, BOOL, unsigned long);
    BOOL GetIsInUseRange(OBJECT_ID oidObject, float fRange, BOOL bIgnoreTransparentDoors, BOOL bNoLineOfSight = FALSE);
    void ResolveBlockVisualEffects();
    void UpdateBlockVisualEffects();
    void ResolveBlockHitVisualEffect();
    void ResolveSound(int);
    BOOL IsValidCombatTarget(CCreature*);
    CObjectId GetMainCombatTarget() { return m_cTargetingSystem.GetMainCombatTarget(); }
    CObjectId GetBackgroundCombatTarget() { return m_cTargetingSystem.GetBackgroundCombatTarget(); }  // PC 0x00436A40
    // PC 0x00433690
    void SetMainCombatTarget(CObjectId oidTarget, BOOL bForce = FALSE) { m_cTargetingSystem.SetMainCombatTarget(oidTarget, bForce); }
    void LookAtNearestObject();
    int ModifyDamageHealthGiven(int nDamage);
    float ModifyDamageTaken(int, float, unsigned long, CObjectId, BOOL, BOOL, BOOL&);
    BOOL GetHasStyle(int);
    int GetStyleIndex(int);
    int GetStyle(int);
    CExoArrayList<CStyleDescriptor*>& GetStyleList() { return m_lStyles; }
    float GetFocusMax() { return m_cFocus.m_fStatMax; }
    void SetAppearanceType(int nAppearance) { m_nAppearance = nAppearance; }
    void RemoveStyle(int);
    void SetCurrentStyle(int);
    int GetNumValidStyles();
    BOOL UpdateCombatPosition(float);
    BOOL SameCombatArea(CCreature* pCreature);
    BOOL SameCombatArea(CObjectId oidObject);
    void SetStatus(unsigned short, BOOL, unsigned long = 0xFFFFFFFF, float = 2.0f);
    void ClearEffect(int);
    void SetPauseAnimation(int);
    void AcquireMGWeapon(int, int, int);
    void AcquirePowerUp(int, int);
    void SetChiMode(int);
    int GetChiModeCrustEffect();
    float GetFocusTimeRemaining();
    void ResolveDamageAnimation(int nDamage, int nDirection, BOOL bAlternate, int nDamageReaction, int* pnType, int* pnAnimation);
    void RemoveNon2daStyles(int, C2DA*);
    void RemoveTemporaryStyle(int);
    BOOL SetCombatForceAnimate(CCreature*, CCreature*);
    BOOL SwitchToPreviousStyle();
    int IlluminationCountR(Part*);
    void IlluminationRestoreR(Part*, Vector*, unsigned long&);
    void IlluminationSetR(Part*, Vector*, Vector*, unsigned long&);
    void IlluminationRestore();
    void IlluminationSet(Vector, float);
    void NormalizeHeight(float fHeight);
    BOOL SetOrientation(Vector, BOOL, int, float);
    void RegisterSoundCallbacks();
    void EquipWeapons(BOOL);
    BOOL LoadStyles(CResGFF*, CResStruct*);
    void SetAlignment(int);
    BOOL UpdateSubareasOnJumpPosition(Vector vPosition, CObjectId oidArea);
    BOOL UpdateSubareasOnMoveTo(Vector vFrom, Vector vTo, BOOL bNoIntersect);
    CObjectId GetClosestTarget();
    void ResolveBlockEffects();
    void BreakBlock();
    void EndBlockEffects(BOOL = TRUE);
    BOOL ResolveTextureReplace(int);
    int ResolveTransformation(int nStyle, BOOL bStyleOnly);
    BOOL IsStuntModelValid(const CExoString& sStuntModel, CAurObject* pObject, BOOL bReport);
    void AddStyle(int, unsigned char);
    void ReorientToCombatTarget(CGameObject*, BOOL, BOOL);
    BOOL GetCombatAIDisabled() { return m_bDisableCombatAI || m_bDisableCombatAIFromScripting; } // PC 0x0046F0E0
    void StartCharging();
    void StopCharging();
    void AcquireGem(int, int, BOOL);
    float GetMaxMovementSpeed(BOOL bRunning);
    BOOL DoEvasion(float, float, int = 0);
    void AddStyleFrom2DA(int, C2DA*);
    BOOL IsPointInActiveCombatAreas(Vector vPoint);
    BOOL SetOverrideBodyMaterial(int);
    BOOL SetOverrideHeadMaterial(int);
    BOOL ApplyEffect(CGameEffect*, BOOL = FALSE, BOOL = FALSE);
    void DecrementTemporaryStyleDuration();
    void LoadSharedCombatStuntmodel();
    void CleanTemporaryStyle(BOOL);
    void UpdateFloatyIcons();
    int VerifyDyingIndex(CGameEffect* pEffect);
    BOOL AttachAreaStuntModel();
    BOOL SetPosition(Vector const&, BOOL = TRUE);
    void UpdateOrientation();
    BOOL SetPrecalculatedPosition(Vector const&, Vector*);
    BOOL SaveStyles(CResGFF*, CResStruct*);
    void AnimateGob();
    void CheckScriptedAnimation();
    void SetHealth(float, BOOL);
    void SetHealth(int nHealth, BOOL bForce) { SetHealth((float)nHealth, bForce); }
    void SetHealth(unsigned int nHealth, BOOL bForce) { SetHealth((float)nHealth, bForce); }
    void UpdateHenchmanHealth(float fHealth);
    void DoDeath();
    static void EvasionCallBack(CAurObject*, char*, void*, void*);
    static void SlamCallBack(CAurObject*, char*, void*, void*);
    int WalkUpdateLocation();
    void RemoveCombatStatus();
    BOOL ExecuteScriptedMoveEffect();
    BOOL ResolveHarmonicCombos(CObjectId const&, int, int);
    void DoTargettedCombatAI(CCreature*);
    void DoBackgroundCombatAI(CCreature*);
    void DoNonTargetAI();
    void AcquireImprovement(int, int, BOOL);
    void ApplyStyleLevelUpRow(CStyleDescriptorSimple*, int);
    void ActivateNeutralBehavior();
    void ModifyStat(int, float);
    void UpdateState();
    void DoDying(BOOL, int, BOOL);
    void EndCombatMode(BOOL);
    void ResolveCastSpellEffects(int, CObjectId, int, int);
    void CancelCombat(BOOL bForce);
    void DoCombatAI();
    void AcquireItem(int, int, BOOL);
    void SetCombatNeutralBehavior(int);
    void CastSpell(int, CObjectId, int, int, float);
    void SurrenderToEnemies();
    void ApplyStyleLevelUp(CStyleDescriptorSimple*, CStyleDescriptorSimple*, C2DA*, int);
    void CheckForStyleInitialization();
    static void CombatSpellAnimationCallBack(CAurObject*, char*, void*, void*);
    void CheckStyleList();
    void RegisterCombatCallbacks();
    BOOL AddCastSpellActions(unsigned long, unsigned long, unsigned char);
    BOOL AddMoveToPointAction(unsigned short, Vector, unsigned long, int, float, float, int, int);
    BOOL AddMoveToPointActionToFront(unsigned short, Vector, unsigned long, int, float, float, int, int = -1);
    BOOL AddPathfindingWaitActionToFront(unsigned short);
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
    void AcquireJade(int nItem, int nCount, BOOL bSilent);
    void AcquirePlotItem(int nItem, int nCount, BOOL bSilent);
    void AcquireSpirit(int nItem, int nCount, BOOL bSilent);
    void ApplyKnockbackInRadius(float, int, BOOL);
    void ApplyStyleLevelUpChoice(CStyleDescriptorSimple*, int, int, C2DA*);
    void ClearAllStatusesWithReason(unsigned short);
    BOOL CreateKnockbackEffect(int, CObjectId const&, int);
    void DestroyGem(int, int);
    void DestroyItem(int, int);
    void DestroyJade(int, int);
    void DestroyPlotItem(int, int);
    void DestroyPowerUp(int, int);
    void DestroySpirit(int, int);
    void DestroyWeapon(int, int);
    int DetermineRelativePlacement(CObjectId const&);
    int GetChiDeathPayoff();
    int GetChiEffectID();
    int GetCurrentStyleAnimation();
    int GetFocusDeathPayoff();
    float GetFocusPacketsMax();
    float GetStat_Real(int);
    BOOL HasConversation();
    BOOL IsDyingAnimationName(char*);
    BOOL IsObjectInRange(CObjectId const&, float);
    float ModifyChiUsed(int);
    float ModifyDrunkUsed(int);
    float ModifyFocusUsed(int);
    float ModifyHealthUsed(int);
    void ResetChiCharge();
    void ResetChiMode();
    void ResolveTransformationEffects();
    void SetAnimModBit(int, BOOL);
    void SetJogAnimation();
    BOOL UpdateStatusOnEffectRemoval(CGameEffect*, unsigned short);
    void CastSpell(char*, CObjectId);
    void PlayLoopingSound(unsigned long, BOOL);
    CGameObject_Positional m_cPositional; // +64
    CGameObject_Inventory m_cInventory; // +104
    CGameObject_AI m_cAI;               // +128
    CGameObject_Effects m_cEffects;     // +416
    CGameObject_VisualEffects m_cVisualEffects; // +488
    CGameObject_SoundSource m_cSoundSource; // +504
    CCombatAnimation* m_pCombatAnimation;                   // +856
    StringCallBack* m_pCombatAnimationCallBack; // +860
    StringCallBack* m_pCombatSpellAnimationCallBack; // +864
    StringCallBack* m_pCombatCollisionActivationCallBack; // +868
    StringCallBack* m_pCombatCollisionDeactivationCallBack; // +872
    StringCallBack* m_pSlamCallBack;     // +876
    StringCallBack* m_pSlamVFXCallBack;  // +880
    StringCallBack* m_pEvasionCallBack;             // +884
    StringCallBack* m_pEyeGlowCallBack; // +888
    CCdFighter* m_pCdFighter;               // +892
    CCdFighter* GetCdFighter() const { return m_pCdFighter; }
    float m_fPersonalSpace;             // +896
    unsigned short m_nBlockAnimation;    // +900
    unsigned char m_pReserved902[2]; // +902, not named yet
    List<CAurPart*> m_lWeaponHooks;      // +904
    BOOL m_bAlwaysPacking;           // +916
    BOOL m_bForceStyleSwitch;            // +920, the bForce of the last style switch
    CRandomRewards m_cRandomRewards;    // +924
    int m_nPreviousAppearance;           // +992
    Vector* m_pBodyModelPartIllumination; // +996
    Vector* m_pHeadModelPartIllumination; // +1000
    float m_fIlluminationDuration;      // +1004
    Vector m_vIlluminationColor;        // +1008
    OBJECT_ID m_oidBlockingDoor;         // +1020
    CPathInfo m_cPathInfo;              // +1024
    int m_nPathUpdates;                  // +1100, updates of the location since the path was found
    float m_fAnimationStrafe;             // +1104
    float m_fAnimationSpeed;       // +1108
    float m_fAnimationSpeedRate;         // +1112
    BOOL m_bMovedByAction;                   // +1116
    float m_fAnimationSpeedScale;           // +1120
    CExoArrayList<CStyleDescriptor*> m_lStyles; // +1124
    float m_fHealth;                     // +1136
    float m_fHealthMax;                  // +1140
    float m_fChi;                        // +1144
    float m_fDrunk;                      // +1148
    float m_fDamageScale;                // +1152
    CFocus m_cFocus;                    // +1156
    int m_nChiMode;                     // +1204
    Vector m_vFarPosition;              // +1208
    unsigned long m_nFarPositionTime; // +1220
    int m_nMinimumHealth;               // +1224
    int m_nAppearance;                  // +1228
    int m_nHeadType;                    // +1232
    BOOL m_bMaterialOverride;            // +1236
    BOOL m_bPlotGiver;                   // +1240
    BOOL m_bTravelGiver;                 // +1244
    int m_nOverrideBody;                    // +1248
    int GetOverrideBody() const { return m_nOverrideBody; }
    int m_nOverrideHead;                    // +1252
    int GetOverrideHead() const { return m_nOverrideHead; }
    int m_nAlignment;                       // +1256
    int GetAlignment() const { return m_nAlignment; }
    BOOL m_bResistanceOverridden;             // +1260
    unsigned short m_nAggressiveness;   // +1264
    unsigned short m_nCombatTeam;           // +1266
    unsigned short GetCombatTeam() const { return m_nCombatTeam; }
    unsigned short m_nRecoveryTime;         // +1268
    unsigned short GetRecoveryTime() const { return m_nRecoveryTime; }
    unsigned short m_nCombatRound;      // +1270
    unsigned short m_nFavoredMove;      // +1272
    unsigned char m_pReserved1274[2]; // +1274, not named yet
    float m_pCombatProbabilities[COMBAT_PROBABILITY_NUM]; // +1276, by COMBAT_PROBABILITY_
    unsigned long m_nHealingTime;     // +1300
    BOOL m_bHealingEffect;               // +1304
    BOOL m_bChiModeEffect;                // +1308
    CAnimBase* m_pAnimBase;             // +1312
    CCreatureAppearance* m_pAppearance;     // +1316
    CCreatureAppearance* GetAppearance() { return m_pAppearance; }
    CAnimationController m_cAnimationController; // +1320
    int GetControllerAnimation() { return m_cAnimationController.m_nCurrentAnimation; }
    unsigned long m_nAnimModFlags;       // +1328
    unsigned long m_nAnimGroupsToggled;  // +1332
    float m_fAnimModTimer;               // +1336
    float m_fAnimModTime;                // +1340
    int m_nPauseType;                   // +1344
    float m_fStateTimer;                 // +1348
    float m_fStateTime;                  // +1352
    CReplayAnimState* m_pReplayModelAnimState; // +1356
    CTriggerList* m_pTriggerList;        // +1360
    CObjectId m_oidLookAtTarget;        // +1364
    float m_fLookAtPitchRange;           // +1368
    float m_fLookAtYawRange;                // +1372
    float GetLookAtYawRange() const { return m_fLookAtYawRange; }
    BOOL m_bLookAtAllowed;                // +1376
    CExoString m_sLookAtNode;           // +1380
    float m_fTimeFactor;                 // +1392
    float GetTimeFactor() { return m_fTimeFactor; }
    CKnockbackInfo* m_pKnockbackInfo;    // +1396
    CKnockbackInfo* GetKnockbackInfo() { return m_pKnockbackInfo; }
    class CRingOutInfo* m_pRingOutInfo;  // +1400
    BOOL m_bFirstUpdate;                 // +1404
    unsigned long m_nLastUpdateTime;  // +1408
    int m_nCurrentStyleIndex;           // +1412
    int m_nCombatState;                 // +1416
    CTargetingSystem m_cTargetingSystem; // +1420
    CTargetingSystem* GetTargetingSystem() { return &m_cTargetingSystem; }  // name inferred: no symbol in the Android or Mac builds
    unsigned int m_nCombatModeState;              // +1464
    unsigned int m_nCombatModeTarget;             // +1468
    unsigned long m_nCombatModeTimer;    // +1472
    unsigned int m_nCombatModeRound;              // +1476
    CCombatAnimationElement m_cScriptedAnimation; // +1480, the animation a script holds the creature in
    Vector m_vLastHitPosition;           // +1544
    void SetLastCombatTarget(CObjectId oidTarget) { m_oidLastCombatTarget = oidTarget; }
    // PC 0x00444BC0
    void SetLastHitPosition(const Vector& vPosition) { m_vLastHitPosition = vPosition; }
    float m_fChiCharge;                  // +1556
    int m_nChiChargeFrames;              // +1560
    int m_nChiPulse;                     // +1564
    CCombatAI* m_pCombatAI;                 // +1568
    CCombatAI* GetCombatAI() { return m_pCombatAI; }
    BOOL m_bCombatRemoved;                // +1572
    int m_nPreviousStyle;                // +1576
    BOOL m_bTemporaryStyle;              // +1580
    int m_nTemporaryStyleDuration;       // +1584
    unsigned char m_pReserved1588[4]; // +1588, not named yet
    unsigned __int64 m_nStyleStartTime; // +1592, when the current style was taken up
    BOOL m_bCombatCallbacks;              // +1600
    BOOL m_bPowerUpWanted;                // +1604, the wait for a power up is over
    BOOL m_bObtainPowerUp;               // +1608
    BOOL m_bUseDefaultStyleAI;               // +1612
    BOOL GetUseDefaultStyleAI() const { return m_bUseDefaultStyleAI; }
    unsigned short m_nCombatTemplate;       // +1616
    unsigned short GetCombatTemplate() const { return m_nCombatTemplate; }
    unsigned char m_pReserved1618[2]; // +1618, not named yet
    int m_nPowerUpCount;                 // +1620
    BOOL m_bUseAreaTransitions;           // +1624, area transition triggers move this creature
    BOOL m_bDisableCombatAI;              // +1628
    BOOL m_bDisableCombatAIFromScripting; // +1632
    int m_nCutsceneMove;                 // +1636
    BOOL m_bCombatAITargetted;            // +1640
    int m_nCastVFXCrust;                 // +1644
    int m_nHarmonicComboStyle;           // +1648
    BOOL m_bStyleRIMLoaded;               // +1652
    CStatusList m_cStatusList;          // +1656
    BOOL m_bDisplayStatusFloaties;        // +1668
    CDurationStatusList m_cDurationStatusList; // +1672
    unsigned long m_nStatusUpdateTime; // +1684
    CTransformationList m_cTransformations; // +1688
    CSoundCue m_aSoundCues[1];          // +1700
    CSoundCue* m_pLoopingSoundCue;       // +1792
    BOOL m_bItemAcquired;                // +1796
    int m_nCharm;                       // +1800
    int m_nIntimidate;                  // +1804
    int m_nIntuition;                   // +1808
    int m_nIconFloaty;                 // +1812
    int m_nFloatyIcon;                 // +1816
    BOOL m_bHilited;                     // +1820
    int m_nAttackSoundDelay;             // +1824
    unsigned long m_nLastHealSoundTime;  // +1828
    unsigned long m_nLastAttackSoundTime; // +1832
    BOOL m_bLipSyncing;                   // +1836
    int m_eEmotion;                      // +1840
    BOOL m_bEmotionHeld;                  // +1844
    unsigned short m_nSpawnAnimation;    // +1848
    unsigned short m_nDespawnAnimation;  // +1850
    float m_fDespawnTime;                // +1852
    StringCallBack* m_pDeathCallBack;                 // +1856
    float m_fSizeScale;                  // +1860
    BOOL m_bScriptFade;                  // +1864
    BOOL m_bFadeBody;                    // +1868
    unsigned long m_nFadeStartTime;      // +1872, the fading of a corpse, in milliseconds
    unsigned long m_nFadeEndTime;        // +1876
    Vector m_vDesiredOrientation;        // +1880
    Vector m_vTargetOrientation;         // +1892
    unsigned short m_nTurnAnimation;     // +1904
    unsigned char m_pReserved1906[2]; // +1906, not named yet
    float m_fTurnAngle;                  // +1908
    int m_nLastHitStyle;                 // +1912
    CObjectId m_oidLastCombatTarget;     // +1916
    int m_nNeutralBehavior;             // +1920
    unsigned char m_pReserved1924[4]; // +1924, not named yet
    unsigned __int64 m_nEmotionTime;     // +1928, when the delayed emotion is due
    float m_fDestAlpha;                  // +1936
    BOOL m_bUseDefaultDeath;             // +1940
    BOOL m_bIsHenchman;                  // +1944
    BOOL m_bSelectedHenchman;             // +1948
    int m_nHenchmanState;                // +1952
    class CCrustEffect* m_pPlotGiverEffect;                 // +1956
    class CCrustEffect* m_pTravelGiverEffect;                 // +1960
    BOOL m_bHexGridValid;                 // +1964
    BOOL m_bHealthOverride;              // +1968
    int m_nHealthOverride;              // +1972
    BOOL m_bChiOverride;                 // +1976
    int m_nChiOverride;                 // +1980
    BOOL m_bFocusOverride;               // +1984
    int m_nFocusOverride;               // +1988
    BOOL m_bDrunkOverride;               // +1992
    int m_nDrunkOverride;               // +1996
    int m_nVoiceOverAttempts;                 // +2000
    BOOL m_bEnableOrientationChange;     // +2004
    unsigned short m_nResumeAnimation;      // +2008, what a turn in a cutscene interrupts
    unsigned __int64 m_nPathStartTime;      // +2016
};
// PC 0x0040EE80
inline BOOL CCreature::GetIsStunnedOrKnockedDown()
{
    if (GetStatus(STATUS_STUNNED) || GetStatus(STATUS_KNOCKED_DOWN))
    {
        return TRUE;
    }
    return FALSE;
}
//
inline void CTargetingSystem::SetTarget(CObjectId oidTarget, unsigned short nTargetType)
{
    m_oidTarget = oidTarget;
    m_nTargetType = nTargetType;
    m_pCreature->ReorientToCombatTarget(NULL, TRUE, FALSE);
}

extern float CCREATURE_SUPERRUN_MULTIPLIER;
#endif

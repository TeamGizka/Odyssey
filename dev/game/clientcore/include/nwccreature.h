#ifndef __NWCCREATURE_H__
#define __NWCCREATURE_H__
extern float DriveWalkThreshold;
extern float fCombatTurnSpeed;

#include "exobase.h"
#include "math3d.h"
#include "gameobjectarray.h"
#include "SWCollisionMesh.h"

class CSWGuiInterfaceAction;
class CSWVisibilityNode;

class CSWCCombatAttackData
{
public:
    void ClearAttackData();

    enum AnimationEvent
    {
        ANIMATION_EVENT_ATTACK = 1,
        ANIMATION_EVENT_SPELL = 4,
        ANIMATION_EVENT_SEQUENCE = 5,
        ANIMATION_EVENT_TIMED = 6
    };
    unsigned char m_bHit;
    unsigned char m_nAttackState;
    short m_nAttackAnimation;

    OBJECT_ID m_oidCreature;

    union { short m_nAttackRoll; unsigned short m_nAttackDuration; };
    short m_nDamage;
    unsigned char m_nAttackResult;
    int m_nTargetObjectId;

    OBJECT_ID m_oidAttackObject;

    union { short m_nDamageType; unsigned short m_nAnimationLength;
            unsigned short m_nAnimationDelay; };
    union { short m_nDamageAmount; unsigned short m_nNextAnimation; };
    short m_nCriticalMultiplier;
    short m_nAttackFlags;
    int m_nImpactVisual;
    int m_nImpactX;
    char m_nImpactY;
    Vector m_vImpactPosition;
    int m_nAttackIndex;
    int m_nWeaponIndex;

    CSWCCombatAttackData* m_pNextAttack;

    union { int m_nAttackSequence; float m_fAnimationSpeed; };
    enum { EVENT_ANIMATION_TRANSITION = 5 };
    CSWCCombatAttackData();
    ~CSWCCombatAttackData();
    void Copy(CSWCCombatAttackData*);
};

class CSWCCreaturePartyStatus
{
public:
    BOOL m_bPartyMember;
    BOOL m_bSelectable;
    BOOL m_bAvailable;
    BOOL m_bLocked;
    BOOL m_bHasStatusObject;
    OBJECT_ID m_oidStatusObject;
    CExoString m_sStatusName;
    CSWCCreaturePartyStatus();
};

#include "swgui.h"
#include "nwcobject.h"
#include "exoresman.h"
#include "math3d.h"
#include <aurpointer.h>
#include "aurmodel.h"
#include "nwccreatureappearance.h"

class CSWCLevelUpStats;
class CSWCCombatAttackData;
class CSWCSpellCastVisual;
class CExoSoundSource;
class CSoundSet;
class CSWVisibilityNode;
struct STR_RES;
class CAurScene;
class CSWGui3DSceneView;
class CSWSCreature;
class CCAppearanceInfo;
class CSWCAnimBase;
class CAurObject;
class CResRef;
class CSWCCreatureAppearance;
class CSWSItem;
class CSWCPlaceable;
class CSWCStats_SpellLikeAbility;
class CSWVisibilityNode;

void SwitchWeaponEvent(CAurObject* pObject, char* sEvent, void* pContext);
void FootstepEvent(CAurObject* pObject, char* sEvent, void* pData);
void HitEvent(CAurObject* pObject, char* sEvent, void* pData);
void HitGroundEvent(CAurObject* pObject, char* sEvent, void* pData);
void SwingShortEvent(CAurObject* pObject, char* sEvent, void* pData);
void SwingLongEvent(CAurObject* pObject, char* sEvent, void* pData);
void SwingTwirlEvent(CAurObject* pObject, char* sEvent, void* pData);
void HitClashEvent(CAurObject* pObject, char* sEvent, void* pData);
void HitParryEvent(CAurObject* pObject, char* sEvent, void* pData);
void Blur(CAurObject* pObject, char* sEvent, void* pData);
void Unblur(CAurObject* pObject, char* sEvent, void* pData);
void GetPersonalRadius(CAurObject* pObject, char* sEvent, void* pData);
void GetCreatureRadius(CAurObject* pObject, char* sEvent, void* pData);

#define SWCCREATURE_FOOTSTEP_CALLBACK_DELAY 50.0f

#define SWCCREATURE_DRIVE_CORNER_OFFSET 0.06f
#define SWCCREATURE_WAYPOINT_LINE_DISTANCE 0.015625f
#define SWCCREATURE_WAYPOINT_LINE_WIDTH 0.015625f
#define SWCCREATURE_DRIVE_REVERSE_CORNER_OFFSET 0.03f
#define SWCCREATURE_TRIANGLE_RAY_HEIGHT 1.5f
#define SWCCREATURE_WALK_TRY_COLOR_STEP 0x1DE20000
#define SWCCREATURE_WALK_TRY_COLOR_MASK 0x01000000
#define WALK_TRY_SQUARE_COUNT 8
#define DRIVE_WALK_LAST_TRY 5

#define SWCCREATURE_POSITION_EPSILON_SQUARED 0.00001f
#define SWCCREATURE_POSITION_SNAP_DISTANCE_SQUARED 36.0f

#define SWCCREATURE_LOCK_DIRECTION_EPSILON_SQUARED 0.00001f

#define SWCCREATURE_SPEED_RAMP_TIME 1000.0f

#define SWCCREATURE_RUNNING_DRIVE_ACCELERATION 15.0f
#define SWCCREATURE_FAST_SPEED_RAMP_TIME 500.0f
#define SWCCREATURE_SLOWDOWN_SPEED_DIVISOR 2000000.0f
#define SWCCREATURE_MIN_SPEED_FACTOR 0.1f
#define SWCCREATURE_MIN_SLOWDOWN_RATIO 0.01f

#define SWCCREATURE_FOLLOW_SPEED_EPSILON 0.0001f

#define SWCCREATURE_WEAPON_OVERLAY_INTERVAL 2000
#define SWCCREATURE_FORM_MESSAGE_DURATION 4.0f
#define SWCCREATURE_CORPSE_GROUND_PITCH_MIN 65.0f
#define SWCCREATURE_CORPSE_GROUND_PITCH_MAX 80.0f
#define SWCCREATURE_GROUND_PITCH_MIN 40.0f

#define SWCCREATURE_SELF_FORCE_POWER_DISTANCE_SQUARED 0.0001f

#define SWCCREATURE_NASTY_ROOT_ROTATION (-HALF_PI)
#define SWCCREATURE_NASTY_EFFECT_HEIGHT 0.4f

#define __SWCCREATURE_CLASS_DEFINED__

#ifdef _XBOX
enum
{
    XBOX_ACTION_STEALTH = 1021
};
#endif

class CSWCCreature : public CSWCObject
{
public:
    BOOL CanUseMonkVisuals(BOOL bCheckWeapon);
    BOOL LookAt(OBJECT_ID oidTarget, float fTime);
    CSWCCreature();
    virtual ~CSWCCreature();
    int GetPauseReadyAnimation();
    void SetLightSaberThrowRate(float fRate);
    BOOL IsFriendlyUsableItem(CSWSItem* pItem);
    BOOL HasUsableItems(CSWCCreature* pLeader);
    void ActionInitiateCombatMode(unsigned long nAction, CSWCCreature* pInstigator);
    BOOL Moving();
    BOOL IsRangedWeapon(unsigned char nWeaponWield);
    void ActionMenuUsePassiveFeat(unsigned long nFeat, CSWCCreature* pTarget);
    void PartyMenuAwareness(OBJECT_ID oidTarget, CSWCCreature* pTarget);
    void PerformCancelDisguise();
    void GetFriendlyInterfaceActions(CSWCObject* pTarget, int nType,
                                    CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetHostileInterfaceActions(CSWCObject* pTarget, int nType,
                                   CExoArrayList<CSWGuiInterfaceAction>& lstActions);

    void AnimationUpdate();
    void AnimateFireAndForget();
    BOOL TestAIStateActionGroup(int nGroup);

    enum FireForgetLength
    {
        FIRE_FORGET_DEFAULT_LENGTH = 500,
        FIRE_FORGET_SPELL_LENGTH = 1330,
        FIRE_FORGET_SEQUENCE_LENGTH = 1000,
        FIRE_FORGET_IDLE_LENGTH = 50
    };

    enum TargetInterfaceTargetType
    {
        TARGET_INTERFACE_INVALID = -1,
        TARGET_INTERFACE_DOOR_OR_CONTAINER = 0,
        TARGET_INTERFACE_TRIGGER = 1,
        TARGET_INTERFACE_FRIENDLY = 2,
        TARGET_INTERFACE_HOSTILE = 3
    };
    char GetTargetInterfaceTargetType(CSWCObject* pTarget);
    void GetTargetActions(CSWCObject* pTarget, int nMenu,
                          CExoArrayList<CSWGuiInterfaceAction>& lActions);

    enum InterfaceTargetType
    {
        INTERFACE_TARGET_NONE = 0,
        INTERFACE_TARGET_DOOR_OR_CONTAINER = 1,
        INTERFACE_TARGET_TRIGGER = 2,
        INTERFACE_TARGET_FRIENDLY = 3,
        INTERFACE_TARGET_HOSTILE = 4
    };
    int GetInterfaceTargetType(CSWCObject* pTarget);
    void UpdateMonkVisuals();

    void HandleConjuringCreature();
    void HandleSwitchWeapon();
    // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual CSWCCreature* AsSWCCreature()
    {
        return this;
    }

    virtual CExoString GetName();
    virtual void AIUpdate();
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags);
    virtual void UnloadModel();
    Vector GetRandomPoint(float fRadius);
    virtual void UnloadModel(unsigned char nModel);
    virtual void SetArea(CSWCArea* pArea);
    virtual void SetPosition(const Vector& vPosition);
    BOOL SetPrecalculatedPosition(const Vector& vPosition);
    void EvaluateNewWayPoints(int nCount, Vector* pWayPoints, int nPathType,
                              const Vector& vPosition);

    virtual void AddFireForgetAnimation(unsigned short nAnimation, void* pData);
    virtual float GetHeadHeightOffset();
    virtual unsigned short GetPortraitId();

    enum
    {
        PORTRAIT_INVALID = 0xffff,
        STRREF_IMPLANT_NAME_REGEN = 48429,
        STRREF_IMPLANT_NAME_STR = 48430,
        STRREF_IMPLANT_NAME_AGI = 48431,
        STRREF_IMPLANT_NAME_END = 48432,
        ACTION_BEHAVIOR_AGGRESSIVE = 1040,
        ACTION_BEHAVIOR_PASSIVE = 1041,
        ACTION_BEHAVIOR_RANGED = 1042,
        ACTION_BEHAVIOR_STATIONARY = 1043,
        ACTION_BEHAVIOR_SUPPORT = 1044,
        AI_STATE_AGGRESSIVE = 9,
        AI_STATE_PASSIVE = 10,
        AI_STATE_RANGED = 11,
        AI_STATE_STATIONARY = 12,
        AI_STATE_SUPPORT = 13,
        AI_SCRIPT_ROW_SUPPORT = 4,
        STRREF_BEHAVIOR_AGGRESSIVE = 123708,
        STRREF_BEHAVIOR_RANGED = 123710,
        STRREF_BEHAVIOR_STATIONARY = 123711,
        STRREF_BEHAVIOR_JEDI_SUPPORT = 126014,
        STRREF_BEHAVIOR_GRENADIER_NAME = 126053,
        STRREF_BEHAVIOR_GRENADIER = 126054,
        TUTORIAL_BEHAVIOR_AGGRESSIVE = 61,
        TUTORIAL_BEHAVIOR_RANGED = 63,
        TUTORIAL_BEHAVIOR_STATIONARY = 64,
        TUTORIAL_BEHAVIOR_JEDI_SUPPORT = 65,
        TUTORIAL_BEHAVIOR_GRENADIER = 66,
        TUTORIAL_INVALID = 255,
        ACTION_SWAP_IMPLANT_REGEN = 1032,
        ACTION_SWAP_IMPLANT_STR = 1033,
        ACTION_SWAP_IMPLANT_END = 1034,
        ACTION_SWAP_IMPLANT_AGI = 1035,
        CANDEROUS_IMPLANT_REGEN = 1,
        CANDEROUS_IMPLANT_STR = 2,
        CANDEROUS_IMPLANT_END = 3,
        CANDEROUS_IMPLANT_AGI = 4,
        STRREF_IMPLANT_REGEN = 48438,
        STRREF_IMPLANT_STR = 48439,
        STRREF_IMPLANT_END = 48440,
        STRREF_IMPLANT_AGI = 48441,
        STRREF_FORM_SABER_I_SHII_CHO = 124098,
        STRREF_FORM_SABER_II_MAKASHI = 124099,
        STRREF_FORM_SABER_III_SORESU = 124100,
        STRREF_FORM_SABER_IV_ATARU = 124101,
        STRREF_FORM_SABER_V_SHIEN = 124102,
        STRREF_FORM_SABER_VI_NIMAN = 124103,
        STRREF_FORM_SABER_VII_JUYO = 124104,
        STRREF_FORM_FORCE_I_FOCUS = 124105,
        STRREF_FORM_FORCE_II_POTENCY = 124106,
        STRREF_FORM_FORCE_III_AFFINITY = 124107,
        STRREF_FORM_FORCE_IV_MASTERY = 124108,
        SWITCH_WEAPONS_DELAY = 1000
    };
    virtual void RemoveShadowBlob();
    virtual BOOL LipSync(const CResRef& cLip);
    virtual void ClientServerSyncHandler_Position(const Vector& vPosition,
                                                  int nFlags, float fTime);
    virtual CAurObject* GetModel(unsigned char nModel, BOOL bForceAppearanceUpdate);
    void ShowFeedbackBubbleText();
    void ResetUpdateTimes(unsigned long nDay, unsigned long nTime);
    void UpdateAreaId();
    virtual void UpdatePopUpBubble();
    void PerformFeat(int nFeat, OBJECT_ID oidTarget);
    void SetPopUpBubbleDecayTime(float fDecayTime);
    void SetItemUnEquippedByMe(OBJECT_ID oidItem);
    void ResetDesiredPositionTimer();
    float ComputeSpeedFactor(float fSpeed);

    enum SpeedRampMode { SPEED_RAMP_FAST = 1 };

    void MoveCreatureToPosition(const Vector& vPosition);
    void UpdateRelativePerception(OBJECT_ID oidObject);

    void UpdateRelativePerception(CSWVisibilityNode* pNode);

    void SetDesiredWalkOrientation(const Vector& vOrientation);

    void SetDesiredStationaryOrientation(const Vector& vOrientation);
    void SetDesiredOrientationForLock();
    void SetLockOrientationToObject(OBJECT_ID oidTarget, BOOL bForce);
    void StripEquippedItems();
    void PlaySoundSetSound(unsigned short nSound, BOOL bFlag);
    BOOL GetSoundSetStrres(unsigned short nSound, STR_RES& strRes);
    virtual void SetPortrait(const CResRef& cPortrait);
    void SetSoundSet(unsigned short nSoundSet);
    virtual CResRef GetPortrait(BOOL bAlternate);
    virtual CResRef GetPortrait(unsigned char nSize);
    virtual Vector* GetCurrentWayPoint();
    virtual Vector* GetEndWayPoint();
    virtual Vector* GetStartWayPoint();
    int GetWayPoints(unsigned short* pnWayPointCount, Vector** ppWayPoints,
                     unsigned short* pnCurrentWayPoint);
    void SetWayPoints(unsigned short nWayPointCount, Vector* pWayPoints);
    virtual BOOL RequestModel(const CResRef& cModel, const CResRef& cTexture,
                              unsigned char nAnimType);
    virtual BOOL MoveToNextWayPoint();

    CSWSCreature* GetServerCreature();
    unsigned char GetMenuPoint(Vector& vPoint);

    enum MenuPointResult
    {
        MENU_POINT_IN_FRONT = 1,
        MENU_POINT_BEHIND = 2
    };
    float GetLightSaberThrowRate();
    int GetForceShield();

    enum PersonalActionMenu
    {
#ifndef _XBOX
        PERSONAL_ACTION_FORCE_POWERS = 0,
        PERSONAL_ACTION_MEDICAL_ITEMS = 1,
        PERSONAL_ACTION_USABLE_ITEMS = 2,
        PERSONAL_ACTION_MINES = 3,
        PERSONAL_ACTION_BEHAVIORS = 4,
        PERSONAL_ACTION_STANCES = 5,
#else
        PERSONAL_ACTION_DEFAULT = 0,
        PERSONAL_ACTION_MINES = 2,
        PERSONAL_ACTION_FORCE_POWERS = 3,
        PERSONAL_ACTION_USABLE_ITEMS = 4,
        PERSONAL_ACTION_STANCES = 5,
        PERSONAL_ACTION_BEHAVIORS = 6,
#endif
        SUBRACE_BEAST = 2
    };
    enum UsableItemActionMask
    {
        USABLE_ITEM_ACTION_MASK_MEDICAL = 1,
        USABLE_ITEM_ACTION_MASK_MINES = 2,
        USABLE_ITEM_ACTION_MASK_OTHER = 4
    };
    void GetPersonalActions(int nMenu, CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetSelfForcePowers(CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetHostileForcePowers(CSWCObject* pTarget,
                              CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetEquipmentForcePowers(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                                 unsigned long nType, int nExclusion,
                                 unsigned long nItemMask);
    void GetUsableItems(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                       unsigned char nActionMask);

    void CreateUsableItemEntry(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                             CSWSItem* pItem, BOOL bEquipped,
                             unsigned char nActionMask);
    void GetHostileItems(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                         CSWCCreature* pTarget);
    BOOL IsHostileUsableItem(CSWSItem* pItem);
    int GetMatchingEquippedItemCount(CSWSItem* pItem);
    void SetBaseCNPCAlignment(short nAlignment);
    void ActionMenuSwitchWeapons(unsigned long nAction, CSWCCreature* pInstigator);
    void PartyMenuUseItemSelect(OBJECT_ID oidItem, CSWCCreature* pTarget);
    void ActionMenuForm(unsigned long nAction, CSWCCreature* pInstigator);
    void ActionSwapImplant(int nAction);
    void ActionMenuSelectBehavior(unsigned long nAction, CSWCCreature* pInstigator);
    void GetMines(CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void ActionMenuSetMine(OBJECT_ID oidItem, CSWCCreature* pTarget);
    void GetBehaviors(CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetStances(CExoArrayList<CSWGuiInterfaceAction>& lstActions, int nMenu);
    void GetWookieeRage(CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetSwappableImplants(CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetDroidConfusion(CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWCObject* pTarget);
    void ActionMenuSwapImplantRegen(unsigned long nAction, CSWCCreature* pInstigator);
    void ActionMenuSwapImplantStr(unsigned long nAction, CSWCCreature* pInstigator);
    void ActionMenuSwapImplantAgi(unsigned long nAction, CSWCCreature* pInstigator);
    void ActionMenuSwapImplantEnd(unsigned long nAction, CSWCCreature* pInstigator);
    void CreateHostileItemEntry(CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWSItem* pItem,
                                CSWCPlaceable* pTarget);
    void GetHostileItems(CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWCPlaceable* pTarget);
    static const unsigned long ACTION_SWITCH_WEAPONS_SECOND_SET = 0xFFFFFFFF;
    void CreateHostileItemEntry(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                               CSWSItem* pItem, CSWCCreature* pTarget);
    int CheckFeat(int nFeat1, int nFeat2, int nFeat3);
    void GetCombatFeatsSkills(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                             CSWCCreature* pTarget);
    void EnableFeatForMenu(int nFeat,
                           CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                           PFNMENUACTION pfnAction, CSWCCreature* pTarget);
    void ActionMenuUseAttackFeat(unsigned long nFeat, CSWCCreature* pTarget);
    void SaveCharGenCreature();
    CExoString GetSaveCreatureFilename(const CExoString& sFirstName,
                                      const CExoString& sLastName);
    BOOL CanSee(CSWCObject* pObject);
    BOOL IsInjured();
    int GetFreeLookVideoEffect();
    float GetCameraOffset();
    void SetAlignmentGoodEvil(short nAlignment);
    void UpdateShadowBlob();
    virtual BOOL ApplyShadowBlob();
    CSWCCreatureAppearance* GetAppearance() { return m_pAppearance; }  // Xbox 0x003065D0
    OBJECT_ID GetEquippedItemID(unsigned long nSlot);
    void BlurWeapon(BOOL bBlur);

    BOOL ResetAnimationState();
    void EquipToInventorySlot(unsigned long nSlot, CSWCItem* pItem, BOOL bSuppressDraw);
    void SetEquippedItemID(unsigned long nSlot, OBJECT_ID oidItem);
    void HandleItemProperties(CSWCItem* pItem, unsigned long nSlot);
    void SetLastInstant(unsigned long nSlot, int nLastInstant);
    int GetLastInstant(unsigned long nSlot);
    OBJECT_ID GetAttackingWeapon(int nAttackType);
    void SetAppearance(CSWCCreatureAppearance* pAppearance, unsigned char nMode,
                       BOOL bUpdate);
    void UpdateLookAt();
    virtual unsigned char GetReticlePoint(Vector& vPoint);
    void RotateCreatureToOrientation(const Vector& vOrientation);

    void FollowAnimationUpdate();

    void DriveAnimationUpdate();
    BOOL IsLeaderUsableItem(CSWSItem* pItem, int nSlot, unsigned char nMask);
    void SwitchMode(int nMode);
    float GetDriveAcceleration();
    BOOL IsDriveAnimationBlocked();
    static const int MODE_DEFAULT;
    static const int MODE_SWDRIVE;
    static const int MODE_SWCOMBAT;

    static const unsigned short CCREATURE_EMOTE_ANIMATION[13];
    static const unsigned short CCREATURE_EMOTE_SOUNDID[13];
    static const unsigned long CCREATURE_EMOTE_STRREF[13];
    static const char* CCREATURE_EMOTE_ICON[13];

    enum { EMOTE_SOUND_INVALID = 0xFFFF };

    enum AppearancePartMask
    {
        APPEARANCE_PART_BODY = 1,
        APPEARANCE_PART_HEAD = 2,
        APPEARANCE_PART_TAIL = 4,
        APPEARANCE_PART_WING = 8
    };
    BOOL SetAppearance(CCAppearanceInfo* pAppearance, unsigned char nMode,
                       BOOL bUpdate, BOOL bKeepAlignment = FALSE);

    enum CGPauseAnimation
    {
        CG_PAUSE_1 = 0,
        CG_PAUSE_2 = 1,
        CG_PAUSE_COUNT = 2
    };
    enum CGGestureAnimation
    {
        CG_GESTURE_GREETING = 0,
        CG_GESTURE_HEAD_TURN_LEFT = 1,
        CG_GESTURE_HEAD_TURN_RIGHT = 2,
        CG_GESTURE_PAUSE_BORED = 3,
        CG_GESTURE_PAUSE_SHORT = 4,
        CG_GESTURE_PAUSE_3 = 5,
        CG_GESTURE_COUNT = 6
    };
    void CGPauseCycle(float fTimeStep, BOOL bInitialize);
    void SetInParty(BOOL bInParty, BOOL bFlag);
    int SetInParty(BOOL bInParty);
    void SetOverrideLightsaberState(BOOL bOverride, BOOL bPowered,
                                    BOOL bShowTransition);
    void SetName(const CExoString& sFirstName, const CExoString& sLastName);
    int SetEngagedState(int nState);
    BOOL IsHostile();
    void DoFootstepAudio(unsigned char nFootstep);

    void DoFootstepVisual(unsigned char nFootstep, BOOL bUpdateGroundHeight);

    enum FootstepVisual
    {
        FOOTSTEP_VISUAL_SPLASH = 0,
        FOOTSTEP_VISUAL_DUST = 1,
        FOOTSTEP_VISUAL_LEAF = 2
    };
    void DoFootstepRumble(int nFootstepType);
    void PlayFootstep();
    BOOL PlayHitSound(CSWCCombatAttackData* pAttackData, BOOL bQueued);
    int PlaySwingSound(const CExoString& sSound,
                       CSWCCombatAttackData* pAttackData, int nSoundType);
    int LoadRollingFootstepSound();
    void PlayRollingFootstepSound(BOOL bRunning);
    void StopRollingFootstepSound();
    void UpdateRollingFootstepSound();
    BOOL ShowLightSaberContactVisual(CSWCCombatAttackData* pAttackData);

    enum { HIT_VISUAL_IMPACT = 1 };
    BOOL SpawnHitVisuals(unsigned char nMode, CSWCCombatAttackData* pAttackData,
                       const Vector& vDirection, const CExoString& sHook);
    BOOL UnHilite(unsigned char nMode);
    virtual BOOL Hilite(const Vector& vColor, unsigned char nModel, float fSpeed,
                        BOOL bPulse);
    CAurObject* GetCreatureLight(BOOL bRequireEnabled);
    float GetHeadTurnHorizontal();
    float GetHeadTurnVertical();
    void SetNewLoopingCreatureSound(const CExoString& sSound);
    int ResolveSpecialAttackVisualsMelee(int nAttackType, int nType2Animation,
                                     int nType3Animation, int nType4Animation);
    int StopAmbientPauseAnim();
    void DeleteLoopingCreatureSound();
    int ResolveAttackIndex(unsigned short nAnimation, BOOL bInCombat,
                           int nPreviousIndex);
    BOOL IsCreature();
    BOOL InCreatureCombat(CSWCObject* pTarget);
    int UpdateMeleeAttackData(unsigned short nAnimation, int nAttackType, BOOL bInCombat,
                              int nWieldClass);
    int UpdateRangedAttackData(int nAttackType, int nWieldClass);
    BOOL UpdateAttackData(unsigned short* pAnimation, CSWCCombatAttackData* pAttackData);
    unsigned short ResolveReactionAnimation(unsigned short nAnimation, unsigned short nReaction,
                                 int nWieldClass);
    void ResolveSpecialAttackVisuals(int nAttackType, int nWieldClass, BOOL bRanged);

    enum { ATTACK_ANIMATION_INVALID = 0xffff };

    enum { COMBAT_ANIMATION_OVERRIDE_OBJECT_ID = -1 };
    void AttachToScene(CAurScene* pScene);
    void Setup3DScene(CSWGui3DSceneView& cView, CSWCCreature* pCreature,
                      CSWSCreature* pServerCreature, BOOL bFlag);

    unsigned long GetGold() { return m_nGold; }

    unsigned short GetSoundSet() { return m_nSoundSet; }
    CSWCCreaturePartyStatus* GetPartyStatus() { return m_pPartyStatus; }

    CSWCLevelUpStats* GetStats()
    {
        return m_pStats;
    }

    OBJECT_ID GetObjectId()
    {
        return m_nId;
    }

    void PerformCombatFeat(unsigned short nFeat, CSWCCreature* pTarget);
    void PerformUseHostileItem(OBJECT_ID oidItem, CSWCCreature* pTarget);
    void PartyMenuUseHostileItem(OBJECT_ID oidItem, CSWCCreature* pTarget);
    void ActionMenuAttack(unsigned long nAction, CSWCCreature* pInstigator);
    void ActionInitiateDialog(unsigned long nAction, CSWCCreature* pInstigator);
    void ForceMenuAction(unsigned long nAction, CSWCCreature* pTarget);
    void ForceMenuHostileAction(unsigned long nAction, CSWCCreature* pTarget);
    void PartyMenuUseItem(OBJECT_ID oidItem, CSWCCreature* pTarget);
    void SetCombatMode(BOOL bCombatMode);
    BOOL IsStealthCapable();
    BOOL CanSwapWeapons();

    void SetStealthState(int nState, BOOL bSuppressAnimation);
    void PartyMenuStealth(OBJECT_ID oidTarget, CSWCCreature* pTarget);
    void SetThrownLightsaber(OBJECT_ID oidLightsaber);
    void PerformGiveItem(OBJECT_ID oidItem, OBJECT_ID oidTarget,
                         int nStack);
    void PerformAttack(OBJECT_ID oidTarget);
    void PerformToggleMode(int nMode, OBJECT_ID oidTarget);
    void PerformExamine(OBJECT_ID oidTarget);
    void PerformDialog(OBJECT_ID oidTarget);
    void PerformPickupItem(OBJECT_ID oidItem);
    void PerformDropItem(OBJECT_ID oidItem);
    void PerformEquipItem(OBJECT_ID oidItem, unsigned long nSlot);
    void PerformUnEquipItem(OBJECT_ID oidItem);
    void PerformToggleEquip(OBJECT_ID oidItem, OBJECT_ID oidSecondaryItem);
    void PerformSkill(unsigned char nSkill, unsigned char nUseType,
                      OBJECT_ID oidTarget);
    void PerformEmote(int nEmote);
    void PerformCastSpell(unsigned long nSpell, OBJECT_ID oidTarget,
                          const Vector& vTarget, unsigned char nMultiClass,
                          unsigned char nDomainLevel, unsigned char nMetaMagic, BOOL bCheat);
    void PerformCastSpellLikeAbility(unsigned long nSpell, unsigned char nCasterLevel, OBJECT_ID oidTarget, const Vector& vTarget);
    void PerformQuickChat(int nQuickChat);
    unsigned char CanDualWield(CSWCItem* pItem);
    void ComputeZValue(CSWCArea* pArea, Vector* pPosition, float fCurrentZ,
                       Vector* pNormal);
    void PerformUseItem(OBJECT_ID oidItem, int nPropertyIndex, OBJECT_ID oidTarget,
                        const Vector& vTarget);

    virtual void ClientServerSyncHandler_Orientation(const Vector& vOrientation);
    virtual void ClientServerSyncHandler_Animation(int nAnimation,
                                                   float fSpeed);

    enum
    {
        CREATURE_TYPE_UNLIMITED_WIELD = 1,
        CREATURE_TYPE_LIMITED_WIELD = 2
    };
    void SetCreatureType(unsigned char nType);

    void UpdateWeaponClass();

    enum
    {
        MONK_VISUAL_APPEARANCE_1 = 4,
        MONK_VISUAL_APPEARANCE_2 = 6,
        ALIGNMENT_SIMPLE_EVIL = 3
    };
    enum
    {
        SPECIAL_ATTACK_VISUAL_KI_1 = 0,
        SPECIAL_ATTACK_VISUAL_KI_2 = 1,
        SPECIAL_ATTACK_VISUAL_STUN = 2,
        SPECIAL_ATTACK_VISUAL_QUIVER = 3
    };
    enum
    {
        SPECIAL_ATTACK_ANIMATION_HAND_1 = 10202,
        SPECIAL_ATTACK_ANIMATION_HAND_2 = 10203,
        SPECIAL_ATTACK_ANIMATION_RIGHT_FOOT_1 = 10204,
        SPECIAL_ATTACK_ANIMATION_LEFT_FOOT_1 = 10205,
        SPECIAL_ATTACK_ANIMATION_HAND_OVERLAY = 10254,
        SPECIAL_ATTACK_ANIMATION_RIGHT_FOOT_2 = 10263,
        SPECIAL_ATTACK_ANIMATION_LEFT_FOOT_2 = 10264,
        SPECIAL_ATTACK_ANIMATION_LEFT_FOOT_3 = 10265
    };
    void LoadMonkVisuals();
    void UnloadMonkVisuals();
    void LoadSpecialAttacks(unsigned char nType);
    void PlaySpecialAttacks(unsigned char nAttack);
    void StopSpecialAttacks(unsigned char nType);

    void UpdateVisibleWeapons(unsigned long nSlot, CSWCItem* pItem, BOOL bInstant,
                              BOOL bSuppressDraw);
    BOOL RequestAppearance(CCAppearanceInfo* pCAppearanceInfo,
                           unsigned char nParts);
    BOOL ClientSideWalkCommand(Vector& vTarget, unsigned char nType, unsigned char nFlags);
    int GetRelativeWeaponSize(CSWCItem* pItem);
    virtual void SetPortraitId(unsigned short nPortraitId);
    CSWCAnimBase* SetSpecialWalkAnimation(unsigned char nSpecialWalkAnimation);
    CSWCAnimBase* SetRunLooksAwful(BOOL bRunLooksAwful);
    void HideEquippedHeadItem();
    void ShowEquippedHeadItem();
    void HideEquippedItemsForCasting(const CResRef& cResRight, const CResRef& cResLeft);
    void ShowEquippedItems();
    virtual void TurnOnShadows();
    virtual void TurnOffShadows();
    void ReAttachCamera();
    void ResetCameraToFollow();
    virtual CAurObject* GetCameraFollowPart();
    int GetFollowingBody();
    int GetArmourClass();
    float GetSWAnimationSpeed() { return m_fSWAnimationSpeed; }
    void SetSWAnimationSpeed(float fSpeed, float fTargetSpeed);
    virtual void SetQuededAnimationCallback();
    BOOL ClearQuededAnimationCallback();
    int BarkString(OBJECT_ID oidObject, CExoString const& sString,
                   CResRef const& cResRef, BOOL bForceVisible);
    BOOL StopLipSync();
    int BarkBubble(OBJECT_ID oidObject, const CExoString& sText,
                   const CResRef& cSound, BOOL bForceVisible);

    enum AnimationCallbackSlot
    {
        CALLBACK_FOOTSTEP = 0,
        CALLBACK_HIT = 1,
        CALLBACK_HIT_GROUND = 3,
        CALLBACK_SWING_SHORT = 4,
        CALLBACK_SWING_LONG = 5,
        CALLBACK_SWING_TWIRL = 6,
        CALLBACK_HIT_CLASH = 7,
        CALLBACK_HIT_CONTACT = 8,
        CALLBACK_HIT_PARRY = 9,
        CALLBACK_BLUR_START = 10,
        CALLBACK_BLUR_END = 11,
        CALLBACK_DONE_ATTACK_01 = 12,
        CALLBACK_DONE_ATTACK_02 = 13,
        CALLBACK_GET_PERSONAL_RADIUS = 14,
        CALLBACK_GET_CREATURE_RADIUS = 15,
        CALLBACK_GET_PATH = 16
    };
    void RegisterCallbacks();
    void UnRegisterCallbacks();
    void PlayDrawAnimation(unsigned short nValue);
    BOOL ComputeWeaponOverlays(BOOL bCheckAnimations, BOOL bUnused);
    void ClearVisibilityList();
    void HideEquippedItems(CResRef const& cResRight, CResRef const& cResLeft);
    void ForceAppearanceUpdate();
    void CreateNewSpellLikeAbilityList();
    void DeleteSpellLikeAbilityList();
    unsigned char GetSpellLikeAbilityUsesLeft(unsigned long nSpell, unsigned char nCasterLevel);
    void SetCombatState(BOOL bState);
    void SetDisableLookAt(BOOL bDisable);

    enum { COMBAT_STATE_ACTIVE = 1 };

    CAurObject* m_apOwnedObjects[12];

    CAurObject* m_pBloodEffect;

    CAurObject* m_pHitEffect;
    CAurObject* m_pDeathEffect;
    int m_nCombatState;
    int m_nEngagedState;

    BOOL m_bCombatReady;
    unsigned long m_nGold;
    int m_nItemComponent;
    int m_nChemicals;
#ifdef _XBOX
    float m_fInventoryUpdateTime;
#else
    int m_nInventoryUpdateTime;
#endif

    BOOL m_bWeaponDrawBlocked;
    int m_nWeaponDrawState;

    int m_nWeaponCheckTimer;
    int m_nWeaponOverlayTimer;
    CAurObject* m_pWeaponOverlay;

    CAurObject* m_apAttachedModels[4];
    CAurObject* m_pMonkVisual;
    BOOL m_bMonkEyesLoaded;
    BOOL m_bMonkEyes01Loaded;
    CExoSoundSource* m_pLoopingSound;

    BOOL m_bLoopingSoundPlaying;
    unsigned short m_nLoopingSoundId;

    BOOL m_bDeadSelectable;
    BOOL m_bLoopingSoundEnabled;
    int m_nDetectState;

    int m_nStealthState;
    int m_nParryState;
    int m_nPowerAttackState;
    int m_nImprovedPowerAttackState;
    int m_nCriticalStrikeState;
    int m_nRapidShotState;
    int m_nFlurryState;

    BOOL m_bInvisibilityVisualApplied;
    int m_nEncumbranceState;
    BOOL m_bMovementSpeedLimited;
    Vector* m_pWayPoints;
    Vector* m_pCurrentWayPoint;

    Vector m_vMoveOrientation;
    Vector m_vDesiredOrientation;
    Vector m_vDesiredPosition;
    unsigned long m_nDesiredPositionTimer;
    unsigned short m_nWayPointCount;
    unsigned char m_nWayPointState;
    unsigned char m_nLastWayPointSequence;
    unsigned char m_nWayPointSequence;

    int m_nSpeedRampMode;
    float m_fSpeedFactor;
    float m_fCustomSpeed;
    Vector m_vVelocity;

    float m_fWalkSpeed;

    float m_fDriveSpeed;
    BOOL m_bCustomSpeed;
    unsigned char m_nCreatureType;
    CSWCCreatureAppearance* m_pAppearance;

    enum EquippedItemIndex
    {
        EQUIPPED_ITEM_RIGHTHAND = 4,
        EQUIPPED_ITEM_LEFTHAND = 5,
        EQUIPPED_ITEM_RIGHTRING = 7,
        EQUIPPED_ITEM_NECK = 8,
        EQUIPPED_ITEM_ARMS = 10
    };

    enum { EQUIPPED_ITEM_COUNT = 20 };
    enum { EQUIPPED_MENU_ITEM_COUNT = 15 };
    OBJECT_ID m_aoidEquippedItems[EQUIPPED_ITEM_COUNT];

    OBJECT_ID m_oidVisibleRightWeapon;
    OBJECT_ID m_oidVisibleLeftWeapon;
    int m_anLastInstant[EQUIPPED_ITEM_COUNT];
    CSWCCombatAttackData* m_apAttackData[2];

    BOOL m_bConjuringCreature;
    int m_nConjuringSpell;
    OBJECT_ID m_oidConjuringTarget;
    BOOL m_bBlurWeapon;

    unsigned short m_nWeaponOverlayState;

    enum ReadyAnimationState
    {
        READY_ANIMATION_STATE_ATTACK = 2,
        READY_ANIMATION_STATE_3 = 3,
        READY_ANIMATION_STATE_CAST_SPELL = 14
    };
    unsigned char m_nReadyAnimationState;

    union
    {
        unsigned short m_nMovementFlags;
        struct { unsigned short m_bRunning : 1; unsigned short : 15; };
    };
    OBJECT_ID m_oidCombatTarget;

    enum { HOSTILE_STATE_HOSTILE = 2 };
    unsigned char m_nReputationToPlayer;
    CResRef m_cConversation;
    CSWCSpellCastVisual* m_pSpellCastVisual;

    OBJECT_ID m_oidLockTarget;
    CSWCLevelUpStats* m_pStats;
    unsigned short m_nSoundSet;

    BOOL m_bWetFootstep;

    float m_fFootstepGroundHeight;
    unsigned long m_nFootstepDelay;
    CSWCCreaturePartyStatus* m_pPartyStatus;
    unsigned long m_nCameraFollowDelay;
    BOOL m_bCameraFollowPending;
    BOOL m_bCameraFollowSnap;
    unsigned char m_aRequestedAppearance[0x3C];

    CSWCAnimBase* m_pPendingAnimBase;
    float m_fPendingSpeedFactor;

    CExoArrayList<CSWVisibilityNode*> m_lstVisibilityList;
    CSoundSet* m_pSoundSet;
    BOOL m_bDisguised;
    BOOL m_bCommandable;
    BOOL m_bExcited;

    OBJECT_ID m_aoidRecentAttackers[4];

    unsigned short m_nAppearance;
    unsigned long m_nAmbientPauseTimer;
    unsigned long m_nAmbientPauseDelay;
    BOOL m_bAmbientPause;
    OBJECT_ID m_oidArea;
    CExoArrayList<CSWCStats_SpellLikeAbility> *m_pSpellLikeAbilityList;
    BOOL m_bInParty;
    int m_nMode;
    int m_nPreviousMode;
    float m_fSWAnimationSpeed;
    float m_fSWTargetAnimationSpeed;
    float m_fDriveTurnAngle;

    int m_nFollowAnimation;
    int m_nCurrentAttackIndex;
    int m_nPreviousAttackIndex;
    OBJECT_ID m_oidThrownLightsaber;
    BOOL m_bEquippedItemsHidden;
    BOOL m_bEquippedHeadItemHidden;

    unsigned short m_nServerUpdateValue;
    BOOL m_bOverrideLightsaberState;
    OBJECT_ID m_oidParentCorpse;

    unsigned char m_bDriveRunning;
    OBJECT_ID m_oidLookAtTarget;
    int m_nAttackAnimationOverride;
    CallBack* m_apAnimationCallbacks[17];
    CExoSoundSource* m_pRollingFootstepSound;

    float m_fRollingFootstepPitchOffset;
    BOOL m_bRollingFootstepPlaying;
    BOOL m_bRollingFootstepRunning;
    unsigned long m_bCombatMode : 1;
    unsigned long m_bLevelUpSent : 1;
    unsigned long : 30;

    unsigned short m_nDrawAnimation;
#ifndef _XBOX
    float m_fFreeLookTurn;
#endif
    int m_nWeaponSwitchDelay;
    int m_nLastAIUpdateTime;
    BOOL m_bPuppet;
#ifdef _XBOX

    BOOL IsLeaderUsableItem(CSWSItem* pItem, int nSlot);

    void CreateUsableItemEntry(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                               CSWSItem* pItem, BOOL bEquipped);
    void GetUsableItems(CExoArrayList<CSWGuiInterfaceAction>& lstActions);
    void GetNonCombatFeatsSkills(CExoArrayList<CSWGuiInterfaceAction>& lstActions);
#endif
};

#endif

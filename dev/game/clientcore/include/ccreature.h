#ifndef CCREATURE_H
#define CCREATURE_H

#include "cobject.h"
#include "m2da.h"
#include "Inventory.h"
#include "sscriptevent.h"
#include "saicommand.h"
#include "Message.h"
#include "CreatureProperty.h"
#include "PartyTactics.h"
#include "ObjectIDLookupPolicies.h"
#include "MovementController.h"
#include "NodeAttachSystem.h"

class CCItem;
class AttachRuneToItemMessage;
class DetachRuneFromItemMessage;
class CCPortrait;
class CombatController;
class CCParty;
class CCCreature;
class Floaty;

enum
{
    FLOATY_TYPE_SELECTION = 1,
    FLOATY_TYPE_STATS = 5
};

class CDriveController
{
public:
    void Stop();
};

enum
{
    ABILITY_REMOVE_FROM_CREATURE = 1,
    ABILITY_REMOVE_FROM_PLAYER_STATS = 2,
    ABILITY_REMOVE_FROM_ALL = 3
};

class CCCreatureStats : public SmartData::SmartObject
{
public:
    bool HasAbility(int a_nAbility, const ECBase::ECString& a_sSourceTag, unsigned int a_nSourceId);
    bool HasAbility(int a_nAbility, int a_nType);
    int GetBackground() const;
    int GetRace() const;
    void SetRace(int a_nRace);
    void UpdateAbilities();
    void UpdateModifiers();
    void ClearPartyData();
    int GetAutoLevelMode();
    void SetAutoLevel(int a_nAutoLevel);
    void SetCurrentValue(int a_nProperty, float a_fValue, bool a_bNotify);
    void CreatePlayerStats();
    void NotifyPartyChange(int a_nChange, CCCreature* a_pCreature);
    void NotifyPartyRemove(int a_nChange, CCCreature* a_pCreature);
    void CancelModalAbilities(bool a_bAll, int a_nAbility, bool a_bEffects);
    void AddAbility(int a_nAbility, int a_nType, unsigned int a_nItemId);
    void RemoveAbility(int a_nAbility, int a_nType, const ECBase::ECString* a_pSourceTag, int a_nRemoveMode);

    unsigned char m_aStatsData[160];
    ECBase::ECDynArray<unsigned int> m_aActiveModalAbilities;
    unsigned char m_aAbilityData[136];
    CreaturePropertyList m_Properties;
    void*         m_pPlayerStats;
    unsigned char m_aStatsTail[8];
};

enum
{
    APR_TYPE_DWARF = 3,
    APPEARANCE_WISP = 14
};

enum
{
    ANIMATION_IDLE_TWITCH_V1 = 640,
    ANIMATION_IDLE_TWITCH_COUNT = 5,
    ANIMATION_ATTACK_V1 = 107
};

enum
{
    VFX_SPARKS_IMPACT = 8,
    VFX_BLOOD_DECAPITATION = 1026
};

enum
{
    SLIDE_MOTION_TIME = 500
};

class CAppearance
{
public:
    CAppearance();
    virtual ~CAppearance();
    CAppearance& operator=(const CAppearance& a_Other);
    void SetRacialType(int a_nRacialType);

    unsigned char m_aAppearanceData[76];
    unsigned char m_nBodyType;
    unsigned char m_aAppearanceInfo[3];
    int           m_nRacialType;
    unsigned short m_nAppearanceType;
    unsigned char m_aAppearanceFlags[6];
    float         m_fPersonalSpace;
    unsigned char m_aAppearanceDetail[396];
};

class AppearanceCache : public TwoDimArrayCache
{
public:
    class AppearanceEntry : public TwoDimArrayCache::Entry
    {
    public:
        AppearanceEntry();
        virtual void Load();

        ECBase::ECString m_sModelTree;
        ECBase::ECString m_sCombatModelTree;
        ECBase::ECString m_sOverlayTree;
        ECBase::ECString m_sOverrideTree;
        ECBase::ECString m_sAmbientOverride;
        bool             m_bHasTurnAttacks;
        int              m_nAppearanceRestrictionGroup;
        int              m_nDefaultEffectFlags;
        int              m_nBumpLevel;
        float            m_fTerrainFollowPitch;
        float            m_fTerrainFollowRoll;
        int              m_nTerrainFollowPrecision;
    };

    virtual Entry* CreateEntry();

    AppearanceEntry* GetAppearance(int nAppearanceType)
    {
        return static_cast<AppearanceEntry*>(GetEntry(nAppearanceType));
    }
};

extern AppearanceCache g_AppearanceCache;

class CreatureController
{
public:
    void Refresh();
};

const int ABILITY_INVALID = 200000;
const int ABILITY_SKILL_SENSE_DARKSPAWN = 4050;
const int ABILITY_SKILL_SURVIVAL_4 = 100054;
const int ABILITY_TYPE_SKILL = 3;
const int ABILITY_TYPE_ITEM = 4;
const int PROPERTY_SIMPLE_LEVEL = 15;
const int PROPERTY_DEPLETABLE_HEALTH = 7;
const int PROPERTY_DEPLETABLE_MANA_STAMINA = 8;
class CombatController
{
public:
    static bool HasCombatDetail(CCObject* a_pObject);

    int           m_nCombatState;
    unsigned int  m_nAttackTarget;
    unsigned char m_aCombatData[4];
    ThreatTable   m_ThreatTable;
    unsigned char m_aCombatState[64];
    int           m_nWeaponStyle;
    int           m_nAimLoopDuration;
    int           m_nAttackDuration;
};

enum
{
    MAP_PIN_FLAG_HOSTILE = 0x01,
    MAP_PIN_FLAG_PARTY = 0x02,
    MAP_PIN_FLAG_ALLY = 0x04,
    MAP_PIN_FLAG_PLAYER = 0x08
};

enum
{
    COMBAT_STATE_NONE = 0,
    COMBAT_STATE_COMBAT = 1
};

enum
{
    COMBAT_RESULT_INVALID = 0,
    COMBAT_RESULT_HIT = 1,
    COMBAT_RESULT_CRITICALHIT = 2,
    COMBAT_RESULT_MISS = 3,
    COMBAT_RESULT_DEATHBLOW = 4,
    COMBAT_RESULT_BLOCKED = 5,
    COMBAT_RESULT_NO_IMPACT = 8,
    COMBAT_RESULT_BACKSTAB = 9
};

enum
{
    WEAPONSTYLE_NONE = 0,
    WEAPONSTYLE_SINGLE = 1,
    WEAPONSTYLE_DUAL = 2,
    WEAPONSTYLE_TWOHANDED = 3
};

enum
{
    ATTACK_HAND_MAIN = 1,
    ATTACK_HAND_OFF = 2,
    ATTACK_HAND_BOTH = 3
};


class PlaySoundSetEntryMessage : public Messages::Message
{
public:
    int m_nEntry;
};

class AcquireItemMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;
};

class DropItemMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;
};

class UnequipItemMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;
};

class SetSoundSetMessage : public Messages::GameMessage
{
public:
    ECBase::ECString m_sSoundSet;
};

class SwitchWeaponSetMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    SwitchWeaponSetMessage() : m_nWeaponSet(0) {}
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;

    int m_nWeaponSet;
};

class SwitchWeaponSetNowMessage : public Messages::GameMessage
{
public:
};

class ShowAbilityHeaderMessage : public Messages::GameMessage
{
public:
    short         m_nHeader;
    unsigned char m_nAbilityType;
};

class HideAbilityHeaderMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;
    short         m_nHeader;
    unsigned char m_nAbilityType;
};

class DisplayFloatyMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual void ReadDataFromStream(Messages::DataStream& a_Stream);
    virtual const ECBase::ECString& GetName() const;

    unsigned int     m_nTargetId;
    ECBase::ECString m_sText;
    unsigned int     m_nFloatyType;
    unsigned int     m_nColour;
    float            m_fDuration;
};

enum
{
    FLOATY_MESSAGE_TYPE_DAMAGE = 1,
    FLOATY_MESSAGE_TYPE_CRITICAL_DAMAGE = 2
};

typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortArrayAttribute;

struct SoundEventParameters
{
    int          m_nType;
    unsigned int m_nKey;
    int          m_nValue;
    int          m_nExtraValue;
};

enum
{
    SOUND_PARAMETER_TYPE_BODY_FALL = 1,
    SOUND_PARAMETER_TYPE_MATERIAL = 3,
    SOUND_PARAMETER_TYPE_IMPACT = 4
};

enum
{
    SOUND_IMPACT_PLACEABLE = 93,
    SOUND_IMPACT_CREATURE = 154,
    SOUND_EVENT_LOAD = 0x5FF7E447,
    SOUND_EVENT_FIRE = 0x85E1DF32,
    SOUND_EVENT_SWISH = 0xA3347E2B,
    SOUND_EVENT_SHEATH = 0xF8EB75AB,
    SOUND_EVENT_UNSHEATH = 0x8DFC4C37
};

class PartLookAtController
{
public:
    PartLookAtController(CCCreature* a_pCreature);
    virtual ~PartLookAtController();
    void Enable();
    void Disable();
    void EnableImmediately();
    void Clear();
    void SetLookAtDirection(float a_fYaw, float a_fPitch);
    void SetLookAtTarget(unsigned int a_oidTarget, int a_nPriority);
    void ApplyGameLogicTargetting(float a_fDeltaTime);

    unsigned char m_aControllerData[216];
    int           m_nState;
    unsigned char m_aControllerTail[144];
};

enum
{
    LOOKAT_STATE_ENABLED = 0,
    LOOKAT_STATE_DISABLED = 1,
    LOOKAT_STATE_ENABLING = 2
};

class CCreatureAttribute : public SmartData::SmartObject
{
public:
    CCreatureAttribute();
    virtual ~CCreatureAttribute();

    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrBase;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCurrent;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrTotal;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrModifier;
};

class EffectGUIInfo : public SmartData::SmartObject
{
public:
    EffectGUIInfo();
    virtual ~EffectGUIInfo();

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrAbilityID;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRemainingPercent;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRemainingTime;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIsConsideredHostile;
};

class ClassRank : public SmartData::SmartObject
{
public:
    ClassRank();

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrClassID;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRank;
};

class CCCreature : public CCObject, public ItemPossessor
{
public:
    int GetAttackRecoveryAnimation();
    int GetRecoveryAnimation();
    bool IsPerceivingHostiles() const;
    void GrantItemAbility(int a_nAbility, CCItem* a_pItem);
    void RevokeItemAbility(int a_nAbility, const ECBase::ECString& a_sSourceTag, bool a_bKeep);
    CCItem* FindAbilityItem(int a_nAbility, const ECBase::ECString& a_sSourceTag, bool a_bEquippedOnly);
    void UpdateQuickbars();
    void RefreshAbilities();
    CreatureController* GetController() const;
    void UpdateTactics();
    void RefreshQuickbar();
    void ShowWeapons();
    void HideWeapons();
    void UpdatePartyStatus();
    bool IsSummoned() const;
    void OnRemovedFromParty();
    void OnAddedToParty();
    void ClearTactics();
    void ResetInventory();
    int GetWeaponStyle() const;
    int CombineAttackResults(int a_nMainResult, int a_nOffResult);
    bool GetAttackResult(int* a_pResult, int* a_pHands);
    bool IsInDialog();
    void StopMotion();
    bool HasDroppableItems();
    void UpdateLookAtForAnimation();
    void GetEquippedWeaponIds(unsigned int& a_oidMainHand, unsigned int& a_oidOffHand);
    void CreateTactics();
    void SetInventory(Inventory* a_pInventory);
    void CreateController();
    void ReleaseController();
    void CreateFloaty();
    void ReleaseFloaty();
    bool IsDisabled() const;
    void SetMoveDirection(float a_fX, float a_fY);
    void UpdateInputState();
    bool IsPlayerCreature() const;
    bool IsStealthed() const;
    static unsigned int DeclareGFFStruct(MutableGFF& a_GFF);
    CCCreature(unsigned int a_nId, CCArea* a_pArea, bool a_bClientOnly);
    virtual void ApplyAppearance();
    virtual void LoadAppearance();
    virtual CCItem* FindItemWithTag(const ECBase::ECString& a_sTag);
    virtual unsigned int GetPossessorId() const;
    virtual Inventory* GetInventory();
    virtual void OnItemAdded(CCItem* a_pItem);
    virtual void OnItemRemoved(CCItem* a_pItem);
    bool LoadFromGFF(CResGFF* a_pGFF, CResStruct* a_pStruct, MutableGFFStructInstance* a_pInstance, bool a_bLoadInventory);
    void MoveToLocation(const Math::Vector3f& a_vTarget, bool a_bRun, float a_fRange, bool a_bClearQueue, int a_nDelay);
    BOOL IsHostileTo(unsigned int a_nTarget) const;
    BOOL IsStealthedHostile(unsigned int a_nTarget) const;
    bool HandleAttachPointEvent(AnimationEvent* pEvent);
    bool HandleWeaponBlockedEvent(AnimationEvent* pEvent);
    bool HandleDecapitateEvent(AnimationEvent* pEvent);
    void HandleAttackImpact(AnimationEvent* pEvent, AttackImpactData* a_pImpact);
    void HandleAttackImpactEvent(AnimationEvent* pEvent);
    void HandleAttackImpactReaction(AnimationEvent* pEvent, AttackImpactData* a_pImpact);
    void HandleAttackImpactReactionEvent(AnimationEvent* pEvent);
    void UpdateAlwaysUpdate();
    bool ShouldUpdate(float& a_fDeltaTime);
    void SetGroundRingVfx(int a_nVfxType, bool a_bForce);
    void UpdateGroundRing(bool a_bForce);
    void SetTargeted(bool a_bTargeted);
    static int GetRandomIdleTwitch();
    void SetCommandDataFromEffect(CGameEffect* a_pEffect);
    void SlideToPosition(const Math::Vector3f& a_vPosition);
    bool IsSliding() const;
    void ApplyToWeapons(void (*a_pFunction)(CCItem* a_pItem));
    void SetEffectsActive(bool a_bActive);
    bool GetOverrideTree(ECBase::ECString& a_sTree) const;
    bool HasTurnAttacks() const;
    int PlayAttackAnimation(int a_nAnimation);
    bool IsInMeleeRange(CCObject* a_pTarget);
    void LoadEquipmentLayout();
    float GetWeaponAttackRating(BOOL a_bRightHandWeapon);
    int GetWeaponBaseDamage(BOOL a_bRightHandWeapon);
    float GetWeaponStrengthModifier(BOOL a_bRightHandWeapon);
    ECBase::ECDynArray<unsigned int> GetPerceivedCreatures(int a_nFilter) const;
    bool CanReachObject(unsigned int a_nTarget, int a_nFlags, bool a_bCheckRoom, CCArea* a_pArea, CCRoom* a_pRoom, const Math::Vector3f& a_vPosition, bool& a_bReachable);
    virtual Messages::MessageType* GetType() const;
    virtual CCCreature* Clone() const;
    virtual void RegisterType();
    virtual void RegisterMessageHandlers();

    virtual void SetTag(const ECBase::ECString& a_sTag);
    virtual CCCreature* GetCreature() { return this; }
    virtual int GetAbilityOverride(int a_nAbility, int a_nSource) const { return 0; }
    virtual void ReleaseAppearance();
    virtual BOOL IsControlLocked() const;
    virtual BOOL LoadFromTemplate(const CResRef& a_resTemplate, bool a_bLoadInventory, const ECBase::ECString* a_pTag);
    virtual void InitializeCreature(int a_nReason);
    virtual void SetSelectable(bool bSelectable);
    virtual void SetWeaponState(int nWeaponState);
    virtual int GetLevelOfDetail() const;
    virtual void SetGroupId(int nGroupId);
    void SetIsHero(bool a_bIsHero);
    void SetTurning(bool a_bTurning);
    AttackImpactData* GetMainHandAttackImpact();
    AttackImpactData* GetOffHandAttackImpact();
    CommandEventData* GetCommandData();
    virtual void OnOrientationChanged();
    virtual void HandleEvent(int nEvent, void* pSource, void* pData, int nParam1, int nParam2);
    void OnGroupIdChanged(int a_nOldGroupId, int a_nNewGroupId);
    virtual void OnEffectsChanged();
    virtual void EnableMovement(bool bEnable);
    virtual void ClearPositionUpdate();
    virtual void DestroyVisualEffects();
    virtual void ClearAnimatePosition();
    virtual float GetPersonalSpace() const;
    virtual bool IsSelectable() const;
    virtual bool IsTargetableFlagSet() const;
    virtual void SetCurrentHealth(int nHealth, bool bNotify);
    virtual BOOL IsImmortal() const;
    virtual void SetPlot(bool bPlot);
    virtual void SetPlotDestination(bool a_bPlotDestination);
    virtual void SetImmortal(BOOL bImmortal);
    virtual int GetCurrentHealth() const;
    virtual int GetMaxHealth() const;
    virtual void ForceCurrentHealth(int nHealth);
    virtual void SetEffectsVisible(bool bVisible);
    void UpdateMovementEnabled(bool a_bEnabled);
    void SetMovementEnabled(bool a_bEnabled);
    void SetAnimatePosition();
    void StopMovement();
    void RefreshMovementEnabled();
    void AdjustMovementEnabled(bool a_bEnable);
    void OnAnimatedMoveEnd();
    void SetGroundRing(int a_nEffect, bool a_bForce);
    void RefreshLookAt();
    PartLookAtController* GetLookAtController();
    void SetLookAtTarget(unsigned int a_oidTarget, int a_nPriority);
    void SetLookAtDirection(float a_fYaw, float a_fPitch);
    void UpdateLookAt(float a_fDeltaTime);
    BOOL AddStartConversationCommand(unsigned int a_oidTarget, BOOL a_bAddToFront, BOOL a_bStatic, const ECBase::ECString& a_sDialogFile);
    void UpdateMovementController(bool a_bAnimated);
    MovementController* GetMovementController()
    {
        return &m_MovementController;
    }
    Path* GetPath() const;
    CCParty* GetParty() const;
    unsigned char GetGender() const;
    void CreateSelectionFloaty();
    void ReleaseSelectionFloaty();
    CCCreatureStats* GetPlayerStats();
    bool IsHumanoid() const;
    void PushPreConversationAppearance();
    void AddInteractCommand(unsigned int a_oidTarget, bool a_bInitiator, bool a_bSkipReposition);
    void InteractWithObject(unsigned int a_oidTarget, bool a_bInitiator, int a_nInteractionId, int a_nPose, int a_nLoops, bool a_bPlayExit, bool a_bSkipReposition);
    BOOL GetRangeWeaponEquipped() const;
    void ClearMotion();
    static bool IsHumanoidAppearance(int a_nAppearanceType);
    void ClearPerceptionList();
    virtual void SetHighlightable(bool bHighlightable);
    virtual void SetHovered(bool bHovered);
    virtual bool IsCloseToCamera() const;
    void InitHeartbeat(float a_fInterval);
    void EndHeartbeat();
    virtual void SetInteractive(bool bInteractive);
    virtual void EndEffectUpdate();
    virtual bool SetLevelOfDetail(int nLevelOfDetail);
    void UpdateFloatyPosition();
    void SetEquipmentEffectsActive(bool a_bActive);
    void UpdateWalkmeshPosition();
    void UpdateCollision(float a_fRadius, float a_fHeight);
    bool HandleMessage(const PlaySoundSetEntryMessage& a_Message);
    bool HandleMessage(const SetSoundSetMessage& a_Message);
    bool HandleMessage(const SwitchWeaponSetMessage& a_Message);
    bool HandleMessage(const SwitchWeaponSetNowMessage& a_Message);
    bool HandleMessage(const ShowAbilityHeaderMessage& a_Message);
    bool HandleMessage(const HideAbilityHeaderMessage& a_Message);
    bool HandleMessage(const DisplayFloatyMessage& a_Message);
    void PlaySoundSetEntry(int a_nEntry, float a_fVolume, bool a_bForce);
    void LoadSoundSet(const ECBase::ECString& a_sSoundSet, bool a_bForce);
    void SwitchWeaponSet(int a_nWeaponSet);
    int GetDecayBehaviour() const;

    static int s_nGlobalMaxTimeBeforeDecay;
    bool CanBleed() const;
    void SetLookAtEnabled(bool a_bEnabled);
    float GetControllerHeight() const;
    void SetControllable(bool a_bControllable);
    bool IsInCombat() const;
    void SetCombatState(int a_nCombatState);
    int GetMapPinFlags() const;
    void OnEnterCombat();
    void OnExitCombat();
    BOOL LoadTemplate(const CResRef& a_resTemplate, int a_nReason, const ECBase::ECString* a_pTag);
    bool IsPartyMember() const;
    bool IsRightHandEvent(AnimationEvent* a_pEvent) const;
    bool IsPlayHitEvent(AnimationEvent* a_pEvent) const;
    int GetWeaponSoundMaterial(AnimationEvent* a_pEvent, const bool* a_pbRightHand) const;
    int GetGroundSoundMaterial() const;
    CCObject* GetAttackTarget(AttackImpactData* a_pImpact);
    bool GetAttackImpactSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters);
    void EnableWeaponTrail(bool a_bEnable);
    int GetGroundSoundVariant() const;
    bool GetBodyFallSoundParameters(SoundEventParameters& a_Parameters) const;
    bool GetCastImpactSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters);
    bool GetLoadSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters) const;
    bool GetFireSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters) const;
    bool GetSwishSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters) const;
    bool GetEquipSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters, bool a_bRightHand) const;
    bool GetUnequipSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters, bool a_bRightHand) const;
    bool UpdatePortrait();
    bool ReleasePortrait();
    int GetRacialType() const;
    void SetRacialType(int a_nRacialType);

    unsigned char m_aCreatureHeader[16];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrDisplayTag;
    unsigned char m_aCreatureInfo[52];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRank;
    unsigned char m_aRankState[40];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIsHostile;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIsInParty;
    unsigned char m_aPartyState[32];
    SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrAttributes;
    unsigned char m_aCreatureState[176];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCanChangeEquipment;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIsSummonedCreature;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrSummonedCreatureID;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrInCombat;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrEquipmentLayout;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCanSwitchWeaponSets;
    unsigned char m_aActionState[184];
    ShortArrayAttribute m_attrMinimizedSkillHeaders;
    ShortArrayAttribute m_attrMinimizedTalentHeaders;
    NodeAttachSystem m_NodeAttachSystem;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrAbilityUpkeepCost;
    CDriveController* m_pDriveController;
    PartLookAtController* m_pLookAtController;
    bool          m_bLookAtEnabled;
    unsigned char m_aLookAtState[11];
    int           m_nMovementEnabled;
    unsigned char m_aMovementData[16];
    CCPortrait*   m_pPortrait;
    unsigned int  m_nLinkedPlaceableId;
    unsigned char m_aLinkData[28];
    CAppearance*  m_pAppearance;
    bool          m_bApplyAppearance;
    CAppearance*  m_pPreConversationAppearance;
    void*         m_pPendingAppearance;
    unsigned char m_aAppearanceData[4];
    SmartData::Attribute<CCCreatureStats*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrStats;
    bool          m_bIsHero;
    unsigned char m_aCombatState[19];
    int           m_nPackage;
    int           m_nPackageAI;
    int           m_nStealthMode;
    unsigned char m_aStealthState[5];
    bool          m_bSelectable;
    unsigned char m_aCommandState[310];
    int           m_nArmorSoundType;
    int           m_nSoundMonsterSize;
    int           m_nRightHandSoundMaterial;
    int           m_nLeftHandSoundMaterial;
    unsigned char m_aWeaponSoundState[72];
    ECBase::ECString m_sSoundSet;
    unsigned char m_aSoundSetState[100];
    int           m_nGroundRingVfx;
    int           m_nGroundRingVfxType;
    bool          m_bTargeted;
    unsigned char m_aSoundSetTail[31];
    MovementController m_MovementController;
    unsigned char m_aMovingState[16];
    bool          m_bTurnStateSet;
    bool          m_bTurning;
    unsigned char m_aTurnState[18];
    ScriptEventArray m_ScriptEvents;
    unsigned char m_aScriptEventState[12];
    unsigned char m_nGroundMaterial;
    bool          m_bWeaponTrailEnabled;
    unsigned char m_aGroundState[2];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrUserSelected;
    bool          m_bPerceivedByParty;
    unsigned char m_aSelectionState[3];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCanLevelUp;
    unsigned char m_aLevelUpState[20];
    ECBase::ECDynArray<unsigned int> m_aTriggers;
    unsigned char m_aTriggerState[24];
    int           m_nTreasureCategory;
    int           m_nCombatant;
    BOOL          m_bNoPermDeath;
    unsigned int  m_nPartyOwnerId;
    SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrEquipment;
    SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrInventory;
    SmartData::Attribute<PartyTactics*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrTactics;
    unsigned char m_aMapState[8];
    std::set<unsigned int> m_setPerceptionList;
    unsigned char m_aPerceptionState[4];
    ECBase::ECDynArray<unsigned int> m_aPerceptionList;
    unsigned char m_aPerceptionData[5];
    bool          m_bEffectsChanged;
    unsigned char m_aMapData[34];
    CombatController* m_pCombatController;
    Floaty*       m_pSelectionFloaty;
    unsigned char m_aFloatyState[4];
    Floaty*       m_pFloaty;
    unsigned char m_aCreatureData[4];
    int           m_nInteractionId;
    int           m_nInteractionPose;
    int           m_nInteractionLoops;
    bool          m_bInteractionPlayExit;
    unsigned char m_aCreatureDataTail[23];
    float         m_fHeartbeatInterval;
    float         m_fHeartbeatTimer;
    unsigned char m_aHeartbeatState[16];
    int           m_nAvailableEquipmentSlots;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrShowAsAllyOnMap;
    unsigned char m_aCreatureTail[12];
    Math::Vector3f m_vRoamLocation;
    float         m_fRoamRadius;
    unsigned char m_aRoamState[24];
    bool          m_bSelectionPending;
    unsigned char m_aSelectionTimerState[3];
    float         m_fSelectionTimer;
    unsigned char m_aCreatureEnd[28];
};

class CItem
{
public:
    virtual ~CItem();
    virtual void SetBaseItem(int nBaseItem);

    unsigned char  m_aItemState[32];
    unsigned short m_nBaseItem;
    unsigned char  m_nBaseItemFlags;
    int            m_nTintOverride;
    unsigned char  m_nHeraldry;
    unsigned char  m_aItemResources[59];
};

class CCItem : public CCObject, public CItem
{
public:
    void SetMaterialType(int nMaterialType);
    bool HandleMessage(const AttachRuneToItemMessage& a_Message);
    bool HandleMessage(const DetachRuneFromItemMessage& a_Message);
    void HandleImpact(AttackImpactData* a_pImpact, unsigned int a_nOwnerId);

    unsigned char m_aItemData[8];
    bool          m_bDroppable;
    unsigned char m_bStealable;
    int           m_nBodyTintMask;
    int           m_nBodyTint;
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRuneSlots;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRuneSlotMask;
    void*         m_pBaseItemData;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrBaseItemID;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMaterialType;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMaterialProgression;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrDescription;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrSizeX;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrSizeY;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIcon;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrEquippableSlots;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCost;
    int           m_nCost;
    int           m_nInvSubgroup;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrStoreFlag;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrDefaultAmmo;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrDamaged;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrStackSize;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrStackingGroupID;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrUnique;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrNewlyAcquired;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIrremovable;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIndestructible;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrInfiniteStock;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrAbilityID;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRecipeID;
    unsigned char m_aProperties[28];
    unsigned char m_aPropertyPowers[28];
    unsigned char m_aItemTail[40];
    int           m_nType;
    int           m_nShowMaterial;
    unsigned char m_aItemEnd[24];
};

class CCWayPoint : public CCObject
{
public:
    bool          m_bHasMapNote;
    unsigned char m_aHasMapNotePad[3];
    BOOL          m_bMapNoteEnabled;
    int           m_nMapNoteType;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMapNote;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrIcon;
    unsigned char m_aWaypointTail[8];
};

class CCPlaceable : public CCObject, public ItemPossessor
{
public:
    unsigned char m_aPlaceableState[172];
    unsigned short m_nAppearanceType;
    unsigned char m_aPlaceableData[130];
    ECBase::ECString m_sKeyTag;
    unsigned char m_aKeyState[40];
    TlkString     m_sPopupText;
    int           m_nPickLockLevel;
    BOOL          m_bKeyRequired;
    BOOL          m_bAutoRemoveKey;
    BOOL          m_bHighlightAlways;
    unsigned char m_aPlaceableData2[16];
    BOOL           m_bLinked;
    unsigned char m_aLinkState[52];
    unsigned char m_nBaseType;
    unsigned char m_aBaseTypeState[31];
    unsigned short m_nState;
    unsigned char m_aStateData[30];
    SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrInventory;
    unsigned char m_aRoomState[4];
    unsigned short m_nAction;
    unsigned char m_aActionState[26];
    int           m_nFrontRoomId;
    int           m_nBackRoomId;
    unsigned char m_aPlaceableTail[12];
    int           m_nTreasureRank;
    int           m_nTreasureCategory;
    unsigned char m_aTreasureState[44];
};

enum
{
    PROJECTILE_STATE_FIRED = 2
};

class CCProjectile : public CCObject
{
public:
    unsigned char m_aProjectileState[8];
    int           m_nState;
    unsigned char m_aFlightState[110];
    bool          m_bNotifyOwner;
    unsigned char m_aImpactState[57];
    CScriptEvent* m_pImpactEvent;
};

#endif // CCREATURE_H

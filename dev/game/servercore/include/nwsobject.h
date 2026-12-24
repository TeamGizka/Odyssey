#ifndef __NWSOBJECT_H__
#define __NWSOBJECT_H__


#define SWSCREATURE_FACING_EPSILON_SQUARED 0.00001f



#define FEEDBACK_TRAP_TRIGGERED 82

#define ANIMATION_KNOCKDOWN_BACK 10005
#define ANIMATION_KNOCKDOWN_FRONT 10007

#include "gameobjectarray.h"

#define NWSCREATURE_RANDOM_WALK_WAIT 3.0f
#define NWSCREATURE_RANDOM_WALK_IDLE_WAIT 15.0f
#define NWSCREATURE_RANDOM_WALK_RANGE 15
#define NWSCREATURE_RANDOM_WALK_OFFSET 7.0f
#define NWSCREATURE_RANDOM_WALK_MINIMUM_FRACTION 0.3f
#define NWSCREATURE_RANDOM_WALK_SHORTEN_FACTOR 0.75f
#define NWSCREATURE_RANDOM_WALK_MINIMUM_DISTANCE 1.0f
#define NWSCREATURE_RANDOM_WALK_MAX_ATTEMPTS 20

#define NWSCREATURE_SNEAK_ATTACK_RANGE 10.0f
#define NWSCREATURE_SNEAK_ATTACK_BACK_ARC 0.707


#define NWSCREATURE_WALK_TARGET_REFRESH_DISTANCE_SQUARED 4.0f

#define OBJECT_UPDATE_DISTANCE_SQUARED 0.01f
#define OBJECT_UPDATE_ORIENTATION_COSINE 0.95f
#define OBJECT_UPDATE_RATE_TOLERANCE 10.0


#define NWSCREATURE_FORCE_FOLLOW_WAIT 0.25f
#define NWSCREATURE_FORCE_FOLLOW_PARTY_WAIT 0.025f
#define NWSCREATURE_FORCE_FOLLOW_POSITION_TOLERANCE 0.1

#define TAKE_ITEM_RUN_DISTANCE_SQUARED 25.0f

#define GIVE_ITEM_RUN_DISTANCE_SQUARED 25.0f

#define NWSCREATURE_DEATH_BROADCAST_DISTANCE_SQUARED 900.0f


#define NWSCREATURE_COMBAT_STATE_PARTY_RANGE 30.0f



#define NWSCREATURE_COMBAT_STEP_RANGE_MARGIN 0.25f
#define NWSCREATURE_COMBAT_STEP_SIDE_HALF_CHORD 0.4f
#define NWSCREATURE_COMBAT_STEP_MAX_DISTANCE 0.8f


#define SPELL_DATA_BROADCAST_RANGE_SQUARED 900.0f


#define SPELL_RANGED_MISS_LONG_DISTANCE_SQUARED 100.0f
#define SPELL_RANGED_MISS_SCATTER_DISTANCE_SQUARED 25.0f


#define SPELL_RANGED_MISS_DISTANCE_STEPS 2000
#define SPELL_RANGED_MISS_ANGLE_STEPS 2094


#define ATTACK_SUMMARY_RANGE_SQUARED 900.0f


#define BREAKDOWN_BROADCAST_RANGE_SQUARED 900.0f


#define RANGED_COUP_DE_GRACE_RANGE_SQUARED 100.0f



#define DIALOG_WAIT_FLAG_CAMERA 0x01
#define DIALOG_WAIT_FLAG_SOUND 0x02
#define DIALOG_WAIT_FLAG_ANIMATION 0x04
#define DIALOG_WAIT_FLAG_FADE 0x08


#define NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN 0.1f
#define NWSCREATURE_FOLLOW_PATH_SPEED_FACTOR 0.7f


#define NWSCREATURE_FOLLOW_PATH_TIMEOUT 30.0f
#define NWSCREATURE_FOLLOW_DESTINATION_RANGE 0.5f
#define NWSCREATURE_FOLLOW_SAFE_SEARCH_RADIUS 3.0f


#define NWSCREATURE_FOLLOW_PATH_WAIT_DISTANCE_SQUARED 49.0f


#define NWSCREATURE_FOLLOW_RADIUS_TOLERANCE 0.01f


#define NWSCREATURE_POINT_RADIUS_TOLERANCE 0.01f


#define NWSCREATURE_WALK_HEIGHT_MARGIN 0.1f


#define NWSCREATURE_BUMP_MIN_REPUTATION 10
class CExoLinkedListInternal;
class CResRef;
class CSWCCMessageData;
class CSWSDialog;
class CSWSpell;
class CSWPartyFollowDataArray;
class CSWPartyMemberData;
class Vector;
#include "exobase.h"
#include "math3d.h"
#include "nwscreaturestats.h"
#include "nwscreature.h"

#define ACTION_MANAGER_SPELL 1
#define ACTION_MANAGER_COMBAT 4
#define EXCITED_ACTION_COMBAT 1
#define EXCITED_ACTION_ATTACK 2
#define SWSOBJECT_COMBAT_MODE_NONE 0
#define CAN_UNEQUIP 1
#define CAN_UNEQUIP_MOVE_LEFT_HAND 2
#define CAN_UNEQUIP_MOVE_LEFT_HAND2 3
#define DETECT_MODE_ACTIVE 1
#define DETECT_MODE_AUTOMATIC 2
#define STEALTH_MODE_ACTIVE 1
#define INVITATION_REPLY_ACCEPT 0
#define INVITATION_REPLY_REJECT 1
#define INVITATION_REPLY_IGNORE 2

#define AI_STATE_ACTION_NONE 0
#define AI_STATE_ACTION_MOVE 1
#define AI_STATE_ACTION_ATTACK 2
#define AI_STATE_ACTION_PICK_UP_ITEM 10
#define AI_STATE_ACTION_DROP_ITEM 11
#define AI_STATE_ACTION_EQUIP_ITEM 12
#define AI_STATE_ACTION_UNEQUIP_ITEM 13
#define AI_STATE_ACTION_CAST_SPELL 14
#define AI_STATE_ACTION_OPEN_DOOR 15
#define AI_STATE_ACTION_CLOSE_DOOR 16
#define AI_STATE_ACTION_DISARM_MINE 17
#define AI_STATE_ACTION_RECOVER_MINE 18
#define AI_STATE_ACTION_FLAG_MINE 19
#define AI_STATE_ACTION_EXAMINE_MINE 20
#define AI_STATE_ACTION_SET_MINE 21
#define AI_STATE_ACTION_GIVE_ITEM 22
#define AI_STATE_ACTION_TAKE_ITEM 23
#define AI_STATE_ACTION_UNLOCK_OBJECT 24
#define AI_STATE_ACTION_LOCK_OBJECT 25
#define AI_STATE_ACTION_USE_OBJECT 26
#define AI_STATE_ACTION_ANIMAL_EMPATHY 27
#define AI_STATE_ACTION_REST 28
#define AI_STATE_ACTION_PICK_POCKET 29
#define AI_STATE_ACTION_HEAL 30
#define AI_STATE_ACTION_DOOR_SABER 32
#define AI_STATE_ACTION_STANCE 33

#define REPUTATION_HOSTILE_LIMIT 10
#define REPUTATION_FRIENDLY_LIMIT 90



#define OBJECT_DIALOG_UNSEEN_HEARING_DISTANCE_SQUARED 100.0f

class CResGFF;
class CResStruct;
class CSWItemProperty;
class CSWGuiInterfaceAction;
class CSWSCreature;
class CSWSDoor;
class CSWSModule;
class CSWSArea;
class CSWSAreaOfEffectObject;
class CSWSDoor;
class CSWSTrigger;
class CSWSPlaceable;
class CSWSWaypoint;
class CSWSEncounter;
class CSWSStore;
class CSWSSoundObject;
class CSWCModule;
class CSWCObject;
class CSWCArea;
class CSWCTrigger;
class CSWCProjectile;
class CSWCPlaceable;
class CSWCAreaOfEffectObject;
class CSWCSoundObject;
class CSWSCombatRound;
class CSWSCombatAttackData;
class CPathfindInformation;

class CSWSJournal;
extern int RenderCombat;
class CSWSCreatureStats;
class CSWSFaction;
class CSWSItem;
class CSWSTrigger;
class CSWSPlaceable;
class CSWSWaypoint;
class CSWSEncounter;
class CSWSStore;
class CSWSSoundObject;
class CSWCCreature;
class CSWCDoor;
class CSWCItem;
class CSWInventory;
class CItemRepository;
class CSWSForcedAction;

class CScriptLocation
{
public:
    CScriptLocation();
    ~CScriptLocation();
    void CopyScriptLocation(CScriptLocation* pLocation);
    BOOL LoadLocation(CResGFF* pRes, CResStruct* pStruct);
    BOOL SaveLocation(CResGFF* pRes, CResStruct* pStruct);
    BOOL Equals(CScriptLocation* pLocation)  // PC 0x005AD880 GOG 0x005AD8F0 Xbox 0x00174BE0
    {
        return equal(m_vPosition, pLocation->m_vPosition) != 0 &&
               equal(m_vOrientation, pLocation->m_vOrientation) != 0;
    }

    Vector m_vPosition;
    Vector m_vOrientation;
};

#include "nwsvartable.h"
#include "nwsdialog.h"

class CGameEffect;
class CSWSExpression;

class CLoopingVisualEffect
{
public:
    static BOOL GetIsBeam(unsigned short nVisualEffectId);
    BOOL GetIsBeam();

    unsigned short m_nVisualEffectId;
    OBJECT_ID m_oidCreator;
    unsigned char m_nBeamFlag;
};

class CScriptTalent
{
public:

    enum TalentType
    {
        TALENT_TYPE_SPELL = 0,
        TALENT_TYPE_FEAT = 1,
        TALENT_TYPE_SKILL = 2
    };

    CScriptTalent();
    ~CScriptTalent();
    void CopyScriptTalent(CScriptTalent* pTalent);
    BOOL SaveTalent(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadTalent(CResGFF* pRes, CResStruct* pStruct);
    BOOL Equals(CScriptTalent* pTalent);

    int m_nType;
    int m_nID;
    unsigned char m_nMultiClass;
    OBJECT_ID m_oidItem;
    int m_nItemPropertyIndex;
    unsigned char m_nCasterLevel;
    unsigned char m_nMetaType;
};

class CSWSObjectActionNode
{
public:
    CSWSObjectActionNode();
    ~CSWSObjectActionNode();



    enum { MAX_ACTION_PARAMETERS = 13 };




    enum
    {
        PHYSICAL_ATTACK_TARGET_PARAMETER = 0,
        SPELL_TARGET_PARAMETER = 5,
        ITEM_SPELL_TARGET_PARAMETER = 3,

        SPELL_ID_PARAMETER = 0,
        ITEM_SPELL_ITEM_PARAMETER = 0,


        EQUIP_ITEM_PARAMETER = 0,
        EQUIP_SLOT_PARAMETER = 1,
        EQUIP_FLAGS_PARAMETER = 2,

        UNEQUIP_ITEM_PARAMETER = 0,
        UNEQUIP_FLAGS_PARAMETER = 1
    };

    int m_nActionId;
    int m_anParamType[MAX_ACTION_PARAMETERS];
    void* m_pParameter[MAX_ACTION_PARAMETERS];
    unsigned short m_nGroupActionId;
    unsigned short m_nNumParams;
    BOOL m_bInterruptable;
};



#define SWSOBJECT_COMBAT_ATTACK_MELEE 11
#define SWSOBJECT_COMBAT_ATTACK_RANGED 30
#define SWSOBJECT_SCRIPT_ATTACK_NONE 0
#define SWSOBJECT_SCRIPT_ATTACK_MELEE 9
#define SWSOBJECT_SCRIPT_ATTACK_RANGED 10





#define SWSOBJECT_COMBAT_MODE_PARRY 1
#define SWSOBJECT_COMBAT_MODE_POWER_ATTACK 2
#define SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK 3

#define SWSOBJECT_COMBAT_MODE_COUNTERSPELL 4
#define SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS 5
#define SWSOBJECT_COMBAT_MODE_RAPID_SHOT 6
#define SWSOBJECT_SCRIPT_COMBAT_MODE_INVALID 0
#define SWSOBJECT_SCRIPT_COMBAT_MODE_PARRY 1
#define SWSOBJECT_SCRIPT_COMBAT_MODE_POWER_ATTACK 2
#define SWSOBJECT_SCRIPT_COMBAT_MODE_IMPROVED_POWER_ATTACK 3
#define SWSOBJECT_SCRIPT_COMBAT_MODE_FLURRY_OF_BLOWS 4
#define SWSOBJECT_SCRIPT_COMBAT_MODE_RAPID_SHOT 5





#define SWSOBJECT_CAST_SPELL_FAKE_FLAG 0x80000000
#define SWSOBJECT_CAST_SPELL_INSTANT_FLAG 0x40000000


#define NWSCREATURE_NEAREST_VIEW_ORIGIN_OFFSET 4.0f
#define NWSCREATURE_NEAREST_FRONT_DOT 0.866

class CSWSObject : public CGameObject
{
public:
    static const int ACTION_COMPLETE;
    static const int ACTION_FAILED;
    static const int ACTION_IN_PROGRESS;
    static const int ACTION_IN_DELAY;
    static const unsigned long AI_TIME_SLICE;




    enum
    {
        ACTION_PICK_UP_ITEM = 7,

        ACTION_DROP_ITEM = 9,

        ACTION_TAKE_ITEM = 35,


        ACTION_GIVE_ITEM = 34,



        GIVE_ITEM_QUANTITY_ALL = -1,
        ACTION_CHANGE_FACING_POINT = 49,


        ACTION_CLOSE_DOOR = 21,
        ACTION_WAIT = 30,

        ACTION_APPEAR = 52,
        ACTION_DISAPPEAR = 53,


        ACTION_FOLLOW_LEADER = 61,


        ACTION_SURRENDER_TO_ENEMIES = 65,
        ACTION_CHECK_MOVE_TO_FOLLOW_RADIUS = 64,


        ACTION_BARK_STRING = 62,


        ACTION_SPEAK_STRING = 14,


        ACTION_START_CONVERSATION = 24,
        ACTION_PARAM_INTEGER = 1,


        ACTION_PARAM_FLOAT = 2,
        ACTION_PARAM_OBJECT = 3,
        ACTION_PARAM_STRING = 4,
        ACTION_PARAM_SCRIPT_SITUATION = 5,
        ACTION_GROUP_NEW = 0xFFFF,


        ACTION_GROUP_LAST = 0xFFFE
    };





    enum
    {
        ACTION_MOVE_TO_POINT = 1,
        ACTION_PLAY_ANIMATION = 6,
        ACTION_WAIT_FOR_END_OF_ROUND = 16,
        ACTION_ORIENT_CAMERA = 22,
        ACTION_PLAY_SOUND = 23,
        ACTION_PAUSE_DIALOG = 31,
        ACTION_RESUME_DIALOG = 32,
        ACTION_SPEAK_STR_REF = 33,
        ACTION_ENCOUNTER_CREATURE_DESTROY_SELF = 36,
        ACTION_DO_COMMAND = 37,
        ACTION_SET_COMMANDABLE = 47,
        ACTION_PROCESS_TIME_LIMIT = 1000,
        ACTION_QUEUE_WARNING_LIMIT = 75,
        ACTION_QUEUE_CLEAR_LIMIT = 500,
        ACTION_QUEUE_DELETE_LIMIT = 1000,
        EFFECT_WARNING_LIMIT = 500,
        EFFECT_REMOVE_LIMIT = 1000,


        ACTION_JUMP_TO_POINT = 5,
        ACTION_JUMP_TO_OBJECT = 48,

        ACTION_CHECK_INTER_AREA_PATHFINDING = 4,
        ACTION_AREA_WAIT = 60,


        ACTION_CHECK_MOVE_TO_OBJECT = 2,

        ACTION_CHECK_MOVE_TO_POINT = 10,



        ACTION_CHECK_MOVE_AWAY_FROM_OBJECT = 3,

        ACTION_CHECK_MOVE_TO_OBJECT_RADIUS = 17,

        ACTION_CHECK_MOVE_TO_POINT_RADIUS = 18,


        ACTION_CHANGE_FACING_OBJECT = 19,
        ACTION_UNEQUIP_ITEM = 11,

        ACTION_EQUIP_ITEM = 8,


        ACTION_TYPE_INVALID = 0xFFFF,
        ACTION_PHYSICAL_ATTACKS = 12,
        ACTION_CAST_SPELL = 15,
        ACTION_OPEN_DOOR = 20,
        ACTION_DIALOG_OBJECT = 24,
        ACTION_DISARM_MINE = 25,
        ACTION_RECOVER_MINE = 26,
        ACTION_FLAG_MINE = 27,
        ACTION_EXAMINE_MINE = 28,
        ACTION_SET_MINE = 29,
        ACTION_UNLOCK_OBJECT = 38,
        ACTION_LOCK_OBJECT = 39,
        ACTION_USE_OBJECT = 40,
        ACTION_ANIMAL_EMPATHY = 41,
        ACTION_REST = 42,
        ACTION_TAUNT = 43,


        ACTION_CHECK_MOVE_AWAY_FROM_LOCATION = 44,

        ACTION_RANDOM_WALK = 45,
        ACTION_ITEM_CAST_SPELL = 46,
        ACTION_COUNTER_SPELL = 50,


        ACTION_DRIVE = 51,
        ACTION_PICK_POCKET = 54,
        ACTION_FORCE_FOLLOW_OBJECT = 55,


        ACTION_CHECK_FORCE_FOLLOW_OBJECT = 58,
        ACTION_HEAL = 56,
        ACTION_COMBAT = 63,
        ACTION_DOOR_SABER = 67,
        ACTION_STANCE_TOTAL_DEFENSE = 68,
        ACTION_STANCE_MEDITATIVE = 69,
        ACTION_FOLLOW_OWNER = 70,
        ACTION_SWITCH_WEAPONS = 71
    };



    enum
    {
        AQ_ACTION_SPECIAL_WAIT = 24,
        AQ_ACTION_UNEQUIP_ITEM = 27,
        AQ_ACTION_COMBAT = 39
    };


    static const int ANIMATION_COMBAT_READY = 10001;

    static const int ANIMATION_IDLE = 10000;



    #define DIALOG_FOLLOWER_RELOCATE_DISTANCE_SQUARED 900.0f




    enum
    {
        DIRTY_POSITION_MASK = 2
    };




    enum { DIRTY_ANIMATION_INDEX = 0, DIRTY_ORIENTATION_INDEX = 2 };

    CSWSObject(unsigned char nObjectType, OBJECT_ID oidObject, BOOL bCharacterObject);
    OBJECT_ID GetNearestObjectByName(const CExoString& sName,
                                     float fDistance = 0.0f);

    virtual ~CSWSObject();
    virtual CSWSObject* AsSWSObject() { return this; }  // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00

    virtual void AIUpdate() = 0;
    virtual BOOL ClearAction(CSWSObjectActionNode* pNode, BOOL bRemove);
    virtual void EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay) = 0;
    virtual void SetAnimation(int nAnimation);
    virtual CResRef GetDialogResref()  // PC 0x004FA0F0 GOG 0x005098E0 Xbox 0x001A85F0
    {
        return CResRef("");
    }
    virtual BOOL GetDialogInterruptable()  // PC 0x0065D0F0 GOG 0x0065CF00 Xbox 0x000A7970
    {
        return TRUE;
    }
    virtual unsigned char GetGender();
    virtual CExoLocString& GetFirstName()  // PC 0x004FA110 GOG 0x00509900 Xbox 0x001A8610
    {
        return m_locLastName;
    }
    // PC 0x004FA110 GOG 0x00509900 Xbox 0x001A8610
    virtual CExoLocString& GetLastName()
    {
        return m_locLastName;
    }
    virtual BOOL GetDead();
    // PC 0x004FA120 GOG 0x00509910 Xbox 0x001A8620
    virtual short GetMaxHitPoints(BOOL bBaseOnly = TRUE) { return (short)m_nMaxHitPoints; }
    virtual short GetCurrentHitPoints(BOOL bBaseOnly = FALSE);
    virtual void DoDamage(int nDamage);
    virtual int DoDamageReduction(CSWSCreature* pAttacker, int nDamage,
                                  unsigned char nDamagePower,
                                  BOOL bSuppressFeedback, BOOL bAttackDamage);
    virtual int DoDamageResistance(CSWSCreature* pAttacker, int nDamage,
                                   unsigned short nDamageFlags,
                                   BOOL bSuppressFeedback, BOOL bAttackDamage,
                                   BOOL bRemainingDamage);
    virtual int DoDamageImmunity(CSWSCreature* pAttacker, int nDamage,
                                 unsigned short nDamageFlags,
                                 BOOL bSuppressFeedback, BOOL bAttackDamage);
    virtual char GetDamageImmunity(unsigned char nType);
    virtual int GetDamageImmunityByFlags(unsigned short nFlags);
    virtual unsigned long GetEffectSpellId();
    virtual void SetEffectSpellId(unsigned long nSpellId)  // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    {
    }
    // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    virtual void SetLockOrientationToObject(OBJECT_ID oidTarget)
    {
    }
    // PC 0x004FA130 GOG 0x00509920 Xbox 0x001A8630
    virtual OBJECT_ID GetLockOrientationToObject()
    {
        return OBJECT_INVALID;
    }
    // PC 0x004FA140 GOG 0x00509930 Xbox 0x001A8640
    virtual CResRef GetPortrait()
    {
        return m_cPortrait;
    }
    // PC 0x004FA170 GOG 0x00509960 Xbox 0x001A8670
    virtual void SetPortrait(CResRef const& cResRef)
    {
        m_cPortrait = cResRef;
    }
    virtual unsigned short GetPortraitId()  // PC 0x004FA190 GOG 0x00509980 Xbox 0x0018EEF0
    {
        return m_nPortraitId;
    }
    virtual void SetPortraitId(unsigned short nPortraitId);
    virtual void UpdateEffectPtrs()  // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    {
    }
    virtual void UpdateAttributesOnEffect(CGameEffect* pEffect)  // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    {
    }



    enum CastingClassSelector
    {
        CASTING_CLASS_INNATE_FF = 0xFF,
        CASTING_CLASS_INNATE_FE = 0xFE
    };



    enum { SPELL_PROJECTILE_PATH_DEFAULT = 0 };

    enum DamageLevel
    {
        DAMAGE_LEVEL_UNINJURED = 0,
        DAMAGE_LEVEL_SLIGHTLY_INJURED = 1,
        DAMAGE_LEVEL_INJURED = 2,
        DAMAGE_LEVEL_BADLY_INJURED = 3,
        DAMAGE_LEVEL_NEAR_DEATH = 4,
        DAMAGE_LEVEL_DEAD = 5
    };
    OBJECT_ID GetId() { return m_nId; }




    enum PortraitId
    {
        PORTRAIT_ID_RESREF_FIRST = 0xFFFE,
        PORTRAIT_ID_INVALID = 0xFFFF
    };
    int GetAnimation() { return m_nAnimation; }  // Xbox 0x002C2770

    BOOL GetPlotObject() { return m_bPlotObject; }
    BOOL GetMin1HP() { return m_bMin1HP; }
    BOOL GetNotBlastable() { return m_bNotBlastable; }  // Xbox 0x00306660
    BOOL GetPartyInteract() { return m_bPartyInteract; }



    float GetAnimationSpeed() { return m_fAnimSpeed; }
    float GetMovementRate() { return m_fMovementRate; }
    void SetSpellTargetPosition(const Vector& vPosition);


    void SetLastDamageAmount(int nIndex, int nAmount);
    void SetLastAttackType(unsigned short nAttackType) { m_nAttackType = nAttackType; }
    void SetLastAttackMode(unsigned char nAttackMode) { m_nAttackMode = nAttackMode; }
    unsigned char GetDamageLevel();
    OBJECT_ID SpawnBodyBag();

    enum { BODY_BAG_SPAWN_DELAY = 500 };
    BOOL GetIsPCDying() { return FALSE; }
    void UpdateEffectList(unsigned long nDay, unsigned long nTime);
    void ClearSpellEffectsOnOthers();
    void RunActions(unsigned long nDay, unsigned long nTime,
                   unsigned __int64 nTimer);
    BOOL TerminateAISliceAfterAction(unsigned long nAction);

    CScriptLocation GetScriptLocation();

    void CopyScriptVars(CSWSScriptVarTable* pVarTable);
    CExoString& GetTag() { return m_sTag; }
    void SetTag(const CExoString& sTag)  // PC 0x0055B690 GOG 0x0055B7B0 Xbox 0x001B9C50
    {
        m_sTag = sTag.LowerCase();
    }
    void AddActionNodeParameter(CSWSObjectActionNode* pNode,
                                unsigned long nIndex, unsigned long nType,
                                void* pData);
    BOOL AnimationStationary(unsigned short nAnimation);
    BOOL AnimationWalking(unsigned short nAnimation);
    BOOL AnimationPause(unsigned short nAnimation);
    BOOL AnimationRunning(unsigned short nAnimation);
    void SetDamageImmunity(unsigned short nFlags, char nValue);

    enum { LAST_DAMAGE_TYPE_COUNT = 15 };

    enum { DEAD_HIT_POINTS = -11 };
    int GetLastDamageAmountByFlags(int nFlags);
    void SetLastHostileActor(OBJECT_ID oidActor, BOOL bForce = FALSE);
    CSWSArea* GetArea();
    OBJECT_ID GetAreaId() { return m_oidArea; }
    void SetArea(CSWSArea* pArea);
    void SetDialogDelay(float fDelay);
    void SendDialogModels(unsigned long nPlayerId);
    int IsCameraAnimationPlayingInDialog();
    void CalculateLastSpellProjectileTime(unsigned char nProjectileType = 0);
    Vector CalculateSpellRangedMissTarget(OBJECT_ID oidSource,
                                           OBJECT_ID oidTarget);
    void BroadcastSpellData(CSWSpell* pSpell, CSWCCMessageData* pData);

    enum
    {
        SPELL_PROJECTILE_FIXED_TIME = 2000,
        SPELL_PROJECTILE_EXTRA_DELAY = 2500
    };
    BOOL ReplyDialog(unsigned long nPlayerId, unsigned long nReply, BOOL bEscape,
                     unsigned long nEntry, BOOL bSkip);
    BOOL StopDialog();
    BOOL RunDialogOneLiner(const CExoString& sDialogResRef,
                           OBJECT_ID oidTokenTarget);
    BOOL IsSoundPlayingInDialog();
    void StopSoundPlayingInDialog();
    BOOL IsStuntAnimationPlayingInDialog();
    BOOL IsFadingInDialog();
    void SetDialogOwner(OBJECT_ID oidOwner);
    BOOL RemoveObjectFromDialog(OBJECT_ID oidObject);
    void PlaySoundSet(class CSWSPlayer* pPlayer, unsigned char nVoiceChat);
    void SetDirtyFlag(unsigned long nFlag);
    void SetCurrentHitPoints(int nHitPoints);
    void AttachmentFromClientObject(CSWCObject* pObject);
    void DetachFromClientObject();
    void DeleteDialog();
    void TimeStampCameraAnimation();
    void ClearAllActions(BOOL bClearAll);
    void ApplyEffect(CGameEffect* pEffect, BOOL bLoadingGame = FALSE, BOOL bLoadingModule = FALSE);
    BOOL AddUseObjectAction(OBJECT_ID oidObject);
    BOOL AddUnlockObjectAction(OBJECT_ID oidObject, OBJECT_ID oidKey = OBJECT_INVALID,
                               int nActivePropertyIndex = 0);
    BOOL AddLockObjectAction(OBJECT_ID oidObject);
    BOOL AddGiveItemActions(OBJECT_ID oidItem, OBJECT_ID oidTarget,
                            int nQuantity, BOOL bAddToQueue);
    BOOL AddTakeItemActions(OBJECT_ID oidItem, OBJECT_ID oidTarget,
                            BOOL bAddToQueue = FALSE);

    void SaveEffectList(CResGFF* pRes, CResStruct* pStruct);
    void SaveListenData(CResGFF* pRes, CResStruct* pStruct);
    void LoadListenData(CResGFF* pRes, CResStruct* pStruct);
    void RemoveEffectTarget(OBJECT_ID oidTarget);


    void AddEffectTarget(OBJECT_ID oidTarget);
    BOOL SendDialogReplies();
    BOOL StartDialog(OBJECT_ID oidObject, const CExoString& sDialogResRef,
                     BOOL bPrivateConversation);
    BOOL IsDialogDelay();
    BOOL SendDialogEntry(unsigned long nEntry);
    BOOL UpdateDialog();
    void SaveVarTable(CResGFF* pRes, CResStruct* pStruct);
    void LoadVarTable(CResGFF* pRes, CResStruct* pStruct);
    BOOL SaveObjectState(CResGFF* pRes, CResStruct* pStruct);
    unsigned char LoadObjectState(CResGFF* pRes, CResStruct* pStruct);
    void LoadEffectList(CResGFF* pRes, CResStruct* pStruct);
    void SaveActionQueue(CResGFF* pRes, CResStruct* pStruct);
    void LoadActionQueue(CResGFF* pRes, CResStruct* pStruct);
    void AddLoopingVisualEffect(unsigned short nVisualEffectId,
                                OBJECT_ID oidCreator,
                                unsigned char nBeamFlag);
    BOOL AddOpenDoorAction(OBJECT_ID oidDoor, BOOL bSuccess = FALSE);
    BOOL AddCloseDoorAction(OBJECT_ID oidDoor, BOOL bSuccess = FALSE);
    BOOL AddDoorSaberAction(OBJECT_ID oidDoor);
    BOOL AddSwitchWeaponsAction(BOOL bInstant);
    void TestActionList();
    void AddAction(
        unsigned long nActionType, unsigned short nGroupId,
        unsigned long nParamType1, void* pParameter1, unsigned long nParamType2,
        void* pParameter2, unsigned long nParamType3, void* pParameter3,
        unsigned long nParamType4, void* pParameter4, unsigned long nParamType5,
        void* pParameter5, unsigned long nParamType6, void* pParameter6,
        unsigned long nParamType7, void* pParameter7, unsigned long nParamType8,
        void* pParameter8, unsigned long nParamType9, void* pParameter9,
        unsigned long nParamType10, void* pParameter10, unsigned long nParamType11,
        void* pParameter11, unsigned long nParamType12, void* pParameter12,
        unsigned long nParamType13, void* pParameter13);
    void AddActionToFront(
        unsigned long nActionType, unsigned short nGroupId,
        unsigned long nParamType1, void* pParameter1, unsigned long nParamType2,
        void* pParameter2, unsigned long nParamType3, void* pParameter3,
        unsigned long nParamType4, void* pParameter4, unsigned long nParamType5,
        void* pParameter5, unsigned long nParamType6, void* pParameter6,
        unsigned long nParamType7, void* pParameter7, unsigned long nParamType8,
        void* pParameter8, unsigned long nParamType9, void* pParameter9,
        unsigned long nParamType10, void* pParameter10, unsigned long nParamType11,
        void* pParameter11, unsigned long nParamType12, void* pParameter12,
        unsigned long nParamType13, void* pParameter13);
    void RemoveEffect(CGameEffect* pEffect);
    BOOL RemoveEffectById(unsigned __int64 nEffectId);
    int DoSpellImmunity(CSWSObject* pCaster);

    enum SpellResistanceResult
    {
        SPELL_RESISTANCE_UNRESOLVED = -1,
        SPELL_RESISTANCE_IMMUNE = 2
    };
    void RemoveEffectByCreator(OBJECT_ID oidCreator);
    void RemoveEffectByType(unsigned long nSpellId, int nType, int nInteger);

    BOOL GetAcceptableAction(unsigned long nActionType);
    unsigned short GetAQActionIDByID(unsigned short nActionType, BOOL bSpecialAction);


    unsigned short GetIDByAQActionID(unsigned short nAQActionID);
    unsigned long AIActionSpeakStrRef(CSWSObjectActionNode* pNode);
    unsigned long AIActionPlayAnimation(CSWSObjectActionNode* pNode);
    unsigned long AIActionUnlockObject(CSWSObjectActionNode* pNode);
    unsigned long AIActionDoorSaber(CSWSObjectActionNode* pNode);
    unsigned long AIActionLockObject(CSWSObjectActionNode* pNode);
    int DoSpellLevelAbsorption(CSWSObject* pCaster);
    enum { SPELL_RESISTANCE_RESISTED = 1 };
    unsigned long AIActionSpeak(CSWSObjectActionNode* pNode);
    BOOL AddDoCommandAction(void* pScriptSituation);
    unsigned long AIActionBarkString(CSWSObjectActionNode* pNode);
    unsigned long AIActionPlaySound(CSWSObjectActionNode* pNode);
    unsigned long AIActionDoCommand(CSWSObjectActionNode* pNode);
    unsigned long AIActionSetCommandable(CSWSObjectActionNode* pNode);
    unsigned long AIActionPauseDialog(CSWSObjectActionNode* pNode);
    unsigned long AIActionDialogObject(CSWSObjectActionNode* pNode);
    unsigned long AIActionResumeDialog(CSWSObjectActionNode* pNode);
    unsigned long AIActionWait(CSWSObjectActionNode* pNode);
    unsigned long AIActionSwitchWeapons(CSWSObjectActionNode* pNode);
    unsigned long AIActionTakeItem(CSWSObjectActionNode* pNode);
    unsigned long AIActionGiveItem(CSWSObjectActionNode* pNode);
    unsigned long AIActionCloseDoor(CSWSObjectActionNode* pNode);
    unsigned long AIActionOpenDoor(CSWSObjectActionNode* pNode);
    unsigned long AIActionUseObject(CSWSObjectActionNode* pNode);

    static const int MAX_HOSTILE_REPUTATION = 10;

    static const int MIN_FRIENDLY_REPUTATION = 90;
    int GetReputation(OBJECT_ID oidObject, BOOL bUseOriginalFaction);


    enum
    {
        REPUTATION_MIN = 0,
        REPUTATION_MAX = 100,
        REPUTATION_DEFAULT = 50,
        REPUTATION_NO_OVERRIDE = -1
    };


    enum
    {
        AI_STATE_REPUTATION_NEUTRAL = 0,
        AI_STATE_REPUTATION_FRIEND = 1,
        AI_STATE_REPUTATION_ENEMY = 2
    };
    unsigned char GetAIStateReputation(OBJECT_ID oidObject);
    enum { AI_STATE_REPUTATION_DEFAULT = 2 };
    unsigned short GetActionByGroupId(unsigned short nGroupId,
                                      CSWSObjectActionNode** ppNode);
    CExoLinkedListNode* GetPositionByGroupIndex(int nIndex);
    CSWSObjectActionNode* GetNodeById(unsigned short nNodeId);
    int GetNumActionGroups();
    void RemoveGroup(unsigned short nGroupId);
    unsigned short GetNewGroupID();
    void SetGroupInterruptable(unsigned short nGroupId, BOOL bInterruptable = TRUE);
    void DeleteCurrentAIAction();
    void SetOrientation(const Vector& vOrientation);
    void SetPosition(const Vector& vPosition, BOOL bUpdateArea, BOOL bUnused,
                     BOOL bNoDirty);
    void RemoveLoopingVisualEffect(unsigned short nVisualEffectId);

    void AddMatchedExpressionString(const CExoString& sString);
    void ClearMatchedExpressionStrings();
    int TestListenExpression(const CExoString& sString);
    void BroadcastDialog(const CExoString& sString, float fRange,
                         BOOL bCheckVisibility);
    CSWSExpression* GetListenExpressionObj(int nId);
    BOOL HasSpellEffectApplied(unsigned long nSpellId);
    void RemoveEffectBySpellId(unsigned long nSpellId);
    void BroadcastSafeProjectile(OBJECT_ID oidSource, OBJECT_ID oidTarget,
                                 const Vector& vStart, const Vector& vEnd,
                                 unsigned long nProjectileType,
                                 unsigned char nProjectileFlags, int nDelay,
                                 unsigned char nSpellType,
                                 unsigned char nSpellLevel, int nSpellId);
    void BroadcastSafeProjectile(OBJECT_ID oidSource, OBJECT_ID oidTarget,
                                 const Vector& vStart, const Vector& vEnd,
                                 unsigned long nProjectileType,
                                 unsigned char nSpellType,
                                 unsigned long nSpellId,
                                 unsigned char nSpellLevel,
                                 unsigned char nCasterLevel, int nDelay,
                                 int nVisualEffect);
    BOOL GetHasFeatEffectApplied(unsigned short nFeat);

    CSWCObject* GetClientObject();



    enum SpellProjectileType
    {
        SPELL_PROJECTILE_TYPE_NORMAL = 6,
        SPELL_PROJECTILE_TYPE_CUSTOM_PATH = 7
    };
    void SpellCastAndImpact(unsigned long nSpellId, const Vector& vTargetPosition,
                            OBJECT_ID oidTarget, unsigned char nMultiClass,
                            OBJECT_ID oidItem = OBJECT_INVALID, BOOL bSpellCountered = FALSE,
                            BOOL bCounteringSpell = FALSE,
                            unsigned char nProjectilePathType = 0,
                            BOOL bInstantSpell = FALSE);
    BOOL IsDirtyFlagSet(unsigned long nFlag);
    void ClearDirtyFlag(unsigned long nFlag);
    void ReportOverflow(int nType, int nTotal, int nLimit, BOOL bCritical = FALSE);

    CExoLocString m_locLastName;
    unsigned short m_nNextGroupId;
    unsigned short m_nLastGroupId;
    CExoString m_sTag;
    CResRef m_cPortrait;
    unsigned short m_nPortraitId;
    CSWSDialog* m_pDialog;
    unsigned long m_nDialogDelayCalendar;
    unsigned long m_nDialogDelayTimeOfDay;
    unsigned long m_nDialogStartDay;
    unsigned long m_nDialogStartTime;
    BOOL m_bDialogStored;
    int m_nDialogStoredEntry;
    BOOL m_bDialogPaused;
    OBJECT_ID m_oidDialogOwner;
    int m_nDialogAnimation;


    int m_nWaitFlags;
    int m_nCameraAngle;
    int m_nCameraId;
    unsigned long m_nCameraTimeStamp;
    unsigned long m_nCameraVideoEffect;
    int m_nCameraAnimState;
    BOOL m_bNewDialog;
    int m_nAILevel;
    unsigned char m_nSavedAILevel;
    unsigned long m_nAIUpdateTime;
    unsigned short m_nCurrentAction;
    OBJECT_ID m_oidCurrentActionTarget;
    int m_nCurrentActionState;
    OBJECT_ID m_oidArea;
    Vector m_vPosition;
    Vector m_vOrientation;

    unsigned long m_nLastUpdateCalendarDay;
    unsigned long m_nLastUpdateTimeOfDay;

    unsigned long m_nLastWalkDay;
    unsigned long m_nLastWalkTime;

    float m_fMovementRate;
    unsigned long m_nStartActionCalendarDay;
    unsigned long m_nStartActionTimeOfDay;

    unsigned long m_nLastAnimationCalendarDay;
    unsigned long m_nLastAnimationTimeOfDay;

    unsigned long m_nAIUpdateDifference;
    unsigned long m_nWalkElapsedTime;
    int m_nAnimation;
    float m_fAnimSpeed;
    int m_nCurrentHitPoints;
    int m_nMaxHitPoints;
    int m_nTemporaryHitPoints;
    BOOL m_bCommandable;



    BOOL m_bDestroyable;
    BOOL m_bRaiseable;
    BOOL m_bDeadSelectable;
    BOOL m_bPlotObject;
    CExoLinkedList<CSWSObjectActionNode> m_lQueuedActions;
    CSWSScriptVarTable m_ScriptVars;
    CSWVarTable m_lVarTable;
    CExoArrayList<CGameEffect*> m_appliedEffects;
    CExoArrayList<CLoopingVisualEffect*> m_lstLoopingVisualEffects;
    CExoArrayList<OBJECT_ID> m_lstEffectTargets;

    BOOL m_bPendingEffectRemoval;


    unsigned long m_nSavingThrowSpellId;


    int m_nCustomScriptEventId;
    OBJECT_ID m_oidLastKiller;
    OBJECT_ID m_oidLastHostileActor;
    OBJECT_ID m_oidLastAttacker;
    OBJECT_ID m_oidLastDamager;
    OBJECT_ID m_oidLastDisturbed;
    int* m_pLastDamageAmounts;
    unsigned short m_nAttackType;
    unsigned char m_nAttackMode;
    OBJECT_ID m_oidLastWeaponAttackedWith;
    OBJECT_ID m_oidInventoryDisturbItem;
    int m_nInventoryDisturbType;
    OBJECT_ID m_oidLastSpeaker;

    BOOL m_bPrivateConversation;


    CExoString m_sLastListenText;
    CExoArrayList<CSWSExpression*> m_lstExpressions;
    int m_nMatchedPos;
    BOOL m_bListening;
    CExoArrayList<CExoString*> m_aExpressionStrings;
    char* m_pDamageImmunity;
    Vector m_vLastSpellTarget;
    OBJECT_ID m_oidLastSpellTarget;
    unsigned long m_nLastSpellId;
    char m_nLastSpellLevel;
    unsigned long m_nLastSpellProjectileTime;


    BOOL m_bLastSpellCast;
    BOOL m_bLastSpellCastSpontaneous;
    unsigned char m_nLastSpellCastMultiClass;


    unsigned char m_nLastSpellCastMetaType;
    OBJECT_ID m_oidLastSpellCaster;
    int m_nLastSpellCastAtMeId;
    BOOL m_bLastSpellCastAtMeHarmful;
    int m_nLastSpellForcePointCost;

    CSWSObjectActionNode* m_pCurrentActionNode;

    unsigned short m_nEffectIterator;
    BOOL m_bApplyingPostProcessEffects;

    BOOL m_bOpenDoorAnimationPlayed;
    int m_nDialogReplyState;
    int GetClientState() { return m_nClientState; }
    int m_nClientState;
    unsigned long m_aDirtyFlags[1];
    BOOL m_bNotBlastable;
    BOOL m_bMin1HP;
    BOOL m_bDeleteNoFade;
    BOOL m_bKeepCorpse;
    unsigned long m_nFadeOutTime;
    BOOL m_bMovedByPowerOrFeat;
    BOOL m_bDialogEnded;
    BOOL m_bPartyInteract;


    BOOL m_bDialogFaceSpeaker;
    BOOL m_bHologram;
    unsigned char m_nMultiplierSet;
    unsigned char m_nPCLevelAtSpawn;
    BOOL m_bWillNotRender;
    BOOL m_bConfused;
    BOOL m_bDialogSoundStopped;
    BOOL m_bForceAlwaysUpdate;
    CSWCObject* m_pClientObject;
    void ClearAllEffects(BOOL bKeepOwnEffects);
    void RemoveSomeEffectsOfDurationType(unsigned short nDurationType);
    void SetFadeOutTime(unsigned long nFadeOutTime);
    void SetDeleteNoFade(BOOL bDeleteNoFade);
    void SetKeepCorpse(BOOL bKeepCorpse);
    void SetListenExpression(const CExoString& sPattern, int nNumber);

public:

    int GetAILevel()
    {
        return m_nAILevel;
    }
    Vector* GetOrientation()
    {
        return &m_vOrientation;
    }
    Vector* GetPosition()
    {
        return &m_vPosition;
    }
    void SetAILevel(int nAILevel)
    {
        m_nAILevel = nAILevel;
    }
    OBJECT_ID GetDialogOwner()
    {
        return m_oidDialogOwner;
    }
    int GetTemporaryHitPoints()
    {
        return m_nTemporaryHitPoints;
    }
    void SetTemporaryHitPoints(int nTemporaryHitPoints)
    {
        m_nTemporaryHitPoints = nTemporaryHitPoints;
    }
    int GetSavingThrowSpellId()
    {
        return m_nSavingThrowSpellId;
    }
    void SetSavingThrowSpellId(int nSavingThrowSpellId)
    {
        m_nSavingThrowSpellId = nSavingThrowSpellId;
    }
    CExoArrayList<OBJECT_ID>* GetEffectTargets()
    {
        return &m_lstEffectTargets;
    }
    CExoArrayList<CLoopingVisualEffect*>* GetLoopingVisualEffects()
    {
        return &m_lstLoopingVisualEffects;
    }
    OBJECT_ID GetLastSpeaker()
    {
        return m_oidLastSpeaker;
    }
    void SetLastSpeaker(OBJECT_ID nLastSpeaker)
    {
        m_oidLastSpeaker = nLastSpeaker;
    }
    OBJECT_ID GetLastAttacker()
    {
        return m_oidLastAttacker;
    }
    void SetLastAttacker(OBJECT_ID nLastAttacker)
    {
        m_oidLastAttacker = nLastAttacker;
    }
    void SetLastDamager(OBJECT_ID nLastDamager)
    {
        m_oidLastDamager = nLastDamager;
    }
    OBJECT_ID GetLastDamager()
    {
        return m_oidLastDamager;
    }
    OBJECT_ID GetLastHostileActor()
    {
        return m_oidLastHostileActor;
    }
    OBJECT_ID GetLastDisturbed()
    {
        return m_oidLastDisturbed;
    }
    void SetLastDisturbed(OBJECT_ID nLastDisturbed)
    {
        m_oidLastDisturbed = nLastDisturbed;
    }
    OBJECT_ID GetInventoryDisturbItem()
    {
        return m_oidInventoryDisturbItem;
    }
    void SetInventoryDisturbItem(OBJECT_ID nInventoryDisturbItem)
    {
        m_oidInventoryDisturbItem = nInventoryDisturbItem;
    }
    void SetListening(int nListening)
    {
        m_bListening = nListening;
    }
    BOOL IsListening()
    {
        return m_bListening;
    }
    int GetCustomScriptEventId()
    {
        return m_nCustomScriptEventId;
    }
    void SetCustomScriptEventId(int nCustomScriptEventId)
    {
        m_nCustomScriptEventId = nCustomScriptEventId;
    }
    unsigned long GetLastSpellId()
    {
        return m_nLastSpellId;
    }
    void SetLastSpellId(int nLastSpellId)
    {
        m_nLastSpellId = nLastSpellId;
    }
};




inline void CSWSObject::SetLastDamageAmount(int nIndex, int nAmount)
{
    m_pLastDamageAmounts[nIndex] = nAmount;
}

class CSWSSpellScriptData
{
public:

    enum { GFF_STRUCT_ID = 0x6666 };

    BOOL SaveData(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadData(CResGFF* pRes, CResStruct* pStruct);

    int m_nSpellId;
    OBJECT_ID m_oidCaster;
    OBJECT_ID m_oidTarget;
    OBJECT_ID m_oidItem;


    Vector m_vTargetPosition;
    CExoString m_sScript;
    OBJECT_ID m_oidArea;
    int m_nCasterLevel;
    int m_nFinalForceCost;
};



enum SWObjectType
{
    SW_OBJECT_TYPE_MODULE = 3,
    SW_OBJECT_TYPE_AREA = 4,
    SW_OBJECT_TYPE_CREATURE = 5,
    SW_OBJECT_TYPE_TRIGGER = 7,
    SW_OBJECT_TYPE_ITEM = 6,
    SW_OBJECT_TYPE_PLACEABLE = 9,
    SW_OBJECT_TYPE_DOOR = 10,
    SW_OBJECT_TYPE_AREA_OF_EFFECT = 11,

    SW_OBJECT_TYPE_WAYPOINT = 12,
    SW_OBJECT_TYPE_ENCOUNTER = 13,
    SW_OBJECT_TYPE_STORE = 14,
    SW_OBJECT_TYPE_SOUND = 16
};


class CSWVisibilityNode
{
public:
    CSWVisibilityNode()
        : m_oidObject(OBJECT_INVALID), m_bSeen(0), m_bHeard(0),
          m_nSanctuary(0), m_bInvisible(0)
    {
    }



    enum SanctuaryState
    {
        SANCTUARY_SAVE_NOT_ROLLED = 0,
        SANCTUARY_SAVE_FAILED = 1,
        SANCTUARY_SAVE_SUCCEEDED = 2
    };
    enum VisibilityMask
    {


        VISIBLE_OBJECT_MASK = 1,
        SANCTUARY_STATE_SHIFT = 2,
        SANCTUARY_STATE_MASK = 3,
        SANCTUARY_VISIBILITY_MASK = 0x0c
    };

    enum { SEEN = 0x01, HEARD = 0x02 };
    OBJECT_ID m_oidObject;


    unsigned char m_bSeen : 1;
    unsigned char m_bHeard : 1;
    unsigned char m_nSanctuary : 2;
    unsigned char m_bInvisible : 1;
};

class CSWSInvitationDetails
{
public:
    OBJECT_ID m_oidCreature;
    unsigned long m_nDay;
    unsigned long m_nTime;
};





struct CEffectIconObject
{
    short m_nIcon;
    CResRef m_sIconResRef;
    BOOL m_bGood;
    unsigned short m_nPriority;
    int m_nGood;
    unsigned long m_nStrRef;
};


struct CSWSCreatureAppearanceInfo
{
    OBJECT_ID m_oidAppearanceLeftHand;
    OBJECT_ID m_oidAppearanceRightHand;
    OBJECT_ID m_oidAppearanceArmour;
    OBJECT_ID m_oidAppearanceHead;
    unsigned short m_nAppearance;
    unsigned char m_nAppearancePart0;
    unsigned char m_nAppearancePart1;
    unsigned char m_nAppearancePart2;
    unsigned char m_nAppearancePart3;
    unsigned char m_nAppearancePart4;
    unsigned char m_nAppearancePart5;
    unsigned char m_nAppearancePart6;
    unsigned char m_nAppearancePart7;
    unsigned char m_nAppearancePart8;
    BOOL m_bUseBackupHead;
    unsigned char m_nAppearanceHead;
};

#ifndef _XBOX
#pragma pack(push, 4)
#endif
class CSWSCreature : public CSWSObject
{
public:
    void PayToIdentifyItem(OBJECT_ID oidItem);
    BOOL GetHasPlotItemUseableOnObject();
    void AddSpellWithPrerequisites(unsigned long nSpell);
    void BroadcastCriticalHitBreakdown(OBJECT_ID oidTarget, CSWCCMessageData* pData);
    void BroadcastForcePointUsageData(CSWCCMessageData* pData);
    float ComputeMinSpellRange(CExoString sRange, OBJECT_ID oidTarget);
    BOOL GetHasSpike(unsigned char nSpikeType);
    BOOL GetIsAlignmentRestricted(unsigned char nClass, unsigned char nAlignment);
    BOOL IsInLightsaberCombat(CSWSCreature* pCreature, BOOL bCheckTarget);
    void LoadAttackerList(CResGFF* pRes, CResStruct* pStruct);
    BOOL PlotPathFromTo(const Vector& vStart, const Vector& vEnd);
    BOOL RemoveChemical(int nAmount, BOOL bFeedback);
    BOOL RemoveComponent(int nAmount, BOOL bFeedback);
    void ResolvePoweredItems(BOOL bPowered);
    void SaveAttackerList(CResGFF* pRes, CResStruct* pStruct);
    void SetCombatPaused(OBJECT_ID oidPauser, int nTime);
    BOOL TestLocationAgainstEscapeLocation(int nIndex, float fDistance, const Vector& vLocation);

    static const float MOVE_AWAY_RADIUS;
    static const int XP_CALCULATIONS_HENCHMEN_ALLOWED;
    static const float XP_CALCULATIONS_PC_BONUS_AMOUNT;
    static const float XP_CALCULATIONS_HENCHMEN_BONUS_AMOUNT;
    static const unsigned char XP_CALCULATIONS_MAX_XP_SCALE;

    enum
    {
        VISION_SEE_INVISIBLE = 0x01,
        VISION_ULTRAVISION = 0x02,
        VISION_TRUESEEING = 0x04,
        VISION_DARKNESS = 0x08,
        VISION_BLIND = 0x10
    };


    enum EffectBonusCategory
    {
        EFFECT_BONUS_ATTACK = 1,
        EFFECT_BONUS_DAMAGE = 2,
        EFFECT_BONUS_SAVING_THROW = 3,
        EFFECT_BONUS_ABILITY = 4,
        EFFECT_BONUS_SKILL = 5
    };
    enum SavingThrowSelector { SAVING_THROW_FORT = 1, SAVING_THROW_REFLEX = 2, SAVING_THROW_WILL = 3 };

    enum SavingThrowType
    {
        SAVING_THROW_TYPE_NONE = 0,
        SAVING_THROW_TYPE_DEATH = 4,
        SAVING_THROW_TYPE_DISEASE = 5,
        SAVING_THROW_TYPE_FEAR = 8,
        SAVING_THROW_TYPE_MIND_AFFECTING = 10,
        SAVING_THROW_TYPE_POISON = 12,
        SAVING_THROW_TYPE_TRAP = 14,
        SAVING_THROW_TYPE_PARALYSIS = 18
    };


    enum SavingThrowResult
    {
        SAVING_THROW_RESULT_FAILED = 0,
        SAVING_THROW_RESULT_SUCCESS = 1,
        SAVING_THROW_RESULT_IMMUNE = 2
    };
    enum EffectBonusFilter { EFFECT_BONUS_FILTER_ALL = 0xFF };


    enum FilteredEffectType
    {
        FILTERED_EFFECT_ATTACK = 1,
        FILTERED_EFFECT_DAMAGE = 2
    };
    CExoArrayList<CGameEffect*> GetFilteredEffectList(unsigned char nType);

    CSWSCreature(OBJECT_ID oidCreature, BOOL bCharacterObject);
    ~CSWSCreature();
    short GetArmorClass();
    int GetBodyBagAppearance();
    virtual CSWSCreature* AsSWSCreature() { return this; }  // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual void AIUpdate();
    void SpawnInHeartbeatPerception(BOOL bForce);
    void ResetHeartbeatTimer();
    void HandleHPRegeneration();
    void HandleFPRegeneration();
    void HandleAlignmentInfluence();
    void HandleAutoBalancing();
    void SetIsPuppet(BOOL bIsPuppet);
    void UpdateMineCheck();
    virtual BOOL ClearAction(CSWSObjectActionNode* pNode, BOOL bRemove);
    virtual void EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay);
    virtual void SetPortraitId(unsigned short nPortraitId);
    virtual void UpdateEffectPtrs();
    virtual void UpdateAttributesOnEffect(CGameEffect* pEffect);
    void RemoveFromArea(BOOL bLoading = FALSE);
    BOOL AcquireItem(CSWSItem** ppItem, OBJECT_ID oidCaller,
                     OBJECT_ID oidRepository, BOOL bDisplayFeedback);
    void SetId(OBJECT_ID oidCreature);

    enum ActivityMask
    {
        ACTIVITY_STEALTH = 0x01,

        ACTIVITY_DETECT = 0x02,

        ACTIVITY_DIALOG = 0x04,
        ACTIVITY_REST = 0x08,
        ACTIVITY_BIT_4 = 0x10,
        ACTIVITY_BIT_5 = 0x20,
        ACTIVITY_BIT_6 = 0x40,
        ACTIVITY_BIT_7 = 0x80,


        ACTIVITY_POWER_ATTACK = 0x100,
        ACTIVITY_IMPROVED_POWER_ATTACK = 0x200,
        ACTIVITY_PARRY = 0x400,
        ACTIVITY_COUNTERSPELL = 0x800,
        ACTIVITY_FLURRY_OF_BLOWS = 0x1000,
        ACTIVITY_RAPID_SHOT = 0x2000,
        ACTIVITY_GROUP_LOW = 0xF8,
        ACTIVITY_GROUP_HIGH = 0x3F00,

        ACTIVITY_GROUP_BASIC = 0x0F,
        ACTIVITY_GROUP_ALL_LOW = 0xFF
    };
    void ClearActivities(int nActivity);
    BOOL GetActivity(int nActivity);
    BOOL GetLastInstantEquip(unsigned long nSlot);
    float GetMovementRateFactor(BOOL bIncludeFeats = TRUE);
    void SetMovementRateFactor(float fMovementRateFactor);
    void PacifyCreature();
    void PacifyCreature(OBJECT_ID oidCreature);


    enum
    {

        COMBAT_STATE_NOTIFY = 1,
        COMBAT_STATE_EQUIPMENT = 2
    };
    void SetCombatState(BOOL bCombatState, unsigned char nItemUseState,
                        BOOL bCombatStateHeld = FALSE);
    void ClearHostileActionsVersus(CSWSCreature* pCreature);
    BOOL AddDisappearActions(BOOL bRemoveFromArea);
    BOOL AddAppearActions();
    void ResetUpdateTimes(unsigned long nDay, unsigned long nTime);
    void UpdateExcitedStateTimer();
    void SetExcitedState(unsigned char nState);
    BOOL IsInjured();
    void AddToVisibleList(OBJECT_ID oidObject, BOOL bSeen, BOOL bHeard,
                          unsigned char nSanctuary = 0, BOOL bInvisible = FALSE);
    void ClearVisibleList();
    void SetVisibilityList(CExoArrayList<CSWVisibilityNode*>* pList);
    void UpdateVisibleList(unsigned char nUpdateType);

    enum VisibleListUpdateType
    {
        VISIBLE_LIST_UPDATE_ALL = 0,
        VISIBLE_LIST_UPDATE_PARTY = 1,
        VISIBLE_LIST_UPDATE_NONPARTY = 2
    };
    void DoPerceptionUpdateOnCreature(CSWSCreature* pCreature);

    unsigned long AIActionCastSpell(CSWSObjectActionNode* pNode);
    unsigned long AIActionCheckMoveAwayFromObject(CSWSObjectActionNode* pNode);
    unsigned long AIActionCombat(CSWSObjectActionNode* pNode);
    unsigned long AIActionDisarmMine(CSWSObjectActionNode* pNode);
    unsigned long AIActionDrive(CSWSObjectActionNode* pNode);
    unsigned long DriveUpdateLocation(BOOL bRun);
    unsigned long AIActionDropItem(CSWSObjectActionNode* pNode);
    unsigned long AIActionExamineMine(CSWSObjectActionNode* pNode);
    unsigned long AIActionFlagMine(CSWSObjectActionNode* pNode);
    unsigned long AIActionHeal(CSWSObjectActionNode* pNode);
    unsigned long AIActionItemCastSpell(CSWSObjectActionNode* pNode);
    unsigned long AIActionMoveToPoint(CSWSObjectActionNode* pNode);
    unsigned long AIActionPhysicalAttacks(CSWSObjectActionNode* pNode);
    unsigned long AIActionPickPocket(CSWSObjectActionNode* pNode);
    unsigned long AIActionPickUpItem(CSWSObjectActionNode* pNode);
    unsigned long AIActionRecoverMine(CSWSObjectActionNode* pNode);
    unsigned long AIActionSetMine(CSWSObjectActionNode* pNode);
    unsigned long AIActionTaunt(CSWSObjectActionNode* pNode);
    void BroadcastAttackOfOpportunity(OBJECT_ID oidTarget);
    void BroadcastAttackDataToParty(CSWCCMessageData* pData,
        CSWSCombatAttackData* pAttack);

    enum { ACTION_MANAGER_DIALOG = 2, ACTION_MANAGER_REST = 8 };
    void RecomputeAmbientAnimationState();
    void RemoveFromVisibleList(OBJECT_ID oidObject);
    BOOL CheckVisibleList(OBJECT_ID oidObject);
    BOOL IsPartyVisible();
    CSWVisibilityNode* GetVisibleListElement(OBJECT_ID oidObject);
    CSWSJournal* GetJournal();
    void LoadJournal(CResGFF* pRes, CResStruct* pStruct);
    int WalkUpdateLocation_QuickWalk(BOOL bRun);
    int WalkUpdateLocation_QuickWalk_FollowLeader();
    int WalkUpdateLocation_QuickWalk_ForcePushed();
    int WalkUpdateLocation_QuickWalk_FollowLeader_Offset(CSWPartyMemberData*,
        CSWPartyFollowDataArray*, float&, int);
    int WalkUpdateLocation_QuickWalk_FollowLeader_Following_Path(CSWPartyMemberData*,
        CSWPartyFollowDataArray*, float&, BOOL);
    int WalkUpdateLocation_QuickWalk_FollowLeader_Moving_To_Offset(CSWPartyMemberData*,
        CSWPartyFollowDataArray*, float&, BOOL);
    BOOL WalkUpdateLocationTestDistance(const Vector& vStart, const Vector& vEnd,
                                        Vector* pvHitPosition, OBJECT_ID* poidHitCreature);
    BOOL BumpFriends(CSWSCreature* pCreature, const Vector& vEnd, const Vector& vStart);
    int WalkUpdateLocation();
    BOOL WalkUpdateLocationDistance(float fDistance, Vector* pPosition,
                                    Vector* pDirection,
                                    CExoArrayList<OBJECT_ID>* pIntersectList);
    int WalkUpdateLocation_QuickWalk_FollowLeader_TeleportForward(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    int WalkUpdateLocation_QuickWalk_FollowLeader_OffsetWaitDest(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    int WalkUpdateLocation_QuickWalk_FollowLeader_PathWaitDest(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    int WalkUpdateLocation_QuickWalk_FollowLeader_ToOffsetWaitDest(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    int WalkUpdateLocation_QuickWalk_FollowLeader_ToPathWaitDest(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    int WalkUpdateLocation_QuickWalk_FollowLeader_Moving_To_Path(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    int WalkUpdateLocation_QuickWalk_FollowLeader_FindPath(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    int WalkUpdateLocation_QuickWalk_FollowLeader_WaitingForPath(
        CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
        float& fDistance, int nMemberIndex);
    unsigned char CanUnEquipWeapon(CSWSItem* pItem);
    unsigned char CanUnEquipWeapon2(CSWSItem* pItem);
    void SetLockOrientationToObject(OBJECT_ID oidTarget, BOOL bForce);
    void SetAnimation(int nAnimation);
    void SetCombatMode(unsigned char nMode, BOOL bUpdate = FALSE);
    void ActionManager(unsigned long nAction);
    BOOL AddDriveAction(unsigned short nGroupId, const Vector& vPosition,
                        int nDirection, int nDriveMode, int nFlags,
                        int nRepeat);
    float ComputeSpellRange(CExoString sRange, OBJECT_ID oidTarget);
    BOOL AddPathfindingWaitActionToFront(unsigned short nGroupId);
    void SetSilentMove(BOOL bSilentMove);
    void RemoveSpellActionFromRound();
    int UpdateSpecialAttacks();
    void ComputeAIState();
    BOOL TestAIStateAsMode(int nAIState);
    float CalculateDeathExperience();
    void ApplyDeathExperience();


    void DoCombatStep(unsigned char nStep, int nTime, OBJECT_ID oidTarget);
    BOOL GetFlatFooted();
    BOOL GetFlanked(CSWSCreature* pTarget);


    enum CombatStep
    {
        COMBAT_STEP_ADJUST_RANGE = 0,
        COMBAT_STEP_AUTOMATIC = 1,
        COMBAT_STEP_FORWARD = 2,
        COMBAT_STEP_BACKWARD = 3,
        COMBAT_STEP_LEFT = 4,
        COMBAT_STEP_RIGHT = 5
    };
    void ComputeAIStateOnAction(int nAction, OBJECT_ID oidTarget);
    CSWSFaction* GetFaction();




    CSWSCreatureStats* GetStats() { return m_pStats; }

    int GetFactionId() { return GetStats()->m_nFactionId; }
    void SetFactionId(int nFactionId) { m_pStats->m_nFactionId = nFactionId; }

    BOOL ResolveDefensiveEffects(CSWSObject* pTarget, BOOL bTouchAttack = TRUE);
    BOOL IsProjectileParryable(CSWSObject* pTarget, BOOL bCheckWeapon,
                             BOOL bCheckShield, int& nForceShield,
                             BOOL& bCanReflect, int nWeaponHand);


    CPathfindInformation* GetPathfindInformation() { return m_pcPathfindInformation; }
    void SetScript(int nScript, const CExoString& sScript) { m_sScripts[nScript] = sScript; }
    int GetCreatureReputation(OBJECT_ID oidCreature, int nFaction);
    void BroadcastBreakdownMessage(unsigned char nMessageType,
                                  CSWCCMessageData* pMessageData);
    void SendAttackSummaryFeedback(OBJECT_ID oidTarget);
    void SetAttackSummaryFeedbackEffectData(int nState, OBJECT_ID oidTarget);
    void BroadcastAttackSummaryToParty(CSWCCMessageData* pMessageData);
    void BroadcastDeathDataToParty(CSWCCMessageData* pMessageData);
    void BroadcastAttackBreakdown(OBJECT_ID oidTarget,
                                  CSWCCMessageData* pMessageData);
    void BroadcastThreatBreakdown(OBJECT_ID oidTarget,
                                  CSWCCMessageData* pMessageData);
    void BroadcastDefenseBreakdown(OBJECT_ID oidTarget,
                                   CSWCCMessageData* pMessageData);
    void BroadcastDamageBreakdown(OBJECT_ID oidTarget,
                                  CSWCCMessageData* pMessageData);
    void BroadcastEffectApplicationBreakdown(OBJECT_ID oidTarget,
                                             CSWCCMessageData* pMessageData);
    void BroadcastDeflectBreakdown(OBJECT_ID oidTarget,
                                   CSWCCMessageData* pMessageData);
    unsigned long GetDamageFlags();
    BOOL ReplyToInvitation(int nReply, OBJECT_ID oidInviter);
    BOOL CancelAction(unsigned short nGroupId, unsigned short nActionId);
    BOOL RemoveAction(unsigned long nAction);
    void DumpToLog();
    int CalculateDamagePower(CSWSObject* pObject);
    BOOL AddMoveToPointAction(unsigned short nGroupId, const Vector& vPosition,
                              OBJECT_ID oidArea, OBJECT_ID oidTarget,
                              BOOL bRun, float fRange, float fTimeout,
                              BOOL bUsePath, int nMovementRate, int nMovementOption,
                              BOOL bClientMoving, BOOL bStraightLine, BOOL bUsePoint,
                              const Vector& vOrientation,
                              unsigned long nForceDay, unsigned long nForceTime,
                              BOOL bStopAtUseRange);
    BOOL AddDropItemActions(OBJECT_ID oidItem, const Vector& vPosition,
                            BOOL bDropSingleItem);






    enum { SPELL_ACTION_OPTION10_UNSET = -1, SPELL_ACTION_OPTION11_UNSET = 255 };
    BOOL AddCastSpellActions(unsigned long nSpellId, int nMultiClass,
                             int nSpellLevel, int nMetamagic,
                             BOOL bOverride, Vector vTarget,
                             OBJECT_ID oidTarget, int nActionFlags,
                             BOOL bTargetLocation, BOOL bAddToFront,
                             BOOL bFake, unsigned char nProjectilePath,
                             BOOL bInstant, int nFeat,
                             unsigned char nSpellLikeClass, BOOL bDirect);

    BOOL AddUseTalentOnObjectActions(int nTalentType, int nTalentId,
                                     OBJECT_ID oidTarget,
                                     unsigned char nMultiClass,
                                     OBJECT_ID oidItem, int nItemProperty,
                                     unsigned char nSpellOption11,
                                     unsigned char nSpellOption2);
    BOOL AddUseTalentAtLocationActions(int nTalentType, int nTalentId,
                                       const Vector& vTarget,
                                       unsigned char nMultiClass,
                                       OBJECT_ID oidItem, int nItemProperty,
                                       unsigned char nSpellOption11,
                                       unsigned char nSpellOption2);
    BOOL UseItem(OBJECT_ID oidItem, unsigned char nItemProperty,
                 unsigned char nItemOption, OBJECT_ID oidTarget,
                 const Vector& vTarget, OBJECT_ID oidArea, BOOL bItemOption = TRUE);
    void RestoreItemProperties();


    BOOL AddItemCastSpellActions(OBJECT_ID oidItem, int nItemProperty,
                                 int nItemOption, Vector vTarget,
                                 OBJECT_ID oidTarget, BOOL bItemOption,
                                 BOOL bTargetLocation, BOOL bCombatAction,
                                 BOOL bInstant);
    BOOL AddMineActions(OBJECT_ID oidMine, unsigned char nAction,
                        OBJECT_ID oidTarget, const Vector& vTarget,
                        OBJECT_ID oidArea);


    enum { ITEM_PROPERTY_INVALID = -1 };
    BOOL AddPickPocketActions(OBJECT_ID oidTarget);
    BOOL AddPickUpItemActions(OBJECT_ID oidItem, OBJECT_ID oidRepository,
                              unsigned char nPanel);
    BOOL TransferGold(OBJECT_ID oidTarget, const Vector& vPosition,
                      unsigned long nAmount);
    int GetTotalEffectBonus(unsigned char nEffectType, CSWSObject* pObject,
                            int& nCapped, BOOL bElementalDamage, BOOL bForceMax,
                            unsigned char nSavingThrow, unsigned char nSpecificType,
                            unsigned char nSkillType, unsigned char nAbilityScore, BOOL bOffHand,
                            int* pnDamageBonus = NULL);
    BOOL IsCreature();
    CItemRepository* GetItemRepository(BOOL bParty);
    int GetItemCount(BOOL bDropableOnly, BOOL bRepositoryOnly, BOOL bNonPlotOnly);
    void SplitItem(CSWSItem* pItem, int nCount);
    BOOL EvaluateLock(CSWSObject* pObject, BOOL bLocked);

    void ActivityManager(unsigned long nAction);



    enum ActivityAction
    {

        ACTIVITY_ACTION_CLEAR_MODES = 1,
        ACTIVITY_ACTION_OBJECT_INTERACTION = 2,
        ACTIVITY_ACTION_COUNTERSPELL = 4
    };
    BOOL GetUseRange(OBJECT_ID oidObject, Vector& vPosition,
                     float& fRange, BOOL bIgnorePreciseUse, BOOL bDoorSaberRange = FALSE);
    BOOL GetIsInUseRange(OBJECT_ID oidObject, float fRange, BOOL bCheckTransparentDoors,
                         BOOL bDoorSaber = FALSE);
    BOOL AddCounterSpellActions(OBJECT_ID oidTarget);
    unsigned long AIActionCounterSpell(CSWSObjectActionNode* pAction);

    void BroadcastCombatStateToParty(OBJECT_ID oidTarget);


    enum MoveFlags
    {
        MOVE_USE_PATH_SHIFT = 1,
        MOVE_TIMEOUT_MASK = 4,
        MOVE_MOVEMENT_OPTION_INPUT_MASK = 7,
        MOVE_MOVEMENT_OPTION_SHIFT = 4,
        MOVE_STRAIGHT_LINE_SHIFT = 3,
        MOVE_CLIENT_INPUT_MASK = 3,
        MOVE_CLIENT_SHIFT = 7,
        MOVE_USE_POINT_INPUT_MASK = 1,
        MOVE_USE_POINT_SHIFT = 9,
        MOVE_STOP_AT_USE_RANGE_INPUT_MASK = 1,
        MOVE_STOP_AT_USE_RANGE_SHIFT = 10
    };

    enum { ANIMATION_STATE_MOVE_PENDING = 2 };
    BOOL AddMoveToPointActionToFront(
        unsigned short nGroupId, const Vector& vPosition,
        OBJECT_ID oidArea, OBJECT_ID oidTarget, BOOL bRun,
        float fRange, float fTimeout, BOOL bUsePath, int nMovementRate,
        int nMovementOption, BOOL bClientMoving, BOOL bStraightLine, BOOL bUsePoint,
        const Vector& vOrientation, unsigned long nForceDay,
        unsigned long nForceTime, BOOL bStopAtUseRange);
    BOOL IsLightsaberEquipped();
    BOOL IsWieldingLightsaber();
    int ConvertGrenadeSpellID(int nSpellID);
    BOOL ResolveMoveToForceJump(CSWSObject* pTarget, unsigned short& nFeat);
    BOOL HasTargetBeenDetected(OBJECT_ID oidTarget, BOOL bCheckHidden);
    void InitializeNewAttackTarget(OBJECT_ID oidTarget,
                                   CSWSObjectActionNode* pAction);
    int GetWeaponImpactHits(int nWeapon);
    int GetWeaponImpactTime(int nWeapon, int nImpact);
    int GetRelativeWeaponSize(CSWSItem* pItem);
    BOOL ResolveProjectileMissImpact(const Vector& vImpact, int nDelay);
    CExoString GetWeaponDischargeRow(int nWeapon);
    int GetWeaponDischargeShots(int nWeapon);
    int GetWeaponHitShots(int nWeapon);
    int GetWeaponDischargeTime(int nWeapon, int nDischarge);
    int GetWeaponDischargeHand(int nWeapon, int nHand);
    void SetCombatReactionTime(int nAttack, int nTime, int nReactionDelay);
    int CalculateMaxElementalDamage(CSWSObject* pObject, BOOL bOffHand);
    CGameEffect* CreateLinkedEffect(int nEffectType, int nEffectInteger,
                                    int nLinkedEffectType,
                                    int nLinkedEffectInteger);
    CGameEffect* CreateLinkedEffect(CGameEffect* pEffect, int nEffectType,
                                    int nEffectInteger);
    void ApplyOnHitStun(CSWSObject* pObject, int nDuration);
    void ApplyOnHitConfusion(CSWSObject* pObject, int nDuration);
    void ApplyOnHitFear(CSWSObject* pObject, int nDuration);
    void ApplyOnHitHold(CSWSObject* pObject, int nDuration);
    void ApplyOnHitSleep(CSWSObject* pObject, int nDuration);
    void ApplyOnHitSlow(CSWSObject* pObject, int nDuration);
    void ApplyOnHitPoison(CSWSObject* pObject, CSWItemProperty* pItemProperty);
    void ApplyOnHitAbilityDamage(CSWSObject* pObject,
                                 CSWItemProperty* pItemProperty);
    void ApplyOnHitSlayAlignmentGroup(CSWSObject* pObject,
                                      CSWItemProperty* pItemProperty);
    void ApplyOnHitSlayRacialGroup(CSWSObject* pObject,
                                   CSWItemProperty* pItemProperty);
    void ApplyOnHitInstantDeath(CSWSObject* pObject,
                                CSWItemProperty* pItemProperty);
    void ApplyOnHitKnockdown(CSWSObject* pObject,
                             CSWItemProperty* pItemProperty);
    Vector ResolveProjectileMissLocation(CSWSObject* pTarget);
    void ResolveRangedMiss(CSWSObject* pTarget);
    unsigned long CalculateProjectileTimeToTarget(const Vector& vTarget, BOOL bFast);
    void ResolveRangedHit(CSWSObject* pTarget);

    void ResolveRangedSpecialAttack(CSWSObject* pTarget, int nAttack);
    void ResolveRangedAnimations(CSWSObject* pTarget, int nAnimationLength,
                                 BOOL bForceReaction);
    void ResolveSafeProjectile(int nAttack, int nProjectileType,
                               BOOL bUseAttackResult, int nWeaponHand);
    void ResolvePostMeleeDamage(CSWSObject* pTarget);

    void SignalMeleeDamage(OBJECT_ID oidTarget, int nAttacks);

    void SignalDamage(BOOL bRanged, OBJECT_ID oidTarget);

    void SignalRangedDamage(OBJECT_ID oidTarget);
    void ResolveOnHitVisuals(CSWSObject* pTarget);
    void ResolveElementalDamage(CSWSObject* pTarget);

    void ResolveOnHitEffect(CSWSObject* pTarget, BOOL bOffHand, BOOL bCritical);

    enum { DEFAULT_ON_HIT_SAVE_DC = 20 };
    void ResolvePostRangedDamage(CSWSObject* pTarget);

    void ResolveAttackRoll(CSWSObject* pTarget, BOOL bUseAttackResult,
                           int nAttackResult);
    void ResolveSneakAttack(CSWSCreature* pTarget);
    int GetClientRangedAnimation(int nAttackType, BOOL bOverride, int nOption2);
    void ResolveMeleeSpecialAttack(int nAttack, int nAttacks,
                                   CSWSObject* pTarget, int nImpactTime,
                                   BOOL& bStateApplied);
    void ResolveDamage(CSWSObject* pTarget, BOOL bUseDamage, int nDamage);
    void ResolveMeleeAnimations(int nAttackNumber, int nTotalAttacks,
                                CSWSObject* pTarget, int nAnimationLength,
                                BOOL bTimeAnimation);
    void ResolveSituationalModifiers(CSWSCreature* pTarget);
    void ResolveDamageShields(CSWSCreature* pAttacker);
    int GetClientMeleeAnimation(OBJECT_ID oidTarget, unsigned short nAnimation,
                                int nAttackType, BOOL bUseAttackResult,
                                int nAttackResult);
    void ResolveMeleeAttack(CSWSObject* pTarget, int nAttacks, int nAnimation,
                            BOOL bUseAttackResult, int nAttackResult,
                            int nAttackRollResult, int nDamage);
    unsigned long AIActionAnimalEmpathy(CSWSObjectActionNode* pAction);
    unsigned long AIActionRest(CSWSObjectActionNode* pAction);
    unsigned long AIActionRandomWalk(CSWSObjectActionNode* pAction);
    unsigned long AIActionDisappear(CSWSObjectActionNode* pAction);
    unsigned long AIActionAppear(CSWSObjectActionNode* pAction);
    unsigned long AIActionAreaWait(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckMoveToObject(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckMoveToObjectRadius(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckMoveToPoint(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckMoveToPointRadius(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckMoveAwayFromLocation(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckMoveToFollowRadius(CSWSObjectActionNode* pAction);
    unsigned long AIActionPartyFollowLeader(CSWSObjectActionNode* pAction);
    unsigned long AIActionFollowOwner(CSWSObjectActionNode* pNode);
    unsigned long AIActionStanceTotalDefense(CSWSObjectActionNode* pNode);
    unsigned long AIActionStanceMeditative(CSWSObjectActionNode* pNode);
    void PossessCreature(OBJECT_ID oidCreature);
    void UnpossessCreature();


    enum { ENCOUNTER_CREATURE_DESTROY_DELAY = 5000 };
    unsigned long AIActionEncounterCreatureDestroySelf();
    unsigned long AIActionWaitForEndOfRound(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckForceFollowObject(CSWSObjectActionNode* pAction);
    unsigned long AIActionForceFollowObject(CSWSObjectActionNode* pAction);
    unsigned long AIActionCheckInterAreaPathfinding(CSWSObjectActionNode* pAction);
    unsigned long AIActionChangeFacingObject(CSWSObjectActionNode* pAction);
    unsigned long AIActionChangeFacingPoint(CSWSObjectActionNode* pAction);
    unsigned long AIActionOrientCamera(CSWSObjectActionNode* pAction);
    BOOL ForceMoveToPoint(CSWSForcedAction* pAction);
    unsigned long AIActionJumpToPoint(CSWSObjectActionNode* pAction);
    unsigned long AIActionJumpToObject(CSWSObjectActionNode* pAction);

    enum { JUMP_TO_OBJECT_SEARCH_RADIUS = 20 };
    unsigned long AIActionUnequipItem(CSWSObjectActionNode* pAction);
    unsigned long AIActionEquipItem(CSWSObjectActionNode* pAction);
    void SetDetectMode(unsigned char nDetectMode);
    void SetStealthMode(unsigned char nStealthMode, int nValue);
    void TerminateClientSidePath(int nPathType);
    void ComputeModifiedMovementRate();
    float ComputeTotalWalkDistance();
    float ComputeSpeedFactor(float fDistance, int nTime);
    int SetAttackResult(int nAttackResult);
    BOOL IsAttackSuccessful(int nAttackResult);
    BOOL IsAttackMiss(int nAttackResult);
    BOOL IsAttackParried(int nAttackResult);
    OBJECT_ID GetFirstAttacker();
    OBJECT_ID GetNextAttacker();
    void ClearAttackerList();
    BOOL IsDebilitated(BOOL bCheckMeditation = TRUE);
    BOOL IsInTotalDefense();
    void CancelAllCombatModes(int);
    void CreateNewAttackActions(BOOL bFindNewTarget, BOOL bCheckCleaveRange,
                                OBJECT_ID oidKilledCreature);
    OBJECT_ID GetNearestEnemy(float fRange, OBJECT_ID oidRelativeTo,
                                  OBJECT_ID oidExclude);
    BOOL AddAnimalEmpathyAction(OBJECT_ID oidTarget);
    BOOL AddTauntActions(OBJECT_ID oidTarget);

    OBJECT_ID GetAttemptedAttackTarget() { return m_oidAttemptedAttackTarget; }
    void SetAttemptedAttackTarget(OBJECT_ID oidTarget);
    OBJECT_ID GetAttemptedSpellTarget() { return m_oidAttemptedSpellTarget; }  // Xbox 0x00150C50
    BOOL GetDeadTemp()  // Xbox 0x0001B460
    {
        if (m_bInParty)
        {
            return GetCurrentHitPoints() <= 0;
        }
        return FALSE;
    }
    BOOL ApplyPoisonDamage(int nPoison, CGameEffect* pEffect, BOOL bLoadingModule, float fDamage);
    BOOL ApplyDiseasePayload(CGameEffect* pEffect, unsigned long nDay,
                             unsigned long nTime);
    BOOL GetIsCreatureBumpable(CSWSCreature* pCreature);

    void GetNearestObjects(float fHostileRange, float fRange,
                           CExoArrayList<OBJECT_ID>& aForward,
                           CExoArrayList<OBJECT_ID>& aNearest);
    BOOL CheckProficiencies(CSWSItem* pItem, unsigned long nSlot);
    BOOL CheckItemAlignmentRestrictions(CSWSItem* pItem);
    BOOL CheckItemClassRestrictions(CSWSItem* pItem);
    BOOL CheckItemRaceRestrictions(CSWSItem* pItem, BOOL bEnforceRace);
    BOOL CheckItemFeatRestrictions(CSWSItem* pItem);
    BOOL CheckItemGenderRestrictions(CSWSItem* pItem);
    BOOL CheckItemPCRestrictions(CSWSItem* pItem);
    BOOL CheckItemAttributeRestrictions(CSWSItem* pItem);
    BOOL CheckItemCNPCRestrictions(CSWSItem* pItem);
    BOOL CheckUseMagicDeviceSkill(CSWSItem* pItem, int nRestrictionType);
    BOOL RunEquip(OBJECT_ID oidItem, unsigned long nSlot, BOOL bInstant);
    BOOL RunUnequip(OBJECT_ID oidItem, OBJECT_ID oidTarget,
                    BOOL bMerge, CSWSItem** ppItem, BOOL bInstant,
                    BOOL bInstantSwitch = FALSE);
    BOOL RemoveItem(CSWSItem* pItem, BOOL bMerge, BOOL bDisplayFeedback,
                    CSWSItem** ppItem);
    unsigned char CanEquipMiscellaneous(CSWSItem* pItem, unsigned long* pnSlot,
                                        BOOL bCheckRestrictions, BOOL bFeedback);
    unsigned char CanEquipWeapon2(CSWSItem* pItem, unsigned long* pnSlot,
                                  BOOL bCheckRestrictions, BOOL bFeedback);
    unsigned char CanEquipWeapon(CSWSItem* pItem, unsigned long* pnSlot,
                                 BOOL bCheckRestrictions, BOOL bFeedback);
    unsigned long AIActionSurrenderToEnemies(CSWSObjectActionNode* pAction);
    void SurrenderToEnemies(BOOL bKeepOwnEffects);
    BOOL HasAction(unsigned long nAction);
    CSWSObjectActionNode* GetAction(unsigned long nAction);
    int GetNumInvited();
    void CleanInvitationLists();

    static const unsigned long INVITATION_OFFER_TIMEOUT = 30000;

    static const unsigned long INVITATION_IGNORE_TIMEOUT = 60000;


    static const unsigned long DISAPPEAR_ANIMATION_DURATION = 2000;

    static const unsigned long APPEAR_ANIMATION_DURATION = 2000;
    BOOL GetIsInInvitationsOffered(OBJECT_ID oidCreature);
    void RemoveFromInvitationsOffered(OBJECT_ID oidCreature);
    BOOL GetIsInInvitationsIgnored(OBJECT_ID oidCreature);

    BOOL GetInvitedToParty() { return m_bInvitedToParty; }


    BOOL GetPlayerCharacter() { return m_bPlayerCharacter; }
    void SetInvitedToParty(BOOL bInvited);
    void AddToInvitationsOffered(OBJECT_ID oidCreature);
    void AddToInvitationsIgnored(OBJECT_ID oidCreature);
    short GetMaxHitPoints(BOOL bBaseOnly = TRUE);
    short GetMaxForcePoints();
    void SetBroadcastedAOOTo(BOOL bBroadcastedAOO);
    BOOL GetUseMonkAbilities();
    BOOL IsSpellCastingAnimation(unsigned short nAnimation);
    BOOL UpdateSubareasOnJumpPosition(const Vector& vPosition,
                                      OBJECT_ID oidArea, BOOL bRunScripts);


    void AddToAreaOfEffectObjects(OBJECT_ID oidObject);
    BOOL HandleSubAreaStateChanges(CExoArrayList<OBJECT_ID>* pNewSubAreas,
                                   CExoArrayList<OBJECT_ID>* pOldSubAreas,
                                   BOOL bCheckTriggerType, BOOL bRunScripts);
    BOOL UpdateSubareasOnMoveTo(const Vector& vFrom, const Vector& vTo,
                                BOOL bUseIntersectList = FALSE,
                                CExoArrayList<OBJECT_ID>* pIntersectList = NULL,
                                BOOL bCheckTriggerType = FALSE);


    OBJECT_ID GetId() { return m_nId; }



    unsigned short m_nPathRetryCount;
    unsigned char m_bIgnoreCrePath;
    int m_nJoiningXP;


    enum ScriptIndex
    {
        SCRIPT_HEARTBEAT = 0,
        SCRIPT_ON_NOTICE = 1,
        SCRIPT_SPELL_AT = 2,
        SCRIPT_ATTACKED = 3,
        SCRIPT_DAMAGED = 4,
        SCRIPT_DISTURBED = 5,
        SCRIPT_END_ROUND = 6,
        SCRIPT_DIALOGUE = 7,

        SCRIPT_SPAWN = 8,
        SCRIPT_RESTED = 9,
        SCRIPT_DEATH = 10,
        SCRIPT_USER_DEFINED = 11,
        SCRIPT_ON_BLOCKED = 12,
        SCRIPT_END_DIALOGUE = 13,
        NUM_SCRIPTS = 14
    };
    CExoString m_sScripts[NUM_SCRIPTS];

    CExoString m_sScriptNames[NUM_SCRIPTS];
    OBJECT_ID m_oidDesiredArea;
    Vector m_vDesiredAreaLocation;


    BOOL m_bDesiredAreaUpdateComplete;


    CExoArrayList<OBJECT_ID> m_aLinkedAreaOfEffectObjects;
    CExoArrayList<OBJECT_ID> m_aInSubAreas;
    OBJECT_ID m_oidBlockingDoor;
    CPathfindInformation* m_pcPathfindInformation;
    BOOL m_bUpdateCombatInformation;

    int m_nCharacterSheetDisplayCount;

    BOOL m_bCreationScriptFired;
    unsigned long m_nLastHeartbeatScriptCalendarDay;
    unsigned long m_nLastHeartbeatScriptTimeOfDay;

    unsigned long m_nHeartbeatInterval;
    unsigned long m_nVisibilityInterval;
    unsigned long m_nLastVisibilityDay;
    unsigned long m_nLastVisibilityTime;
    int m_nLastDetectCheckDay;
    int m_nLastDetectCheckTime;
    OBJECT_ID m_oidLastMineDetected;
    unsigned long m_nLastMineCheckCalendarDay;
    unsigned long m_nLastMineCheckTimeOfDay;

    unsigned long m_nLastStealthCheckCalendarDay;
    unsigned long m_nLastStealthCheckTimeOfDay;


    unsigned long m_nExcitedStateTimer;
    unsigned long m_nLastVisibleCreaturesCheckCalendarDay;
    unsigned long m_nLastVisibleCreaturesCheckTimeOfDay;
    unsigned long m_nChecksVisibleList;
    unsigned long m_nChecksHeartbeat;
    unsigned long m_nMoveSpeedTimer;


    BOOL m_bExcludeFromPartyUpdate;
    unsigned long m_nLastActionQueueUpdateDay;
    unsigned long m_nLastActionQueueUpdateTimeOfDay;
    CSWActionNode m_pActionQueue[10];

    CSWSCreaturePartyFollowInfo* m_pFollowInfo;
    unsigned char m_nAmbientAnimationState;

    enum AmbientAnimationState
    {
        AMBIENT_STATE_NORMAL = 0,
        AMBIENT_STATE_STUN = 2, AMBIENT_STATE_DEAD_BACK = 3, AMBIENT_STATE_DEAD_FRONT = 4,
        AMBIENT_STATE_CHOKE = 5, AMBIENT_STATE_WHIRLWIND = 6, AMBIENT_STATE_HORRIFIED = 7,
        AMBIENT_STATE_DROID_STUN = 8, AMBIENT_STATE_FORCE_PUSH = 9, AMBIENT_STATE_10 = 10,
        AMBIENT_STATE_SLEEP = 11, AMBIENT_STATE_HOLD = 12,
        AMBIENT_STATE_FORCE_JUMP_TARGET = 13, AMBIENT_STATE_DEAD_PRONE = 14,
        AMBIENT_STATE_KNOCKDOWN = 15, AMBIENT_STATE_CRUSH = 16, AMBIENT_STATE_SIT_AND_MEDITATE = 17
    };

    CExoString m_sModelType;
    unsigned char m_nDetectMode;
    unsigned char m_nStealthMode;




    unsigned char m_nCombatMode;
    unsigned char m_nDesiredCombatMode;


    OBJECT_ID m_oidCounterSpellTarget;
    unsigned char m_nSilentMove;
    unsigned char m_bSilentMovePending;
    BOOL m_bResolveInitiative;
    BOOL m_bCombatState;

    BOOL GetCombatState() { return m_bCombatState; }


    int m_nCombatStateTimer;
    BOOL m_bCombatStateHeld;
    BOOL m_bPassiveAttackBehaviour;


    BOOL m_bHasArms;
    BOOL m_bHasLegs;


    int m_nDisarmable;
    BOOL GetDisarmable() { return m_nDisarmable; }
    int m_nCreatureSize;

    float m_fPreferredAttackDistance;
    float m_fWeaponScale;
    OBJECT_ID m_oidAttackTarget;
    OBJECT_ID m_oidAttemptedMovementTarget;
    OBJECT_ID m_oidAttemptedAttackTarget;




    OBJECT_ID m_oidAttemptedMoveToTarget;

    Vector m_vLastAttackPosition;
    OBJECT_ID m_oidGoingToBeAttackedBy;
    OBJECT_ID m_oidAttemptedSpellTarget;
    OBJECT_ID m_oidSpellTarget;
    int m_nAttackMovementTimer;
    int m_nInjuredAnimationTimer;
    BOOL m_bBroadcastedAOOTo;
    int m_nTimedAnimationRemaining;
    OBJECT_ID m_oidLastHostileTarget;
    int m_nAttackAction;
    int m_nLastAttackAction;
    int m_nCombatSpellId;
    int m_nLastForcePowerUsed;

    int m_nLastSpecialAttack;
    int m_nLastCombatFeatUsed;
    int m_nAttackResult;
    int m_nLastAttackResult;
    int m_nLastAttackType;
    int m_nLastForcePowerSuccessful;
    OBJECT_ID m_oidHealTarget;


    enum { EFFECT_STACK_COUNT = 108, EFFECT_BONUS_LIMIT = 108,
           EFFECT_ATTACK_LIMIT = 60, EFFECT_SAVING_THROW_LIMIT = 60,
           EFFECT_ABILITY_BONUS_LIMIT = 60, EFFECT_ABILITY_PENALTY_LIMIT = 90,
           EFFECT_SKILL_LIMIT = 90, EFFECT_SKILL_ALL = 255 };
    int m_nEffectBonus[EFFECT_STACK_COUNT];
    int m_nEffectPenalty[EFFECT_STACK_COUNT];
    int m_nEffectBonusSpell[EFFECT_STACK_COUNT];
    int m_nEffectPenaltySpell[EFFECT_STACK_COUNT];
    OBJECT_ID m_oidEffectBonusCreator[EFFECT_STACK_COUNT];
    OBJECT_ID m_oidEffectPenaltyCreator[EFFECT_STACK_COUNT];
    BOOL m_bSilent;
    BOOL m_bHasted;
    BOOL m_bSlowed;
    BOOL m_bAssuredHit;
    BOOL m_bAssuredDeflection;
    BOOL m_bHasAssuredDeflection;

    unsigned short m_nGuardStanceFeat;
    BOOL m_bTaunt;
    BOOL m_bForcedWalk;
    unsigned char m_nVisionType;
    unsigned char m_nState;
    unsigned long m_nEffectSpellId;


    CExoArrayList<CEffectIconObject*> m_lstEffectIcons;
    OBJECT_ID m_oidLastPerception;


    BOOL m_bLastPerceptionHeard;
    BOOL m_bLastPerceptionSeen;
    BOOL m_bLastPerceptionInaudible;
    BOOL m_bLastPerceptionVanished;
    float m_fPrimaryRange;
    float m_fSecondaryRange;

    unsigned char m_nHideCheckRoll;
    unsigned char m_nMoveSilentlyCheckRoll;
    unsigned char m_nSpotCheckRoll;
    unsigned char m_nListenCheckRoll;
    CExoArrayList<CSWVisibilityNode*> m_lstVisibilityList;
    OBJECT_ID m_oidInvitedBy;
    BOOL m_bInvitedToParty;
    unsigned long m_nInvitedToPartyDay;
    unsigned long m_nInvitedToPartyTimeOfDay;
    CExoArrayList<CSWSInvitationDetails>* m_pInvitationsOffered;
    CExoArrayList<CSWSInvitationDetails>* m_pInvitationsIgnored;
    OBJECT_ID m_oidLockOrientationToObject;
    int m_nQueuedAnimation;
    unsigned char m_nQueuedAnimationSlot;
    unsigned char m_bQueuedAnimationLooping;

    CExoArrayList<OBJECT_ID> m_lstCreatureRequests;
    OBJECT_ID m_oidLastSpellCastItem;
    BOOL m_bLastSpellUnReadied;


    BOOL m_bLastItemCastSpell;
    int m_nLastItemCastSpellLevel;
    BOOL GetLastItemCastSpell();
    BOOL m_bItemCastSpellBroadcastAOO;
    BOOL m_bPickPocketAnimationPlayed;
    BOOL m_bPickPocketTransferStarted;

    BOOL m_bHealAnimationPlayed;
    BOOL m_bMineActionStarted;

    BOOL m_bUnlockObjectAnimationPlayed;
    BOOL m_bLockAnimationPlayed;
    BOOL m_bDropAnimationPlayed;
    BOOL m_bPickUpItemAnimationPlayed;
    BOOL m_bUseObjectAnimationPlayed;
    int m_nRestStartDay;
    int m_nRestStartTime;
    int m_nRestHitPointsGained;
    int m_nRestForcePointsGained;
    BOOL m_bFacingAndAnimationDone;
    BOOL m_bDoorSaberAnimationPlayed;
    int m_nTotalDefenseStartDay;
    int m_nTotalDefenseStartTime;
    unsigned long m_anSkillCooldowns[8];


    CSWSCombatRound* GetCombatRound() { return m_pcCombatRound; }
    CSWSCombatRound* m_pcCombatRound;
    CSWSJournal* m_pJournal;
    unsigned long m_nGold;
    BOOL m_bPlayerCharacter;


    unsigned short m_nSoundSetFile;
    unsigned short GetSoundSetFile() { return m_nSoundSetFile; }

    unsigned char m_nBodyBag;


    BOOL m_bInTransit;
    int m_nPoisonState;

    BOOL GetPoisoned() { return m_nPoisonState; }
    void SetPoisoned(int nState, unsigned __int64 nEffectID)
    {
        m_nPoisonState = nState;
        m_nPoisonEffectID = nEffectID;
    }
    BOOL m_bDiseased;
    unsigned __int64 m_nPoisonEffectID;
    int m_nComponent;
    int m_nChemical;
    unsigned char m_nCurrentStance;
    int m_nCurrentForm;




    enum AIStateFlag
    {
        AI_STATE_CAN_MOVE = 0x0002,
        AI_STATE_CAN_USE_HANDS = 0x0004,
        AI_STATE_CAN_SPEAK = 0x0008,
        AI_STATE_CAN_ATTACK = 0x0080,


        AI_STATE_ALL = 0xFFFF,


        AI_STATE_CAN_USE_MIND = 0x0040
    };

    enum { AI_STATE_ALL_FLAGS = 0xFFFF };
    unsigned short m_nAIState;
    unsigned char m_nAIStateAction;
    OBJECT_ID m_oidAIStateActee;
    unsigned char m_nAIStateOutput;


    unsigned long m_nActivity;

    enum DialogStateMask { DIALOG_PAUSED = 4 };
    unsigned long m_nActivitiesLocked;
    BOOL m_bLightsaberThrow;
    float m_fMovementRateFactor;

    float m_fDriveModeMoveFactor;
    char m_nSpecialWalkAnimation;

    BOOL m_bDriveMode;

    BOOL m_bJumpedRecently;
    int m_nJumpTimer;

    CExoArrayList<unsigned long>* m_pCreatureList;
    OBJECT_ID m_oidEncounter;


    BOOL m_bAlreadyRemovedFromEncounter;

    CSWInventory* GetInventory() { return m_pInventory; }
    CSWInventory* m_pInventory;
    CItemRepository* m_pcItemRepository;



    unsigned short m_nInventoryIndex;
    unsigned short m_nInventoryContainerIndex;
    OBJECT_ID m_oidInventoryContainer;


    unsigned short GetInventoryIndex() { return m_nInventoryIndex; }
    void SetInventoryIndex(unsigned short nIndex) { m_nInventoryIndex = nIndex; }
    unsigned short GetInventoryContainerIndex() { return m_nInventoryContainerIndex; }
    void SetInventoryContainerIndex(unsigned short nIndex) { m_nInventoryContainerIndex = nIndex; }
    OBJECT_ID GetInventoryContainer() { return m_oidInventoryContainer; }
    void SetInventoryContainer(OBJECT_ID oidContainer) { m_oidInventoryContainer = oidContainer; }

    int m_nEquippedWeight;


    BOOL m_bLastPickupFailed;
    int m_nEncumbranceState;
    int GetEncumbranceState() { return m_nEncumbranceState; }
    BOOL m_bPMIsDisguised;
    unsigned short m_nPMAppearance;
    CSWSCreatureAppearanceInfo m_cAppearanceInfo;
    CSWSCreatureStats* m_pStats;
    int m_nLastAttackedDay;
    int m_nLastAttackedTime;
    CExoArrayList<OBJECT_ID>* m_pAttackerList;
    int m_nNextAttacker;
    BOOL m_bInParty;




    enum
    {
        ANIMATION_STATE_WALK = 1,
        ANIMATION_STATE_FORCE_PUSH = 4,
        ANIMATION_STATE_FORCE_JUMP = 5,
        ANIMATION_STATE_FORCE_JUMP_TARGET = 6, ANIMATION_STATE_HOLD = 7
    };
    int m_nAnimationState;



    float m_fForcedMovementDistance;
    float m_fForcedMovementHeight;
    BOOL m_bRun;
    int m_nRoomIndex;
    BOOL m_bBodyFuel;

    BOOL m_bVisibleListUpdatePending;

    int m_nAttackedPartyLeaderState;
    BOOL m_bLastInstantEquipLeft;
    BOOL m_bLastInstantEquipRight;
    int m_nUseItemTimer;


    float m_fLightsaberThrowRate;


    BOOL m_bForceEquipClothing;
    int m_nStealthModeValue;



    unsigned char m_nItemUseState;

    unsigned char GetItemUseState() { return m_nItemUseState; }

    BOOL m_bDisableInjuredAnim;
    int m_nPathBlockedCount;
    int m_nBonusForcePoints;
    int m_nAssignedPup;
    BOOL m_bIsPuppet;
    BOOL m_bPlayerCreated;
    BOOL m_bPreDialogPositionSaved;
    Vector m_vPreDialogPosition;
    Vector m_vPreDialogOrientation;
    void AddPazaakCard(CSWSItem* pItem);
    int RemovePazaakCard(CSWSItem* pItem);
    CSWCCreature* GetClientCreature();
    BOOL CanUseItem(CSWSItem* pItem, BOOL bIgnoreIdentifiedFlag, BOOL bCheckFullHealth = TRUE);

    static const int MAX_GOLD = 999999999;
    enum FeedbackMessage
    {


        FEEDBACK_SKILL_COOLDOWN = 1,



        FEEDBACK_OBJECT_ITEM_TEXT = 4,
        FEEDBACK_OBJECT_COUNT = 5,

        FEEDBACK_OBJECT_LOCKED = 13,
        FEEDBACK_ATTACK_LINE_OF_SIGHT_BLOCKED = 218,
        FEEDBACK_OBJECT_ALREADY_UNLOCKED = 14,
        FEEDBACK_OBJECT_KEY_REQUIRED = 15,



        FEEDBACK_INVITATION_EXPIRED = 43,
        FEEDBACK_OBJECT_ITEM_NOTICE = 47,


        FEEDBACK_ITEM_RECEIVED = 50,
        FEEDBACK_ITEM_LOST = 51,

        FEEDBACK_ITEM_LEVEL_RESTRICTION = 0x62,

        FEEDBACK_LEVEL_UP = 11,
        FEEDBACK_ITEM_ALIGNMENT_RESTRICTION = 0xCF,
        FEEDBACK_ITEM_CLASS_RESTRICTION = 0xD0,
        FEEDBACK_ITEM_RACE_RESTRICTION = 0xD1,
        FEEDBACK_ITEM_FEAT_RESTRICTION = 0x6B,

        FEEDBACK_DAMAGE_IMMUNITY = 62,
        FEEDBACK_DAMAGE_RESISTED = 63,
        FEEDBACK_DAMAGE_REDUCTION = 64,
        FEEDBACK_DAMAGE_RESISTANCE_REMAINING = 66,
        FEEDBACK_DAMAGE_REDUCTION_REMAINING = 67,



        FEEDBACK_OBJECT_COUNTER = 69,
        FEEDBACK_OBJECT_COUNTER_REMAINING = 70,
        FEEDBACK_COUNTER_PAIR = 71,
        FEEDBACK_ALIGNMENT_SHIFT = 108,
        FEEDBACK_ATTRIBUTE_REDUCED = 142,
        FEEDBACK_HEALED = 151,
        FEEDBACK_SCRIPT_REPORT = 160,
        FEEDBACK_ACTION_LIST_OVERFLOW = 161,
        FEEDBACK_EFFECT_LIST_OVERFLOW = 162,
        FEEDBACK_ACTION_LIST_ERASED = 164,
        FEEDBACK_EFFECT_LIST_ERASED = 165,
        FEEDBACK_EXPERIENCE_POINTS_GAINED = 182,
        FEEDBACK_EXPERIENCE_POINTS_LOST = 183,


        FEEDBACK_AC_NATURAL_BONUS_ACTIVE = 189,
        FEEDBACK_AC_ARMOUR_BONUS_ACTIVE = 190,
        FEEDBACK_AC_SHIELD_BONUS_ACTIVE = 191,
        FEEDBACK_AC_DEFLECTION_BONUS_ACTIVE = 192,
        FEEDBACK_CUSTOM_STRING = 204,
        FEEDBACK_FORCE_POWER_NAME = 222,
        FEEDBACK_FORCE_POINTS_REGAINED = 228,


        FEEDBACK_WEAPON_INEFFECTIVE = 117,


        FEEDBACK_FLOATY_DATA = 93,


        FEEDBACK_FLOATY_STRING = 94,

        FEEDBACK_ENTANGLE_IMMUNITY = 144,


        FEEDBACK_MIND_SPELLS_IMMUNITY = 132,
        FEEDBACK_POISON_IMMUNITY = 133,
        FEEDBACK_SNEAK_ATTACK_IMMUNITY = 134,
        FEEDBACK_DISEASE_IMMUNITY = 125,
        FEEDBACK_FEAR_IMMUNITY = 128,
        FEEDBACK_PARALYSIS_IMMUNITY = 130,
        FEEDBACK_BLINDNESS_IMMUNITY = 139,
        FEEDBACK_DEAFNESS_IMMUNITY = 140,
        FEEDBACK_SLOW_IMMUNITY = 146,
        FEEDBACK_SILENCE_IMMUNITY = 145,
        FEEDBACK_STUN_IMMUNITY = 138,
        FEEDBACK_SLEEP_IMMUNITY = 135,
        FEEDBACK_CONFUSED_IMMUNITY = 137,

        FEEDBACK_HORRIFIED_IMMUNITY = 227,
        FEEDBACK_CURSED_IMMUNITY = 141,
        FEEDBACK_DAZED_IMMUNITY = 136,
        FEEDBACK_KNOCKDOWN_IMMUNITY = 129,
        FEEDBACK_NEGATIVE_LEVEL_IMMUNITY = 131,
        FEEDBACK_CRITICAL_HITS_IMMUNITY = 126,
        FEEDBACK_DEATH_IMMUNITY = 127,
        FEEDBACK_SPELL_IMMUNITY = 0x44,
        FEEDBACK_GOLD_ADDED = 0x94,
        FEEDBACK_GOLD_REMOVED = 0x95,

        FEEDBACK_CANNOT_DROP_ARMOUR_IN_COMBAT = 0xC2,
        FEEDBACK_CANNOT_UNEQUIP_ARMOUR_IN_COMBAT = 0xC2,
        FEEDBACK_CANNOT_ATTACK_FRIEND = 0xBB,

        FEEDBACK_COMBAT_MODE_WEAPON_INVALID = 188,

        FEEDBACK_CANNOT_STEALTH_IN_COMBAT = 60,


        FEEDBACK_AI_UPDATE_TIME_OVERFLOW = 163,

        FEEDBACK_ON_HIT_ABILITY_DAMAGE = 142,

        FEEDBACK_CANNOT_MOVE = 7,



        FEEDBACK_CANNOT_USE_SKILL = 0,
        FEEDBACK_SKILL_ANIMALEMPATHY_VALID_TARGETS = 2,
        FEEDBACK_SKILL_TAUNT_VALID_TARGETS = 3,
        FEEDBACK_TARGET_MUST_BE_AWARE = 6,
        FEEDBACK_WEIGHT_TOO_ENCUMBERED_TO_RUN = 8,
        FEEDBACK_WEIGHT_TOO_ENCUMBERED_WALK_SLOW = 9,
        FEEDBACK_INVENTORY_FULL = 12,
        FEEDBACK_KEY_USED = 16,
        FEEDBACK_REST_EXCITED_CANT_REST = 17,
        FEEDBACK_REST_BEGINNING_REST = 18,
        FEEDBACK_REST_FINISHED_REST = 19,
        FEEDBACK_REST_CANCEL_REST = 20,
        FEEDBACK_TARGET_NOT_VISIBLE = 21,
        FEEDBACK_CAST_CANT_CAST = 22,
        FEEDBACK_ITEM_NO_USES = 23,
        FEEDBACK_PARTY_LEADER_CHANGED = 31,
        FEEDBACK_PARTY_MEMBER_KICKED = 32,
        FEEDBACK_PARTY_KICKED_YOU = 33,
        FEEDBACK_PARTY_ALREADY_CONSIDERING = 34,
        FEEDBACK_PARTY_ALREADY_INVOLVED = 35,
        FEEDBACK_PARTY_SENT_INVITATION = 36,
        FEEDBACK_PARTY_RECEIVED_INVITATION = 37,
        FEEDBACK_PARTY_MEMBER_JOINED = 38,
        FEEDBACK_PARTY_INVITATION_IGNORED = 39,
        FEEDBACK_PARTY_YOU_IGNORED_INVITATION = 40,
        FEEDBACK_PARTY_INVITATION_REJECTED = 41,
        FEEDBACK_PARTY_YOU_REJECTED_INVITATION = 42,
        FEEDBACK_PARTY_MEMBER_LEFT = 44,
        FEEDBACK_PARTY_YOU_LEFT = 45,
        FEEDBACK_SKILL_PICKPOCKET_ATTEMPTING_TO_STEAL = 46,
        FEEDBACK_SKILL_PICKPOCKET_STOLE_GOLD_TARGET = 48,
        FEEDBACK_CAST_CNTRSPELL_TARGET_LOST_TARGET = 52,
        FEEDBACK_REST_NOT_ALLOWED_IN_AREA = 54,
        FEEDBACK_HEAL_NO_AFFLICTION = 55,
        FEEDBACK_HEAL_ALREADY_FULL = 56,
        FEEDBACK_SKILL_PICKPOCKET_TARGET_BROKE = 57,
        FEEDBACK_DIALOG_TARGET_TOO_FAR = 58,
        FEEDBACK_DIALOG_TARGET_BUSY = 59,
        FEEDBACK_CAST_ARCANE_SPELL_FAILURE = 61,
        FEEDBACK_CAST_ENTANGLE_CONCENTRATION_FAILURE = 65,
        FEEDBACK_CAST_SPELL_INTERRUPTED = 72,
        FEEDBACK_CHARACTER_INTRANSIT = 74,
        FEEDBACK_CHARACTER_OUTTRANSIT = 75,
        FEEDBACK_EQUIP_UNIDENTIFIED = 76,
        FEEDBACK_EQUIP_MONK_ABILITIES = 77,
        FEEDBACK_LEARN_SCROLL_NOT_SCROLL = 78,
        FEEDBACK_LEARN_SCROLL_CANT_LEARN_CLASS = 79,
        FEEDBACK_LEARN_SCROLL_CANT_LEARN_LEVEL = 80,
        FEEDBACK_LEARN_SCROLL_CANT_LEARN_ABILITY = 81,
        FEEDBACK_INVENTORY_ITEM_DROPPED = 96,
        FEEDBACK_ITEM_USE_UNIDENTIFIED = 97,
        FEEDBACK_CANNOT_SELL_PLOT_ITEM = 99,
        FEEDBACK_CANNOT_SELL_CONTAINER = 100,
        FEEDBACK_CANNOT_SELL_ITEM = 101,
        FEEDBACK_NOT_ENOUGH_GOLD = 102,
        FEEDBACK_TRANSACTION_SUCCEEDED = 103,
        FEEDBACK_CHAT_TELL_PLAYER_NOT_FOUND = 106,
        FEEDBACK_CAST_CNTRSPELL_TARGET_ARCANE_SPELL_FAILURE = 118,
        FEEDBACK_ITEM_PROFICIENCY_REQUIRED = 119,
        FEEDBACK_EQUIP_WEAPON_TOO_LARGE = 120,
        FEEDBACK_WEAPON_EQUIPPED_ONE_HANDED = 121,
        FEEDBACK_WEAPON_EQUIPPED_TWO_HANDED = 122,
        FEEDBACK_EQUIPPED_ITEM_SWAPPED = 123,
        FEEDBACK_EQUIP_ONE_CHAIN_WEAPON = 124,
        FEEDBACK_EXPERIENCE_POINTS_RECEIVED = 143,
        FEEDBACK_CAST_CNTRSPELL_TARGET_ENTANGLE_CONCENTRATION_FAILURE = 147,
        FEEDBACK_SKILL_PICKPOCKET_ATTEMPT_DETECTED = 150,
        FEEDBACK_CONVERSATION_IN_COMBAT = 152,
        FEEDBACK_REST_NOT_ALLOWED_ENEMIES = 186,
        FEEDBACK_CANNOT_EQUIP_ARMOUR_IN_COMBAT = 193,
        FEEDBACK_PARTY_CANNOT_LEAVE_THE_ONE_PARTY = 196,
        FEEDBACK_PARTY_CANNOT_KICK_FROM_THE_ONE_PARTY = 197,
        FEEDBACK_FEAT_USES_EXHAUSTED = 199,
        FEEDBACK_EQUIP_RANGER_ABILITIES = 200,
        FEEDBACK_GUI_ONLY_PARTY_LEADER_MAY_CLICK = 201,
        FEEDBACK_PARTY_YOU_INVITED_NON_SINGLETON = 202,
        FEEDBACK_PAUSED = 205,
        FEEDBACK_UNPAUSED = 206,
        FEEDBACK_CAST_USE_HANDS = 210,
        FEEDBACK_CAST_USE_MOUTH = 211,
        FEEDBACK_CONTAINER_FULL = 212,
        FEEDBACK_REST_CANT_UNDER_THIS_EFFECT = 213,
        FEEDBACK_REST_YOU_MAY_NOT_AT_THIS_TIME = 214,
        FEEDBACK_GUI_CHAR_EXPORT_REQUEST_SENT = 215,
        FEEDBACK_LEARN_SCROLL_CANT_LEARN_OPPOSITION = 219,
        FEEDBACK_LEARN_SCROLL_CANT_LEARN_POSSESS = 220,
        FEEDBACK_LEARN_SCROLL_CANT_LEARN_KNOWN = 221,
        FEEDBACK_SKILL_TAUNT_TARGET_IMMUNE = 223,
        FEEDBACK_LEARN_SCROLL_CANT_LEARN_DIVINE = 224,
        FEEDBACK_SAVE_GAME_STARTED = 225,
        FEEDBACK_SAVE_GAME_FINISHED = 226,
        FEEDBACK_ITEM_GENDER_RESTRICTION = 229,
        FEEDBACK_ITEM_PC_RESTRICTION = 230,
        FEEDBACK_DROID_CONFUSED_IMMUNITY = 231,
        FEEDBACK_ITEM_ATTRIBUTE_RESTRICTION = 232,
        FEEDBACK_COMPONENTS_ADDED = 233,
        FEEDBACK_CHEMICALS_ADDED = 234,
        FEEDBACK_ITEM_CNPC_RESTRICTION = 235,
    };

    int GetGold();
    int GetComponent();
    void SetComponent(int nComponent);
    int GetChemical();
    void SetChemical(int nChemical);

    enum
    {
        VOICE_CHAT_PICK_LOCK = 23, VOICE_CHAT_PICK_LOCK_FAILED = 24,
        VOICE_CHAT_PICK_LOCK_SUCCESS = 25,
        GUI_TIMING_UNLOCK_OBJECT = 7, GUI_TIMING_LOCK = 8,
        UNLOCK_OBJECT_DURATION = 1500, LOCK_ACTION_TIME_MS = 1500,
        UNLOCK_OBJECT_IMPOSSIBLE_DC = 60, ATTACK_MOVEMENT_TIMEOUT = 3000
    };
    enum
    {
        GUI_TIMING_DOOR_SABER = 9, DOOR_SABER_DURATION = 2000,
        ANIMATION_DOOR_SABER = 10429
    };
    void SetGold(int nGold);
    BOOL DecrementSpellReadyCount(unsigned long nSpell, unsigned char nClass,
                                  unsigned char nSpellLevel,
                                  unsigned char nMetamagic,
                                  unsigned char nSpellLikeClass = 0xFF);
    int GetTotalACEffectBonus();


    int GetEffectIconCount() { return m_lstEffectIcons.num; }
    void SendFeedbackMessage(unsigned short nMessage,
                             CSWCCMessageData* pMessageData);
    void DisplayFloatyDataToSelf(STRREF nData);


    enum { ACTIVITY_INDEX_USE_OBJECT = 4 };
    void SetActivity(int nActivity, BOOL bValue, int nStealthModeValue);
    void ReadScriptsFromGff(CResGFF* pRes, CResStruct* pStruct);
    void ReadItemsFromGff(CResGFF* pRes, CResStruct* pStruct,
                         BOOL bReadObjectIds, BOOL bLoadInventory, BOOL bLoadFromTemplate);
    void PostProcess();

    void SetOriginalFactionId(int nFactionId)
    {
        GetStats()->m_nOriginalFactionId = nFactionId;
    }

    virtual void BroadcastFloatyData(CSWCCMessageData* pMessageData);
    void BroadcastSkillData(CSWCCMessageData* pMessageData);
    void BroadcastPoisoned(CSWCCMessageData* pMessageData);

    enum PoisonBroadcastRangeLimit { POISON_BROADCAST_RANGE_SQUARED = 900 };



    enum FloatyDataRangeLimit { FLOATY_DATA_RANGE_SQUARED = 900 };

    enum VoiceChatRangeLimit { VOICE_CHAT_RANGE_SQUARED = 900 };
    enum { VOICE_CHAT_DEATH = 16 };
    void UpdateActionQueue();


    enum BattleCryLimits
    {
        BATTLE_CRY_RANGE_SQUARED = 900,
        BATTLE_CRY_COUNT = 5
    };


    enum BattleCryVoice
    {
        BATTLE_CRY_VOICE_1 = 1,
        BATTLE_CRY_VOICE_2 = 2,
        BATTLE_CRY_VOICE_3 = 3,
        BATTLE_CRY_VOICE_4 = 4,
        BATTLE_CRY_VOICE_5 = 5
    };
    void BroadcastBattleCry();
    void BroadcastVoiceChat(unsigned char nVoiceChat);

    enum { VOICE_CHAT_CRITICAL_HIT = 17 };
    BOOL SaveCreature(CResGFF* pRes, CResStruct* pStruct);
    void SaveFollowInfo(CResGFF* pRes, CResStruct* pStruct);



    BOOL GetInParty() { return m_bInParty; }
    int GetForm() { return m_nCurrentForm; }
    void SetInParty(BOOL bInParty, BOOL bUpdateAI);
    BOOL LoadCreature(CResGFF* pRes, CResStruct* pStruct, BOOL bIsSaveGame);
    BOOL LoadFromTemplate(const CResRef& cResRef, BOOL bLoadFromTemplate);
    BOOL ResolveInitiative();
    void AddToArea(CSWSArea* pArea, float fX, float fY, float fZ, BOOL bLoadingGame = FALSE,
                   BOOL bUpdateSubAreas = TRUE);
    void ReceiveExperience(int nExperience);
    BOOL EquipMostEffectiveArmor();
    BOOL EquipMostDamagingRangedWeapon(OBJECT_ID oidTarget);
    BOOL EquipMostDamagingMeleeWeapon(OBJECT_ID oidTarget, BOOL bOffHand,
                                      BOOL bRecursive = FALSE);
    float DesiredAttackRange(OBJECT_ID oidTarget, BOOL bBaseValue = FALSE);
    float MaxAttackRange(OBJECT_ID oidTarget, BOOL bBaseValue = FALSE,
                         BOOL bPassiveRange = FALSE);
    float MaxCleaveRange(OBJECT_ID oidTarget, BOOL bBaseValue,
                         BOOL bPassiveRange);
    void ForceEquipClothing();
    void UnsummonMyself();

    BOOL GetIsWeaponEffective(OBJECT_ID oidTarget, BOOL bOffHand);
    BOOL UseLoreOnItem(OBJECT_ID oidItem);
    BOOL LearnScroll(OBJECT_ID oidItem);

    unsigned char SavingThrowRoll(unsigned char nSaveType, unsigned short nDC,
                                  unsigned char nSaveVsType = 0,
                                  OBJECT_ID oidSaveVersus = OBJECT_INVALID,
                                  BOOL bSendFeedback = TRUE, unsigned short nFeat = 0, BOOL bFromCombat = FALSE);
#ifdef _XBOX
    BOOL AddEquipItemActions(CSWSItem* pItem, unsigned long nSlot, BOOL bAddToFront,
                             BOOL bIgnoreCombatRound, int nEquipFlags, int nAttackFlags,
                             BOOL bSkipInventoryCheck);
#else
    BOOL AddEquipItemActions(CSWSItem* pItem, unsigned long nSlot, BOOL bAddToFront,
                             BOOL bIgnoreCombatRound, int nEquipFlags, int nAttackFlags, BOOL bSkipReplace,
                             BOOL bSkipInventoryCheck = FALSE);
#endif
    void ProcessPendingCombatActions();
    BOOL ReplaceEquipItemActions(CSWSItem* pItem, unsigned long nSlot,
                               BOOL bInstant, int nEquipFlags);
    BOOL AddUnequipActions(CSWSItem* pItem, OBJECT_ID oidRepository, BOOL bFront,
                           BOOL bInstant, int nFlags, BOOL bInstantSwitch = FALSE,
                           BOOL bMerge = FALSE);
    void AddGold(int nGold, BOOL bFeedback = TRUE);
    void AddComponent(int nComponent, BOOL bFeedback);
    void AddChemical(int nChemical, BOOL bFeedback);
    void RemoveGold(int nGold, BOOL bFeedback = TRUE);
    void CancelGoldTransfer(OBJECT_ID oidGold);


    void UpdateAppearanceForEquippedItems();
    BOOL RequestBuy(OBJECT_ID oidItem, OBJECT_ID oidStore);
    BOOL RequestSell(OBJECT_ID oidItem, OBJECT_ID oidStore);
    void CutWaypointPath();
    void SetInTransit(BOOL bInTransit);
    int AddCutsceneAttackActions(OBJECT_ID oidTarget, int nAnimation, int nAttackResult,
                                 int nDamage);
    int AddCutsceneMoveActions(OBJECT_ID oidTarget, const Vector& vTarget,
                               BOOL bRun);
    void CancelCombat(BOOL bNotify);
    int GetTurnResistanceHD();
    BOOL AddAttackActions(OBJECT_ID oidTarget, unsigned short nSpecialAttack, int nAttackFlags,
                          BOOL bPassive, BOOL bClearActions, BOOL bAddToFront, BOOL bQueueAction, int nActionType,
                          int nAnimation, int nAnimationTime, int nAttacks, BOOL bUseAttackResult,
                          int nAttackResult, int nAttackRollResult, int nDamage);
    BOOL AddStanceActions(int nStance, OBJECT_ID oidTarget, int nAttackFlags,
                          BOOL bClearActions, BOOL bAddToFront, BOOL bQueueAction);
    void AdjustReputation(int nFaction, int nAdjustment);
    int GetStandardFactionReputation(int nStandardFaction);
    void SetStandardFactionReputation(int nStandardFaction, int nReputation);
    void SetFormation(OBJECT_ID oidLeader, int nFormation, int nPosition);
    BOOL GetUserActionsPending();

    BOOL GetBlind();
    BOOL Disguise(int nAppearance, CGameEffect* pEffect, BOOL bKeepPosition,
                  BOOL bPermanent = FALSE);
    int UnDisguise(CGameEffect* pEffect);
    void UpdatePersonalSpace();
    void UpdateAppearanceDependantInfo(BOOL bUpdateModel);
    void BroadcastStealthDetectionData(CSWCCMessageData* pMessageData);
    void BroadcastMineDetectionData(CSWCCMessageData* pMessageData);
    float GetWalkRate();
    float GetRunRate();
    void RemovePureGoodPowers();
    void RemovePureEvilPowers();
    void AddPureGoodPowers();
    void AddPureEvilPowers();
    CResRef GetPortraitBasedOnAlignment();
    void RemoveMindTrickEffects();
    BOOL HasEffect(int nEffectType);
    void RemoveCombatInvisibilityEffects();
    int GetForceItemMask();
    void InstantUseItem(OBJECT_ID oidItem);
    void AutoCloseGUIPanels(BOOL bForce = TRUE);
    void SetAmbientAnimationState(unsigned char nState);
    BOOL GetInvisible(CSWSObject* pObject);
    void MergeItem(CSWSItem* pItem, CSWSItem* pMergeItem);
    BOOL ValidNearestObjectType(CGameObject* pObject, BOOL& bHostile);
    void DoDamage(int nDamage, BOOL bSuppressFeedback);
    void BroadcastSpellCast(unsigned long nSpell, int nCastResult,
                            unsigned char nClass, unsigned short nFeat,
                            OBJECT_ID oidTarget);
    float GetSpotCheckDistance();
    float GetListenCheckDistance();
    void ComputeArmourClass(CSWSItem* pItem, BOOL bEquipping = FALSE, BOOL bLoading = FALSE);
    BOOL UseFeat(unsigned short nFeat, unsigned short nAction,
                 OBJECT_ID oidTarget, OBJECT_ID oidArea);
    BOOL UseSkill(unsigned char nSkill, unsigned char nSubSkill,
                  OBJECT_ID oidTarget, const Vector& vTarget,
                  OBJECT_ID oidArea, OBJECT_ID oidItemUsed = OBJECT_INVALID,
                  int nActivePropertyIndex = 0);
    int CalculateSpellSaveDC(int nSpellId);
    unsigned char GetDetectMode();
    unsigned char GetStealthMode();
    void BroadcastSavingThrowData(CSWCCMessageData* pMessageData);
    BOOL GetCurrentlyFollowingLeader();
    BOOL RangeWeaponEquipped();
    void StartGuiTimingBar(unsigned long nTime, unsigned char nType);
    void StopGuiTimingBar();
    enum { REST_CANCEL_ACTION = 20 };
    void CancelRest(unsigned short nFeedback);
    void Rest(BOOL bRestingWithMaster);
    void RemoveSleepEffects();
    void RemoveBadEffects();
    void OnEndDialog(CSWSObject* pObject);
    void SetPreDialogPosition(Vector vPosition);
    void SetPreDialogOrientation(Vector vOrientation);
    void GetSpikeDetails(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                         unsigned char nSpikeType);
    void SetLastInstantEquip(unsigned long nSlot, BOOL bLastInstant);
    BOOL AddHealActions(OBJECT_ID oidTarget, OBJECT_ID oidItem,
                        int nItemProperty = 0);
    int GetPauseReadyAnimation();
    void UpdateCombatRoundTimer();
    BOOL ResetCombatAnimations(int nElapsedTime);
    BOOL ReplaceUnequipItemActions(CSWSItem* pItem, OBJECT_ID oidTargetRepository,
                                   BOOL bUseActionQueue, int nFlags);
    void BroadcastDamageDataToParty(CSWCCMessageData* pMessageData, BOOL bHealing);

    enum DamageBroadcastRangeLimit { DAMAGE_BROADCAST_RANGE_SQUARED = 900 };
    OBJECT_ID GetLockOrientationToObject()  // PC 0x0051A2F0 GOG 0x0051A350 Xbox 0x0018EF00
    {
        return m_oidLockOrientationToObject;
    }
    CResRef GetDialogResref()  // PC 0x0051A300 GOG 0x0051A360 Xbox 0x0018EF10
    {
        if (m_pStats == NULL)
        {
            return CResRef("");
        }
        return m_pStats->m_cConversation;
    }
    BOOL GetDialogInterruptable()  // PC 0x0051A350 GOG 0x0051A3B0 Xbox 0x0018EF60
    {
        if (m_pStats == NULL)
        {
            return FALSE;
        }
        return m_pStats->m_bInterruptable;
    }
    unsigned char GetGender()  // PC 0x0051A360 GOG 0x0051A3C0 Xbox 0x0018EF70
    {
        if (m_pStats == NULL)
        {
            return ((CSWSObject*)this)->CSWSObject::GetGender();
        }
        return m_pStats->m_nGender;
    }
    CExoLocString& GetFirstName()  // PC 0x0051A380 GOG 0x0051A3E0 Xbox 0x0018EF90
    {
        if (m_pStats == NULL)
        {
            return m_locLastName;
        }
        return m_pStats->m_lsFirstName;
    }
    CExoLocString& GetLastName()  // PC 0x0051A3A0 GOG 0x0051A400 Xbox 0x0018EFB0
    {
        if (m_pStats == NULL)
        {
            return m_locLastName;
        }
        return m_pStats->m_lsLastName;
    }
    unsigned long GetEffectSpellId()  // PC 0x0051A3C0 GOG 0x0051A420 Xbox 0x0018EFD0
    {
        return m_nEffectSpellId;
    }
    void SetEffectSpellId(unsigned long nSpellId)  // PC 0x0051A3D0 GOG 0x0051A430 Xbox 0x0018EFE0
    {
        m_nEffectSpellId = nSpellId;
    }
    CResRef GetPortrait()  // PC 0x0051A3E0 GOG 0x0051A440 Xbox 0x0018EFF0
    {
        if (m_pStats != NULL)
        {
            return m_pStats->m_cPortrait;
        }
        return CResRef("");
    }
    void SetPortrait(const CResRef& cResRef)  // PC 0x0051A430 GOG 0x0051A490 Xbox 0x0018F040
    {
        if (m_pStats != NULL)
        {
            m_pStats->m_cPortrait = CResRef(cResRef);
        }
    }
    BOOL GetDead()  // PC 0x0051A480 GOG 0x0051A4E0 Xbox 0x0018F090
    {
        if (GetInParty())
        {
            return FALSE;
        }
        return CSWSObject::GetDead();
    }
    BOOL UnequipItem(CSWSItem* pItem);
    BOOL ToggleMode(unsigned char nMode);
    int ComputeTotalWeightCarried();

    enum ModeToggle
    {
        MODE_STEALTH = 1,


        MODE_PARRY = 2,
        MODE_POWER_ATTACK = 3,
        MODE_IMPROVED_POWER_ATTACK = 4,
        MODE_COUNTERSPELL = 5,
        MODE_FLURRY_OF_BLOWS = 6,
        MODE_RAPID_SHOT = 7
    };

    enum EquipItemResult { EQUIP_ITEM_OK = 1, EQUIP_ITEM_REPLACE = 2,
                           EQUIP_ITEM_REPLACE_HANDS = 3, EQUIP_ITEM_REPLACE_HANDS2 = 4 };
    unsigned char CanEquipItem(CSWSItem* pItem, unsigned long* pnSlot,
                              BOOL bCheckRestrictions, BOOL bLoading, BOOL bFeedback);
    BOOL EquipItem(unsigned long nSlot, CSWSItem* pItem,
                   BOOL bApplyProperties, BOOL bLoading, BOOL bInstant);
    int LoadFollowInfo(CResGFF* pResGFF, CResStruct* pResStruct);
    BOOL DoListenDetection(CSWSCreature* pCreature, BOOL bInvisible);
    BOOL DoSpotDetection(CSWSCreature* pCreature, BOOL bInvisible);
    BOOL DoStealthDetection(CSWSCreature* pCreature, BOOL bCheckSpot,
                            BOOL* pbSpotDetected = NULL, BOOL* pbListenDetected = NULL,
                            BOOL bInvisible = FALSE);
    void UpdatePureGoodEvilPowers();

    BOOL ResolveRangedMissToParry(CSWSObject* pTarget, BOOL bCheckWeapon,
                                  int nWeaponHand);
    void ResolveRangedAttack(CSWSObject* pTarget, int nAttacks, int nAnimation, BOOL bUseAttackResult,
                             int nAttackResult, int nAttackRollResult, int nDamage);
    void ResolveAttack(OBJECT_ID oidTarget, int nAttacks, int nAnimation, BOOL bUseAttackResult,
                       int nAttackResult, int nAttackRollResult, int nDamage);

public:

    void SetHealAnimationPlayed(BOOL bHealAnimationPlayed)
    {
        m_bHealAnimationPlayed = bHealAnimationPlayed;
    }
    BOOL GetHealAnimationPlayed()
    {
        return m_bHealAnimationPlayed;
    }
    unsigned char GetAIStateAction()
    {
        return m_nAIStateAction;
    }
    void SetDisarmable(BOOL bDisarmable)
    {
        m_nDisarmable = bDisarmable;
    }
    int GetCombatMode()
    {
        return m_nCombatMode;
    }
    unsigned char GetDesiredCombatMode()
    {
        return m_nDesiredCombatMode;
    }
    void SetDesiredCombatMode(unsigned char nDesiredCombatMode)
    {
        m_nDesiredCombatMode = nDesiredCombatMode;
    }
    void SetHasArms(BOOL bHasArms)
    {
        m_bHasArms = bHasArms;
    }
    BOOL GetHasArms()
    {
        return m_bHasArms;
    }
    void SetHasLegs(BOOL bHasLegs)
    {
        m_bHasLegs = bHasLegs;
    }
    BOOL GetHasLegs()
    {
        return m_bHasLegs;
    }
    void SetCreatureSize(int nCreatureSize)
    {
        m_nCreatureSize = nCreatureSize;
    }
    int GetCreatureSize()
    {
        return m_nCreatureSize;
    }
    void SetModelType(const CExoString& sModelType)
    {
        m_sModelType = sModelType;
    }
    CExoString GetModelType()
    {
        return m_sModelType;
    }
    void SetWeaponScale(float nWeaponScale)
    {
        m_fWeaponScale = nWeaponScale;
    }
    float GetWeaponScale()
    {
        return m_fWeaponScale;
    }
    void SetPreferredAttackDistance(float nPreferredAttackDistance)
    {
        m_fPreferredAttackDistance = nPreferredAttackDistance;
    }
    float GetPreferredAttackDistance()
    {
        return m_fPreferredAttackDistance;
    }
    CExoArrayList<OBJECT_ID>* GetAreaOfEffectObjects()
    {
        return &m_aLinkedAreaOfEffectObjects;
    }
    CExoArrayList<CEffectIconObject*>* GetEffectIcons()
    {
        return &m_lstEffectIcons;
    }
    void SetHasted(BOOL bHasted)
    {
        m_bHasted = bHasted;
    }
    BOOL GetHasted()
    {
        return m_bHasted;
    }
    void SetSlowed(BOOL bSlowed)
    {
        m_bSlowed = bSlowed;
    }
    BOOL GetSlowed()
    {
        return m_bSlowed;
    }
    int GetCombatStateTimer()
    {
        return m_nCombatStateTimer;
    }
    void SetCounterSpellTarget(OBJECT_ID nCounterSpellTarget)
    {
        m_oidCounterSpellTarget = nCounterSpellTarget;
    }
    OBJECT_ID GetCounterSpellTarget()
    {
        return m_oidCounterSpellTarget;
    }
    unsigned char GetAmbientAnimationState()
    {
        return m_nAmbientAnimationState;
    }
    CExoArrayList<CSWVisibilityNode*>* GetVisibilityList()
    {
        return &m_lstVisibilityList;
    }
    void SetEncumbranceState(int nEncumbranceState)
    {
        m_nEncumbranceState = nEncumbranceState;
    }
    OBJECT_ID GetLastPerceived()
    {
        return m_oidLastPerception;
    }
    void SetLastPerceived(OBJECT_ID nLastPerceived)
    {
        m_oidLastPerception = nLastPerceived;
    }
    BOOL GetLastPerceptionHeard()
    {
        return m_bLastPerceptionHeard;
    }
    void SetLastPerceptionHeard(BOOL bLastPerceptionHeard)
    {
        m_bLastPerceptionHeard = bLastPerceptionHeard;
    }
    BOOL GetLastPerceptionSeen()
    {
        return m_bLastPerceptionSeen;
    }
    void SetLastPerceptionSeen(BOOL bLastPerceptionSeen)
    {
        m_bLastPerceptionSeen = bLastPerceptionSeen;
    }
    BOOL GetLastPerceptionInaudible()
    {
        return m_bLastPerceptionInaudible;
    }
    void SetLastPerceptionInaudible(BOOL bLastPerceptionInaudible)
    {
        m_bLastPerceptionInaudible = bLastPerceptionInaudible;
    }
    BOOL GetLastPerceptionVanished()
    {
        return m_bLastPerceptionVanished;
    }
    void SetLastPerceptionVanished(BOOL bLastPerceptionVanished)
    {
        m_bLastPerceptionVanished = bLastPerceptionVanished;
    }
    OBJECT_ID GetAttackTarget()
    {
        return m_oidAttackTarget;
    }
    void SetAttackTarget(OBJECT_ID nAttackTarget)
    {
        m_oidAttackTarget = nAttackTarget;
    }
    OBJECT_ID GetSpellTarget()
    {
        return m_oidSpellTarget;
    }
    void SetSpellTarget(OBJECT_ID nSpellTarget)
    {
        m_oidSpellTarget = nSpellTarget;
    }
    OBJECT_ID GetGoingToBeAttackedBy()
    {
        return m_oidGoingToBeAttackedBy;
    }
    void SetGoingToBeAttackedBy(OBJECT_ID nGoingToBeAttackedBy)
    {
        m_oidGoingToBeAttackedBy = nGoingToBeAttackedBy;
    }
    void SetSpotCheckDistance(float nSpotCheckDistance)
    {
        m_fPrimaryRange = nSpotCheckDistance;
    }
    void SetListenCheckDistance(float nListenCheckDistance)
    {
        m_fSecondaryRange = nListenCheckDistance;
    }
    int GetEquippedWeight()
    {
        return m_nEquippedWeight;
    }
    void SetEquippedWeight(int nEquippedWeight)
    {
        m_nEquippedWeight = nEquippedWeight;
    }
    unsigned char GetBodyBag()
    {
        return m_nBodyBag;
    }
    void SetBodyBag(unsigned char nBodyBag)
    {
        m_nBodyBag = nBodyBag;
    }
};
#ifndef _XBOX
#pragma pack(pop)
#endif

#endif

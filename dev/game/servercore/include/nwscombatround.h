#ifndef __NWSCOMBATROUND_H__
#define __NWSCOMBATROUND_H__

#define SW_COMBAT_ROUND_SECONDS 6.0f

#include "exobase.h"
#include "math3d.h"

class CResGFF;
class CResStruct;
class CGameEffect;
class CSWCCMessageData;
class CSWSCreature;
class CSWSItem;

extern int g_nCombatStretch;

extern int g_nCombatAttackRoll;
extern BOOL g_bDisableDamage;

class CSWSCombatRoundAction
{
public:

    enum
    {
        ACTION_ATTACK = 1,
        ACTION_SPELL = 2,
        ACTION_PAUSE = 3,
        ACTION_COMBAT_STEP = 4,
        ACTION_EQUIP_ITEM = 6,
        ACTION_UNEQUIP_ITEM = 7,
        ACTION_PARRY = 8,
        ACTION_CAST_SPELL = 9,
        ACTION_ITEM_CAST_SPELL = 10,
        ACTION_SPECIAL_ATTACK = 11,
        ACTION_CUTSCENE_MOVE = 12,
        ACTION_STANCE = 13,
        ACTION_SWITCH_WEAPONS = 14
    };

    CSWSCombatRoundAction();
    ~CSWSCombatRoundAction();

    void ClearData();
    BOOL SaveData(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadData(CResGFF* pRes, CResStruct* pStruct);

    int m_nActionTimer;
    unsigned short m_nAnimation;
    int m_nAnimationTime;
    int m_nNumAttacks;
    unsigned char m_nActionType;
    OBJECT_ID m_oidTarget;
    BOOL m_bRetargettable;
    unsigned long m_nInventorySlot;
    OBJECT_ID m_oidTargetRepository;

    int m_nSpellId;
    int m_aSpellParams[4];
    Vector m_vTarget;

    OBJECT_ID m_oidSpellTarget;
    BOOL m_bTargetLocation;
    BOOL m_bFake;
    unsigned char m_nProjectilePath;
    int m_nEquipFlags;
    int m_nEquipSlot;
    int m_nSpecialAttack;
    unsigned char m_nSpellLikeClass;

    OBJECT_ID m_oidSpellItem;
    int m_nItemProperty;
    int m_nItemOption;
    unsigned short m_nFeatId;
    unsigned short m_nFeatSubType;
    BOOL m_bCutsceneAttack;
    int m_nCutsceneAnimation;
    int m_nCutsceneAttackResult;
    int m_nCutsceneDamage;
    int m_nAttackFlags;
};

class CSWSCombatSubAttackThreat
{
public:
    CSWSCombatSubAttackThreat()
    {
        m_nThreatRange = 0;
        m_bThreat = FALSE;
        m_nCriticalRoll = 0;
        m_bCriticalConfirmed = FALSE;
        m_nCriticalThreatBonus = 0;
        m_nCriticalMultiplier = 0;
    }

    void Clear();

    unsigned char m_nThreatRange;
    BOOL m_bThreat;
    unsigned char m_nCriticalRoll;
    BOOL m_bCriticalConfirmed;
    unsigned char m_nCriticalThreatBonus;
    unsigned char m_nCriticalMultiplier;
};

struct CSWSCombatSubAttackDefense
{
    CSWSCombatSubAttackDefense()
    {
        m_nArmorClass = 0;
        m_nArmorModifier = 0;
        m_nDexterityModifier = 0;
        m_nBaseDexterityModifier = 0;
        m_nClassArmorModifier = 0;
        m_nNaturalArmorModifier = 0;
        m_nDodgeDeflectionModifier = 0;
        m_nFeatArmorModifier = 0;
        m_nDebilitatedModifier = 0;
    }
    void Clear();

    unsigned char m_nArmorClass;
    unsigned char m_nArmorModifier;
    unsigned char m_nDexterityModifier;
    unsigned char m_nBaseDexterityModifier;
    unsigned char m_nClassArmorModifier;
    unsigned char m_nNaturalArmorModifier;
    unsigned char m_nDodgeDeflectionModifier;
    unsigned char m_nFeatArmorModifier;
    unsigned char m_nDebilitatedModifier;
};

struct CSWSCombatSubAttackAttack
{
    CSWSCombatSubAttackAttack()
    {
        Clear();
    }

    void Clear();

    unsigned char m_nAttackTotal;
    unsigned char m_nAttackRoll;
    unsigned char m_nAttackModifier;
    unsigned char m_nStrengthModifier;
    unsigned char m_nDexterityModifier;
    unsigned char m_nWeaponEnhancementBonus;
    unsigned char m_nSpecialAttackBonus;
    unsigned char m_nBaseAttackBonus;
    int m_nOffHand;
    unsigned char m_nTwoWeaponPenalty;
    unsigned char m_nWeaponSizeBonus;
    unsigned char m_nTwoWeaponFeatBonus;
    unsigned char m_nTwoWeaponFeat;
    unsigned char m_nDuelingBonus;
    unsigned char m_nDuelingFeat;
    unsigned char m_nGoodAimBonus;
    unsigned char m_nOffensiveTrainingBonus;
    unsigned char m_nWeaponFocusBonus;
    unsigned char m_nEffectAttackBonus;
    BOOL m_bAutomaticHit;
    BOOL m_bAutomaticMiss;
    unsigned char m_nDualStrikeBonus;
    unsigned char m_nTargetingFeat;
    unsigned char m_nTargetingBonus;
    unsigned char m_nCrushOppositionSpell;
    unsigned char m_nCrushOppositionPenalty;
    unsigned char m_nInspireFollowersSpell;
    unsigned char m_nInspireFollowersBonus;
    unsigned char m_nLeaderCharismaBonus;
    int m_nForm;
    unsigned char m_nFormBonus;
};

struct CSWSCombatSubAttackDamage
{

    enum { DAMAGE_ABSORPTION_ACTIVE = 2 };

    CSWSCombatSubAttackDamage()
    {
        m_nBaseDamage = 0;
        m_nDamageBonus = 0;
        m_nSpecialAttackDamage = 0;
        m_nSneakAttackDamage = 0;
        m_nStrengthDamage = 0;
        m_nWeaponSpecializationDamage = 0;
        m_nToughnessReduction = 0;
        m_nEnduranceReduction = 0;
        m_nResistedDamageType = 0;
        m_nToughnessDamage = 0;
        m_nEnduranceDamage = 0;
        m_nEffectDamageBonus = 0;
        m_nDamageTypeFlags = 0x102;
        m_nEffectDamage = 0;
        for (int i = 0; i < 15; i++)
        {
            m_nResistedDamage[i] = -1;
        }
    }
    void Clear();

    unsigned char m_nBaseDamage;
    unsigned char m_nDamageBonus;
    unsigned char m_nSpecialAttackDamage;
    unsigned char m_nSneakAttackDamage;
    char m_nStrengthDamage;
    unsigned char m_nWeaponSpecializationDamage;
    unsigned char m_nToughnessReduction;
    unsigned char m_nEnduranceReduction;
    unsigned char m_nResistedDamageType;
    unsigned char m_nToughnessDamage;
    unsigned char m_nEnduranceDamage;
    unsigned char m_nEffectDamageBonus;
    int m_nDamageTypeFlags;
    unsigned char m_nEffectDamage;
    short m_nResistedDamage[15];
};

struct CSWSCombatSubAttackEffect
{
    CSWSCombatSubAttackEffect()
    {
        m_oidEffectSource = OBJECT_INVALID;
        m_nSavingThrowType = 0;
        m_nState = 0;
        m_nSaveVersusType = 0;
        m_nSavingThrowRoll = 0;
        m_nSavingThrowEffectBonus = 0;
        m_nSavingThrowBonus = 0;
        m_nSavingThrowTotal = 0;
        m_nSavingThrowDC = 0;
        m_nSavingThrowResult = 0xFF;
        m_bStateImmune = FALSE;
        m_bEffectApplied = FALSE;
    }
    void Clear();

    OBJECT_ID m_oidEffectSource;

    unsigned char m_nSavingThrowType;

    unsigned char m_nState;
    unsigned char m_nSaveVersusType;
    unsigned char m_nSavingThrowRoll;
    unsigned char m_nSavingThrowEffectBonus;
    unsigned char m_nSavingThrowBonus;
    unsigned char m_nSavingThrowTotal;
    unsigned char m_nSavingThrowDC;
    unsigned char m_nSavingThrowResult;
    BOOL m_bStateImmune;
    BOOL m_bEffectApplied;
};

struct CSWSCombatSubAttackDeflect
{
    CSWSCombatSubAttackDeflect()
    {
        Clear();
    }

    void Clear();

    unsigned char m_nDeflectRoll;
    int m_nAttackTotal;
    unsigned char m_nJediDefenseFeat;
    unsigned char m_nJediDefenseBonus;
#ifdef _XBOX
    unsigned char m_nEffectBonus;
#else
    char m_nEffectBonus;
#endif
    unsigned char m_nDeflectResult;
    unsigned char m_nBaseAttackBonus;
    unsigned char m_nArmorCheckPenalty;
    int m_nDeflectTotal;
    unsigned char m_nDeflectionSpellBonus;
    unsigned char m_nDeflectionSpell;
    int m_nFormDeflectionBonus;
    int m_nForm;
    unsigned char m_nDeflectionClassFeat;
    char m_nClassBonus;
    unsigned char m_nPenaltyFeat;
    char m_nPenalty;
};

class CSWSCombatSubAttack
{
public:
    CSWSCombatSubAttack();

    ~CSWSCombatSubAttack();

    int m_nAttackNumber;
    unsigned char m_nAttackResult;
    unsigned short m_nAttackType;
    unsigned char m_nWeaponAttackType;
    unsigned long m_nAnimationTime;
    BOOL m_bAttacked;
    BOOL m_bHit;
    BOOL m_bRangedAttack;
    unsigned long m_nReactionDelay;
    Vector m_vRangedTarget;
    int m_nDischargeHand;
    short m_nDamage[15];
    CSWSCombatSubAttackAttack m_AttackBreakdown;
    CSWSCombatSubAttackThreat m_ThreatBreakdown;
    CSWSCombatSubAttackDefense m_Flags;
    CSWSCombatSubAttackDamage m_DamageBreakdown;
    CSWSCombatSubAttackEffect m_EffectBreakdown;
};

class CResGFF;
class CResStruct;

class CSWSCombatAttackData
{
public:

    enum { ATTACK_GROUP_INVALID = 255, SPECIAL_ATTACK_ID_UNSET = 255 };

    enum { BASE_DAMAGE_INDEX = 14, DAMAGE_COUNT = 15 };

    enum
    {
        DAMAGE_INDEX_BLUDGEONING = 0,
        DAMAGE_INDEX_PIERCING = 1,
        DAMAGE_INDEX_SLASHING = 2,
        DAMAGE_INDEX_ELECTRICAL = 7, DAMAGE_INDEX_DARK_SIDE = 9
    };

    enum { ATTACK_RESULT_WIDE_MISS = 10 };

    enum { ATTACK_RESULT_CRITICAL_HIT = 2 };

    enum { ATTACK_RESULT_MISS = 4 };

    enum { ATTACK_RESULT_PARRIED = 8 };

    enum { ATTACK_RESULT_DEFLECTED = 9 };

    CSWSCombatAttackData();
    ~CSWSCombatAttackData();
    void Copy(CSWSCombatAttackData* pAttackData);

    int GetDamage(unsigned short nDamageFlags);
    void SetBaseDamage(int nDamage);
    int GetBaseDamage();
    void SetDamage(unsigned short nDamageFlags, int nDamage);
    void AddDamage(unsigned short nDamageFlags, int nDamage, BOOL bAddToBase);
    int GetTotalDamage(BOOL bIncludeBase = FALSE);
    unsigned short GetAttackType() { return m_nAttackType; }
    unsigned char GetAttackMode() { return m_nAttackMode; }
    BOOL SaveData(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadData(CResGFF* pRes, CResStruct* pStruct);
    void ResolveSubAttackToAttack(const CSWSCombatSubAttack& subAttack);
    void ClearAttackData();
    void RemoveTopSubAttack();
    void ClearSubAttacks();
    CSWSCombatSubAttack GetTopSubAttack();
    void ResolveTopSubAttackToAttack();
    BOOL IsSubAttackReady(int nTime);
    void ResolveAttackToMeleeSubAttack(int nAttackNumber,
                                       unsigned long nAnimationTime);
    void AddMeleeSubAttack(unsigned long nAnimationTime);
    void ResolveAttackToRangedSubAttack(int nAttackNumber,
                                        unsigned long nAnimationTime, BOOL bAttack,
                                        BOOL bHit, int nDischargeHand);
    void AddRangedSubAttack(int nAttackNumber, unsigned char nAttackResult,
                            unsigned long nAnimationTime, BOOL bHit, Vector vRangedTarget,
                            unsigned long nReactionDelay, int nDischargeHand);

    unsigned char m_nAttackGroup;
    BOOL m_bAttacked;
    unsigned short m_nAnimationLength;
    OBJECT_ID m_oidReactObject;
    unsigned short m_nReactionDelay;
    unsigned short m_nReactionAnimation;
    unsigned short m_nReactionAnimationLength;
    unsigned long m_nMissedBy;
    short m_nDamage[DAMAGE_COUNT];
    unsigned char m_nWeaponAttackType;
    unsigned char m_nAttackMode;
    unsigned char m_nConcealment;
    BOOL m_bRangedAttack;
    BOOL m_bSneakAttack;
    BOOL m_bKillingBlow;
    BOOL m_bCoupDeGrace;
    BOOL m_bCriticalThreat;
    unsigned char m_nUnknown54;
    BOOL m_bAttackDeflected;
    unsigned char m_nAttackResult;
    int m_nUnknown60;
    unsigned short m_nAttackType;

    unsigned short m_nSpecialAttackId;
    Vector m_vRangedTarget;
    OBJECT_ID m_oidAmmoItem;
    CExoString m_sAttackDebugText;
    CExoString m_sDamageDebugText;
    CExoArrayList<CGameEffect*> m_lstEffects;
    CExoArrayList<unsigned long> m_lstSpellImpacts;

    CExoArrayList<CSWCCMessageData*> m_alstPendingFeedback;
    CExoArrayList<CSWSCombatSubAttack> m_lstSubAttacks;

    BOOL m_bUseAttackResult;
    int m_nForcedAttackResult;
    CSWSCombatSubAttackAttack m_AttackBreakdown;
    CSWSCombatSubAttackThreat m_ThreatBreakdown;
    CSWSCombatSubAttackDefense m_Flags;
    CSWSCombatSubAttackDamage m_DamageBreakdown;
    CSWSCombatSubAttackEffect m_EffectBreakdown;

    CSWSCombatSubAttackDeflect m_DeflectBreakdown;
};

class CSWSCombatRound
{
public:

    enum { FEAT_ATTACK_TIME = 1500 };

    enum { ACTION_POSITION_BY_TIME = -1 };

    enum { ATTACK_ACTION_TIME = 1500 };

    enum { ATTACK_ANIMATION_DEFAULT = 10009, ATTACK_ACTION_OPTION_DEFAULT = 4 };

    enum WeaponAttackType
    {
        WEAPON_ATTACK_AUTOMATIC = 0,
        WEAPON_ATTACK_RIGHTHAND = 1,
        WEAPON_ATTACK_LEFTHAND = 2,
        WEAPON_ATTACK_CREATURE1 = 3,
        WEAPON_ATTACK_CREATURE2 = 4,
        WEAPON_ATTACK_CREATURE3 = 5,
        WEAPON_ATTACK_EXTRA_RIGHTHAND = 6,
        WEAPON_ATTACK_UNARMED = 7,
        WEAPON_ATTACK_EXTRA_UNARMED = 8
    };
    CSWSCombatRound(CSWSCreature* pCreature);
    ~CSWSCombatRound();

    void SetSpellCastRound(int nSpellId, BOOL bFake);
    void SetRoundPaused(BOOL bPaused, OBJECT_ID oidPauser = OBJECT_INVALID);
    void SetPauseTimer(int nTime, BOOL bInfinite = FALSE);
    BOOL CheckActionLength(OBJECT_ID oidAction, int nLength);
    BOOL CheckActionLengthAtTime(OBJECT_ID oidAction, int nLength,
                                 int nTime);
    void SetOffHandAttack(BOOL bOffHand);
    BOOL GetOffHandAttack();
    BOOL GetExtraAttack();

    int GetOffHandTaken() { return m_nOffHandTaken; }
    int CalculateOnHandAttacks(unsigned short nFeat);
    BOOL CalculateOffHandAttacks();
    void InitializeNumberOfAttacks(unsigned short nFeat)
    {
        CalculateOnHandAttacks(nFeat);
        CalculateOffHandAttacks();
        m_nOffHandTaken = 0;
        m_nExtraTaken = 0;
    }
    unsigned char GetCurrentAction();
    void SetCurrentAction(unsigned char nAction);
    void SetCurrentCombatRoundAction(CSWSCombatRoundAction* pAction);
    CSWSCombatAttackData* GetAttack(int nAttack);
    unsigned char GetCurrentAttack() { return m_nCurrentAttack; }
    void SetCurrentAttack(unsigned char nCurrentAttack);
    BOOL ResolveChoreographedState(OBJECT_ID oidTarget);
    BOOL ResolveEngagedState(OBJECT_ID oidTarget);
    BOOL ResolveMasterState(OBJECT_ID oidTarget, BOOL& bMaster);
    unsigned short GetSpecialAttack(int nAttack);
    BOOL HasCreatureWeapons();
    BOOL GetCombatStepRequired(OBJECT_ID oidTarget);
    unsigned char GetTotalAttacks();
    unsigned short GetSpecialAttackID(int nAttack);
    void SetBonusEffectAttacks(int nAttacks);
    int GetActualBonusEffectAttacks();
    int GetFunctionalBonusEffectAttacks()
    {
        return m_nEffectAttacks > 2 ? 2 : m_nEffectAttacks;
    }
    void DecrementRoundLength(int nAmount, BOOL bClamp = FALSE);
    BOOL GetActionPending();
    BOOL GetAttackActionPending();
    BOOL GetSpellActionPending();
    CSWSCombatRoundAction* GetAction();
    void AddAction(CSWSCombatRoundAction* pAction, int nPosition);
    void RemoveAllActions();
    BOOL RemoveLastAction();
    void ClearAllAttacks();
    void SetDeflectArrow(BOOL bDeflectArrow);
    void SignalCombatRoundStarted();
    void StartCombatRoundCast(int nSpellId, BOOL bFake, OBJECT_ID oidTarget,
                              BOOL bEngaged, BOOL bMaster);
    void AddSpellAction();
    void AddCutsceneAttackAction(OBJECT_ID oidTarget, int nAnimation, int nAttackResult,
                                 int nDamage);
    void AddAttackAction(OBJECT_ID oidTarget, unsigned short nSpecialAttack,
                         int nAttackFlags, int nActionTime, int nNumAttacks);
    void AddSWSpellAction(unsigned long nSpellId, int nMultiClass, int nSpellLevel,
                          int nMetamagic, BOOL bOverride, Vector vTarget,
                          OBJECT_ID oidItem, BOOL bTargetLocation, BOOL bFake,
                          unsigned char nProjectilePath, BOOL bInstant, int nFeat,
                          unsigned char nSpellLikeClass, int nAttackFlags);
    void AddSWItemSpellAction(OBJECT_ID oidCreator, int nItemProperty, int nItemOption,
                              Vector vTarget, OBJECT_ID oidItem, BOOL bTargetLocation,
                              int nAttackFlags);
    void AddStanceAction(int nNumAttacks, OBJECT_ID oidTarget,
                         int nAttackFlags);
    void AddSwitchWeaponsAction();
    void AddCutsceneMoveActions(OBJECT_ID oidTarget, Vector vTarget,
                                BOOL bRun);
    void RemoveSpellAction();
    void AddParryAttack(OBJECT_ID oidTarget);
    void AddParryIndex();
    void AddCleaveAttack(OBJECT_ID oidTarget);
    void AddAttackOfOpportunity(OBJECT_ID oidTarget);
    void AddEquipAction(OBJECT_ID oidItem, unsigned long nSlot, int nEquipFlags,
                        int nAttackFlags);
    void AddUnequipAction(OBJECT_ID oidItem, OBJECT_ID oidTargetRepository,
                          int nEquipFlags);
    void AddCombatStepAction(unsigned long nTime, OBJECT_ID oidTarget);
    int GetWeaponAttackType();
    void DEBUGDumpCombatRoundToScreen(int nDebugLevel, const CExoString& sMessage);
    void UpdateAttackTargetForAllActions(OBJECT_ID oidTarget);
    BOOL SaveCombatRound(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadCombatRound(CResGFF* pRes, CResStruct* pStruct);
    void EndCombatRound(BOOL bNotify);
    void IncrementTimer(int nAmount);
    void DecrementPauseTimer(int nAmount);

    enum { ATTACK_ID_WRAP = 0xFFFE };
    unsigned short GetNewAttackID();
    void InsertSpecialAttack(unsigned short nAttack, int nIndex);
    void ClearAllSpecialAttacks();
    void AddReaction(int nReactionDelay, int nAnimationTime, int nPosition);
    CSWSItem* GetCurrentAttackWeapon(int nAttack = 0);
    void StartCombatRound(OBJECT_ID oidTarget, BOOL bEngaged, BOOL bMaster,
                          unsigned short nFeat, BOOL bUseAttackResult);

    int GetTimer() { return m_nTimer; }
    int GetRoundLength() { return m_nRoundLength; }
    BOOL GetEngaged() { return m_bEngaged; }
    BOOL GetMasterState() { return m_bMaster; }
    int GetNumActionsTaken() { return m_nNumActionsTaken; }
    void IncrementNumActionsTaken(int nActions) { m_nNumActionsTaken += nActions; }
    OBJECT_ID GetMasterID() { return m_oidMaster; }

    int m_nRoundCount;
    CSWSCombatAttackData m_Attacks[7];
    CExoArrayList<unsigned short> m_lstSpecialAttacks;
    CExoArrayList<unsigned short> m_lstSpecialAttackIds;
    unsigned short m_nAttackId;
    BOOL m_bRoundStarted;
    BOOL m_bSpellCastRound;
    BOOL m_bFakeSpell;
    BOOL m_bUseAttackResult;
    int m_nTimer;
    BOOL m_bTargetDebilitated;
    int m_nRoundLength;
    int m_nOverlapAmount;
    int m_nBleedTimer;
    BOOL m_bRoundPaused;
    OBJECT_ID m_oidRoundPausedBy;
    int m_nPauseTimer;
    BOOL m_bInfinitePause;
    int m_nNumActionsTaken;
    unsigned char m_nCurrentAttack;
    BOOL m_bOffHandAttack;
    unsigned char m_nAttackGroup;
    BOOL m_bDeflectArrow;
    BOOL m_bWeaponSucks;
    int m_nParryIndex;
    int m_nNumAOOs;
    int m_nNumCleaves;
    OBJECT_ID m_oidNewAttackTarget;
    int m_nOnHandAttacks;
    int m_nOffHandAttacks;
    int m_nOffHandTaken;
    int m_nExtraTaken;
    int m_nAdditAttacks;
    int m_nEffectAttacks;
    unsigned char m_nParryActions;
    OBJECT_ID m_oidDodgeTarget;
    CExoLinkedList<CSWSCombatRoundAction>* m_pScheduledActions;
    CSWSCreature* m_pBaseCreature;
    BOOL m_bEngaged;
    BOOL m_bMaster;
    OBJECT_ID m_oidMaster;
    OBJECT_ID m_oidMasterTarget;
    OBJECT_ID GetMasterTarget() { return m_oidMasterTarget; }

    CSWSCombatRoundAction* m_pCurrentAction;
    unsigned char m_nCurrentRoundActionType;
    OBJECT_ID m_oidRoundTarget;
    unsigned char m_nCurrentActionType;
    int m_nCurrentActionTimer;
};

#endif

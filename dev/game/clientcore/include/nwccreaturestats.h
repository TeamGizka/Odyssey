#ifndef __NWCCREATURESTATS_H__
#define __NWCCREATURESTATS_H__

#include "exobase.h"
#include "exoresman.h"
#include "nwrules.h"
class CSWGuiInterfaceAction;
#include "nwclass.h"

#include "nwfeat.h"
#include "nwportrait.h"
#include "nwspell.h"
#include "nwrace.h"
#include "nwskill.h"
class CSWSpellArray;
class CCombatInformation;
class CSWCCreature;

class CSWCStats_SpellLikeAbility
{
public:
    CSWCStats_SpellLikeAbility();

    unsigned long m_nSpell;
    BOOL m_bReady;
    unsigned char m_nCasterLevel;
};

class CSWCCreatureStats_ClassInfo
{
public:

    enum { SPELL_LEVEL_COUNT = 1 };

    CSWCCreatureStats_ClassInfo();
    ~CSWCCreatureStats_ClassInfo();

    void ClearKnownSpells();

    int GetNumberKnownSpells(unsigned char nLevel) { return m_pKnownSpellList[nLevel].num; }
    unsigned long GetKnownSpell(unsigned char nLevel, unsigned char nIndex);
    unsigned char GetSpellsPerDayLeft(unsigned char nLevel);
    void SetSpellsPerDayLeft(unsigned char nLevel, unsigned char nSpells);
    void AddKnownSpell(unsigned char nLevel, unsigned long nSpell);
    void RemoveKnownSpell(unsigned char nLevel, unsigned long nSpell);
    float GetMinSpellRange(const CExoString& sRange);
    BOOL HasSpell(unsigned char nLevel, unsigned long nSpell);

    CExoArrayList<unsigned long> m_pKnownSpellList[SPELL_LEVEL_COUNT];
    CExoArrayList<unsigned long> m_lstAdditionalSpells[1];
    unsigned char m_aSpellsPerDayLeft[SPELL_LEVEL_COUNT];
    unsigned char m_nSchool;
    unsigned char m_nDomain1;
    unsigned char m_nDomain2;
    unsigned char m_nClass;
    unsigned char m_nLevel;
    int GetMenuInfoCount(unsigned long);
    BOOL GetMenuInfo(CExoArrayList<CSWGuiInterfaceAction>&, unsigned long, unsigned long, unsigned long, int, unsigned long, float, int, int, int, int, int, int, char);
};

class CSWCCreatureStats
{
public:

    enum Ability
    {
        ABILITY_STRENGTH = 0,
        ABILITY_DEXTERITY = 1,
        ABILITY_CONSTITUTION = 2,
        ABILITY_INTELLIGENCE = 3,
        ABILITY_WISDOM = 4,
        ABILITY_CHARISMA = 5
    };

    enum
    {
        DEFAULT_ABILITY_SCORE = 8,
        NEUTRAL_GOOD_EVIL_ALIGNMENT = 50
    };

    enum
    {
        GOOD_EVIL_DARK_SIDE = 0,
        GOOD_EVIL_LIGHT_SIDE = 100,
        GOOD_EVIL_NEUTRAL_MIN = 40,
        GOOD_EVIL_LIGHT_SIDE_MIN = 60,
        ARMOR_CLASS_TYPE_1 = 1
    };

    CSWCCreatureStats(CSWCCreature* pCreature);
    virtual ~CSWCCreatureStats();

    unsigned char GetClass(unsigned char nIndex);
    unsigned char GetClassLevel(unsigned char nIndex);
    int GetExpNeededForLevelUp();
    unsigned char GetClassLeveledUpIn();
    void SetClass(unsigned char nIndex, unsigned char nClass);
    void SetClassLevel(unsigned char nIndex, unsigned char nLevel);
    char CalcStatModifier(unsigned char nScore);
    unsigned char GetLevel();
    void ReadStatsFromGff(CResGFF* pGFF, CResStruct* pStruct);
    int GetMenuInfoCount(unsigned long nType);
    CExoString GetForceResistanceInfo();

    unsigned long GetExperience() { return m_nExperience; }

    int GetAge() { return m_nAge; }

    unsigned short GetSkillPoints() { return m_nSkillPoints; }

    unsigned char GetSTRStat() { return m_nStrength; }
    unsigned char GetDEXStat() { return m_nDexterity; }
    unsigned char GetCONStat() { return m_nConstitution; }
    unsigned char GetINTStat() { return m_nIntelligence; }
    unsigned char GetWISStat() { return m_nWisdom; }
    unsigned char GetCHAStat() { return m_nCharisma; }

    short GetBaseHitPoints() { return m_nHitPointsBase; }
    short GetCurrentHitPoints() { return m_nCurrentHitPoints; }

    unsigned char GetNumClasses()
    {
        return m_nClassCount;
    }

    short GetBaseForcePoints() { return m_nForcePointsBase; }
    short GetForcePoints() { short nForcePoints = m_nCurrentForcePoints + m_nForcePointBonus; return nForcePoints; }
    short GetMaxForcePoints() { return m_nMaxForcePoints; }
    int GetAlignment()
    {
        if (m_nAlignmentGoodEvil >= 0)
        {
            int nAlignment = m_nAlignmentGoodEvil;
            if (nAlignment > 100)
                nAlignment = 100;
            return nAlignment;
        }
        return 0;
    }
    void UpdateAbilityModifiedSkillRanks();
    unsigned short GetFeat(unsigned short nIndex);

    int GetNumFeats() { return m_lstFeats.num; }
    unsigned short GetNumberKnownSpells(unsigned char nClass,
                                        unsigned char nLevel);
    unsigned long GetKnownSpell(unsigned char nClass, unsigned char nLevel,
                                unsigned char nIndex);
    void ClearSkills();
    char GetSkillRank(unsigned short nSkill);
    void SetSkillRank(unsigned short nSkill, char nRank)  // PC 0x0069FD50 GOG 0x0069FB30 Xbox 0x0006FF40
    {
        if (nSkill < g_pRules->m_nNumSkills)
        {
            m_pSkillRanks[nSkill] = nRank;
        }
    }
    void SetSkillRankBase(unsigned short nSkill, char nRank)  // PC 0x0069FD80 GOG 0x0069FB60 Xbox 0x0006FF70
    {
        if (nSkill < g_pRules->m_nNumSkills)
        {
            m_pSkillRanksBase[nSkill] = nRank;
        }
    }

    char GetSkillRankBase(unsigned short nSkill)  // Xbox 0x00036EB0
    {
        if (nSkill >= g_pRules->m_nNumSkills)
        {
            return 0;
        }
        return m_pSkillRanksBase[nSkill];
    }

    BOOL GetCanUseSkill(unsigned short nSkill);
    // PC 0x006575D0 GOG 0x00657480 Xbox 0x00036E90
    unsigned char GetSimpleAlignmentGoodEvil()
    {
        return m_nAlignmentGoodEvil <= 40 ? 3 : (m_nAlignmentGoodEvil >= 60) + 1;
    }

    short GetArmorClass(int nType);
    short GetMaxHitPoints();
    int CalculateNumAttacks();
    int CalculateAttackModifier();
    int CalculateDamageModifier();

    void SetGender(unsigned char nGender) { m_nGender = nGender; }
    void SetGoodEvilAlignment(short nAlignment)
    {
        int nValue;
        if (nAlignment >= 0)
        {
            nValue = nAlignment;
            if (nValue > 100)
                nValue = 100;
        }
        else
            nValue = 0;
        m_nAlignmentGoodEvil = nValue;
    }
    void SetBaseCNPCAlignment(short nAlignment)
    {
        int nValue;
        if (nAlignment >= -1)
        {
            nValue = nAlignment;
            if (nValue > 100)
                nValue = 100;
        }
        else
            nValue = -1;
        m_nBaseCNPCAlignment = nValue;
    }
    void SetPortraitId(unsigned short nPortraitId);
    static BOOL CheckCustomPortrait(CResRef* pResRef, BOOL bFemale);
    CExoString GetFirstName();
    CExoString GetLastName();
    CExoString GetTag()  // Xbox 0x000CA340
    {
        return m_sTag;
    }
    void ClearKnownSpells(unsigned char nClass);
    void RemoveKnownSpell(unsigned char nClass, unsigned long nSpell);
    CExoString GetRaceString();
    CExoString GetFullName();

    void SetName(const CExoString& sFirstName, const CExoString& sLastName)
    {
        m_sFirstName = sFirstName;
        m_sLastName = sLastName;
    }
    CExoString GetClassesString(char cSeparator);

    enum
    {
        STRREF_ALIGNMENT_NEUTRAL = 1027,
        STRREF_ALIGNMENT_LIGHT = 1388,
        STRREF_ALIGNMENT_DARK = 1389
    };
    CExoString GetAlignmentInfo();
    CExoString GetArcaneSpellFailureInfo();
    CExoString GetArmorCheckPenaltyInfo();

    int GetBaseAttackBonus();
    int GetCombatModeAttackModifier(CSWCCreature* pCreature);
    CExoString GetAttackBonusString(CSWCCreature* pCreature, int nAttack, BOOL bOffHand);
    CExoString GetGeneralDamageBonusString(CSWCCreature* pCreature, BOOL bOffHand);
    int GetCombatModeDamageModifier(CSWCCreature* pCreature);
    CExoString GetDamageBonusString(CSWCCreature* pCreature, int nDamage, BOOL bOffHand);
    CExoString GetCriticalHitInfo(BOOL bOffHand);

    enum { STRREF_ATTACK_BONUS_VERSUS = 0 };
    unsigned long GetAlignmentStringRef(BOOL bLowerCase);
    CExoString GetAlignmentString(BOOL bLowerCase);
    CResRef GetPortrait(BOOL bAlternate);
    void GetMenuInfo(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                     unsigned long nType, unsigned long nForcePoints,
                     int nExclusion, unsigned long nItemMask, float fDistance,
                     int nRoomForceRating, int nForceBodyLevel, int nHitPoints,
                     BOOL bForms, int nForm, BOOL bBeastTarget,
                     char nCharismaModifier);
    float GetMinSpellRange(const CExoString& sRange);
    void ClearKnownSpells();
    void AddKnownSpell(unsigned char nClass, unsigned long nSpell);
    char GetSTRMod();
    char GetDEXMod();
    int GetCONMod();
    int GetINTMod();
    int GetWISMod();
    int GetCreatureChallengeRating(CSWCCreature* pCreature);
    int GetChallengeRatingbyCR(float fChallengeRating);
    CExoString GetCreatureChallengeRatingColor(CSWCCreature* pCreature);
    int GetCHAMod();
    int GetNumOnHandAttacks();
    int GetNumOffHandAttacks();
    int GetModifiedAttackValue(int nAttack);
    CExoString GetGeneralAttackBonusString(CSWCCreature* pCreature, BOOL bOffHand);
    unsigned short GetBonusFeat(unsigned short nFeat);
    BOOL SpontaneousCastUsesLeft(unsigned char nClass, unsigned char nLevel);
    unsigned char GetCasterLevel(unsigned char nClass);
    unsigned char GetFeatRemainingUses(unsigned short nFeat);
    char GetBaseINTMod();
    char GetSkillModifier(unsigned short nSkill);
    unsigned char GetSpellsPerDayLeft(unsigned char nClass,
                                      unsigned char nLevel);
    BOOL GetSpellMinAbilityMet(unsigned char nClass, unsigned char nLevel);
    void SetSpellsPerDayLeft(unsigned char nClass, unsigned char nLevel, unsigned char nSpells);
    BOOL HasSpell(unsigned char nClass, unsigned long nSpell);
    BOOL HasFeat(unsigned short nFeat);
    BOOL FeatAcquired(unsigned short nFeat);
    BOOL HasClassSkillFeat(unsigned short nSkill);
    void ClearFeats();
    void InitializeCombatInformation();
    unsigned char CalculateUnarmedDamageDice();
    unsigned char CalculateUnarmedDamageDie();
    unsigned char CalculateCriticalHitRange();
    void SetCombatInformation(CCombatInformation* pInfo);
    void SetFeatRemainingUses(unsigned short nFeat, unsigned char nUses);

    CResRef m_cConversation;
    CExoString m_sFirstName;
    CExoString m_sLastName;
    unsigned short m_nRace;
    CExoString m_sSubRace;
    unsigned char m_nSubraceIndex;
    unsigned char m_nGender;
    unsigned char m_nClassCount;
    unsigned char m_nStartingPackage;
    unsigned char m_nStrength;
    unsigned char m_nDexterity;
    unsigned char m_nConstitution;
    unsigned char m_nIntelligence;
    unsigned char m_nWisdom;
    unsigned char m_nCharisma;
    unsigned char m_aAbilities[6];
    unsigned char m_nDexterityBonus;
    unsigned char m_aBaseAbilities[6];
    short m_nHitPointsBase;

    short m_nHitPointBonus;
    short m_nCurrentHitPoints;
    short m_nMaxHitPoints;
    short m_nArmorClass;
    unsigned char m_nMovementRate;
    float m_fChallengeRating;

    unsigned long m_nExperience;
    char m_nFortitudeSave;
    char m_nWillSave;
    char m_nReflexSave;
    BOOL m_bUseMonkAttackTables;
    unsigned char m_nBaseAttackBonus;
    CCombatInformation* m_pCombatInformation;
    BOOL m_bOwnsCombatInformation;
    CSWPortrait m_cPortrait;

    short m_nAlignmentGoodEvil;
    short m_nBaseCNPCAlignment;
    CExoString m_sTag;
    char* m_pSkillRanks;
    char* m_pSkillRanksBase;
    unsigned short m_nAppearance;
    unsigned char m_nColorSkin;
    unsigned char m_nColorHair;
    unsigned char m_nColorTattoo1;
    unsigned char m_nColorTattoo2;
    unsigned char m_nPhenotype;
    unsigned char m_nAppearanceHead;
    unsigned char m_nDuplicatingHead;
    BOOL m_bUseBackupHead;
    unsigned char m_nTail;
    unsigned char m_nWings;
    CExoString m_sDescription;
    int m_nAge;
    unsigned char m_nCreationStage;
    unsigned short m_nSkillPoints;
    CExoArrayList<unsigned short> m_lstFeats;
    CExoArrayList<unsigned short> m_lstBonusFeats;
    CExoArrayList<CFeatUseListEntry*> m_lstFeatUses;
    CSWCCreatureStats_ClassInfo m_aClassInfo[2];
    CExoString m_sDeity;
    unsigned short m_nPortraitId;

    short m_nMaxForcePoints;

    short m_nForcePointsBase;
    short m_nCurrentForcePoints;
    short m_nForcePointBonus;
    CSWCCreature* m_pCreature;
};

class CSWCLevelUpStats : public CSWCCreatureStats
{
public:

    enum
    {
        CLASS_SKILL_POINT_COST = 1,
        CROSS_CLASS_SKILL_POINT_COST = 2,
        SKILL_RANK_LEVEL_BONUS = 3,

        MIN_SKILL_POINTS_PER_LEVEL = 1,
        FIRST_LEVEL_SKILL_POINT_MULTIPLIER = 4
    };

    CSWCLevelUpStats(CSWCCreature* pCreature);

    BOOL FeatAcquired(unsigned short nFeat,
                      CExoArrayList<unsigned short>* pList);
    BOOL HasFeatPrereq(CSWFeat* pFeat, CExoArrayList<unsigned short>* pList);
    BOOL HasSpellPrereq(CSWSpell* pSpell, CExoArrayList<unsigned long>* pList);

    void CalcNumberFeats(unsigned char& nGeneral, unsigned char& nBonus);
    void SetSTRBase(unsigned char nValue);
    void SetDEXBase(unsigned char nValue, BOOL bUpdate);
    void SetCONBase(unsigned char nValue);
    void SetINTBase(unsigned char nValue);
    void SetWISBase(unsigned char nValue);
    void SetCHABase(unsigned char nValue);
    unsigned char AddDefaultPackageFeats(int nClass,
                                         CExoArrayList<unsigned short>* pList,
                                         BOOL bNormal, BOOL bBonus);
    void AddDefaultPackageSkills(int nClass, BOOL bAllSkills);
    void AddGrantedFeats(CExoArrayList<unsigned long>* pList, bool bPCGranted = false);
    void AddGrantedPowers(CExoArrayList<unsigned long>* pList);
    int GetSkillPointCostForSkillRank(unsigned short nSkill, BOOL bIncrease);
    int GetBaseAttackBonus();
    void SetSkillRankBase(unsigned short nSkill, char nRank);
    void SetFortSavingThrow();
    void SetWillSavingThrow();
    void SetReflexSavingThrow();
    BOOL IncreaseSkillRank(unsigned short nSkill);
    void DecreaseSkillRank(unsigned short nSkill, unsigned char nMinimum);
    void SetNormalBonusFlags(unsigned short nFeat, BOOL& bNormal, BOOL& bBonus);
    void SetClass(unsigned char nIndex, unsigned char nClass);
    void SetClassLevel(unsigned char nIndex, unsigned char nLevel);
    void ClearPackage();
    BOOL FeatRequirementsMet(unsigned short nFeat,
                             CExoArrayList<unsigned short>* pList);
    BOOL CanChooseFeat(unsigned short nFeat, unsigned char nNormal,
                       unsigned char nBonus,
                       CExoArrayList<unsigned short>* pList);
    BOOL CanChooseSpell(unsigned long nSpell, unsigned char nMax,
                        CExoArrayList<unsigned long>* pList);
    unsigned char AddDefaultPackageSpells(CExoArrayList<unsigned long>* pList);
    void AddSkillPointsPerLevel();
    unsigned char ComputeNumberKnownSpellsLeft();

    unsigned char& MainCharGenAbility(int nAbility);
    // PC 0x006575F0 GOG 0x006574A0 Xbox 0x00036EB0
    char GetSkillRank(unsigned short nSkill)
    {
        unsigned char nNumSkills = g_pRules->m_nNumSkills;
        if (nSkill >= nNumSkills)
        {
            return 0;
        }
        return m_pSkillRanksBase[nSkill];
    }

    char& SkillRank(unsigned short nSkill)
    {
        return m_pSkillRanks[nSkill];
    }

    CExoArrayList<CResRef> m_lstInventoryRes;
};

#endif

#include <stdlib.h>
#include <string.h>

#include "nwrules.h"
#include "nwfeat.h"
#include "nwrace.h"
#include "nwclass.h"
#include "resgff.h"
#include "twodimarray.h"
#include "nwitem.h"
#include "nwspell.h"
#include "nwskill.h"
#include "exotlktable.h"

#define COMBATINFO_ATTACK_STRUCT_TYPE 0xAAEE
#define COMBATINFO_DAMAGE_STRUCT_TYPE 0xDDEE
#define COMBATINFO_STRUCT_TYPE 0xCAAA

static const int RULES_SPECIAL_RANGE = 5;
static const int RULES_SPECIAL_RANGE_ROW = 19;
static const int RULES_MAX_LEVEL = 50;

#define RULES_RANGES_TABLE "Ranges"

#define RULES_EXPERIENCE_TABLE "EXPTABLE"
// PC 0x005D6300 GOG 0x005D6370 Xbox 0x000A24A0
CCombatInformationNode::CCombatInformationNode()
{
    m_nModifier = 0;
    m_nModifierType = 0;
    m_nWeaponWield = 0;
    m_nVersusGoodEvil = 0;
    m_nVersusRace = g_pRules->m_nNumRaces;
}
// PC 0x005D7E20 GOG 0x005D7E90 Xbox 0x000A4A40
CCombatInformation::~CCombatInformation()
{
    m_nNumAttacks = 0;
    m_nOnHandAttackMod = 0;
    m_nOnHandDamageMod = 0;
    m_nOffHandAttackMod = 0;
    m_nOffHandDamageMod = 0;
    m_nOffHandWeaponEquipped = 0;
    m_nForceResistance = 0;
    m_nArcaneSpellFailure = 0;
    m_nArmorCheckPenalty = 0;
    m_nUnarmedDamageDice = 1;
    m_nUnarmedDamageDie = 4;
    m_nOnHandCriticalRange = 0;
    m_nOnHandCriticalMultiplier = 0;
    m_nOffHandCriticalRange = 0;
    m_nOffHandCriticalMultiplier = 2;

    while (m_pAttackList.num > 0)
    {
        CCombatInformationNode* pNode = m_pAttackList.element[0];
        m_pAttackList.DelIndex(0);
        if (pNode != 0)
        {
            delete pNode;
        }
    }

    while (m_pDamageList.num > 0)
    {
        CCombatInformationNode* pNode = m_pDamageList.element[0];
        m_pDamageList.DelIndex(0);
        if (pNode != 0)
        {
            delete pNode;
        }
    }
}
// PC 0x005D7F50 GOG 0x005D7FC0 Xbox 0x000A24C0
BOOL CCombatInformation::SaveData(CResGFF* pGFF, CResStruct* pStruct)
{
    CResGFF* pCombatGFF = pGFF;
    CResStruct cCombatStruct;
    CResList cList;
    int i;
    int j;

    pCombatGFF->AddStructToStruct(&cCombatStruct, pStruct, "CombatInfo",
                                  COMBATINFO_STRUCT_TYPE);
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nNumAttacks, "NumAttacks");
    pCombatGFF->WriteFieldCHAR(&cCombatStruct, m_nOnHandAttackMod,
                               "OnHandAttackMod");
    pCombatGFF->WriteFieldCHAR(&cCombatStruct, m_nOnHandDamageMod,
                               "OnHandDamageMod");
    pCombatGFF->WriteFieldCHAR(&cCombatStruct, m_nOffHandAttackMod,
                               "OffHandAttackMod");
    pCombatGFF->WriteFieldCHAR(&cCombatStruct, m_nOffHandDamageMod,
                               "OffHandDamageMod");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nForceResistance,
                               "ForceResistance");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nArcaneSpellFailure,
                               "ArcaneSpellFail");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nArmorCheckPenalty,
                               "ArmorCheckPen");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nUnarmedDamageDice,
                               "UnarmedDamDice");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nUnarmedDamageDie,
                               "UnarmedDamDie");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nOnHandCriticalRange,
                               "OnHandCritRng");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nOnHandCriticalMultiplier,
                               "OnHandCritMult");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nOffHandWeaponEquipped,
                               "OffHandWeaponEq");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nOffHandCriticalRange,
                               "OffHandCritRng");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nOffHandCriticalMultiplier,
                               "OffHandCritMult");
    pCombatGFF->WriteFieldDWORD(&cCombatStruct, m_oidLeftEquipped, "LeftEquip");
    pCombatGFF->WriteFieldDWORD(&cCombatStruct, m_oidRightEquipped,
                                "RightEquip");
    pCombatGFF->WriteFieldCExoString(&cCombatStruct, m_sLeftString,
                                     "LeftString");
    pCombatGFF->WriteFieldCExoString(&cCombatStruct, m_sRightString,
                                     "RightString");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nDamageDice, "DamageDice");
    pCombatGFF->WriteFieldBYTE(&cCombatStruct, m_nDamageDie, "DamageDie");

    pCombatGFF->AddList(&cList, &cCombatStruct, "AttackList");
    for (i = 0; i < m_pAttackList.num; i++)
    {
        CResStruct cAttackStruct;
        pCombatGFF->AddListElement(&cAttackStruct, &cList, COMBATINFO_ATTACK_STRUCT_TYPE);
        pCombatGFF->WriteFieldCHAR(
            &cAttackStruct, m_pAttackList[i]->m_nModifier, "Modifier");
        pCombatGFF->WriteFieldBYTE(&cAttackStruct,
                                   m_pAttackList[i]->m_nWeaponWield,
                                   "WeaponWield");
        pCombatGFF->WriteFieldBYTE(&cAttackStruct,
                                   m_pAttackList[i]->m_nVersusGoodEvil,
                                   "VersusGoodEvil");
        pCombatGFF->WriteFieldBYTE(&cAttackStruct,
                                   m_pAttackList[i]->m_nVersusRace,
                                   "VersusRace");
    }

    pCombatGFF->AddList(&cList, &cCombatStruct, "DamageList");
    for (j = 0; j < m_pDamageList.num; j++)
    {
        CResStruct cDamageStruct;
        pCombatGFF->AddListElement(&cDamageStruct, &cList, COMBATINFO_DAMAGE_STRUCT_TYPE);
        pCombatGFF->WriteFieldCHAR(
            &cDamageStruct, m_pDamageList[j]->m_nModifier, "Modifier");
        pCombatGFF->WriteFieldBYTE(&cDamageStruct,
                                   m_pDamageList[j]->m_nModifierType,
                                   "ModifierType");
        pCombatGFF->WriteFieldBYTE(&cDamageStruct,
                                   m_pDamageList[j]->m_nWeaponWield,
                                   "WeaponWield");
        pCombatGFF->WriteFieldBYTE(&cDamageStruct,
                                   m_pDamageList[j]->m_nVersusGoodEvil,
                                   "VersusGoodEvil");
        pCombatGFF->WriteFieldBYTE(&cDamageStruct,
                                   m_pDamageList[j]->m_nVersusRace,
                                   "VersusRace");
    }

    return TRUE;
}

// Dead code: not in the PC executable
int CCombatInformation::operator==(CCombatInformation& cInfo)
{
    if (m_nNumAttacks != cInfo.m_nNumAttacks ||
        m_nOnHandAttackMod != cInfo.m_nOnHandAttackMod ||
        m_nOnHandDamageMod != cInfo.m_nOnHandDamageMod ||
        m_nOffHandAttackMod != cInfo.m_nOffHandAttackMod ||
        m_nOffHandDamageMod != cInfo.m_nOffHandDamageMod ||
        m_nOffHandWeaponEquipped != cInfo.m_nOffHandWeaponEquipped ||
        m_nForceResistance != cInfo.m_nForceResistance ||
        m_nArcaneSpellFailure != cInfo.m_nArcaneSpellFailure ||
        m_nArmorCheckPenalty != cInfo.m_nArmorCheckPenalty ||
        m_nUnarmedDamageDice != cInfo.m_nUnarmedDamageDice ||
        m_nUnarmedDamageDie != cInfo.m_nUnarmedDamageDie ||
        m_nOnHandCriticalRange != cInfo.m_nOnHandCriticalRange ||
        m_nOnHandCriticalMultiplier != cInfo.m_nOnHandCriticalMultiplier ||
        m_nOffHandCriticalRange != cInfo.m_nOffHandCriticalRange ||
        m_nOffHandCriticalMultiplier != cInfo.m_nOffHandCriticalMultiplier ||
        m_oidLeftEquipped != cInfo.m_oidLeftEquipped ||
        m_oidRightEquipped != cInfo.m_oidRightEquipped ||
        m_pAttackList.num != cInfo.m_pAttackList.num ||
        m_pDamageList.num != cInfo.m_pDamageList.num)
    {
        return 0;
    }

    for (int i = 0; i < m_pAttackList.num; i++)
    {
        if (m_pAttackList[i] != cInfo.m_pAttackList[i])
        {
            return 0;
        }
    }

    for (int i = 0; i < m_pDamageList.num; i++)
    {
        if (m_pDamageList[i] != cInfo.m_pDamageList[i])
        {
            return 0;
        }
    }

    return 1;
}
// PC 0x005D82F0 GOG 0x005D8360
int CCombatInformation::operator!=(CCombatInformation& cInfo)
{
    if (m_nNumAttacks != cInfo.m_nNumAttacks ||
        m_nOnHandAttackMod != cInfo.m_nOnHandAttackMod ||
        m_nOnHandDamageMod != cInfo.m_nOnHandDamageMod ||
        m_nOffHandAttackMod != cInfo.m_nOffHandAttackMod ||
        m_nOffHandDamageMod != cInfo.m_nOffHandDamageMod ||
        m_nOffHandWeaponEquipped != cInfo.m_nOffHandWeaponEquipped ||
        m_nForceResistance != cInfo.m_nForceResistance ||
        m_nArcaneSpellFailure != cInfo.m_nArcaneSpellFailure ||
        m_nArmorCheckPenalty != cInfo.m_nArmorCheckPenalty ||
        m_nUnarmedDamageDice != cInfo.m_nUnarmedDamageDice ||
        m_nUnarmedDamageDie != cInfo.m_nUnarmedDamageDie ||
        m_nOnHandCriticalRange != cInfo.m_nOnHandCriticalRange ||
        m_nOnHandCriticalMultiplier != cInfo.m_nOnHandCriticalMultiplier ||
        m_nOffHandCriticalRange != cInfo.m_nOffHandCriticalRange ||
        m_nOffHandCriticalMultiplier != cInfo.m_nOffHandCriticalMultiplier ||
        m_oidLeftEquipped != cInfo.m_oidLeftEquipped ||
        m_oidRightEquipped != cInfo.m_oidRightEquipped ||
        m_pAttackList.num != cInfo.m_pAttackList.num ||
        m_pDamageList.num != cInfo.m_pDamageList.num)
    {
        return 1;
    }

    for (int i = 0; i < m_pAttackList.num; i++)
    {
        CCombatInformationNode* pNode = m_pAttackList[i];
        CCombatInformationNode* pOther = cInfo.m_pAttackList[i];
        if (*pNode != *pOther)
        {
            return 1;
        }
    }

    for (int i = 0; i < m_pDamageList.num; i++)
    {
        CCombatInformationNode* pNode = m_pDamageList[i];
        CCombatInformationNode* pOther = cInfo.m_pDamageList[i];
        if (*pNode != *pOther)
        {
            return 1;
        }
    }

    return 0;
}
// PC 0x005D9F00 GOG 0x005D9F70 Xbox 0x000A53F0
CSWRules::CSWRules()
{
    m_pSpellArray = NULL;
    m_nNumFeats = 0;
    m_lstFeats = NULL;
    m_pFeatIndices = NULL;
    m_pBaseItemArray = NULL;
    memset(m_anExperience, 0, sizeof(m_anExperience));
    m_nNumClasses = 0;
    m_lstClasses = NULL;
    m_nNumRaces = 0;
    m_lstRaces = NULL;
    m_nNumSkills = 0;
    m_lstSkills = NULL;
    m_pMasterFeatStrRefs = NULL;
    m_pMasterFeatDescriptionStrRefs = NULL;
    m_pMasterFeatIcons = NULL;

    C2DA* pRanges = new C2DA(RULES_RANGES_TABLE, FALSE);
    pRanges->Load2DArray();
    float fRange;
    for (int i = 0; i < 6; i++)
    {
        if (i != RULES_SPECIAL_RANGE)
        {
            m_afPrimaryRange[i] = 0.0f;
            if (pRanges->GetFLOATEntry(i, "PrimaryRange", &fRange))
            {
                m_afPrimaryRange[i] = fRange;
            }
            m_afSecondaryRange[i] = 0.0f;
            if (pRanges->GetFLOATEntry(i, "SecondaryRange", &fRange))
            {
                m_afSecondaryRange[i] = fRange;
            }
        }
        else
        {
            m_afPrimaryRange[RULES_SPECIAL_RANGE] = 0.0f;
            if (pRanges->GetFLOATEntry(RULES_SPECIAL_RANGE_ROW, "PrimaryRange", &fRange))
            {
                m_afPrimaryRange[RULES_SPECIAL_RANGE] = fRange;
            }
            m_afSecondaryRange[RULES_SPECIAL_RANGE] = 0.0f;
            if (pRanges->GetFLOATEntry(RULES_SPECIAL_RANGE_ROW, "SecondaryRange", &fRange))
            {
                m_afSecondaryRange[RULES_SPECIAL_RANGE] = fRange;
            }
        }
    }
    delete pRanges;

    m_p2DArrays = new CTwoDimArrays;
    EXOXBOXVERIFY(m_p2DArrays->Load2DArrays());
    m_pSpellArray = new CSWSpellArray;
    m_pSpellArray->Load();
    LoadFeatInfo();
    m_pBaseItemArray = new CSWBaseItemArray;
    m_pBaseItemArray->Load();

    C2DA* pExperience = new C2DA(RULES_EXPERIENCE_TABLE, FALSE);
    EXOXBOXVERIFY(pExperience->Load2DArray());
    int nExperience;
    for (int i = 0; i <= RULES_MAX_LEVEL; i++)
    {
        pExperience->GetINTEntry(i, "XP", &nExperience);
        m_anExperience[i] = nExperience;
    }
    delete pExperience;

    LoadSkillInfo();
    LoadClassInfo();
    LoadRaceInfo();
    LoadDifficultyInfo();
}

// Dead code: not in the PC executable
int CCombatInformationNode::operator==(CCombatInformationNode& cNode)
{
    return m_nModifier == cNode.m_nModifier &&
           m_nModifierType == cNode.m_nModifierType &&
           m_nWeaponWield == cNode.m_nWeaponWield &&
           m_nVersusGoodEvil == cNode.m_nVersusGoodEvil &&
           m_nVersusRace == cNode.m_nVersusRace;
}
// PC 0x005D6320 GOG 0x005D6390
int CCombatInformationNode::operator!=(CCombatInformationNode& cNode)
{
    return m_nModifier != cNode.m_nModifier ||
           m_nModifierType != cNode.m_nModifierType ||
           m_nWeaponWield != cNode.m_nWeaponWield ||
           m_nVersusGoodEvil != cNode.m_nVersusGoodEvil ||
           m_nVersusRace != cNode.m_nVersusRace;
}
// PC 0x005D6360 GOG 0x005D63D0 Xbox 0x000A3640
void CSWRules::LoadClassInfo()
{
    int nStrRef;
#ifndef _XBOX
    int nDie;
#endif
    int nValue;

    C2DA* p2DA = new C2DA("CLASSES", FALSE);
    EXOXBOXVERIFY(p2DA->Load2DArray());

    int nNumRows = p2DA->m_nNumRows;
    m_nNumClasses = nNumRows;
    m_lstClasses = new CSWClass[m_nNumClasses];

    for (int i = 0; i < m_nNumClasses; i++)
    {
        CExoString sValue;
#ifdef _XBOX
        int nDie;
#endif
        BOOL bFound;
        short nSkillPointBase;

        p2DA->GetINTEntry(i, "Name", &nStrRef);
        m_lstClasses[i].SetNameStrRef(nStrRef);
        p2DA->GetINTEntry(i, "SkillPointBase", (int*)&nSkillPointBase);
        m_lstClasses[i].SetSkillPointBase(nSkillPointBase);
        p2DA->GetINTEntry(i, "Lower", &nStrRef);
        m_lstClasses[i].SetNameLowerStrRef(nStrRef);
        p2DA->GetINTEntry(i, "Plural", &nStrRef);
        m_lstClasses[i].SetNamePluralStrRef(nStrRef);
        p2DA->GetINTEntry(i, "Description", &nStrRef);
        m_lstClasses[i].SetDescriptionStrRef(nStrRef);
        p2DA->GetCExoStringEntry(i, "Icon", &sValue);
        m_lstClasses[i].SetIcon(sValue);
        p2DA->GetINTEntry(i, "HitDie", &nDie);
        m_lstClasses[i].SetHitDie(nDie);
        p2DA->GetINTEntry(i, "ForceDie", &nDie);
        m_lstClasses[i].SetForceDie(nDie);

        bFound = p2DA->GetCExoStringEntry(i, "AttackBonusTable", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadAttackBonusTable(sValue);
        }
        bFound = p2DA->GetCExoStringEntry(i, "FeatsTable", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadFeatsTable(sValue, this);
        }
        bFound = p2DA->GetCExoStringEntry(i, "SavingThrowTable", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadSavingThrowTable(sValue);
        }
        bFound = p2DA->GetCExoStringEntry(i, "SkillsTable", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadSkillsTable(sValue);
        }
        bFound = p2DA->GetCExoStringEntry(i, "SpellGainTable", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadSpellGainTable(sValue);
        }
        bFound = p2DA->GetCExoStringEntry(i, "SpellKnownTable", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadSpellKnownTable(sValue);
        }
        bFound = p2DA->GetCExoStringEntry(i, "FeatGain", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadFeatGain(sValue);
        }
        bFound = p2DA->GetCExoStringEntry(i, "ArmorClassColumn", &sValue);
        if (bFound)
        {
            m_lstClasses[i].LoadArmorClassTable(sValue);
        }
        m_lstClasses[i].LoadSpellsTable();

        bFound = p2DA->GetINTEntry(i, "PlayerClass", &nValue);
        if (bFound)
        {
            m_lstClasses[i].SetPlayerClass(nValue != 0);
        }
        bFound = p2DA->GetINTEntry(i, "SpellCaster", &nValue);
        if (bFound)
        {
            m_lstClasses[i].SetSpellCaster(nValue != 0);
        }
        bFound = p2DA->GetINTEntry(i, "AlignRestrict", &nValue);
        if (bFound)
        {
            m_lstClasses[i].SetAlignRestrict(nValue);
        }
        bFound = p2DA->GetINTEntry(i, "AlignRstrctType", &nValue);
        if (bFound)
        {
            m_lstClasses[i].SetAlignRestrictType(nValue);
        }

        bFound = p2DA->GetCExoStringEntry(i, "PrimaryAbil", &sValue);
        if (bFound)
        {
            if (sValue == "STR")
            {
                m_lstClasses[i].SetPrimaryAbility(ABILITY_STRENGTH);
            }
            else if (sValue == "DEX")
            {
                m_lstClasses[i].SetPrimaryAbility(ABILITY_DEXTERITY);
            }
            else if (sValue == "CON")
            {
                m_lstClasses[i].SetPrimaryAbility(ABILITY_CONSTITUTION);
            }
            else if (sValue == "INT")
            {
                m_lstClasses[i].SetPrimaryAbility(ABILITY_INTELLIGENCE);
            }
            else if (sValue == "WIS")
            {
                m_lstClasses[i].SetPrimaryAbility(ABILITY_WISDOM);
            }
            else if (sValue == "CHA")
            {
                m_lstClasses[i].SetPrimaryAbility(ABILITY_CHARISMA);
            }
        }

        p2DA->GetINTEntry(i, "Str", &nValue);
        m_lstClasses[i].SetStrength(nValue);
        p2DA->GetINTEntry(i, "Dex", &nValue);
        m_lstClasses[i].SetDexterity(nValue);
        p2DA->GetINTEntry(i, "Con", &nValue);
        m_lstClasses[i].SetConstitution(nValue);
        p2DA->GetINTEntry(i, "Int", &nValue);
        m_lstClasses[i].SetIntelligence(nValue);
        p2DA->GetINTEntry(i, "Wis", &nValue);
        m_lstClasses[i].SetWisdom(nValue);
        p2DA->GetINTEntry(i, "Cha", &nValue);
        m_lstClasses[i].SetCharisma(nValue);

        CExoString sColumn;
        for (int nLevel = 1; nLevel <= 50; nLevel++)
        {
            nValue = 1;
            m_lstClasses[i].SetEffectiveCRLevel(nLevel, nValue);
        }
    }

    delete p2DA;
}
// PC 0x005D6EE0 GOG 0x005D6F50 Xbox 0x000A3F90
void CSWRules::LoadRaceInfo()
{
    C2DA* p2DA = new C2DA("RacialTypes", FALSE);
    EXOXBOXVERIFY(p2DA->Load2DArray());

    int nNumRows = p2DA->m_nNumRows;
    m_nNumRaces = nNumRows;
    m_lstRaces = new CSWRace[m_nNumRaces];

    for (int i = 0; i < m_nNumRaces; i++)
    {
        CExoString sFeatsTable;
        int nStrRef;
        int nValue;
        BOOL bFound;

        p2DA->GetINTEntry(i, "Name", &nStrRef);
        m_lstRaces[i].SetNameStrRef(nStrRef);
        p2DA->GetINTEntry(i, "ConverName", &nStrRef);
        m_lstRaces[i].SetConverNameStrRef(nStrRef);
        p2DA->GetINTEntry(i, "ConverNameLower", &nStrRef);
        m_lstRaces[i].SetConverNameLowerStrRef(nStrRef);
        p2DA->GetINTEntry(i, "NamePlural", &nStrRef);
        m_lstRaces[i].SetNamePluralStrRef(nStrRef);
        p2DA->GetINTEntry(i, "Description", &nStrRef);
        m_lstRaces[i].SetDescriptionStrRef(nStrRef);
        bFound = p2DA->GetINTEntry(i, "Biography", &nStrRef);
        if (bFound)
        {
            m_lstRaces[i].SetBiographyStrRef(nStrRef);
        }

        bFound = p2DA->GetINTEntry(i, "Favored", &nValue);
        if (bFound)
        {
            m_lstRaces[i].SetFavoredClass(nValue);
        }
        bFound = p2DA->GetINTEntry(i, "PlayerRace", &nValue);
        if (bFound)
        {
            m_lstRaces[i].SetPlayerRace(nValue != 0);
        }

        p2DA->GetINTEntry(i, "STRAdjust", &nValue);
        m_lstRaces[i].SetStrengthAdjust(nValue);
        p2DA->GetINTEntry(i, "DEXAdjust", &nValue);
        m_lstRaces[i].SetDexterityAdjust(nValue);
        p2DA->GetINTEntry(i, "INTAdjust", &nValue);
        m_lstRaces[i].SetIntelligenceAdjust(nValue);
        p2DA->GetINTEntry(i, "CHAAdjust", &nValue);
        m_lstRaces[i].SetCharismaAdjust(nValue);
        p2DA->GetINTEntry(i, "WISAdjust", &nValue);
        m_lstRaces[i].SetWisdomAdjust(nValue);
        p2DA->GetINTEntry(i, "CONAdjust", &nValue);
        m_lstRaces[i].SetConstitutionAdjust(nValue);
        p2DA->GetINTEntry(i, "Endurance", &nValue);
        m_lstRaces[i].SetEnduranceAdjust(nValue);
        p2DA->GetINTEntry(i, "Age", &nValue);
        m_lstRaces[i].SetAge(nValue);
        p2DA->GetINTEntry(i, "Appearance", &nValue);
        m_lstRaces[i].SetAppearance(nValue);

        bFound = p2DA->GetCExoStringEntry(i, "FeatsTable", &sFeatsTable);
        if (bFound)
        {
            m_lstRaces[i].LoadFeatsTable(sFeatsTable);
        }
    }

    delete p2DA;
}
// PC 0x005D8460 GOG 0x005D84D0 Xbox 0x000A5700
CSWRules::~CSWRules()
{
    if (m_p2DArrays != 0)
    {
        m_p2DArrays->UnLoad2DArrays();
        delete m_p2DArrays;
        m_p2DArrays = 0;
    }
    if (m_pBaseItemArray != 0)
    {
        delete m_pBaseItemArray;
        m_pBaseItemArray = 0;
    }
    if (m_pSpellArray != 0)
    {
        delete m_pSpellArray;
        m_pSpellArray = 0;
    }
    if (m_lstFeats != 0)
    {
        delete[] m_lstFeats;
        m_lstFeats = 0;
    }
    if (m_pFeatIndices != 0)
    {
        delete[] m_pFeatIndices;
        m_pFeatIndices = 0;
    }
    if (m_lstClasses != 0)
    {
        delete[] m_lstClasses;
        m_lstClasses = 0;
    }
    if (m_lstRaces != 0)
    {
        delete[] m_lstRaces;
        m_lstRaces = 0;
    }
    if (m_lstSkills != 0)
    {
        delete[] m_lstSkills;
        m_lstSkills = 0;
    }
    if (m_pMasterFeatStrRefs != 0)
    {
        delete[] m_pMasterFeatStrRefs;
        m_pMasterFeatStrRefs = 0;
    }
    if (m_pMasterFeatDescriptionStrRefs != 0)
    {
        delete[] m_pMasterFeatDescriptionStrRefs;
        m_pMasterFeatDescriptionStrRefs = 0;
    }
    if (m_pMasterFeatIcons != 0)
    {
        delete[] m_pMasterFeatIcons;
        m_pMasterFeatIcons = 0;
    }
}
// PC 0x005D75B0 GOG 0x005D7620 Xbox 0x000A44D0
void CSWRules::LoadSkillInfo()
{
    C2DA* p2DA = new C2DA("Skills", FALSE);
    EXOXBOXVERIFY(p2DA->Load2DArray());

    int nNumRows = p2DA->m_nNumRows;
    m_nNumSkills = nNumRows;
    m_lstSkills = new CSWSkill[m_nNumSkills];

    for (int i = 0; i < m_nNumSkills; i++)
    {
        CExoString sValue;
        int nValue;

        p2DA->GetINTEntry(i, "Name", &nValue);
        m_lstSkills[i].SetNameStrRef(nValue);
        p2DA->GetINTEntry(i, "Description", &nValue);
        m_lstSkills[i].SetDescriptionStrRef(nValue);
        p2DA->GetCExoStringEntry(i, "Icon", &sValue);
        m_lstSkills[i].SetIcon(sValue);
        p2DA->GetINTEntry(i, "Untrained", &nValue);
        m_lstSkills[i].SetUntrained(nValue);
        p2DA->GetCExoStringEntry(i, "KeyAbility", &sValue);
        m_lstSkills[i].SetKeyAbility(ABILITY_STRENGTH);
        if (sValue == "STR")
        {
            m_lstSkills[i].SetKeyAbility(ABILITY_STRENGTH);
        }
        else if (sValue == "DEX")
        {
            m_lstSkills[i].SetKeyAbility(ABILITY_DEXTERITY);
        }
        else if (sValue == "CON")
        {
            m_lstSkills[i].SetKeyAbility(ABILITY_CONSTITUTION);
        }
        else if (sValue == "INT")
        {
            m_lstSkills[i].SetKeyAbility(ABILITY_INTELLIGENCE);
        }
        else if (sValue == "WIS")
        {
            m_lstSkills[i].SetKeyAbility(ABILITY_WISDOM);
        }
        else if (sValue == "CHA")
        {
            m_lstSkills[i].SetKeyAbility(ABILITY_CHARISMA);
        }
        p2DA->GetINTEntry(i, "ArmorCheckPenalty", &nValue);
        m_lstSkills[i].SetArmorCheckPenalty(nValue);
        p2DA->GetINTEntry(i, "AllClassesCanUse", &nValue);
        m_lstSkills[i].SetAllClassesCanUse(nValue);
        p2DA->GetINTEntry(i, "Category", &nValue);
        m_lstSkills[i].SetCategory(nValue);
        p2DA->GetINTEntry(i, "MaxCR", &nValue);
        m_lstSkills[i].SetMaxCR(nValue);
        p2DA->GetINTEntry(i, "HostileSkill", &nValue);
        m_lstSkills[i].SetHostileSkill(nValue);
        p2DA->GetINTEntry(i, "NPCCanUse", &nValue);
        m_lstSkills[i].SetNPCCanUse(nValue);
        p2DA->GetINTEntry(i, "DroidCanUse", &nValue);
        m_lstSkills[i].SetDroidCanUse(nValue);
    }

    delete p2DA;
}
// PC 0x005D7B80 GOG 0x005D7BF0 Xbox 0x000A2260
unsigned short CSWRules::RollDice(unsigned char nDice, unsigned char nDie)
{
    int nRolls = nDice;
    unsigned short nResult = 0;

    if (nRolls > 0)
    {
        do
        {
            nResult += rand() % nDie + 1;
            nRolls--;
        } while (nRolls != 0);
    }

    return nResult;
}
// PC 0x005D7BB0 GOG 0x005D7C20 Xbox 0x000A2290
unsigned char CSWRules::GetMetaMagicLevelCost(unsigned char nMetaMagic)
{
    switch (nMetaMagic)
    {
    case 1:
        return 2;
    case 2:
    case 16:
    case 32:
        return 1;
    case 4:
        return 3;
    case 8:
        return 4;
    default:
        return 0;
    }
}

// Dead code: not in the PC executable
BOOL CSWRules::IsFeatUseable(unsigned char nWisdom, unsigned short nFeat)
{
    return nWisdom >= GetFeat(nFeat)->m_nMinWisdom;
}
// PC 0x005D7C20 GOG 0x005D7C90 Xbox 0x000A4980
CSWFeat* CSWRules::GetFeat(unsigned short nFeat)
{
    if (nFeat < m_nNumFeats)
    {
        if (m_lstFeats[nFeat].m_bAvailable)
        {
            return &m_lstFeats[nFeat];
        }
    }
    return NULL;
}

// Dead code: not in the PC executable
CExoString CSWRules::GetMasterFeatNameText(char nMasterFeat)
{
    STR_RES strRes;
    g_pTlkTable->Fetch(m_pMasterFeatStrRefs[nMasterFeat], strRes, CTlkTable::GENDER_MALE);
    return strRes.m_sString;
}

// Dead code: not in the PC executable
CExoString CSWRules::GetMasterFeatDescriptionText(char nMasterFeat)
{
    STR_RES strRes;
    g_pTlkTable->Fetch(m_pMasterFeatDescriptionStrRefs[nMasterFeat], strRes, CTlkTable::GENDER_MALE);
    return strRes.m_sString;
}

// Dead code: not in the PC executable
CResRef CSWRules::GetMasterFeatIcon(char nMasterFeat)
{
    return m_pMasterFeatIcons[nMasterFeat];
}
// PC 0x005D7C50 GOG 0x005D7CC0 Xbox 0x000A2300
int CSWRules::GetDifficultyOption(int nOption, int nDifficulty)
{
    return m_aDifficultyOptions[nDifficulty * 6 + nOption];
}
// PC 0x005D7C70 GOG 0x005D7CE0 Xbox 0x000A2320
void CSWRules::LoadDifficultyInfo()
{
    C2DA* p2DA = new C2DA("DiffSettings", FALSE);
    int nResult;

    p2DA->Load2DArray();
    int nDifficulty = 1;
    do
    {
        int nOption = 0;
        do
        {
            m_aDifficultyOptions[(nDifficulty - 1) * 6 + nOption] =
                p2DA->GetINTEntry(nOption, nDifficulty, &nResult) ? nResult : 0;
            nOption++;
        } while (nOption < 6);
        nDifficulty++;
    } while (nDifficulty <= 5);
    delete p2DA;
}
// PC 0x005D8600 GOG 0x005D8670 Xbox 0x000A29F0
void CSWRules::LoadFeatInfo()
{
    C2DA* p2DA = new C2DA("Feat", FALSE);
#ifdef _XBOX
    EXOXBOXASSERT(p2DA->Load2DArray());
#else
    EXOXBOXVERIFY(p2DA->Load2DArray());
#endif

    int nNumRows = p2DA->m_nNumRows;
    m_nNumFeats = nNumRows;
    m_lstFeats = new CSWFeat[m_nNumFeats];
    m_pFeatIndices = new unsigned short[m_nNumFeats];
    m_nNumFeatEntries = 0;

    for (int i = 0; i < m_nNumFeats; i++)
    {
        CExoString sIcon;
        int nStrRef;
        int nValue;

        CExoString sNameColumn("Name");
        if (p2DA->GetColumnIndex(sNameColumn) == -1)
        {
            sNameColumn = "Feat";
        }

        if (p2DA->GetINTEntry(i, sNameColumn, &nStrRef))
        {
            m_pFeatIndices[m_nNumFeatEntries] = i;
            m_nNumFeatEntries++;

            m_lstFeats[i].SetNameStrRef(nStrRef);
            p2DA->GetINTEntry(i, "Description", &nStrRef);
            m_lstFeats[i].SetDescriptionStrRef(nStrRef);

            if (p2DA->GetCExoStringEntry(i, "Icon", &sIcon))
            {
#ifdef _XBOX
                m_lstFeats[i].SetIcon((char*)sIcon.CStr());
#else
                CResRef cIcon((char*)sIcon.CStr());
                m_lstFeats[i].SetIcon(cIcon);
#endif
            }

            p2DA->GetINTEntry(i, "Category", &nValue);
            m_lstFeats[i].SetCategory(nValue);
            p2DA->GetINTEntry(i, "MaxCR", &nValue);
            m_lstFeats[i].SetMaxCR(nValue);
            p2DA->GetINTEntry(i, "MinAttackBonus", &nValue);
            m_lstFeats[i].SetMinAttackBonus(nValue);
            p2DA->GetINTEntry(i, "MinCharLevel", &nValue);
            m_lstFeats[i].SetMinCharLevel(nValue);
            p2DA->GetINTEntry(i, "MinSTR", &nValue);
            m_lstFeats[i].SetMinStrength(nValue);
            p2DA->GetINTEntry(i, "MinDEX", &nValue);
            m_lstFeats[i].SetMinDexterity(nValue);
            p2DA->GetINTEntry(i, "MinINT", &nValue);
            m_lstFeats[i].SetMinIntelligence(nValue);
            p2DA->GetINTEntry(i, "MinWIS", &nValue);
            m_lstFeats[i].SetMinWisdom(nValue);

            if (p2DA->GetINTEntry(i, "PrereqFeat1", &nValue))
            {
                m_lstFeats[i].SetPrereqFeat1(nValue);
            }
            if (p2DA->GetINTEntry(i, "PrereqFeat2", &nValue))
            {
                m_lstFeats[i].SetPrereqFeat2(nValue);
            }

            CExoString sOrReqFeat;
            for (int nOrReq = 0; nOrReq < CSWFeat::MAX_OR_PREREQ_FEATS; nOrReq++)
            {
                sOrReqFeat = "OrReqFeat";
                sOrReqFeat = sOrReqFeat + nOrReq;
                if (p2DA->GetINTEntry(i, sOrReqFeat, &nValue))
                {
                    m_lstFeats[i].SetOrPrereqFeat(nOrReq, nValue);
                }
            }

            if (p2DA->GetINTEntry(i, "REQSKILL", &nValue))
            {
                m_lstFeats[i].SetRequiredSkill(nValue);
            }
            if (p2DA->GetINTEntry(i, "SUCCESSOR", &nValue))
            {
                m_lstFeats[i].SetSuccessor(nValue);
            }
            if (p2DA->GetINTEntry(i, "HANDMAIDEN", &nValue))
            {
                m_lstFeats[i].SetHandmaiden(nValue);
            }
            if (p2DA->GetINTEntry(i, "BAODUR", &nValue))
            {
                m_lstFeats[i].SetBaoDur(nValue);
            }
            if (p2DA->GetINTEntry(i, "HANHARR", &nValue))
            {
                m_lstFeats[i].SetHanharr(nValue);
            }
            if (p2DA->GetINTEntry(i, "HK47", &nValue))
            {
                m_lstFeats[i].SetHK47(nValue);
            }
            if (p2DA->GetINTEntry(i, "G0T0", &nValue))
            {
                m_lstFeats[i].SetG0T0(nValue);
            }
            if (p2DA->GetINTEntry(i, "ATTON", &nValue))
            {
                m_lstFeats[i].SetAtton(nValue);
            }
            if (p2DA->GetINTEntry(i, "KREIA", &nValue))
            {
                m_lstFeats[i].SetKreia(nValue);
            }

            p2DA->GetINTEntry(i, "GainMultiple", &nValue);
            m_lstFeats[i].SetGainMultiple(nValue == 1);

            p2DA->GetINTEntry(i, "MinSpellLvl", &nValue);
            m_lstFeats[i].SetMinSpellLevel(0);
            p2DA->GetINTEntry(i, "AllClassesCanUse", &nValue);
            m_lstFeats[i].SetAllClassesCanUse(nValue);

            if (p2DA->GetINTEntry(i, "SpellId", &nValue))
            {
                m_lstFeats[i].SetSpellId(nValue);
            }
            if (p2DA->GetINTEntry(i, "UsesPerDay", &nValue))
            {
                m_lstFeats[i].SetUsesPerDay(nValue);
            }
            if (p2DA->GetINTEntry(i, "MASTERFEAT", &nValue))
            {
                m_lstFeats[i].SetMasterFeat(nValue);
            }
            else
            {
                m_lstFeats[i].SetMasterFeat(CSWFeat::MASTER_FEAT_NONE);
            }
            if (p2DA->GetINTEntry(i, "TargetSelf", &nValue))
            {
                m_lstFeats[i].SetTargetSelf(nValue);
            }

            p2DA->GetINTEntry(i, "HostileFeat", &nValue);
            m_lstFeats[i].SetHostileFeat(nValue);
        }
        else
        {
            m_lstFeats[i].SetAvailable(FALSE);
        }
    }

    delete p2DA;

    p2DA = new C2DA("MasterFeats", FALSE);
    EXOXBOXVERIFY(p2DA->Load2DArray());

    nNumRows = p2DA->m_nNumRows;
    m_nNumMasterFeats = nNumRows;
    m_pMasterFeatStrRefs = new unsigned long[m_nNumMasterFeats];
    m_pMasterFeatDescriptionStrRefs = new unsigned long[m_nNumMasterFeats];
    m_pMasterFeatIcons = new CResRef[m_nNumMasterFeats];

    int nStrRef;
    CExoString sIcon;
    for (int j = 0; j < m_nNumMasterFeats; j++)
    {
        p2DA->GetINTEntry(j, "STRREF", &nStrRef);
        m_pMasterFeatStrRefs[j] = nStrRef;
        p2DA->GetINTEntry(j, "DESCRIPTION", &nStrRef);
        m_pMasterFeatDescriptionStrRefs[j] = nStrRef;
        p2DA->GetCExoStringEntry(j, "ICON", &sIcon);
        m_pMasterFeatIcons[j] = (char*)sIcon.CStr();
    }

    delete p2DA;
}
// PC 0x005D7D30 GOG 0x005D7DA0 Xbox 0x000A23B0
int CSWRules::GetWeightedDamageAmount(int nMinimum, int nMaximum, BOOL nCritical,
                                      BOOL nMultiplier, int nChance)
{
    int nResult;

    if (nCritical == 1)
    {
        if (nChance != 0)
        {
            if (nChance * nMaximum / 100 == nMaximum)
            {
                return nMaximum;
            }
            nResult = nMinimum +
                      nMaximum * (nChance + rand() % (100 - nChance)) / 100;
            return (nResult < nMaximum) ? nResult : nMaximum;
        }
        return nMinimum;
    }
    if (nMultiplier != 1 || nChance == 0)
    {
        return nMinimum;
    }
    if (nChance < 100)
    {
        nResult = nMinimum - nMaximum * (100 - nChance) / 100;
        return (nResult >= 1) ? nResult : 1;
    }
    if (nChance == 100)
    {
        return nMinimum;
    }
    return nMinimum + nMaximum * (rand() % (nChance - 100)) / 100;
}
// PC 0x005D9530 GOG 0x005D95A0 Xbox 0x000A49B0
CCombatInformation::CCombatInformation()
{
    m_nNumAttacks = 0;
    m_nOnHandAttackMod = 0;
    m_nOnHandDamageMod = 0;
    m_nOffHandAttackMod = 0;
    m_nOffHandDamageMod = 0;
    m_nOffHandWeaponEquipped = 0;
    m_nForceResistance = 0;
    m_nArcaneSpellFailure = 0;
    m_nArmorCheckPenalty = 0;
    m_nUnarmedDamageDice = 1;
    m_nUnarmedDamageDie = 4;
    m_nOnHandCriticalRange = 0;
    m_nOnHandCriticalMultiplier = 2;
    m_nOffHandCriticalRange = 0;
    m_nOffHandCriticalMultiplier = 2;
    m_oidRightEquipped = OBJECT_INVALID;
    m_oidLeftEquipped = OBJECT_INVALID;
    m_sLeftString = "";
    m_sRightString = "";
    m_nDamageDice = 0;
    m_nDamageDie = 0;
}
// PC 0x005D9600 GOG 0x005D9670 Xbox 0x000A4B30
BOOL CCombatInformation::LoadData(CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct cCombatStruct;
    CResStruct cListElement;
    BOOL bSuccess;
    CResList cList;
    int i;

    if (!pGFF->GetStructFromStruct(&cCombatStruct, pStruct, "CombatInfo"))
    {
        return FALSE;
    }

    m_nNumAttacks = pGFF->ReadFieldBYTE(&cCombatStruct, "NumAttacks", bSuccess,
                                        GetNumAttacks());
    m_nOnHandAttackMod = pGFF->ReadFieldCHAR(&cCombatStruct, "OnHandAttackMod",
                                             bSuccess, GetOnHandAttackMod());
    m_nOnHandDamageMod = pGFF->ReadFieldCHAR(&cCombatStruct, "OnHandDamageMod",
                                             bSuccess, GetOnHandDamageMod());
    m_nOffHandAttackMod = pGFF->ReadFieldCHAR(
        &cCombatStruct, "OffHandAttackMod", bSuccess, GetOffHandAttackMod());
    m_nOffHandDamageMod = pGFF->ReadFieldCHAR(
        &cCombatStruct, "OffHandDamageMod", bSuccess, GetOffHandDamageMod());
    m_nForceResistance = pGFF->ReadFieldBYTE(&cCombatStruct, "ForceResistance",
                                             bSuccess, GetForceResistance());
    pGFF->ReadFieldBYTE(&cCombatStruct, "ArcaneSpellFail", bSuccess,
                        GetArcaneSpellFailure());
    m_nArmorCheckPenalty = pGFF->ReadFieldBYTE(
        &cCombatStruct, "ArmorCheckPen", bSuccess, GetArmorCheckPenalty());
    m_nUnarmedDamageDice = pGFF->ReadFieldBYTE(
        &cCombatStruct, "UnarmedDamDice", bSuccess, GetUnarmedDamageDice());
    m_nUnarmedDamageDie = pGFF->ReadFieldBYTE(&cCombatStruct, "UnarmedDamDie",
                                              bSuccess, GetUnarmedDamageDie());
    m_nOnHandCriticalRange = pGFF->ReadFieldBYTE(
        &cCombatStruct, "OnHandCritRng", bSuccess, GetOnHandCriticalRange());
    m_nOnHandCriticalMultiplier =
        pGFF->ReadFieldBYTE(&cCombatStruct, "OnHandCritMult", bSuccess,
                            GetOnHandCriticalMultiplier());
    m_nOffHandWeaponEquipped =
        pGFF->ReadFieldBYTE(&cCombatStruct, "OffHandWeaponEq", bSuccess,
                            GetOffHandWeaponEquipped());
    m_nOffHandCriticalRange = pGFF->ReadFieldBYTE(
        &cCombatStruct, "OffHandCritRng", bSuccess, GetOffHandCriticalRange());
    m_nOffHandCriticalMultiplier =
        pGFF->ReadFieldBYTE(&cCombatStruct, "OffHandCritMult", bSuccess,
                            GetOffHandCriticalMultiplier());
    m_oidLeftEquipped = pGFF->ReadFieldDWORD(&cCombatStruct, "LeftEquip",
                                             bSuccess, GetLeftEquipped());
    m_oidRightEquipped = pGFF->ReadFieldDWORD(&cCombatStruct, "RightEquip",
                                              bSuccess, GetRightEquipped());
    m_sLeftString =
        pGFF->ReadFieldCExoString(&cCombatStruct, "LeftString", bSuccess, "");
    m_sRightString =
        pGFF->ReadFieldCExoString(&cCombatStruct, "RightString", bSuccess, "");
    m_nDamageDice =
        pGFF->ReadFieldBYTE(&cCombatStruct, "DamageDice", bSuccess, 0);
    m_nDamageDie =
        pGFF->ReadFieldBYTE(&cCombatStruct, "DamageDie", bSuccess, 0);

    if (pGFF->GetList(&cList, pStruct, "AttackList") == TRUE)
    {
        for (i = 0; i < (int)pGFF->GetListCount(&cList); i++)
        {
            pGFF->GetListElement(&cListElement, &cList, i);
            CCombatInformationNode* pNode = new CCombatInformationNode;
            pNode->m_nModifier =
                pGFF->ReadFieldCHAR(&cListElement, "Modifier", bSuccess, 0);
            pNode->m_nWeaponWield =
                pGFF->ReadFieldBYTE(&cListElement, "WeaponWield", bSuccess, 0);
            pNode->m_nVersusGoodEvil = pGFF->ReadFieldBYTE(
                &cListElement, "VersusGoodEvil", bSuccess, 0);
            pNode->m_nVersusRace = pGFF->ReadFieldBYTE(
                &cListElement, "VersusRace", bSuccess, g_pRules->GetNumRaces());
            m_pAttackList.Add(pNode);
        }
    }

    if (pGFF->GetList(&cList, pStruct, "DamageList") == TRUE)
    {
        for (i = 0; i < (int)pGFF->GetListCount(&cList); i++)
        {
            pGFF->GetListElement(&cListElement, &cList, i);
            CCombatInformationNode* pNode = new CCombatInformationNode;
            pNode->m_nModifier =
                pGFF->ReadFieldCHAR(&cListElement, "Modifier", bSuccess, 0);
            pNode->m_nModifierType =
                pGFF->ReadFieldBYTE(&cListElement, "ModifierType", bSuccess, 0);
            pNode->m_nWeaponWield =
                pGFF->ReadFieldBYTE(&cListElement, "WeaponWield", bSuccess, 0);
            pNode->m_nVersusGoodEvil = pGFF->ReadFieldBYTE(
                &cListElement, "VersusGoodEvil", bSuccess, 0);
            pNode->m_nVersusRace = pGFF->ReadFieldBYTE(
                &cListElement, "VersusRace", bSuccess, g_pRules->GetNumRaces());
            m_pDamageList.Add(pNode);
        }
    }

    return TRUE;
}
// PC 0x005D9CB0 GOG 0x005D9D20
CCombatInformation& CCombatInformation::operator=(CCombatInformation& cInfo)
{
    if (this == &cInfo)
    {
        return *this;
    }

    m_nNumAttacks = cInfo.m_nNumAttacks;
    m_nOnHandAttackMod = cInfo.m_nOnHandAttackMod;
    m_nOnHandDamageMod = cInfo.m_nOnHandDamageMod;
    m_nOffHandAttackMod = cInfo.m_nOffHandAttackMod;
    m_nOffHandDamageMod = cInfo.m_nOffHandDamageMod;
    m_nOffHandWeaponEquipped = cInfo.m_nOffHandWeaponEquipped;
    m_nForceResistance = cInfo.m_nForceResistance;
    m_nArcaneSpellFailure = cInfo.m_nArcaneSpellFailure;
    m_nArmorCheckPenalty = cInfo.m_nArmorCheckPenalty;
    m_nUnarmedDamageDice = cInfo.m_nUnarmedDamageDice;
    m_nUnarmedDamageDie = cInfo.m_nUnarmedDamageDie;
    m_nOnHandCriticalRange = cInfo.m_nOnHandCriticalRange;
    m_nOnHandCriticalMultiplier = cInfo.m_nOnHandCriticalMultiplier;
    m_nOffHandCriticalRange = cInfo.m_nOffHandCriticalRange;
    m_nOffHandCriticalMultiplier = cInfo.m_nOffHandCriticalMultiplier;
    m_oidLeftEquipped = cInfo.m_oidLeftEquipped;
    m_oidRightEquipped = cInfo.m_oidRightEquipped;

    CExoArrayList<CCombatInformationNode*>* pAttackList = &m_pAttackList;

    if (pAttackList->element != 0)
    {
        delete pAttackList->element;
        pAttackList->element = 0;
        pAttackList->array_size = 0;
    }
    pAttackList->num = 0;
    if (m_pDamageList.element != 0)
    {
        delete m_pDamageList.element;
        m_pDamageList.element = 0;
        m_pDamageList.array_size = 0;
    }
    m_pDamageList.num = 0;

    for (int i = 0; i < cInfo.m_pAttackList.num; i++)
    {
        CCombatInformationNode* pNode = new CCombatInformationNode;
        *pNode = *cInfo.m_pAttackList.element[i];
        if (pAttackList->num == pAttackList->array_size)
        {
            pAttackList->Allocate(pAttackList->array_size != 0
                                      ? pAttackList->array_size * 2
                                      : 16);
        }
        pAttackList->element[pAttackList->num++] = pNode;
    }
    for (int i = 0; i < cInfo.m_pDamageList.num; i++)
    {
        CCombatInformationNode* pNode = new CCombatInformationNode;
        *pNode = *cInfo.m_pDamageList.element[i];
        if (m_pDamageList.num == m_pDamageList.array_size)
        {
            m_pDamageList.Allocate(
                m_pDamageList.array_size != 0 ? m_pDamageList.array_size * 2 : 16);
        }
        m_pDamageList.element[m_pDamageList.num++] = pNode;
    }

    return *this;
}

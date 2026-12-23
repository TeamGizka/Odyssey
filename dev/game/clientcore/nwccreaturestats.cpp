#include "exobase.h"

#include "exoresman.h"
#include "nwupdatestats.h"
#include "nwccreaturestats.h"
#include "nwscreaturestats.h"
#include "nwportrait.h"
#include "nwspell.h"
#include "nwclass.h"
#include "clientexoappinternal.h"
#include "exotlktable.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "nwsmodule.h"
#include "nwsarea.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "nwccreature.h"
#include "nwcitem.h"
#include <math.h>
#include <string.h>

#define NWCCREATURESTATS_DEBUG 0

static inline void TraceKnownSpells();
static inline void TraceClassInfo();
static inline void TraceCreatureStats();
// PC 0x0064AF10  Xbox 0x000AD8C0
void CSWCCreatureStats::GetMenuInfo(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, unsigned long nTarget,
    unsigned long nAction, int nFlag, unsigned long nObject, float fDistance)
{
    CExoArrayList<unsigned long> lstSpells;
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        short nLevel = m_nGoodEvilAlignment;
        m_aClassInfo[i].GetMenuInfo(lstActions, nTarget, nAction, nLevel, nFlag,
                                    nObject, fDistance);
    }
}
// PC 0x0064AFC0  Xbox 0x000AD970
CSWCCreatureStats::CSWCCreatureStats()
{
    m_sFirstName = "";
    m_sLastName = "";
    m_nRace = CSWRace::CRACE_HUMAN;
    m_nStartingPackage = 0;
    m_nAge = 0;
    m_sSubRace = "";
    m_nSubraceIndex = 0;
    m_cConversation = "";
    m_nGender = 0;
    m_nClassCount = 3;
    SetClass(0, CSWClass::CCLASS_SOLDIER);
    SetClassLevel(0, 1);
    SetClass(1, CSWClass::CCLASS_INVALID);
    SetClassLevel(1, 0);
    m_nClassCount = 1;
    m_nStrength = DEFAULT_ABILITY_SCORE;
    m_nDexterity = DEFAULT_ABILITY_SCORE;
    m_nIntelligence = DEFAULT_ABILITY_SCORE;
    m_nWisdom = DEFAULT_ABILITY_SCORE;
    m_nCharisma = DEFAULT_ABILITY_SCORE;
    m_nConstitution = DEFAULT_ABILITY_SCORE;
    m_aAbilities[ABILITY_STRENGTH] = 0;
    m_aAbilities[ABILITY_DEXTERITY] = 0;
    m_aAbilities[ABILITY_INTELLIGENCE] = 0;
    m_aAbilities[ABILITY_WISDOM] = 0;
    m_aAbilities[ABILITY_CHARISMA] = 0;
    m_aAbilities[ABILITY_CONSTITUTION] = 0;
    m_nDexterityBonus = 0;
    m_aBaseAbilities[0] = 0;
    m_aBaseAbilities[1] = 0;
    m_aBaseAbilities[2] = 0;
    m_aBaseAbilities[3] = 0;
    m_aBaseAbilities[4] = 0;
    m_aBaseAbilities[5] = 0;
    m_nArmorClass = 0;
    m_nHitPointsBase = 0;
    m_nHitPointBonus = 0;
    m_nMaxHitPoints = 0;
    m_nCurrentHitPoints = 0;
    m_nMovementRate[0] = 0;
    m_fChallengeRating = 6.0f;
    m_nExperience = 0;
    m_nFortitudeSave = 0;
    m_nWillSave = 0;
    m_nReflexSave = 0;
    m_nGoodEvilAlignment = NEUTRAL_GOOD_EVIL_ALIGNMENT;
    m_bUseMonkAttackTables = FALSE;
    m_nBaseAttackBonus = 0;
    m_nAppearance = m_nRace;
    m_pSkillRanks = new char[g_pRules->m_nNumSkills];
    m_pSkillRanksBase = new char[g_pRules->m_nNumSkills];
    memset(m_pSkillRanks, 0, g_pRules->m_nNumSkills);
    memset(m_pSkillRanksBase, 0, g_pRules->m_nNumSkills);
    m_pCombatInformation = new CCombatInformation;
    m_bOwnsCombatInformation = FALSE;
    m_nPortraitId = PORTRAIT_ID_RESERVED_FFFF;
    m_nMaxForcePoints = 0;
    m_nForcePointsBase = 0;
    m_nCurrentForcePoints = 0;
    m_nForcePointBonus = 0;
    m_nColorSkin = 0;
    m_nColorHair = 0;
    m_nColorTattoo1 = 0;
    m_nColorTattoo2 = 0;
    m_nPhenotype = 0;
    m_nAppearanceHead = 0;
    m_nTail = 0;
    m_nWings = 0;
    m_nDuplicatingHead = 0xFF;
    m_bUseBackupHead = FALSE;
}
// PC 0x006475C0  Xbox 0x000A9ED0
CSWCStats_SpellLikeAbility::CSWCStats_SpellLikeAbility()
{
    m_nSpell = 0;
    m_bReady = TRUE;
    m_nCasterLevel = 0;
}
// PC 0x006475E0  Xbox 0x000A9EF0
void CSWCCreatureStats::ClearSkills()
{
    memset(m_pSkillRanks, 0, g_pRules->m_nNumSkills);
    memset(m_pSkillRanksBase, 0, g_pRules->m_nNumSkills);
}
// PC 0x00647630  Xbox 0x000A9F40
char CSWCCreatureStats::CalcStatModifier(unsigned char nScore)
{
    return (int)floor(nScore * 0.5) - 5;
}
// Dead code: not in the PC executable
unsigned char CSWCCreatureStats::GetCasterLevel(unsigned char nClass)
{
    if (nClass >= 2)
    {
        return 0;
    }
    if (g_pRules->m_lstClasses[GetClass(nClass)].m_bSpellCaster)
    {
        return GetClassLevel(nClass);
    }
    return 0;
}
// PC 0x00647660  Xbox 0x000A9F70
CExoString CSWCCreatureStats::GetRaceString()
{
    if (m_sSubRace == CExoString(""))
    {
        return g_pRules->m_lstRaces[m_nRace].GetNameText();
    }

    return m_sSubRace;
}

// Dead code: not in the PC executable
int CSWCCreatureStats::GetCreatureChallengeRating(CSWCCreature* pCreature)
{
    CSWCCreatureStats* pStats = pCreature->GetStats();
    float fChallengeRating = pStats->m_fChallengeRating;
    if (fChallengeRating == 0.0f)
    {
        fChallengeRating = (float)pStats->GetLevel() + 5.0f;
    }
    return GetChallengeRatingbyCR(fChallengeRating);
}

// Dead code: not in the PC executable
int CSWCCreatureStats::GetChallengeRatingbyCR(float fChallengeRating)
{
    int nLevel = GetLevel();
    int nRating;

    if (fChallengeRating >= 1.0f)
    {
        nRating = (int)fChallengeRating + 5;
    }
    else if (fChallengeRating < 0.15f)
    {
        nRating = 1;
    }
    else if (fChallengeRating >= 0.15f && fChallengeRating < 0.2f)
    {
        nRating = 2;
    }
    else if (fChallengeRating >= 0.2f && fChallengeRating < 0.3f)
    {
        nRating = 3;
    }
    else if (fChallengeRating >= 0.3f && fChallengeRating < 0.45f)
    {
        nRating = 4;
    }
    else
    {
        nRating = 5;
    }

    if (nRating < nLevel)
    {
        return 0;
    }
    if (nRating < nLevel + 2)
    {
        return 1;
    }
    if (nRating < nLevel + 4)
    {
        return 2;
    }
    if (nRating < nLevel + 6)
    {
        return 3;
    }
    if (nRating < nLevel + 8)
    {
        return 4;
    }
    if (nRating < nLevel + 10)
    {
        return 5;
    }
    return 6;
}

// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetCreatureChallengeRatingColor(CSWCCreature* pCreature)
{
    return "";
}

// PC 0x00647720  Xbox 0x000AA030
short CSWCCreatureStats::GetArmorClass(int nType)
{
    return m_nArmorClass;
}
// PC 0x00647730  Xbox 0x000AA040
unsigned char CSWCCreatureStats::GetClass(unsigned char nIndex)
{
    if (nIndex >= 2)
    {
        return 0xFF;
    }
    return m_aClassInfo[nIndex].m_nClass;
}

inline unsigned char CSWCCreatureStats::GetClassLeveledUpIn()
{
    return GetClass(m_nClassCount - 1);
}
// PC 0x00647750  Xbox 0x000AA060
unsigned char CSWCCreatureStats::GetClassLevel(unsigned char nIndex)
{
    if (nIndex >= 2)
    {
        return 0;
    }
    return m_aClassInfo[nIndex].m_nLevel;
}

// Dead code: not in the PC executable
int CSWCCreatureStats::GetExpNeededForLevelUp()
{
    return g_pRules->GetExperienceForLevel(GetLevel());
}

// PC 0x00647770  Xbox 0x000AA080
void CSWCCreatureStats::SetClass(unsigned char nIndex, unsigned char nClass)
{
    if (nIndex < 2)
    {
        m_aClassInfo[nIndex].m_nClass = nClass;
    }
}
// PC 0x00647790  Xbox 0x000AA0A0
void CSWCCreatureStats::SetClassLevel(unsigned char nIndex,
                                      unsigned char nLevel)
{
    if (nIndex < 2)
    {
        m_aClassInfo[nIndex].m_nLevel = nLevel;
    }
}
// PC 0x006477B0  Xbox 0x000AA0C0
char CSWCCreatureStats::GetSkillRank(unsigned short nSkill)
{
    if (nSkill >= g_pRules->m_nNumSkills)
    {
        return 0;
    }
    return m_pSkillRanks[nSkill];
}
// PC 0x006477E0  Xbox 0x000AA0F0
BOOL CSWCCreatureStats::GetCanUseSkill(unsigned short nSkill)
{
    if (nSkill >= g_pRules->m_nNumSkills)
    {
        return FALSE;
    }

    if (g_pRules->m_lstSkills[nSkill].m_bUntrained)
    {
        for (unsigned char i = 0; i < m_nClassCount; i++)
        {
            if (g_pRules->m_lstClasses[GetClass(i)].IsSkillUseable(nSkill))
            {
                return TRUE;
            }
        }
        return FALSE;
    }

    return GetSkillRankBase(nSkill) > 0;
}
// PC 0x006478A0  Xbox 0x000AA1B0
void CSWCLevelUpStats::SetINTBase(unsigned char nValue)
{
    m_aAbilities[3] = nValue;
    m_nIntelligence =
        nValue + g_pRules->m_lstRaces[m_nRace].m_nIntelligenceAdjust;
}
// PC 0x006478D0  Xbox 0x000AA1E0
void CSWCLevelUpStats::SetCHABase(unsigned char nValue)
{
    m_aAbilities[5] = nValue;
    m_nCharisma = nValue + g_pRules->m_lstRaces[m_nRace].m_nCharismaAdjust;
}
// PC 0x00647900  Xbox 0x000AA210
int CSWCLevelUpStats::GetSkillPointCostForSkillRank(unsigned short nSkill,
                                                    BOOL bIncrease)
{
    BOOL bUseable = FALSE;
    BOOL bClassSkill = FALSE;
    int nCost = 0;

    CSWSkill* pSkill = &g_pRules->m_lstSkills[nSkill];
    if (pSkill == NULL)
    {
        return 0;
    }

    if (pSkill->m_bAllClassesCanUse)
    {
        bUseable = TRUE;
    }

    for (int i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL && pClass->IsSkillUseable(nSkill))
        {
            bUseable = TRUE;
            if (pClass->IsSkillClassSkill(nSkill))
            {
                bClassSkill = TRUE;
                break;
            }
        }
    }

    if (bUseable)
    {
        nCost = bClassSkill ? 1 : 2;
        if (!bIncrease)
        {
            nCost = -nCost;
        }
    }

    return nCost;
}
// PC 0x006479F0  Xbox 0x000AA300
int CSWCLevelUpStats::GetBaseAttackBonus()
{
    unsigned char nBonus = 0;
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        nBonus +=
            g_pRules->m_lstClasses[GetClass(i)].GetAttackBonus(GetClassLevel(i));
    }
    return nBonus;
}
// PC 0x00647A80  Xbox 0x000AA390
short CSWCCreatureStats::GetMaxHitPoints()
{
    return m_nMaxHitPoints;
}
// PC 0x0064B2D0  Xbox 0x000ADC90
CSWCLevelUpStats::CSWCLevelUpStats()
{
    m_nCreationStage = 30;
    m_nSkillPoints = 0;
    SetSTRBase(8);
    SetDEXBase(8, FALSE);
    SetINTBase(8);
    SetWISBase(8);
    SetCHABase(8);
    SetCONBase(8);
}
// PC 0x00649E40  Xbox 0x000AC7E0
CSWCCreatureStats::~CSWCCreatureStats()
{
    if (m_pSkillRanks != NULL)
    {
        delete[] m_pSkillRanks;
        m_pSkillRanks = NULL;
    }
    if (m_pSkillRanksBase != NULL)
    {
        delete[] m_pSkillRanksBase;
        m_pSkillRanksBase = NULL;
    }
    ClearFeats();
    if (m_pCombatInformation != NULL)
    {
        delete m_pCombatInformation;
        m_pCombatInformation = NULL;
    }
}
// PC 0x00649F90  Xbox 0x000AC930
void CSWCCreatureStats::AddKnownSpell(unsigned char nClass,
                                      unsigned long nSpell)
{
    if (nClass < 2)
    {
        if (g_pRules->m_pSpellArray->GetSpell(nSpell) != NULL)
        {
            m_aClassInfo[nClass].AddKnownSpell(0, nSpell);
        }
    }
}
// PC 0x00647A90  Xbox 0x000AA3A0
void CSWCCreatureStats::SetCombatInformation(CCombatInformation* pInfo)
{
    if (m_pCombatInformation != NULL)
    {
        delete m_pCombatInformation;
    }
    if (!m_bOwnsCombatInformation)
    {
        m_bOwnsCombatInformation = TRUE;
    }
    m_pCombatInformation = pInfo;
}
// Dead code: not in the PC executable
int CSWCCreatureStats::GetNumOnHandAttacks()
{
    if (m_pCombatInformation != NULL)
    {
        return m_pCombatInformation->GetNumAttacks();
    }
    return 0;
}
// Dead code: not in the PC executable
int CSWCCreatureStats::GetNumOffHandAttacks()
{
    if (m_pCombatInformation != NULL &&
        m_pCombatInformation->GetOffHandWeaponEquipped() == 1)
    {
        return 1;
    }
    return 0;
}

// Dead code: not in the PC executable
int CSWCCreatureStats::GetModifiedAttackValue(int nAttack)
{
    if (m_pCombatInformation != NULL)
    {
        if (m_bUseMonkAttackTables)
        {
            return GetBaseAttackBonus() - 3 * nAttack;
        }
        return GetBaseAttackBonus() - 5 * nAttack;
    }
    return 0;
}

// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetGeneralAttackBonusString(CSWCCreature* pCreature, BOOL bOffHand)
{
    CExoString sAttack = "";
    if (m_pCombatInformation != NULL)
    {
        int nBonus = 0;
        for (int i = 0; i < m_pCombatInformation->m_pAttackList.num; i++)
        {
            CCombatInformationNode* pNode = m_pCombatInformation->m_pAttackList[i];
            if ((pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_MISC ||
                 pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_UNARMED ||
                 pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_ONHAND ||
                 pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_OFFHAND) &&
                pNode->m_nVersusRace == g_pRules->m_nNumRaces && pNode->m_nVersusGoodEvil == 0)
            {
                if ((bOffHand && pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_ONHAND) ||
                    (!bOffHand && pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_OFFHAND))
                {
                    if (pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == OBJECT_INVALID ||
                        pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_UNARMED)
                    {
                        nBonus += pNode->m_nModifier;
                    }
                }
            }
        }

        int nAttacks;
        if (!bOffHand)
        {
            nAttacks = GetNumOnHandAttacks();
            nBonus += m_pCombatInformation->GetOnHandAttackMod();
        }
        else
        {
            nAttacks = GetNumOffHandAttacks();
            nBonus += m_pCombatInformation->GetOffHandAttackMod();
        }
        nBonus += GetCombatModeAttackModifier(pCreature);

        for (int nAttack = 0; nAttack < nAttacks; nAttack++)
        {
            if (nAttack != 0)
            {
                sAttack = sAttack + "/";
            }
            if (nBonus + GetModifiedAttackValue(nAttack) < 0)
            {
                sAttack = sAttack + "-" + CExoString(abs(nBonus + GetModifiedAttackValue(nAttack)));
            }
            else if (nBonus + GetModifiedAttackValue(nAttack) == 0)
            {
                sAttack = sAttack + CExoString(nBonus + GetModifiedAttackValue(nAttack));
            }
            else
            {
                sAttack = sAttack + "+" + CExoString(nBonus + GetModifiedAttackValue(nAttack));
            }
        }
    }
    return sAttack;
}

// PC 0x00647AE0  Xbox 0x000AA3F0
int CSWCCreatureStats::CalculateNumAttacks()
{
    int nBonus = 0;
    for (int i = 0; i < m_nClassCount; i++)
    {
        nBonus +=
            g_pRules->m_lstClasses[GetClass((unsigned char)i)]
                .GetAttackBonus(GetClassLevel((unsigned char)i));
    }
    int nAttacks = (nBonus + 4) / 5;
    if (nAttacks != 0)
    {
        return nAttacks;
    }
    return 1;
}
// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetAlignmentInfo()
{
    CExoString sInfo;
    STR_RES strRes;

    if (m_nGoodEvilAlignment <= 40)
        g_pTlkTable->Fetch(STRREF_ALIGNMENT_DARK, strRes, CTlkTable::GENDER_MALE);
    else if (m_nGoodEvilAlignment < 60)
        g_pTlkTable->Fetch(STRREF_ALIGNMENT_NEUTRAL, strRes, CTlkTable::GENDER_MALE);
    else
        g_pTlkTable->Fetch(STRREF_ALIGNMENT_LIGHT, strRes, CTlkTable::GENDER_MALE);

    sInfo.Format("%s (%d)", strRes.m_sString.CStr(), m_nGoodEvilAlignment);
    return sInfo;
}

// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetForceResistanceInfo()
{
    CExoString sInfo("");
    if (m_pCombatInformation != NULL)
    {
        sInfo.Format("%d", m_pCombatInformation->m_nForceResistance);
    }
    return sInfo;
}

// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetArcaneSpellFailureInfo()
{
    CExoString sInfo = "";
    if (m_pCombatInformation != NULL)
    {
        sInfo.Format("%d%%", m_pCombatInformation->GetArcaneSpellFailure());
    }
    return sInfo;
}

// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetArmorCheckPenaltyInfo()
{
    CExoString sInfo = "";
    if (m_pCombatInformation != NULL)
    {
        if (m_pCombatInformation->GetArmorCheckPenalty() > 0)
        {
            sInfo.Format("-%d", m_pCombatInformation->GetArmorCheckPenalty());
        }
        else
        {
            sInfo.Format("%d", m_pCombatInformation->GetArmorCheckPenalty());
        }
    }
    return sInfo;
}

// PC 0x00647B80  Xbox 0x000AA520
void CSWCCreatureStats::SetPortraitId(unsigned short nPortraitId)
{
    CSWPortrait cPortrait;
    if (cPortrait.SetPortraitId(nPortraitId))
    {
        m_cPortrait.CResRef::operator=(cPortrait.GetPortrait(0));
    }
    m_nPortraitId = nPortraitId;
}
// PC 0x00647C10  Xbox 0x000AA5C0
BOOL CSWCCreatureStats::CheckCustomPortrait(CResRef* pResRef, BOOL bFemale)
{
    CSWPortrait cPortrait;

    cPortrait.CResRef::operator=(*pResRef);
    if (g_pExoResMan->Exists(cPortrait.GetPortrait(3), RESTYPE_TGA, (unsigned long*)0))
    {
        return TRUE;
    }

    if (bFemale)
    {
        *pResRef = "po_hu_f_99_";
    }
    else
    {
        *pResRef = "po_hu_m_99_";
    }
    return FALSE;
}
// PC 0x00647CE0  Xbox 0x000AA6A0
CExoString CSWCCreatureStats::GetFullName()
{
    CExoString* pName = &m_sFirstName;
    if (pName->GetLength() > 0 && m_sLastName.GetLength() > 0)
    {
        return *pName + CExoString(" ") + m_sLastName;
    }
    if (pName->GetLength() > 0)
    {
        return *pName;
    }
    pName = &m_sLastName;
    if (pName->GetLength() > 0)
    {
        return *pName;
    }
    return CExoString("");
}

// Dead code: not in the PC executable
int CSWCCreatureStats_ClassInfo::GetMenuInfoCount(unsigned long nType)
{
    int nMenuInfoCount = 0;

    if (g_pAppManager->m_pServerExoApp->GetModule()->GetArea()->GetPlayerRestrictMode() == 0)
    {
        for (int i = 0; i < GetNumberKnownSpells(0); i++)
        {
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(m_pKnownSpellList[0][i]);
            if (pSpell != NULL)
            {
                unsigned char nCount = pSpell->m_nSubRadialSpellCount;
                for (int j = 0; j < nCount; j++)
                {
                    if (pSpell->GetSubRadialSpell(j) / 1000 == nType)
                    {
                        nMenuInfoCount++;
                    }
                }
            }
        }
    }
    return nMenuInfoCount;
}
// PC 0x00647DD0  Xbox 0x000AA790
float CSWCCreatureStats_ClassInfo::GetMinSpellRange(const CExoString& sRange)
{
    float fRange;
    if (sRange == "T" || sRange == "P")
    {
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_TOUCH];
    }
    else if (sRange == "S")
    {
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_SHORT];
    }
    else if (sRange == "M")
    {
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_MEDIUM];
    }
    else if (sRange == "L")
    {
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_LONG];
    }
    else if (sRange == "W")
    {
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_WEAPON];
    }
    return fRange;
}
// Dead code: not in the PC executable
BOOL CSWCCreatureStats_ClassInfo::HasSpell(unsigned char nLevel, unsigned long nSpell)
{
    for (int i = 0; i < (unsigned short)m_pKnownSpellList[nLevel].num; i++)
    {
        if (m_pKnownSpellList[nLevel][i] == nSpell)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
int CSWCCreatureStats::GetMenuInfoCount(unsigned long nType)
{
    int nMenuInfoCount = 0;
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        nMenuInfoCount += m_aClassInfo[i].GetMenuInfoCount(nType);
    }
    return nMenuInfoCount;
}
// PC 0x00647E80  Xbox 0x000AA880
CResRef CSWCCreatureStats::GetPortrait(BOOL bAlternate)
{
    CExoString sResRef;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pPortraits = p2DArrays->m_pPortrait;
    if (pPortraits == NULL)
    {
        return m_cPortrait;
    }
    if (!bAlternate)
    {
        return m_cPortrait;
    }
    sResRef = "";
    if (m_nGoodEvilAlignment <= 10)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefVVVE", &sResRef))
        {
            return m_cPortrait;
        }
    }
    else if (m_nGoodEvilAlignment <= 20)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefVVE", &sResRef))
        {
            return m_cPortrait;
        }
    }
    else if (m_nGoodEvilAlignment <= 30)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefVE", &sResRef))
        {
            return m_cPortrait;
        }
    }
    else if (m_nGoodEvilAlignment <= 40)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefE", &sResRef))
        {
            return m_cPortrait;
        }
    }
    else
    {
        return m_cPortrait;
    }
    return CResRef(sResRef);
}
// Dead code: not in the PC executable
int CSWCCreatureStats::GetBaseAttackBonus()
{
    if (m_bOwnsCombatInformation == TRUE)
    {
        return m_nBaseAttackBonus;
    }

    unsigned char nBonus = 0;
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetAttackBonus(GetClassLevel(i));
        }
    }
    return nBonus;
}
// Dead code: not in the PC executable
int CSWCCreatureStats::GetCombatModeAttackModifier(CSWCCreature* pCreature)
{
    if (pCreature == NULL)
    {
        return 0;
    }
    if (pCreature->m_nPowerAttackState == 1)
    {
        return -5;
    }
    if (pCreature->m_nImprovedPowerAttackState == 1)
    {
        return -10;
    }
    if (pCreature->m_nRapidShotState == 1)
    {
        return -2;
    }
    if (pCreature->m_nFlurryState == 1)
    {
        return -2;
    }
    return 0;
}
// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetAttackBonusString(CSWCCreature* pCreature, int nAttack,
                                                   BOOL bOffHand)
{
    STR_RES strRes;
    CExoString sResult = "";

    if (m_pCombatInformation == NULL)
    {
        return sResult;
    }

    CCombatInformationNode* pNode = m_pCombatInformation->m_pAttackList[nAttack];
    if (pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_MISC &&
        pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_ONHAND &&
        pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_OFFHAND &&
        pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_UNARMED)
    {
        return sResult;
    }
    if (pNode->m_nVersusRace == g_pRules->m_nNumRaces && pNode->m_nVersusGoodEvil == 0)
    {
        return sResult;
    }
    if (bOffHand)
    {
        if (pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_ONHAND)
        {
            return "";
        }
    }
    else if (pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_OFFHAND)
    {
        return "";
    }
    if (pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) != OBJECT_INVALID &&
        pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_UNARMED)
    {
        return "";
    }

    int nNumAttacks;
    char nAttackMod;
    if (bOffHand)
    {
        nNumAttacks = m_pCombatInformation != NULL &&
                      m_pCombatInformation->m_bOffHandWeaponEquipped == TRUE;
        nAttackMod = m_pCombatInformation->m_nOffHandAttackMod;
    }
    else
    {
        nNumAttacks = m_pCombatInformation->m_nNumAttacks;
        nAttackMod = m_pCombatInformation->m_nOnHandAttackMod;
    }
    int nModifier = pNode->m_nModifier + nAttackMod + GetCombatModeAttackModifier(pCreature);

    for (int i = 0; i < nNumAttacks; i++)
    {
        if (i != 0)
        {
            sResult = sResult + "/";
        }
        else
        {
            sResult = "    ";
        }

        int nBonus = 0;
        if (m_pCombatInformation != NULL)
        {
            nBonus = m_bUseMonkAttackTables ? GetBaseAttackBonus() - 3 * i : GetBaseAttackBonus() - 5 * i;
        }
        if (nBonus + nModifier >= 0)
        {
            sResult = sResult + "+" + CExoString(nBonus + nModifier);
        }
        else
        {
            sResult = sResult + "-" + CExoString(abs(nBonus + nModifier));
        }
    }

    BOOL bVersus = FALSE;
    if (pNode->m_nVersusGoodEvil != 0)
    {
        g_pTlkTable->Fetch(STRREF_ATTACK_BONUS_VERSUS, strRes, CTlkTable::GENDER_MALE);
        sResult = sResult + " " + strRes.m_sString + " ";
        bVersus = TRUE;
        switch (pNode->m_nVersusGoodEvil)
        {
        case 2:
            g_pTlkTable->Fetch(STRREF_ALIGNMENT_LIGHT, strRes, CTlkTable::GENDER_MALE);
            break;
        case 3:
            g_pTlkTable->Fetch(STRREF_ALIGNMENT_DARK, strRes, CTlkTable::GENDER_MALE);
            break;
        case 1:
            g_pTlkTable->Fetch(STRREF_ALIGNMENT_NEUTRAL, strRes, CTlkTable::GENDER_MALE);
            break;
        }
        sResult = sResult + strRes.m_sString;
    }
    if (pNode->m_nVersusRace != g_pRules->m_nNumRaces)
    {
        if (bVersus)
        {
            sResult = sResult + " ";
        }
        else
        {
            g_pTlkTable->Fetch(STRREF_ATTACK_BONUS_VERSUS, strRes, CTlkTable::GENDER_MALE);
            sResult = sResult + " " + strRes.m_sString + " ";
        }
        g_pTlkTable->Fetch(g_pRules->m_lstRaces[pNode->m_nVersusRace].m_nNamePluralStrRef,
                           strRes, CTlkTable::GENDER_MALE);
        sResult = sResult + strRes.m_sString;
    }
    return sResult;
}
// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetGeneralDamageBonusString(CSWCCreature* pCreature,
                                                          BOOL bOffHand)
{
    CExoString sResult = "";

    if (m_pCombatInformation != NULL && pCreature != NULL)
    {
        unsigned char nDice = m_pCombatInformation->m_nUnarmedDamageDice;
        unsigned char nDie = m_pCombatInformation->m_nUnarmedDamageDie;
        char nDamageMod;
        unsigned long nSlot = bOffHand ? INVENTORY_SLOT_LEFTHAND : INVENTORY_SLOT_RIGHTHAND;
        if (m_pCombatInformation->m_nDamageDie != 0)
        {
            nDice = m_pCombatInformation->m_nDamageDice;
            nDie = m_pCombatInformation->m_nDamageDie;
        }
        else
        {
            CSWCItem* pItem = g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(
                pCreature->GetEquippedItemID(nSlot));
            CSWBaseItem* pBaseItem;
            if (pItem != NULL &&
                (pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->m_nBaseItem)) != NULL)
            {
                nDice = pBaseItem->m_nNumDice;
                nDie = pBaseItem->m_nDieToRoll;
            }
        }
        if (bOffHand)
        {
            nDamageMod = m_pCombatInformation->m_nOffHandDamageMod;
        }
        else
        {
            nDamageMod = m_pCombatInformation->m_nOnHandDamageMod;
        }

        int nModifier = nDamageMod + GetCombatModeDamageModifier(pCreature);
        sResult = CExoString(nDice) + "-" + CExoString(nDice * nDie);
        if (nModifier > 0)
        {
            sResult = sResult + " + " + CExoString(nModifier);
        }
        else if (nModifier < 0)
        {
            sResult = sResult + " - " + CExoString(-nModifier);
        }
    }
    return sResult;
}
// Dead code: not in the PC executable
int CSWCCreatureStats::GetCombatModeDamageModifier(CSWCCreature* pCreature)
{
    if (pCreature->m_nPowerAttackState == 1)
    {
        return 5;
    }
    if (pCreature->m_nImprovedPowerAttackState == 1)
    {
        return 10;
    }
    return 0;
}

// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetDamageBonusString(CSWCCreature* pCreature, int nDamage, BOOL bOffHand)
{
    CExoString sResult = "";
    STR_RES strRes;

    if (m_pCombatInformation == NULL)
    {
        return sResult;
    }

    CCombatInformationNode* pNode = m_pCombatInformation->m_pDamageList[nDamage];
    if (pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_MISC &&
        pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_ONHAND &&
        pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_OFFHAND &&
        pNode->m_nWeaponWield != CCombatInformationNode::WEAPON_UNARMED)
    {
        return sResult;
    }
    if (bOffHand)
    {
        if (pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_ONHAND)
        {
            return "";
        }
    }
    else if (pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_OFFHAND)
    {
        return "";
    }
    if (pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) != OBJECT_INVALID &&
        pNode->m_nWeaponWield == CCombatInformationNode::WEAPON_UNARMED)
    {
        return "";
    }

    int nModifier = pNode->m_nModifier + GetCombatModeDamageModifier(pCreature);
    unsigned char nDamageType = pNode->m_nModifierType;
    if (nModifier > 5)
    {
        int nStrRef;
        g_pRules->m_p2DArrays->m_pIPRPDamage->GetINTEntry(nModifier, CExoString("GameString"), &nStrRef);
        g_pTlkTable->Fetch(nStrRef, strRes, CTlkTable::GENDER_MALE);
        sResult = sResult + "    +" + strRes.m_sString;
    }
    else if (nModifier < 0)
    {
        sResult = CExoString("    -") + CExoString(-nModifier);
    }
    else
    {
        sResult = sResult + "    +" + CExoString(nModifier);
    }

    if (nDamageType <= CCombatInformationNode::DAMAGE_UNKNOWN)
    {
        g_pTlkTable->Fetch(0, strRes, CTlkTable::GENDER_MALE);
    }
    else
    {
        strRes.m_sString = "";
    }
    sResult = sResult + " " + strRes.m_sString;

    BOOL bVersus = FALSE;
    if (pNode->m_nVersusGoodEvil != 0)
    {
        g_pTlkTable->Fetch(STRREF_ATTACK_BONUS_VERSUS, strRes, CTlkTable::GENDER_MALE);
        sResult = sResult + " " + strRes.m_sString + " ";
        bVersus = TRUE;
        switch (pNode->m_nVersusGoodEvil)
        {
        case 2:
            g_pTlkTable->Fetch(STRREF_ALIGNMENT_LIGHT, strRes, CTlkTable::GENDER_MALE);
            break;
        case 3:
            g_pTlkTable->Fetch(STRREF_ALIGNMENT_DARK, strRes, CTlkTable::GENDER_MALE);
            break;
        case 1:
            g_pTlkTable->Fetch(STRREF_ALIGNMENT_NEUTRAL, strRes, CTlkTable::GENDER_MALE);
            break;
        }
        sResult = sResult + strRes.m_sString;
    }
    if (pNode->m_nVersusRace != g_pRules->m_nNumRaces)
    {
        if (bVersus)
        {
            sResult = sResult + " ";
        }
        else
        {
            g_pTlkTable->Fetch(STRREF_ATTACK_BONUS_VERSUS, strRes, CTlkTable::GENDER_MALE);
            sResult = sResult + " " + strRes.m_sString + " ";
        }
        g_pTlkTable->Fetch(g_pRules->m_lstRaces[pNode->m_nVersusRace].m_nNamePluralStrRef,
                           strRes, CTlkTable::GENDER_MALE);
        sResult = sResult + strRes.m_sString;
    }
    return sResult;
}

// Dead code: not in the PC executable
CExoString CSWCCreatureStats::GetCriticalHitInfo(BOOL bOffHand)
{
    CExoString sInfo = "";
    STR_RES strRes;

    if (m_pCombatInformation != NULL)
    {
        int nRange;
        int nMultiplier;
        if (!bOffHand)
        {
            nMultiplier = m_pCombatInformation->GetOnHandCriticalMultiplier();
            nRange = 21 - m_pCombatInformation->GetOnHandCriticalRange();
        }
        else
        {
            nMultiplier = m_pCombatInformation->GetOffHandCriticalMultiplier();
            nRange = 21 - m_pCombatInformation->GetOffHandCriticalRange();
        }
        g_pTlkTable->Fetch(0, strRes, CTlkTable::GENDER_MALE);
        if (nRange == 20 || nRange == 21)
        {
            sInfo.Format(" (%s 20 / x%d)", strRes.m_sString.CStr(), nMultiplier);
        }
        else
        {
            sInfo.Format(" (%s %d-20 / x%d)", strRes.m_sString.CStr(), nRange, nMultiplier);
        }
    }
    return sInfo;
}

// PC 0x00648150  Xbox 0x000AABB0
inline char CSWCCreatureStats::GetSTRMod()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetSTRMod() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    return (int)floor(m_nStrength * 0.5) - 5;
}
// PC 0x00648180  Xbox 0x000AABE0
inline char CSWCCreatureStats::GetDEXMod()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetDEXMod() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    return CalcStatModifier(m_nDexterity) + m_nDexterityBonus;
}
// PC 0x006481C0  Xbox 0x000AAC20
inline int CSWCCreatureStats::GetCONMod()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetCONMod() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    return (int)floor(m_nConstitution * 0.5) - 5;
}
// PC 0x006481F0  Xbox 0x000AAC50
inline int CSWCCreatureStats::GetINTMod()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetINTMod() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    return (int)floor(m_nIntelligence * 0.5) - 5;
}
// PC 0x00648220  Xbox 0x000AAC80
inline int CSWCCreatureStats::GetWISMod()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetWISMod() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    return (int)floor(m_nWisdom * 0.5) - 5;
}
// PC 0x00648250  Xbox 0x000AACB0
inline int CSWCCreatureStats::GetCHAMod()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetCHAMod() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    return (int)floor(m_nCharisma * 0.5) - 5;
}
// PC 0x00648280  Xbox 0x000AACE0
inline char CSWCCreatureStats::GetBaseINTMod()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetBaseINTMod() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    return (int)floor(m_aAbilities[3] * 0.5) - 5;
}
// PC 0x006482B0  Xbox 0x000AAD10
inline BOOL CSWCCreatureStats::FeatAcquired(unsigned short nFeat)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::FeatAcquired() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    int nLeft = m_lstFeats.num;
    int nCount = 0;
    for (int j = 0; j < nLeft; j++)
    {
        if (m_lstFeats.element[j] == nFeat)
        {
            nCount++;
        }
    }
    if (nCount == 0)
    {
        nLeft = m_lstBonusFeats.num;
        int nBonusCount = 0;
        for (int i = 0; i < nLeft; i++)
        {
            if (m_lstBonusFeats.element[i] == nFeat)
            {
                nBonusCount++;
            }
        }
        if (nBonusCount != 0)
        {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}
// PC 0x00648320  Xbox 0x000AAD80
void CSWCCreatureStats::ClearFeats()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::ClearFeats() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    while (m_lstFeats.num != 0)
    {
        m_lstFeats.DelIndex(m_lstFeats.num - 1);
    }
    while (m_lstBonusFeats.num != 0)
    {
        m_lstBonusFeats.DelIndex(0);
    }
    while (m_lstFeatUses.num != 0)
    {
        delete m_lstFeatUses.element[0];
        m_lstFeatUses.DelIndex(0);
    }
}
// PC 0x00648430  Xbox 0x000AAE90
unsigned char CSWCCreatureStats::GetLevel()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetLevel() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    int nLevel = 0;
    for (int i = 0; i < m_nClassCount; i++)
    {
        nLevel += GetClassLevel(i);
    }
    return nLevel;
}

// Dead code: not in the PC executable
void CSWCCreatureStats::ReadStatsFromGff(CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    CExoString sName;
    CExoLocString lsName;

    lsName = pGFF->ReadFieldCExoLocString(pStruct, "FirstName", bSuccess, CExoLocString());
    lsName.GetStringLoc(0, &sName, 0);
    m_sFirstName = sName;
    lsName = pGFF->ReadFieldCExoLocString(pStruct, "LastName", bSuccess, CExoLocString());
    lsName.GetStringLoc(0, &sName, 0);
    m_sLastName = sName;
    lsName = pGFF->ReadFieldCExoLocString(pStruct, "Description", bSuccess, CExoLocString());
    lsName.GetStringLoc(0, &sName, 0);
    m_sDescription = sName;
    m_nGender = pGFF->ReadFieldBYTE(pStruct, "Gender", bSuccess, m_nGender);
    m_nRace = pGFF->ReadFieldBYTE(pStruct, "Race", bSuccess, m_nRace);
    m_sSubRace = pGFF->ReadFieldCExoString(pStruct, "Subrace", bSuccess, m_sSubRace);
    m_nSubraceIndex = pGFF->ReadFieldBYTE(pStruct, "SubraceIndex", bSuccess, m_nSubraceIndex);
    m_nStartingPackage = pGFF->ReadFieldBYTE(pStruct, "StartingPackage", bSuccess, m_nStartingPackage);
    m_nArmorClass = pGFF->ReadFieldSHORT(pStruct, "ArmorClass", bSuccess, m_nArmorClass);

    CResList classList;
    if (pGFF->GetList(&classList, pStruct, "ClassList") &&
        (unsigned char)pGFF->GetListCount(&classList) != 0)
    {
        m_nClassCount = pGFF->GetListCount(&classList);
        if (m_nClassCount > 2)
        {
            m_nClassCount = 2;
        }
        for (unsigned char i = 0; i < m_nClassCount; i++)
        {
            CResStruct classStruct;
            if (pGFF->GetListElement(&classStruct, &classList, i))
            {
                int nClass = pGFF->ReadFieldINT(&classStruct, "Class", bSuccess, GetClass(i));
                if (bSuccess == TRUE && nClass != -1)
                {
                    SetClass(i, nClass);
                }
                if (GetClass(i) != CLASS_TYPE_INVALID)
                {
                    unsigned char nLevel =
                        pGFF->ReadFieldSHORT(&classStruct, "ClassLevel", bSuccess, GetClassLevel(i));
                    if (nLevel != 0)
                    {
                        SetClassLevel(i, nLevel);
                    }
                }
            }
        }
        while (m_nClassCount > 1 && GetClass(m_nClassCount - 1) == CLASS_TYPE_INVALID)
        {
            m_nClassCount--;
        }
    }

    CSWRace* pRace = &g_pRules->m_lstRaces[m_nRace];
    m_aAbilities[ABILITY_STRENGTH] =
        pGFF->ReadFieldBYTE(pStruct, "Str", bSuccess, m_aAbilities[ABILITY_STRENGTH]);
    m_aAbilities[ABILITY_DEXTERITY] =
        pGFF->ReadFieldBYTE(pStruct, "Dex", bSuccess, m_aAbilities[ABILITY_DEXTERITY]);
    m_aAbilities[ABILITY_INTELLIGENCE] =
        pGFF->ReadFieldBYTE(pStruct, "Int", bSuccess, m_aAbilities[ABILITY_INTELLIGENCE]);
    m_aAbilities[ABILITY_WISDOM] =
        pGFF->ReadFieldBYTE(pStruct, "Wis", bSuccess, m_aAbilities[ABILITY_WISDOM]);
    m_aAbilities[ABILITY_CONSTITUTION] =
        pGFF->ReadFieldBYTE(pStruct, "Con", bSuccess, m_aAbilities[ABILITY_CONSTITUTION]);
    m_aAbilities[ABILITY_CHARISMA] =
        pGFF->ReadFieldBYTE(pStruct, "Cha", bSuccess, m_aAbilities[ABILITY_CHARISMA]);
    m_nStrength = m_aAbilities[ABILITY_STRENGTH] + pRace->GetStrengthAdjust();
    m_nDexterity = m_aAbilities[ABILITY_DEXTERITY] + pRace->GetDexterityAdjust();
    m_nIntelligence = m_aAbilities[ABILITY_INTELLIGENCE] + pRace->GetIntelligenceAdjust();
    m_nWisdom = m_aAbilities[ABILITY_WISDOM] + pRace->GetWisdomAdjust();
    m_nConstitution = m_aAbilities[ABILITY_CONSTITUTION] + pRace->GetConstitutionAdjust();
    m_nCharisma = m_aAbilities[ABILITY_CHARISMA] + pRace->GetCharismaAdjust();

    m_nHitPointsBase = pGFF->ReadFieldSHORT(pStruct, "HitPoints", bSuccess, m_nHitPointsBase);
    m_nMaxHitPoints = pGFF->ReadFieldSHORT(pStruct, "MaxHitPoints", bSuccess, m_nMaxHitPoints);
    m_nCurrentHitPoints = pGFF->ReadFieldSHORT(pStruct, "PregameCurrent", bSuccess, 0);
    m_nExperience = pGFF->ReadFieldDWORD(pStruct, "Experience", bSuccess, m_nExperience);

    unsigned short nPortraitId = pGFF->ReadFieldWORD(pStruct, "PortraitId", bSuccess, 0xFFFF);
    SetPortraitId(nPortraitId);
    if (nPortraitId >= 0xFFFE)
    {
        CResRef cPortrait =
            pGFF->ReadFieldCResRef(pStruct, "Portrait", bSuccess, m_cPortrait.GetPortrait(0));
        CheckCustomPortrait(&cPortrait, m_nGender == CCAppearanceInfo::GENDER_FEMALE);
        m_cPortrait.CResRef::operator=(cPortrait);
    }

    unsigned char nGoodEvil = pGFF->ReadFieldBYTE(pStruct, "GoodEvil", bSuccess, m_nGoodEvilAlignment);
    if (nGoodEvil > GOOD_EVIL_LIGHT_SIDE)
    {
        nGoodEvil = GOOD_EVIL_LIGHT_SIDE;
    }
    m_nGoodEvilAlignment = nGoodEvil;
    m_nReflexSave = pGFF->ReadFieldCHAR(pStruct, "RefSaveThrow", bSuccess, m_nReflexSave);
    m_nWillSave = pGFF->ReadFieldCHAR(pStruct, "WillSaveThrow", bSuccess, m_nWillSave);
    m_nFortitudeSave = pGFF->ReadFieldCHAR(pStruct, "FortSaveThrow", bSuccess, m_nFortitudeSave);

    CResList skillList;
    if (pGFF->GetList(&skillList, pStruct, "SkillList"))
    {
        unsigned long nSkillCount = pGFF->GetListCount(&skillList);
        for (unsigned short nSkill = 0; nSkill < nSkillCount; nSkill++)
        {
            CResStruct skillStruct;
            if (pGFF->GetListElement(&skillStruct, &skillList, nSkill))
            {
                SetSkillRankBase(nSkill, pGFF->ReadFieldBYTE(&skillStruct, "Rank", bSuccess,
                                                             GetSkillRankBase(nSkill)));
            }
        }
    }
    UpdateAbilityModifiedSkillRanks();

    CResList featList;
    if (pGFF->GetList(&featList, pStruct, "FeatList"))
    {
        unsigned long nFeatCount = pGFF->GetListCount(&featList);
        for (unsigned short nIndex = 0; nIndex < nFeatCount; nIndex++)
        {
            CResStruct featStruct;
            if (pGFF->GetListElement(&featStruct, &featList, nIndex))
            {
                unsigned short nFeat = pGFF->ReadFieldWORD(&featStruct, "Feat", bSuccess, 0);
                if (bSuccess)
                {
                    m_lstFeats.AddUnique(nFeat);
                }
            }
        }
    }

    for (unsigned char nClass = 0; nClass < m_nClassCount; nClass++)
    {
        CResStruct classStruct;
        if (pGFF->GetListElement(&classStruct, &classList, nClass))
        {
            CExoString sKnownList;
            sKnownList.Format("%s%d", "KnownList", 0);
            CResList knownList;
            if (pGFF->GetList(&knownList, &classStruct, sKnownList.CStr()))
            {
                for (unsigned long nSpell = 0; nSpell < pGFF->GetListCount(&knownList); nSpell++)
                {
                    CResStruct spellStruct;
                    if (pGFF->GetListElement(&spellStruct, &knownList, nSpell))
                    {
                        AddKnownSpell(nClass, pGFF->ReadFieldWORD(&spellStruct, "Spell", bSuccess, 0xFFFF));
                    }
                }
            }
        }
    }

    InitializeCombatInformation();
    m_pCombatInformation->LoadData(pGFF, pStruct);
}

// PC 0x00648470  Xbox 0x000AAED0
CExoString CSWCCreatureStats::GetClassesString(char cSeparator)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetClassesString() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    CExoString sClasses;
    char szSeparator[2];
    szSeparator[0] = 0;
    szSeparator[1] = 0;

    for (int i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL)
        {
            sClasses = sClasses + szSeparator + pClass->GetNameText() +
                       " (" + GetClassLevel(i) + ")";
            szSeparator[0] = cSeparator;
        }
    }

    return sClasses;
}
// PC 0x006486E0  Xbox 0x000AB140
unsigned short CSWCCreatureStats::GetFeat(unsigned short nIndex)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetFeat() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    if (nIndex >= m_lstFeats.num)
    {
        return 0xFFFF;
    }
    return m_lstFeats.element[nIndex];
}
// PC 0x00649430  Xbox 0x000ABEA0
void CSWCCreatureStats::SetFeatRemainingUses(unsigned short nFeat,
                                             unsigned char nUses)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::SetFeatRemainingUses() has feat 0 %d\n", HasFeat(0));
    }
    for (int i = 0; i < m_lstFeatUses.num; i++)
    {
        if (m_lstFeatUses.element[i]->m_nFeat == nFeat)
        {
            m_lstFeatUses.element[i]->m_nUsedToday = nUses;
            return;
        }
    }
    CFeatUseListEntry* pUse = new CFeatUseListEntry;
    pUse->m_nFeat = nFeat;
    pUse->m_nUsedToday = nUses;
    m_lstFeatUses.Add(pUse);
}
// Dead code: not in the PC executable
unsigned char CSWCCreatureStats::GetFeatRemainingUses(unsigned short nFeat)
{
    for (int i = 0; i < m_lstFeatUses.num; i++)
    {
        if (m_lstFeatUses.element[i]->m_nFeat == nFeat)
        {
            return m_lstFeatUses.element[i]->m_nUsedToday;
        }
    }
    if (m_lstFeats.Contains(nFeat) || m_lstBonusFeats.Contains(nFeat))
    {
        return CSWFeat::MAX_FEAT_USES;
    }
    return 0;
}
// Dead code: not in the PC executable
unsigned short CSWCCreatureStats::GetBonusFeat(unsigned short nFeat)
{
    if (nFeat >= m_lstBonusFeats.num)
    {
        return 0xFFFF;
    }
    return m_lstBonusFeats.element[nFeat];
}

// Dead code: not in the PC executable
int CSWCCreatureStats::SpontaneousCastUsesLeft(unsigned char nClass, unsigned char nLevel)
{
    return 0;
}

// PC 0x00649520  Xbox 0x000ABF90
void CSWCCreatureStats::ClearKnownSpells()
{
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        m_aClassInfo[i].ClearKnownSpells();
    }
}
// PC 0x00649580  Xbox 0x000ABFF0
void CSWCCreatureStats::ClearKnownSpells(unsigned char nClass)
{
    if (nClass < 2)
    {
        m_aClassInfo[nClass].ClearKnownSpells();
    }
}
// PC 0x006495A0  Xbox 0x000AC010
unsigned long CSWCCreatureStats::GetKnownSpell(unsigned char nClass,
                                               unsigned char nLevel,
                                               unsigned char nIndex)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetKnownSpell() has feat 0 %d\n", HasFeat(0));
    }
    if (nClass >= 2)
    {
        return 0xFFFFFFFF;
    }
    return m_aClassInfo[nClass].GetKnownSpell(nLevel, nIndex);
}

inline unsigned long CSWCCreatureStats_ClassInfo::GetKnownSpell(unsigned char nLevel,
                                                                 unsigned char nIndex)
{
    if (nLevel >= SPELL_LEVEL_COUNT)
    {
        return 0xFFFFFFFF;
    }
    if (nIndex >= m_pKnownSpellList[nLevel].num)
    {
        return 0xFFFFFFFF;
    }
    return m_pKnownSpellList[nLevel][nIndex];
}
// Dead code: not in the PC executable
unsigned char CSWCCreatureStats_ClassInfo::GetSpellsPerDayLeft(unsigned char nLevel)
{
    if (nLevel >= SPELL_LEVEL_COUNT)
    {
        return 0;
    }
    return m_aSpellsPerDayLeft[nLevel];
}

// Dead code: not in the PC executable
BOOL CSWCCreatureStats::GetSpellMinAbilityMet(unsigned char nClass, unsigned char nLevel)
{
    return FALSE;
}

// Dead code: not in the PC executable
void CSWCCreatureStats::SetSpellsPerDayLeft(unsigned char nClass, unsigned char nLevel,
                                            unsigned char nSpells)
{
    if (nClass < 2)
    {
        m_aClassInfo[nClass].SetSpellsPerDayLeft(nLevel, nSpells);
    }
}

// Dead code: not in the PC executable
void CSWCCreatureStats_ClassInfo::SetSpellsPerDayLeft(unsigned char nLevel, unsigned char nSpells)
{
    if (nLevel < SPELL_LEVEL_COUNT)
    {
        m_aSpellsPerDayLeft[nLevel] = nSpells;
    }
}

// PC 0x006495F0  Xbox 0x000AC060
CSWCCreatureStats_ClassInfo::~CSWCCreatureStats_ClassInfo()
{
    ClearKnownSpells();
}
// Dead code: not in the PC executable
unsigned long CSWCCreatureStats::GetAlignmentStringRef(int nAlignment)
{
    switch (GetSimpleAlignmentGoodEvil())
    {
    case CSWSCreatureStats::ALIGNMENT_GOOD:
        return 0;
    case CSWSCreatureStats::ALIGNMENT_EVIL:
        return 0;
    default:
        return 0;
    }
}
// PC 0x00648710  Xbox 0x000AB170
CExoString CSWCCreatureStats::GetAlignmentString(int nAlignment)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetAlignmentString() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    STR_RES strRes;

    unsigned long nStrRef;
    switch (GetSimpleAlignmentGoodEvil())
    {
    case CSWSCreatureStats::ALIGNMENT_GOOD:
        nStrRef = 0;
        break;
    case CSWSCreatureStats::ALIGNMENT_EVIL:
        nStrRef = 0;
        break;
    default:
        nStrRef = 0;
        break;
    }

    g_pTlkTable->Fetch(nStrRef, strRes, CTlkTable::GENDER_MALE);
    return strRes.m_sString;
}
// PC 0x006487D0  Xbox 0x000AB250
unsigned short CSWCCreatureStats::GetNumberKnownSpells(unsigned char nClass,
                                                       unsigned char nLevel)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetNumberKnownSpells() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    if (nClass >= 2)
    {
        return 0;
    }
    return m_aClassInfo[nClass].m_pKnownSpellList[nLevel].num;
}
// PC 0x00648800  Xbox 0x000AB280
unsigned char CSWCCreatureStats::GetSpellsPerDayLeft(unsigned char nClass,
                                                     unsigned char nLevel)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::GetSpellsPerDayLeft() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    if (nClass >= 2)
    {
        return 0;
    }

    if (nLevel >= 1)
    {
        return 0;
    }
    return m_aClassInfo[nClass].m_aSpellsPerDayLeft[nLevel];
}
// PC 0x00649660
void CSWCCreatureStats_ClassInfo::AddKnownSpell(unsigned char nLevel,
                                               unsigned long nSpell)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        ClearKnownSpells();
    }
    if (nLevel < 1)
    {
        if (m_pKnownSpellList[nLevel].IndexOf(nSpell) == -1)
        {
            m_pKnownSpellList[nLevel].Add(nSpell);
        }
    }
}
// PC 0x00648830  Xbox 0x000AB2B0
char CSWCCreatureStats::GetSkillModifier(unsigned short nSkill)
{
    switch (g_pRules->m_lstSkills[nSkill].m_nKeyAbility)
    {
    case CSWSkill::KEY_ABILITY_STRENGTH:
        return GetSTRMod();
    case CSWSkill::KEY_ABILITY_DEXTERITY:
        return GetDEXMod();
    case CSWSkill::KEY_ABILITY_CONSTITUTION:
        return GetCONMod();
    case CSWSkill::KEY_ABILITY_INTELLIGENCE:
        return GetINTMod();
    case CSWSkill::KEY_ABILITY_WISDOM:
        return GetWISMod();
    case CSWSkill::KEY_ABILITY_CHARISMA:
        return GetCHAMod();
    }
    return 0;
}
// PC 0x006488B0  Xbox 0x000AB330
void CSWCCreatureStats_ClassInfo::ClearKnownSpells()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        m_pKnownSpellList[0].Remove(0);
    }
    for (int i = m_pKnownSpellList[0].num - 1; i >= 0; i--)
    {
        m_pKnownSpellList[0].DelIndex(i);
    }
}
// PC 0x006496D0  Xbox 0x000AC0D0
void CSWCLevelUpStats::SetCONBase(unsigned char nValue)
{
    m_aAbilities[2] = nValue;
    m_nConstitution =
        nValue + g_pRules->m_lstRaces[m_nRace].m_nConstitutionAdjust;
    if (GetLevel() == 1 && m_nExperience == 0)
    {
        unsigned char nIndex = m_nClassCount - 1;
        if (&g_pRules->m_lstClasses[GetClass(nIndex)] != NULL)
        {
            short nBase = m_nHitPointsBase;
            short nHitPoints = nBase + (char)GetCONMod();
            if (nHitPoints < 1)
            {
                nHitPoints = 1;
            }
            m_nMaxHitPoints = nHitPoints;
            m_nCurrentHitPoints = nHitPoints;
        }
    }
    SetFortSavingThrow();
}
// PC 0x00649770  Xbox 0x000AC170
void CSWCLevelUpStats::SetWISBase(unsigned char nValue)
{
    m_aAbilities[4] = nValue;
    m_nWisdom = nValue + g_pRules->m_lstRaces[m_nRace].m_nWisdomAdjust;
    SetWillSavingThrow();
}
// PC 0x006488E0  Xbox 0x000AB360
void CSWCLevelUpStats::SetSkillRankBase(unsigned short nSkill, char nRank)
{
    if (nSkill < g_pRules->m_nNumSkills)
    {
        CSWCCreatureStats::SetSkillRankBase(nSkill, nRank);
        if (!g_pRules->m_lstSkills[nSkill].m_bUntrained &&
            GetSkillRankBase(nSkill) == 0)
        {
            SetSkillRank(nSkill, 0);
        }
        else
        {
            char nModifier;
            switch (g_pRules->m_lstSkills[nSkill].m_nKeyAbility)
            {
            case CSWSkill::KEY_ABILITY_STRENGTH:
                nModifier = GetSTRMod();
                break;
            case CSWSkill::KEY_ABILITY_DEXTERITY:
                nModifier = GetDEXMod();
                break;
            case CSWSkill::KEY_ABILITY_CONSTITUTION:
                nModifier = GetCONMod();
                break;
            case CSWSkill::KEY_ABILITY_INTELLIGENCE:
                nModifier = GetINTMod();
                break;
            case CSWSkill::KEY_ABILITY_WISDOM:
                nModifier = GetWISMod();
                break;
            case CSWSkill::KEY_ABILITY_CHARISMA:
                nModifier = GetCHAMod();
                break;
            }
            SetSkillRank(nSkill, GetSkillRankBase(nSkill) + nModifier);
        }
    }
}
// PC 0x00648A00  Xbox 0x000AB480
void CSWCLevelUpStats::AddSkillPointsPerLevel()
{
    CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(m_nClassCount - 1)];
    if (pClass != NULL)
    {
        if (GetLevel() == 1)
        {
            m_nSkillPoints = FIRST_LEVEL_SKILL_POINT_MULTIPLIER *
                ((pClass->GetSkillPointBase() / 2 + GetBaseINTMod()) >
                 MIN_SKILL_POINTS_PER_LEVEL ?
                 (pClass->GetSkillPointBase() / 2 + GetBaseINTMod()) :
                 MIN_SKILL_POINTS_PER_LEVEL);
        }
        else
        {
            m_nSkillPoints +=
                ((pClass->GetSkillPointBase() + GetBaseINTMod()) / 2 >
                 MIN_SKILL_POINTS_PER_LEVEL ?
                 (pClass->GetSkillPointBase() + GetBaseINTMod()) / 2 :
                 MIN_SKILL_POINTS_PER_LEVEL);
        }
    }
}
// PC 0x00648B30  Xbox 0x000AB5B0
void CSWCLevelUpStats::SetFortSavingThrow()
{
    char nBonus = 0;
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetFortSaveBonus(GetClassLevel(i));
        }
    }
    m_nFortitudeSave = nBonus + GetCONMod();
}
// PC 0x00648BE0  Xbox 0x000AB660
void CSWCLevelUpStats::SetWillSavingThrow()
{
    char nBonus = 0;
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetWillSaveBonus(GetClassLevel(i));
        }
    }
    m_nWillSave = nBonus + GetWISMod();
}
// PC 0x00648C90  Xbox 0x000AB710
void CSWCLevelUpStats::SetReflexSavingThrow()
{
    char nBonus = 0;
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetRefSaveBonus(GetClassLevel(i));
        }
    }
    m_nReflexSave = nBonus + GetDEXMod();
}
// PC 0x00648D50  Xbox 0x000AB7D0
BOOL CSWCLevelUpStats::IncreaseSkillRank(unsigned short nSkill)
{
    BOOL bUseable = FALSE;
    BOOL bClassSkill = FALSE;
    CSWSkill* pSkill = &g_pRules->m_lstSkills[nSkill];
    if (pSkill == NULL)
    {
        return FALSE;
    }

    if (pSkill->m_bAllClassesCanUse)
    {
        bUseable = TRUE;
    }

    for (int i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL && pClass->IsSkillUseable(nSkill))
        {
            bUseable = TRUE;
            if (pClass->IsSkillClassSkill(nSkill))
            {
                bClassSkill = TRUE;
                break;
            }
        }
    }

    if (!bClassSkill)
    {
        if (!bUseable || m_nSkillPoints < CROSS_CLASS_SKILL_POINT_COST)
            return FALSE;
    }
    else if (m_nSkillPoints < CLASS_SKILL_POINT_COST)
    {
        return FALSE;
    }

    unsigned char nMaxRank = GetLevel() + SKILL_RANK_LEVEL_BONUS;
    if (!bClassSkill)
    {
        nMaxRank /= 2;
    }
    if (GetSkillRankBase(nSkill) >= nMaxRank)
    {
        return FALSE;
    }

    SetSkillRankBase(nSkill, GetSkillRankBase(nSkill) + 1);
    if (bClassSkill)
    {
        m_nSkillPoints--;
    }
    else
    {
        m_nSkillPoints -= 2;
    }
    return TRUE;
}
// PC 0x00648EB0  Xbox 0x000AB930
void CSWCLevelUpStats::DecreaseSkillRank(unsigned short nSkill,
                                       unsigned char nMinimum)
{
    BOOL bUseable = FALSE;
    BOOL bClassSkill = FALSE;
    CSWSkill* pSkill = &g_pRules->m_lstSkills[nSkill];
    if (pSkill == NULL)
    {
        return;
    }

    if (pSkill->m_bAllClassesCanUse)
    {
        bUseable = TRUE;
    }

    for (int i = 0; i < m_nClassCount; i++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(i)];
        if (pClass != NULL && pClass->IsSkillUseable(nSkill))
        {
            bUseable = TRUE;
            if (pClass->IsSkillClassSkill(nSkill))
            {
                bClassSkill = TRUE;
                break;
            }
        }
    }

    if (bUseable && GetSkillRankBase(nSkill) != nMinimum)
    {
        SetSkillRankBase(nSkill, GetSkillRankBase(nSkill) - 1);
        if (bClassSkill)
        {
            m_nSkillPoints++;
        }
        else
        {
            m_nSkillPoints += 2;
        }
    }
}
// PC 0x00648FE0  Xbox 0x000ABA60
void CSWCLevelUpStats::CalcNumberFeats(unsigned char& nGeneral,
                                       unsigned char& nBonus)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCLevelUpStats::CalcNumberFeats() level %d\n", GetLevel());
    }
    CSWClass* pClass = &g_pRules->m_lstClasses[GetClassLeveledUpIn()];
    unsigned char nLevel = GetClassLevel(m_nClassCount - 1);

    nGeneral = nLevel - 1 < 20 ? pClass->m_aFeatGain[nLevel - 1] : 0;
    nBonus = nLevel - 1 < 20 ? pClass->m_aBonusFeatGain[nLevel - 1] : 0;
}
// PC 0x00649070  Xbox 0x000ABAF0
unsigned char CSWCLevelUpStats::ComputeNumberKnownSpellsLeft()
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCLevelUpStats::ComputeNumberKnownSpellsLeft() level %d\n", GetLevel());
    }
    unsigned char nIndex = m_nClassCount - 1;
    unsigned char nClass = GetClass(nIndex);
    CSWClass* pClass = &g_pRules->m_lstClasses[nClass];
    if (pClass == NULL)
    {
        return 0;
    }
    if (nClass != CSWClass::CCLASS_JEDICONSULAR &&
        nClass != CSWClass::CCLASS_JEDIGUARDIAN &&
        nClass != CSWClass::CCLASS_JEDISENTINEL)
    {
        return 0;
    }
    unsigned char nSpells = pClass->GetSpellGain(GetClassLevel(nIndex), 0);
    if (nSpells == CSWClass::SPELL_GAIN_INVALID)
    {
        return 0;
    }
    return nSpells;
}
// PC 0x00649110  Xbox 0x000ABB90
void CSWCLevelUpStats::SetNormalBonusFlags(unsigned short nFeat, BOOL& bNormal,
                                           BOOL& bBonus)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCLevelUpStats::SetNormalBonusFlags() INT mod %d\n", GetINTMod());
    }
    bNormal = FALSE;
    bBonus = FALSE;
    if (g_pRules->GetFeat(nFeat) != NULL)
    {
        unsigned char nIndex = m_nClassCount - 1;
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(nIndex)];
        if (pClass != NULL)
        {
            if (pClass->IsNormalFeat(nFeat))
            {
                bNormal = TRUE;
            }
            if (pClass->IsBonusFeat(nFeat))
            {
                bBonus = TRUE;
            }
        }
    }
}
// PC 0x006491A0  Xbox 0x000ABC20
void CSWCLevelUpStats::AddDefaultPackageSkills(int nClass, BOOL bAllSkills)
{
    CSWClass* pClass = &g_pRules->m_lstClasses[(unsigned char)nClass];
    int nSkillPoints = m_nSkillPoints;
    int nNumSkills = g_pRules->m_nNumSkills;

    for (int i = 1; nSkillPoints > 0 && i <= nNumSkills; i++)
    {
        int nSkill = pClass->GetRecommendedSkill(i);
        if (nSkill != -1)
        {
            if (!bAllSkills)
            {
                CSWSkill* pSkill = &g_pRules->m_lstSkills[(unsigned short)nSkill];
                if (!pSkill->m_bNPCCanUse)
                {
                    continue;
                }
                if (m_nRace == CSWRace::CRACE_DROID &&
                    !pSkill->m_bDroidCanUse)
                {
                    continue;
                }
            }
            while (IncreaseSkillRank(nSkill))
            {
            }
            nSkillPoints = m_nSkillPoints;
        }
    }
}
// PC 0x00649FE0  Xbox 0x000AC980
void CSWCCreatureStats::RemoveKnownSpell(unsigned char nClass,
                                         unsigned long nSpell)
{
    TraceKnownSpells();
    if (nClass < 2)
    {
        if (g_pRules->m_pSpellArray->GetSpell(nSpell) != NULL)
        {
            m_aClassInfo[nClass].RemoveKnownSpell(0, nSpell);
        }
    }
}
// PC 0x0064A050  Xbox 0x000AC9F0
CSWCCreatureStats_ClassInfo::CSWCCreatureStats_ClassInfo()
{
    TraceKnownSpells();
    m_nClass = 0;
    m_nLevel = 0;
    m_nSchool = 0;
    m_nDomain1 = 0xFF;
    m_nDomain2 = 0xFF;
    memset(m_aSpellsPerDayLeft, 0, sizeof(m_aSpellsPerDayLeft));
}
// Dead code: not in the PC executable
void CSWCCreatureStats_ClassInfo::RemoveKnownSpell(unsigned char nLevel,
                                                   unsigned long nSpell)
{
    if (nLevel < SPELL_LEVEL_COUNT)
    {
        if (m_pKnownSpellList[nLevel].IndexOf(nSpell) >= 0)
        {
            m_pKnownSpellList[nLevel].Remove(nSpell);
        }
    }
}
// PC 0x0064A0D0  Xbox 0x000ACA70
void CSWCLevelUpStats::SetSTRBase(unsigned char nValue)
{
    m_aAbilities[0] = nValue;
    m_nStrength = nValue + g_pRules->m_lstRaces[m_nRace].m_nStrengthAdjust;
    InitializeCombatInformation();
}
// PC 0x0064A100  Xbox 0x000ACAA0
void CSWCLevelUpStats::SetDEXBase(unsigned char nValue, BOOL bUpdate)
{
    int nOldArmor = m_nArmorClass - (char)(m_nDexterityBonus +
                                           (int)floor(m_nDexterity * 0.5) - 5);
    unsigned short nRace = m_nRace;
    m_aAbilities[1] = nValue;
    m_nDexterity = nValue + g_pRules->m_lstRaces[nRace].m_nDexterityAdjust;
    SetReflexSavingThrow();
    if (bUpdate)
    {
        m_nArmorClass = nOldArmor + (char)(m_nDexterityBonus +
                                           (int)floor(m_nDexterity * 0.5) - 5);
    }
    else
    {
        m_nArmorClass =
            (char)(m_nDexterityBonus + (int)floor(m_nDexterity * 0.5) - 5) + 10;
    }
    InitializeCombatInformation();
}
// PC 0x0064A1F0  Xbox 0x000ACB90
void CSWCLevelUpStats::SetClass(unsigned char nIndex, unsigned char nClass)
{
    if (nIndex < 2)
    {
        m_aClassInfo[nIndex].m_nClass = nClass;
        SetReflexSavingThrow();
        SetWillSavingThrow();
        SetFortSavingThrow();
        if (m_nHitPointsBase == 0)
        {
            short nHitDie = g_pRules->m_lstClasses[nClass].m_nHitDie;
            m_nHitPointsBase = nHitDie;
            short nHitPoints = nHitDie + CalcStatModifier(m_nConstitution);
            if (nHitPoints < 1)
            {
                nHitPoints = 1;
            }
            m_nMaxHitPoints = nHitPoints;
            m_nCurrentHitPoints = nHitPoints;
        }
        InitializeCombatInformation();
    }
}
// PC 0x0064A2A0  Xbox 0x000ACC40
void CSWCLevelUpStats::SetClassLevel(unsigned char nIndex, unsigned char nLevel)
{
    if (nIndex < 2)
    {
        m_aClassInfo[nIndex].m_nLevel = nLevel;
        SetReflexSavingThrow();
        SetWillSavingThrow();
        SetFortSavingThrow();
        InitializeCombatInformation();
    }
}
// PC 0x0064A2E0  Xbox 0x000ACC80
BOOL CSWCLevelUpStats::FeatRequirementsMet(unsigned short nFeat,
                                         CExoArrayList<unsigned short>* pList)
{
    CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
    if (pFeat == NULL)
    {
        return FALSE;
    }

    CSWClass* pLeveledClass = &g_pRules->m_lstClasses[GetClassLeveledUpIn()];
    unsigned char nGrantedLevel = pLeveledClass->GetLevelFeatGranted(nFeat);
    if (nGrantedLevel != CSWClass::FEAT_GRANTED_LEVEL_INVALID &&
        nGrantedLevel > GetLevel())
    {
        return FALSE;
    }

    if (pFeat->m_nMinSpellLevel != 0)
    {
        BOOL bSpellLevelMet = FALSE;
        unsigned char i = 0;
        while (!bSpellLevelMet)
        {
            if (i >= m_nClassCount)
            {
                break;
            }
            unsigned char nClass = GetClass(i);
            CSWClass* pClass = &g_pRules->m_lstClasses[nClass];
            if (pClass->m_bSpellCaster)
            {
                unsigned char nCharisma = m_aAbilities[ABILITY_CHARISMA];
                unsigned char nSpellLevel = pFeat->m_nMinSpellLevel;
                unsigned short nRace = m_nRace;
                unsigned char nClassLevel = GetClassLevel(i);
                if (pClass->GetSpellsKnownPerLevel(nClassLevel,
                        nSpellLevel, nClass, nRace, nCharisma) != 0)
                {
                    bSpellLevelMet = TRUE;
                }
            }
            i++;
        }
        if (!bSpellLevelMet)
        {
            return FALSE;
        }
    }

    if (pFeat->m_nMinCharLevel > GetLevel())
    {
        return FALSE;
    }
    unsigned char nMinAttackBonus = pFeat->m_nMinAttackBonus;
    if (nMinAttackBonus > GetBaseAttackBonus())
    {
        return FALSE;
    }
    if (pFeat->m_nMinStrength > m_aAbilities[ABILITY_STRENGTH])
    {
        return FALSE;
    }
    if (pFeat->m_nMinDexterity > m_aAbilities[ABILITY_DEXTERITY])
    {
        return FALSE;
    }
    if (pFeat->m_nMinIntelligence > m_aAbilities[ABILITY_INTELLIGENCE])
    {
        return FALSE;
    }
    if (pFeat->m_nMinWisdom > m_aAbilities[ABILITY_WISDOM])
    {
        return FALSE;
    }
    if (!HasFeatPrereq(pFeat, pList))
    {
        return FALSE;
    }
    unsigned short nSkill = pFeat->m_nRequiredSkill;
    if (nSkill != CSWSkill::SKILL_INVALID && !GetCanUseSkill(nSkill))
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x0064A4C0  Xbox 0x000ACE60
BOOL CSWCLevelUpStats::CanChooseFeat(unsigned short nFeat, unsigned char nNormal,
                                  unsigned char nBonus,
                                  CExoArrayList<unsigned short>* pList)
{
    BOOL bNormal = FALSE;
    BOOL bBonus = FALSE;
    CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
    if (pFeat == NULL)
    {
        return FALSE;
    }
    if (nNormal == 0 && nBonus == 0)
    {
        return FALSE;
    }
    int nNumFeats = m_lstFeats.num;
    for (unsigned short i = 0; i < (unsigned short)nNumFeats; i++)
    {
        if (nFeat == GetFeat(i))
        {
            return FALSE;
        }
    }
    for (unsigned short j = 0; j < pList->num; j++)
    {
        if (nFeat == pList->element[j])
        {
            return FALSE;
        }
    }
    if (!FeatRequirementsMet(nFeat, pList))
    {
        return FALSE;
    }
    SetNormalBonusFlags(nFeat, bNormal, bBonus);
    if (!bNormal && !bBonus)
    {
        return FALSE;
    }

    BOOL bAssigned = FALSE;
    unsigned char nNormalLeft = nNormal;
    unsigned char nBonusLeft = nBonus;
    CExoArrayList<int> lstAssigned;
    lstAssigned.SetSize(pList->num);
    for (int k = 0; k < pList->num; k++)
    {
        lstAssigned[k] = 0;
    }
    for (unsigned short l = 0; l < pList->num; l++)
    {
        SetNormalBonusFlags(pList->element[l], bNormal, bBonus);
        if (bNormal && !bBonus)
        {
            if (nNormalLeft == 0)
            {
                return FALSE;
            }
            nNormalLeft--;
            lstAssigned[l] = 1;
        }
        if (!bNormal && bBonus && nBonusLeft)
        {
            if (nBonusLeft == 0)
            {
                return FALSE;
            }
            nBonusLeft--;
            lstAssigned[l] = 1;
        }
    }
    SetNormalBonusFlags(nFeat, bNormal, bBonus);
    if (bNormal && !bBonus)
    {
        if (nNormalLeft == 0)
        {
            return FALSE;
        }
        nNormalLeft--;
        bAssigned = TRUE;
    }
    if (!bNormal && bBonus)
    {
        if (nBonusLeft == 0)
        {
            return FALSE;
        }
        nBonusLeft--;
        bAssigned = TRUE;
    }
    for (unsigned short m = 0; m < pList->num; m++)
    {
        if (!lstAssigned[m])
        {
            if (nNormalLeft)
            {
                nNormalLeft--;
            }
            else if (nBonusLeft)
            {
                nBonusLeft--;
            }
            else
            {
                return FALSE;
            }
        }
    }
    if (!bAssigned && !nNormalLeft && !nBonusLeft)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006497A0  Xbox 0x000AC1A0
BOOL CSWCLevelUpStats::HasSpellPrereq(CSWSpell* pSpell,
                                    CExoArrayList<unsigned long>* pList)
{
    unsigned long nSpell = pSpell->m_aMasterSpells[0];
    if (nSpell != CSWSpell::SPELL_INVALID)
    {
        int* pMaster = pSpell->m_aMasterSpells;
        do
        {
            if (!HasSpell(0, nSpell) && pList->IndexOf(nSpell) == -1)
            {
                return FALSE;
            }
            nSpell = *++pMaster;
        } while (nSpell != CSWSpell::SPELL_INVALID);
    }
    nSpell = pSpell->m_aPrerequisites[0];
    if (nSpell != CSWSpell::SPELL_INVALID)
    {
        int* pPrereq = pSpell->m_aPrerequisites;
        do
        {
            if (!HasSpell(0, nSpell) && pList->IndexOf(nSpell) == -1)
            {
                return FALSE;
            }
            nSpell = *++pPrereq;
        } while (nSpell != CSWSpell::SPELL_INVALID);
    }
    unsigned char nSpellLevel = pSpell->GetSpellLevel(GetClass(m_nClassCount - 1));
    return GetLevel() >= nSpellLevel;
}
// PC 0x006498A0  Xbox 0x000AC2A0
BOOL CSWCLevelUpStats::HasFeatPrereq(CSWFeat* pFeat,
                                   CExoArrayList<unsigned short>* pList)
{
    unsigned short nFeat = pFeat->m_nPrereqFeat1;
    if (nFeat != CSWFeat::FEAT_INVALID && !FeatAcquired(nFeat, pList))
    {
        return FALSE;
    }
    nFeat = pFeat->m_nPrereqFeat2;
    if (nFeat != CSWFeat::FEAT_INVALID && !FeatAcquired(nFeat, pList))
    {
        return FALSE;
    }

    BOOL bHasOrPrereq = FALSE;
    BOOL bOrPrereqAcquired = FALSE;
    int i = 0;
    do
    {
        if (i >= 5)
        {
            break;
        }
        nFeat = pFeat->GetOrPrereqFeat((unsigned char)i);
        if (nFeat != CSWFeat::FEAT_INVALID)
        {
            bHasOrPrereq = TRUE;
            if (FeatAcquired(nFeat, pList))
            {
                bOrPrereqAcquired = TRUE;
            }
        }
        i++;
    } while (!bOrPrereqAcquired);
    if (bHasOrPrereq && !bOrPrereqAcquired)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00649950  Xbox 0x000AC350
void CSWCLevelUpStats::AddGrantedFeats(CExoArrayList<unsigned long>* pList)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCLevelUpStats::AddGrantedFeats() attack modifier %d\n", CalculateAttackModifier());
    }
    CSWRace* pRace = &g_pRules->m_lstRaces[m_nRace];
    for (int i = 0; i < g_pRules->m_nNumFeats; i++)
    {
        if (g_pRules->GetFeat(i) != NULL)
        {
            if (GetLevel() == 1 && m_nExperience == 0 &&
                pRace->IsFirstLevelGrantedFeat(i))
            {
                m_lstFeats.AddUnique(i);
                if (pList != NULL)
                {
                    pList->Add(i);
                }
            }
            else
            {
                CSWClass* pClass =
                    &g_pRules->m_lstClasses[GetClassLeveledUpIn()];
                unsigned char nGrantedLevel;
                if (pClass != NULL &&
                    pClass->IsGrantedFeat(i, nGrantedLevel) &&
                    nGrantedLevel == GetClassLevel(m_nClassCount - 1))
                {
                    m_lstFeats.AddUnique(i);
                    if (pList != NULL)
                    {
                        pList->Add(i);
                    }
                }
            }
        }
    }
}
// PC 0x00649A70  Xbox 0x000AC470
void CSWCLevelUpStats::ClearPackage()
{
    m_nSkillPoints = 0;
    ClearSkills();
    UpdateAbilityModifiedSkillRanks();
    ClearFeats();
    ClearKnownSpells();
    AddGrantedFeats(NULL);
    while (m_lstInventoryRes.num != 0)
    {
        m_lstInventoryRes.DelIndex(m_lstInventoryRes.num - 1);
    }
}
// PC 0x00649B50  Xbox 0x000AC550
BOOL CSWCLevelUpStats::CanChooseSpell(unsigned long nSpell, unsigned char nMax,
                                   CExoArrayList<unsigned long>* pList)
{
    unsigned char nClass = m_nClassCount - 1;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    if (pSpell == NULL)
    {
        return FALSE;
    }
    else
    {
        if (pSpell->m_nUserType != CSWSpell::USER_TYPE_FORCE_POWER &&
            pSpell->m_nUserType != CSWSpell::USER_TYPE_LEVEL_UP_ALTERNATE)
        {
            return FALSE;
        }
        if (nMax == 0)
        {
            return FALSE;
        }
        for (unsigned short i = 0; i < GetNumberKnownSpells(nClass, 0); i++)
        {
            if (nSpell == GetKnownSpell(nClass, 0, i))
            {
                return FALSE;
            }
        }
        for (unsigned short j = 0; j < pList->num; j++)
        {
            if (nSpell == pList->element[j])
            {
                return FALSE;
            }
        }
        if (!HasSpellPrereq(pSpell, pList))
        {
            return FALSE;
        }
        return nMax - pList->num > 0;
    }
}
// PC 0x00649C30  Xbox 0x000AC630
unsigned char CSWCLevelUpStats::AddDefaultPackageSpells(
    CExoArrayList<unsigned long>* pList)
{
    unsigned char nSpells = ComputeNumberKnownSpellsLeft();
    unsigned char nClass = GetClassLeveledUpIn();
    int nChosen = 0;
    int nNumSpells = g_pRules->m_pSpellArray->GetNumSpells();
    CSWClass* pClass = &g_pRules->m_lstClasses[nClass];
    int i = 1;

    if (pClass->m_bSpellCaster)
    {
        unsigned char nAlignment = GetSimpleAlignmentGoodEvil();
        int nSide = CSWClass::SPELL_RECOMMEND_LIGHT;
        if (nAlignment == CSWSCreatureStats::ALIGNMENT_EVIL)
        {
            nSide = CSWClass::SPELL_RECOMMEND_DARK;
        }
        while (nChosen < nSpells)
        {
            unsigned short nSpell;
            if (i > nNumSpells)
            {
                break;
            }
            nSpell = (unsigned short)pClass->GetRecommendedSpell(nSide, i);
            if (nSpell != CSWSpell::SPELL_INVALID)
            {
                if (CanChooseSpell(nSpell, nSpells, pList))
                {
                    pList->Add(nSpell);
                    nChosen++;
                }
                i++;
            }
        }
        return nSpells;
    }
    return nSpells;
}
// PC 0x00649D60  Xbox 0x000AC760
void CSWCCreatureStats::InitializeCombatInformation()
{
    CCombatInformation* pInfo = m_pCombatInformation;
    if (pInfo)
    {
        pInfo->m_nNumAttacks = CalculateNumAttacks();

        int nAttackMod = CalculateAttackModifier();
        if (pInfo)
        {
            pInfo->m_nOnHandAttackMod = nAttackMod;
        }
        pInfo->m_nOnHandDamageMod = GetSTRMod();
        pInfo->m_nUnarmedDamageDice = CalculateUnarmedDamageDice();
        pInfo->m_nUnarmedDamageDie = CalculateUnarmedDamageDie();
        pInfo->m_nOnHandCriticalRange = 1;
    }
}
// PC 0x00649260  Xbox 0x000ABCE0
BOOL CSWCLevelUpStats::FeatAcquired(unsigned short nFeat,
                                    CExoArrayList<unsigned short>* pList)
{
    if (nFeat == CSWFeat::FEAT_INVALID)
    {
        return FALSE;
    }
    if (CSWCCreatureStats::FeatAcquired(nFeat))
    {
        return TRUE;
    }
    if (pList != NULL)
    {
        for (unsigned short i = 0; i < pList->num; i++)
        {
            if (nFeat == pList->element[i])
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x006492C0  Xbox 0x000ABD40
BOOL CSWCCreatureStats::HasSpell(unsigned char nLevel, unsigned long nSpell)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        FeatAcquired(0);
    }
    for (unsigned char i = 0; i < m_nClassCount; i++)
    {
        CSWCCreatureStats_ClassInfo* pInfo = &m_aClassInfo[i];
        for (int j = 0; j < (unsigned short)pInfo->m_pKnownSpellList[nLevel].num;
             j++)
        {
            if (pInfo->m_pKnownSpellList[nLevel][j] == nSpell)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x00649340  Xbox 0x000ABDB0
BOOL CSWCCreatureStats::HasFeat(unsigned short nFeat)
{
    if (NWCCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWCCreatureStats::HasFeat() unarmed damage dice %d\n", CalculateUnarmedDamageDice());
    }
    int nCount = m_lstFeats.num;
    for (int nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (m_lstFeats.element[nIndex] == nFeat)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00649380  Xbox 0x000ABDF0
void CSWCCreatureStats::UpdateAbilityModifiedSkillRanks()
{
    for (unsigned short i = 0; i < g_pRules->m_nNumSkills; i++)
    {
        if (!g_pRules->m_lstSkills[i].m_bUntrained &&
            GetSkillRankBase(i) == 0)
        {
            SetSkillRank(i, 0);
        }
        else
        {
            SetSkillRank(i, GetSkillRankBase(i) + GetSkillModifier(i));
        }
    }
}
// Dead code: not in the PC executable
unsigned char CSWCCreatureStats::CalculateUnarmedDamageDice()
{
    int nSizeCategory;
    g_pRules->m_p2DArrays->m_pAppearance->GetINTEntry(
        g_pRules->m_lstRaces[m_nRace].m_nAppearance,
        CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY, &nSizeCategory);
    return 0;
}
// Dead code: not in the PC executable
unsigned char CSWCCreatureStats::CalculateUnarmedDamageDie()
{
    int nSizeCategory;
    g_pRules->m_p2DArrays->m_pAppearance->GetINTEntry(
        g_pRules->m_lstRaces[m_nRace].m_nAppearance,
        CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY, &nSizeCategory);
    return 0;
}
// Dead code: not in the PC executable
unsigned char CSWCCreatureStats::CalculateCriticalHitRange()
{
    return 1;
}
// PC 0x0064A770  Xbox 0x000AD120
unsigned char CSWCLevelUpStats::AddDefaultPackageFeats(
    int nClass, CExoArrayList<unsigned short>* pList, BOOL bNormal, BOOL bBonus)
{
    unsigned char nNormal = 0;
    unsigned char nBonus = 0;
    CalcNumberFeats(nNormal, nBonus);
    if (!bNormal)
    {
        nNormal = 0;
    }
    if (!bBonus)
    {
        nBonus = 0;
    }

    unsigned char nFeatsLeft = nBonus + nNormal;
    CSWClass* pClass = &g_pRules->m_lstClasses[(unsigned char)nClass];

    for (int i = 1, nNumFeats = g_pRules->m_nNumFeats;
         nFeatsLeft > 0 && i <= nNumFeats; i++)
    {
        unsigned short nFeat = (unsigned short)pClass->GetRecommendedFeat(i);
        if (nFeat != -1 && CanChooseFeat(nFeat, nNormal, nBonus, pList))
        {
            pList->Add(nFeat);
            nFeatsLeft--;
        }
    }
    return nFeatsLeft;
}
// PC 0x0064A870  Xbox 0x000AD220
void CSWCCreatureStats_ClassInfo::GetMenuInfo(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, unsigned long nType,
    unsigned long nForcePoints, unsigned long nLevel, int nExclusion,
    unsigned long nItemMask, float fDistance)
{
    CExoArrayList<CSWSpell*> lstSpells;
    CExoArrayList<short> lstPriorities;
    CExoArrayList<short> lstSlots;
    CExoArrayList<unsigned long> lstSpellIds;

    if (g_pAppManager->m_pServerExoApp->GetModule()->GetArea()->GetPlayerRestrictMode() == 0)
    {
        for (int i = 0; i < GetNumberKnownSpells(0); i++)
        {
            unsigned long nSpellId = m_pKnownSpellList[0][i];
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
            if (pSpell != NULL && !(pSpell->m_nExclusion & nExclusion))
            {
                unsigned char nCount = pSpell->m_nSubRadialSpellCount;
                for (int j = 0; j < nCount; j++)
                {
                    short nPriority = pSpell->GetPriority(j);
                    short nSlot = pSpell->GetSlot(j);
                    if (pSpell->GetSubRadialSpell(j) / 1000 == nType)
                    {
                        BOOL bInserted = FALSE;
                        for (int k = 0; k < lstSpells.num && !bInserted; k++)
                        {
                            if (lstSlots[k] == nSlot)
                            {
                                bInserted = TRUE;
                                if (lstPriorities[k] < nPriority)
                                {
                                    lstPriorities[k] = nPriority;
                                    lstSpells[k] = pSpell;
                                    lstSpellIds[k] = nSpellId;
                                }
                            }
                            else if (lstSlots[k] > nSlot)
                            {
                                bInserted = TRUE;
                                lstPriorities.Insert(nPriority, k);
                                lstSlots.Insert(nSlot, k);
                                lstSpells.Insert(pSpell, k);
                                lstSpellIds.Insert(nSpellId, k);
                            }
                        }
                        if (!bInserted)
                        {
                            lstSpells.Add(pSpell);
                            lstPriorities.Add(nPriority);
                            lstSlots.Add(nSlot);
                            lstSpellIds.Add(nSpellId);
                        }
                    }
                }
            }
        }

        int nAction = lstActions.num;
        for (int iSpell = 0; iSpell < lstSpells.num; nAction++, iSpell++)
        {
            CSWSpell* pSpell = lstSpells[iSpell];
            BOOL bEnabled = TRUE;
            lstActions.SetSize(nAction + 1);
            lstActions[nAction].m_sName =
                g_pAppManager->GetClientExoApp()->GetGUIString(pSpell->GetNameStrRef());
            lstActions[nAction].m_nAction =
                lstSpellIds[iSpell] | CSWGuiInterfaceAction::SPELL_ACTION_MASK;
            lstActions[nAction].m_resIcon = pSpell->m_resIcon;
            lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_NONE;
            if (pSpell->GetAdjustedForcePoints(nLevel, TRUE) > nForcePoints)
            {
                bEnabled = FALSE;
                lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_FORCE_POINTS;
            }
            float fRange = GetMinSpellRange(pSpell->m_sRange);
            if (fRange * fRange >= fDistance)
            {
                bEnabled = FALSE;
                lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_RANGE;
            }
            if (nItemMask & pSpell->m_nForbidItemMask)
            {
                bEnabled = FALSE;
                lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_FORBIDDEN_ITEM;
            }
            else if (bEnabled && (nItemMask & pSpell->m_nRequireItemMask) != pSpell->m_nRequireItemMask)
            {
                bEnabled = FALSE;
                lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_REQUIRED_ITEM;
            }
            lstActions[nAction].m_bEnabled = bEnabled;
        }
    }
}
// Dead code: not in the PC executable
int CSWCCreatureStats::CalculateAttackModifier()
{
    return GetSTRMod();
}
// Dead code: not in the PC executable
int CSWCCreatureStats::CalculateDamageModifier()
{
    return GetSTRMod();
}

static inline void TraceKnownSpells()
{
    TraceClassInfo();
}

static inline void TraceClassInfo()
{
    TraceCreatureStats();
}

static inline void TraceCreatureStats()
{
}

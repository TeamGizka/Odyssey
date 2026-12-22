#include "nwscreaturestats.h"
#include "nwsitem.h"
#include "nwitem.h"
#include "nwsobject.h"
#include "nwsplaceable.h"
#include "nwitem.h"
#include "nwmessage.h"
#include "nwrules.h"
#include "nwrace.h"
#include "nwspell.h"
#include "nwfeat.h"
#include "nwskill.h"
#include "nwclass.h"
#include "nwscombatround.h"
#include "swmain.h"
#include <math.h>
#include <stdlib.h>
#include "appmanager.h"
#include "serverexoapp.h"
#include "serverinfo.h"
#include "serveraimaster.h"
#include "nwsmodule.h"
#include "nwsscriptevent.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwcreaturelevelstats.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "resgff.h"
#include "swmain.h"
#include "partytables.h"
#include "nwsplayer.h"
#include "clientexoapp.h"
#include "nwscript.h"

#define NWSCREATURESTATS_DEBUG 0


enum { DEFAULT_CRITICAL_HIT_ROLL = 20, INVALID_FACTION = -1,
       NO_DUPLICATING_HEAD = 255 };
// PC 0x0063E7C0
int CSWSCreatureStats::GetFavoredEnemyBonus(CSWSCreature* pCreature)
{

    for (int nClass = 0; nClass < m_nNumMultiClasses; nClass++)
    {
    }
    return 0;
}
// PC 0x006475C0
CSWSStats_SpellLikeAbility::CSWSStats_SpellLikeAbility()
{
    m_nSpell = 0;
    m_nSpellFlags = 1;
    m_nLevel = 0;
}
// PC 0x00649660  Xbox 0x001A0290
void CSWSCreatureStats_ClassInfo::AddKnownSpell(unsigned char nLevel,
                                               unsigned long nSpell)
{
    if (nLevel < 1)
    {
        if (m_lstKnownSpells[nLevel].IndexOf(nSpell) == -1)
        {
            m_lstKnownSpells[nLevel].Add(nSpell);
        }
    }
}
// Dead code: not in the PC executable
BOOL CSWSCreatureStats::GetWeaponFocus(CSWSItem* pItem)
{
    int nBonus = 0;
    if (pItem != NULL && pItem->GetBaseItem() != NULL)
    {
        unsigned short nFeat = pItem->GetBaseItem()->m_nFocFeat;
        if (nFeat != 0 && HasFeat(nFeat))
        {
            nBonus = 1;
        }
    }
    return nBonus;
}
// PC 0x005AC9F0  Xbox 0x001A5370
CSWSCreatureStats_ClassInfo::CSWSCreatureStats_ClassInfo()
{
    m_nClass = 0;
    m_nLevel = 0;
    m_nNegativeLevels = 0;
    m_nClassData = 0;
    m_nClassState[0] = 0;
    m_nClassState[1] = 0;
    m_nClassState[2] = 1;

    memset(m_nSpellsPerDayLeft, 0, sizeof(m_nSpellsPerDayLeft));
    memset(m_nMaxSpellsPerDayLeft, 0, sizeof(m_nMaxSpellsPerDayLeft));
    memset(m_nSpellCounts, 0, sizeof(m_nSpellCounts));
}
// PC 0x005A76E0  Xbox 0x001A0200
CSWSCreatureStats_ClassInfo::~CSWSCreatureStats_ClassInfo()
{
    m_lstKnownSpells[0].SetSize(0);
}
// PC 0x005A7770  Xbox 0x001A0300
int CSWSCreatureStats::GetMeleeAttackBonus(BOOL bOffHand, BOOL bIncludeBase,
                                         BOOL bTouchAttack, BOOL bForceOnHand)
{
    int nBonus = 0;
    CSWSItem* pWeapon;
    if (bOffHand && !bForceOnHand)
    {
        pWeapon = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    }
    else
    {
        pWeapon = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    }

    if (pWeapon != NULL &&
        g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nRangedWeapon > 0)
    {
        return 0;
    }

    if (bIncludeBase == TRUE)
    {
        int nCapped = 0;
        nBonus = m_pCreature->GetTotalEffectBonus(
            CSWSCreature::EFFECT_BONUS_ATTACK, NULL, nCapped, FALSE, FALSE, 0, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, bOffHand);
        nBonus += GetBaseAttackBonus();
    }

    int nStrengthBonus = 0;
    int nDexterityBonus = 0;
    if (GetWeaponFinesse(pWeapon))
    {
        nDexterityBonus += GetDEXMod(FALSE);
    }
    else
    {
        nStrengthBonus += m_nStrengthModifier;
    }
    nBonus += nDexterityBonus + nStrengthBonus;
    nBonus += GetWeaponFocus(pWeapon);

    if (!bTouchAttack)
    {
        int nTwoWeaponPenalty = 0;
        CSWSItem* pOtherWeapon;
        if (!bForceOnHand)
        {
            pOtherWeapon = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        }
        else
        {
            pOtherWeapon = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        }
        if (!bOffHand)
        {
            if (pOtherWeapon != NULL &&
                g_pRules->m_pBaseItemArray->GetBaseItem(pOtherWeapon->GetBaseItemType())->m_nWeaponType != 0)
            {
                nTwoWeaponPenalty = -6;
                if (m_pCreature->GetRelativeWeaponSize(pOtherWeapon) == -1 ||
                    g_pRules->m_pBaseItemArray->GetBaseItem(pOtherWeapon->GetBaseItemType())->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
                {
                    nTwoWeaponPenalty = -4;
                }
                if (HasFeat(CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING))
                {
                    nTwoWeaponPenalty += 4;
                }
                else if (HasFeat(CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING))
                {
                    nTwoWeaponPenalty += 2;
                }
            }
        }
        else if (pOtherWeapon != NULL)
        {
            nTwoWeaponPenalty = -10;
            if (HasFeat(CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponPenalty = -2;
            }
            else if (HasFeat(CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponPenalty = -4;
            }
            else if (HasFeat(CSWFeat::FEAT_AMBIDEXTERITY))
            {
                nTwoWeaponPenalty = -6;
            }
        }
        nBonus += nTwoWeaponPenalty;
    }

    int nDuelingBonus = 0;
    CSWSItem* pRightHand = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    CSWSItem* pLeftHand = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    if (pRightHand != NULL && pLeftHand == NULL)
    {
        CSWBaseItem* pBaseItem = pRightHand->GetBaseItem();
        if (pBaseItem != NULL &&
            (pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 ||
             pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
        {
            if (HasFeat(CSWFeat::FEAT_MASTER_DUELING))
            {
                nDuelingBonus = 3;
            }
            else if (HasFeat(CSWFeat::FEAT_IMPROVED_DUELING))
            {
                nDuelingBonus = 2;
            }
            else if (HasFeat(CSWFeat::FEAT_DUELING))
            {
                nDuelingBonus = 1;
            }
        }
    }
    return nBonus + nDuelingBonus;
}
// PC 0x005A7A20  Xbox 0x001A05B0
int CSWSCreatureStats::GetMeleeDamageBonus(BOOL bOffHand)
{
    CSWSItem* pItem;
    if (bOffHand)
    {
        pItem = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        if (pItem == NULL ||
            g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nWeaponWield !=
                CSWBaseItem::WIELD_DOUBLE_WEAPON)
        {
            pItem = NULL;
        }
    }
    else
    {
        pItem = m_pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    }

    if (pItem != NULL &&
        g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nRangedWeapon > 0)
    {
        return 0;
    }

    int nDamageBonus;
    if (bOffHand)
    {
        int nStrengthBonus;
        if (m_nStrengthModifier > 0)
            nStrengthBonus = (int)(m_nStrengthModifier * 0.5f);
        else
            nStrengthBonus = m_nStrengthModifier;
        nDamageBonus = nStrengthBonus;
    }
    else
    {
        BOOL bTwoHanded = FALSE;
        if (pItem != NULL)
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            if (pBaseItem->m_nWeaponSize - m_pCreature->m_nCreatureSize == 1 &&
                pBaseItem->m_nWeaponWield != CSWBaseItem::WIELD_DOUBLE_WEAPON)
            {
                bTwoHanded = TRUE;
            }
        }

        if (bTwoHanded)
        {
            int nStrengthBonus;
            if (m_nStrengthModifier > 0)
                nStrengthBonus = (int)(m_nStrengthModifier * 1.5f);
            else
                nStrengthBonus = m_nStrengthModifier;
            nDamageBonus = nStrengthBonus;
        }
        else
        {
            nDamageBonus = m_nStrengthModifier;
        }
    }

    int nSpecializationBonus = 0;
    if (GetWeaponSpecialization(pItem))
        nSpecializationBonus = WEAPON_SPECIALIZATION_DAMAGE_BONUS;
    return nDamageBonus + nSpecializationBonus;
}
// PC 0x005A7B60  Xbox 0x001A06F0
int CSWSCreatureStats::GetRangedAttackBonus(BOOL bOffHand, BOOL bIncludeBase,
                                            BOOL bTouchAttack)
{
    int nBonus = 0;
    CSWSItem* pWeapon = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_RIGHTHAND);

    if (pWeapon != NULL &&
        g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nRangedWeapon <= 0)
    {
        return 0;
    }

    if (bIncludeBase == TRUE)
    {
        int nCapped = 0;
        nBonus = m_pCreature->GetTotalEffectBonus(
            CSWSCreature::EFFECT_BONUS_ATTACK, NULL, nCapped, FALSE, FALSE, 0, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE);
        nBonus += GetBaseAttackBonus();
    }

    int nTwoWeaponPenalty = 0;
    CSWSItem* pOffHand = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_LEFTHAND);
    if (!bOffHand)
    {
        if (pOffHand != NULL &&
            g_pRules->m_pBaseItemArray->GetBaseItem(pOffHand->GetBaseItemType())->m_nWeaponType != 0)
        {
            nTwoWeaponPenalty = -6;
            if (m_pCreature->GetRelativeWeaponSize(pWeapon) <= -1 ||
                g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
            {
                nTwoWeaponPenalty = -4;
            }
            if (HasFeat(CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponPenalty += 4;
            }
            else if (HasFeat(CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponPenalty += 2;
            }
        }
    }
    else if (pWeapon != NULL)
    {
        nTwoWeaponPenalty = -10;
        if (HasFeat(CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING))
        {
            nTwoWeaponPenalty = -2;
        }
        else if (HasFeat(CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING))
        {
            nTwoWeaponPenalty = -4;
        }
        else if (HasFeat(CSWFeat::FEAT_AMBIDEXTERITY))
        {
            nTwoWeaponPenalty = -6;
        }
    }
    nBonus += nTwoWeaponPenalty;
    nBonus += GetDEXMod(FALSE);
    nBonus += GetWeaponFocus(pWeapon);

    int nDuelingBonus = 0;
    CSWSItem* pRightHand = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_RIGHTHAND);
    CSWSItem* pLeftHand = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_LEFTHAND);
    if (pRightHand != NULL && pLeftHand == NULL)
    {
        CSWBaseItem* pBaseItem = pRightHand->GetBaseItem();
        if (pBaseItem != NULL &&
            (pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 ||
             pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
        {
            if (HasFeat(CSWFeat::FEAT_MASTER_DUELING))
            {
                nDuelingBonus = 3;
            }
            else if (HasFeat(CSWFeat::FEAT_IMPROVED_DUELING))
            {
                nDuelingBonus = 2;
            }
            else if (HasFeat(CSWFeat::FEAT_DUELING))
            {
                nDuelingBonus = 1;
            }
        }
    }
    return nBonus + nDuelingBonus;
}
// PC 0x005ACA80  Xbox 0x001A5400
CSWSCreatureStats::CSWSCreatureStats(CSWSCreature* pCreature)
{
    m_lstLevelStats.Add(new CSWLevelStats);
    m_nNumMultiClasses = 1;
    m_nStartingPackage = 0;
    m_cConversation = "";
    m_bInterruptable = TRUE;
    m_bIsPC = TRUE;
    m_bIsAIDisabledPossess = FALSE;
    m_bIsAIDisabledOverride = FALSE;
    m_nGender = 0;
    m_nAge = 0;
    m_nRace = CSWRace::CRACE_HUMAN;
    m_sSubrace = "";
    m_nSubraceIndex = 0;
    SetClassLevel(0, 1);
    SetClass(0, 0);
    m_nNumMultiClasses = MAX_CLASSES;
    for (int nClass = 1; nClass < MAX_CLASSES; nClass++)
    {
        SetClassLevel(nClass, 0);
        SetClass(nClass, CSWClass::CCLASS_INVALID);
    }
    m_nNumMultiClasses = 1;
    m_nSkillPoints = 0;
    m_nArmorCheckPenalty = 0;
    m_nShieldCheckPenalty = 0;
    m_nAttacksPerRound = 0;
    m_nExperience = 0;
    m_nGoodEvilAlignment = 0;
    m_pCreature = pCreature;
    m_nDamageRoll = 0;
    m_nCriticalHitRoll = DEFAULT_CRITICAL_HIT_ROLL;
    m_nCriticalHitMultiplier = 0;
    m_nACArmorMod = 0;
    m_nACArmorNeg = 0;
    m_nACShieldMod = 0;
    m_nACShieldNeg = 0;
    m_nACDodgeMod = 0;
    m_nACDodgeNeg = 0;
    m_nACDeflectionMod = 0;
    m_nACDeflectionNeg = 0;
    m_nACNaturalMod = 0;
    m_nACNaturalNeg = 0;
    m_nACNaturalBase = 0;
    m_nACArmorBase = 0;
    m_nACShieldBase = 0;
    m_nEnemyAttackBonus = 0;
    m_nACVersusPtr = 0;
    m_nAttackBonusPtr = 0;
    m_nDamageReductionPtr = 0;
    m_nDamageResistancePtr = 0;
    m_nDamageBonusPtr = 0;
    m_nAIStatePtr = 0;
    m_nTempHitpointsPtr = 0;
    m_nEffectIconPtr = 0;
    m_nSanctuaryPtr = 0;
    m_nInvisibilityPtr = 0;
    m_nAbilityPtr = 0;
    m_nForceResistancePtr = 0;
    m_nSeeInvisiblePtr = 0;
    m_nUltraVisionPtr = 0;
    m_nMissChancePtr = 0;
    m_nConcealmentPtr = 0;
    m_nBlindnessPtr = 0;
    m_nWalkAnimationPtr = 0;
    m_nSpellLevelAbsorptionPtr = 0;
    m_nSpellImmunityPtr = 0;
    m_nDamageShieldPtr = 0;
    m_nSkillBonusPtr = 0;
    m_nSavingThrowBonusPtr = 0;
    m_nHastePtr = 0;
    m_nEffectImmunityPtr = 0;
    m_nBaseAttackBonus = 0;
    m_pCombatInformation = new CCombatInformation;
    m_nAIState = 0;
    m_nMovementRate = 0;
    m_fWalkRate = 0.0f;
    m_fRunRate = 0.0f;
    m_pSkillRanks = new unsigned char[g_pRules->m_nNumSkills];
    memset(m_pSkillRanks, 0, g_pRules->m_nNumSkills);
    m_nArcaneSpellFailure = 0;
    m_nBaseShieldArcaneSpellFailure = 0;
    m_nBaseArmorArcaneSpellFailure = 0;
    m_nForceResistance = 0;
    m_nForceResistancePenalty = 0;
    m_nStrengthBase = 0;
    m_nStrengthModifier = 0;
    m_nDexterityBase = 0;
    m_nDexterityModifier = 0;
    m_nConstitutionBase = 0;
    m_nConstitutionModifier = 0;
    m_nIntelligenceBase = 0;
    m_nIntelligenceModifier = 0;
    m_nWisdomBase = 0;
    m_nWisdomModifier = 0;
    m_nCharismaBase = 0;
    m_nCharismaModifier = 0;
    m_nFortSaveBonus = 0;
    m_nWillSaveBonus = 0;
    m_nReflexSaveBonus = 0;
    m_cPortrait = "";
    m_nSkinColor = 0;
    m_nHairColor = 0;
    m_nTattoo1Color = 0;
    m_nTattoo2Color = 0;
    m_nAppearance = 0;
    m_nPhenotype = 0;
    m_nAppearanceHead = 0;
    m_bUseBackupHead = FALSE;
    m_nDuplicatingHead = NO_DUPLICATING_HEAD;
    m_nTail = 0;
    m_nWings = 0;
    m_nFactionId = INVALID_FACTION;
    m_fChallengeRating = 0.0f;
    CExoArrayList<CSWSStats_SpellLikeAbility>* pAbilities =
        new CExoArrayList<CSWSStats_SpellLikeAbility>(0);
    m_pSpellLikeAbilityList = pAbilities;
    m_nForcePoints = 0;
    m_nCurrentForcePoints = 0;
    m_nTemporaryForcePoints = 0;
    m_fHPAccumulator = 0.0f;
    m_fFPAccumulator = 0.0f;
}
// PC 0x005ACF40  Xbox 0x001A58E0
CSWSCreatureStats::~CSWSCreatureStats()
{
    if (m_pSkillRanks != NULL)
    {
        delete[] m_pSkillRanks;
        m_pSkillRanks = NULL;
    }

    ClearFeats();

    int nLevels = m_lstLevelStats.num;
    for (int i = nLevels - 1; i >= 0; --i)
    {
        CSWLevelStats* pLevelStats = m_lstLevelStats[i];
        m_lstLevelStats.DelIndex(i);
        if (pLevelStats != NULL)
        {
            delete pLevelStats;
        }
    }

    if (m_pSpellLikeAbilityList != NULL)
    {
        delete m_pSpellLikeAbilityList;
        m_pSpellLikeAbilityList = NULL;
    }

    if (m_pCombatInformation != NULL)
    {
        delete m_pCombatInformation;
        m_pCombatInformation = NULL;
    }
}
// PC 0x005AD0E0  Xbox 0x001A5A80
short CSWSCreatureStats::GetArmorClassVersus(CSWSCreature* pTarget,
                                           BOOL bTouchAttack)
{
    int nAttack = pTarget->GetCombatRound()->m_nCurrentAttack;
    CSWSCombatAttackData* pAttack = pTarget->GetCombatRound()->GetAttack(nAttack);
    int nClassBonus = 0;
    for (int nClass = 0; nClass < GetNumClasses(); nClass++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(nClass)];
        nClassBonus += pClass->GetArmorBonus(GetClassLevel(nClass, FALSE));
    }
    pAttack->m_Flags.m_nClassArmorModifier = nClassBonus;
    int nAC = SW_BASE_ARMOR_CLASS + nClassBonus;
    int nArmorAC;
    int nNaturalAC;
    int nShieldAC;
    nNaturalAC = nArmorAC = nShieldAC = 0;
    if (!bTouchAttack)
    {
        GetACNaturalBase();
        char nNaturalPenalty = m_nACNaturalNeg;
        unsigned char nNaturalBase = m_nACNaturalBase;
        char nNaturalBonus = m_nACNaturalMod;
        char nArmorPenalty = m_nACArmorNeg;
        nNaturalAC = (char)(nNaturalBase +
                           (nNaturalBonus - nNaturalPenalty));
        unsigned char nArmorBase = m_nACArmorBase;
        nArmorAC = (char)(nArmorBase + (m_nACArmorMod - nArmorPenalty));
        nShieldAC = (char)(m_nACShieldBase +
                          (m_nACShieldMod - m_nACShieldNeg));
    }
    nAC += nNaturalAC + nArmorAC + nShieldAC;
    pAttack->m_Flags.m_nArmorModifier = nArmorAC;
    pAttack->m_Flags.m_nNaturalArmorModifier = nNaturalAC;
    if (g_bEnableCombatDebugging)
    {
        CExoString sDebug(pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText);
        CExoString sBonus;
        if (nNaturalAC)
        {
            sBonus.Format(" + %d (Natural AC)", nNaturalAC);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
        if (nArmorAC)
        {
            sBonus.Format(" + %d (Armor AC)", nArmorAC);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
        if (nShieldAC)
        {
            sBonus.Format(" + %d (Shield AC)", nShieldAC);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
    }
    int nDexMod = 0;
    int nDodgeMod = 0;
    if (!pTarget->GetInvisible(m_pCreature->AsSWSObject()))
    {
        CSWVisibilityNode* pVisibility = m_pCreature->GetVisibleListElement(pTarget->GetId());
        if (pVisibility != NULL &&
            pVisibility->m_bSeen)
        {
            nDodgeMod = (char)min(SW_MAX_AC_DODGE_BONUS, m_nACDodgeMod - m_nACDodgeNeg);
            nDexMod = GetDEXMod(TRUE);
            if (g_bEnableCombatDebugging)
            {
                CExoString sDebug(pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText);
                CExoString sBonus;
                if (FALSE)
                {
                    pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
                }
            }
        }
    }
    else if (nDexMod == 0 && GetDEXMod(TRUE) < 0)
    {
        nDexMod = GetDEXMod(TRUE);
    }
    int nBaseDexMod = GetDEXMod(FALSE);
    nAC += nDexMod + nDodgeMod;
    pAttack->m_Flags.m_nDodgeDeflectionModifier = nDodgeMod;
    pAttack->m_Flags.m_nDexterityModifier = nDexMod;
    pAttack->m_Flags.m_nBaseDexterityModifier = nBaseDexMod;
    if (g_bEnableCombatDebugging)
    {
        CExoString sDebug(pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText);
        CExoString sBonus;
        if (nDexMod)
        {
            sBonus.Format(" + %d (Dex Mod)", nDexMod);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
        if (nDodgeMod)
        {
            sBonus.Format(" + %d (Dodge Mod)", nDodgeMod);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
    }
    int nDodgeBonus = 0;
    int nArmorBonus = m_nACArmorMod;
    int nShieldBonus = m_nACShieldMod;
    int nDeflectionBonus = m_nACDeflectionMod;
    int nNaturalBonus = 0;
    int nDeflectionPenalty = 0;
    int nArmorPenalty;
    int nShieldPenalty;
    nArmorPenalty = nShieldPenalty = 0;
    int nAlignment = pTarget->m_pStats->GetSimpleAlignmentGoodEvil();
    int nRace = pTarget->m_pStats->m_nRace;
    unsigned long nDamageFlags = pTarget->GetDamageFlags();
    CSWSCreature* pCreature = m_pCreature;
    if (pCreature->m_appliedEffects.num > 0)
    {
        for (int nEffect = m_nACVersusPtr; nEffect < pCreature->m_appliedEffects.num; nEffect++)
        {
            CGameEffect* pEffect = pCreature->m_appliedEffects[nEffect];
            if (pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_AC_INCREASE &&
                pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_AC_DECREASE)
                break;
            int nType = pEffect->GetInteger(CSWSEffectListHandler::AC_INTEGER_TYPE);
            int nBonus = pEffect->GetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS);
            int nEffectRace = pEffect->GetInteger(CSWSEffectListHandler::AC_INTEGER_RACIAL_GROUP);
            int nEffectAlignment = pEffect->GetInteger(CSWSEffectListHandler::AC_INTEGER_ALIGNMENT_GROUP2);
            int nEffectDamage = pEffect->GetInteger(CSWSEffectListHandler::AC_INTEGER_DAMAGE_FLAGS);
            pEffect->GetInteger(AC_EFFECT_OPTION_INDEX);
            if (nEffectRace == g_pRules->GetNumRaces() && nEffectAlignment == 0 &&
                nEffectDamage == CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL)
                continue;
            BOOL bRace = nEffectRace == g_pRules->GetNumRaces() || nEffectRace == nRace;
            BOOL bAlignment = nEffectAlignment == 0 || nEffectAlignment == nAlignment;
            BOOL bDamage = nEffectDamage == CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL ||
                (nEffectDamage == CSWSEffectListHandler::DAMAGE_FLAG_BLUDGEONING &&
                 nDamageFlags == CSWSCombatAttackData::DAMAGE_INDEX_BLUDGEONING) ||
                (nEffectDamage == CSWSEffectListHandler::DAMAGE_FLAG_PIERCING &&
                 nDamageFlags == CSWSCombatAttackData::DAMAGE_INDEX_PIERCING) ||
                (nEffectDamage == CSWSEffectListHandler::DAMAGE_FLAG_SLASHING &&
                 nDamageFlags == CSWSCombatAttackData::DAMAGE_INDEX_SLASHING);
            if (bRace && bAlignment && bDamage)
            {
                if (nType == CSWSEffectListHandler::AC_DODGE)
                {
                    if (pCreature->m_appliedEffects[nEffect]->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_INCREASE)
                        nDodgeBonus += nBonus;
                    else
                        nDodgeBonus -= nBonus;
                }
                if (nType == CSWSEffectListHandler::AC_NATURAL)
                {
                    if (pCreature->m_appliedEffects[nEffect]->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_INCREASE)
                        nNaturalBonus += nBonus;
                    else
                        nNaturalBonus -= nBonus;
                }
                if (pCreature->m_appliedEffects[nEffect]->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_INCREASE)
                {
                    if (!bTouchAttack && nType == CSWSEffectListHandler::AC_ARMOUR_BONUS && nBonus > nArmorBonus)
                        nArmorBonus = nBonus;
                }
                else if (!bTouchAttack && nType == CSWSEffectListHandler::AC_ARMOUR_BONUS && nBonus > nArmorPenalty)
                    nArmorPenalty = nBonus;
                if (pCreature->m_appliedEffects[nEffect]->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_INCREASE)
                {
                    if (!bTouchAttack && nType == CSWSEffectListHandler::AC_SHIELD_BONUS && nBonus > nShieldBonus)
                        nShieldBonus = nBonus;
                }
                else if (!bTouchAttack && nType == CSWSEffectListHandler::AC_SHIELD_BONUS && nBonus > nShieldPenalty)
                    nShieldPenalty = nBonus;
                if (pCreature->m_appliedEffects[nEffect]->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_INCREASE)
                {
                    if (nType == CSWSEffectListHandler::AC_DEFLECTION && nBonus > nDeflectionBonus)
                        nDeflectionBonus = nBonus;
                }
                else if (!bTouchAttack && nType == CSWSEffectListHandler::AC_SHIELD_BONUS && nBonus > nDeflectionPenalty)
                    nDeflectionPenalty = nBonus;
            }
        }
    }
    if (g_bEnableCombatDebugging)
    {
        CExoString sDebug(pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText);
        CExoString sBonus;
        if (nDodgeBonus)
        {
            sBonus.Format(" + %d (Effect AC Dodge Bonus)", nDodgeBonus);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
        if (nNaturalBonus)
        {
            sBonus.Format(" + %d (Effect AC Natural Bonus)", nNaturalBonus);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
        if (nArmorBonus)
        {
            sBonus.Format(" + %d (Effect AC Armor Bonus)", nArmorBonus + nArmorPenalty);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
        if (nShieldBonus)
        {
            sBonus.Format(" + %d (Effect AC Shield Bonus)", nShieldBonus + nShieldPenalty);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
        if (nDeflectionBonus)
        {
            sBonus.Format(" + %d (Effect AC Deflection Bonus)", nDeflectionBonus + nDeflectionPenalty);
            pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = pTarget->GetCombatRound()->GetAttack(nAttack)->m_sAttackDebugText;
        }
    }
    nAC += nDodgeBonus + nDeflectionBonus + nDeflectionPenalty;
    pAttack->m_Flags.m_nDodgeDeflectionModifier += nDodgeBonus + nDeflectionBonus + nDeflectionPenalty;
    if (bTouchAttack)
        nAC += nArmorBonus + nShieldBonus + nArmorPenalty + nShieldPenalty;
    int nFeatBonus = GetTotalACFeatMod();
    pAttack->m_Flags.m_nFeatArmorModifier = nFeatBonus;
    nAC += nFeatBonus;
    if (m_pCreature->IsDebilitated())
    {
        nAC -= SW_DEBILITATED_AC_PENALTY;
        pAttack->m_Flags.m_nDebilitatedModifier = -SW_DEBILITATED_AC_PENALTY;
    }
    EXOLOG("CSWSCreatureStats::GetArmorClassVersus() natural bonus %p\n", &nNaturalBonus);
    return nAC;
}
// PC 0x005ADDC0  Xbox 0x001A6760
void CSWSCreatureStats::UpdateCombatInformation()
{
    CExoArrayList<CGameEffect*> lstEffects;

    if (m_pCombatInformation != NULL)
    {
        delete m_pCombatInformation;
        m_pCombatInformation = new CCombatInformation;
    }

    lstEffects = GetCreature()->GetFilteredEffectList(CSWSCreature::FILTERED_EFFECT_ATTACK);
    if (lstEffects.num > 0)
    {
        for (int nEffect = 0; nEffect < lstEffects.num; nEffect++)
        {
            CGameEffect* pEffect = lstEffects[nEffect];
            if (pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_ONHAND ||
                pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_OFFHAND ||
                pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_UNARMED ||
                pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_MISC)
            {
                CCombatInformationNode* pNode = new CCombatInformationNode;
                if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ATTACK_INCREASE)
                    pNode->m_nModifier = pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_BONUS);
                else
                    pNode->m_nModifier = -pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_BONUS);

                if (pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_ONHAND)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_ONHAND;
                else if (pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_OFFHAND)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_OFFHAND;
                else if (pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_MISC)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_MISC;
                else if (pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON) == CSWSEffectListHandler::ATTACK_BONUS_UNARMED)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_UNARMED;

                if (pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_RACIAL_GROUP) != g_pRules->GetNumRaces())
                    pNode->m_nVersusRace = pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_RACIAL_GROUP);
                if (pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_ALIGNMENT_GROUP2) != 0)
                    pNode->m_nVersusGoodEvil = pEffect->GetInteger(CSWSEffectListHandler::ATTACK_INTEGER_ALIGNMENT_GROUP2);
                m_pCombatInformation->m_pAttackList.Add(pNode);
            }
        }
    }

    lstEffects = GetCreature()->GetFilteredEffectList(CSWSCreature::FILTERED_EFFECT_DAMAGE);
    if (lstEffects.num > 0)
    {
        for (int nEffect = 0; nEffect < lstEffects.num; nEffect++)
        {
            CGameEffect* pEffect = lstEffects[nEffect];
            if (pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_ONHAND ||
                pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_OFFHAND ||
                pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_MISC ||
                pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_UNARMED)
            {
                CCombatInformationNode* pNode = new CCombatInformationNode;
                if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE)
                    pNode->m_nModifier = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);
                else
                    pNode->m_nModifier = -pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);

                unsigned short nDamageType = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_TYPE);
                if (nDamageType <= (CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL & ~CSWSEffectListHandler::DAMAGE_FLAG_BASE_DAMAGE))
                {
                    if (nDamageType == CSWSEffectListHandler::DAMAGE_FLAG_PIERCING)
                        pNode->m_nModifierType = CCombatInformationNode::DAMAGE_PIERCING;
                    else if (nDamageType == CSWSEffectListHandler::DAMAGE_FLAG_SLASHING)
                        pNode->m_nModifierType = CCombatInformationNode::DAMAGE_SLASHING;
                    else if (nDamageType == CSWSEffectListHandler::DAMAGE_FLAG_BLUDGEONING)
                        pNode->m_nModifierType = CCombatInformationNode::DAMAGE_BLUDGEONING;
                    else
                        pNode->m_nModifierType = CCombatInformationNode::DAMAGE_UNKNOWN;
                }
                else
                    pNode->m_nModifierType = Log_Base2(nDamageType);

                if (pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_ONHAND)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_ONHAND;
                else if (pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_OFFHAND)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_OFFHAND;
                else if (pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_MISC)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_MISC;
                else if (pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON) == CSWSEffectListHandler::DAMAGE_BONUS_UNARMED)
                    pNode->m_nWeaponWield = CCombatInformationNode::WEAPON_UNARMED;

                if (pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_RACIAL_GROUP) != g_pRules->GetNumRaces())
                    pNode->m_nVersusRace = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_RACIAL_GROUP);
                if (pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_ALIGNMENT_GROUP2) != 0)
                    pNode->m_nVersusGoodEvil = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_ALIGNMENT_GROUP2);
                CCombatInformation& cInfo = *m_pCombatInformation;
                cInfo.m_pDamageList.Add(pNode);
            }
        }
    }

    m_pCombatInformation->SetNumAttacks(1);
    CSWSItem* pOnHand = GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    CSWSItem* pOffHand = GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    if (pOffHand != NULL && g_pRules->m_pBaseItemArray->GetBaseItem(pOffHand->GetBaseItemType())->m_nWeaponType != 0)
        m_pCombatInformation->SetOffHandWeaponEquipped(1);
    else if (pOnHand != NULL && g_pRules->m_pBaseItemArray->GetBaseItem(pOnHand->GetBaseItemType())->m_nWeaponWield != CSWBaseItem::WIELD_DOUBLE_WEAPON)
        m_pCombatInformation->SetOffHandWeaponEquipped(0);

    if (pOffHand != NULL)
        m_pCombatInformation->SetLeftEquipped(pOffHand->GetId());
    else
        m_pCombatInformation->SetLeftEquipped(OBJECT_INVALID);

    if (pOnHand != NULL && g_pRules->m_pBaseItemArray->GetBaseItem(pOnHand->GetBaseItemType())->m_nRangedWeapon > 0)
    {
        m_pCombatInformation->SetOnHandAttackMod(GetRangedAttackBonus(FALSE, FALSE, FALSE));
        m_pCombatInformation->SetOnHandDamageMod(GetRangedDamageBonus());
    }
    else
    {
        m_pCombatInformation->SetOnHandAttackMod(GetMeleeAttackBonus(FALSE, FALSE, FALSE, FALSE));
        m_pCombatInformation->SetOnHandDamageMod(GetMeleeDamageBonus(FALSE));
    }
    if (pOnHand != NULL)
        m_pCombatInformation->SetRightEquipped(pOnHand->GetId());
    else
        m_pCombatInformation->SetRightEquipped(OBJECT_INVALID);

    if (m_pCombatInformation->m_nOffHandWeaponEquipped == 1)
    {
        m_pCombatInformation->SetOffHandAttackMod(GetMeleeAttackBonus(TRUE, FALSE, FALSE, FALSE));
        m_pCombatInformation->SetOffHandDamageMod(GetMeleeDamageBonus(TRUE));
    }
    m_pCombatInformation->SetForceResistance(GetForceResistance());
    m_pCombatInformation->SetArmorCheckPenalty(-(m_nArmorCheckPenalty + m_nShieldCheckPenalty));
    m_pCombatInformation->SetUnarmedDamageDice(GetUnarmedDamageDice());
    m_pCombatInformation->SetUnarmedDamageDie(GetUnarmedDamageDie());
    m_pCombatInformation->SetOnHandCriticalMultiplier(GetCriticalHitMultiplier(FALSE));
    m_pCombatInformation->SetOnHandCriticalRange(21 - GetCriticalHitRoll(FALSE));
    m_pCombatInformation->SetOffHandCriticalMultiplier(GetCriticalHitMultiplier(TRUE));
    m_pCombatInformation->SetOffHandCriticalRange(21 - GetCriticalHitRoll(TRUE));
}
// PC 0x005A7DB0  Xbox 0x001A0940
int CSWSCreatureStats::GetRangedDamageBonus()
{
    int nDamageBonus = 0;
    CSWSItem* pItem = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_RIGHTHAND);

    if (pItem != NULL)
    {
        if (g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nRangedWeapon <= 0)
        {
            return 0;
        }

        int nStrengthBonus = 0;
        if (g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_THROWN)
        {
            nStrengthBonus = m_nStrengthModifier;
        }
        else
        {
            if (m_nStrengthModifier < 0)
            {
                nStrengthBonus = m_nStrengthModifier;
            }
            CSWItemProperty* pProperty;
            if (pItem->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_MIGHTY, 0))
            {
                nStrengthBonus = (unsigned short)min(m_nStrengthModifier, pProperty->m_nCostValue);
            }
        }

        nDamageBonus = nStrengthBonus;
    }

    int nSpecializationBonus = 0;
    if (GetWeaponSpecialization(pItem))
    {
        nSpecializationBonus = 2;
    }
    return nDamageBonus + nSpecializationBonus;
}
// PC 0x005A7EA0  Xbox 0x001A0A20
int CSWSCreatureStats::GetAttackModifierVersus(CSWSCreature* pTarget)
{
    int nCurrentAttack = GetCreature()->GetCombatRound()->m_nCurrentAttack;
    CSWSCombatRound* pCombatRound = GetCreature()->GetCombatRound();
    CSWSCombatAttackData* pAttack = pCombatRound->GetAttack(nCurrentAttack);
    BOOL bRangedAttack = pAttack->m_bRangedAttack;
    int nWeaponAttackType = pAttack->m_nWeaponAttackType;
    int nBaseAttackBonus = 0;
    pCombatRound = GetCreature()->GetCombatRound();
    CSWSItem* pWeapon = pCombatRound->GetCurrentAttackWeapon(nWeaponAttackType);
    if (pWeapon != NULL)
    {
        CSWBaseItem* pBaseItem =
            g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType());
    }

    if (nWeaponAttackType != CSWSCombatRound::WEAPON_ATTACK_LEFTHAND &&
        nWeaponAttackType != CSWSCombatRound::WEAPON_ATTACK_EXTRA_RIGHTHAND &&
        nWeaponAttackType != CSWSCombatRound::WEAPON_ATTACK_EXTRA_UNARMED)
    {
        nBaseAttackBonus = GetBaseAttackBonus();
    }
    else if (nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_LEFTHAND)
    {
        nBaseAttackBonus = GetBaseAttackBonus();
        GetCreature()->GetCombatRound()->m_nOffHandTaken =
            GetCreature()->GetCombatRound()->GetOffHandTaken() + 1;
    }
    else if (nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_RIGHTHAND ||
             nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_UNARMED)
    {
        nBaseAttackBonus = GetBaseAttackBonus();
    }
    pAttack->m_AttackBreakdown.m_nBaseAttackBonus = nBaseAttackBonus;
    if (g_bEnableCombatDebugging)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Base Attack Bonus)", nBaseAttackBonus);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }

    int nTwoWeaponPenalty = 0;
    int nWeaponSizeBonus = 0;
    int nBaseTwoWeaponPenalty = 0;
    int nTwoWeaponFeatBonus = 0;
    int nTwoWeaponFeat = 0;
    CSWSItem* pOffHand =
        GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    if (pOffHand == NULL)
    {
        pOffHand = GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        if (pOffHand != NULL)
        {
            CSWBaseItem* pBaseItem =
                g_pRules->m_pBaseItemArray->GetBaseItem(pOffHand->GetBaseItemType());
            if (pBaseItem != NULL && pBaseItem->m_nWeaponWield != CSWBaseItem::WIELD_DOUBLE_WEAPON)
            {
                pOffHand = NULL;
            }
        }
    }
    if (nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_RIGHTHAND)
    {
        pAttack->m_AttackBreakdown.m_nOffHand = 0;
        if (pOffHand != NULL &&
            g_pRules->m_pBaseItemArray->GetBaseItem(pOffHand->GetBaseItemType())->m_nWeaponType != 0)
        {
            nBaseTwoWeaponPenalty = -6;
            nTwoWeaponPenalty = -6;
            if (GetCreature()->GetRelativeWeaponSize(pOffHand) == -1 ||
                g_pRules->m_pBaseItemArray->GetBaseItem(pOffHand->GetBaseItemType())->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
            {
                nWeaponSizeBonus = 2;
                nTwoWeaponPenalty = -4;
            }
            if (HasFeat(CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponFeatBonus = 4;
                nTwoWeaponFeat = CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING;
            }
            else if (HasFeat(CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponFeatBonus = 2;
                nTwoWeaponFeat = CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING;
            }
            nTwoWeaponPenalty += nTwoWeaponFeatBonus;
        }
    }
    else if (nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_LEFTHAND)
    {
        pAttack->m_AttackBreakdown.m_nOffHand = 1;
        if (pOffHand != NULL)
        {
            nBaseTwoWeaponPenalty = -10;
            if (HasFeat(CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponFeatBonus = 8;
                nTwoWeaponFeat = CSWFeat::FEAT_ADVANCED_DOUBLE_WEAPON_FIGHTING;
            }
            else if (HasFeat(CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING))
            {
                nTwoWeaponFeatBonus = 6;
                nTwoWeaponFeat = CSWFeat::FEAT_DOUBLE_WEAPON_FIGHTING;
            }
            else if (HasFeat(CSWFeat::FEAT_AMBIDEXTERITY))
            {
                nTwoWeaponFeatBonus = 4;
                nTwoWeaponFeat = CSWFeat::FEAT_AMBIDEXTERITY;
            }
            nTwoWeaponPenalty = -10 + nTwoWeaponFeatBonus;
        }
    }
    int nAttackBonus = nBaseAttackBonus + nTwoWeaponPenalty;
    pAttack->m_AttackBreakdown.m_nTwoWeaponPenalty = nBaseTwoWeaponPenalty;
    pAttack->m_AttackBreakdown.m_nWeaponSizeBonus = nWeaponSizeBonus;
    pAttack->m_AttackBreakdown.m_nTwoWeaponFeatBonus = nTwoWeaponFeatBonus;
    pAttack->m_AttackBreakdown.m_nTwoWeaponFeat = nTwoWeaponFeat;
    if (g_bEnableCombatDebugging && nTwoWeaponPenalty != 0)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Offhand Attack Penalty)", nTwoWeaponPenalty);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }

    int nSpecialAttackBonus = ResolveSpecialAttackAttackBonus(pTarget);
    nAttackBonus += nSpecialAttackBonus;
    pAttack->m_AttackBreakdown.m_nSpecialAttackBonus = nSpecialAttackBonus;
    if (g_bEnableCombatDebugging && nSpecialAttackBonus != 0)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Special Attack To Hit Modifier)", nSpecialAttackBonus);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }

    int nDuelingBonus = 0;
    int nDuelingFeat = 0;
    CSWSItem* pRightHand = GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    CSWSItem* pLeftHand = GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    if (pRightHand != NULL && pLeftHand == NULL)
    {
        CSWBaseItem* pBaseItem = pRightHand->GetBaseItem();
        if (pBaseItem != NULL &&
            (pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 ||
             pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
        {
            if (HasFeat(CSWFeat::FEAT_MASTER_DUELING))
            {
                nDuelingBonus = 3;
                nDuelingFeat = CSWFeat::FEAT_MASTER_DUELING;
            }
            else if (HasFeat(CSWFeat::FEAT_IMPROVED_DUELING))
            {
                nDuelingBonus = 2;
                nDuelingFeat = CSWFeat::FEAT_IMPROVED_DUELING;
            }
            else if (HasFeat(CSWFeat::FEAT_DUELING))
            {
                nDuelingBonus = 1;
                nDuelingFeat = CSWFeat::FEAT_DUELING;
            }
        }
    }
    pAttack->m_AttackBreakdown.m_nDuelingBonus = nDuelingBonus;
    pAttack->m_AttackBreakdown.m_nDuelingFeat = nDuelingFeat;
    nAttackBonus += nDuelingBonus;
    if (g_bEnableCombatDebugging && nSpecialAttackBonus != 0)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Dueling To Hit Modifier)", nDuelingBonus);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }

    int nGoodAimBonus = 0;
    if (bRangedAttack && pTarget != NULL)
    {
        Vector vDelta = GetCreature()->m_vPosition - pTarget->m_vPosition;
        float fDistanceSquared = vDelta * vDelta;
        if (fDistanceSquared <= (float)GOOD_AIM_RANGE_SQUARED)
        {
            nGoodAimBonus = GOOD_AIM_ATTACK_BONUS;
        }
    }
    pAttack->m_AttackBreakdown.m_nGoodAimBonus = nGoodAimBonus;
    nAttackBonus += nGoodAimBonus;
    if (g_bEnableCombatDebugging && nGoodAimBonus != 0)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Good Aim)", nGoodAimBonus);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }

    int nOffensiveTrainingBonus = 0;
    if (!bRangedAttack && pTarget != NULL)
    {
        CSWSItem* pTargetWeapon = pTarget->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        if (pTargetWeapon != NULL && pTargetWeapon->GetBaseItem()->m_nRangedWeapon > 0)
        {
            nOffensiveTrainingBonus = MELEE_VERSUS_RANGED_ATTACK_BONUS;
        }
    }
    pAttack->m_AttackBreakdown.m_nOffensiveTrainingBonus = nOffensiveTrainingBonus;
    nAttackBonus += nOffensiveTrainingBonus;
    if (g_bEnableCombatDebugging && nOffensiveTrainingBonus != 0)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Offensive Training Bonus (vs Race))", nOffensiveTrainingBonus);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }

    int nDexterityBonus = 0;
    int nStrengthBonus = 0;
    if (bRangedAttack)
    {
        nDexterityBonus = GetDEXMod(FALSE);
    }
    else if (GetWeaponFinesse(pWeapon) == TRUE)
    {
        nDexterityBonus = GetDEXMod(FALSE);
    }
    else
    {
        nStrengthBonus = GetSTRMod();
    }
    CSWSCreature* pCreature = GetCreature();
    int nAbilityBonus = nDexterityBonus + nStrengthBonus;
    nAttackBonus += nAbilityBonus;
    pCombatRound = pCreature->GetCombatRound();
    pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack)->m_AttackBreakdown.m_nStrengthModifier = nStrengthBonus;
    pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack)->m_AttackBreakdown.m_nDexterityModifier = nDexterityBonus;
    if (g_bEnableCombatDebugging)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        if (nDexterityBonus != 0)
        {
            sBonus.Format(" + %d (Dex Modifier)", nDexterityBonus);
            GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText;
        }
        if (nStrengthBonus != 0)
        {
            sBonus.Format(" + %d (Str Modifier)", nStrengthBonus);
            GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
            sDebug = GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText;
        }
    }

    int nWeaponFocusBonus = GetWeaponFocus(pWeapon);
    pAttack->m_AttackBreakdown.m_nWeaponFocusBonus = nWeaponFocusBonus;
    nAttackBonus += nWeaponFocusBonus;
    if (g_bEnableCombatDebugging && nWeaponFocusBonus != 0)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Weapon Focus Bonus)", nWeaponFocusBonus);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }

    int nCapped = 0;
    int nEffectAttackBonus;
    if (pTarget != NULL)
    {
        nEffectAttackBonus = GetCreature()->GetTotalEffectBonus(
            CSWSCreature::EFFECT_BONUS_ATTACK, pTarget->AsSWSObject(), nCapped, FALSE, FALSE, 0, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE);
    }
    else
    {
        nEffectAttackBonus = GetCreature()->GetTotalEffectBonus(
            CSWSCreature::EFFECT_BONUS_ATTACK, NULL, nCapped, FALSE, FALSE, 0, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE);
    }
    nAttackBonus += nEffectAttackBonus;
    pAttack->m_AttackBreakdown.m_nEffectAttackBonus = nEffectAttackBonus;
    if (g_bEnableCombatDebugging && nEffectAttackBonus != 0)
    {
        CExoString sDebug(GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText);
        CExoString sBonus;
        sBonus.Format(" + %d (Effect Attack Bonus)", nEffectAttackBonus);
        GetCreature()->GetCombatRound()->GetAttack(nCurrentAttack)->m_sAttackDebugText = sDebug + sBonus;
    }
    return nAttackBonus;
}
// PC 0x005A8BE0  Xbox 0x001A1740
char CSWSCreatureStats::GetDamageBonus(CSWSCreature* pTarget, BOOL bOffHand, BOOL bRecordDamage)
{
    int nAttack = GetCreature()->GetCombatRound()->m_nCurrentAttack;
    CSWSCombatAttackData* pAttack = GetCreature()->GetCombatRound()->GetAttack(nAttack);
    BOOL bRanged = pAttack->m_bRangedAttack;
    BOOL bCritical = pAttack->m_nAttackResult == CSWSCombatAttackData::ATTACK_RESULT_CRITICAL_HIT;
    int nWeaponAttackType = pAttack->m_nWeaponAttackType;
    CSWSItem* pWeapon = GetCreature()->GetCombatRound()->GetCurrentAttackWeapon(nWeaponAttackType);
    CSWSItem* pMainHand = GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    BOOL bTwoHanded = FALSE;
    if (pMainHand != NULL)
    {
        CSWBaseItem* pBaseItem =
            g_pRules->m_pBaseItemArray->GetBaseItem(pMainHand->GetBaseItemType());
        if (pBaseItem->m_nWeaponSize - m_pCreature->m_nCreatureSize == 1 &&
            pBaseItem->m_nWeaponWield != CSWBaseItem::WIELD_DOUBLE_WEAPON)
            bTwoHanded = TRUE;
    }
    int nBonus = 0;
    int nStrength = 0;
    if (!bRanged)
        nStrength = GetSTRMod();
    pAttack->m_DamageBreakdown.m_nStrengthDamage = nStrength;

    if (bOffHand)
    {
        if (g_bEnableCombatDebugging && nBonus)
        {
            CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
            CExoString sBonus;
            if (bCritical)
                sBonus.Format(" + %d (Offhand Strength Bonus) (Critical x%d)",
                    nBonus * GetCriticalHitMultiplier(bOffHand), GetCriticalHitMultiplier(bOffHand));
            else
                sBonus.Format(" + %d (Offhand Strength Bonus)", nBonus);
            GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sBonus;
        }
    }
    else if (bTwoHanded)
    {
        if (g_bEnableCombatDebugging && nBonus)
        {
            CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
            CExoString sBonus;
            if (bCritical)
                sBonus.Format(" + %d (Two Handed Strength Bonus) (Critical x%d)",
                    nBonus * GetCriticalHitMultiplier(bOffHand), GetCriticalHitMultiplier(bOffHand));
            else
                sBonus.Format(" + %d (Two Handed Strength Bonus)", nBonus);
            GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sBonus;
        }
    }
    else
    {
        if (g_bEnableCombatDebugging && nBonus)
        {
            CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
            CExoString sBonus;
            if (bCritical)
                sBonus.Format(" + %d (Strength Bonus) (Critical x%d)",
                    nBonus * GetCriticalHitMultiplier(bOffHand), GetCriticalHitMultiplier(bOffHand));
            else
                sBonus.Format(" + %d (Strength Bonus)", nBonus);
            GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sBonus;
        }
    }
    if (pTarget != NULL)
    {

        for (int i = 0; i < GetNumClasses(); i++)
        {
        }
    }
    int nPowerBonus = 0;
    if (GetCreature()->m_nCombatMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK)
        nPowerBonus = 5;
    unsigned char nCombatMode = GetCreature()->m_nCombatMode;
    if (nCombatMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK)
        nPowerBonus = 10;
    if (g_bEnableCombatDebugging && nPowerBonus)
    {
        CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
        CExoString sBonus;
        if (bCritical)
            sBonus.Format(" + %d (Power/Improved Power Attack Damage Bonus) (Critical x%d)",
                nPowerBonus * GetCriticalHitMultiplier(bOffHand), GetCriticalHitMultiplier(bOffHand));
        else
            sBonus.Format(" + %d (Power/Improved Power Attack Damage Bonus)", nPowerBonus);
        GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sBonus;
    }
    int nSpecialization = 0;
    if (GetWeaponSpecialization(pWeapon))
        nSpecialization = WEAPON_SPECIALIZATION_DAMAGE_BONUS;
    pAttack->m_DamageBreakdown.m_nWeaponSpecializationDamage = nSpecialization;
    if (g_bEnableCombatDebugging && nSpecialization)
    {
        CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
        CExoString sBonus;
        if (bCritical)
            sBonus.Format(" + %d (Weapon Specialization Bonus) (Critical x%d)",
                nSpecialization * GetCriticalHitMultiplier(bOffHand), GetCriticalHitMultiplier(bOffHand));
        else
            sBonus.Format(" + %d (Weapon Specialization Bonus)", nSpecialization);
        GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sBonus;
    }
    int nSpecialBonus = ResolveSpecialAttackDamageBonus(pTarget);
    nBonus = nSpecialBonus + nPowerBonus;
    if (g_bEnableCombatDebugging && nSpecialBonus)
    {
        CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
        CExoString sBonus;
        if (bCritical)
            sBonus.Format(" + %d (Special Attack Damage Bonus) (Critical x%d)",
                nSpecialBonus * GetCriticalHitMultiplier(bOffHand), GetCriticalHitMultiplier(bOffHand));
        else
            sBonus.Format(" + %d (Special Attack Damage Bonus)", nSpecialBonus);
        GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sBonus;
    }
    return nBonus;
}
// PC 0x005A9050  Xbox 0x001A1BB0
int CSWSCreatureStats::GetDamageRoll(CSWSObject* pTarget, BOOL bOffHand,
    BOOL bCritical, BOOL bSneakAttack, BOOL bMaxDamage, BOOL bRecordDamage)
{
    int nNumDice, nDie;
    nNumDice = nDie = 0;
    int nAttack = GetCreature()->GetCombatRound()->GetCurrentAttack();
    short nDamage = 0;
    int nDifficulty = 100;
    CSWSCombatAttackData* pAttack = GetCreature()->GetCombatRound()->GetAttack(nAttack);
    CSWItemProperty* pProperty;
    CSWSItem* pWeapon = NULL;
    if (bOffHand)
    {
        pWeapon = GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        if (pWeapon == NULL)
            pWeapon = GetCreature()->GetCombatRound()->GetCurrentAttackWeapon(0);
    }
    else
        pWeapon = GetCreature()->GetCombatRound()->GetCurrentAttackWeapon(0);

    BOOL bPCToNPC = FALSE;
    BOOL bNPCToPC = FALSE;
    if (pTarget != NULL && pTarget->AsSWSCreature() != NULL)
    {
        if (GetIsPC() == TRUE && pTarget->AsSWSCreature()->GetIsPC() == 0)
        {
            bPCToNPC = TRUE;
            nDifficulty = g_pAppManager->GetServerExoApp()->GetDifficultyOption(CSWRules::DIFFICULTY_PC_DAMAGE);
        }
        else if (!GetIsPC() && pTarget->AsSWSCreature()->GetIsPC() == 1)
        {
            bNPCToPC = TRUE;
            nDifficulty = g_pAppManager->GetServerExoApp()->GetDifficultyOption(CSWRules::DIFFICULTY_NPC_DAMAGE);
        }
    }

    if (pWeapon != NULL && pWeapon->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_UNARMED_DAMAGE_19 && pWeapon->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20)
    {
        if (!bMaxDamage)
        {
            if (GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_CREATURE1 || GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_CREATURE2 || GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_CREATURE3)
            {
                if (pWeapon->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_MONSTER_DAMAGE, 0))
                {
                    CSWItemProperty* pProperty;
                    pWeapon->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_MONSTER_DAMAGE, 0);
                    if (pProperty != NULL && pProperty->m_nCostValue != 0)
                    {
                        int nRow = pProperty->m_nCostValue;
#ifdef _XBOX
                        { CExoString sColumn("NumDice"); g_pRules->Get2DArrays()->GetIPRPMonsterDamage()->GetINTEntry(nRow, sColumn, &nNumDice); }
                        { CExoString sColumn("Die"); g_pRules->Get2DArrays()->GetIPRPMonsterDamage()->GetINTEntry(nRow, sColumn, &nDie); }
#else
                        { CExoString sColumn("NumDice");
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPMonsterDamage;
                            pTable->GetINTEntry(nRow, sColumn, &nNumDice);
                        }
                        { CExoString sColumn("Die");
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPMonsterDamage;
                            pTable->GetINTEntry(nRow, sColumn, &nDie);
                        }
#endif
                        short nMaximum = nNumDice * nDie;
                        if (bCritical)
                        {
                            for (int i = 0; i < GetCriticalHitMultiplier(bOffHand); i++)
                            {
                                short nRoll = g_pRules->RollDice(nNumDice, nDie);
                                nDamage += g_pRules->GetWeightedDamageAmount(nRoll, nMaximum, bPCToNPC, bNPCToPC, nDifficulty);
                            }
                        }
                        else
                        {
                            short nRoll = g_pRules->RollDice(nNumDice, nDie);
                            nDamage = g_pRules->GetWeightedDamageAmount(nRoll, nMaximum, bPCToNPC, bNPCToPC, nDifficulty);
                        }
                    }
                }
            }
            else
            {
                nNumDice = g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->GetNumDice();
                nDie = g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->GetDieToRoll();
                short nMaximum = nNumDice * nDie;
                if (bCritical)
                {
                    for (int i = 0; i < GetCriticalHitMultiplier(bOffHand); i++)
                    {
                        short nRoll = g_pRules->RollDice(nNumDice, nDie);
                        nDamage += g_pRules->GetWeightedDamageAmount(nRoll, nMaximum, bPCToNPC, bNPCToPC, nDifficulty);
                    }
                }
                else
                {
                    short nRoll = g_pRules->RollDice(nNumDice, nDie);
                    nDamage = g_pRules->GetWeightedDamageAmount(nRoll, nMaximum, bPCToNPC, bNPCToPC, nDifficulty);
                }
            }
        }
        else
        {
            if (GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_CREATURE1 ||
                GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_CREATURE2 ||
                GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_CREATURE3)
            {
                if (pWeapon->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_MONSTER_DAMAGE, 0))
                {
                    pWeapon->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_MONSTER_DAMAGE, 0);
                    if (pProperty != NULL && pProperty->m_nCostValue != 0)
                    {
                        int nRow = pProperty->m_nCostValue;
#ifdef _XBOX
                        { CExoString sColumn("NumDice"); g_pRules->Get2DArrays()->GetIPRPMonsterDamage()->GetINTEntry(nRow, sColumn, &nNumDice); }
                        { CExoString sColumn("Die"); g_pRules->Get2DArrays()->GetIPRPMonsterDamage()->GetINTEntry(nRow, sColumn, &nDie); }
#else
                        { CExoString sColumn("NumDice");
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPMonsterDamage;
                            pTable->GetINTEntry(nRow, sColumn, &nNumDice);
                        }
                        { CExoString sColumn("Die");
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPMonsterDamage;
                            pTable->GetINTEntry(nRow, sColumn, &nDie);
                        }
#endif
                    }
                }
            }
            else if (GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_UNARMED ||
                GetCreature()->m_pcCombatRound->GetWeaponAttackType() == CSWSCombatRound::WEAPON_ATTACK_EXTRA_UNARMED)
            {
                nNumDice = GetUnarmedDamageDice();
                nDie = GetUnarmedDamageDie();
            }
            else
            {
                nNumDice = g_pRules->GetBaseItemArray()->GetBaseItem(pWeapon->GetBaseItemType())->GetNumDice();
                nDie = g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->GetDieToRoll();
            }
            nDamage = nNumDice * nDie;
        }
        if (pWeapon->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_NO_DAMAGE, 0))
            nDamage = 0;
    }
    else
    {
        if (bCritical)
        {
            for (int i = 0; i < GetCriticalHitMultiplier(bOffHand); i++)
                nDamage += GetUnarmedDamageRoll(pTarget);
        }
        else
            nDamage = GetUnarmedDamageRoll(pTarget);
    }

    if (bRecordDamage && nDamage > 0)
    {
        pAttack->m_DamageBreakdown.m_nBaseDamage = nDamage;
        pAttack->AddDamage(GetCreature()->GetDamageFlags(), nDamage, FALSE);
    }
    if (g_bEnableCombatDebugging)
    {
        CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
        CExoString sDamage;
        if (bCritical)
            sDamage.Format("Damage Roll: %d (Critical x%d)", nDamage, GetCriticalHitMultiplier(bOffHand));
        else
            sDamage.Format("Damage Roll: %d", nDamage);
        GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sDamage;
    }
    if (bSneakAttack)
    {
        int nSneakDice = 0;
        if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_10D6)) nSneakDice = 10;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_9D6)) nSneakDice = 9;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_8D6)) nSneakDice = 8;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_7D6)) nSneakDice = 7;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_6D6)) nSneakDice = 6;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_5D6)) nSneakDice = 5;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_4D6)) nSneakDice = 4;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_3D6)) nSneakDice = 3;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_2D6)) nSneakDice = 2;
        else if (HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_1D6)) nSneakDice = 1;
        int nSneakDamage = g_pRules->RollDice(nSneakDice, 6);
        if (g_bEnableCombatDebugging)
        {
            CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
            CExoString sDamage;
            sDamage.Format(" + %d (Sneak Attack Damage)", nSneakDamage);
            GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sDamage;
        }
        nDamage += nSneakDamage;
        pAttack->m_DamageBreakdown.m_nSneakAttackDamage = nSneakDamage;
    }
    int nBonus;
    if (pTarget != NULL && pTarget->AsSWSCreature() != NULL)
        nBonus = GetDamageBonus(pTarget->AsSWSCreature(), bOffHand, bRecordDamage);
    else
        nBonus = GetDamageBonus(NULL, bOffHand, bRecordDamage);
    pAttack->m_DamageBreakdown.m_nDamageBonus = nBonus;
    pAttack->m_DamageBreakdown.m_nSpecialAttackDamage = 0;
    if (bCritical)
    {
        int nStrength = 0;
        int nSpecialization = 0;
        int nOtherBonus = 0;
        for (int i = 0; i < GetCriticalHitMultiplier(bOffHand); i++)
        {
            nDamage += nBonus;
            nStrength += pAttack->m_DamageBreakdown.m_nStrengthDamage;
            nSpecialization += pAttack->m_DamageBreakdown.m_nWeaponSpecializationDamage;
            nOtherBonus += pAttack->m_DamageBreakdown.m_nDamageBonus;
        }
        pAttack->m_DamageBreakdown.m_nStrengthDamage = nStrength;
        pAttack->m_DamageBreakdown.m_nWeaponSpecializationDamage = nSpecialization;
        pAttack->m_DamageBreakdown.m_nDamageBonus = nOtherBonus;
        nDamage += pAttack->m_DamageBreakdown.m_nStrengthDamage + pAttack->m_DamageBreakdown.m_nWeaponSpecializationDamage;
        if (pWeapon != NULL && pWeapon->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_MASSIVE_CRITICALS, 0))
        {
            CSWItemProperty* pProperty;
            pWeapon->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_MASSIVE_CRITICALS, 0);
            if (pProperty != NULL)
            {
                unsigned short nCostValue = pProperty->m_nCostValue;
                if (nCostValue != 0)
                {
                    int nCriticalDice;
                    int nCriticalDie;
                    int nCriticalDamage;
                    int nRow = nCostValue;
                    {
                        CExoString sColumn("NumDice");
                        C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPDamage;
                        pTable->GetINTEntry(nRow, sColumn, &nCriticalDice);
                    }
                    if (nCriticalDice == 0)
                        nCriticalDamage = nRow;
                    else
                    {
                        {
                            CExoString sColumn("Die");
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPDamage;
                            pTable->GetINTEntry(nRow, sColumn, &nCriticalDie);
                        }
                        nCriticalDamage = g_pRules->RollDice(nCriticalDice, nCriticalDie);
                    }
                    nDamage += nCriticalDamage;
                    pAttack->m_DamageBreakdown.m_nDamageBonus += nCriticalDamage;
                    if (g_bEnableCombatDebugging)
                    {
                        CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
                        CExoString sDamage;
                        if (nCriticalDice == 0)
                            sDamage.Format(" + %d (Massive Critical) ", nCriticalDamage);
                        else
                            sDamage.Format(" + %d (%dd%d Massive Critical) ", nCriticalDamage, nCriticalDice, nCriticalDie);
                        GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sDamage;
                    }
                }
            }
        }
    }
    else
        nDamage += nBonus + pAttack->m_DamageBreakdown.m_nStrengthDamage + pAttack->m_DamageBreakdown.m_nWeaponSpecializationDamage;

    int nCapped = 0;
    int nEffectBonus = GetCreature()->GetTotalEffectBonus(CSWSCreature::EFFECT_BONUS_DAMAGE,
        pTarget, nCapped, FALSE, bMaxDamage, 0, 0,
        CSWSCreature::EFFECT_BONUS_FILTER_ALL, CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE);
    pAttack->m_DamageBreakdown.m_nEffectDamageBonus = nEffectBonus;
    if (g_bEnableCombatDebugging && nEffectBonus)
    {
        CExoString sDebug = GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText;
        CExoString sDamage;
        if (bCritical == TRUE)
            sDamage.Format(" + %d (Effect Damage Bonus) (Critical x%d)", nEffectBonus, GetCriticalHitMultiplier(bOffHand));
        else
            sDamage.Format(" + %d (Effect Damage Bonus)", nEffectBonus);
        GetCreature()->GetCombatRound()->GetAttack(nAttack)->m_sDamageDebugText = sDebug + sDamage;
    }

    if (nDamage < 1)
    {
        nDamage = 1;
        pAttack->m_DamageBreakdown.m_nBaseDamage = 1;
        pAttack->AddDamage(m_pCreature->GetDamageFlags(), 1, FALSE);
    }
    unsigned long nDamageFlags = m_pCreature->GetDamageFlags();
    if (pTarget != NULL)
    {
        unsigned char nDamagePower = m_pCreature->CalculateDamagePower(pTarget);
        nDamage = pTarget->DoDamageImmunity(GetCreature(), nDamage, nDamageFlags, bMaxDamage, TRUE);
        nDamage = pTarget->DoDamageResistance(m_pCreature, nDamage, nDamageFlags, bMaxDamage, TRUE, TRUE);
        nDamage = pTarget->DoDamageReduction(GetCreature(), nDamage, nDamagePower, bMaxDamage, TRUE);
        if (nDamage < 0)
            nDamage = 0;
    }
    return nDamage;
}
// PC 0x005A9E10  Xbox 0x001A29C0
void CSWSCreatureStats::GetTotalDamageRange(CSWSCreature* pCreature,
                                          CSWSItem* pItem,
                                          int& nMinimum, int& nMaximum,
                                          BOOL bOffHand, BOOL bIncludeEffects)
{
    int nMinDamage;
    int nMaxDamage;

    if (pCreature != NULL && pItem != NULL)
    {
        CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
        nMinDamage = pBaseItem->m_nNumDice;
        pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
        nMaxDamage = nMinDamage * pBaseItem->m_nDieToRoll;

        if (pItem->GetBaseItem()->m_nRangedWeapon <= 0)
        {
            nMinDamage += m_nStrengthModifier;
            nMaxDamage += m_nStrengthModifier;
        }

        if (GetWeaponSpecialization(pItem))
        {
            nMinDamage += WEAPON_SPECIALIZATION_DAMAGE_BONUS;
            nMaxDamage += WEAPON_SPECIALIZATION_DAMAGE_BONUS;
        }
    }
    else
    {
        nMinDamage = GetUnarmedDamageDice();
        unsigned char nDamageDie = GetUnarmedDamageDie();
        nMaxDamage = nMinDamage * nDamageDie;

        if (pCreature != NULL)
        {
            nMinDamage += m_nStrengthModifier;
            nMaxDamage += m_nStrengthModifier;
        }
    }

    if (bIncludeEffects)
    {
        int nCappedBonus = 0;
        int nBonus = GetCreature()->GetTotalEffectBonus(CSWSCreature::EFFECT_BONUS_DAMAGE,
            NULL, nCappedBonus, FALSE, TRUE, 0, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, bOffHand);
        nMinDamage += nBonus + nCappedBonus;
        nMaxDamage += nBonus;
    }

    nMinimum = nMinDamage;
    nMaximum = nMaxDamage;
    if (nMinimum < 1)
        nMinimum = 1;
    if (nMaximum < 1)
        nMaximum = 1;
}
// PC 0x005A9F50  Xbox 0x001A2B30
char CSWSCreatureStats::GetTotalACFeatMod()
{
    char nBonus = 0;
    CSWSItem* pRightHand = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_RIGHTHAND);
    CSWSItem* pLeftHand = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_LEFTHAND);

    if (pRightHand != NULL && pLeftHand == NULL)
    {
        CSWBaseItem* pBaseItem = pRightHand->GetBaseItem();
        if (pBaseItem != NULL &&
            (pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 ||
             pBaseItem->m_nWeaponWield == CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
        {
            if (HasFeat(CSWFeat::FEAT_MASTER_DUELING))
            {
                nBonus = 3;
            }
            else if (HasFeat(CSWFeat::FEAT_IMPROVED_DUELING))
            {
                nBonus = 2;
            }
            else if (HasFeat(CSWFeat::FEAT_DUELING))
            {
                nBonus = 1;
            }
        }
    }
    return nBonus;
}
// PC 0x005A9FE0
void CSWSCreatureStats::SetSTRBase(unsigned char nScore)
{
    m_nStrengthBase = nScore;
    UpdateSTRModifier();
}
// PC 0x005AA020
void CSWSCreatureStats::SetDEXBase(unsigned char nScore)
{
    m_nDexterityBase = nScore;
    UpdateDEXModifier();
}
// PC 0x005AA060
void CSWSCreatureStats::SetCONBase(unsigned char nValue, BOOL bUpdate)
{
    m_nConstitutionBase = nValue;

    short nOldMaxHitPoints;
    if (bUpdate == TRUE)
    {
        nOldMaxHitPoints = m_pCreature->GetMaxHitPoints(TRUE);
    }

    UpdateCONModifier();

    if (bUpdate == TRUE)
    {
        CSWSCreature* pCreature = m_pCreature;
        pCreature->SetCurrentHitPoints(
            pCreature->GetCurrentHitPoints(TRUE) - nOldMaxHitPoints +
            pCreature->GetMaxHitPoints(TRUE));
    }
}
// PC 0x005AA0F0
void CSWSCreatureStats::SetINTBase(unsigned char nScore)
{
    m_nIntelligenceBase = nScore;
    UpdateINTModifier();
    AdjustSpellUsesPerDay();
}
// PC 0x005AA130
void CSWSCreatureStats::SetWISBase(unsigned char nScore)
{
    m_nWisdomBase = nScore;
    UpdateWISModifier();
    AdjustSpellUsesPerDay();
}
// PC 0x005AA170
void CSWSCreatureStats::SetCHABase(unsigned char nScore)
{
    m_nCharismaBase = nScore;
    UpdateCHAModifier();
    AdjustSpellUsesPerDay();
}
// Dead code: not in the PC executable
void CSWSCreatureStats::SetStatById(int nStatId, float fValue)
{
    switch (nStatId)
    {
    case STAT_AGE:
        m_nAge = (int)fValue;
        break;
    case STAT_CHALLENGE_RATING:
        m_fChallengeRating = fValue;
        break;
    case STAT_FORTITUDE_SAVE:
        m_nFortSaveBonus = (char)fValue;
        break;
    case STAT_REFLEX_SAVE:
        m_nReflexSaveBonus = (char)fValue;
        break;
    case STAT_WILL_SAVE:
        m_nWillSaveBonus = (char)fValue;
        break;
    case STAT_STRENGTH:
        SetSTRBase((unsigned char)fValue);
        break;
    case STAT_DEXTERITY:
        SetDEXBase((unsigned char)fValue);
        break;
    case STAT_CONSTITUTION:
        SetCONBase((unsigned char)fValue, TRUE);
        break;
    case STAT_INTELLIGENCE:
        SetINTBase((unsigned char)fValue);
        break;
    case STAT_WISDOM:
        SetWISBase((unsigned char)fValue);
        break;
    case STAT_CHARISMA:
        SetCHABase((unsigned char)fValue);
        break;
    case STAT_BASE_ATTACK_BONUS:
        m_nBaseAttackBonus = (unsigned char)fValue;
        break;
    case STAT_FORCE_RESISTANCE:
        m_nForceResistance = (char)fValue;
        UpdateCombatInformation();
        break;
    }
}
// PC 0x005A6190  Xbox 0x0019ECE0
unsigned char CSWSCreatureStats::GetSTRStat()
{
    return (m_nStrengthBase + (char)GetTotalSTRBonus() +
            (char)g_pRules->m_lstRaces[m_nRace].m_nStrengthAdjust) > MINIMUM_ABILITY_SCORE
        ? (m_nStrengthBase + (char)GetTotalSTRBonus() +
           (char)g_pRules->m_lstRaces[m_nRace].m_nStrengthAdjust)
        : MINIMUM_ABILITY_SCORE;
}
// PC 0x005A6250  Xbox 0x0019EDA0
unsigned char CSWSCreatureStats::GetCONStat()
{
    return (m_nConstitutionBase + (char)GetTotalCONBonus() +
            (char)g_pRules->m_lstRaces[m_nRace].m_nConstitutionAdjust) > MINIMUM_ABILITY_SCORE
        ? (m_nConstitutionBase + (char)GetTotalCONBonus() +
            (char)g_pRules->m_lstRaces[m_nRace].m_nConstitutionAdjust)
        : MINIMUM_ABILITY_SCORE;
}
// PC 0x005A6310  Xbox 0x0019EE60
unsigned char CSWSCreatureStats::GetINTStat()
{
    return (m_nIntelligenceBase + (char)GetTotalINTBonus() +
            (char)g_pRules->m_lstRaces[m_nRace].m_nIntelligenceAdjust) > 3
        ? (m_nIntelligenceBase + (char)GetTotalINTBonus() +
           (char)g_pRules->m_lstRaces[m_nRace].m_nIntelligenceAdjust)
        : 3;
}
// PC 0x005A63D0  Xbox 0x0019EF20
unsigned char CSWSCreatureStats::GetWISStat()
{
    return (m_nWisdomBase + (char)GetTotalWISBonus() +
            (char)g_pRules->m_lstRaces[m_nRace].m_nWisdomAdjust) > MINIMUM_ABILITY_SCORE
        ? (m_nWisdomBase + (char)GetTotalWISBonus() +
           (char)g_pRules->m_lstRaces[m_nRace].m_nWisdomAdjust)
        : MINIMUM_ABILITY_SCORE;
}
// PC 0x005A6490  Xbox 0x0019EFE0
unsigned char CSWSCreatureStats::GetCHAStat()
{
    return (m_nCharismaBase + (char)GetTotalCHABonus() +
            (char)g_pRules->m_lstRaces[m_nRace].m_nCharismaAdjust) > MINIMUM_ABILITY_SCORE
        ? (m_nCharismaBase + (char)GetTotalCHABonus() +
           (char)g_pRules->m_lstRaces[m_nRace].m_nCharismaAdjust)
        : MINIMUM_ABILITY_SCORE;
}
// PC 0x005A6550  Xbox 0x0019F0A0
unsigned char CSWSCreatureStats::GetDEXStat()
{
    return (m_nDexterityBase + (char)GetTotalDEXBonus() +
            (char)g_pRules->m_lstRaces[m_nRace].m_nDexterityAdjust) > MINIMUM_ABILITY_SCORE
        ? (m_nDexterityBase + (char)GetTotalDEXBonus() +
           (char)g_pRules->m_lstRaces[m_nRace].m_nDexterityAdjust)
        : MINIMUM_ABILITY_SCORE;
}
// PC 0x005A6610  Xbox 0x0019F160
unsigned long CSWSCreatureStats::GetExpNeededForLevelUp()
{
    return g_pRules->m_anExperience[GetLevel(FALSE)];
}
// PC 0x005AA1B0  Xbox 0x001A2BC0
char CSWSCreatureStats::GetBaseFortSavingThrow()
{
    char nBonus = 0;
    for (int nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass((unsigned char)nClassIndex)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetFortSaveBonus(GetClassLevel((unsigned char)nClassIndex, FALSE));
        }
    }

    if (HasFeat(CSWFeat::FEAT_LIGHTNING_REFLEXES))
    {
        nBonus += 3;
    }
    else if (HasFeat(CSWFeat::FEAT_IRON_WILL))
    {
        nBonus += 2;
    }
    else if (HasFeat(CSWFeat::FEAT_GREAT_FORTITUDE))
    {
        nBonus++;
    }
    return nBonus;
}
// PC 0x005AA2F0  Xbox 0x001A2D00
char CSWSCreatureStats::GetBaseWillSavingThrow()
{
    unsigned char nBonus = 0;
    for (int nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass((unsigned char)nClassIndex)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetWillSaveBonus(GetClassLevel((unsigned char)nClassIndex, FALSE));
        }
    }

    if (HasFeat(CSWFeat::FEAT_LIGHTNING_REFLEXES))
    {
        nBonus += 3;
    }
    else if (HasFeat(CSWFeat::FEAT_IRON_WILL))
    {
        nBonus += 2;
    }
    else if (HasFeat(CSWFeat::FEAT_GREAT_FORTITUDE))
    {
        nBonus++;
    }
    return nBonus;
}
// PC 0x005AA430  Xbox 0x001A2E40
char CSWSCreatureStats::GetBaseReflexSavingThrow()
{
    char nBonus = 0;
    for (int nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass((unsigned char)nClassIndex)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetRefSaveBonus(GetClassLevel((unsigned char)nClassIndex, FALSE));
        }
    }

    if (HasFeat(CSWFeat::FEAT_LIGHTNING_REFLEXES))
    {
        nBonus += 3;
    }
    else if (HasFeat(CSWFeat::FEAT_IRON_WILL))
    {
        nBonus += 2;
    }
    else if (HasFeat(CSWFeat::FEAT_GREAT_FORTITUDE))
    {
        nBonus++;
    }
    return nBonus;
}
// PC 0x005AE610  Xbox 0x001A6F20
void CSWSCreatureStats::ModifyAlignment(short nAdjustment)
{
    short nAlignment = max(0, min(100, m_nGoodEvilAlignment + nAdjustment));

    m_nGoodEvilAlignment = min(100, max(0, nAlignment));

    if (m_pCreature != NULL)
    {
        m_pCreature->UpdatePureGoodEvilPowers();
    }
    UpdateCombatInformation();
}
// PC 0x005AE680  Xbox 0x001A6F90
void CSWSCreatureStats::UpdateLastStatsObject(unsigned __int64 nUpdateMask,
                                            CSWCreatureStatsUpdate* pUpdate)
{
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_ABILITIES)
    {
        pUpdate->m_nStrength = GetSTRStat();
        pUpdate->m_nDexterity = GetDEXStat();
        pUpdate->m_nConstitution = GetCONStat();
        pUpdate->m_nIntelligence = GetINTStat();
        pUpdate->m_nWisdom = GetWISStat();
        pUpdate->m_nCharisma = GetCHAStat();
        pUpdate->m_nStrengthBase = m_nStrengthBase;
        pUpdate->m_nDexterityBase = m_nDexterityBase;
        pUpdate->m_nConstitutionBase = m_nConstitutionBase;
        pUpdate->m_nIntelligenceBase = m_nIntelligenceBase;
        pUpdate->m_nWisdomBase = m_nWisdomBase;
        pUpdate->m_nCharismaBase = m_nCharismaBase;
        pUpdate->m_nStrengthBonus = GetTotalSTRBonus();
        pUpdate->m_nDexterityBonus = GetTotalDEXBonus();
        pUpdate->m_nConstitutionBonus = GetTotalCONBonus();
        pUpdate->m_nIntelligenceBonus = GetTotalINTBonus();
        pUpdate->m_nWisdomBonus = GetTotalWISBonus();
        pUpdate->m_nCharismaBonus = GetTotalCHABonus();
        pUpdate->m_nDexterityModifierBonus = GetDEXMod(TRUE) - GetDEXMod(FALSE);
    }
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_FORTITUDE)
        pUpdate->m_nFortitudeSave = GetFortSavingThrow(FALSE);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_WILL)
        pUpdate->m_nWillSave = GetWillSavingThrow(FALSE);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_REFLEX)
        pUpdate->m_nReflexSave = GetReflexSavingThrow(FALSE);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_EXPERIENCE)
        pUpdate->m_nExperience = GetExperience();
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_ATTACK_BONUS)
    {
        pUpdate->m_nBaseAttackBonus = GetBaseAttackBonus();
        pUpdate->m_bUseMonkAttackTables = GetUseMonkAttackTables(FALSE);
    }
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_COMBAT_INFORMATION)
        pUpdate->SetCombatInformation(m_pCombatInformation);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_ARMOR_CLASS)
        pUpdate->m_nArmorClass = m_pCreature->GetArmorClass();
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_SKILL_RANKS)
    {
        for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
        {
            char nRank = GetSkillRank(nSkill, NULL, FALSE);
            pUpdate->m_pSkillRanks[nSkill] = nRank;
        }
    }
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_FEAT_LISTS)
    {
        pUpdate->m_oidCreature = m_pCreature->GetId();
        pUpdate->m_lstFeats.num = 0;
        for (unsigned short nFeat = 0; nFeat < (unsigned short)GetNumFeats(); nFeat++)
            pUpdate->m_lstFeats.Add(GetFeat(nFeat));
        pUpdate->m_lstBonusFeats.num = 0;
        for (unsigned short nBonusFeat = 0;
             nBonusFeat < (unsigned short)GetNumBonusFeats(); nBonusFeat++)
            pUpdate->m_lstBonusFeats.Add(GetBonusFeat(nBonusFeat));
    }
}
// PC 0x005AEB30  Xbox 0x001A7440
void CSWSCreatureStats::ReadSpellsFromGff(CResGFF* pRes, CResStruct* pStruct)
{
    CResList lClassList;
    CResStruct cClassStruct;
    CResStruct cSpellStruct;
    BOOL bSuccess;
    if (pRes->GetList(&lClassList, pStruct, "ClassList"))
    {
        for (int nClass = 0; nClass < m_nNumMultiClasses; nClass++)
        {
            if (pRes->GetListElement(&cClassStruct, &lClassList, nClass))
            {
                CExoString sKnownList;
                CResList lKnownList;
                sKnownList.Format("%s%d", "KnownList", 0);
                if (pRes->GetList(&lKnownList, &cClassStruct,
                                  (char*)sKnownList.CStr()))
                {
                    for (unsigned short nSpellIndex = 0;
                         nSpellIndex < pRes->GetListCount(&lKnownList);
                         nSpellIndex++)
                    {
                        if (pRes->GetListElement(&cSpellStruct, &lKnownList,
                                                 nSpellIndex))
                        {
                            int nSpell = pRes->ReadFieldWORD(&cSpellStruct,
                                "Spell", bSuccess,
                                (unsigned short)CSWSpell::SPELL_INVALID);
                            if (nSpell != CSWSpell::SPELL_INVALID)
                            {
                                AddKnownSpell(nClass, nSpell);
                            }
                        }
                    }
                }
            }
        }
    }
}
// PC 0x005AEC90  Xbox 0x001A75A0
void CSWSCreatureStats::SaveClassInfo(CResGFF* pRes, CResStruct* pStruct)
{
    CExoString sKnownList;
    CResList lClassList;
    CResList lLevelStatsList;
    CResList lSpellsPerDayList;
    CResList lKnownList;
    CResList lSkillList;
    CResList lFeatList;
    CResList lSpecAbilityList;
    CResStruct cClassStruct;
    CResStruct cSpellStruct;
    CResStruct cLevelStatStruct;
    CResStruct cSkillStruct;
    CResStruct cFeatStruct;
    CResStruct cAbilityStruct;

    pRes->AddList(&lClassList, pStruct, "ClassList");
    for (unsigned char nClass = 0; nClass < GetNumClasses(); nClass++)
    {
        unsigned char nClassID = GetClass(nClass);
        pRes->AddListElement(&cClassStruct, &lClassList, GFF_CLASS);
        pRes->WriteFieldINT(&cClassStruct, nClassID, "Class");
        pRes->WriteFieldSHORT(&cClassStruct, GetClassLevel(nClass, FALSE), "ClassLevel");
        if (CSWClass::IsJedi(GetClass(nClass)))
        {
            CResStruct cSpellsPerDayStruct;
            pRes->AddList(&lSpellsPerDayList, &cClassStruct, "SpellsPerDayList");
            pRes->AddListElement(&cSpellsPerDayStruct, &lSpellsPerDayList,
                                 GFF_SPELLS_PER_DAY);
            pRes->WriteFieldBYTE(&cSpellsPerDayStruct,
                                 GetSpellsPerDayLeft(nClass, 0), "NumSpellsLeft");
        }
        for (unsigned char nSpellLevel = 0; nSpellLevel < 1; nSpellLevel++)
        {
            short nNumSpells = GetNumberKnownSpells(nClass, nSpellLevel);
            if (nNumSpells > 0)
            {
                sKnownList.Format("%s%d", "KnownList", nSpellLevel);
                pRes->AddList(&lKnownList, &cClassStruct, (char*)sKnownList.CStr());
                for (unsigned char nSpell = 0; nSpell < nNumSpells; nSpell++)
                {
                    pRes->AddListElement(&cSpellStruct, &lKnownList, GFF_KNOWN_SPELL);
                    pRes->WriteFieldWORD(&cSpellStruct, GetKnownSpell(nClass, nSpellLevel, nSpell),
                                         "Spell");
                }
            }
        }
    }

    if (GetIsPC() &&
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nControlledNPC == NPC_PLAYER)
    {
        pRes->AddList(&lLevelStatsList, pStruct, "LvlStatList");
        for (unsigned char nLevel = 0; nLevel < GetLevel(FALSE); nLevel++)
        {
            CSWLevelStats* pLevelStats = GetLevelStats(nLevel);
            pRes->AddListElement(&cLevelStatStruct, &lLevelStatsList, GFF_LEVEL_STAT);
            if (nLevel > 0 && pLevelStats->GetAbilityIncrease() != CSWLevelStats::NO_ABILITY_INCREASE)
                pRes->WriteFieldBYTE(&cLevelStatStruct, pLevelStats->GetAbilityIncrease(),
                                     "LvlStatAbility");
            pRes->WriteFieldBYTE(&cLevelStatStruct, pLevelStats->GetHitDie(), "LvlStatHitDie");
            pRes->WriteFieldBYTE(&cLevelStatStruct, pLevelStats->GetForceDie(), "LvlStatForce");
            pRes->WriteFieldBYTE(&cLevelStatStruct, pLevelStats->GetClass(), "LvlStatClass");
            unsigned short nKnownSpells = (unsigned char)pLevelStats->m_pAddedKnownSpellList[0].num;
            if (nKnownSpells)
            {
                CExoString sList;
                sList.Format("%s%d", "KnownList", 0);
                pRes->AddList(&lKnownList, &cLevelStatStruct, (char*)sList.CStr());
                for (unsigned char nSpell = 0; nSpell < nKnownSpells; nSpell++)
                {
                    pRes->AddListElement(&cSpellStruct, &lKnownList, 0);
                    pRes->WriteFieldWORD(&cSpellStruct,
                        pLevelStats->GetKnownSpell(0, nSpell), "Spell");
                }
            }
            unsigned short nRemovedSpells = (unsigned char)pLevelStats->m_pRemovedKnownSpellList[0].num;
            if (nRemovedSpells)
            {
                CExoString sList;
                sList.Format("%s%d", "KnownRemoveList", 0);
                pRes->AddList(&lKnownList, &cLevelStatStruct, (char*)sList.CStr());
                for (unsigned char nSpell = 0; nSpell < nRemovedSpells; nSpell++)
                {
                    pRes->AddListElement(&cSpellStruct, &lKnownList, 0);
                    pRes->WriteFieldWORD(&cSpellStruct,
                        pLevelStats->GetRemovedSpell(0, nSpell), "Spell");
                }
            }
            pRes->WriteFieldWORD(&cLevelStatStruct, pLevelStats->GetSkillPoints(), "SkillPoints");
            pRes->AddList(&lSkillList, &cLevelStatStruct, "SkillList");
            for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
            {
                pRes->AddListElement(&cSkillStruct, &lSkillList, 0);
                pRes->WriteFieldBYTE(&cSkillStruct,
                    pLevelStats->GetSkillRankChange(nSkill), "Rank");
            }
            pRes->AddList(&lFeatList, &cLevelStatStruct, "FeatList");
            for (unsigned short nFeat = 0;
                 nFeat < (unsigned short)pLevelStats->m_lstFeats.num; nFeat++)
            {
                pRes->AddListElement(&cFeatStruct, &lFeatList, 0);
                unsigned short nFeatID = pLevelStats->m_lstFeats[nFeat];
                pRes->WriteFieldWORD(&cFeatStruct, nFeatID, "Feat");
            }
        }
    }

    unsigned short nSkillPoints = m_nSkillPoints;
    pRes->WriteFieldWORD(pStruct, nSkillPoints, "SkillPoints");
    pRes->AddList(&lSkillList, pStruct, "SkillList");
    for (unsigned char nSkill = 0; nSkill < CSWRules::SKILL_MAX_SKILLS; nSkill++)
    {
        pRes->AddListElement(&cSkillStruct, &lSkillList, 0);
        pRes->WriteFieldBYTE(&cSkillStruct, GetSkillRank(nSkill, NULL, TRUE), "Rank");
    }
    if (GetNumFeats() > 0)
    {
        pRes->AddList(&lFeatList, pStruct, "FeatList");
        for (unsigned short nFeat = 0; nFeat < GetNumFeats(); nFeat++)
        {
            pRes->AddListElement(&cFeatStruct, &lFeatList, GFF_FEAT);
            pRes->WriteFieldWORD(&cFeatStruct, GetFeat(nFeat), "Feat");
        }
    }
    if (m_pSpellLikeAbilityList->num > 0)
    {
        pRes->AddList(&lSpecAbilityList, pStruct, "SpecAbilityList");
        for (int nAbility = 0; nAbility < m_pSpellLikeAbilityList->num; nAbility++)
        {
            pRes->AddListElement(&cAbilityStruct, &lSpecAbilityList, GFF_SPECIAL_ABILITY);
            pRes->WriteFieldWORD(&cAbilityStruct,
                m_pSpellLikeAbilityList->element[nAbility].m_nSpell, "Spell");
            pRes->WriteFieldBYTE(&cAbilityStruct,
                m_pSpellLikeAbilityList->element[nAbility].m_nSpellFlags, "SpellFlags");
            pRes->WriteFieldBYTE(&cAbilityStruct,
                m_pSpellLikeAbilityList->element[nAbility].m_nLevel, "SpellCasterLevel");
        }
    }
}
// PC 0x005AF480  Xbox 0x001A7D90
void CSWSCreatureStats::SetExperience(unsigned long nExperience, BOOL bUseThreshold)
{
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(
        GetCreature()->GetId());
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    int nExperienceChange = nExperience - m_nExperience;
    CExoString sLog;

    if (nExperience < m_nExperience)
    {
        CExoString sError;
        const char* pszTag = "<NO TAG>";
        if (m_pCreature != NULL && m_pCreature->m_sTag.CStr() != "")
            pszTag = m_pCreature->m_sTag.CStr();
        sError.Format("Tried to reduce XP of creature '%s' to '%d'. Cannot reduce XP.",
            pszTag, nExperience);
    }
    else
    {
        m_nExperience = nExperience;

        BOOL bFeedback = FALSE;
        if (pPlayer != NULL && bFeedback)
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            pData->SetInteger(CSWSMessage::FEEDBACK_INTEGER_EXPERIENCE, nExperienceChange);
            pMessage->SendServerToPlayerCCMessage(pPlayer->m_nPlayerId,
                CSWSMessage::FEEDBACK_MESSAGE_EXPERIENCE_GAINED, pData, NULL);
        }
        if (bUseThreshold)
        {
            if (nExperienceChange < 0)
            {
                for (unsigned char nLevel = GetLevel(FALSE);
                     nLevel > g_pAppManager->GetServerExoApp()->GetServerInfo()->m_nMinLevel;
                     nLevel--)
                {
                    if (nLevel > 0)
                    {
                        if (g_pRules->GetExperienceForLevel(nLevel - 1) > m_nExperience)
                            LevelDown(GetLevelStats(nLevel - 1));
                        else
                            break;
                    }
                    else
                        break;
                }
            }
            else if (nExperienceChange > 0 && CanLevelUp())
            {
                do
                {
                    int nLevels = m_lstLevelStats.num;
                    if (nLevels - 1 < GetLevel(FALSE))
                        break;
                    CSWLevelStats* pLevelStats = m_lstLevelStats[GetLevel(FALSE)];
                    if (pLevelStats != NULL)
                        LevelUp(pLevelStats, FALSE);
                }
                while (CanLevelUp());
            }

            if (pPlayer != NULL && CanLevelUp() &&
                nExperience - nExperienceChange < g_pRules->GetExperienceForLevel(GetLevel(FALSE)))
            {
                GetCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_LEVEL_UP, NULL);
            }
        }
    }
}
// PC 0x005AF6A0  Xbox 0x001A8030
void CSWSCreatureStats::AddExperience(unsigned long nExperience)
{
    unsigned char nClassCount = m_nNumMultiClasses;
    if (nClassCount > 1)
    {
        double fPenalty = 0.0;
        unsigned char nHighestLevel = 0;
        unsigned char nHighestClass = 0;
        unsigned char nFavoredClass = g_pRules->m_lstRaces[m_nRace].m_nFavoredClass;

        if (nFavoredClass == CSWRace::FAVORED_CLASS_HIGHEST)
        {
            if (GetClassLevel(0, FALSE) < GetClassLevel(1, FALSE))
            {
                nHighestClass = 1;
            }
            if (GetClassLevel(nHighestClass, FALSE) < GetClassLevel(2, FALSE))
            {
                nHighestClass = 2;
            }
            nFavoredClass = GetClass(nHighestClass);
        }

        unsigned char i;
        for (i = 0; i < nClassCount; i++)
        {
            if (nFavoredClass != GetClass(i))
            {
                nHighestLevel = nHighestLevel > GetClassLevel(i, FALSE)
                    ? nHighestLevel : GetClassLevel(i, FALSE);
            }
        }

        for (i = 0; i < nClassCount; i++)
        {
            if (nFavoredClass != GetClass(i))
            {
                if (nHighestLevel - GetClassLevel(i, FALSE) >=
                    SW_MULTICLASS_EXPERIENCE_LEVEL_DIFFERENCE)
                {
                    fPenalty += 1.0;
                }
            }
        }
        nExperience = (unsigned long)(nExperience *
            (1.0 - fPenalty * SW_MULTICLASS_EXPERIENCE_PENALTY));
    }
    SetExperience(m_nExperience + nExperience, TRUE);
}
// PC 0x005AF880  Xbox 0x001A8210
BOOL CSWSCreatureStats::GetCanUseSkill(unsigned char nSkill)
{
    unsigned char nBaseSkill;
    if (nSkill == CSWSkill::SUBSKILL_FLAGTRAP ||
        nSkill == CSWSkill::SUBSKILL_RECOVERTRAP ||
        nSkill == CSWSkill::SUBSKILL_EXAMINETRAP)
    {
        nBaseSkill = CSWSkill::SKILL_DEMOLITIONS;
    }
    else
    {
        nBaseSkill = nSkill;
    }

    if (nBaseSkill >= g_pRules->m_nNumSkills)
    {
        return FALSE;
    }

    if (g_pRules->m_lstSkills[nBaseSkill].m_bUntrained)
    {
        for (unsigned char nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
        {
            if (g_pRules->m_lstClasses[GetClass(nClassIndex)].IsSkillUseable(nSkill))
            {
                return TRUE;
            }
        }
        return FALSE;
    }

    if (GetSkillRank(nBaseSkill, NULL, TRUE) > 0)
    {
        return TRUE;
    }
    return FALSE;
}
// Dead code: not in the PC executable
char CSWSCreatureStats::GetPrimaryMod(unsigned char nMultiClass)
{
    unsigned char nAbility = ABILITY_STRENGTH;
    CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(nMultiClass)];
    if (pClass != NULL)
    {
        nAbility = pClass->m_nPrimaryAbility;
    }
    switch (nAbility)
    {
    case ABILITY_STRENGTH:
        return m_nStrengthModifier;
    case ABILITY_DEXTERITY:
        return GetDEXMod(FALSE);
    case ABILITY_CONSTITUTION:
        return m_nConstitutionModifier;
    case ABILITY_INTELLIGENCE:
        return m_nIntelligenceModifier;
    case ABILITY_WISDOM:
        return m_nWisdomModifier;
    case ABILITY_CHARISMA:
        return m_nCharismaModifier;
    }
    return 0;
}
// PC 0x005AA570  Xbox 0x001A2F80
char CSWSCreatureStats::GetSkillRank(unsigned char nSkill, CSWSObject* pTarget,
                                     BOOL bBaseRank)
{
    if (nSkill >= g_pRules->m_nNumSkills)
    {
        return 0;
    }

    int nRank = (char)m_pSkillRanks[nSkill];

    if (!bBaseRank)
    {
        if (!g_pRules->m_lstSkills[nSkill].m_bUntrained && nRank == 0)
        {
            return 0;
        }

        int nCapped = 0;
        nRank += m_pCreature->GetTotalEffectBonus(5, pTarget, nCapped, FALSE, FALSE, 0,
                                                  0, nSkill, 0xFF, FALSE);

        int nKeyAbility = g_pRules->m_lstSkills[nSkill].m_nKeyAbility;
        if (nKeyAbility == CSWSEffectListHandler::EFFECT_ABILITY_STRENGTH)
        {
            nRank += m_nStrengthModifier;
            if (m_pCreature->GetBlind())
            {
                nRank -= 4;
            }
        }
        else if (nKeyAbility == CSWSEffectListHandler::EFFECT_ABILITY_DEXTERITY)
        {
            nRank += GetDEXMod(FALSE);
            if (m_pCreature->GetBlind())
            {
                nRank -= 4;
            }
        }
        else if (nKeyAbility == CSWSEffectListHandler::EFFECT_ABILITY_CONSTITUTION)
        {
            nRank += m_nConstitutionModifier;
        }
        else if (nKeyAbility == CSWSEffectListHandler::EFFECT_ABILITY_INTELLIGENCE)
        {
            nRank += m_nIntelligenceModifier;
        }
        else if (nKeyAbility == CSWSEffectListHandler::EFFECT_ABILITY_WISDOM)
        {
            nRank += m_nWisdomModifier;
        }
        else if (nKeyAbility == CSWSEffectListHandler::EFFECT_ABILITY_CHARISMA)
        {
            nRank += m_nCharismaModifier;
        }

        if (g_pRules->m_lstSkills[nSkill].m_bArmorCheckPenalty)
        {
            nRank += (char)(m_nShieldCheckPenalty + m_nArmorCheckPenalty);
        }

        OBJECT_ID oidDialogOwner = m_pCreature->m_oidDialogOwner;
        CSWSPlaceable* pPlaceable = g_pAppManager->GetServerExoApp()
            ->GetPlaceableByGameObjectID(oidDialogOwner);

        switch (nSkill)
        {
        case CSWRules::SKILL_COMPUTER_USE:
            if (HasFeat(CSWFeat::FEAT_GEAR_HEAD_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_GEAR_HEAD_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_GEAR_HEAD))
            {
                nRank += 1;
            }
            if (pPlaceable != NULL)
            {
                nRank += pPlaceable->m_nComputerUseBonus;
            }
            break;
        case CSWRules::SKILL_DEMOLITIONS:
            if (HasFeat(CSWFeat::FEAT_CAUTIOUS_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_CAUTIOUS_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_CAUTIOUS))
            {
                nRank += 1;
            }
            break;
        case CSWRules::SKILL_STEALTH:
            if (HasFeat(CSWFeat::FEAT_CAUTIOUS_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_CAUTIOUS_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_CAUTIOUS))
            {
                nRank += 1;
            }
            break;
        case CSWRules::SKILL_AWARENESS:
            if (HasFeat(CSWFeat::FEAT_EMPATHY_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_EMPATHY_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_EMPATHY))
            {
                nRank += 1;
            }
            break;
        case CSWRules::SKILL_PERSUADE:
            if (HasFeat(CSWFeat::FEAT_EMPATHY_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_EMPATHY_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_EMPATHY))
            {
                nRank += 1;
            }
            break;
        case CSWRules::SKILL_REPAIR:
            if (HasFeat(CSWFeat::FEAT_GEAR_HEAD_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_GEAR_HEAD_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_GEAR_HEAD))
            {
                nRank += 1;
            }
            break;
        case CSWRules::SKILL_SECURITY:
            if (HasFeat(CSWFeat::FEAT_GEAR_HEAD_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_GEAR_HEAD_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_GEAR_HEAD))
            {
                nRank += 1;
            }
            break;
        case CSWRules::SKILL_TREAT_INJURY:
            if (HasFeat(CSWFeat::FEAT_EMPATHY_3))
            {
                nRank += 3;
            }
            else if (HasFeat(CSWFeat::FEAT_EMPATHY_2))
            {
                nRank += 2;
            }
            else if (HasFeat(CSWFeat::FEAT_EMPATHY))
            {
                nRank += 1;
            }
            break;
        }
    }

    return max(min(nRank, 127), -127);
}
// PC 0x005AA810  Xbox 0x001A3220
void CSWSCreatureStats::AddFeat(unsigned short nFeat)
{
    CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
    if (pFeat != NULL)
    {
        m_lstFeats.AddUnique(nFeat);
        BOOL bFound = FALSE;
        if (pFeat->m_nUsesPerDay > 0 ||
            pFeat->m_nUsesPerDay == CSWFeat::USES_PER_DAY_UNLIMITED)
        {
            for (unsigned short i = 0; !bFound && i < m_lstFeatUses.num; i++)
            {
                if (m_lstFeatUses[i]->m_nFeat == nFeat)
                {
                    bFound = TRUE;
                }
            }
            if (!bFound)
            {
                CFeatUseListEntry* pFeatUse = new CFeatUseListEntry;
                pFeatUse->m_nFeat = nFeat;
                pFeatUse->m_nUsedToday = 0;
                m_lstFeatUses.Add(pFeatUse);
            }
        }
    }
}
// PC 0x005AA8C0  Xbox 0x001A32D0
void CSWSCreatureStats::ClearFeats()
{
    m_lstFeats.SetSize(0);

    while (m_lstFeatUses.num != 0)
    {
        CFeatUseListEntry* pFeatUse =
            m_lstFeatUses[m_lstFeatUses.num - 1];

        m_lstFeatUses.DelIndex(m_lstFeatUses.num - 1);
        if (pFeatUse != NULL)
        {
            delete pFeatUse;
        }
    }
}
// Dead code: not in the PC executable
unsigned char CSWSCreatureStats::GetPotentialLevel()
{
    unsigned char nLevel = GetLevel(FALSE);
    if (m_bIsPC == TRUE)
    {
        while (m_nExperience >= g_pRules->m_anExperience[nLevel] &&
               nLevel < g_pAppManager->m_pServerExoApp->GetServerInfo()->m_nMaxLevel)
        {
            nLevel++;
        }
    }
    return nLevel;
}
// Dead code: not in the PC executable
unsigned char CSWSCreatureStats::GetEffectiveCRForPotentialLevel()
{
    unsigned char nLevelsGained = 0;
    unsigned char nEffectiveCR;
    unsigned char nLevel = GetLevel(FALSE);

    if (m_bIsPC == TRUE)
    {
        while (m_nExperience >= g_pRules->m_anExperience[nLevel] &&
               nLevel < g_pAppManager->m_pServerExoApp->GetServerInfo()->m_nMaxLevel)
        {
            nLevel++;
            nLevelsGained++;
        }

        if (g_pRules != NULL)
        {
            nEffectiveCR = 0;
            for (unsigned char nMultiClass = 0; nMultiClass < m_nNumMultiClasses; nMultiClass++)
            {
                CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(nMultiClass)];
                unsigned char nClassLevel = GetClassLevel(nMultiClass, FALSE);
                if (pClass != NULL && nClassLevel >= 2 && nClassLevel <= 50)
                {
                    nClassLevel = pClass->m_aEffectiveCRLevel[nClassLevel];
                }
                nEffectiveCR += nClassLevel;
            }
        }
        else
        {
            nEffectiveCR = nLevel;
        }
    }
    else
    {
        nEffectiveCR = nLevel;
    }

    return nLevelsGained + nEffectiveCR;
}
// PC 0x005A6630  Xbox 0x0019F180
BOOL CSWSCreatureStats::HasFeat(unsigned short nFeat)
{
    int nResult = 0;
    if (m_lstFeats.Contains(nFeat) || m_lstBonusFeats.Contains(nFeat))
    {
        nResult = 1;
    }
    return nResult;
}
// PC 0x005A6680  Xbox 0x0019F1D0
unsigned char CSWSCreatureStats::GetFeatRemainingUses(unsigned short nFeat)
{
    CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
    if (pFeat != NULL && HasFeat(nFeat))
    {
        BOOL bFound = FALSE;
        CFeatUseListEntry* pFeatUse = NULL;
        for (unsigned short i = 0; !bFound && i < m_lstFeatUses.num; i++)
        {
            pFeatUse = m_lstFeatUses[i];
            if (pFeatUse->m_nFeat == nFeat)
            {
                bFound = TRUE;
            }
        }

        if (bFound && pFeatUse != NULL)
        {
            unsigned char nRemainingUses = pFeat->m_nUsesPerDay - pFeatUse->m_nUsedToday;
            return min(max(nRemainingUses, 0), CSWFeat::MAX_FEAT_USES);
        }
        return CSWFeat::MAX_FEAT_USES;
    }
    return 0;
}
// Dead code: not in the PC executable
void CSWSCreatureStats::ResetFeatRemainingUses()
{
    for (unsigned short i = 0; i < m_lstFeatUses.num; i++)
    {
        CFeatUseListEntry* pFeatUse = m_lstFeatUses[i];
        if (pFeatUse != NULL)
        {
            pFeatUse->m_nUsedToday = 0;
        }
    }
}
// PC 0x005A6720  Xbox 0x0019F270
void CSWSCreatureStats::DecrementFeatRemainingUses(unsigned short nFeat)
{
    for (unsigned short i = 0; i < m_lstFeatUses.num; i++)
    {
        CFeatUseListEntry* pFeatUse = m_lstFeatUses[i];
        if (pFeatUse->m_nFeat == nFeat)
        {
            pFeatUse->m_nUsedToday++;
        }
    }
}

inline unsigned long CSWSCreatureStats_ClassInfo::GetKnownSpell(unsigned char nLevel,
                                                      unsigned char nIndex)
{
    int nSpell;
    if (nIndex >= m_lstKnownSpells[nLevel].num)
        nSpell = -1;
    else
        nSpell = m_lstKnownSpells[nLevel][nIndex];
    return nSpell;
}
// Dead code: not in the PC executable
unsigned char CSWSCreatureStats_ClassInfo::GetSpellsPerDayLeft(unsigned char nSpellLevel)
{
    if (nSpellLevel >= NUM_SPELL_LEVELS)
    {
        return 0;
    }
    return m_nSpellsPerDayLeft[nSpellLevel];
}
// Dead code: not in the PC executable
void CSWSCreatureStats_ClassInfo::SetSpellsPerDayLeft(unsigned char nSpellLevel, unsigned char nSpells)
{
    if (nSpellLevel < NUM_SPELL_LEVELS)
    {
        m_nSpellsPerDayLeft[nSpellLevel] = nSpells;
    }
}
// Dead code: not in the PC executable
unsigned char CSWSCreatureStats_ClassInfo::GetMaxSpellsPerDayLeft(unsigned char nSpellLevel)
{
    if (nSpellLevel >= NUM_SPELL_LEVELS)
    {
        return 0;
    }
    return m_nMaxSpellsPerDayLeft[nSpellLevel];
}
// Dead code: not in the PC executable
void CSWSCreatureStats_ClassInfo::SetMaxSpellsPerDayLeft(unsigned char nSpellLevel, unsigned char nSpells)
{
    if (nSpellLevel < NUM_SPELL_LEVELS)
    {
        m_nMaxSpellsPerDayLeft[nSpellLevel] = nSpells;
    }
}
// Dead code: not in the PC executable
void CSWSCreatureStats_ClassInfo::DecrementSpellsPerDayLeft(unsigned char nSpellLevel)
{
    if (nSpellLevel < NUM_SPELL_LEVELS)
    {
        m_nSpellsPerDayLeft[nSpellLevel]--;
    }
}
// Dead code: not in the PC executable
void CSWSCreatureStats_ClassInfo::IncrementSpellsPerDayLeft(unsigned char nSpellLevel)
{
    if (nSpellLevel < NUM_SPELL_LEVELS)
    {
        m_nSpellsPerDayLeft[nSpellLevel]++;
    }
}
// Dead code: not in the PC executable
void CSWSCreatureStats_ClassInfo::ResetSpellsPerDayLeft(unsigned char nSpellLevel, unsigned char nSpellGain)
{
}
// PC 0x005A6750  Xbox 0x0019F2A0
unsigned long CSWSCreatureStats::GetKnownSpell(unsigned char nClass,
                                     unsigned char nSpellLevel,
                                     unsigned char nSpellIndex)
{
    if (nClass >= m_nNumMultiClasses)
    {
        return -1;
    }

    CSWSCreatureStats_ClassInfo* pInfo = &m_ClassInfo[nClass];
    if (nSpellLevel >= 1)
    {
        return -1;
    }
    return pInfo->GetKnownSpell(nSpellLevel, nSpellIndex);
}
// PC 0x005AA940  Xbox 0x001A3350
void CSWSCreatureStats::RemoveFeat(unsigned short nFeat)
{
    if (NWSCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWSCreatureStats::RemoveFeat() effect link immunity %d\n", GetEffectLinkImmunity(NULL));
    }
    m_lstFeats.Remove(nFeat);
    int nFeatUses = m_lstFeatUses.num;
    if (nFeatUses > 0)
    {
        for (short i = nFeatUses - 1; i >= 0; i--)
        {
            CFeatUseListEntry* pFeatUse = m_lstFeatUses[i];
            if (pFeatUse->m_nFeat == nFeat)
            {
                m_lstFeatUses.DelIndex(i);
                delete pFeatUse;
                break;
            }
        }
    }
}
// PC 0x005AA9B0  Xbox 0x001A33C0
void CSWSCreatureStats::AddKnownSpell(unsigned char nClass,
                                      unsigned long nSpell)
{
    if (nClass < m_nNumMultiClasses)
    {
        if (g_pRules->m_pSpellArray->GetSpell(nSpell) != NULL)
        {
            if (!m_bIsPC || CSWClass::IsJedi(GetClass(nClass)))
            {
                m_ClassInfo[nClass].AddKnownSpell(0, nSpell);
            }
        }
    }
}
// PC 0x005AAA30  Xbox 0x001A3440
BOOL CSWSCreatureStats::GetCreatureHasTalent(int nTalentType, int nTalent)
{
    if (nTalentType == INVALID_TALENT || nTalent == INVALID_TALENT)
    {
        return FALSE;
    }

    if (((m_pCreature->m_nAIState &
          (CSWSCreature::AI_STATE_CAN_MOVE |
           CSWSCreature::AI_STATE_CAN_USE_HANDS)) !=
             (CSWSCreature::AI_STATE_CAN_MOVE |
              CSWSCreature::AI_STATE_CAN_USE_HANDS) &&
         m_pCreature->GetDead()) ||
        m_pCreature->GetIsPCDying() ||
        m_pCreature->GetDeadTemp() != 0)
    {
        if (nTalentType == CScriptTalent::TALENT_TYPE_SPELL)
        {
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nTalent);
        }
        return FALSE;
    }

    if (nTalentType == CScriptTalent::TALENT_TYPE_SPELL)
    {
        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nTalent);
        if (pSpell == NULL)
        {
            return FALSE;
        }

        BOOL bHasTalent = FALSE;
        for (unsigned char nClass = 0; nClass < m_nNumMultiClasses; nClass++)
        {
            if (CSWClass::IsJedi(GetClass(nClass)))
            {
                if (HasSpell(0, nTalent, TRUE) &&
                    GetSpellUsesLeft(nTalent, nClass, 0, 0))
                {
                    bHasTalent = TRUE;
                }
            }
            else if (GetIsInSpellLikeAbilityList(nTalent) ||
                     (HasSpell(0, nTalent, TRUE) &&
                      GetSpellUsesLeft(nTalent, nClass, 0, 0)) ||
                     GetHasPowerFromItem(nTalent))
            {
                bHasTalent = TRUE;
            }
        }

        return bHasTalent &&
               (m_pCreature->m_nAIState & CSWSCreature::AI_STATE_CAN_SPEAK);
    }
    else if (nTalentType == CScriptTalent::TALENT_TYPE_FEAT)
    {
        return HasFeat(nTalent) && GetFeatRemainingUses(nTalent);
    }
    else if (nTalentType == CScriptTalent::TALENT_TYPE_SKILL)
    {
        return GetSkillRank(nTalent, NULL, FALSE) > 0 ||
               g_pRules->m_lstSkills[(unsigned short)nTalent].m_bUntrained;
    }

    return FALSE;
}
// PC 0x005AABF0  Xbox 0x001A3600
void CSWSCreatureStats::LevelUp(CSWLevelStats* pLevelStats, BOOL bStoreLevelStats)
{
    int bNewClass = TRUE;
    unsigned char nClass = 0;
    m_pCreature->GetMaxHitPoints(TRUE);
    short nOldForcePoints = m_pCreature->GetMaxForcePoints();

    if (bStoreLevelStats)
        m_lstLevelStats.Add(pLevelStats);

    for (unsigned char i = 0; i < m_nNumMultiClasses; i++)
    {
        if (GetClass(i) == pLevelStats->m_nClass)
        {
            bNewClass = FALSE;
            nClass = i;
            SetClassLevel(i, GetClassLevel(i, FALSE) + 1);
        }
    }
    if (bNewClass)
    {
        m_nNumMultiClasses++;
        nClass = m_nNumMultiClasses - 1;
        SetClass(nClass, pLevelStats->m_nClass);
        SetClassLevel(nClass, 1);
    }

    m_pCreature->m_nMaxHitPoints = (short)m_pCreature->m_nMaxHitPoints + pLevelStats->m_nHitDie;
    m_nForcePoints += (unsigned char)pLevelStats->m_nForceDie;
    switch ((unsigned char)pLevelStats->m_nAbilityIncrease)
    {
    case CSWRules::ABILITY_STRENGTH:
        ++m_nStrengthBase;
        UpdateSTRModifier();
        break;
    case CSWRules::ABILITY_DEXTERITY:
        ++m_nDexterityBase;
        UpdateDEXModifier();
        break;
    case CSWRules::ABILITY_CONSTITUTION:
        SetCONBase(m_nConstitutionBase + 1, FALSE);
        break;
    case CSWRules::ABILITY_INTELLIGENCE:
        SetINTBase(m_nIntelligenceBase + 1);
        break;
    case CSWRules::ABILITY_WISDOM:
        SetWISBase(m_nWisdomBase + 1);
        break;
    case CSWRules::ABILITY_CHARISMA:
        SetCHABase(m_nCharismaBase + 1);
        break;
    }

    for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
    {
        if (pLevelStats->GetSkillRankChange(nSkill))
        {
            char nRank = GetSkillRank(nSkill, NULL, TRUE);
            SetSkillRank(nSkill, nRank + pLevelStats->GetSkillRankChange(nSkill));
        }
    }
    m_nSkillPoints = pLevelStats->m_nSkillPoints;
    for (unsigned char nFeat = 0; nFeat < (unsigned short)pLevelStats->m_lstFeats.num; nFeat++)
        AddFeat(pLevelStats->m_lstFeats[nFeat]);
    for (unsigned char nSpell = 0; nSpell < (unsigned char)pLevelStats->m_pRemovedKnownSpellList[0].num; nSpell++)
        RemoveKnownSpell(nClass, pLevelStats->m_pRemovedKnownSpellList[0][nSpell]);
    for (unsigned char nSpell = 0; nSpell < (unsigned char)pLevelStats->m_pAddedKnownSpellList[0].num; nSpell++)
        AddKnownSpell(nClass, pLevelStats->m_pAddedKnownSpellList[0][nSpell]);

    CSWSCreature* pCreature = m_pCreature;
    pCreature->SetCurrentHitPoints(pCreature->GetMaxHitPoints(TRUE));
    m_nCurrentForcePoints += m_pCreature->GetMaxForcePoints() - nOldForcePoints;
}
// PC 0x005AB1E0  Xbox 0x001A3BF0
void CSWSCreatureStats::LevelDown(CSWLevelStats* pLevelStats)
{
    unsigned long nSlotMask;
    short nOldMaxHitPoints = m_pCreature->GetMaxHitPoints(TRUE);
    unsigned char nClass;
    for (nClass = 0; nClass < GetNumClasses(); nClass++)
    {
        if (GetClass(nClass) == pLevelStats->m_nClass)
        {
            SetClassLevel(nClass, GetClassLevel(nClass, FALSE) - 1);
            break;
        }
    }

    unsigned char nNumClasses = GetNumClasses();
#ifdef _XBOX
    if (GetClassLevel(nClass, FALSE) < 1)
    {
        if (nClass == CLASS_TYPE_INVALID)
        {
            m_nNumMultiClasses--;
            SetClass(nClass, 0);
        }
        else
        {
            EXOXBOXASSERT(0);
        }
    }
#else
    if ((GetClassLevel(nClass, FALSE) < 1 && nClass == CLASS_TYPE_INVALID) ||
        GetNumClasses() != nNumClasses)
    {
        m_nNumMultiClasses--;
        SetClass(nClass, 0);
    }
#endif
    m_pCreature->m_nMaxHitPoints =
        (short)m_pCreature->m_nMaxHitPoints - pLevelStats->m_nHitDie;

    switch ((unsigned char)pLevelStats->m_nAbilityIncrease)
    {
    case CSWRules::ABILITY_STRENGTH:
        --m_nStrengthBase;
        UpdateSTRModifier();
        break;
    case CSWRules::ABILITY_DEXTERITY:
        --m_nDexterityBase;
        UpdateDEXModifier();
        break;
    case CSWRules::ABILITY_CONSTITUTION: SetCONBase(m_nConstitutionBase - 1, FALSE); break;
    case CSWRules::ABILITY_INTELLIGENCE: SetINTBase(m_nIntelligenceBase - 1); break;
    case CSWRules::ABILITY_WISDOM: SetWISBase(m_nWisdomBase - 1); break;
    case CSWRules::ABILITY_CHARISMA: SetCHABase(m_nCharismaBase - 1); break;
    }

    for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
    {
        if (pLevelStats->GetSkillRankChange(nSkill) != 0)
        {
            SetSkillRank(nSkill, GetSkillRank(nSkill, NULL, TRUE) -
                         pLevelStats->GetSkillRankChange(nSkill));
        }
    }
    m_nSkillPoints = 0;
    for (unsigned char nFeat = 0;
         nFeat < (unsigned short)pLevelStats->m_lstFeats.num; nFeat++)
    {
        RemoveFeat(pLevelStats->m_lstFeats[nFeat]);
    }
    for (unsigned char nSpell = 0;
         nSpell < (unsigned char)pLevelStats->m_pAddedKnownSpellList[0].num; nSpell++)
    {
        RemoveKnownSpell(nClass, pLevelStats->m_pAddedKnownSpellList[0][nSpell]);
    }
    for (unsigned char nRemovedSpell = 0;
         nRemovedSpell < (unsigned char)pLevelStats->m_pRemovedKnownSpellList[0].num;
         nRemovedSpell++)
    {
        AddKnownSpell(nClass, pLevelStats->m_pRemovedKnownSpellList[0][nRemovedSpell]);
    }
    m_lstLevelStats.Remove(pLevelStats);
    delete pLevelStats;

    for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
    {
        nSlotMask = 1 << nSlot;
        CSWSItem* pItem = m_pCreature->GetInventory()->GetItemInSlot(nSlotMask);
        if (pItem != NULL &&
            !m_pCreature->CanEquipItem(pItem, &nSlotMask, FALSE, FALSE, TRUE))
        {
            m_pCreature->UnequipItem(pItem);
        }
    }
    short nNewMaxHitPoints = m_pCreature->GetMaxHitPoints(TRUE);
    CSWSCreature* pCreature = m_pCreature;
    pCreature->SetCurrentHitPoints(nNewMaxHitPoints - nOldMaxHitPoints +
                                 pCreature->GetCurrentHitPoints(TRUE));
}
// PC 0x005AB810  Xbox 0x001A4220
char CSWSCreatureStats::GetFortSavingThrow(BOOL bBaseOnly)
{
    int nEffectBonus = 0;
    if (!bBaseOnly)
    {
        int nCapped = 0;
        nEffectBonus = GetCreature()->GetTotalEffectBonus(
            CSWSCreature::EFFECT_BONUS_SAVING_THROW, NULL, nCapped, FALSE, FALSE,
            CSWSCreature::SAVING_THROW_FORT, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE);
    }
    unsigned char nConModifier = m_nConstitutionModifier;
    unsigned char nSaveBonus = m_nFortSaveBonus;
    return GetBaseFortSavingThrow() + nEffectBonus + nConModifier + nSaveBonus;
}
// PC 0x005AB880  Xbox 0x001A4290
char CSWSCreatureStats::GetWillSavingThrow(BOOL bBaseOnly)
{
    int nEffectBonus = 0;
    if (!bBaseOnly)
    {
        int nCapped = 0;
        nEffectBonus = GetCreature()->GetTotalEffectBonus(
            CSWSCreature::EFFECT_BONUS_SAVING_THROW, NULL, nCapped, FALSE, FALSE,
            CSWSCreature::SAVING_THROW_WILL, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE);
    }
    unsigned char nWisModifier = m_nWisdomModifier;
    unsigned char nSaveBonus = m_nWillSaveBonus;
    return GetBaseWillSavingThrow() + nEffectBonus + nWisModifier + nSaveBonus;
}
// PC 0x005AB8F0  Xbox 0x001A4300
char CSWSCreatureStats::GetReflexSavingThrow(BOOL bBaseOnly)
{
    int nEffectBonus = 0;
    if (!bBaseOnly)
    {
        int nCapped = 0;
        nEffectBonus = m_pCreature->GetTotalEffectBonus(
            CSWSCreature::EFFECT_BONUS_SAVING_THROW, NULL, nCapped, FALSE, FALSE,
            CSWSCreature::SAVING_THROW_REFLEX, 0,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL,
            CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE);
    }
    int nDexModifier = GetDEXMod(FALSE);
    unsigned char nSaveBonus = m_nReflexSaveBonus;
    return GetBaseReflexSavingThrow() + nEffectBonus + nDexModifier + nSaveBonus;
}
// PC 0x005AB980  Xbox 0x001A4390
BOOL CSWSCreatureStats::CheckPowerSuitability(
    int nTalent, CSWSpell* pSpell, int nPowerSuitability, int nSelection,
    int nMultiClass, int nSpellIndex, int nClassIndex, int nInvalidTalent)
{
    if (nTalent == nInvalidTalent)
    {
        return FALSE;
    }

    if (!GetCreatureHasTalent(CScriptTalent::TALENT_TYPE_SPELL, nTalent))
    {
        return FALSE;
    }

    if (m_pCreature->GetArea() != NULL)
    {
        int nCategory = pSpell->m_nCategory;
        if (CheckPowerSuitability(nCategory, nPowerSuitability) == 0)
        {
            return FALSE;
        }
    }

    return TRUE;
}
// PC 0x005AB9E0  Xbox 0x001A43F0
int CSWSCreatureStats::GetCreatureTalentRandomSpecialAbility(
    int nFilter, int nSelection, int& nTalentType, int& nTalent,
    unsigned char& nClass, unsigned char& nCasterLevel,
    int nExclusion, int nExcludedPower)
{
    int bFound = FALSE;
    CExoArrayList<int>* pTalents = new CExoArrayList<int>(0);
    CExoArrayList<int>* pLevels = new CExoArrayList<int>(0);
    int nMaxCR = TALENT_INITIAL_MAX_CR;
    if (m_pSpellLikeAbilityList->num > 0)
    {
        for (int nAbility = 0; nAbility < m_pSpellLikeAbilityList->num; nAbility++)
        {
            int nSpell = (*m_pSpellLikeAbilityList)[nAbility].m_nSpell;
            if ((*m_pSpellLikeAbilityList)[nAbility].m_nSpellFlags)
            {
                unsigned char nLevel = (*m_pSpellLikeAbilityList)[nAbility].m_nLevel;
                CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
                if (pSpell != NULL &&
                    CheckPowerSuitability(nSpell, pSpell, nFilter, nSelection,
                                          0, 0, nExcludedPower, INVALID_TALENT) == 1)
                {
                    if (CheckInclusionMatch(CScriptTalent::TALENT_TYPE_SPELL, nSpell, nExclusion) == 1)
                    {
                        if (nSelection == TALENT_SELECTION_RANDOM)
                        {
                            pTalents->Add(nSpell);
                            pLevels->Add(nLevel);
                            EXOLOG("Talent special ability: %s\n", pSpell->m_sLabel.CStr());
                        }
                        else if (pSpell->m_nMaxCR > nMaxCR)
                        {
                            delete pTalents;
                            pTalents = new CExoArrayList<int>(0);
                            pTalents->Add(nSpell);
                            delete pLevels;
                            pLevels = new CExoArrayList<int>(0);
                            pLevels->Add(nLevel);
                            EXOLOG("Talent special ability: %s\n", pSpell->m_sLabel.CStr());
                            nMaxCR = pSpell->m_nMaxCR;
                        }
                        else if (pSpell->m_nMaxCR == nMaxCR)
                        {
                            pTalents->Add(nSpell);
                            pLevels->Add(nLevel);
                            EXOLOG("Talent special ability: %s\n", pSpell->m_sLabel.CStr());
                        }
                    }
                }
            }
        }
    }
    int nTalentCount = pTalents->num;
    if (nTalentCount > 0)
    {
        int nChoice = rand() % nTalentCount;
        nTalentType = CScriptTalent::TALENT_TYPE_SPELL;
        bFound = TRUE;
        nTalent = (*pTalents)[nChoice];
        nCasterLevel = (unsigned char)(*pLevels)[nChoice];
        nClass = TALENT_CLASS_SPECIAL_ABILITY;
    }
    delete pTalents;
    delete pLevels;
    return bFound;
}

inline int CSWSItem::GetActiveProperties() { return m_nActiveProperties; }
// PC 0x005ABD00  Xbox 0x001A46C0
int CSWSCreatureStats::GetCreatureTalentRandomPowerFromItem(
    int nFilter, int nSelection, int& nTalentType, int& nTalent,
    unsigned char& nClass, OBJECT_ID& oidItem, int& nItemProperty,
    int nExclusion, int nExcludedPower)
{
    CSWSItem* pItem;
    CSWItemProperty* pProperty;
    int nProperty;
    unsigned short nType;
    unsigned char bUseable;
    unsigned short nSubtype;
    int nPower;
    int nSlot;
    BOOL bFound = FALSE;
    CExoArrayList<int>* pPowers = new CExoArrayList<int>(0);
    CExoArrayList<OBJECT_ID>* pItems = new CExoArrayList<OBJECT_ID>(0);
    CExoArrayList<int>* pProperties = new CExoArrayList<int>(0);
    int nMaxCR = TALENT_INITIAL_MAX_CR;

    if (GetCreature()->GetInventory() != NULL)
    {
        for (nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
        {
            pItem = GetCreature()->GetInventory()->GetItemInSlot(1 << nSlot);
            if (pItem != NULL && pItem->GetPropertyByTypeExists(
                    CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM, 0))
            {
                for (nProperty = 0; nProperty < pItem->GetActiveProperties(); nProperty++)
                {
                    pProperty = pItem->GetActiveProperty(nProperty);
                    nType = pProperty->m_nPropertyName;
                    if (nType == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
                    {
                        bUseable = pItem->GetActiveProperty(nProperty)->m_bUseable;
                        if (bUseable != 0)
                        {
                            pProperty = pItem->GetActiveProperty(nProperty);
                            if (pItem->GetIsUpgradeActive(pProperty->m_nUpgradeType))
                            {
                                pProperty = pItem->GetActiveProperty(nProperty);
                                nSubtype = pProperty->m_nSubtype;
                                nPower = nSubtype;
                                CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nPower);
                                if (pSpell != NULL &&
                                    CheckPowerSuitability(nPower, pSpell, nFilter,
                                        nSelection, 0, 0, nExcludedPower, INVALID_TALENT) == 1 &&
                                    CheckInclusionMatch(CScriptTalent::TALENT_TYPE_SPELL,
                                        nPower, nExclusion) == 1)
                                {
                                    if (nSelection == TALENT_SELECTION_RANDOM)
                                    {
                                        pPowers->Add(nPower);
                                        pItems->Add(pItem->GetId());
                                        pProperties->Add(nProperty);
                                    }
                                    else if (pSpell->m_nMaxCR > nMaxCR)
                                    {
                                        delete pPowers;
                                        delete pItems;
                                        delete pProperties;
                                        pPowers = new CExoArrayList<int>(0);
                                        pItems = new CExoArrayList<OBJECT_ID>(0);
                                        pProperties = new CExoArrayList<int>(0);
                                        pPowers->Add(nPower);
                                        pItems->Add(pItem->GetId());
                                        pProperties->Add(nProperty);
                                        nMaxCR = pSpell->m_nMaxCR;
                                    }
                                    else if (pSpell->m_nMaxCR == nMaxCR)
                                    {
                                        pPowers->Add(nPower);
                                        pItems->Add(pItem->GetId());
                                        pProperties->Add(nProperty);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    CItemRepository* pRepository = m_pCreature->GetItemRepository(TRUE);
    if (pRepository != NULL)
    {
        for (unsigned int nItem = 0; nItem < (unsigned int)pRepository->m_lstItems.num; nItem++)
        {
            pItem = pRepository->ItemListGetItem(nItem);
            if (pItem != NULL &&
                g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType())->m_nEquipableSlots == 0 &&
                pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM, 0))
            {
                for (nProperty = 0; nProperty < pItem->GetActiveProperties(); nProperty++)
                {
                    pProperty = pItem->GetActiveProperty(nProperty);
                    nType = pProperty->m_nPropertyName;
                    if (nType == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
                    {
                        bUseable = pItem->GetActiveProperty(nProperty)->m_bUseable;
                        if (bUseable != 0 || pItem->m_nCharges > 0)
                        {
                            pProperty = pItem->GetActiveProperty(nProperty);
                            if (pItem->GetIsUpgradeActive(pProperty->m_nUpgradeType))
                            {
                                pProperty = pItem->GetActiveProperty(nProperty);
                                nSubtype = pProperty->m_nSubtype;
                                nPower = nSubtype;
                                CSWSpellArray* pSpellArray = g_pRules->m_pSpellArray;
                                CSWSpell* pSpell = pSpellArray->GetSpell(nPower);
                                if (pSpell != NULL)
                                {
                                    nSlot = pSpell->m_nCategory;
                                    if (CheckPowerSuitability(nSlot, nFilter) == 1)
                                    {
                                        if (nSelection == TALENT_SELECTION_RANDOM)
                                        {
                                            pPowers->Add(nPower);
                                            pItems->Add(pItem->GetId());
                                            pProperties->Add(nProperty);
                                        }
                                        else if (pSpell->m_nMaxCR > nMaxCR)
                                        {
                                            delete pPowers;
                                            delete pItems;
                                            delete pProperties;
                                            pPowers = new CExoArrayList<int>(0);
                                            pItems = new CExoArrayList<OBJECT_ID>(0);
                                            pProperties = new CExoArrayList<int>(0);
                                            pPowers->Add(nPower);
                                            pItems->Add(pItem->GetId());
                                            pProperties->Add(nProperty);
                                            nMaxCR = pSpell->m_nMaxCR;
                                        }
                                        else if (pSpell->m_nMaxCR == nMaxCR)
                                        {
                                            pPowers->Add(nPower);
                                            pItems->Add(pItem->GetId());
                                            pProperties->Add(nProperty);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    nProperty = pPowers->num;
    if (nProperty > 0)
    {
        nProperty = rand() % nProperty;
        nTalentType = CScriptTalent::TALENT_TYPE_SPELL;
        bFound = TRUE;
        nTalent = (*pPowers)[nProperty];
        oidItem = (*pItems)[nProperty];
        nItemProperty = (*pProperties)[nProperty];
    }
    delete pPowers;
    delete pItems;
    delete pProperties;
    return bFound;
}
// PC 0x005AC370  Xbox 0x001A4D50
BOOL CSWSCreatureStats::GetCreatureTalentRandomFeat(
    int nFilter, int nSelection, int& nTalentType, int& nTalent,
    unsigned char& nClass, int nExclusion, int nExcludedFeat)
{
    int bFound = FALSE;
    CExoArrayList<int>* pTalents = new CExoArrayList<int>(0);
    int nMaxCR = TALENT_INITIAL_MAX_CR;
    unsigned short nIndex = 0;
    EXOLOG("CSWSCreatureStats::GetCreatureTalentRandomFeat: feat index %p", &nIndex);
    while (nIndex < GetNumFeats())
    {
        unsigned short nFeat = m_lstFeats[nIndex];
        CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
        if (pFeat != NULL)
        {
            int nCategory = pFeat->m_nCategory;
            if (CheckPowerSuitability(nCategory, nFilter))
            {
                if (CheckInclusionMatch(CScriptTalent::TALENT_TYPE_FEAT, nFeat, nExclusion) &&
                    nExcludedFeat != nFeat &&
                    GetCreatureHasTalent(CScriptTalent::TALENT_TYPE_FEAT, nFeat))
                {
                    if (nSelection == TALENT_SELECTION_RANDOM)
                    {
                        pTalents->Add(nFeat);
                    }
                    else if (pFeat->m_nMaxCR > nMaxCR)
                    {
                        delete pTalents;
                        pTalents = new CExoArrayList<int>(0);
                        pTalents->Add(nFeat);
                        nMaxCR = pFeat->m_nMaxCR;
                    }
                    else if (pFeat->m_nMaxCR == nMaxCR)
                    {
                        pTalents->Add(nFeat);
                    }
                }
                else
                {
                    nIndex++;
                    continue;
                }
            }
        }
        nIndex++;
    }
    nMaxCR = pTalents->num;
    if (nMaxCR > 0)
    {
        nTalentType = CScriptTalent::TALENT_TYPE_FEAT;
        nTalent = (*pTalents)[rand() % nMaxCR];
        bFound = TRUE;
    }
    delete pTalents;
    return bFound;
}
// Dead code: not in the PC executable
BOOL CSWSCreatureStats::GetSpellMinAbilityMet(unsigned char nMultiClass, unsigned char nSpellLevel)
{
    return FALSE;
}
// PC 0x005AF950  Xbox 0x001A82E0
int CSWSCreatureStats::ValidateLevelUp(CSWLevelStats* pLevelStats)
{
    if (!CanLevelUp())
    {
        return 0;
    }

    if (m_bIsPC)
    {
        CSWSModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
        if (pModule)
        {
            CScriptEvent* pEvent = new CScriptEvent;
            if (pEvent)
            {
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_LEVEL_UP;
                OBJECT_ID oidModule = pModule->m_nId;
                OBJECT_ID oidCreature = m_pCreature->m_nId;
                CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
                pApp->GetServerAIMaster()->AddEventAbsoluteTime(
                    0, 0, oidCreature, oidModule,
                    CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }

    LevelUp(pLevelStats, TRUE);
    UpdateCombatInformation();
    return 1;
}
// PC 0x005AFA30  Xbox 0x001A83C0
int CSWSCreatureStats::GetCreatureTalentRandomPower(
    int nFilter, int nSelection, int& nTalentType, int& nTalent,
    unsigned char& nClass, int nExclusion, int nExcludedPower)
{
    int bFound = FALSE;
    for (int nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
    {
            unsigned char nClassType = GetClass((unsigned char)nClassIndex);
            if (CSWClass::IsJedi((int)nClassType))
            {
                bFound = GetCreatureTalentRandomKnownPower(
                    nFilter, nSelection, nTalentType, nTalent, nClass,
                    nClassIndex, nExclusion, nExcludedPower);
                if (bFound == TRUE)
                {
                    break;
                }
            }
    }
    return bFound;
}
// PC 0x005AC5D0  Xbox 0x001A4F50
int CSWSCreatureStats::GetCreatureTalentRandomKnownPower(
    int nFilter, int nSelection, int& nTalentType, int& nTalent,
    unsigned char& nClass, int nClassIndex, int nExclusion, int nExcludedPower)
{
    unsigned long nSpell = 0;
    CSWSpell* pSpell = NULL;
    BOOL bAdjust = FALSE;
    short nAlignment = 0;
    int nForcePoints = 0;
    CExoArrayList<int>* pTalents = new CExoArrayList<int>(0);
    CExoArrayList<unsigned char>* pClasses = new CExoArrayList<unsigned char>(0);
    BOOL bFound = FALSE;
    for (unsigned char nSpellIndex = 0;
         nSpellIndex < GetNumberKnownSpells((unsigned char)nClassIndex, 0);
         nSpellIndex++)
    {
        nSpell = GetKnownSpell((unsigned char)nClassIndex, 0, nSpellIndex);
        pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
        if (pSpell != NULL)
        {
            bAdjust = m_pCreature->m_bInParty;
            nAlignment = m_nGoodEvilAlignment;
            nForcePoints = pSpell->GetAdjustedForcePoints(nAlignment, bAdjust);
            if (nForcePoints <= GetCurrentForcePoints() &&
                CheckPowerSuitability(nSpell, pSpell, nFilter, nSelection, 0,
                                      nSpellIndex, nClassIndex, nExcludedPower))
            {
                if (nSelection == TALENT_SELECTION_RANDOM)
                {
                    pTalents->Add(nSpell);
                    pClasses->Add((unsigned char)nClassIndex);
                    pSpell->m_sLabel.CStr();
                }
                else if (pSpell->m_nMaxCR > TALENT_INITIAL_MAX_CR)
                {
                    delete pTalents;
                    delete pClasses;
                    pTalents = new CExoArrayList<int>(0);
                    pClasses = new CExoArrayList<unsigned char>(0);
                    pTalents->Add(nSpell);
                    pClasses->Add((unsigned char)nClassIndex);
                    pSpell->m_sLabel.CStr();
                }
                else if (pSpell->m_nMaxCR == TALENT_INITIAL_MAX_CR)
                {
                    pTalents->Add(nSpell);
                    pClasses->Add((unsigned char)nClassIndex);
                    pSpell->m_sLabel.CStr();
                }
            }
        }
    }
    int nTalentCount = pTalents->num;
    if (nTalentCount > 0)
    {
        nSpell = rand() % nTalentCount;
        nTalentType = CScriptTalent::TALENT_TYPE_SPELL;
        bFound = TRUE;
        nTalent = (*pTalents)[nSpell];
        nClass = (*pClasses)[nSpell];
    }
    delete pTalents;
    delete pClasses;
    return bFound;
}

inline int CSWSCreatureStats::GetNumBonusFeats()
{
    return m_lstBonusFeats.num;
}
// PC 0x005AC8F0  Xbox 0x001A5270
BOOL CSWSCreatureStats::CanChooseSpell(unsigned long nSpell, unsigned char nMax,
                                   CExoArrayList<unsigned long>* pList)
{
    unsigned char nClass = m_nNumMultiClasses - 1;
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
// PC 0x005AFAC0  Xbox 0x001A8450
void CSWSCreatureStats::SetForceResistance(char nResistance)
{
    m_nForceResistance = nResistance;
    UpdateCombatInformation();
}
// Dead code: not in the PC executable
BOOL CSWSCreatureStats::GetIsInKnownSpellList(unsigned char nMultiClass, unsigned long nSpell)
{
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    if (pSpell == NULL)
    {
        return FALSE;
    }

    unsigned char nSpellLevel = pSpell->GetSpellLevel(GetClass(nMultiClass));
    if (nSpellLevel == CSWSpell::SPELL_LEVEL_INVALID)
    {
        return FALSE;
    }

    for (int nSpellIndex = 0; nSpellIndex < GetNumberKnownSpells(nMultiClass, nSpellLevel); nSpellIndex++)
    {
        if (GetKnownSpell(nMultiClass, nSpellLevel, nSpellIndex) == nSpell)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x005AFAE0  Xbox 0x001A8470
void CSWSCreatureStats::SetForceResistancePenalty(char nPenalty)
{
    m_nForceResistancePenalty = nPenalty;
    UpdateCombatInformation();
}
BOOL CSWSCreatureStats::FeatRequirementsMet(unsigned short nFeat,  // PC 0x005AFB00  Xbox 0x001A8490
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
        nGrantedLevel > GetLevel(FALSE))
    {
        return FALSE;
    }

    if (pFeat->m_nMinSpellLevel != 0)
    {
        BOOL bSpellLevelMet = FALSE;
        unsigned char i = 0;
        while (!bSpellLevelMet)
        {
            if (i >= m_nNumMultiClasses)
            {
                break;
            }
            unsigned char nClass = GetClass(i);
            CSWClass* pClass = &g_pRules->m_lstClasses[nClass];
            if (pClass->m_bSpellCaster)
            {
                unsigned char nCharisma = m_nCharismaBase;
                unsigned char nSpellLevel = pFeat->m_nMinSpellLevel;
                unsigned short nRace = m_nRace;
                unsigned char nClassLevel = GetClassLevel(i, FALSE);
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

    unsigned char nMinAttackBonus = pFeat->m_nMinAttackBonus;
    if (nMinAttackBonus > GetBaseAttackBonus())
    {
        return FALSE;
    }
    if (pFeat->m_nMinStrength > m_nStrengthBase)
    {
        return FALSE;
    }
    if (pFeat->m_nMinDexterity > m_nDexterityBase)
    {
        return FALSE;
    }
    if (pFeat->m_nMinIntelligence > m_nIntelligenceBase)
    {
        return FALSE;
    }
    if (pFeat->m_nMinWisdom > m_nWisdomBase)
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

inline unsigned char CSWSCreatureStats::GetGender()
{
    return m_nGender;
}

inline unsigned char CSWSCreatureStats::GetPhenotype()
{
    return m_nPhenotype;
}

inline unsigned char CSWSCreatureStats::GetAppearanceHead()
{
    return m_nAppearanceHead;
}

inline unsigned char CSWSCreatureStats::GetDuplicatingHead()
{
    return m_nDuplicatingHead;
}

inline int CSWSCreatureStats::GetUseBackupHead()
{
    return m_bUseBackupHead;
}

inline unsigned char CSWSCreatureStats::GetTail()
{
    return m_nTail;
}

inline unsigned char CSWSCreatureStats::GetWings()
{
    return m_nWings;
}

inline unsigned char CSWSCreatureStats::GetSkinColor()
{
    return m_nSkinColor;
}

inline unsigned char CSWSCreatureStats::GetHairColor()
{
    return m_nHairColor;
}

inline unsigned char CSWSCreatureStats::GetTattoo1Color()
{
    return m_nTattoo1Color;
}

inline unsigned char CSWSCreatureStats::GetTattoo2Color()
{
    return m_nTattoo2Color;
}
// PC 0x005AFCE0  Xbox 0x001A8670
int CSWSCreatureStats::ReadStatsFromGff(CResGFF* pRes, CResStruct* pStruct,
                                     CSWSCreatureAppearanceInfo* pAppearance)
{
    int bSuccess;
    CExoLocString lsName;
    lsName = pRes->ReadFieldCExoLocString(pStruct, "FirstName", bSuccess,
                                         CExoLocString());
    m_lsFirstName = lsName;
    lsName = pRes->ReadFieldCExoLocString(pStruct, "LastName", bSuccess,
                                         CExoLocString());
    m_lsLastName = lsName;
    m_lsDescription = pRes->ReadFieldCExoLocString(pStruct, "Description",
                                                 bSuccess, m_lsDescription);
    m_bIsPC = pRes->ReadFieldBYTE(pStruct, "IsPC", bSuccess, GetIsPC());
    GetCreature()->SetTag(pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess,
                                                m_pCreature->m_sTag));
    m_cConversation = pRes->ReadFieldCResRef(pStruct, "Conversation", bSuccess,
                                           CResRef(m_cConversation));
    BOOL bInterruptable = m_bInterruptable;
    bInterruptable = pRes->ReadFieldBYTE(pStruct, "Interruptable", bSuccess,
                                        bInterruptable);
    m_bInterruptable = bInterruptable;
    int nAge = m_nAge;
    nAge = pRes->ReadFieldINT(pStruct, "Age", bSuccess, nAge);
    m_nAge = nAge;
    unsigned char nGender = m_nGender;
    nGender = pRes->ReadFieldBYTE(pStruct, "Gender", bSuccess, nGender);
    m_nGender = nGender > GENDER_NONE ? GENDER_NONE : nGender;
    unsigned char nStartingPackage = m_nStartingPackage;
    nStartingPackage = pRes->ReadFieldBYTE(pStruct, "StartingPackage",
                                           bSuccess, nStartingPackage);
    m_nStartingPackage = nStartingPackage;
    unsigned short nRace = m_nRace;
    nRace = pRes->ReadFieldBYTE(pStruct, "Race", bSuccess, nRace);
    if (nRace >= g_pRules->m_nNumRaces)
        return LOAD_STATS_INVALID_RACE;
    m_nRace = nRace;
    m_sSubrace = pRes->ReadFieldCExoString(pStruct, "Subrace", bSuccess, m_sSubrace);
    unsigned char nSubraceIndex = m_nSubraceIndex;
    nSubraceIndex = pRes->ReadFieldBYTE(pStruct, "SubraceIndex", bSuccess,
                                       nSubraceIndex);
    m_nSubraceIndex = nSubraceIndex;
    m_sDeity = pRes->ReadFieldCExoString(pStruct, "Deity", bSuccess, m_sDeity);
    unsigned char nStrength = m_nStrengthBase;
    nStrength = pRes->ReadFieldBYTE(pStruct, "Str", bSuccess, nStrength);
    SetSTRBase(nStrength);
    unsigned char nDexterity = m_nDexterityBase;
    nDexterity = pRes->ReadFieldBYTE(pStruct, "Dex", bSuccess, nDexterity);
    SetDEXBase(nDexterity);
    unsigned char nIntelligence = m_nIntelligenceBase;
    nIntelligence = pRes->ReadFieldBYTE(pStruct, "Int", bSuccess, nIntelligence);
    SetINTBase(nIntelligence);
    unsigned char nWisdom = m_nWisdomBase;
    nWisdom = pRes->ReadFieldBYTE(pStruct, "Wis", bSuccess, nWisdom);
    SetWISBase(nWisdom);
    unsigned char nConstitution = m_nConstitutionBase;
    nConstitution = pRes->ReadFieldBYTE(pStruct, "Con", bSuccess, nConstitution);
    SetCONBase(nConstitution, FALSE);
    unsigned char nCharisma = m_nCharismaBase;
    nCharisma = pRes->ReadFieldBYTE(pStruct, "Cha", bSuccess, nCharisma);
    SetCHABase(nCharisma);
    m_nACNaturalBase = pRes->ReadFieldBYTE(pStruct, "NaturalAC", bSuccess,
                                         m_nACNaturalBase);
    GetCreature()->m_nSoundSetFile = pRes->ReadFieldWORD(pStruct, "SoundSetFile",
        bSuccess, GetCreature()->GetSoundSetFile());
    if (!GetCreature()->m_bInParty)
        GetCreature()->SetGold(pRes->ReadFieldDWORD(pStruct, "Gold", bSuccess,
                                                 GetCreature()->GetGold()));
    BOOL bInvulnerable = pRes->ReadFieldBYTE(pStruct, "Invulnerable", bSuccess,
                                           GetCreature()->GetPlotObject());
    if (!bSuccess)
        bInvulnerable = pRes->ReadFieldBYTE(pStruct, "Plot", bSuccess,
                                           GetCreature()->GetPlotObject());
    GetCreature()->m_bPlotObject = bInvulnerable;
    BOOL bMin1HP = pRes->ReadFieldBYTE(pStruct, "Min1HP", bSuccess,
                                      GetCreature()->GetMin1HP());
    GetCreature()->m_bMin1HP = bMin1HP;
    BOOL bPartyInteract = pRes->ReadFieldBYTE(pStruct, "PartyInteract", bSuccess,
                                             GetCreature()->GetPartyInteract());
    GetCreature()->m_bPartyInteract = bPartyInteract;
    BOOL bReorienting = !pRes->ReadFieldBYTE(pStruct, "NotReorienting", bSuccess,
                                            !GetCreature()->m_bDialogFaceSpeaker);
    GetCreature()->m_bDialogFaceSpeaker = bReorienting;
    BOOL bDisarmable = pRes->ReadFieldBYTE(pStruct, "Disarmable", bSuccess,
                                          GetCreature()->GetDisarmable());
    GetCreature()->m_nDisarmable = bDisarmable;
    SetExperience(pRes->ReadFieldDWORD(pStruct, "Experience", bSuccess,
                                      GetExperience()), FALSE);
    unsigned short nPortraitId = pRes->ReadFieldWORD(pStruct, "PortraitId",
        bSuccess, CSWSObject::PORTRAIT_ID_INVALID);
    if (nPortraitId >= CSWSObject::PORTRAIT_ID_RESREF_FIRST)
    {
        GetCreature()->SetPortraitId(nPortraitId);
        SetPortrait(pRes->ReadFieldCResRef(pStruct, "Portrait", bSuccess,
                                           GetPortrait()));
        GetPortrait().GetResRefStr();
    }
    else
        GetCreature()->SetPortraitId(nPortraitId);
    short nGoodEvil = m_nGoodEvilAlignment;
    nGoodEvil = pRes->ReadFieldBYTE(pStruct, "GoodEvil", bSuccess, nGoodEvil);
    m_nGoodEvilAlignment = min(100, max(0, nGoodEvil));
    unsigned char nSkinColor = m_nSkinColor;
    m_nSkinColor = pRes->ReadFieldBYTE(pStruct, "Color_Skin", bSuccess, nSkinColor);
    unsigned char nHairColor = m_nHairColor;
    m_nHairColor = pRes->ReadFieldBYTE(pStruct, "Color_Hair", bSuccess, nHairColor);
    unsigned char nTattoo1Color = m_nTattoo1Color;
    m_nTattoo1Color = pRes->ReadFieldBYTE(pStruct, "Color_Tattoo1", bSuccess,
                                        nTattoo1Color);
    unsigned char nTattoo2Color = m_nTattoo2Color;
    m_nTattoo2Color = pRes->ReadFieldBYTE(pStruct, "Color_Tattoo2", bSuccess,
                                        nTattoo2Color);
    m_nPhenotype = pRes->ReadFieldINT(pStruct, "Phenotype", bSuccess, m_nPhenotype);
    m_nAppearance = pRes->ReadFieldWORD(pStruct, "Appearance_Type", bSuccess,
                                       GetAppearanceType());
    unsigned char nAppearanceHead = m_nAppearanceHead;
    m_nAppearanceHead = pRes->ReadFieldBYTE(pStruct, "Appearance_Head", bSuccess,
                                           nAppearanceHead);
    m_nAppearanceHead = (m_nAppearanceHead == 0) ? 1 : m_nAppearanceHead;
    unsigned char nDuplicatingHead = m_nDuplicatingHead;
    m_nDuplicatingHead = pRes->ReadFieldBYTE(pStruct, "DuplicatingHead", bSuccess,
                                            nDuplicatingHead);
    BOOL bUseBackupHead = m_bUseBackupHead;
    m_bUseBackupHead = pRes->ReadFieldBYTE(pStruct, "UseBackupHead", bSuccess,
                                          bUseBackupHead);
    m_nTail = 0;
    m_nWings = 0;
    int nFactionId = m_nFactionId;
    m_nFactionId = pRes->ReadFieldWORD(pStruct, "FactionID", bSuccess, nFactionId);
    m_fChallengeRating = pRes->ReadFieldFLOAT(pStruct, "ChallengeRating",
                                             bSuccess, GetChallengeRating());
    m_nAIState = pRes->ReadFieldINT(pStruct, "AIState", bSuccess, m_nAIState);
    unsigned char nBodyBag = GetCreature()->m_nBodyBag;
    GetCreature()->m_nBodyBag = pRes->ReadFieldBYTE(pStruct, "BodyBag", bSuccess,
                                                nBodyBag);
    if (GetIsPC())
    {
        float fRange;
        g_pRules->Get2DArrays()->GetRanges()->GetFLOATEntry(
            PERCEPTION_RANGE_PC, "PrimaryRange", &fRange);
        GetCreature()->m_fPrimaryRange = fRange;
        g_pRules->Get2DArrays()->GetRanges()->GetFLOATEntry(
            PERCEPTION_RANGE_PC, "SecondaryRange", &fRange);
        GetCreature()->m_fSecondaryRange = fRange;
    }
    else
    {
        float fRange;
        int nPerceptionRange = pRes->ReadFieldBYTE(pStruct, "PerceptionRange",
            bSuccess, PERCEPTION_RANGE_DEFAULT);
        if (nPerceptionRange == PERCEPTION_RANGE_PC)
            return LOAD_STATS_INVALID_PERCEPTION;
        if (nPerceptionRange == PERCEPTION_RANGE_DEFAULT)
        {
            int nPerceptionDist;
            if (!g_pRules->Get2DArrays()->m_pAppearance->GetINTEntry(
                    GetAppearanceType(), "PERCEPTIONDIST", &nPerceptionDist))
                return LOAD_STATS_INVALID_PERCEPTION;
            if (!g_pRules->Get2DArrays()->GetRanges()->GetFLOATEntry(
                    nPerceptionDist, "PrimaryRange", &fRange))
                return LOAD_STATS_INVALID_PERCEPTION;
            GetCreature()->m_fPrimaryRange = fRange;
            if (!g_pRules->Get2DArrays()->GetRanges()->GetFLOATEntry(
                    nPerceptionDist, "SecondaryRange", &fRange))
                return LOAD_STATS_INVALID_PERCEPTION;
            GetCreature()->m_fSecondaryRange = fRange;
        }
        else
        {
            if (!g_pRules->Get2DArrays()->GetRanges()->GetFLOATEntry(
                    nPerceptionRange, "PrimaryRange", &fRange))
                return LOAD_STATS_INVALID_PERCEPTION;
            GetCreature()->m_fPrimaryRange = fRange;
            if (!g_pRules->Get2DArrays()->GetRanges()->GetFLOATEntry(
                    nPerceptionRange, "SecondaryRange", &fRange))
                return LOAD_STATS_INVALID_PERCEPTION;
            GetCreature()->m_fSecondaryRange = fRange;
        }
    }
    CResList lClassList;
    if (pRes->GetList(&lClassList, pStruct, "ClassList"))
    {
        CResStruct cClassStruct;
        CResList lSpellsPerDayList;
        if (pRes->GetListCount(&lClassList) == 0)
            return LOAD_STATS_EMPTY_CLASS_LIST;
        m_nNumMultiClasses = pRes->GetListCount(&lClassList);
        if (m_nNumMultiClasses > MAX_CLASSES)
            m_nNumMultiClasses = MAX_CLASSES;
        for (unsigned char nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
        {
            if (pRes->GetListElement(&cClassStruct, &lClassList, nClassIndex))
            {
                int nClass = pRes->ReadFieldINT(&cClassStruct, "Class", bSuccess,
                                               GetClass(nClassIndex));
                if (bSuccess == TRUE && nClass != -1)
                {
                    if (nClass >= g_pRules->m_nNumClasses)
                        return LOAD_STATS_INVALID_CLASS;
                    SetClass(nClassIndex, nClass);
                }
                if (GetClass(nClassIndex) != CSWClass::CCLASS_INVALID)
                {
                    SetClassLevel(nClassIndex, pRes->ReadFieldSHORT(&cClassStruct,
                        "ClassLevel", bSuccess, GetClassLevel(nClassIndex, FALSE)));
                    m_ClassInfo[nClassIndex].m_nNegativeLevels = 0;
                    if (CSWClass::IsJedi(GetClass(nClassIndex)) &&
                        pRes->GetList(&lSpellsPerDayList, &cClassStruct,
                                      "SpellsPerDayList") == TRUE)
                    {
                        CResStruct cSpellsPerDayStruct;
                        for (unsigned char nSpellLevel = 0;
                             nSpellLevel < pRes->GetListCount(&lSpellsPerDayList);
                             nSpellLevel++)
                        {
                            pRes->GetListElement(&cSpellsPerDayStruct,
                                &lSpellsPerDayList, nSpellLevel);
                            unsigned char nSpells = pRes->ReadFieldBYTE(
                                &cSpellsPerDayStruct, "NumSpellsLeft", bSuccess, 0);
                            if (nSpellLevel < CSWSCreatureStats_ClassInfo::NUM_SPELL_LEVELS)
                            {
                                m_ClassInfo[nClassIndex].m_nSpellsPerDayLeft[nSpellLevel] = nSpells;
                                m_ClassInfo[nClassIndex].m_nMaxSpellsPerDayLeft[nSpellLevel] = nSpells;
                            }
                        }
                    }
                }
            }
        }

        if (m_nNumMultiClasses > 2 && GetClass(2) == CSWClass::CCLASS_INVALID)
            m_nNumMultiClasses = 2;
        if (m_nNumMultiClasses > 1 && GetClass(1) == CSWClass::CCLASS_INVALID)
            m_nNumMultiClasses = 1;
    }
    else if (GetClassLevel(0, FALSE) == 0)
        return LOAD_STATS_MISSING_CLASS;
    if ((m_nNumMultiClasses > 1 && GetClass(0) == GetClass(1)) ||
        (m_nNumMultiClasses > 2 && (GetClass(0) == GetClass(2) ||
                              GetClass(1) == GetClass(2))))
        return LOAD_STATS_INVALID_CLASS;
    m_nWillSaveBonus = pRes->ReadFieldSHORT(pStruct, "willbonus", bSuccess,
                                          m_nWillSaveBonus);
    m_nFortSaveBonus = pRes->ReadFieldSHORT(pStruct, "fortbonus", bSuccess,
                                          m_nFortSaveBonus);
    m_nReflexSaveBonus = pRes->ReadFieldSHORT(pStruct, "refbonus", bSuccess,
                                            m_nReflexSaveBonus);
    CResList lLevelList, lKnownList, lSkillList, lFeatList;
    if (GetIsPC())
    {
        CResStruct cLevelStruct;
        pRes->GetList(&lLevelList, pStruct, "LvlStatList");
        for (unsigned char nLevel = 0; nLevel < GetLevel(FALSE); nLevel++)
        {
            CSWLevelStats* pLevelStats;
            if (nLevel > 0)
            {
                pLevelStats = new CSWLevelStats;
                m_lstLevelStats.Add(pLevelStats);
            }
            else
                pLevelStats = GetLevelStats(nLevel);
            if (pRes->GetListElement(&cLevelStruct, &lLevelList, nLevel))
            {
                pLevelStats->m_nAbilityIncrease = pRes->ReadFieldBYTE(&cLevelStruct,
                    "LvlStatAbility", bSuccess, pLevelStats->GetAbilityIncrease());
                pLevelStats->m_nHitDie = pRes->ReadFieldBYTE(&cLevelStruct,
                    "LvlStatHitDie", bSuccess, pLevelStats->GetHitDie());
                pLevelStats->m_nForceDie = pRes->ReadFieldBYTE(&cLevelStruct,
                    "LvlStatForce", bSuccess, pLevelStats->GetForceDie());
                pLevelStats->m_nClass = pRes->ReadFieldBYTE(&cLevelStruct,
                    "LvlStatClass", bSuccess, pLevelStats->GetClass());
                for (unsigned char nSpellLevel = 0; nSpellLevel < 1; nSpellLevel++)
                {
                    CExoString sKnownList;
                    sKnownList.Format("%s%d", "KnownList", nSpellLevel);
                    if (pRes->GetList(&lKnownList, &cLevelStruct, (char*)sKnownList.CStr()))
                    {
                        CResStruct cSpellStruct;
                        for (unsigned short nSpell = 0;
                             nSpell < pRes->GetListCount(&lKnownList); nSpell++)
                        {
                            if (pRes->GetListElement(&cSpellStruct, &lKnownList, nSpell))
                            {
                                int nSpellId = pRes->ReadFieldWORD(&cSpellStruct,
                                    "Spell", bSuccess, (unsigned short)CSWSpell::SPELL_INVALID);
                                if (nSpellId != CSWSpell::SPELL_INVALID)
                                    pLevelStats->m_pAddedKnownSpellList[nSpellLevel].Add(nSpellId);
                            }
                        }
                    }
                    sKnownList.Format("%s%d", "KnownRemoveList", nSpellLevel);
                    if (pRes->GetList(&lKnownList, &cLevelStruct, (char*)sKnownList.CStr()))
                    {
                        CResStruct cSpellStruct;
                        for (unsigned short nSpell = 0;
                             nSpell < pRes->GetListCount(&lKnownList); nSpell++)
                        {
                            if (pRes->GetListElement(&cSpellStruct, &lKnownList, nSpell))
                            {
                                int nSpellId = pRes->ReadFieldWORD(&cSpellStruct,
                                    "Spell", bSuccess, (unsigned short)CSWSpell::SPELL_INVALID);
                                if (nSpellId != CSWSpell::SPELL_INVALID)
                                    pLevelStats->m_pRemovedKnownSpellList[nSpellLevel].Add(nSpellId);
                            }
                        }
                    }
                }
                pLevelStats->m_nSkillPoints = pRes->ReadFieldWORD(&cLevelStruct,
                    "SkillPoints", bSuccess, GetSkillPoints());
                if (pRes->GetList(&lSkillList, &cLevelStruct, "SkillList"))
                {
                    CResStruct cLevelSkillStruct;
                    memset(m_pSkillRanks, 0, CSWSkill::NUM_SKILLS);
                    for (unsigned short nSkill = 0; nSkill < CSWSkill::NUM_SKILLS; nSkill++)
                    {
                        if (pRes->GetListElement(&cLevelSkillStruct, &lSkillList, nSkill))
                            pLevelStats->SetSkillRankChange(nSkill,
                                pRes->ReadFieldBYTE(&cLevelSkillStruct, "Rank", bSuccess,
                                    pLevelStats->GetSkillRankChange(nSkill)));
                    }
                }
                if (pRes->GetList(&lFeatList, &cLevelStruct, "FeatList"))
                {
                    CResStruct cFeatStruct;
                    unsigned short nCount = pRes->GetListCount(&lFeatList);
                    for (unsigned short nFeat = 0; nFeat < nCount; nFeat++)
                    {
                        if (pRes->GetListElement(&cFeatStruct, &lFeatList, nFeat))
                        {
                            unsigned short nFeatId = pRes->ReadFieldWORD(
                                &cFeatStruct, "Feat", bSuccess, 0);
                            if (bSuccess)
                                pLevelStats->AddFeat(nFeatId);
                        }
                    }
                }
            }
        }
    }
    short nHitPoints = GetCreature()->m_nMaxHitPoints;
    nHitPoints = pRes->ReadFieldSHORT(pStruct, "HitPoints", bSuccess, nHitPoints);
    GetCreature()->m_nMaxHitPoints = nHitPoints;
    short nForcePoints = GetCreature()->GetStats()->m_nForcePoints;
    nForcePoints = pRes->ReadFieldSHORT(pStruct, "ForcePoints", bSuccess, nForcePoints);
    CSWSCreatureStats* pStats = GetCreature()->m_pStats;
    pStats->m_nForcePoints = nForcePoints;
    short nCurrentHitPoints = GetCreature()->m_nMaxHitPoints;
    nCurrentHitPoints = pRes->ReadFieldSHORT(pStruct, "CurrentHitPoints", bSuccess,
                                             nCurrentHitPoints);
    int nDefaultForce = GetCreature()->GetStats()->m_nForcePoints;
    short nCurrentForce = pRes->ReadFieldSHORT(pStruct, "CurrentForce", bSuccess, nDefaultForce);
    if (GetIsPC())
    {
        short nBaseHitPoints = GetCreature()->m_nMaxHitPoints;
        nCurrentHitPoints += GetCreature()->GetMaxHitPoints(TRUE) - nBaseHitPoints;
        GetCreature()->SetCurrentHitPoints(nCurrentHitPoints);
        short nBaseForcePoints = GetCreature()->GetStats()->m_nForcePoints;
        nCurrentForce += GetCreature()->GetMaxForcePoints() - nBaseForcePoints;
        m_nCurrentForcePoints = nCurrentForce;
    }
    else
    {
        if (nCurrentHitPoints + GetCONMod() * GetLevel(FALSE) < GetLevel(FALSE))
            GetCreature()->SetCurrentHitPoints(GetLevel(FALSE));
        else
            GetCreature()->SetCurrentHitPoints(nCurrentHitPoints + GetCONMod() * GetLevel(FALSE));
        char nWIS = GetWISMod();
        char nCHA = GetCHAMod();
        int nForce = nCurrentForce;
        if (nForce + (nWIS + nCHA) * GetLevel(FALSE) < GetLevel(FALSE))
        {
            pStats = GetCreature()->GetStats();
            nDefaultForce = GetLevel(FALSE);
            pStats->m_nCurrentForcePoints = nDefaultForce;
        }
        else
        {
            pStats = GetCreature()->GetStats();
            nDefaultForce = nForce + (GetWISMod() + GetCHAMod()) * GetLevel(FALSE);
            pStats->m_nCurrentForcePoints = nDefaultForce;
        }
        if (nCurrentHitPoints < nHitPoints)
        {
            if (nHitPoints + GetCONMod() * GetLevel(FALSE) <= GetLevel(FALSE))
                GetCreature()->SetCurrentHitPoints(nCurrentHitPoints -
                                                 nHitPoints + GetLevel(FALSE));
            else
                GetCreature()->SetCurrentHitPoints(nCurrentHitPoints +
                                                 GetCONMod() * GetLevel(FALSE));
        }
        else
        {
            if (nHitPoints + GetCONMod() * GetLevel(FALSE) <= GetLevel(FALSE))
                GetCreature()->SetCurrentHitPoints(GetLevel(FALSE));
            else
                GetCreature()->SetCurrentHitPoints(nCurrentHitPoints +
                                                 GetCONMod() * GetLevel(FALSE));
        }
        m_nCurrentForcePoints =
            (nForce + GetForcePointAbilityMod() * GetLevel(FALSE) < GetLevel(FALSE)) ? GetLevel(FALSE) :
            nForce + GetForcePointAbilityMod() * GetLevel(FALSE);
        if (nCurrentForce < nForcePoints)
        {
            int nFP = nForcePoints;
            if (nFP + GetForcePointAbilityMod() * GetLevel(FALSE) <= GetLevel(FALSE))
            {
                nFP = nForce - nFP + GetLevel(FALSE);
                m_nCurrentForcePoints = nFP;
            }
            else
            {
                nFP = nForce + GetForcePointAbilityMod() * GetLevel(FALSE);
                m_nCurrentForcePoints = nFP;
            }
        }
        else
        {
            m_nCurrentForcePoints =
                (nForcePoints + GetForcePointAbilityMod() * GetLevel(FALSE) <= GetLevel(FALSE)) ? GetLevel(FALSE) :
                nForce + GetForcePointAbilityMod() * GetLevel(FALSE);
        }
    }
    short nOldMaxHitPoints = GetCreature()->GetMaxHitPoints(TRUE);
    short nOldMaxForcePoints = GetCreature()->GetMaxForcePoints();
    if (pRes->GetList(&lFeatList, pStruct, "FeatList"))
    {
        CResStruct cFeatStruct;
        unsigned short nCount = pRes->GetListCount(&lFeatList);
        for (unsigned short nFeat = 0; nFeat < nCount; nFeat++)
        {
            if (pRes->GetListElement(&cFeatStruct, &lFeatList, nFeat))
            {
                unsigned short nFeatId = pRes->ReadFieldWORD(&cFeatStruct,
                    "Feat", bSuccess, 0);
                if (bSuccess)
                    AddFeat(nFeatId);
            }
        }
    }
    short nMaxHitPoints = GetCreature()->GetMaxHitPoints(TRUE);
    short nMaxForcePoints = GetCreature()->GetMaxForcePoints();
    if (nOldMaxHitPoints != nMaxHitPoints)
        GetCreature()->SetCurrentHitPoints(nMaxHitPoints - nOldMaxHitPoints +
                                         GetCreature()->GetCurrentHitPoints(TRUE));
    if (nOldMaxForcePoints != nMaxForcePoints)
        m_nCurrentForcePoints += nMaxForcePoints - nOldMaxForcePoints;
    CResList lPerceptionList;
    if (pRes->GetList(&lPerceptionList, pStruct, "PerceptionList"))
    {
        CResStruct cPerceptionStruct;
        int nCount = pRes->GetListCount(&lPerceptionList);
        for (int nPerception = 0; nPerception < nCount; nPerception++)
        {
            if (pRes->GetListElement(&cPerceptionStruct, &lPerceptionList, nPerception))
            {
                OBJECT_ID oidObject = pRes->ReadFieldDWORD(&cPerceptionStruct,
                    "ObjectId", bSuccess, 0);
                unsigned char nData = pRes->ReadFieldBYTE(&cPerceptionStruct,
                    "PerceptionData", bSuccess, 0);
                GetCreature()->AddToVisibleList(oidObject,
                    (nData & PERCEPTION_DATA_SEEN) != 0,
                    (nData & PERCEPTION_DATA_HEARD) != 0,
                    (nData & PERCEPTION_DATA_INAUDIBLE) != 0,
                    (nData & PERCEPTION_DATA_VANISHED) != 0);
            }
        }
    }
    CResStruct cCombatRoundStruct;
    if (pRes->GetStructFromStruct(&cCombatRoundStruct, pStruct, "CombatRoundData") == TRUE)
        GetCreature()->GetCombatRound()->LoadCombatRound(pRes, &cCombatRoundStruct);
    pAppearance->m_nAppearance = GetAppearanceType();
    pAppearance->m_nAppearancePart1 = GetGender();
    pAppearance->m_nAppearancePart0 = GetPhenotype();
    pAppearance->m_nAppearancePart6 = GetAppearanceHead();
    pAppearance->m_nAppearanceHead = GetDuplicatingHead();
    pAppearance->m_bUseBackupHead = GetUseBackupHead();
    pAppearance->m_nAppearancePart7 = GetTail();
    pAppearance->m_nAppearancePart8 = GetWings();
    pAppearance->m_nAppearancePart2 = GetSkinColor();
    pAppearance->m_nAppearancePart3 = GetHairColor();
    pAppearance->m_nAppearancePart4 = GetTattoo1Color();
    pAppearance->m_nAppearancePart5 = GetTattoo2Color();
    m_nSkillPoints = pRes->ReadFieldWORD(pStruct, "SkillPoints", bSuccess, GetSkillPoints());
    if (pRes->GetList(&lSkillList, pStruct, "SkillList"))
    {
        CResStruct cSkillStruct;
        memset(m_pSkillRanks, 0, CSWSkill::NUM_SKILLS);
        for (unsigned char nSkill = 0; nSkill < CSWSkill::NUM_SKILLS; nSkill++)
        {
            if (pRes->GetListElement(&cSkillStruct, &lSkillList, nSkill))
            {
                char nRank = pRes->ReadFieldBYTE(&cSkillStruct, "Rank", bSuccess,
                                                GetSkillRank(nSkill, NULL, FALSE));
                if (nSkill < g_pRules->m_nNumSkills)
                    m_pSkillRanks[nSkill] = nRank;
            }
        }
    }
    SetMovementRate(pRes->ReadFieldBYTE(pStruct, "MovementRate", bSuccess,
                                       GetMovementRate()));
    if (!bSuccess)
        SetMovementRate(pRes->ReadFieldINT(pStruct, "WalkRate", bSuccess,
                                          GetMovementRate()));
    CResList lSpecialAbilityList;
    CResStruct cSpecialAbilityStruct;
    if (pRes->GetList(&lSpecialAbilityList, pStruct, "SpecAbilityList") &&
        (unsigned char)pRes->GetListCount(&lSpecialAbilityList) != 0)
    {
        unsigned char nCount = pRes->GetListCount(&lSpecialAbilityList);
        if (nCount > 0)
        {
            for (int nAbility = 0; nAbility < nCount; nAbility++)
            {
                if (pRes->GetListElement(&cSpecialAbilityStruct, &lSpecialAbilityList, nAbility))
                {
                    int nSpell = pRes->ReadFieldWORD(&cSpecialAbilityStruct,
                        "Spell", bSuccess, 0);
                    int nFlags = pRes->ReadFieldBYTE(&cSpecialAbilityStruct,
                        "SpellFlags", bSuccess, 0);
                    int nLevel = pRes->ReadFieldBYTE(&cSpecialAbilityStruct,
                        "SpellCasterLevel", bSuccess, 0);
                    AddSpellLikeAbilityToList(nSpell, nFlags, nLevel);
                }
            }
        }
    }
    CCombatInformation* pCombatInformation = m_pCombatInformation;
    pCombatInformation->LoadData(pRes, pStruct);
    return 0;
}
// Dead code: not in the PC executable
void CSWSCreatureStats::SetTag(const CExoString& sTag)
{
    m_pCreature->SetTag(sTag);
}
// Dead code: not in the PC executable
CExoString& CSWSCreatureStats::GetTag()
{
    return m_pCreature->GetTag();
}
// PC 0x005B1B90  Xbox 0x001AA560
void CSWSCreatureStats::SaveStats(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldCExoLocString(pStruct, m_lsFirstName, "FirstName");
    pRes->WriteFieldCExoLocString(pStruct, m_lsLastName, "LastName");
    pRes->WriteFieldCExoLocString(pStruct, m_lsDescription, "Description");
    pRes->WriteFieldBYTE(pStruct, GetIsPC(), "IsPC");
    pRes->WriteFieldCExoString(pStruct, m_pCreature->m_sTag, "Tag");
    CResRef cConversation(m_cConversation);
    pRes->WriteFieldCResRef(pStruct, cConversation, "Conversation");
    BOOL bInterruptable = m_bInterruptable;
    pRes->WriteFieldBYTE(pStruct, bInterruptable, "Interruptable");
    int nAge = m_nAge;
    pRes->WriteFieldINT(pStruct, nAge, "Age");
    unsigned char nGender = m_nGender;
    pRes->WriteFieldBYTE(pStruct, nGender, "Gender");
    unsigned short nRace = m_nRace;
    pRes->WriteFieldBYTE(pStruct, nRace, "Race");
    pRes->WriteFieldCExoString(pStruct, m_sSubrace, "Subrace");
    unsigned char nSubraceIndex = m_nSubraceIndex;
    pRes->WriteFieldBYTE(pStruct, nSubraceIndex, "SubraceIndex");
    unsigned char nStartingPackage = m_nStartingPackage;
    pRes->WriteFieldBYTE(pStruct, nStartingPackage, "StartingPackage");
    pRes->WriteFieldCExoString(pStruct, m_sDeity, "Deity");
    pRes->WriteFieldBYTE(pStruct, GetNumClasses() - 1, "MClassLevUpIn");
    char nWillSaveBonus = m_nWillSaveBonus;
    pRes->WriteFieldSHORT(pStruct, nWillSaveBonus, "willbonus");
    char nFortSaveBonus = m_nFortSaveBonus;
    pRes->WriteFieldSHORT(pStruct, nFortSaveBonus, "fortbonus");
    char nReflexSaveBonus = m_nReflexSaveBonus;
    pRes->WriteFieldSHORT(pStruct, nReflexSaveBonus, "refbonus");
    pRes->WriteFieldDWORD(pStruct, m_pCreature->GetGold(), "Gold");
    pRes->WriteFieldCHAR(pStruct, GetReflexSavingThrow(FALSE), "RefSaveThrow");
    pRes->WriteFieldCHAR(pStruct, GetWillSavingThrow(FALSE), "WillSaveThrow");
    pRes->WriteFieldCHAR(pStruct, GetFortSavingThrow(FALSE), "FortSaveThrow");
    pRes->WriteFieldSHORT(pStruct, m_pCreature->GetArmorClass(), "ArmorClass");
    unsigned char nStrength = m_nStrengthBase;
    pRes->WriteFieldBYTE(pStruct, nStrength, "Str");
    unsigned char nDexterity = m_nDexterityBase;
    pRes->WriteFieldBYTE(pStruct, nDexterity, "Dex");
    unsigned char nIntelligence = m_nIntelligenceBase;
    pRes->WriteFieldBYTE(pStruct, nIntelligence, "Int");
    unsigned char nWisdom = m_nWisdomBase;
    pRes->WriteFieldBYTE(pStruct, nWisdom, "Wis");
    unsigned char nConstitution = m_nConstitutionBase;
    pRes->WriteFieldBYTE(pStruct, nConstitution, "Con");
    unsigned char nCharisma = m_nCharismaBase;
    pRes->WriteFieldBYTE(pStruct, nCharisma, "Cha");
    pRes->WriteFieldBYTE(pStruct, m_nACNaturalBase, "NaturalAC");
    unsigned short nSoundSetFile = GetCreature()->m_nSoundSetFile;
    pRes->WriteFieldWORD(pStruct, nSoundSetFile, "SoundSetFile");
    pRes->WriteFieldBYTE(pStruct, GetCreature()->GetPlotObject(), "Plot");
    BOOL bDisarmable = GetCreature()->m_nDisarmable;
    pRes->WriteFieldBYTE(pStruct, bDisarmable, "Disarmable");
    pRes->WriteFieldBYTE(pStruct, GetCreature()->GetMin1HP(), "Min1HP");
    BOOL bPartyInteract = GetCreature()->m_bPartyInteract;
    pRes->WriteFieldBYTE(pStruct, bPartyInteract, "PartyInteract");
    BOOL bReorienting = GetCreature()->m_bDialogFaceSpeaker;
    pRes->WriteFieldBYTE(pStruct, !bReorienting, "NotReorienting");
    unsigned char nBodyBag = GetCreature()->m_nBodyBag;
    pRes->WriteFieldBYTE(pStruct, nBodyBag, "BodyBag");
    short nBaseHitPoints = GetCreature()->CSWSObject::GetMaxHitPoints(1);
    pRes->WriteFieldSHORT(pStruct, nBaseHitPoints, "HitPoints");
    short nCurrentHitPoints = GetCreature()->GetCurrentHitPoints(TRUE) -
        (GetCreature()->GetMaxHitPoints(TRUE) - GetCreature()->CSWSObject::GetMaxHitPoints(1));
    pRes->WriteFieldSHORT(pStruct, nCurrentHitPoints, "CurrentHitPoints");
    pRes->WriteFieldSHORT(pStruct, m_pCreature->GetMaxHitPoints(TRUE), "MaxHitPoints");
    pRes->WriteFieldSHORT(pStruct, m_pCreature->GetCurrentHitPoints(TRUE), "PregameCurrent");
    short nBaseForcePoints = GetCreature()->GetStats()->m_nForcePoints;
    pRes->WriteFieldSHORT(pStruct, nBaseForcePoints, "ForcePoints");
    CSWSCreatureStats* pStats = GetCreature()->GetStats();
    unsigned short nForcePoints = GetCreature()->GetStats()->m_nForcePoints;
    short nMaxForcePoints = m_pCreature->GetMaxForcePoints();
    unsigned short nCurrentForcePoints = nForcePoints + pStats->m_nCurrentForcePoints;
    pRes->WriteFieldSHORT(pStruct, nCurrentForcePoints - nMaxForcePoints, "CurrentForce");
    pRes->WriteFieldSHORT(pStruct, m_pCreature->GetMaxForcePoints(), "MaxForcePoints");
    pRes->WriteFieldDWORD(pStruct, GetExperience(), "Experience");
    int nMovementRate = m_nMovementRate;
    pRes->WriteFieldBYTE(pStruct, nMovementRate, "MovementRate");
    if (m_pCreature->GetPortraitId() == CSWSObject::PORTRAIT_ID_INVALID)
        pRes->WriteFieldCResRef(pStruct, m_pCreature->GetPortrait(), "Portrait");
    else
        pRes->WriteFieldWORD(pStruct, m_pCreature->GetPortraitId(), "PortraitId");
    short nGoodEvil = m_nGoodEvilAlignment;
    pRes->WriteFieldBYTE(pStruct, nGoodEvil, "GoodEvil");
    unsigned char nSkinColor = m_nSkinColor;
    pRes->WriteFieldBYTE(pStruct, nSkinColor, "Color_Skin");
    unsigned char nHairColor = m_nHairColor;
    pRes->WriteFieldBYTE(pStruct, nHairColor, "Color_Hair");
    unsigned char nTattoo1Color = m_nTattoo1Color;
    pRes->WriteFieldBYTE(pStruct, nTattoo1Color, "Color_Tattoo1");
    unsigned char nTattoo2Color = m_nTattoo2Color;
    pRes->WriteFieldBYTE(pStruct, nTattoo2Color, "Color_Tattoo2");
    unsigned char nPhenotype = m_nPhenotype;
    pRes->WriteFieldINT(pStruct, nPhenotype, "Phenotype");
    pRes->WriteFieldWORD(pStruct, GetAppearanceType(), "Appearance_Type");
    unsigned char nAppearanceHead = m_nAppearanceHead;
    pRes->WriteFieldBYTE(pStruct, nAppearanceHead, "Appearance_Head");
    char nDuplicatingHead = m_nDuplicatingHead;
    pRes->WriteFieldBYTE(pStruct, nDuplicatingHead, "DuplicatingHead");
    BOOL bUseBackupHead = m_bUseBackupHead;
    pRes->WriteFieldBYTE(pStruct, bUseBackupHead, "UseBackupHead");
    unsigned char nTail = m_nTail;
    pRes->WriteFieldBYTE(pStruct, nTail, "Tail");
    unsigned char nWings = m_nWings;
    pRes->WriteFieldBYTE(pStruct, nWings, "Wings");
    int nFactionId = m_nFactionId;
    pRes->WriteFieldWORD(pStruct, nFactionId, "FactionID");
    pRes->WriteFieldFLOAT(pStruct, GetChallengeRating(), "ChallengeRating");
    pRes->WriteFieldINT(pStruct, m_nAIState, "AIState");
    SaveClassInfo(pRes, pStruct);

    CExoString sWeaponName;
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
        m_pCombatInformation->GetLeftEquipped());
    if (pItem)
    {
        CExoString* psLeftString = &m_pCombatInformation->m_sLeftString;
        pItem->m_sLocalizedName.GetString(0, psLeftString, 0);
    }
    CCombatInformation* pCombatInformation = m_pCombatInformation;
    pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
        pCombatInformation->GetRightEquipped());
    if (pItem)
    {
        CExoString* psRightString = &m_pCombatInformation->m_sRightString;
        pItem->m_sLocalizedName.GetString(0, psRightString, 0);
        CSWBaseItem* pBaseItem = g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType());
        if (pBaseItem)
        {
            m_pCombatInformation->SetDamageDice(pBaseItem->m_nNumDice);
            m_pCombatInformation->SetDamageDie(pBaseItem->m_nDieToRoll);
        }
    }
    m_pCombatInformation->SaveData(pRes, pStruct);
}
// PC 0x005B23A0  Xbox 0x001AAD70
BOOL CSWSCreatureStats::GetCreatureTalentRandom(
    int nFilter, int nSelection, int& nTalentType, int& nTalent,
    unsigned char& nClass, OBJECT_ID& oidItem, int& nItemProperty,
    unsigned char& nCasterLevel, int nExclusion, int nExcludedTalentType,
    int nExcludedTalent)
{
    nTalentType = INVALID_TALENT;
    nTalent = INVALID_TALENT;
    nClass = INVALID_TALENT_CLASS;
    oidItem = OBJECT_INVALID;
    nItemProperty = INVALID_TALENT_ITEM_PROPERTY;
    nCasterLevel = INVALID_TALENT_CASTER_LEVEL;

    BOOL bFound = FALSE;
    BOOL bPowersExhausted = FALSE;
    BOOL bFeatsExhausted = FALSE;
    while (!bFound && (!bPowersExhausted || !bFeatsExhausted))
    {
        int nChoice = rand() % 2;
        if (nChoice == 0)
        {
            if (!bPowersExhausted)
            {
                int nExcludedPower;
                if (nExcludedTalentType == CScriptTalent::TALENT_TYPE_SPELL)
                    nExcludedPower = nExcludedTalent;
                else
                    nExcludedPower = INVALID_TALENT;

                if (GetCreatureTalentRandomSpecialAbility(
                        nFilter, nSelection, nTalentType, nTalent, nClass,
                        nCasterLevel, nExclusion, nExcludedPower) ||
                    GetCreatureTalentRandomPower(
                        nFilter, nSelection, nTalentType, nTalent, nClass,
                        nExclusion, nExcludedPower) ||
                    GetCreatureTalentRandomPowerFromItem(
                        nFilter, nSelection, nTalentType, nTalent, nClass,
                        oidItem, nItemProperty, nExclusion, nExcludedPower))
                {
                    bFound = TRUE;
                    break;
                }
                bPowersExhausted = TRUE;
            }
        }
        else if (nChoice == 1)
        {
            if (!bFeatsExhausted)
            {
                int nExcludedFeat;
                if (nExcludedTalentType == CScriptTalent::TALENT_TYPE_FEAT)
                {
                    nExcludedFeat = nExcludedTalent;
                    if (nExcludedTalent == INVALID_TALENT)
                        bPowersExhausted = TRUE;
                }
                else
                    nExcludedFeat = INVALID_TALENT;

                if (GetCreatureTalentRandomFeat(
                        nFilter, nSelection, nTalentType, nTalent, nClass,
                        nExclusion, nExcludedFeat))
                {
                    bFound = TRUE;
                    break;
                }
                bFeatsExhausted = TRUE;
            }
        }
    }
    if (!bFound)
    {
        nTalentType = INVALID_TALENT;
        nTalent = INVALID_TALENT;
    }
    return bFound;
}
// PC 0x005B2530  Xbox 0x001AAF00
BOOL CSWSCreatureStats::CanChooseFeat(unsigned short nFeat, unsigned char nNormal,
                                  unsigned char nBonus,
                                  CExoArrayList<unsigned short>* pList)
{
    int bNormal = FALSE;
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
        else if (!bNormal && bBonus && nBonusLeft)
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
// PC 0x005B27E0  Xbox 0x001AB1C0
void CSWSCreatureStats::AutoLevelup(BOOL bFeedback)
{
    CExoArrayList<unsigned short> lstFeats;
    CExoArrayList<unsigned long> lstSpells;
    unsigned char nMultiClass = GetNumClasses() - 1;
    unsigned char nClass = GetClass(nMultiClass);
    CSWClass* pClass = &g_pRules->m_lstClasses[nClass];

    while (GetExperience() >= (unsigned long)g_pRules->GetExperienceForLevel(GetLevel(FALSE)))
    {
        unsigned char nClassLevel = GetClassLevel(nMultiClass, FALSE) + 1;
        CSWLevelStats* pLevelStats = new CSWLevelStats;
        pLevelStats->m_nClass = nClass;
        if (nClassLevel % 4 == 0)
        {
            pLevelStats->m_nAbilityIncrease = pClass->m_nPrimaryAbility;
        }
        pLevelStats->m_nHitDie = pClass->GetHitDie();
        pLevelStats->m_nForceDie = pClass->GetForceDie();

        int nSkillPoints = m_nSkillPoints;
        if (nClassLevel == 1)
        {
            nSkillPoints += 4 * max(GetINTMod() + pClass->GetSkillPointBase() / 2, 1);
        }
        else
        {
            nSkillPoints += max((pClass->GetSkillPointBase() + GetINTMod()) / 2, 1);
        }

        int nRecommended = 1;
        BOOL bPlayer = GetIsPC() &&
            g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nControlledNPC == NPC_PLAYER;
        while (nSkillPoints > 0)
        {
            if (nRecommended > g_pRules->m_nNumSkills)
                break;
            int nSkill = pClass->GetRecommendedSkill(nRecommended);
            if (nSkill != -1)
            {
                unsigned char nMaxRank = nClassLevel + 3;
                CSWSkill* pSkill = &g_pRules->m_lstSkills[(unsigned short)nSkill];
                if (pSkill != NULL &&
                    (pSkill->m_bAllClassesCanUse || pClass->IsSkillUseable(nSkill)))
                {
                    BOOL bClassSkill;
                    if (pClass->IsSkillClassSkill(nSkill))
                        bClassSkill = TRUE;
                    else
                    {
                        bClassSkill = FALSE;
                        nMaxRank /= 2;
                    }
                    int nRanks = nMaxRank - GetSkillRank(nSkill, NULL, TRUE);
                    unsigned short nRace;
                    if ((bPlayer || (pSkill->m_bNPCCanUse &&
                        ((nRace = m_nRace) != CSWRace::CRACE_DROID || pSkill->m_bDroidCanUse))) &&
                        nRanks > 0)
                    {
                        int nRankChange;
                        if (bClassSkill)
                        {
                            nRankChange = (unsigned char)min(nRanks, nSkillPoints);
                            nSkillPoints -= nRankChange;
                        }
                        else
                        {
                            nRankChange = (unsigned char)min(nRanks, nSkillPoints / 2);
                            nSkillPoints -= 2 * nRankChange;
                        }
                        pLevelStats->SetSkillRankChange(nSkill, nRankChange);
                    }
                }
            }
            nRecommended++;
        }
        pLevelStats->m_nSkillPoints = nSkillPoints;

        unsigned char nGrantedLevel;
        for (int nFeat = 0; nFeat < g_pRules->m_nNumFeats; nFeat++)
        {
            if (pClass->IsGrantedFeat(nFeat, nGrantedLevel) && nGrantedLevel == nClassLevel)
                AddFeat(nFeat);
        }

        unsigned char nNormalFeats, nBonusFeats;
        CalcLevelUpNumberFeats(nClass, nNormalFeats, nBonusFeats);
        int nLeft = nNormalFeats + nBonusFeats;
        nRecommended = 1;
        int nNumFeats = g_pRules->m_nNumFeats;
        lstFeats.RemoveAll(FALSE);
        while (nLeft > 0)
        {
            if (nRecommended > nNumFeats)
                break;
            unsigned short nFeat = pClass->GetRecommendedFeat(nRecommended);
            if (nFeat != -1)
            {
                CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
                if (pFeat != NULL && pFeat->m_nMinCharLevel <= nClassLevel &&
                    CanChooseFeat(nFeat, nNormalFeats, nBonusFeats, &lstFeats))
                {
                    pLevelStats->AddFeat(nFeat);
                    lstFeats.Add(nFeat);
                    nLeft--;
                }
            }
            nRecommended++;
        }

        if (pClass->m_bSpellCaster)
        {
            nLeft = ComputeNumberKnownSpellsLeft(nMultiClass);
            int nNumSpells = g_pRules->m_pSpellArray->GetNumSpells();
            nRecommended = 1;
            lstSpells.RemoveAll(FALSE);
            while (nLeft > 0)
            {
                if (nRecommended > nNumSpells)
                    break;
                unsigned long nSpell = (unsigned short)pClass->GetRecommendedSpell(
                    GetSimpleAlignmentGoodEvil() != ALIGNMENT_EVIL, nRecommended);
                if (nSpell != -1 && CanChooseSpell(nSpell, nLeft, &lstSpells))
                {
                    pLevelStats->m_pAddedKnownSpellList[0].Add(nSpell);
                    lstSpells.Add(nSpell);
                    nLeft--;
                }
                nRecommended++;
            }
        }

        if (!ValidateLevelUp(pLevelStats))
            delete pLevelStats;
    }

    if (bFeedback)
    {
        OBJECT_ID oidCreature = m_pCreature->GetId();
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        pClient->AddFloatyText(pClient->ServerToClientObjectId(oidCreature),
                             CClientExoApp::FLOATY_TEXT_LEVEL, GetLevel(FALSE));
    }
}
// PC 0x005A67A0  Xbox 0x0019F2F0
unsigned short CSWSCreatureStats::GetNumberKnownSpells(
    unsigned char nClass, unsigned char nSpellLevel)
{
    if (NWSCREATURESTATS_DEBUG)
    {
        EXOLOG("CSWSCreatureStats::GetNumberKnownSpells() feats contains %d\n", m_lstFeats.Contains(0));
    }
    if (nClass >= m_nNumMultiClasses)
    {
        return 0;
    }

    return m_ClassInfo[nClass].GetNumberKnownSpells(nSpellLevel);
}
// PC 0x005A67D0  Xbox 0x0019F320
BOOL CSWSCreatureStats::GetWeaponSpecialization(CSWSItem* pItem)
{
    if (pItem != NULL && pItem->GetBaseItem() != NULL)
    {
        unsigned short nSpecFeat = pItem->GetBaseItem()->m_nSpecFeat;

        if (nSpecFeat != 0)
        {
            return HasFeat(nSpecFeat);
        }
    }

    return FALSE;
}
// PC 0x005A6810  Xbox 0x0019F360
BOOL CSWSCreatureStats::CanLevelUp()
{
    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    int nLevel = GetLevel(FALSE);
    return nLevel < pApp->GetServerInfo()->m_nMaxLevel &&
           m_nExperience >= g_pRules->m_anExperience[GetLevel(FALSE)] &&
           !m_pCreature->GetDead() && !m_pCreature->GetDeadTemp();
}
// PC 0x005A6880  Xbox 0x0019F3D0
void CSWSCreatureStats::SetSpellLikeAbilityReady(
    unsigned long nSpell, unsigned char bReady, unsigned char nClass)
{
    for (int nIndex = 0; nIndex < m_pSpellLikeAbilityList->num; nIndex++)
    {
        if ((*m_pSpellLikeAbilityList)[nIndex].m_nSpell == nSpell &&
            (*m_pSpellLikeAbilityList)[nIndex].m_nSpellFlags != bReady &&
            (*m_pSpellLikeAbilityList)[nIndex].m_nLevel == nClass)
        {
            (*m_pSpellLikeAbilityList)[nIndex].m_nSpellFlags = bReady;
            break;
        }
    }
}
// Dead code: not in the PC executable
void CSWSCreatureStats::ResetSpellLikeAbilities()
{
    for (int nIndex = 0; nIndex < m_pSpellLikeAbilityList->num; nIndex++)
    {
        (*m_pSpellLikeAbilityList)[nIndex].m_nSpellFlags = 1;
    }
}
// PC 0x005A68E0  Xbox 0x0019F430
BOOL CSWSCreatureStats::GetIsInSpellLikeAbilityList(unsigned long nSpell)
{
    CExoArrayList<CSWSStats_SpellLikeAbility>* pAbilities;
    int i = 0;

    pAbilities = m_pSpellLikeAbilityList;
    if (pAbilities->num > 0)
    {
        while ((*pAbilities)[i].m_nSpell != nSpell ||
               (*pAbilities)[i].m_nSpellFlags != 1)
        {
            i++;
            if (i >= pAbilities->num)
            {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A6920  Xbox 0x0019F470
unsigned short CSWSCreatureStats::GetFeat(unsigned short nIndex)
{
    if (nIndex >= m_lstFeats.num)
    {
        return 0xFFFF;
    }

    return m_lstFeats[nIndex];
}
// Dead code: not in the PC executable
unsigned char CSWSCreatureStats::GetCasterLevel(unsigned char nMultiClass)
{
    CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(nMultiClass)];
    if (pClass->m_bSpellCaster)
    {
        return GetClassLevel(nMultiClass, FALSE);
    }
    return 0;
}
// PC 0x005A6940  Xbox 0x0019F490
unsigned short CSWSCreatureStats::GetBonusFeat(unsigned short nIndex)
{
    if (nIndex >= m_lstBonusFeats.num)
    {
        return 0xFFFF;
    }

    return m_lstBonusFeats[nIndex];
}
// PC 0x005A6960  Xbox 0x0019F4B0
BOOL CSWSCreatureStats::GetEffectImmunity(unsigned char nImmunityType,
                                        CSWSCreature* pCreator)
{
    int nCreatorRace;
    int nCreatorAlignment;
    if (pCreator)
    {
        nCreatorRace = pCreator->m_pStats->m_nRace;
        nCreatorAlignment = pCreator->m_pStats->GetSimpleAlignmentGoodEvil();
    }
    else
    {
        nCreatorRace = g_pRules->m_nNumRaces;
        nCreatorAlignment = -1;
    }

    CExoArrayList<CGameEffect*>* pEffects = &m_pCreature->m_appliedEffects;
    for (int i = m_nEffectImmunityPtr; i < pEffects->num; i++)
    {
        CGameEffect* pEffect = (*pEffects)[i];
        if (pEffect->GetEffectType() > CSWSEffectListHandler::EFFECT_IMMUNITY)
        {
            break;
        }

        int nType = pEffect->GetInteger(0);
        int nRace = pEffect->GetInteger(1);
        int nAlignment = pEffect->GetInteger(2);
        if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_IMMUNITY &&
            (nType == CSWSEffectListHandler::IMMUNITY_TYPE_ALL || nType == nImmunityType) &&
            (nRace == g_pRules->m_nNumRaces || nRace == nCreatorRace) &&
            (nAlignment == 0 || nAlignment == nCreatorAlignment))
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x005A6A90  Xbox 0x0019F5E0
int CSWSCreatureStats::GetEffectLinkImmunity(CGameEffect* pEffect)
{
    int bImmune = FALSE;
    if (pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_LINK &&
        pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_VISUALEFFECT)
    {
        int nEffectId = EffectId2Effect2DAId(pEffect->GetEffectType(), pEffect->GetInteger(0));
        if (nEffectId != 0)
        {
            for (int nImmunity = 0;
                 nImmunity < CSWSEffectListHandler::IMMUNITY_TYPE_MAX;
                 nImmunity++)
            {
                BOOL bApplies;
#ifdef _XBOX
                CTwoDimArrays* pArraysForGameEffects = g_pRules->Get2DArrays();
                EXOXBOXASSERT(pArraysForGameEffects->m_pGameEffects);
                C2DA* pGameEffects = pArraysForGameEffects->m_pGameEffects;
#else
                C2DA* pGameEffects = g_pRules->Get2DArrays()->m_pGameEffects;
#endif
                pGameEffects->GetINTEntry(nEffectId, nImmunity + 1, &bApplies);
                if (bApplies)
                {
                    bImmune = GetEffectImmunity(nImmunity, NULL);
                    if (bImmune != FALSE)
                    {
                        unsigned short nFeedback;
                        if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_MIND_AFFECTING)
                            nFeedback = CSWSCreature::FEEDBACK_MIND_SPELLS_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_POISON)
                            nFeedback = CSWSCreature::FEEDBACK_POISON_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_DISEASE)
                            nFeedback = CSWSCreature::FEEDBACK_DISEASE_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_FEAR)
                            nFeedback = CSWSCreature::FEEDBACK_FEAR_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_PARALYSIS)
                            nFeedback = CSWSCreature::FEEDBACK_PARALYSIS_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_BLINDNESS)
                            nFeedback = CSWSCreature::FEEDBACK_BLINDNESS_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_DEAFNESS)
                            nFeedback = CSWSCreature::FEEDBACK_DEAFNESS_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_SLOW)
                            nFeedback = CSWSCreature::FEEDBACK_SLOW_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_ENTANGLE)
                            nFeedback = CSWSCreature::FEEDBACK_ENTANGLE_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_SILENCE)
                            nFeedback = CSWSCreature::FEEDBACK_SILENCE_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_STUN)
                            nFeedback = CSWSCreature::FEEDBACK_STUN_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_SLEEP)
                            nFeedback = CSWSCreature::FEEDBACK_SLEEP_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_CONFUSED)
                            nFeedback = CSWSCreature::FEEDBACK_CONFUSED_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_CURSED)
                            nFeedback = CSWSCreature::FEEDBACK_CURSED_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_DAZED)
                            nFeedback = CSWSCreature::FEEDBACK_DAZED_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_KNOCKDOWN)
                            nFeedback = CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_NEGATIVE_LEVEL)
                            nFeedback = CSWSCreature::FEEDBACK_NEGATIVE_LEVEL_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_CRITICAL_HITS)
                            nFeedback = CSWSCreature::FEEDBACK_CRITICAL_HITS_IMMUNITY;
                        else if (nImmunity == CSWSEffectListHandler::IMMUNITY_TYPE_DEATH_MAGIC)
                            nFeedback = CSWSCreature::FEEDBACK_DEATH_IMMUNITY;
                        else
                            return bImmune;

                        OBJECT_ID oidCreator = pEffect->m_oidCreator;
                        CSWSCreature* pCreator =
                            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                                oidCreator);
                        CSWCCMessageData* pMessageData = new CSWCCMessageData;
                        pMessageData->SetObjectID(0, GetCreature()->GetId());
                        if (pCreator != NULL)
                        {
                            CSWCCMessageData* pCreatorMessageData = new CSWCCMessageData;
                            pMessageData->CopyTo(pCreatorMessageData);
                            pCreator->SendFeedbackMessage(nFeedback, pCreatorMessageData);
                        }
                        GetCreature()->SendFeedbackMessage(nFeedback, pMessageData);
                        return bImmune;
                    }
                }
            }
        }
    }
    if (pEffect->m_pLinkLeft != NULL)
        bImmune = GetEffectLinkImmunity(pEffect->m_pLinkLeft);
    if (pEffect->m_pLinkRight != NULL && bImmune == FALSE)
        bImmune |= GetEffectLinkImmunity(pEffect->m_pLinkRight);
    return bImmune;
}
// PC 0x005A6D80  Xbox 0x0019F8E0
void CSWSCreatureStats::AdjustSpellUsesPerDay()
{
    for (unsigned char nMultiClass = 0; nMultiClass < m_nNumMultiClasses; nMultiClass++)
    {
        if (CSWClass::IsJedi((int)GetClass(nMultiClass)))
        {
            unsigned char nOldSpellGain = m_ClassInfo[nMultiClass].m_nMaxSpellsPerDayLeft[0];
            unsigned char nSpellGain = GetSpellGainWithBonus(nMultiClass, 0);
            char nChange = nSpellGain - nOldSpellGain;
            m_ClassInfo[nMultiClass].m_nMaxSpellsPerDayLeft[0] = nSpellGain;
            if (nChange < 0)
            {
                if (nChange < m_ClassInfo[nMultiClass].m_nSpellsPerDayLeft[0])
                {
                    m_ClassInfo[nMultiClass].m_nSpellsPerDayLeft[0] += nChange;
                }
                else
                {
                    m_ClassInfo[nMultiClass].m_nSpellsPerDayLeft[0] = 0;
                }
            }
        }
    }
}
// PC 0x005A6E30  Xbox 0x0019F990
unsigned char CSWSCreatureStats::GetSpellLikeAbilityCasterLevel(
    unsigned long nSpell)
{
    for (int nIndex = 0; nIndex < m_pSpellLikeAbilityList->num; nIndex++)
    {
        if ((*m_pSpellLikeAbilityList)[nIndex].m_nSpell == nSpell)
        {
            return (*m_pSpellLikeAbilityList)[nIndex].m_nLevel;
        }
    }
    return 0xFF;
}
// PC 0x005A4C60  Xbox 0x0019D6D0
CExoString CSWSCreatureStats::GetFullName()
{
    CExoString sName;

    CSWSMessage::GetLocStringServer(0xFFFFFFFF, m_lsFirstName, m_lsLastName,
                                    sName, 0);
    return sName;
}
// PC 0x005A4CF0
unsigned char CSWSCreatureStats::GetAttacksPerRound()
{
    return 1;
}
// PC 0x005A4D00  Xbox 0x0019D760
BOOL CSWSCreatureStats::GetUseMonkAttackTables(BOOL bForceUnarmed)
{
    if (!m_pCreature->GetUseMonkAbilities())
        return FALSE;

    CSWSItem* pWeapon = m_pCreature->m_pInventory->GetItemInSlot(
        INVENTORY_SLOT_RIGHTHAND);

    if (bForceUnarmed)
    {
        if (pWeapon == NULL)
        {
            return TRUE;
        }
    }
    else if (pWeapon == NULL)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A4D40  Xbox 0x0019D7A0
unsigned char CSWSCreatureStats::GetUnarmedDamageDice()
{
    int nCreatureSize = m_pCreature->m_nCreatureSize;

    unsigned char nDice = 1;

    if (m_pCreature->GetUseMonkAbilities() == TRUE)
    {

        for (int nClass = 0; nClass < GetNumClasses(); nClass++)
        {
        }

        if (nCreatureSize > 2)
        {
            nDice = 1;
        }
        else
        {
            nDice = 1;
        }
    }

    return nDice;
}
// PC 0x005A4D60  Xbox 0x0019D7C0
unsigned char CSWSCreatureStats::GetUnarmedDamageDie()
{
    int nCreatureSize = m_pCreature->m_nCreatureSize;
    int nDamageDie;

    if (m_pCreature->GetUseMonkAbilities() == TRUE)
    {

        for (int nClass = 0; nClass < GetNumClasses(); nClass++)
        {
        }

        nDamageDie = nCreatureSize > 2 ? 6 : 4;
    }
    else
    {
        nDamageDie = nCreatureSize <= 2 ? 2 : 1;
    }
    return nDamageDie;
}
// PC 0x0060E760
void CSWSCreatureStats::SetArcaneSpellFailure(unsigned char nFailure)
{
}
// PC 0x005A4D90  Xbox 0x0019D7F0
int CSWSCreatureStats::GetUnarmedDamageRoll(CSWSObject* pTarget)
{
    int nDifficulty = 100;
    int nDamageDie = GetUnarmedDamageDie();
    int nDamage = g_pRules->RollDice(GetUnarmedDamageDice(), nDamageDie);
    BOOL bPCToNPC = FALSE;
    BOOL bNPCToPC = FALSE;

    if (pTarget != NULL && pTarget->AsSWSCreature() != NULL)
    {
        if (m_bIsPC == TRUE &&
            pTarget->AsSWSCreature()->GetIsPC() == FALSE)
        {
            bPCToNPC = TRUE;
            nDifficulty = g_pAppManager->GetServerExoApp()->GetDifficultyOption(
                CSWRules::DIFFICULTY_PC_DAMAGE);
        }
        else if (!m_bIsPC &&
                 pTarget->AsSWSCreature()->GetIsPC() == TRUE)
        {
            bNPCToPC = TRUE;
            nDifficulty = g_pAppManager->GetServerExoApp()->GetDifficultyOption(
                CSWRules::DIFFICULTY_NPC_DAMAGE);
        }
    }

    return g_pRules->GetWeightedDamageAmount(nDamage, nDamageDie,
                                            bPCToNPC, bNPCToPC, nDifficulty);
}
// PC 0x005A6E70  Xbox 0x0019F9D0
BOOL CSWSCreatureStats::HasSpell(unsigned char nSpellLevel,
                               unsigned long nSpell, BOOL bCheckForcePoints)
{
    unsigned char nClassCount = m_nNumMultiClasses;
    BOOL bHasSpell = FALSE;
    BOOL bResult = FALSE;
    for (unsigned char nClass = 0; nClass < nClassCount; nClass++)
    {
        CSWSCreatureStats_ClassInfo* pInfo = &m_ClassInfo[nClass];
        for (int nSpellIndex = 0;
             nSpellIndex < (unsigned short)pInfo->m_lstKnownSpells[nSpellLevel].num;
             nSpellIndex++)
        {
            if (pInfo->m_lstKnownSpells[nSpellLevel][nSpellIndex] == nSpell)
            {
                bHasSpell = TRUE;
                break;
            }
        }
    }
    if (bCheckForcePoints)
    {
        if (bHasSpell)
        {
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
            BOOL bAdjust = m_pCreature->m_bInParty;
            short nAlignment = m_nGoodEvilAlignment;
            int nForcePoints = pSpell->GetAdjustedForcePoints(nAlignment, bAdjust);
            short nForcePointsLeft = m_nCurrentForcePoints + m_nTemporaryForcePoints;
            if (nForcePoints <= nForcePointsLeft)
            {
                bResult = TRUE;
            }
        }
    }
    else
    {
        bResult = bHasSpell;
    }
    return bResult;
}
// PC 0x005A6F40  Xbox 0x0019FAB0
void CSWSCreatureStats::CalcLevelUpNumberFeats(unsigned char nClass,
                                             unsigned char& nNormalFeats,
                                             unsigned char& nBonusFeats)
{
    unsigned char nMultiClass = m_nNumMultiClasses - 1;
    CSWClass* pClass = &g_pRules->m_lstClasses[GetClassLeveledUpIn()];
    unsigned char nLevel = GetClassLevel(nMultiClass, FALSE) + 1;

    nNormalFeats = nLevel - 1 < CSWClass::MAX_FEAT_GAIN_LEVELS
        ? pClass->m_aFeatGain[nLevel - 1] : 0;
    nBonusFeats = nLevel - 1 < CSWClass::MAX_FEAT_GAIN_LEVELS
        ? pClass->m_aBonusFeatGain[nLevel - 1] : 0;
}
// PC 0x005A6FE0  Xbox 0x0019FB60
void CSWSCreatureStats::SetNormalBonusFlags(unsigned short nFeat,
                                           BOOL& bNormal, BOOL& bBonus)
{
    bNormal = 0;
    bBonus = 0;

    if (g_pRules->GetFeat(nFeat) != NULL)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClassLeveledUpIn()];
        if (pClass != NULL)
        {
            if (pClass->IsNormalFeat(nFeat))
            {
                bNormal = 1;
            }
            if (pClass->IsBonusFeat(nFeat))
            {
                bBonus = 1;
            }
        }
    }
}
// PC 0x005A4E90  Xbox 0x0019D8F0
unsigned char CSWSCreatureStats::GetClass(unsigned char nClass)
{
    if (nClass >= m_nNumMultiClasses)
    {
        return 0xFF;
    }
    return m_ClassInfo[nClass].m_nClass;
}
// PC 0x005A4EC0  Xbox 0x0019D920
int CSWSCreatureStats::ResolveSpecialAttackAttackBonus(CSWSCreature* pTarget)
{
    CSWSCombatRound* pCombatRound = m_pCreature->m_pcCombatRound;
    CSWSCombatAttackData* pAttack =
        pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack);
    int nBonus = 0;

    switch (pAttack->m_nAttackType)
    {
    case CSWFeat::FEAT_IMPROVED_POWER_ATTACK:
    case CSWFeat::FEAT_IMPROVED_POWER_BLAST:
    case CSWFeat::FEAT_POWER_ATTACK:
    case CSWFeat::FEAT_POWER_BLAST:
    case CSWFeat::FEAT_MASTER_POWER_BLAST:
    case CSWFeat::FEAT_MASTER_POWER_ATTACK:
        nBonus = -3;
        break;
    case CSWFeat::FEAT_FLURRY:
    case CSWFeat::FEAT_RAPID_SHOT:
        nBonus = -4;
        break;
    case CSWFeat::FEAT_IMPROVED_FLURRY:
    case CSWFeat::FEAT_IMPROVED_RAPID_SHOT:
        nBonus = -2;
        break;
    case CSWFeat::FEAT_MULTI_SHOT:
    case CSWFeat::FEAT_WHIRLWIND_ATTACK:
        nBonus = -1;
        break;
    case CSWFeat::FEAT_FORCE_JUMP:
        nBonus = 0;
        break;
    case CSWFeat::FEAT_FORCE_JUMP_ADVANCED:
        nBonus = 2;
        break;
    case CSWFeat::FEAT_FORCE_JUMP_MASTERY:
        nBonus = 4;
        break;
    }

    return nBonus;
}
// Dead code: not in the PC executable
unsigned char CSWSCreatureStats::GetIsClass(unsigned char nClass)
{
    for (unsigned char nMultiClass = 0; nMultiClass < m_nNumMultiClasses; nMultiClass++)
    {
        if (GetClass(nMultiClass) == nClass)
        {
            return nMultiClass;
        }
    }
    return 0xFF;
}
// PC 0x005A4FB0  Xbox 0x0019DA10
int CSWSCreatureStats::ResolveSpecialAttackDamageBonus(CSWSCreature* pTarget)
{
    CSWSCombatRound* pCombatRound = m_pCreature->m_pcCombatRound;
    CSWSCombatAttackData* pAttack =
        pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack);
    int nBonus = 0;

    switch (pAttack->m_nAttackType)
    {
    case CSWFeat::FEAT_POWER_ATTACK:
    case CSWFeat::FEAT_POWER_BLAST:
        nBonus = 5;
        break;
    case CSWFeat::FEAT_IMPROVED_POWER_ATTACK:
    case CSWFeat::FEAT_IMPROVED_POWER_BLAST:
        nBonus = 8;
        break;
    case CSWFeat::FEAT_MASTER_POWER_BLAST:
    case CSWFeat::FEAT_MASTER_POWER_ATTACK:
        nBonus = 10;
        break;
    case CSWFeat::FEAT_FORCE_JUMP:
        nBonus = 0;
        break;
    case CSWFeat::FEAT_FORCE_JUMP_ADVANCED:
        nBonus = 2;
        break;
    case CSWFeat::FEAT_FORCE_JUMP_MASTERY:
        nBonus = 4;
        break;
    }

    return nBonus;
}
// PC 0x005A5090  Xbox 0x0019DAF0
unsigned char CSWSCreatureStats::GetClassLevel(unsigned char nClass,
                                               BOOL bExcludeNegativeLevels)
{
    if (nClass >= m_nNumMultiClasses)
    {
        return 0;
    }

    int nLevel = m_ClassInfo[nClass].m_nLevel;
    int nNegativeLevels = 0;

    if (bExcludeNegativeLevels)
    {
        nNegativeLevels = m_ClassInfo[nClass].m_nNegativeLevels;
    }

    if (nLevel - nNegativeLevels < 0)
    {
        return 0;
    }

    return nLevel - nNegativeLevels;
}
// PC 0x005A50E0  Xbox 0x0019DB40
unsigned char CSWSCreatureStats::GetClassNegativeLevels(unsigned char nClass)
{
    if (nClass >= m_nNumMultiClasses)
    {
        return 0;
    }
    return m_ClassInfo[nClass].m_nNegativeLevels;
}
// PC 0x005A5110  Xbox 0x0019DB70
unsigned char CSWSCreatureStats::GetSimpleAlignmentGoodEvil()
{
    if (m_nGoodEvilAlignment <= 40)
    {
        return 3;
    }
    unsigned char nAlignment = m_nGoodEvilAlignment >= 60;
    nAlignment++;
    return nAlignment;
}
// PC 0x005A5130  Xbox 0x0019DB90
int CSWSCreatureStats::GetCriticalHitRoll(BOOL bOffHand)
{
    int nCriticalRange = 0;

    if (GetCreature)
    {
        CSWSItem* pWeapon = m_pCreature->m_pInventory->GetItemInSlot(
            INVENTORY_SLOT_RIGHTHAND);
        if (bOffHand && pWeapon != NULL &&
            g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nWeaponWield != 3)
        {
            pWeapon = m_pCreature->m_pInventory->GetItemInSlot(
                INVENTORY_SLOT_LEFTHAND);
        }
        if (pWeapon == NULL)
        {
            pWeapon = m_pCreature->m_pInventory->GetItemInSlot(
                INVENTORY_SLOT_HANDS);
        }

        int nThreat;
        if (pWeapon == NULL)
        {
            nThreat = 1;
        }
        else
        {
            nThreat = g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nCritThreat;
            CSWItemProperty* pProperty = NULL;
            if (pWeapon->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_KEEN, 0))
            {
                nCriticalRange += nThreat;
            }
        }
        nCriticalRange += nThreat;

        CSWSCombatRound* pCombatRound = m_pCreature->m_pcCombatRound;
        CSWSCombatAttackData* pAttack =
            pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack);
        int nFeatBonus = 0;
        switch (pAttack->m_nAttackType)
        {
        case CSWFeat::FEAT_CRITICAL_STRIKE:
            nFeatBonus = nThreat;
            break;
        case CSWFeat::FEAT_IMPROVED_CRITICAL_STRIKE:
            nFeatBonus = nThreat * 2;
            break;
        case CSWFeat::FEAT_MASTER_CRITICAL_STRIKE:
            nFeatBonus = nThreat * 3;
            break;
        case CSWFeat::FEAT_SNIPER_SHOT:
            nFeatBonus = nThreat;
            break;
        case CSWFeat::FEAT_IMPROVED_SNIPER_SHOT:
            nFeatBonus = nThreat * 2;
            break;
        case CSWFeat::FEAT_MASTER_SNIPER_SHOT:
            nFeatBonus = nThreat * 3;
            break;
        }
        nCriticalRange += nFeatBonus;
    }

    return 21 - nCriticalRange;
}
// PC 0x005A52B0  Xbox 0x0019DD10
int CSWSCreatureStats::GetCriticalHitMultiplier(BOOL bOffHand)
{
    int nCriticalHitMultiplier = 2;
    CSWSItem* pWeapon;

    if (bOffHand)
    {
        pWeapon = GetCreature()->GetInventory()->GetItemInSlot(
            INVENTORY_SLOT_RIGHTHAND);
        if (pWeapon != NULL &&
            g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nWeaponWield !=
                CSWBaseItem::WIELD_DOUBLE_WEAPON)
        {
            pWeapon = GetCreature()->GetInventory()->GetItemInSlot(
                INVENTORY_SLOT_LEFTHAND);
        }
    }
    else
    {
        pWeapon = GetCreature()->GetInventory()->GetItemInSlot(
            INVENTORY_SLOT_RIGHTHAND);
    }

    if (pWeapon != NULL)
    {
        nCriticalHitMultiplier =
            g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nCritHitMult;
    }

    return nCriticalHitMultiplier;
}
// PC 0x005A5330  Xbox 0x0019DD90
char CSWSCreatureStats::GetDEXMod(BOOL bWithEffects)
{
    int nDexBonus = 0;
    BOOL bUseArmorLimit = FALSE;

    if (bWithEffects == TRUE && !GetCreature()->IsDebilitated())
    {
        CSWSItem* pArmor =
            GetCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_ARMOUR);

        if (pArmor != NULL && pArmor->ComputeArmorClass() > 0)
        {
            nDexBonus = pArmor->GetBaseItem()->m_nDexBonus;
            bUseArmorLimit = TRUE;
        }
    }

    int nDexModifier;

    if ((bUseArmorLimit && nDexBonus >= 0) || m_pCreature->IsDebilitated())
    {
        nDexModifier = min(m_nDexterityModifier, nDexBonus);
    }
    else
    {
        nDexModifier = m_nDexterityModifier;
    }

    return nDexModifier;
}
// Dead code: not in the PC executable
CResRef CSWSCreatureStats::GetSmallPortrait()
{
    CResRef cPortrait = m_cPortrait;
    cPortrait += CExoString("S");
    return cPortrait;
}
// Dead code: not in the PC executable
CResRef CSWSCreatureStats::GetLargePortrait()
{
    CResRef cPortrait = m_cPortrait;
    cPortrait += CExoString("L");
    return cPortrait;
}
// Dead code: not in the PC executable
CExoString CSWSCreatureStats::GetRaceString()
{
    if (m_sSubrace == CExoString(""))
    {
        return g_pRules->m_lstRaces[m_nRace].GetNameText();
    }

    return m_sSubrace;
}
// PC 0x005A53B0  Xbox 0x0019DE10
CExoString CSWSCreatureStats::GetClassString(unsigned char nClass)
{
    if (nClass >= m_nNumMultiClasses)
    {
        return CExoString("");
    }
    CSWClass* pClass = g_pRules->m_lstClasses + m_ClassInfo[nClass].m_nClass;
    if (pClass != NULL)
    {
        return pClass->GetNameText();
    }
    return CExoString("");
}
// PC 0x005A5420  Xbox 0x0019DE80
void CSWSCreatureStats::SetClass(unsigned char nMultiClass,
                                 unsigned char nClass)
{
    if (nMultiClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nMultiClass].m_nClass = nClass;
    }
}

inline void CSWSCreatureStats_ClassInfo::RemoveKnownSpell(unsigned char nSpellLevel,
                                                          unsigned long nSpell)
{
    if (nSpellLevel < NUM_SPELL_LEVELS)
    {
        int nIndex = m_lstKnownSpells[nSpellLevel].IndexOf(nSpell);
        if (nIndex >= 0)
            m_lstKnownSpells[nSpellLevel].Remove(nSpell);
    }
}
// Dead code: not in the PC executable
BOOL CSWSCreatureStats_ClassInfo::HasSpell(unsigned char nSpellLevel, unsigned long nSpell)
{
    int bHasSpell = FALSE;
    for (int nSpellIndex = 0;
         nSpellIndex < (unsigned short)GetNumberKnownSpells(nSpellLevel);
         nSpellIndex++)
    {
        if (m_lstKnownSpells[nSpellLevel][nSpellIndex] == nSpell)
        {
            bHasSpell = TRUE;
            break;
        }
    }
    return bHasSpell;
}

inline void CSWSCreatureStats::RemoveKnownSpell(unsigned char nClass,
                                               unsigned long nSpell)
{
    if (g_pRules->m_pSpellArray->GetSpell(nSpell) != NULL)
    {
        m_ClassInfo[nClass].RemoveKnownSpell(0, nSpell);
    }
}
// PC 0x005A5440  Xbox 0x0019DEA0
void CSWSCreatureStats::SetClassNegativeLevels(unsigned char nClass,
                                               unsigned char nLevels)
{
    if (nClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nClass].m_nNegativeLevels = nLevels;
    }
}
// PC 0x005A5460  Xbox 0x0019DEC0
char CSWSCreatureStats::CalcStatModifier(unsigned char nScore)
{
    int nModifier;

    if (nScore < 10)
    {
        nModifier = nScore - 11;
    }
    else
    {
        nModifier = nScore - 10;
    }

    return nModifier / 2;
}
// Dead code: not in the PC executable
CExoString CSWSCreatureStats::GetAlignmentString()
{
    CExoString sAlignment;
    switch (GetSimpleAlignmentGoodEvil())
    {
    case ALIGNMENT_GOOD:
        sAlignment = "Good";
        break;
    case ALIGNMENT_EVIL:
        sAlignment = "Evil";
        break;
    default:
        sAlignment = "Neutral";
        break;
    }
    return sAlignment;
}
// PC 0x005A5490
unsigned long CSWSCreatureStats::CalculateExpNeededForNextLevel()
{
    for (int nLevel = 0; nLevel <= 20; nLevel++)
    {
        if (m_nExperience < g_pRules->m_anExperience[(unsigned char)nLevel])
        {
            return g_pRules->m_anExperience[(unsigned char)nLevel];
        }
    }

    return 0;
}
// PC 0x005A54C0  Xbox 0x0019DEF0
void CSWSCreatureStats::SetSkillRank(unsigned char nSkill, char nRank)
{
    if (nSkill < g_pRules->m_nNumSkills)
    {
        m_pSkillRanks[nSkill] = nRank;
    }
}
// PC 0x005A54F0  Xbox 0x0019DF20
BOOL CSWSCreatureStats::GetWeaponFinesse(CSWSItem* pItem)
{
    if (pItem != NULL && pItem->IsLightsaber() == 1)
    {
        if (GetDEXMod(FALSE) > m_nStrengthModifier)
        {
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x005A5550  Xbox 0x0019DF80
unsigned char CSWSCreatureStats::GetSpellUsesLeft(
    unsigned long nSpell, unsigned char nMultiClass,
    unsigned char nSpellLevel, unsigned char nSpellIndex)
{
    if (nMultiClass >= m_nNumMultiClasses)
    {
        return 0;
    }

    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    if (pSpell == NULL)
    {
        return 0;
    }

    BOOL bAdjust = m_pCreature->m_bInParty;
    short nAlignment = m_nGoodEvilAlignment;
    unsigned long nForcePoints = pSpell->GetAdjustedForcePoints(nAlignment, bAdjust);
    short nForcePointsLeft = m_nCurrentForcePoints + m_nTemporaryForcePoints;
    bool bUsesLeft = nForcePointsLeft >= nForcePoints;
    return bUsesLeft;
}
// PC 0x005A55C0  Xbox 0x0019DFF0
BOOL CSWSCreatureStats::UnReadySpell(unsigned long nSpell)
{
    int bSuccess = FALSE;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    if (pSpell != NULL)
    {
        BOOL bAdjust = m_pCreature->m_bInParty;
        short nAlignment = m_nGoodEvilAlignment;
        int nForcePoints = pSpell->GetAdjustedForcePoints(
            nAlignment, bAdjust);
        int nTemporaryForcePoints = m_nTemporaryForcePoints;
        if (nTemporaryForcePoints >= nForcePoints)
        {
            m_nTemporaryForcePoints = nTemporaryForcePoints - nForcePoints;
            return TRUE;
        }
        m_nTemporaryForcePoints = 0;
        m_nCurrentForcePoints += nTemporaryForcePoints - nForcePoints;
        if (m_nCurrentForcePoints < 0)
        {
            m_nCurrentForcePoints = 0;
        }
        bSuccess = TRUE;
    }
    return bSuccess;
}
// Dead code: not in the PC executable
void CSWSCreatureStats::DecrementSpellsPerDayLeft(unsigned char nMultiClass, unsigned char nSpellLevel)
{
    if (nMultiClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nMultiClass].DecrementSpellsPerDayLeft(nSpellLevel);
    }
}
// Dead code: not in the PC executable
void CSWSCreatureStats::IncrementSpellsPerDayLeft(unsigned char nMultiClass, unsigned char nSpellLevel)
{
    if (nMultiClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nMultiClass].IncrementSpellsPerDayLeft(nSpellLevel);
    }
}
// Dead code: not in the PC executable
void CSWSCreatureStats::ResetSpellsPerDayLeft(unsigned char nMultiClass, unsigned char nSpellLevel)
{
    if (nMultiClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nMultiClass].ResetSpellsPerDayLeft(nSpellLevel, GetSpellGainWithBonus(nMultiClass, nSpellLevel));
    }
}
// PC 0x005A5650  Xbox 0x0019E080
unsigned char CSWSCreatureStats::GetSpellsPerDayLeft(unsigned char nMultiClass,
                                                     unsigned char nSpellLevel)
{
    if (nMultiClass >= m_nNumMultiClasses)
    {
        return 0;
    }
    if (nSpellLevel >= 1)
    {
        return 0;
    }
    return m_ClassInfo[nMultiClass].m_nSpellsPerDayLeft[nSpellLevel];
}
// PC 0x005A5680  Xbox 0x0019E0B0
void CSWSCreatureStats::SetMovementRate(int nRate)
{
    if (nRate == MOVEMENT_SPEED_DEFAULT)
    {
        CExoString sMoveRate;
        CExoString s2DAName;
        if (g_pRules->Get2DArrays()->m_pAppearance->GetCExoStringEntry(
                GetAppearanceType(), "MOVERATE", &sMoveRate))
        {
            for (nRate = 0;
                 nRate < g_pRules->Get2DArrays()->GetCreatureSpeedTable()->m_nNumRows;
                 nRate++)
            {
                if (g_pRules->Get2DArrays()->GetCreatureSpeedTable()->GetCExoStringEntry(
                        nRate, "2DAName", &s2DAName))
                {
                    if (sMoveRate.LowerCase() == s2DAName.LowerCase())
                    {
                        break;
                    }
                }
            }
            if (nRate >= g_pRules->Get2DArrays()->GetCreatureSpeedTable()->m_nNumRows)
            {
                nRate = MOVEMENT_SPEED_PC;
            }
        }
        else
        {
            nRate = MOVEMENT_SPEED_PC;
        }
    }

    m_nMovementRate = nRate;
    g_pRules->Get2DArrays()->GetCreatureSpeedTable()->GetFLOATEntry(
        nRate, CTwoDimArrays::COL2DA_CREATURESPEED_WALKRATE, &m_fWalkRate);
    g_pRules->Get2DArrays()->GetCreatureSpeedTable()->GetFLOATEntry(
        m_nMovementRate, CTwoDimArrays::COL2DA_CREATURESPEED_RUNRATE, &m_fRunRate);
    if (nRate == MOVEMENT_SPEED_IMMOBILE)
    {
        m_pCreature->m_nAIState = ~CSWSCreature::AI_STATE_CAN_MOVE;
    }
}
// PC 0x005A58B0  Xbox 0x0019E320
char CSWSCreatureStats::GetTotalSTRBonus()
{
    CSWSCreature* pCreature = m_pCreature;
    int nBonus = 0;

    int nResult = pCreature->GetTotalEffectBonus(4, NULL, nBonus, FALSE, FALSE, 0, 0, 255, 0,
                                            FALSE);
    return nResult;
}
// PC 0x005A58E0  Xbox 0x0019E350
char CSWSCreatureStats::GetTotalDEXBonus()
{
    CSWSCreature* pCreature = m_pCreature;
    int nBonus = 0;

    int nResult = pCreature->GetTotalEffectBonus(4, NULL, nBonus, FALSE, FALSE, 0, 0, 255, 1,
                                            FALSE);
    return nResult;
}
// PC 0x005A5910  Xbox 0x0019E380
char CSWSCreatureStats::GetTotalCONBonus()
{
    CSWSCreature* pCreature = m_pCreature;
    int nBonus = 0;

    int nResult = pCreature->GetTotalEffectBonus(4, NULL, nBonus, FALSE, FALSE, 0, 0, 255, 2,
                                            FALSE);
    return nResult;
}
// PC 0x005A5940  Xbox 0x0019E3B0
char CSWSCreatureStats::GetTotalINTBonus()
{
    CSWSCreature* pCreature = m_pCreature;
    int nBonus = 0;

    int nResult = pCreature->GetTotalEffectBonus(4, NULL, nBonus, FALSE, FALSE, 0, 0, 255, 3,
                                            FALSE);
    return nResult;
}
// PC 0x005A5970  Xbox 0x0019E3E0
char CSWSCreatureStats::GetTotalWISBonus()
{
    CSWSCreature* pCreature = m_pCreature;
    int nBonus = 0;

    int nResult = pCreature->GetTotalEffectBonus(4, NULL, nBonus, FALSE, FALSE, 0, 0, 255, 4,
                                            FALSE);
    return nResult;
}
// PC 0x005A59A0  Xbox 0x0019E410
char CSWSCreatureStats::GetTotalCHABonus()
{
    CSWSCreature* pCreature = m_pCreature;
    int nBonus = 0;

    int nResult = pCreature->GetTotalEffectBonus(4, NULL, nBonus, FALSE, FALSE, 0, 0, 255, 5,
                                            FALSE);
    return nResult;
}
// PC 0x005A59D0  Xbox 0x0019E440
unsigned char CSWSCreatureStats::ComputeNumberKnownSpellsLeft(unsigned char nClass)
{
    CSWClass* pClass = &g_pRules->m_lstClasses[GetClass(nClass)];
    unsigned char nClassType = GetClass(nClass);

    if (!pClass)
    {
        return 0;
    }
    else if (!CSWClass::IsJedi((int)nClassType))
    {
        return 0;
    }
    else
    {
        unsigned char nSpells;
        if (GetClassLevel(nClass, FALSE) == 1)
        {
            nSpells = 2;
        }
        else
        {
            nSpells = 1;
        }
        return nSpells;
    }
}
// PC 0x005A5A60  Xbox 0x0019E4E0
int CSWSCreatureStats::GetForceResistance()
{
    char nResistance = m_nForceResistance - m_nForceResistancePenalty;
    if (nResistance < 0)
    {
        return 0;
    }
    return nResistance;
}
// PC 0x005A5A80  Xbox 0x0019E500
unsigned char CSWSCreatureStats::GetACNaturalBase()
{
    if (GetCreature()->GetUseMonkAbilities() == TRUE)
    {

    }

    return m_nACNaturalBase;
}
int CSWSCreatureStats::EffectId2Effect2DAId(int nEffectId, int nEffectInteger)  // PC 0x005A5AA0  Xbox 0x0019E520
{
    switch (nEffectId)
    {
    case 18:
        return 1;
    case 35:
        return 2;
    case 37:
        return 3;
    case 11:
        return 4;
    case 14:
        return 5;
    case 17:
        return 6;
    case 49:
        return 7;
    case 29:
        return 8;
    case 27:
        return 9;
    case 34:
        return 10;
    case 56:
        return 11;
    case 93:
        return 12;
    case 94:
        return 13;
    case 95:
        return 14;
    case 97:
        return 15;
    case 99:
        return 16;
    case 100:
        return 17;
    case 8:
    {
        int n2DAId = 0;
        if (nEffectInteger == 8)
        {
            n2DAId = 13;
        }
        else if (nEffectInteger == 7)
        {
            n2DAId = 15;
        }
        else if (nEffectInteger == 5)
        {
            n2DAId = 18;
        }
        else if (nEffectInteger == 4)
        {
            n2DAId = 19;
        }
        else if (nEffectInteger == 3)
        {
            n2DAId = 21;
        }
        else if (nEffectInteger == 1)
        {
            n2DAId = 22;
        }
        else if (nEffectInteger == 6)
        {
            n2DAId = 23;
        }
        else if (nEffectInteger == 2)
        {
            n2DAId = 24;
        }
        return n2DAId;
    }
    case 19:
        return 20;
    }

    return 0;
}
// PC 0x005A5C70  Xbox 0x0019E6F0
int CSWSCreatureStats::AdjustHPAccumulatorBy(float fAdjustment)
{
    int nAdjustment;

    m_fHPAccumulator += fAdjustment;
    nAdjustment = (int)floor(m_fHPAccumulator);
    m_fHPAccumulator -= (short)nAdjustment;
    return nAdjustment;
}
// PC 0x005A5CC0  Xbox 0x0019E750
int CSWSCreatureStats::AdjustFPAccumulatorBy(float fAdjustment)
{
    int nAdjustment;

    m_fFPAccumulator += fAdjustment;
    nAdjustment = (int)floor(m_fFPAccumulator);
    m_fFPAccumulator -= (short)nAdjustment;
    return nAdjustment;
}
// Dead code: not in the PC executable
BOOL CSWSCreatureStats::HasForcePowerRequirments(unsigned long nSpell)
{
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    if (pSpell == NULL)
    {
        return FALSE;
    }
    CExoString sPrerequisites = pSpell->m_sPrerequisites;
    if (m_bIsPC && pSpell->m_nUserType != CSWSpell::USERTYPE_MONSTERPOWER)
    {
        return FALSE;
    }
    unsigned long nPrereq;
    for (int i = 0; (nPrereq = pSpell->m_aMasterSpells[i]) != CSWSpell::SPELL_INVALID; i++)
    {
        if (!HasSpell(0, nPrereq, TRUE))
        {
            return FALSE;
        }
    }
    for (int i = 0; (nPrereq = pSpell->m_aPrerequisites[i]) != CSWSpell::SPELL_INVALID; i++)
    {
        if (!HasSpell(0, nPrereq, TRUE))
        {
            return FALSE;
        }
    }
    for (int nClass = 0; nClass < m_nNumMultiClasses; nClass++)
    {
        unsigned char nSpellLevel = pSpell->GetSpellLevel(GetClass(nClass));
        if (nSpellLevel != CSWSpell::SPELL_LEVEL_INVALID && nSpellLevel > GetClassLevel(nClass, FALSE))
        {
            return FALSE;
        }
    }
    return TRUE;
}
// PC 0x005A5D10  Xbox 0x0019E7B0
void CSWSCreatureStats::AddClass(unsigned char nClass, unsigned char nLevel)
{
    if (m_nNumMultiClasses < MAX_CLASSES)
    {
        m_nNumMultiClasses++;
    }

    unsigned char nMultiClass = m_nNumMultiClasses - 1;
    if (nMultiClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nMultiClass].m_nClass = nClass;
    }

    nMultiClass = m_nNumMultiClasses - 1;
    if (nMultiClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nMultiClass].m_nLevel = nLevel;
    }

    if (m_pCreature != NULL)
    {
        m_pCreature->UpdatePureGoodEvilPowers();
    }
}
// Dead code: not in the PC executable
int CSWSCreatureStats::CheckForCategoryMatch(int nPowerSuitability, int nFilter)
{
    int bSuitable = TRUE;
    int nMaskedFilter = nFilter & 0xF000;

    if (nMaskedFilter != 0xF000 &&
        nMaskedFilter != (nPowerSuitability & 0xF000))
    {
        bSuitable = FALSE;
    }

    nMaskedFilter = nFilter & 0x0F00;
    if (nMaskedFilter != 0x0F00 &&
        nMaskedFilter != (nPowerSuitability & 0x0F00))
    {
        bSuitable = FALSE;
    }

    nMaskedFilter = nFilter & 0x00F0;
    if (nMaskedFilter != 0x00F0 &&
        nMaskedFilter != (nPowerSuitability & 0x00F0))
    {
        bSuitable = FALSE;
    }

    nMaskedFilter = nFilter & 0x000F;
    if (nMaskedFilter != 0x000F &&
        nMaskedFilter != (nPowerSuitability & 0x000F))
    {
        bSuitable = FALSE;
    }

    return bSuitable;
}
// PC 0x005A5D70  Xbox 0x0019E810
int CSWSCreatureStats::CheckPowerSuitability(int nPowerSuitability, int nFilter)
{
    int bSuitable = TRUE;
    int nMaskedFilter = nFilter & 0xF000;

    if (nMaskedFilter != 0xF000 &&
        nMaskedFilter != (nPowerSuitability & 0xF000))
    {
        bSuitable = FALSE;
    }

    nMaskedFilter = nFilter & 0x0F00;
    if (nMaskedFilter != 0x0F00 &&
        nMaskedFilter != (nPowerSuitability & 0x0F00))
    {
        bSuitable = FALSE;
    }

    nMaskedFilter = nFilter & 0x00F0;
    if (nMaskedFilter != 0x00F0 &&
        nMaskedFilter != (nPowerSuitability & 0x00F0))
    {
        bSuitable = FALSE;
    }

    nMaskedFilter = nFilter & 0x000F;
    if (nMaskedFilter != 0x000F &&
        nMaskedFilter != (nPowerSuitability & 0x000F))
    {
        bSuitable = FALSE;
    }

    return bSuitable;
}
// PC 0x005A5DF0  Xbox 0x0019E890
int CSWSCreatureStats::CheckInclusionMatch(int nType, int nRow, int nExclusion)
{
    int bMatch = TRUE;
    int nRowExclusion = 0;
    if (nType == CScriptTalent::TALENT_TYPE_FEAT)
    {
        bool bRead;
        {
            CExoString sColumn("Exclusion");
#ifdef _XBOX
            CTwoDimArrays* pArraysForFeat = g_pRules->Get2DArrays();
            EXOXBOXASSERT(pArraysForFeat->m_pFeat);
            C2DA* pTable = pArraysForFeat->m_pFeat;
#else
            C2DA* pTable = g_pRules->Get2DArrays()->m_pFeat;
#endif
            bRead = pTable->GetINTEntry(nRow, sColumn, &nRowExclusion) != 0;
        }
        if (bRead && nRowExclusion && (nRowExclusion | nExclusion))
        {
            bMatch = FALSE;
        }
    }
    else if (nType == CScriptTalent::TALENT_TYPE_SPELL)
    {
        bool bRead;
        {
            CExoString sColumn("Exclusion");
#ifdef _XBOX
            CTwoDimArrays* pArraysForSpells = g_pRules->Get2DArrays();
            EXOXBOXASSERT(pArraysForSpells->m_pSpells);
            C2DA* pTable = pArraysForSpells->m_pSpells;
#else
            C2DA* pTable = g_pRules->Get2DArrays()->m_pSpells;
#endif
            bRead = pTable->GetINTEntry(nRow, sColumn, &nRowExclusion) != 0;
        }
        if (bRead && nRowExclusion && (nRowExclusion | nExclusion))
        {
            bMatch = FALSE;
        }
    }
    return bMatch;
}
// PC 0x005A5EE0  Xbox 0x0019EA30
unsigned char CSWSCreatureStats::GetSpellGainWithBonus(unsigned char nMultiClass,
                                                      unsigned char nSpellLevel)
{
    unsigned char nBonus = 0;
    char nAbilityModifier = 0;
    unsigned char nClass = GetClass(nMultiClass);
    CSWClass* pClass = &g_pRules->m_lstClasses[nClass];

    if (pClass)
    {
        if (CSWClass::IsJedi((int)nClass))
        {
            nAbilityModifier = m_nCharismaModifier;
        }

        if (nSpellLevel > 0 && nAbilityModifier > 0 &&
            nAbilityModifier >= nSpellLevel)
        {
            nBonus = max(0, nAbilityModifier - nSpellLevel + 4) / 4;
        }

        unsigned char nSpellGain = pClass->GetSpellGain(
            GetClassLevel(nMultiClass, FALSE), nSpellLevel);
        if (nSpellGain != 0xFF)
        {
            return nSpellGain + nBonus;
        }
    }

    return 0;
}
// PC 0x005A5FD0  Xbox 0x0019EB20
unsigned char CSWSCreatureStats::GetLevel(BOOL bExcludeNegativeLevels)
{
    int nLevel = 0;

    for (int nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
    {
        nLevel += m_pCreature->m_pStats->GetClassLevel(
            (unsigned char)nClassIndex, bExcludeNegativeLevels);
    }

    return nLevel;
}
// PC 0x005A6060  Xbox 0x0019EBB0
BOOL CSWSCreatureStats::GetIsJedi()
{
    for (int nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
    {
        int nClass = GetClass((unsigned char)nClassIndex);
        if (nClass == CSWClass::CCLASS_JEDIGUARDIAN ||
            nClass == CSWClass::CCLASS_JEDICONSULAR ||
            nClass == CSWClass::CCLASS_JEDISENTINEL)
        {
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x005A60D0  Xbox 0x0019EC20
int CSWSCreatureStats::GetBaseAttackBonus()
{
    int nBonus = 0;

    for (int nClassIndex = 0; nClassIndex < m_nNumMultiClasses; nClassIndex++)
    {
        unsigned char nLevel = GetClassLevel((unsigned char)nClassIndex, FALSE);
        CSWClass* pClass = &g_pRules->m_lstClasses[GetClass((unsigned char)nClassIndex)];
        if (pClass != NULL)
        {
            nBonus += pClass->GetAttackBonus(nLevel);
        }
    }

    if (m_nBaseAttackBonus == 0)
    {
        return nBonus;
    }
    return m_nBaseAttackBonus;
}
// Dead code: not in the PC executable
float CSWSCreatureStats::GetStatById(int nStatId)
{
    switch (nStatId)
    {
    case STAT_AGE:
        return (float)m_nAge;
    case STAT_CHALLENGE_RATING:
        return m_fChallengeRating;
    case STAT_FORTITUDE_SAVE:
        return (float)m_nFortSaveBonus;
    case STAT_REFLEX_SAVE:
        return (float)m_nReflexSaveBonus;
    case STAT_WILL_SAVE:
        return (float)m_nWillSaveBonus;
    case STAT_STRENGTH:
        return (float)m_nStrengthBase;
    case STAT_DEXTERITY:
        return (float)m_nDexterityBase;
    case STAT_CONSTITUTION:
        return (float)m_nConstitutionBase;
    case STAT_INTELLIGENCE:
        return (float)m_nIntelligenceBase;
    case STAT_WISDOM:
        return (float)m_nWisdomBase;
    case STAT_CHARISMA:
        return (float)m_nCharismaBase;
    case STAT_BASE_ATTACK_BONUS:
        return (float)GetBaseAttackBonus();
    case STAT_FORCE_RESISTANCE:
        return (float)GetForceResistance();
    }
    return 0.0f;
}
// PC 0x005A6170  Xbox 0x0019ECC0
CSWLevelStats* CSWSCreatureStats::GetLevelStats(unsigned char nLevel)
{
    if (!m_bIsPC)
        return NULL;
    else
    {
        if (nLevel >= m_lstLevelStats.num)
            return NULL;
        return m_lstLevelStats.element[nLevel];
    }
}
// Dead code: not in the PC executable
BOOL CSWSCreatureStats::GetHasLostClassAbilities(unsigned char nMultiClass)
{
    if (nMultiClass >= m_nNumMultiClasses)
    {
        return FALSE;
    }
    return m_ClassInfo[nMultiClass].m_nClassData;
}
// Dead code: not in the PC executable
void CSWSCreatureStats::SetHasLostClassAbilities(unsigned char nMultiClass, BOOL bLostClassAbilities)
{
    if (nMultiClass < m_nNumMultiClasses)
    {
        m_ClassInfo[nMultiClass].m_nClassData = bLostClassAbilities;
    }
}
// PC 0x005A7080  Xbox 0x0019FC00
BOOL CSWSCreatureStats::FeatAcquired(unsigned short nFeat,
                                  CExoArrayList<unsigned short>* pList)
{
    if (nFeat == CSWFeat::FEAT_INVALID)
    {
        return FALSE;
    }
    if (m_lstFeats.Contains(nFeat) || m_lstBonusFeats.Contains(nFeat))
    {
        return TRUE;
    }
    if (pList != NULL)
    {
        for (unsigned short i = 0; i < pList->num; i++)
        {
            if (nFeat == (*pList)[i])
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x005A7110  Xbox 0x0019FC90
BOOL CSWSCreatureStats::HasSpellPrereq(CSWSpell* pSpell,
                                    CExoArrayList<unsigned long>* pList)
{
    unsigned long nSpell;
    for (int i = 0; (nSpell = pSpell->m_aMasterSpells[i]) != CSWSpell::SPELL_INVALID; i++)
    {
        if (!HasSpell(0, nSpell, TRUE) && pList->IndexOf(nSpell) == -1)
        {
            return FALSE;
        }
    }
    for (int i = 0; pSpell->m_aPrerequisites[i] != CSWSpell::SPELL_INVALID; i++)
    {
        unsigned long nSpell = pSpell->m_aPrerequisites[i];
        if (!HasSpell(0, nSpell, TRUE) && pList->IndexOf(nSpell) == -1)
        {
            return FALSE;
        }
    }
    return GetLevel(FALSE) >= pSpell->GetSpellLevel(GetClass(m_nNumMultiClasses - 1));
}
// PC 0x005A7230  Xbox 0x0019FDB0
BOOL CSWSCreatureStats::HasFeatPrereq(CSWFeat* pFeat,
                                   CExoArrayList<unsigned short>* pList)
{
    if (pFeat->m_nPrereqFeat1 != CSWFeat::FEAT_INVALID &&
        !FeatAcquired(pFeat->m_nPrereqFeat1, pList))
    {
        return FALSE;
    }
    if (pFeat->m_nPrereqFeat2 != CSWFeat::FEAT_INVALID &&
        !FeatAcquired(pFeat->m_nPrereqFeat2, pList))
    {
        return FALSE;
    }

    BOOL bHasOrPrereq = FALSE;
    BOOL bAcquiredOrPrereq = FALSE;
    for (int i = 0; !bAcquiredOrPrereq && i < CSWFeat::MAX_OR_PREREQ_FEATS; i++)
    {
        if (pFeat->GetOrPrereqFeat(i) != CSWFeat::FEAT_INVALID)
        {
            bHasOrPrereq = TRUE;
            if (FeatAcquired(pFeat->GetOrPrereqFeat(i), pList))
            {
                bAcquiredOrPrereq = TRUE;
            }
        }
    }
    if (bHasOrPrereq && !bAcquiredOrPrereq)
    {
        return FALSE;
    }
    return TRUE;
}

static BOOL IsActivatePowerProperty(CSWSItem* pItem, int nProperty, int nPower, BOOL bAllowCharges);
// PC 0x005A72E0  Xbox 0x0019FE60
BOOL CSWSCreatureStats::GetHasPowerFromItem(int nPower)
{
    if (m_pCreature->m_pInventory != NULL)
    {
        for (unsigned int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
        {
            CSWInventory* pInventory = m_pCreature->m_pInventory;
            CSWSItem* pItem = pInventory->GetItemInSlot(1 << nSlot);
            if (pItem != NULL && pItem->GetPropertyByTypeExists(
                CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM, 0))
            {
                for (int nProperty = 0; nProperty < pItem->m_nActiveProperties; nProperty++)
                {
                    if (IsActivatePowerProperty(pItem, nProperty, nPower, FALSE))
                    {
                        return TRUE;
                    }
                }
            }
        }
    }

    CItemRepository* pRepository = m_pCreature->GetItemRepository(TRUE);
    if (pRepository != NULL)
    {
        for (unsigned int nItem = 0; nItem < (unsigned int)pRepository->m_lstItems.num; nItem++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
            if (pItem != NULL &&
                g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nEquipableSlots == 0 &&
                pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM, 0))
            {
                for (int nProperty = 0; nProperty < pItem->m_nActiveProperties; nProperty++)
                {
                    if (IsActivatePowerProperty(pItem, nProperty, nPower, TRUE))
                    {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}
// PC 0x005A74A0  Xbox 0x001A0020
BOOL CSWSCreatureStats::GetItemDetailsForPower(int nPower,
    OBJECT_ID& oidItem, int& nItemProperty)
{
    CSWSItem* pItem;
    int nProperty;
    BOOL bFound = FALSE;
    if (m_pCreature->m_pInventory != NULL)
    {
        for (unsigned int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
        {
            CSWInventory* pInventory = m_pCreature->m_pInventory;
            pItem = pInventory->GetItemInSlot(1 << nSlot);
            if (pItem != NULL && pItem->GetPropertyByTypeExists(
                CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM, 0))
            {
                for (nProperty = 0; nProperty < pItem->m_nActiveProperties; nProperty++)
                {
                    if (IsActivatePowerProperty(pItem, nProperty, nPower, FALSE))
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                if (bFound)
                {
                    break;
                }
            }
        }
    }

    if (!bFound)
    {
        CItemRepository* pRepository = m_pCreature->GetItemRepository(TRUE);
        if (pRepository != NULL)
        {
            for (unsigned int nItem = 0; nItem < (unsigned int)pRepository->m_lstItems.num; nItem++)
            {
                pItem = pRepository->ItemListGetItem(nItem);
                if (pItem != NULL &&
                    g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nEquipableSlots == 0 &&
                    pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM, 0))
                {
                    for (nProperty = 0; nProperty < pItem->m_nActiveProperties; nProperty++)
                    {
                        if (IsActivatePowerProperty(pItem, nProperty, nPower, TRUE))
                        {
                            bFound = TRUE;
                            break;
                        }
                    }
                    if (bFound)
                    {
                        break;
                    }
                }
            }
        }
    }
    if (!bFound)
    {
        return FALSE;
    }

    oidItem = pItem->GetId();
    nItemProperty = nProperty;
    return TRUE;
}
// Dead code: not in the PC executable
static BOOL IsActivatePowerProperty(CSWSItem* pItem, int nProperty, int nPower, BOOL bAllowCharges)
{
    if (pItem->GetActiveProperty(nProperty)->m_nPropertyName ==
            CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM &&
        ((unsigned char)pItem->GetActiveProperty(nProperty)->m_bUseable != FALSE ||
         (bAllowCharges && pItem->m_nCharges > 0)))
    {
        CSWItemProperty* pProperty = pItem->GetActiveProperty(nProperty);
        if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((CSWSItem::UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & pItem->m_nUpgrades) != 0) &&
            pItem->GetActiveProperty(nProperty)->m_nSubtype == nPower)
        {
            return TRUE;
        }
    }
    return FALSE;
}

#ifdef _XBOX
// Xbox 0x0019D6A0
void CSWSCreatureStats::SetGoodEvilAlignment(short nAlignment)
{
    int nValue;
    if (nAlignment < 0)
        nValue = 0;
    else
    {
        nValue = nAlignment;
        if (nValue > 100)
            nValue = 100;
    }
    m_nGoodEvilAlignment = nValue;
}
#endif

#include "nwsobject.h"
#include "nwscombatround.h"
#include "nwitem.h"
#include "nwsitem.h"
#include "nwitem.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwrules.h"
#include "nwcanimbase.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "serveraimaster.h"
#include "nwsarea.h"
#include "nwscreaturestats.h"
#include "partytables.h"
#include "nwmessage.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "pathfindinfo.h"
#include "nwfeat.h"
#include "nwccreature.h"
#include "guiingame.h"
#include "nwscript.h"
#include "serverexoappinternal.h"
#include "worldtimer.h"
#include "swparty.h"
#include "nwsdoor.h"
#include "nwsplaceable.h"
#include <stdlib.h>
#include <math.h>
#include "nwspell.h"

#define NWSCREATURE_ATTACK_SIGHT_HEIGHT 1.5f
#define NWSCREATURE_ATTACK_SIGHT_ENDPOINT_MARGIN 0.01f
#define NWSCREATURE_ATTACK_RANGE_TOLERANCE_SQUARED 0.2f
#define NWSCREATURE_ATTACK_MOVE_MESSAGE_DISTANCE_SQUARED 0.25f
#define DAMAGE_SHIELD_ANIMATION_TIME 1000
int g_nCombatAttackRoll = 0;
BOOL g_bDisableDamage = FALSE;
// PC 0x005B47C0  Xbox 0x001EBCF0
BOOL CSWSCreature::IsCreature()
{
    BOOL bCreature = FALSE;
    CExoString sModelType;
    CExoString sColumn("MODELTYPE");
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = p2DArrays->m_pAppearance;

    pTable->GetCExoStringEntry(m_cAppearanceInfo.m_nAppearance, sColumn, &sModelType);

    char cModelType = sModelType[0];
    if (cModelType == 'S' || cModelType == 'L' || cModelType == 's' ||
        cModelType == 'l')
    {
        bCreature = TRUE;
    }

    return bCreature;
}
// PC 0x005B4880  Xbox 0x001EBDB0
BOOL CSWSCreature::IsDebilitated()
{
    BOOL bDebilitated = FALSE;

    if (m_nState != 0 || GetDeadTemp())
    {
        bDebilitated = TRUE;
    }

    return bDebilitated;
}

// Dead code: not in the PC executable
void CSWSCreature::ResolvePoweredItems(BOOL bPowered)
{
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    if (pItem != NULL)
    {
        pItem->PowerItem(bPowered, FALSE, TRUE);
    }

    pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    if (pItem != NULL)
    {
        pItem->PowerItem(bPowered, FALSE, TRUE);
    }
}
// PC 0x005B48B0  Xbox 0x001EBDE0
void CSWSCreature::CancelAllCombatModes(int)
{
    SetLockOrientationToObject(OBJECT_INVALID, FALSE);
    (this)->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
    SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
    m_pcCombatRound->ClearAllSpecialAttacks();
}
// PC 0x005B48F0  Xbox 0x001EBE20
BOOL CSWSCreature::HasTargetBeenDetected(OBJECT_ID oidTarget,
                                         BOOL bCheckHidden)
{
    BOOL bDetected = TRUE;
    CGameObject* pTarget =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if ((pTarget == NULL ||
         (pTarget->AsSWSDoor() == NULL && pTarget->AsSWSPlaceable() == NULL)) &&
        !m_bInParty)
    {
        CSWVisibilityNode* pNode = GetVisibleListElement(oidTarget);
        if (pNode == NULL ||
            (bCheckHidden &&
             pNode->m_nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED))
        {
            bDetected = FALSE;
        }
        else if (pNode->m_bInvisible != 0 ||
                 pNode->m_bSeen == 0)
        {
            bDetected = FALSE;
        }
    }
    return bDetected;
}
// PC 0x005B4970  Xbox 0x001EBEA0
void CSWSCreature::InitializeNewAttackTarget(OBJECT_ID oidTarget,
                                             CSWSObjectActionNode* pAction)
{
    if (pAction != NULL)
    {
        pAction->m_pParameter[0] = (void*)oidTarget;
    }

    SetLockOrientationToObject(oidTarget, FALSE);
    m_oidCurrentActionTarget = oidTarget;
    m_oidAttemptedAttackTarget = oidTarget;
    m_pcCombatRound->UpdateAttackTargetForAllActions(oidTarget);
    m_bPassiveAttackBehaviour = TRUE;
}
// PC 0x005B49C0  Xbox 0x001EBEF0
void CSWSCreature::ResolveSafeProjectile(int nAttack, int nProjectileType,
                                         BOOL bUseAttackResult,
                                         int nWeaponHand)
{
    unsigned long nSlot = 0;
    if (nWeaponHand == 0)
    {
        nSlot = INVENTORY_SLOT_RIGHTHAND;
    }
    else if (nWeaponHand == 1)
    {
        nSlot = INVENTORY_SLOT_LEFTHAND;
    }

    CSWInventory* pInventory = m_pInventory;
    CSWSItem* pWeapon = pInventory->GetItemInSlot(nSlot);
    if (pWeapon != NULL)
    {
        CSWSCombatAttackData* pAttack = m_pcCombatRound->GetAttack(nAttack);
        pAttack->m_oidAmmoItem = pWeapon->GetId();

        unsigned char nAttackResult;
        if (bUseAttackResult)
        {
            nAttackResult = pAttack->m_nAttackResult;
        }
        else
        {
            nAttackResult = 4;
        }

        pAttack->GetBaseDamage();
        unsigned char nAmmunitionType =
            pWeapon->GetBaseItem()->m_nAmmunitionType;

        int nAttackType = pAttack->m_nAttackType;
        unsigned char bSpecialAttack = 0;
        if (nAttackType == CSWFeat::FEAT_IMPROVED_POWER_BLAST || nAttackType == CSWFeat::FEAT_POWER_BLAST || nAttackType == CSWFeat::FEAT_MASTER_POWER_BLAST)
        {
            bSpecialAttack = 1;
        }

        (this)
            ->BroadcastSafeProjectile(m_nId, pAttack->m_oidReactObject,
                                m_vPosition, pAttack->m_vRangedTarget,
                                nProjectileType, nAttackResult, nWeaponHand,
                                nAmmunitionType, bSpecialAttack,
                                pAttack->m_nMissedBy);
    }
}
// PC 0x005B8010  Xbox 0x001EF770
void CSWSCreature::ClearAttackerList()
{
    if (m_pAttackerList != NULL)
    {
        delete m_pAttackerList;
        m_pAttackerList = NULL;
        m_nNextAttacker = 0;
    }
}
// PC 0x005B8050  Xbox 0x001EF7B0
void CSWSCreature::SignalDamage(BOOL bRanged, OBJECT_ID oidTarget)
{
    CSWSCombatAttackData* pAttack =
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
    if (oidTarget == g_pAppManager->GetServerExoApp()->GetPlayerCreatureId() &&
        pAttack->m_nAttackResult == CSWSCombatAttackData::ATTACK_RESULT_CRITICAL_HIT)
    {
        if (bRanged)
        {
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, pAttack->m_nReactionDelay, GetId(), oidTarget,
                CServerAIMaster::EVENT_CONTROLLER_RUMBLE,
                (void*)CServerAIMaster::CONTROLLER_RUMBLE_CRITICAL_HIT);
        }
        else
        {
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget,
                CServerAIMaster::EVENT_CONTROLLER_RUMBLE,
                (void*)CServerAIMaster::CONTROLLER_RUMBLE_CRITICAL_HIT);
        }
    }

    if (!pAttack->m_bRangedAttack || pAttack->m_bAttacked)
    {
        SendAttackSummaryFeedback(oidTarget);
        CSWCCMessageData* pMessage = new CSWCCMessageData;
        pMessage->SetInteger(CSWCCMessageData::ATTACK_TOTAL, pAttack->m_AttackBreakdown.m_nAttackRoll + (char)pAttack->m_AttackBreakdown.m_nAttackModifier);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_ROLL, pAttack->m_AttackBreakdown.m_nAttackRoll);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_BONUS, (char)pAttack->m_AttackBreakdown.m_nAttackModifier);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER1, (char)pAttack->m_AttackBreakdown.m_nStrengthModifier);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER2, (char)pAttack->m_AttackBreakdown.m_nDexterityModifier);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_TYPE, pAttack->m_nAttackType);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER3, (char)pAttack->m_AttackBreakdown.m_nSpecialAttackBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_DETAIL, pAttack->m_AttackBreakdown.m_nOffHand);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER4, (char)pAttack->m_AttackBreakdown.m_nWeaponSizeBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER5, (char)pAttack->m_AttackBreakdown.m_nTwoWeaponFeatBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_DETAIL1, pAttack->m_AttackBreakdown.m_nTwoWeaponFeat);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER6, (char)pAttack->m_AttackBreakdown.m_nDuelingBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_DETAIL2, pAttack->m_AttackBreakdown.m_nDuelingFeat);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER7, (char)pAttack->m_AttackBreakdown.m_nGoodAimBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER8, (char)pAttack->m_AttackBreakdown.m_nOffensiveTrainingBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER9, (char)pAttack->m_AttackBreakdown.m_nWeaponFocusBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER10, (char)pAttack->m_AttackBreakdown.m_nEffectAttackBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_DETAIL3, pAttack->m_AttackBreakdown.m_nBaseAttackBonus);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_MODIFIER11, (char)pAttack->m_AttackBreakdown.m_nTwoWeaponPenalty);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_DEFENSE_ROLL, pAttack->m_AttackBreakdown.m_bAutomaticHit);
        pMessage->SetInteger(CSWCCMessageData::ATTACK_DEFENSE_MODIFIER, pAttack->m_AttackBreakdown.m_bAutomaticMiss);
        BroadcastAttackBreakdown(oidTarget, pMessage);
        delete pMessage;

        pMessage = new CSWCCMessageData;
        pMessage->SetInteger(CSWCCMessageData::THREAT_ATTACK_ROLL, pAttack->m_AttackBreakdown.m_nAttackRoll);
        pMessage->SetInteger(CSWCCMessageData::THREAT_ROLL, pAttack->m_ThreatBreakdown.m_nThreatRange);
        pMessage->SetInteger(CSWCCMessageData::THREAT_DETAIL, pAttack->m_ThreatBreakdown.m_bThreat);
        pMessage->SetInteger(CSWCCMessageData::THREAT_TOTAL, (char)pAttack->m_AttackBreakdown.m_nAttackModifier + pAttack->m_ThreatBreakdown.m_nCriticalRoll);
        pMessage->SetInteger(CSWCCMessageData::THREAT_DEFENSE, (char)pAttack->m_Flags.m_nArmorClass);
        pMessage->SetInteger(CSWCCMessageData::THREAT_DETAIL1, pAttack->m_ThreatBreakdown.m_nCriticalThreatBonus);
        pMessage->SetInteger(CSWCCMessageData::THREAT_MODIFIER, pAttack->m_ThreatBreakdown.m_bCriticalConfirmed);
        BroadcastThreatBreakdown(oidTarget, pMessage);
        delete pMessage;

        pMessage = new CSWCCMessageData;
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER0, (char)pAttack->m_Flags.m_nArmorClass);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER1, (char)pAttack->m_Flags.m_nArmorModifier);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER2, (char)pAttack->m_Flags.m_nDexterityModifier);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER3, (char)pAttack->m_Flags.m_nBaseDexterityModifier);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER4, (char)pAttack->m_Flags.m_nClassArmorModifier);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER5, (char)pAttack->m_Flags.m_nNaturalArmorModifier);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER6, (char)pAttack->m_Flags.m_nDodgeDeflectionModifier);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER7, (char)pAttack->m_Flags.m_nFeatArmorModifier);
        pMessage->SetInteger(CSWCCMessageData::DEFENSE_MODIFIER8, (char)pAttack->m_Flags.m_nDebilitatedModifier);
        BroadcastDefenseBreakdown(oidTarget, pMessage);
        delete pMessage;

        pMessage = new CSWCCMessageData;
        int nIndex;
        for (nIndex = 0; nIndex < CSWSCombatAttackData::DAMAGE_COUNT; nIndex++)
        {
            pMessage->SetInteger(nIndex, pAttack->m_nDamage[nIndex]);
        }
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nBaseDamage);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nStrengthDamage);
        pMessage->SetInteger(nIndex++, pAttack->m_nAttackType);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nDamageBonus);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nSpecialAttackDamage);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nSneakAttackDamage);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nWeaponSpecializationDamage);
        pMessage->SetInteger(nIndex++, (char)pAttack->m_ThreatBreakdown.m_nCriticalMultiplier);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nToughnessReduction);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nEnduranceReduction);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nResistedDamageType);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nToughnessDamage);
        pMessage->SetInteger(nIndex++, pAttack->m_DamageBreakdown.m_nEnduranceDamage);
        BroadcastDamageBreakdown(oidTarget, pMessage);
        delete pMessage;

        if (pAttack->m_EffectBreakdown.m_bEffectApplied)
        {
            pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(CSWCCMessageData::BREAKDOWN_REACT_OBJECT, pAttack->m_oidReactObject);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_SAVE_TYPE, pAttack->m_EffectBreakdown.m_nSavingThrowType);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_STATE, pAttack->m_EffectBreakdown.m_nState);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_VERSUS_TYPE, pAttack->m_EffectBreakdown.m_nSaveVersusType);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_SAVE_ROLL, pAttack->m_EffectBreakdown.m_nSavingThrowRoll);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_SAVE_EFFECT_BONUS, pAttack->m_EffectBreakdown.m_nSavingThrowEffectBonus);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_SAVE_BONUS, pAttack->m_EffectBreakdown.m_nSavingThrowBonus);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_SAVE_TOTAL, pAttack->m_EffectBreakdown.m_nSavingThrowTotal);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_SAVE_DC, pAttack->m_EffectBreakdown.m_nSavingThrowDC);
            pMessage->SetInteger(CSWCCMessageData::EFFECT_SAVE_RESULT, (char)pAttack->m_EffectBreakdown.m_nSavingThrowResult);
            BroadcastEffectApplicationBreakdown(oidTarget, pMessage);
            delete pMessage;
        }
        if (IsAttackResultParried(pAttack->m_nAttackResult))
        {
            pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(CSWCCMessageData::BREAKDOWN_REACT_OBJECT, pAttack->m_oidReactObject);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL0, pAttack->m_DeflectBreakdown.m_nDeflectResult);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL1, pAttack->m_DeflectBreakdown.m_nAttackTotal);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL2, pAttack->m_DeflectBreakdown.m_nDeflectTotal);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL3, pAttack->m_DeflectBreakdown.m_nDeflectRoll);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL4, pAttack->m_DeflectBreakdown.m_nJediDefenseBonus);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL5, pAttack->m_DeflectBreakdown.m_nJediDefenseFeat);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL6, pAttack->m_DeflectBreakdown.m_nBaseAttackBonus);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL7, pAttack->m_DeflectBreakdown.m_nArmorCheckPenalty);
            pMessage->SetInteger(CSWCCMessageData::DEFLECT_DETAIL8, pAttack->m_DeflectBreakdown.m_nEffectBonus);
            BroadcastDeflectBreakdown(oidTarget, pMessage);
            delete pMessage;
        }
    }
    if (bRanged)
    {
        SignalRangedDamage(oidTarget);
    }
    else
    {
        SignalMeleeDamage(oidTarget, 1);
    }
}
// PC 0x005B8820  Xbox 0x001EFF80
void CSWSCreature::ResolveSneakAttack(CSWSCreature* pTarget)
{
    if (pTarget == NULL)
        return;
    int nAttack = m_pcCombatRound->m_nCurrentAttack;
    CSWSCreatureStats* pStats = m_pStats;
    BOOL bRanged = m_pcCombatRound->GetAttack(nAttack)->m_bRangedAttack;
    if (!pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_1D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_2D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_3D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_4D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_5D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_6D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_7D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_8D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_9D6) &&
        !pStats->HasFeat(CSWFeat::FEAT_SNEAK_ATTACK_10D6))
        return;
    float fDistance;
    if (bRanged)
        fDistance = magnitude(m_vPosition - pTarget->m_vPosition);
    BOOL bSneakAttack = FALSE;
    if (pTarget->IsDebilitated())
    {
        bSneakAttack = TRUE;
    }
    else
    {
        CSWVisibilityNode* pVisibility = pTarget->GetVisibleListElement(GetId());
        if ((pVisibility == NULL || !pVisibility->m_bSeen) &&
            ((bRanged == TRUE && fDistance <= NWSCREATURE_SNEAK_ATTACK_RANGE) ||
             !bRanged))
        {
            bSneakAttack = TRUE;
        }
        else
        {
            Vector vDirection;
            vDirection = normalize(m_vPosition - pTarget->m_vPosition);
            if (vDirection * normalize(pTarget->m_vOrientation) <
                    NWSCREATURE_SNEAK_ATTACK_BACK_ARC &&
                (!bRanged || fDistance <= NWSCREATURE_SNEAK_ATTACK_RANGE))
            {
                m_pcCombatRound->GetAttack(nAttack)->m_bSneakAttack = TRUE;
            }
        }
    }
    if (bSneakAttack)
    {
        if (!pTarget->m_pStats->GetEffectImmunity(
                CSWSEffectListHandler::IMMUNITY_TYPE_BACKSTAB, this) &&
            !pTarget->m_pStats->GetEffectImmunity(
                CSWSEffectListHandler::IMMUNITY_TYPE_CRITICAL_HITS, this))
        {
            m_pcCombatRound->GetAttack(nAttack)->m_bSneakAttack = TRUE;
        }
        else
        {
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, pTarget->GetId());
            pMessage->SetInteger(0, FEEDBACK_SNEAK_ATTACK_IMMUNITY);
            CSWSCombatRound* pCombatRound = m_pcCombatRound;
            pCombatRound->GetAttack(nAttack)->m_alstPendingFeedback.Add(pMessage);
        }
    }
}
// PC 0x005B8B00  Xbox 0x001F0290
void CSWSCreature::ResolvePostMeleeDamage(CSWSObject* pTarget)
{
    if (pTarget != NULL)
    {
        CSWSCombatAttackData* pAttack;
        int nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
        pAttack = m_pcCombatRound->GetAttack(nCurrentAttack);
        int nDamage = pAttack->GetTotalDamage(TRUE);
        if (nDamage >= pTarget->GetCurrentHitPoints())
        {
            pAttack->m_bKillingBlow = TRUE;
        }

        if (pTarget->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pTarget->AsSWSCreature();
            if (pAttack->m_bCoupDeGrace)
            {
                CGameEffect* pDeathEffect = new CGameEffect;
                unsigned short nSubType = pDeathEffect->m_nSubType;
                pDeathEffect->m_nType = CSWSEffectListHandler::EFFECT_DEATH;
                pDeathEffect->m_nSubType =
                    (nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                pDeathEffect->SetCreator(m_nId);
                pDeathEffect->SetInteger(0, 0);
                pDeathEffect->SetInteger(1, 1);
                pAttack->m_lstEffects.Add(pDeathEffect);
            }
        }
    }
}
// PC 0x005B8C20  Xbox 0x001F03B0
void CSWSCreature::ResolvePostRangedDamage(CSWSObject* pTarget)
{
    if (pTarget != NULL)
    {
        int nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
        CSWSCombatAttackData* pAttack = m_pcCombatRound->GetAttack(nCurrentAttack);
        int nDamage = pAttack->GetTotalDamage(TRUE);
        BOOL bOffHand =
            pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_LEFTHAND;

        if (pTarget->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pTarget->AsSWSCreature();
            if (nDamage >= pTarget->AsSWSCreature()->GetCurrentHitPoints() ||
                pAttack->m_bCoupDeGrace == TRUE)
            {
                pAttack->m_bKillingBlow = TRUE;
            }

            Vector vDifference = m_vPosition - pTarget->m_vPosition;
            if (pAttack->m_bCoupDeGrace == TRUE &&
                vDifference * vDifference <= RANGED_COUP_DE_GRACE_RANGE_SQUARED)
            {
                CGameEffect* pDeathEffect = new CGameEffect;
                pDeathEffect->m_nType = CSWSEffectListHandler::EFFECT_DEATH;
                pDeathEffect->m_nSubType =
                    (pDeathEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                pDeathEffect->SetCreator(GetId());
                pDeathEffect->SetInteger(0, 0);
                pDeathEffect->SetInteger(1, 1);
                pAttack->m_lstEffects.Add(pDeathEffect);
            }
        }
        else if (nDamage >= pTarget->GetCurrentHitPoints())
        {
            pAttack->m_bKillingBlow = TRUE;
        }

        if (nDamage <= 0)
        {
            CSWSCombatRound* pCombatRound = m_pcCombatRound;
            if (!pCombatRound->m_bWeaponSucks &&
                !GetIsWeaponEffective(pTarget->GetId(), bOffHand))
            {
                CSWCCMessageData* pMessage = new CSWCCMessageData;
                pMessage->m_nType = CSWCCMessageData::DATA_TYPE_FEEDBACK;
                pMessage->SetInteger(CSWCCMessageData::FEEDBACK_MESSAGE,
                                     FEEDBACK_WEAPON_INEFFECTIVE);
                pAttack->m_alstPendingFeedback.Add(pMessage);
                m_pcCombatRound->m_bWeaponSucks = TRUE;
            }
        }
    }
}
// PC 0x005B8E50  Xbox 0x001F05E0
BOOL CSWSCreature::ResolveDefensiveEffects(CSWSObject* pTarget, BOOL bRangedAttack)
{
    BOOL bResult = FALSE;
    CSWSCombatAttackData* pAttack =
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
    int nShield = 0;
    if (IsProjectileParryable(pTarget, bRangedAttack, FALSE, nShield, -1) &&
        pTarget->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pTarget->AsSWSCreature();
        unsigned char nResult;
        if (pCreature->m_bHasAssuredDeflection)
        {
            bResult = TRUE;
            if (pCreature->m_bAssuredDeflection)
            {
                nResult = CSWSCombatAttackData::ATTACK_RESULT_DEFLECTED;
            }
            else
            {
                nResult = CSWSCombatAttackData::ATTACK_RESULT_PARRIED;
                bResult = TRUE;
            }
        }
        else
        {
            int nRoll = g_pRules->RollDice(1, 20);
            pAttack->m_DeflectBreakdown.m_nDeflectRoll = nRoll;
            if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_MASTER_JEDI_DEFENSE))
            {
                nRoll += 6;
                pAttack->m_DeflectBreakdown.m_nJediDefenseFeat = CSWFeat::FEAT_MASTER_JEDI_DEFENSE;
                pAttack->m_DeflectBreakdown.m_nJediDefenseBonus = 6;
            }
            else if (pCreature->m_pStats->HasFeat(CSWFeat::FEAT_ADVANCED_JEDI_DEFENSE))
            {
                nRoll += 3;
                pAttack->m_DeflectBreakdown.m_nJediDefenseFeat = CSWFeat::FEAT_ADVANCED_JEDI_DEFENSE;
                pAttack->m_DeflectBreakdown.m_nJediDefenseBonus = 3;
            }
            nRoll += pCreature->m_pStats->GetBaseAttackBonus();
            pAttack->m_DeflectBreakdown.m_nBaseAttackBonus = pCreature->m_pStats->GetBaseAttackBonus();
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nRoll += (char)(pStats->m_nArmorCheckPenalty + pStats->m_nShieldCheckPenalty);
            pAttack->m_DeflectBreakdown.m_nArmorCheckPenalty = pCreature->m_pStats->m_nArmorCheckPenalty +
                                      pCreature->m_pStats->m_nShieldCheckPenalty;
            CExoArrayList<CGameEffect*>* pEffects = &pCreature->m_appliedEffects;
            if (pEffects != NULL)
            {
                int nEffectBonus = 0;
                for (int i = 0; i < pEffects->num; i++)
                {
                    CGameEffect* pEffect = (*pEffects)[i];
                    if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_BLASTERDEFLECTIONINCREASE ||
                        pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_BLASTERDEFLECTIONDECREASE)
                        nEffectBonus += pEffect->GetInteger(1);
                }
                nRoll += nEffectBonus;
                pAttack->m_DeflectBreakdown.m_nEffectBonus = nEffectBonus;
            }
            int nAttackRoll = pAttack->m_AttackBreakdown.m_nAttackRoll + (char)pAttack->m_AttackBreakdown.m_nAttackModifier;
            pAttack->m_DeflectBreakdown.m_nDeflectTotal = nRoll;
            pAttack->m_DeflectBreakdown.m_nAttackTotal = nAttackRoll;
            if (nRoll >= nAttackRoll)
            {
                bResult = TRUE;
                if ((nRoll >= nAttackRoll + 6 && bRangedAttack) || nRoll >= nAttackRoll + 6)
                    nResult = CSWSCombatAttackData::ATTACK_RESULT_DEFLECTED;
                else
                    nResult = CSWSCombatAttackData::ATTACK_RESULT_PARRIED;
            }
        }
        if (bResult)
        {
            pAttack->m_nAttackResult = nResult;
            pAttack->m_DeflectBreakdown.m_nDeflectResult = nResult;
        }
    }
    return bResult;
}
// PC 0x005B9040  Xbox 0x001F07C0
void CSWSCreature::ResolveOnHitVisuals(CSWSObject* pTarget)
{
    CSWSCombatAttackData* pAttack =
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);

    for (int nDamageType = 0;
         nDamageType < CSWSCombatAttackData::BASE_DAMAGE_INDEX; nDamageType++)
    {
        if (nDamageType != CSWSCombatAttackData::DAMAGE_INDEX_PIERCING &&
            nDamageType != CSWSCombatAttackData::DAMAGE_INDEX_SLASHING &&
            nDamageType != CSWSCombatAttackData::DAMAGE_INDEX_BLUDGEONING)
        {
            unsigned short nDamageFlag = 1 << nDamageType;
            if (pAttack->GetDamage(nDamageFlag) > 0)
            {
                CExoString sColumn;
                int nVisualEffect = 0;
                if (pAttack->m_bRangedAttack)
                {
                    sColumn = "RangedEffect";
                }
                else
                {
                    sColumn = "VisualEffect";
                }
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                EXOXBOXASSERT(p2DArrays->m_pDamageHitVisual);
                C2DA* pTable = p2DArrays->m_pDamageHitVisual;
                pTable->GetINTEntry(nDamageType, sColumn, &nVisualEffect);

                CGameEffect* pEffect = new CGameEffect;
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                pEffect->SetCreator(GetId());
                pEffect->SetInteger(0, nVisualEffect);
                pAttack->m_lstEffects.Add(pEffect);
            }
        }
    }

    if (IsAttackResultParried(pAttack->m_nAttackResult))
    {
        CGameEffect* pEffect = new CGameEffect;
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pEffect->SetCreator(pTarget->GetId());
        pEffect->SetInteger(0, CSWSEffectListHandler::VFX_COM_BLASTER_DEFLECTION);
        pAttack->m_lstEffects.Add(pEffect);
    }
}
// Dead code: not in the PC executable
void CSWSCreature::ResolveElementalDamage(CSWSObject* pTarget)
{
}
// PC 0x005B92B0  Xbox 0x001F0A40
unsigned char CSWSCreature::SavingThrowRoll(unsigned char nSaveType, unsigned short nDC,
                                            unsigned char nSaveVersusType,
                                            OBJECT_ID oidSaveVersus,
                                            BOOL bSendFeedback, unsigned short nFeat,
                                            BOOL bFromCombat)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pSaveVersus = NULL;
    int nSaveBonus;

    switch (nSaveType)
    {
    case SAVING_THROW_FORT:
        nSaveBonus = m_pStats->GetFortSavingThrow(TRUE);
        break;
    case SAVING_THROW_REFLEX:
        nSaveBonus = m_pStats->GetReflexSavingThrow(TRUE);
        break;
    case SAVING_THROW_WILL:
        nSaveBonus = m_pStats->GetWillSavingThrow(TRUE);
        break;
    default:
        return SAVING_THROW_RESULT_FAILED;
    }

    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidSaveVersus);
    int nCapped = 0;
    int nEffectBonus;
    if (pObject != NULL)
    {
        nEffectBonus = GetTotalEffectBonus(EFFECT_BONUS_SAVING_THROW,
                                           pObject->AsSWSObject(), nCapped, FALSE, FALSE,
                                           nSaveType, nSaveVersusType,
                                           EFFECT_BONUS_FILTER_ALL,
                                           EFFECT_BONUS_FILTER_ALL, FALSE);
        if (pObject->AsSWSCreature() != NULL)
        {
            pSaveVersus = pObject->AsSWSCreature();
        }
    }
    else
    {
        nEffectBonus = GetTotalEffectBonus(EFFECT_BONUS_SAVING_THROW, NULL,
                                           nCapped, FALSE, FALSE, nSaveType,
                                           nSaveVersusType,
                                           EFFECT_BONUS_FILTER_ALL,
                                           EFFECT_BONUS_FILTER_ALL, FALSE);
    }

    if (nEffectBonus > 20)
    {
        nEffectBonus = 20;
    }

    int nTotal;
    int nRoll = nTotal = g_pRules->RollDice(1, 20);

    CSWCCMessageData* pData = new CSWCCMessageData;
    pData->m_nType = CSWCCMessageData::DATA_TYPE_SAVING_THROW;
    pData->SetInteger(CSWCCMessageData::SAVING_THROW_SAVE_TYPE, nSaveType);
    pData->SetInteger(CSWCCMessageData::SAVING_THROW_VERSUS_TYPE, nSaveVersusType);
    pData->SetInteger(CSWCCMessageData::SAVING_THROW_ROLL, nRoll);
    pData->SetInteger(CSWCCMessageData::SAVING_THROW_EFFECT_BONUS, nEffectBonus);
    pData->SetInteger(CSWCCMessageData::SAVING_THROW_BASE_BONUS, nSaveBonus);
    pData->SetInteger(CSWCCMessageData::SAVING_THROW_DC, nDC);
    pData->SetInteger(CSWCCMessageData::SAVING_THROW_CREATURE, GetId());

    if (!bFromCombat)
    {
        if (pServer->GetClientObjectByObjectId(GetId()) != NULL)
        {
            BroadcastSavingThrowData(pData);
        }
        if (GetId() != oidSaveVersus && pSaveVersus != NULL)
        {
            pSaveVersus->BroadcastSavingThrowData(pData);
        }
        delete pData;
    }
    else
    {
        CSWSCombatRound* pCombatRound = pSaveVersus->m_pcCombatRound;
        pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack)
            ->m_alstPendingFeedback.Add(pData);
    }

    nTotal += nEffectBonus + nSaveBonus;
    CSWSCombatAttackData* pAttack = NULL;
    if (pSaveVersus != NULL)
    {
        CSWSCombatRound* pCombatRound = pSaveVersus->m_pcCombatRound;
        pAttack = pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack);
        pAttack->m_EffectBreakdown.m_nSavingThrowType = nSaveType;
        pAttack->m_EffectBreakdown.m_nSaveVersusType = nSaveVersusType;
        pAttack->m_EffectBreakdown.m_nSavingThrowRoll = (unsigned char)nRoll;
        pAttack->m_EffectBreakdown.m_nSavingThrowEffectBonus = (unsigned char)nEffectBonus;
        pAttack->m_EffectBreakdown.m_nSavingThrowBonus = (unsigned char)nSaveBonus;
        pAttack->m_EffectBreakdown.m_nSavingThrowTotal = (unsigned char)nTotal;
        pAttack->m_EffectBreakdown.m_nSavingThrowDC = (unsigned char)nDC;
    }

    if (nTotal >= nDC)
    {
        if (pAttack != NULL)
        {
            pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_SUCCESS;
        }
        return SAVING_THROW_RESULT_SUCCESS;
    }

    if (nSaveVersusType == SAVING_THROW_TYPE_MIND_AFFECTING)
    {
        if (GetStats()->GetEffectImmunity(
                CSWSEffectListHandler::IMMUNITY_TYPE_MIND_AFFECTING, pSaveVersus))
        {
            if (pAttack != NULL)
            {
                pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_IMMUNE;
            }
            return SAVING_THROW_RESULT_IMMUNE;
        }
    }
    else if (nSaveVersusType == SAVING_THROW_TYPE_POISON)
    {
        if (GetStats()->GetEffectImmunity(
                CSWSEffectListHandler::IMMUNITY_TYPE_POISON, pSaveVersus))
        {
            if (pAttack != NULL)
            {
                pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_IMMUNE;
            }
            return SAVING_THROW_RESULT_IMMUNE;
        }
    }
    else if (nSaveVersusType == SAVING_THROW_TYPE_DISEASE)
    {
        if (GetStats()->GetEffectImmunity(
                CSWSEffectListHandler::IMMUNITY_TYPE_DISEASE, pSaveVersus))
        {
            if (pAttack != NULL)
            {
                pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_IMMUNE;
            }
            return SAVING_THROW_RESULT_IMMUNE;
        }
    }
    else if (nSaveVersusType == SAVING_THROW_TYPE_FEAR)
    {
        if (GetStats()->GetEffectImmunity(
                CSWSEffectListHandler::IMMUNITY_TYPE_FEAR, pSaveVersus))
        {
            if (pAttack != NULL)
            {
                pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_IMMUNE;
            }
            return SAVING_THROW_RESULT_IMMUNE;
        }
    }
    else if (nSaveVersusType == SAVING_THROW_TYPE_DEATH)
    {
        if (m_nSavingThrowSpellId != -1)
        {
            CSWSpell* pSpell =
                g_pRules->m_pSpellArray->GetSpell(m_nSavingThrowSpellId);
            if (pSpell != NULL &&
                (pSpell->m_nUserType == CSWSpell::USER_TYPE_FORCE_POWER ||
                 pSpell->m_nUserType == 2))
            {
                if (GetStats()->GetEffectImmunity(
                        CSWSEffectListHandler::IMMUNITY_TYPE_DEATH_MAGIC, pSaveVersus))
                {
                    if (pAttack != NULL)
                    {
                        pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_IMMUNE;
                    }
                    return SAVING_THROW_RESULT_IMMUNE;
                }
            }
        }
    }
    else if (nSaveVersusType == SAVING_THROW_TYPE_TRAP)
    {
        if (GetStats()->GetEffectImmunity(
                CSWSEffectListHandler::IMMUNITY_TYPE_MINE, pSaveVersus))
        {
            if (pAttack != NULL)
            {
                pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_IMMUNE;
            }
            return SAVING_THROW_RESULT_IMMUNE;
        }
    }

    if (pAttack != NULL)
    {
        pAttack->m_EffectBreakdown.m_nSavingThrowResult = SAVING_THROW_RESULT_FAILED;
    }
    return SAVING_THROW_RESULT_FAILED;
}
// PC 0x005B9670  Xbox 0x001F0E20
void CSWSCreature::ApplyOnHitConfusion(CSWSObject* pObject, int nDuration)
{
    CGameEffect* pEffect =
        CreateLinkedEffect(CSWSEffectListHandler::EFFECT_SETSTATE,
                           CSWSEffectListHandler::STATE_CONFUSION,
                           CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                           CSWSEffectListHandler::VFX_CONFUSION_PRIMARY);
    if (pEffect != NULL)
    {
        CGameEffect* pStateEffect = pEffect;
        pEffect =
            CreateLinkedEffect(pEffect,
                               CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                               CSWSEffectListHandler::VFX_ON_HIT_STATE);
        if (pEffect == NULL)
        {
            delete pStateEffect;
        }
        else
        {
            CGameEffect* pVisualEffect = pEffect;
            pEffect = CreateLinkedEffect(pEffect,
                                        CSWSEffectListHandler::EFFECT_EFFECT_ICON,
                                        CSWSEffectListHandler::ICON_CONFUSION);
            if (pEffect == NULL)
            {
                delete pVisualEffect;
            }
            else
            {
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = nDuration * SW_COMBAT_ROUND_SECONDS;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                    SUBTYPE_MAGICAL;
                pEffect->UpdateLinked();
                unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);
            }
        }
    }
}
// PC 0x005B9770  Xbox 0x001F0F20
void CSWSCreature::ApplyOnHitFear(CSWSObject* pObject, int nDuration)
{
    CGameEffect* pEffect =
        CreateLinkedEffect(CSWSEffectListHandler::EFFECT_SETSTATE,
                           CSWSEffectListHandler::STATE_FEAR,
                           CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                           CSWSEffectListHandler::VFX_FEAR_PRIMARY);
    if (pEffect != NULL)
    {
        CGameEffect* pStateEffect = pEffect;
        pEffect =
            CreateLinkedEffect(pEffect,
                               CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                               CSWSEffectListHandler::VFX_ON_HIT_STATE);
        if (pEffect == NULL)
        {
            delete pStateEffect;
        }
        else
        {
            CGameEffect* pVisualEffect = pEffect;
            pEffect = CreateLinkedEffect(pEffect,
                                        CSWSEffectListHandler::EFFECT_EFFECT_ICON,
                                        CSWSEffectListHandler::ICON_FEAR);
            if (pEffect == NULL)
            {
                delete pVisualEffect;
            }
            else
            {
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = nDuration * SW_COMBAT_ROUND_SECONDS;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                    SUBTYPE_MAGICAL;
                pEffect->UpdateLinked();
                unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);
            }
        }
    }
}
// PC 0x005B9870  Xbox 0x001F1020
void CSWSCreature::ApplyOnHitHold(CSWSObject* pObject, int nDuration)
{
    CGameEffect* pEffect =
        CreateLinkedEffect(CSWSEffectListHandler::EFFECT_SETSTATE,
                           CSWSEffectListHandler::STATE_HOLD,
                           CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                           CSWSEffectListHandler::VFX_HOLD_PRIMARY);
    if (pEffect != NULL)
    {
        CGameEffect* pStateEffect = pEffect;
        pEffect =
            CreateLinkedEffect(pEffect,
                               CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                               CSWSEffectListHandler::VFX_HOLD_SECONDARY);
        if (pEffect == NULL)
        {
            delete pStateEffect;
        }
        else
        {
            pStateEffect = pEffect;
            pEffect = CreateLinkedEffect(pEffect,
                                        CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                                        CSWSEffectListHandler::VFX_ON_HIT_STATE);
            if (pEffect == NULL)
            {
                delete pStateEffect;
            }
            else
            {
                CGameEffect* pVisualEffect = pEffect;
                pEffect = CreateLinkedEffect(pEffect,
                                            CSWSEffectListHandler::EFFECT_EFFECT_ICON,
                                            CSWSEffectListHandler::ICON_HOLD);
                if (pEffect == NULL)
                {
                    delete pVisualEffect;
                }
                else
                {
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_TEMPORARY;
                    pEffect->m_fDuration = nDuration * SW_COMBAT_ROUND_SECONDS;
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                        SUBTYPE_MAGICAL;
                    pEffect->UpdateLinked();
                    unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                    m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);
                }
            }
        }
    }
}
// PC 0x005B9980  Xbox 0x001F1140
void CSWSCreature::ApplyOnHitSleep(CSWSObject* pObject, int nDuration)
{
    CGameEffect* pEffect = new CGameEffect;
    if (pEffect != NULL)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
        pEffect->SetInteger(0, CSWSEffectListHandler::VFX_SLEEP_IMPACT);
        pEffect->SetCreator(m_nId);
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        pAttack->m_lstEffects.Add(pEffect);

        pEffect =
            CreateLinkedEffect(CSWSEffectListHandler::EFFECT_SETSTATE,
                               CSWSEffectListHandler::STATE_SLEEP,
                               CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                               CSWSEffectListHandler::VFX_SLEEP_PRIMARY);
        if (pEffect != NULL)
        {
            CGameEffect* pStateEffect = pEffect;
            pEffect =
                CreateLinkedEffect(pEffect,
                                   CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                                   CSWSEffectListHandler::VFX_ON_HIT_STATE);
            if (pEffect == NULL)
            {
                delete pStateEffect;
            }
            else
            {
                CGameEffect* pVisualEffect = pEffect;
                pEffect = CreateLinkedEffect(pEffect,
                                            CSWSEffectListHandler::EFFECT_EFFECT_ICON,
                                            CSWSEffectListHandler::ICON_SLEEP);
                if (pEffect == NULL)
                {
                    delete pVisualEffect;
                }
                else
                {
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_TEMPORARY;
                    pEffect->m_fDuration = nDuration * SW_COMBAT_ROUND_SECONDS;
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                        SUBTYPE_MAGICAL;
                    pEffect->UpdateLinked();
                    unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                    m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);
                }
            }
        }
    }
}
// PC 0x005B9B80  Xbox 0x001F1340
void CSWSCreature::ApplyOnHitSlow(CSWSObject* pObject, int nDuration)
{
    CGameEffect* pEffect = new CGameEffect;
    if (pEffect != NULL)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
        pEffect->SetInteger(0, CSWSEffectListHandler::VFX_SLOW_IMPACT);
        pEffect->SetCreator(m_nId);
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        pAttack->m_lstEffects.Add(pEffect);

        pEffect = CreateLinkedEffect(CSWSEffectListHandler::EFFECT_SLOW, 0,
                                     CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                                     CSWSEffectListHandler::VFX_ON_HIT_STATE);
        if (pEffect != NULL)
        {
            CGameEffect* pVisualEffect = pEffect;
            pEffect = CreateLinkedEffect(pEffect,
                                        CSWSEffectListHandler::EFFECT_EFFECT_ICON,
                                        CSWSEffectListHandler::ICON_SLOW);
            if (pEffect == NULL)
            {
                delete pVisualEffect;
            }
            else
            {
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = nDuration * SW_COMBAT_ROUND_SECONDS;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                    SUBTYPE_MAGICAL;
                pEffect->UpdateLinked();
                unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);
            }
        }
    }
}
// PC 0x005B9D40  Xbox 0x001F1500
void CSWSCreature::ApplyOnHitStun(CSWSObject* pObject, int nDuration)
{
    CGameEffect* pEffect =
        CreateLinkedEffect(CSWSEffectListHandler::EFFECT_SETSTATE,
                           CSWSEffectListHandler::STATE_STUN,
                           CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                           CSWSEffectListHandler::VFX_CONFUSION_PRIMARY);
    if (pEffect != NULL)
    {
        CGameEffect* pStateEffect = pEffect;
        pEffect =
            CreateLinkedEffect(pEffect,
                               CSWSEffectListHandler::EFFECT_VISUALEFFECT,
                               CSWSEffectListHandler::VFX_ON_HIT_STATE);
        if (pEffect == NULL)
        {
            delete pStateEffect;
        }
        else
        {
            CGameEffect* pVisualEffect = pEffect;
            pEffect = CreateLinkedEffect(pEffect,
                                        CSWSEffectListHandler::EFFECT_EFFECT_ICON,
                                        CSWSEffectListHandler::ICON_STUN);
            if (pEffect == NULL)
            {
                delete pVisualEffect;
            }
            else
            {
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = nDuration * SW_COMBAT_ROUND_SECONDS;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                    SUBTYPE_MAGICAL;
                pEffect->UpdateLinked();
                unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);
            }
        }
    }
}
// PC 0x005B9E40  Xbox 0x001F1600
void CSWSCreature::ApplyOnHitAbilityDamage(CSWSObject* pObject,
                                           CSWItemProperty* pItemProperty)
{
    CGameEffect* pEffect = new CGameEffect;
    if (pEffect != NULL)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
        pEffect->SetInteger(0, CSWSEffectListHandler::VFX_ABILITY_DAMAGE_IMPACT);
        pEffect->SetCreator(GetId());
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_TEMPORARY;
        pEffect->m_fDuration = 30.0f;
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack)
            ->m_lstEffects.Add(pEffect);

        pEffect = new CGameEffect;
        if (pEffect != NULL)
        {
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
            pEffect->SetInteger(0, pItemProperty->m_nParam1Value);
            pEffect->SetInteger(1, 1);
            CGameEffect* pAbilityEffect = pEffect;
            pEffect = CreateLinkedEffect(pEffect,
                                        CSWSEffectListHandler::EFFECT_EFFECT_ICON,
                                        CSWSEffectListHandler::ICON_ABILITY_DECREASE);
            if (pEffect == NULL)
            {
                delete pAbilityEffect;
            }
            else
            {
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = 30.0f;
                if (pItemProperty->m_nPropertyName ==
                    CSWItemProperty::ITEM_PROPERTY_ON_MONSTER_HIT)
                {
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
                        SUBTYPE_SUPERNATURAL;
                }
                else
                {
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
                        SUBTYPE_EXTRAORDINARY;
                }
                pEffect->UpdateLinked();
                unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);

                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, pObject->GetId());
                pData->SetInteger(0, FEEDBACK_ON_HIT_ABILITY_DAMAGE);
                pData->SetInteger(1, pItemProperty->m_nParam1Value);
                pData->SetInteger(2, 1);
                pData->SetFloat(0, 30.0f);
                nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                m_pcCombatRound->GetAttack(nCurrentAttack)
                    ->m_alstPendingFeedback.Add(pData);
            }
        }
    }
}
// PC 0x005BA0D0  Xbox 0x001F18A0
void CSWSCreature::ApplyOnHitPoison(CSWSObject* pObject,
                                    CSWItemProperty* pItemProperty)
{
    unsigned char nParam1Value = pItemProperty->m_nParam1Value;
    CGameEffect* pEffect =
        CreateLinkedEffect(CSWSEffectListHandler::EFFECT_POISON, nParam1Value,
                           CSWSEffectListHandler::EFFECT_EFFECT_ICON, 23);

    if (pEffect != NULL)
    {
        pEffect->m_nSubType =
            (CGameEffect::DURATION_TYPE_PERMANENT &
             ~SUBTYPE_SUPERNATURAL) |
            (pEffect->m_nSubType & ~(CGameEffect::DURATION_MASK |
                                     SUBTYPE_SUPERNATURAL)) |
            SUBTYPE_MAGICAL;

        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        pAttack->m_lstEffects.Add(pEffect);
    }
}
// PC 0x005BA170  Xbox 0x001F1940
void CSWSCreature::ApplyOnHitSlayRacialGroup(CSWSObject* pObject,
                                             CSWItemProperty* pItemProperty)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        unsigned short nRace = pStats->m_nRace;
        if (nRace == pItemProperty->m_nParam1Value)
        {
            CGameEffect* pEffect = new CGameEffect;
            if (pEffect != NULL)
            {
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
                pEffect->SetInteger(0, CSWSEffectListHandler::VFX_SLAY_IMPACT);
                pEffect->SetCreator(GetId());
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                unsigned char nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);

                pEffect = new CGameEffect;
                if (pEffect != NULL)
                {
                    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DEATH;
                    pEffect->SetCreator(GetId());
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                    pEffect->SetInteger(0, 0);
                    pEffect->SetInteger(1, 1);
                    nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
                    m_pcCombatRound->GetAttack(nCurrentAttack)->m_lstEffects.Add(pEffect);
                }
            }
        }
    }
}
void CSWSCreature::ApplyOnHitInstantDeath(CSWSObject* pObject,  // PC 0x005BA300  Xbox 0x001F1AD0
                                          CSWItemProperty* pItemProperty)
{
    CGameEffect* pDeathEffect = new CGameEffect;

    if (pDeathEffect != NULL)
    {
        unsigned short nSubType = pDeathEffect->m_nSubType;
        pDeathEffect->m_nType = CSWSEffectListHandler::EFFECT_DEATH;
        pDeathEffect->m_nSubType = (nSubType & ~CGameEffect::DURATION_MASK) |
                                   CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pDeathEffect->SetCreator(m_nId);
        pDeathEffect->SetInteger(0, 0);
        pDeathEffect->SetInteger(1, 1);

        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        pAttack->m_lstEffects.Add(pDeathEffect);
    }
}
// Dead code: not in the PC executable
void CSWSCreature::ResolveSituationalModifiers(CSWSCreature* pTarget)
{
    if (pTarget != NULL)
    {
        if (pTarget->IsDebilitated() &&
            pTarget->GetStats()->GetLevel() <= 4 && !pTarget->m_bInParty)
        {
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack)
                ->m_bCoupDeGrace = TRUE;
        }
    }
}
// PC 0x005BA400  Xbox 0x001F1BD0
OBJECT_ID CSWSCreature::GetFirstAttacker()
{
    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        CExoArrayList<OBJECT_ID>* pObjects = &pArea->m_aGameObjects;

        if (m_pAttackerList != NULL)
        {
            delete m_pAttackerList;
        }
        m_pAttackerList = new CExoArrayList<OBJECT_ID>(0);

        for (int nObject = 0; nObject < pObjects->num; nObject++)
        {
            OBJECT_ID oidObject = pObjects->element[nObject];
            CSWSCreature* pCreature =
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidObject);
            if (pCreature != NULL && pCreature->m_oidAttackTarget == m_nId)
            {
                m_pAttackerList->Add(oidObject);
            }
        }

        if (m_pAttackerList->num > 0)
        {
            m_nNextAttacker = 1;
            return (*m_pAttackerList)[0];
        }
    }
    return OBJECT_INVALID;
}
// PC 0x005BA540  Xbox 0x001F1D10
void CSWSCreature::ResolveRangedSpecialAttack(CSWSObject* pTarget,
                                            int nAttack)
{
    if (pTarget != NULL && nAttack == 0)
    {
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        unsigned short nFeat = pAttack->m_nAttackType;
        if (m_pStats->GetFeatRemainingUses(nFeat) <= 0)
        {
            pAttack->m_nAttackType = 0;
        }
        switch (pAttack->m_nAttackType)
        {
        case CSWFeat::FEAT_MULTI_SHOT:
        case CSWFeat::FEAT_RAPID_SHOT:
        case CSWFeat::FEAT_IMPROVED_RAPID_SHOT:
            {
                int nACPenalty = 0;
                switch (pAttack->m_nAttackType)
                {
                case CSWFeat::FEAT_MULTI_SHOT:
                    nACPenalty = CSWFeat::MULTI_SHOT_AC_PENALTY;
                    break;
                case CSWFeat::FEAT_RAPID_SHOT:
                    nACPenalty = CSWFeat::RAPID_SHOT_AC_PENALTY;
                    break;
                case CSWFeat::FEAT_IMPROVED_RAPID_SHOT:
                    nACPenalty = CSWFeat::IMPROVED_RAPID_SHOT_AC_PENALTY;
                    break;
                }
                CGameEffect* pEffect = new CGameEffect;
                unsigned short nSubType = pEffect->m_nSubType;
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_AC_DECREASE;
                pEffect->m_nSubType =
                    (nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = 3.0f;
                pEffect->SetCreator(GetId());
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_TYPE,
                                    CSWSEffectListHandler::AC_DODGE);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS,
                                    nACPenalty);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_RACIAL_GROUP,
                                    g_pRules->m_nNumRaces);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_DAMAGE_FLAGS,
                                    CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL);
                ApplyEffect(pEffect);
                break;
            }
        case CSWFeat::FEAT_IMPROVED_SNIPER_SHOT:
        case CSWFeat::FEAT_SNIPER_SHOT:
        case CSWFeat::FEAT_MASTER_SNIPER_SHOT:
            {
                CGameEffect* pEffect = new CGameEffect;
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_AC_DECREASE;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = 3.0f;
                pEffect->SetCreator(GetId());
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_TYPE,
                                    CSWSEffectListHandler::AC_DODGE);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS,
                                    CSWFeat::SNIPER_SHOT_AC_PENALTY);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_RACIAL_GROUP,
                                    g_pRules->m_nNumRaces);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_DAMAGE_FLAGS,
                                    CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL);
                ApplyEffect(pEffect);
                if (IsAttackResultHit(pAttack->m_nAttackResult) &&
                    pTarget->AsSWSCreature() != NULL)
                {
                    CGameEffect* pStunEffect = new CGameEffect;
                    pStunEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
                    pStunEffect->SetInteger(0, CSWSEffectListHandler::STATE_STUN);
                    pStunEffect->m_nSubType =
                        (pStunEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_TEMPORARY;
                    pStunEffect->m_fDuration = 6.0f;
                    pStunEffect->SetCreator(GetId());
                    int nDC = m_pStats->GetLevel() + m_pStats->GetINTMod();
                    CSWSCreature* pCreature = pTarget->AsSWSCreature();
                    if (!pCreature->m_pStats->GetEffectLinkImmunity(pStunEffect))
                    {
                        if (pCreature->SavingThrowRoll(SAVING_THROW_FORT, nDC, SAVING_THROW_TYPE_NONE,
                                                      GetId(), TRUE, 0, TRUE) == SAVING_THROW_RESULT_FAILED)
                        {
                            pAttack->m_lstEffects.Add(pStunEffect);
                            pAttack->m_EffectBreakdown.m_nState = CSWSEffectListHandler::STATE_STUN;
                        }
                        else
                        {
                            delete pStunEffect;
                        }
                    }
                    else
                    {
                        delete pStunEffect;
                    }
                    pAttack->m_EffectBreakdown.m_bEffectApplied = TRUE;
                }
                break;
            }
        }
    }
}
// PC 0x005BA8E0  Xbox 0x001F20D0
void CSWSCreature::ResolveMeleeSpecialAttack(int nAttack, int nAttacks,
                                           CSWSObject* pTarget, int nImpactTime)
{
    CGameEffect* pEffect = NULL;
    if (pTarget != NULL && nAttack == 0)
    {
        int nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
        CSWSCombatAttackData* pAttack = m_pcCombatRound->GetAttack(nCurrentAttack);

        CServerAIMaster* pAIMaster =
            g_pAppManager->GetServerExoApp()->GetServerAIMaster();
        if (GetStats()->GetFeatRemainingUses(pAttack->m_nAttackType) <= 0)
        {
            pAttack->m_nAttackType = 0;
        }
        switch (pAttack->m_nAttackType)
        {
        case CSWFeat::FEAT_CRITICAL_STRIKE:
        case CSWFeat::FEAT_IMPROVED_CRITICAL_STRIKE:
        case CSWFeat::FEAT_MASTER_CRITICAL_STRIKE:
            {
                pEffect = new CGameEffect;
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_AC_DECREASE;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = 3.0f;
                pEffect->SetCreator(GetId());
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_TYPE,
                                    CSWSEffectListHandler::AC_DODGE);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS,
                                    CSWFeat::CRITICAL_STRIKE_AC_PENALTY);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_RACIAL_GROUP,
                                    g_pRules->m_nNumRaces);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_DAMAGE_FLAGS,
                                    CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL);
                ApplyEffect(pEffect);
                if (IsAttackResultHit(pAttack->m_nAttackResult) &&
                    pTarget->AsSWSCreature() != NULL)
                {
                    CGameEffect* pStunEffect = new CGameEffect;
                    pStunEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
                    pStunEffect->SetInteger(0, CSWSEffectListHandler::STATE_STUN);
                    pStunEffect->m_nSubType =
                        (pStunEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_TEMPORARY;
                    pStunEffect->m_fDuration = 6.0f;
                    pStunEffect->SetCreator(GetId());
                    CSWSCreature* pCreature = pTarget->AsSWSCreature();
                    int nDC = m_pStats->GetLevel() + m_pStats->GetSTRMod();
                    if (!pCreature->m_pStats->GetEffectLinkImmunity(pStunEffect))
                    {
                        if (pCreature->SavingThrowRoll(SAVING_THROW_FORT, nDC, SAVING_THROW_TYPE_NONE,
                                                      GetId(), TRUE, 0, TRUE) == SAVING_THROW_RESULT_FAILED)
                        {
                            pAttack->m_lstEffects.Add(pStunEffect);
                            pAttack->m_EffectBreakdown.m_nState = CSWSEffectListHandler::STATE_STUN;
                        }
                        else
                        {
                            delete pStunEffect;
                        }
                    }
                    else
                    {
                        delete pStunEffect;
                    }
                    pAttack->m_EffectBreakdown.m_bEffectApplied = TRUE;
                }
                break;
            }
        case CSWFeat::FEAT_FLURRY:
        case CSWFeat::FEAT_WHIRLWIND_ATTACK:
        case CSWFeat::FEAT_IMPROVED_FLURRY:
            {
                int nACPenalty = 0;
                switch (pAttack->m_nAttackType)
                {
                case CSWFeat::FEAT_FLURRY:
                    nACPenalty = CSWFeat::FLURRY_AC_PENALTY;
                    break;
                case CSWFeat::FEAT_WHIRLWIND_ATTACK:
                    nACPenalty = CSWFeat::WHIRLWIND_ATTACK_AC_PENALTY;
                    break;
                case CSWFeat::FEAT_IMPROVED_FLURRY:
                    nACPenalty = CSWFeat::IMPROVED_FLURRY_AC_PENALTY;
                    break;
                }
                pEffect = new CGameEffect;
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_AC_DECREASE;
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_TEMPORARY;
                pEffect->m_fDuration = 3.0f;
                pEffect->SetCreator(GetId());
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_TYPE,
                                    CSWSEffectListHandler::AC_DODGE);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS,
                                    nACPenalty);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_RACIAL_GROUP,
                                    g_pRules->m_nNumRaces);
                pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_DAMAGE_FLAGS,
                                    CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL);
                ApplyEffect(pEffect);
                break;
            }
        }
    }
}
// PC 0x005BACA0  Xbox 0x001F24C0
void CSWSCreature::ResolveAttackRoll(CSWSObject* pTarget, BOOL bUseAttackResult,
                                   int nAttackResult)
{
    if (pTarget != NULL)
    {
        CSWSCombatRound* pRound = m_pcCombatRound;
        int nCurrentAttack = pRound->m_nCurrentAttack;
        CSWSCombatAttackData* pAttack = pRound->GetAttack(nCurrentAttack);
        pAttack->m_ThreatBreakdown.Clear();
        BOOL bOffHand = pRound->GetOffHandAttack();
        pAttack->m_nWeaponAttackType = m_pcCombatRound->GetWeaponAttackType();

        int nRoll = g_pRules->RollDice(1, 20);
        if (g_nCombatAttackRoll != 0)
            nRoll = g_nCombatAttackRoll;
        int nModifier = GetStats()->GetAttackModifierVersus(pTarget->AsSWSCreature());
        CSWSCreature* pCreature = NULL;
        int nArmorClass = 0;
        if (pTarget->AsSWSCreature() != NULL)
        {
            pCreature = pTarget->AsSWSCreature();
            nArmorClass = pCreature->GetStats()->GetArmorClassVersus(this);
            pAttack->m_Flags.m_nArmorClass = nArmorClass;
            ResolveSneakAttack(pCreature);
        }

        if (bUseAttackResult)
        {
            pAttack->m_nAttackResult = nAttackResult;
            return;
        }
        if (pAttack->m_bCoupDeGrace)
        {
            pAttack->m_nAttackResult = ATTACK_RESULT_AUTOMATIC_HIT;
            pAttack->m_AttackBreakdown.m_nAttackRoll = CSWRules::ATTACK_ROLL_AUTOMATIC_HIT;
            pAttack->m_AttackBreakdown.m_nAttackModifier = nModifier;
            return;
        }
        if (m_bAssuredHit)
        {
            pAttack->m_nAttackResult = ATTACK_RESULT_HIT_SUCCESSFUL;
            pAttack->m_AttackBreakdown.m_nAttackRoll = nRoll;
            pAttack->m_AttackBreakdown.m_nAttackModifier = nModifier;
            return;
        }

        pAttack->m_AttackBreakdown.m_nAttackRoll = nRoll;
        pAttack->m_AttackBreakdown.m_nAttackModifier = nModifier;
        BOOL bHit = FALSE;
        int nTotalRoll = nRoll + nModifier;
        if (nTotalRoll >= nArmorClass)
            bHit = TRUE;
        if (ResolveDefensiveEffects(pTarget, bHit))
            return;

        if (nRoll != CSWRules::ATTACK_ROLL_AUTOMATIC_MISS)
        {
            pAttack->m_AttackBreakdown.m_bAutomaticMiss = FALSE;
            if (nTotalRoll >= nArmorClass || nRoll == CSWRules::ATTACK_ROLL_AUTOMATIC_HIT)
            {
                if (nRoll == CSWRules::ATTACK_ROLL_AUTOMATIC_HIT)
                    pAttack->m_AttackBreakdown.m_bAutomaticHit = TRUE;
                else
                    pAttack->m_AttackBreakdown.m_bAutomaticHit = FALSE;
                int nThreatRoll = GetStats()->GetCriticalHitRoll(bOffHand);
                pAttack->m_ThreatBreakdown.m_nThreatRange = nThreatRoll;
                if (nRoll >= nThreatRoll)
                {
                    pAttack->m_ThreatBreakdown.m_bThreat = TRUE;
                    int nCriticalRoll = g_pRules->RollDice(1, 20);
                    pAttack->m_ThreatBreakdown.m_nCriticalRoll = nCriticalRoll;
                    if (nCriticalRoll + nModifier >= nArmorClass)
                    {
                        pAttack->m_ThreatBreakdown.m_bCriticalConfirmed = TRUE;
                        pAttack->m_ThreatBreakdown.m_nCriticalMultiplier =
                            GetStats()->GetCriticalHitMultiplier(bOffHand);
                        if (pCreature != NULL &&
                            pCreature->GetStats()->GetEffectImmunity(
                                CSWSEffectListHandler::IMMUNITY_TYPE_CRITICAL_HITS,
                                this))
                        {
                            CSWCCMessageData* pMessage = new CSWCCMessageData;
                            pMessage->SetObjectID(0, pCreature->GetId());
                            pMessage->SetInteger(0, FEEDBACK_CRITICAL_HITS_IMMUNITY);
                            pAttack->m_alstPendingFeedback.Add(pMessage);
                            pAttack->m_nAttackResult = ATTACK_RESULT_HIT_SUCCESSFUL;
                        }
                        else
                            pAttack->m_nAttackResult = ATTACK_RESULT_CRITICAL_HIT;
                    }
                    else
                    {
                        pAttack->m_ThreatBreakdown.m_bCriticalConfirmed = FALSE;
                        pAttack->m_ThreatBreakdown.m_nCriticalMultiplier = 0;
                        pAttack->m_nAttackResult = ATTACK_RESULT_HIT_SUCCESSFUL;
                    }
                }
                else
                {
                    pAttack->m_ThreatBreakdown.m_bThreat = FALSE;
                    pAttack->m_ThreatBreakdown.m_bCriticalConfirmed = FALSE;
                    pAttack->m_ThreatBreakdown.m_nCriticalRoll = 0;
                    pAttack->m_ThreatBreakdown.m_nCriticalMultiplier = 0;
                    pAttack->m_nAttackResult = ATTACK_RESULT_HIT_SUCCESSFUL;
                }
            }
            else
                pAttack->m_nAttackResult = ATTACK_RESULT_MISS;
        }
        else
        {
            pAttack->m_AttackBreakdown.m_bAutomaticMiss = TRUE;
            pAttack->m_nAttackResult = ATTACK_RESULT_MISS;
        }
    }
}
// PC 0x005BAFA0  Xbox 0x001F2840
void CSWSCreature::ResolveOnHitEffect(CSWSObject* pTarget, BOOL bOffHand,
                                     BOOL bCritical)
{
    int nEffectChance;
    int nDurationRounds;
    CSWSCreature* pCreature = pTarget->AsSWSCreature();
    if (pCreature != NULL && m_pInventory != NULL)
    {
        int nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
        CSWSCombatAttackData* pAttack = m_pcCombatRound->GetAttack(nCurrentAttack);
        int nWeaponAttackType = pAttack->m_nWeaponAttackType;
        CSWSItem* pWeapon = m_pcCombatRound->GetCurrentAttackWeapon(nWeaponAttackType);
        if (pWeapon != NULL)
        {
            nEffectChance = 0;
            nDurationRounds = 0;
            for (int nProperty = 0; nProperty < pWeapon->m_nPassiveProperties;
                 nProperty++)
            {
                CSWItemProperty* pProperty = pWeapon->GetPassiveProperty(nProperty);
                if (pProperty != NULL &&
                    (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                     (pWeapon->m_nUpgrades &
                      (CSWSItem::UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType))) &&
                    pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ON_HIT_PROPERTIES)
                {
                    BOOL bDuration = FALSE;
                    BOOL bSavingThrow = FALSE;
                    unsigned char nSaveType;
                    unsigned char nSaveSubtype;
                    typedef void (CSWSCreature::*DurationEffect)(CSWSObject*, int);
                    typedef void (CSWSCreature::*PropertyEffect)(CSWSObject*, CSWItemProperty*);
                    DurationEffect pDurationEffect;
                    PropertyEffect pPropertyEffect;
                    switch (pProperty->m_nSubtype)
                    {
                    case CSWItemProperty::ON_HIT_SLEEP:
                        bDuration = TRUE;
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_WILL;
                        nSaveSubtype = SAVING_THROW_TYPE_MIND_AFFECTING;
                        pDurationEffect = &CSWSCreature::ApplyOnHitSleep;
                        break;
                    case CSWItemProperty::ON_HIT_STUN:
                        bDuration = TRUE;
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_WILL;
                        nSaveSubtype = SAVING_THROW_TYPE_MIND_AFFECTING;
                        pDurationEffect = &CSWSCreature::ApplyOnHitStun;
                        break;
                    case CSWItemProperty::ON_HIT_HOLD:
                        bDuration = TRUE;
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_FORT;
                        nSaveSubtype = SAVING_THROW_TYPE_PARALYSIS;
                        pDurationEffect = &CSWSCreature::ApplyOnHitHold;
                        break;
                    case CSWItemProperty::ON_HIT_CONFUSION:
                        bDuration = TRUE;
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_WILL;
                        nSaveSubtype = SAVING_THROW_TYPE_MIND_AFFECTING;
                        pDurationEffect = &CSWSCreature::ApplyOnHitConfusion;
                        break;
                    case CSWItemProperty::ON_HIT_FEAR:
                        bDuration = TRUE;
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_WILL;
                        nSaveSubtype = SAVING_THROW_TYPE_FEAR;
                        pDurationEffect = &CSWSCreature::ApplyOnHitFear;
                        break;
                    case CSWItemProperty::ON_HIT_SLOW:
                        bDuration = TRUE;
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_WILL;
                        nSaveSubtype = SAVING_THROW_TYPE_NONE;
                        pDurationEffect = &CSWSCreature::ApplyOnHitSlow;
                        break;
                    case CSWItemProperty::ON_HIT_ABILITY_DAMAGE:
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_REFLEX;
                        nSaveSubtype = SAVING_THROW_TYPE_NONE;
                        pPropertyEffect = &CSWSCreature::ApplyOnHitAbilityDamage;
                        nEffectChance = 100;
                        break;
                    case CSWItemProperty::ON_HIT_POISON:
                        bSavingThrow = FALSE;
                        nSaveType = SAVING_THROW_FORT;
                        nSaveSubtype = SAVING_THROW_TYPE_POISON;
                        pPropertyEffect = &CSWSCreature::ApplyOnHitPoison;
                        nEffectChance = 100;
                        break;
                    case CSWItemProperty::ON_HIT_SLAY_RACIAL_GROUP:
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_FORT;
                        nSaveSubtype = SAVING_THROW_TYPE_DEATH;
                        pPropertyEffect = &CSWSCreature::ApplyOnHitSlayRacialGroup;
                        break;
                    case CSWItemProperty::ON_HIT_SLAY_ALIGNMENT_GROUP:
                        bSavingThrow = TRUE;
                        nSaveType = SAVING_THROW_FORT;
                        nSaveSubtype = SAVING_THROW_TYPE_DEATH;
                        pPropertyEffect = &CSWSCreature::ApplyOnHitSlayAlignmentGroup;
                        break;
                    case CSWItemProperty::ON_HIT_INSTANT_DEATH:
                        pPropertyEffect = &CSWSCreature::ApplyOnHitInstantDeath;
                        nEffectChance = 100;
                        break;
                    default:
                        continue;
                    }

                    int nParam1ResRef;
                    BOOL bParam1ResRef;
                    {
                        CExoString sColumn("Param1ResRef");
                        unsigned short nSubtype = pProperty->m_nSubtype;
                        CTwoDimArrays* pTables = g_pRules->m_p2DArrays;
                        EXOXBOXASSERT(pTables->m_pOnHit);
                        C2DA* pTable = pTables->m_pOnHit;
                        bParam1ResRef = pTable->GetINTEntry(nSubtype, sColumn, &nParam1ResRef);
                    }
                    if (bParam1ResRef && nParam1ResRef == 1)
                    {
                        {
                            CExoString sColumn("EffectChance");
                            unsigned char nParam1Value = pProperty->m_nParam1Value;
                            CTwoDimArrays* pTables = g_pRules->m_p2DArrays;
                            C2DA* pTable = pTables->m_pOnHitDuration;
                            pTable->GetINTEntry(nParam1Value, sColumn, &nEffectChance);
                        }
                        {
                            CExoString sColumn("DurationRounds");
                            unsigned char nParam1Value = pProperty->m_nParam1Value;
                            CTwoDimArrays* pTables = g_pRules->m_p2DArrays;
                            C2DA* pTable = pTables->m_pOnHitDuration;
                            pTable->GetINTEntry(nParam1Value, sColumn, &nDurationRounds);
                        }
                    }
                    int nDC;
                    bool bFailed;
                    {
                        CExoString sColumn("Value");
                        unsigned short nCostValue = pProperty->m_nCostValue;
                        CTwoDimArrays* pTables = g_pRules->m_p2DArrays;
                        bFailed = !pTables->GetIPRPCostTable(CTwoDimArrays::IPRP_COST_TABLE_DC)
                            ->GetINTEntry(nCostValue, sColumn, &nDC);
                    }
                    if (bFailed)
                        nDC = DEFAULT_ON_HIT_SAVE_DC;

                    if (bDuration)
                    {
                        if (nEffectChance > 0 && nDurationRounds > 0 &&
                            rand() % 100 < nEffectChance &&
                            (!bSavingThrow || !pCreature->SavingThrowRoll(
                                nSaveType, nDC, nSaveSubtype, GetId(), TRUE, 0, TRUE)))
                        {
                            (this->*pDurationEffect)(pTarget, nDurationRounds);
                        }
                    }
                    else if ((nEffectChance == 100 || rand() % 100 < nEffectChance) &&
                             (!bSavingThrow || !pCreature->SavingThrowRoll(
                                 nSaveType, nDC, nSaveSubtype, GetId(), TRUE, 0, TRUE)))
                    {
                        (this->*pPropertyEffect)(pTarget, pProperty);
                    }
                }
            }
        }
    }
}
// PC 0x005BB440  Xbox 0x001F2CF0
void CSWSCreature::ResolveDamage(CSWSObject* pTarget, BOOL bUseDamage, int nDamage)
{
    CSWSCombatAttackData* pAttack =
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
    BOOL bSneakAttack = pAttack->m_bSneakAttack;
    BOOL bCritical = (pAttack->m_nAttackResult == ATTACK_RESULT_CRITICAL_HIT);
    BOOL bOffHand = m_pcCombatRound->GetOffHandAttack();
    int nDamageRoll = 0;
    BOOL bDialogParty =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState != 0 &&
        m_bInParty;

    if (!pTarget->m_bPlotObject && !bDialogParty && !g_bDisableDamage)
    {
        if (!bUseDamage)
        {
            CSWSCreatureStats* pStats = m_pStats;
            nDamageRoll = pStats->GetDamageRoll(
                pTarget, bOffHand, bCritical, bSneakAttack, FALSE, TRUE);
            if (pTarget->AsSWSCreature() != NULL)
            {
                CSWSCreature* pCreature = pTarget->AsSWSCreature();
                pCreature->GetCurrentHitPoints();
            }
            pAttack->SetBaseDamage(nDamageRoll);
            ResolveOnHitEffect(pTarget, bOffHand, bCritical);
            ResolveOnHitVisuals(pTarget);
            if (bCritical)
            {
                BroadcastVoiceChat(VOICE_CHAT_CRITICAL_HIT);
            }
            return;
        }
    }
    if (bUseDamage)
    {
        nDamageRoll = nDamage;
    }
    pAttack->SetBaseDamage(nDamageRoll);
    pAttack->SetDamage(GetDamageFlags(), nDamageRoll);
}
// PC 0x005BB590  Xbox 0x001F2E40
void CSWSCreature::ResolveRangedAttack(CSWSObject* pTarget, int nAttacks,
                                       int nAnimation, BOOL bUseAttackResult,
                                       int nAttackResult, int nAttackRollResult,
                                       int nDamage)
{
    if (pTarget != NULL)
    {
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        pAttack->m_bRangedAttack = TRUE;
        pAttack->m_oidReactObject = pTarget->GetId();
        CSWSCombatRound* pCombatRound = m_pcCombatRound;
        pAttack->m_nAttackGroup = ++pCombatRound->m_nAttackGroup;
        int nRangedAnimation;
        if (bUseAttackResult)
        {
            nRangedAnimation = nAttackResult;
        }
        else
        {
            nRangedAnimation = GetClientRangedAnimation(pAttack->m_nAttackType, FALSE, 0);
        }
        int nDischargeShots = GetWeaponDischargeShots(nRangedAnimation);
        int nShotsRemaining = nDischargeShots;
        GetWeaponHitShots(nRangedAnimation);
        int nAttacksRemaining = m_pcCombatRound->GetTotalAttacks();
        int nAttack = 0;
        BOOL bAnyHit = FALSE;
        for (int nShot = 0; nShot < nDischargeShots; nShot++)
        {
            BOOL bHit = FALSE;
            BOOL bAttack = FALSE;
            pAttack->m_nAttackResult = ATTACK_RESULT_MISS;
            if (rand() % nShotsRemaining < nAttacksRemaining)
            {
                nAttacksRemaining--;
                bAttack = TRUE;
                m_pcCombatRound->SetOffHandAttack(
                    nAttack >= (unsigned char)m_pcCombatRound->m_nOnHandAttacks);
                pAttack->m_nWeaponAttackType = GetCombatRound()->GetOffHandAttack()
                    ? CSWSCombatRound::WEAPON_ATTACK_LEFTHAND
                    : CSWSCombatRound::WEAPON_ATTACK_RIGHTHAND;
                ResolveAttackRoll(pTarget, bUseAttackResult, nAttackRollResult);
                if (pAttack->m_nAttackType != 0)
                {
                    ResolveRangedSpecialAttack(pTarget, nAttack);
                }
                if (IsAttackResultHit(pAttack->m_nAttackResult) ||
                    IsAttackResultParried(pAttack->m_nAttackResult))
                {
                    bHit = TRUE;
                    bAnyHit = TRUE;
                }
                nAttack++;
            }
            if (IsAttackResultMiss(pAttack->m_nAttackResult))
            {
                int nWeaponHand = GetWeaponDischargeHand(nRangedAnimation, nShot);
                bHit = ResolveRangedMissToParry(pTarget, TRUE, nWeaponHand);
            }
            if (bHit)
            {
                ResolveRangedHit(pTarget);
                if (IsAttackResultHit(pAttack->m_nAttackResult) ||
                    pAttack->m_nAttackResult == ATTACK_RESULT_DEFLECTED)
                {
                    ResolveDamage(pTarget, bUseAttackResult, nDamage);
                    ResolvePostRangedDamage(pTarget);
                }
            }
            else
            {
                ResolveRangedMiss(pTarget);
            }
            int nDischargeTime = GetWeaponDischargeTime(nRangedAnimation, nShot);
            int nDischargeHand = GetWeaponDischargeHand(nRangedAnimation, nShot);
            pAttack->ResolveAttackToRangedSubAttack(
                nShot, nDischargeTime, bAttack, bHit, nDischargeHand);
            nShotsRemaining--;
        }
        ResolveRangedAnimations(pTarget, nAnimation, bAnyHit);
        if (bUseAttackResult)
        {
            pAttack->m_bUseAttackResult = TRUE;
            pAttack->m_nForcedAttackResult = nAttackResult;
        }
    }
}
// Dead code: not in the PC executable
int CSWSCreature::GetClientMeleeAnimation(OBJECT_ID oidTarget, unsigned short nAnimation,
                                          int nAttackType, BOOL bUseAttackResult,
                                          int nAttackResult)
{
    return g_pAppManager->GetClientExoApp()->GetClientMeleeAnimation(
        GetId(), oidTarget, nAnimation, nAttackType, bUseAttackResult, nAttackResult);
}
// PC 0x005BB890  Xbox 0x001F3140
void CSWSCreature::ResolveMeleeAttack(CSWSObject* pTarget, int nAttacks,
                                      int nAnimation, BOOL bUseAttackResult,
                                      int nAttackResult, int nAttackRollResult,
                                      int nDamage)
{
    if (pTarget == NULL)
    {
        return;
    }

    CSWSCombatAttackData* pAttack =
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
    unsigned char nTotalAttacks = m_pcCombatRound->GetTotalAttacks();
    int nAttack;
    for (nAttack = 0; nAttack < nTotalAttacks; nAttack++)
    {
        pAttack->m_oidReactObject = pTarget->GetId();
        pAttack->m_nWeaponAttackType = m_pcCombatRound->GetWeaponAttackType();
        m_pcCombatRound->SetOffHandAttack(
            nAttack >= (unsigned char)m_pcCombatRound->m_nOnHandAttacks);
        ResolveSituationalModifiers(pTarget->AsSWSCreature());
        ResolveAttackRoll(pTarget, bUseAttackResult, nAttackRollResult);
        int nMeleeAnimation =
            GetClientMeleeAnimation(pTarget->GetId(), GetAnimation(), pAttack->m_nAttackType,
                                    bUseAttackResult, nAttackResult);
        int nImpactTime = GetWeaponImpactTime(nMeleeAnimation, nAttack);
        if (pAttack->m_nAttackType != 0)
        {
            ResolveMeleeSpecialAttack(nAttack, nAttacks, pTarget, nImpactTime);
        }
        if (IsAttackResultHit(pAttack->m_nAttackResult))
        {
            ResolveDamage(pTarget, bUseAttackResult, nDamage);
            ResolvePostMeleeDamage(pTarget->AsSWSCreature());
        }
        pAttack->ResolveAttackToMeleeSubAttack(nAttack, nImpactTime);
        SetAttackResult(pAttack->m_nAttackResult);
    }
    m_nLastSpecialAttack = pAttack->m_nAttackType;
    ResolveMeleeAnimations(nAttack, nAttacks, pTarget, nAnimation,
                           bUseAttackResult);
    if (bUseAttackResult)
    {
        pAttack->m_bUseAttackResult = TRUE;
        pAttack->m_nForcedAttackResult = nAttackResult;
    }
}
// PC 0x005BBA80  Xbox 0x001F3330
void CSWSCreature::ResolveAttack(OBJECT_ID oidTarget, int nAttacks, int nAnimation,
                                 BOOL bUseAttackResult, int nAttackResult, int nAttackRollResult, int nDamage)
{
    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);

    if (pObject == NULL ||
        (pObject->AsSWSCreature() == NULL && pObject->AsSWSDoor() == NULL &&
         pObject->AsSWSPlaceable() == NULL))
    {
        m_pcCombatRound->SetRoundPaused(FALSE);
        m_pcCombatRound->SetPauseTimer(0);
        SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
        return;
    }

    CSWSObject* pTarget = pObject->AsSWSObject();
    m_oidAttackTarget = oidTarget;
    ActivityManager(ACTIVITY_ACTION_COUNTERSPELL);

    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    BOOL bRanged = FALSE;
    if (pItem != NULL)
    {
        bRanged = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())
                      ->m_nRangedWeapon > 0;
    }
    if (bRanged)
    {
        ResolveRangedAttack(pTarget, nAttacks, nAnimation, bUseAttackResult, nAttackResult, nAttackRollResult, nDamage);
    }
    else
    {
        ResolveMeleeAttack(pTarget, nAttacks, nAnimation, bUseAttackResult, nAttackResult, nAttackRollResult, nDamage);
    }

    if (pTarget->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pTarget->AsSWSCreature();
        if (m_nAttackedPartyLeaderState != 0 &&
            (pCreature->m_pStats->m_bIsPC ||
             g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsLeader(
                 pCreature->GetId())))
        {
            m_nAttackedPartyLeaderState = -1;
        }
    }
}
// PC 0x005BBBF0  Xbox 0x001F34A0
unsigned long CSWSCreature::AIActionPhysicalAttacks(CSWSObjectActionNode* pAction)
{
    Vector vTarget;
    BOOL bEngaged;
    float fMaxRange = 0.0f;
    BOOL bCheckRange = TRUE;
    m_pcPathfindInformation->m_fTargetUseRange = 0.0f;
    m_pcPathfindInformation->m_oidUseTarget = OBJECT_INVALID;
    m_nAttackMovementTimer = ATTACK_MOVEMENT_TIMEOUT;

    int nAttackRollResult = CSWSCombatAttackData::ATTACK_RESULT_MISS;
    int nAttackResult = 0;
    int nDamage = 0;
    BOOL bUseAttackResult = (int)pAction->m_pParameter[0];
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[1];
    int nActionType = (int)pAction->m_pParameter[2];
    int nAnimation = (int)pAction->m_pParameter[3];
    int nAnimationTime = (int)pAction->m_pParameter[4];
    int nAttacks = (int)pAction->m_pParameter[5];
    unsigned short nFeat = (unsigned short)(unsigned long)pAction->m_pParameter[6];
    if (bUseAttackResult)
    {
        nAttackResult = (int)pAction->m_pParameter[7];
        nAttackRollResult = (int)pAction->m_pParameter[8];
        nDamage = (int)pAction->m_pParameter[9];
    }

    if (GetInParty())
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        int nMember = pClient->GetSWParty()->GetIndex(pClient->ServerToClientObjectId(GetId()));
        if (nMember >= 0)
        {
#ifdef _XBOX
            CSWPartyMemberData* pMember = pClient->GetSWParty()->GetMemberData(nMember); pMember->SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_ENGAGED);
#else
            CSWParty* pParty = pClient->GetSWParty(); EXOXBOXASSERT(nMember >= 0 && nMember < 3); pParty->m_aPartyMemberData[nMember].SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_ENGAGED);
#endif
        }
    }

    if (GetDead() || GetIsPCDying() || GetDeadTemp() ||
        !(m_nAIState & AI_STATE_CAN_ATTACK) ||
        !(m_nAIState & AI_STATE_CAN_USE_HANDS) || oidTarget == GetId())
    {
        SetLockOrientationToObject(OBJECT_INVALID, FALSE);
        SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
        SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        m_pcCombatRound->ClearAllSpecialAttacks();
        return ACTION_FAILED;
    }

    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    CSWSObject* pTarget = NULL;
    BOOL bTargetDetected = FALSE;
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pTarget = pObject->AsSWSObject();
        BOOL bDeadTemp = FALSE;
        if (pTarget->AsSWSCreature() != NULL)
            bDeadTemp = pTarget->AsSWSCreature()->GetDeadTemp();
        if (!pTarget->GetDead() && !bDeadTemp)
            bTargetDetected = HasTargetBeenDetected(oidTarget, TRUE);
    }
    BOOL bForceJump = FALSE;
    if (bTargetDetected)
    {
        vTarget = pTarget->m_vPosition;
        CSWSArea* pTargetArea = pTarget->GetArea();
        BOOL bChoreographed = GetCombatRound()->ResolveChoreographedState(oidTarget);
        if (bChoreographed)
            nAnimation = CREATURE_ANIMATION_MELEE_SEQUENCE;
        if (pTarget->AsSWSDoor() != NULL)
        {
            float fUseRange = 0.0f;
            m_pcPathfindInformation->m_oidUseTarget = oidTarget;
            GetUseRange(oidTarget, vTarget, fUseRange, TRUE);
            m_pcPathfindInformation->m_fTargetUseRange = fUseRange;
        }
        fMaxRange = MaxAttackRange(oidTarget, bChoreographed);
        float fDesiredRange = DesiredAttackRange(oidTarget, bChoreographed);
        BOOL bLineOfSight = FALSE;
        OBJECT_ID oidHit = OBJECT_INVALID;
        Vector vStart = m_vPosition;
        vStart.m_fZ += NWSCREATURE_ATTACK_SIGHT_HEIGHT;
        Vector vEnd;
        if (pTarget->m_nObjectType != CGameObject::OBJECT_TYPE_DOOR &&
            pTarget->m_nObjectType != CGameObject::OBJECT_TYPE_PLACEABLE)
            vEnd = pTarget->m_vPosition;
        else
        {
            float fUseRange;
            GetUseRange(pTarget->GetId(), vEnd, fUseRange, FALSE);
            vTarget = vEnd;
        }
        Vector vHit;
        vEnd.m_fZ += NWSCREATURE_ATTACK_SIGHT_HEIGHT;
        if (GetArea() != NULL)
        {
            vStart.m_fZ += NWSCREATURE_ATTACK_SIGHT_ENDPOINT_MARGIN;
            vEnd.m_fZ -= NWSCREATURE_ATTACK_SIGHT_ENDPOINT_MARGIN;
            bLineOfSight = GetArea()->ClearLineOfSight(
                vStart, vEnd, &vHit, &oidHit, GetId(), oidTarget,
                RangeWeaponEquipped(), FALSE);
            if (!RangeWeaponEquipped())
            {
                if (bLineOfSight)
                    pTarget->AsSWSCreature();
            }
            if (!bLineOfSight)
            {
                if (equal(m_vLastAttackPosition, m_vPosition) && m_bPlayerCharacter)
                {
                    SendFeedbackMessage(FEEDBACK_ATTACK_LINE_OF_SIGHT_BLOCKED, NULL);
                    m_vLastAttackPosition = Vector();
                    m_oidAttackTarget = OBJECT_INVALID;
                    OBJECT_ID oidNewTarget = GetNearestEnemy(
                        MaxAttackRange(GetId(), FALSE, TRUE), oidTarget, OBJECT_INVALID);
                    if (oidNewTarget != OBJECT_INVALID)
                    {
                        CGameObject* pNewTarget =
                            g_pAppManager->GetServerExoApp()->GetGameObject(oidNewTarget);
                        if (pNewTarget != NULL &&
                            pNewTarget->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                        {
                            InitializeNewAttackTarget(oidNewTarget, pAction);
                            return ACTION_IN_PROGRESS;
                        }
                    }
                    CancelAllCombatModes(1);
                    return ACTION_COMPLETE;
                }
                m_vLastAttackPosition = m_vPosition;
            }
            else
                m_vLastAttackPosition = Vector();
        }

        Vector vDifference = m_vPosition - vTarget;
        Vector vRetreat;
        float fDistanceSquared = vDifference.m_fX * vDifference.m_fX +
                                 vDifference.m_fY * vDifference.m_fY;
        if (fDistanceSquared < fDesiredRange * fDesiredRange - NWSCREATURE_ATTACK_RANGE_TOLERANCE_SQUARED)
        {
            Vector vDirection = normalize(Vector(-vDifference.m_fX, -vDifference.m_fY, 0.0f));
            vRetreat = pTarget->m_vPosition - vDirection * fDesiredRange;
            CWalkHitInfo cHit;
            float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
            float fHalfStep = m_pcPathfindInformation->m_fHeight;
            if (g_pAppManager->GetServerExoApp()->TestDirectLine(
                    GetId(), GetArea()->GetResRef(), m_vPosition, vRetreat,
                    fRadius, fHalfStep, 1, &cHit) != CSWSArea::DIRECT_LINE_CLEAR)
            {
                vRetreat = cHit.m_vHitPosition;
                fDesiredRange = magnitude(pTarget->m_vPosition - vRetreat);
            }
        }

        if (!(pTargetArea == GetArea() && !(fMaxRange * fMaxRange < fDistanceSquared) &&
              (!(fDesiredRange * fDesiredRange - NWSCREATURE_ATTACK_RANGE_TOLERANCE_SQUARED > fDistanceSquared) || GetInParty()) &&
              bLineOfSight))
        {
            BOOL bRanged = RangeWeaponEquipped();
            BOOL bTooClose = FALSE;
            if (fDesiredRange * fDesiredRange - NWSCREATURE_ATTACK_RANGE_TOLERANCE_SQUARED > fDistanceSquared)
                bTooClose = TRUE;
            if (m_bPassiveAttackBehaviour)
            {
                CancelAllCombatModes(1);
                return ACTION_FAILED;
            }
            OBJECT_ID oidArea;
            if (pTargetArea != NULL)
                oidArea = pTargetArea->GetId();
            else
            {
                if (pTarget->AsSWSCreature() == NULL || m_oidEncounter != OBJECT_INVALID)
                {
                    CancelAllCombatModes(1);
                    return ACTION_FAILED;
                }
                CSWSCreature* pTargetCreature = pTarget->AsSWSCreature();
                oidArea = pTargetCreature->m_oidDesiredArea;
                vTarget = pTarget->AsSWSCreature()->m_vDesiredAreaLocation;
            }

            if (!bLineOfSight ||
                !(bForceJump = ResolveMoveToForceJump(pTarget, nFeat)))
            {
                if (pObject->AsSWSDoor() != NULL)
                {
                    float fUseRange;
                    GetUseRange(oidTarget, vTarget, fUseRange, TRUE);
                    fDesiredRange = fUseRange;
                    Vector vActionPoint = pObject->AsSWSDoor()->GetNearestActionPoint(m_vPosition);
                    vTarget = vActionPoint;
                    m_pcPathfindInformation->m_oidUseTarget = oidTarget;
                    m_pcPathfindInformation->m_fTargetUseRange = fUseRange;
                }
                else if (pObject->AsSWSPlaceable() != NULL)
                {
                    float fUseRange;
                    GetUseRange(oidTarget, vTarget, fUseRange, TRUE);
                    fDesiredRange = fUseRange;
                    Vector vActionPoint = pObject->AsSWSPlaceable()->GetNearestActionPoint(m_vPosition);
                    vTarget = vActionPoint;
                    bTooClose = FALSE;
                }
                AddActionToFront(ACTION_PHYSICAL_ATTACKS, pAction->m_nGroupActionId,
                    ACTION_PARAM_INTEGER, &bUseAttackResult, ACTION_PARAM_OBJECT, &oidTarget,
                    ACTION_PARAM_INTEGER, &nActionType, ACTION_PARAM_INTEGER, &nAnimation,
                    ACTION_PARAM_INTEGER, &nAnimationTime, ACTION_PARAM_INTEGER, &nAttacks,
                    ACTION_PARAM_INTEGER, &nFeat, ACTION_PARAM_INTEGER, &nAttackResult,
                    ACTION_PARAM_INTEGER, &nAttackRollResult, ACTION_PARAM_INTEGER, &nDamage,
                    0, NULL, 0, NULL, 0, NULL);
                BOOL bRun = TRUE;
                if (!bTooClose)
                {
                    BOOL bOption = FALSE;
                    float fRange = fDesiredRange;
                    if (bRanged)
                        fRange = fMaxRange;
                    AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, pAction->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
                        ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_FLOAT, &fMaxRange,
                        ACTION_PARAM_INTEGER, &bCheckRange, ACTION_PARAM_INTEGER, &bOption,
                        ACTION_PARAM_INTEGER, &bRanged,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidTarget,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                }
                if (bTooClose)
                {
                    Vector vOrientation;
                    AddMoveToPointActionToFront(pAction->m_nGroupActionId, vRetreat, oidArea,
                        OBJECT_INVALID, FALSE, 0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                        vOrientation, 0, 0, FALSE);

                    if (GetInParty() && fDistanceSquared > NWSCREATURE_ATTACK_MOVE_MESSAGE_DISTANCE_SQUARED)
                    {
                        CClientExoApp* pClient = g_pAppManager->GetClientExoApp(); int nMember = pClient->GetSWParty()->GetIndex(pClient->ServerToClientObjectId(GetId()));
                        if (nMember >= 0)
                        {
#ifdef _XBOX
                            CSWPartyMemberData* pMember = pClient->GetSWParty()->GetMemberData(nMember); pMember->SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_CLOSING_TO_ATTACK);
#else
                            CSWParty* pParty = pClient->GetSWParty(); pParty->m_aPartyMemberData[nMember].SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_CLOSING_TO_ATTACK);
#endif
                        }
                    }
                }
                else
                {
                    float fMoveRange = fDesiredRange;
                    if (bRanged)
                        fMoveRange = fMaxRange;
                    if (pTarget->AsSWSCreature() != NULL)
                    {
                        m_pcPathfindInformation->m_fTargetUseRange = fDesiredRange -
                            pTarget->AsSWSCreature()->GetPathfindInformation()->GetCreaturePersonalSpace();
                        m_pcPathfindInformation->m_oidUseTarget = oidTarget;
                    }
                    Vector vOrientation;
                    AddMoveToPointActionToFront(pAction->m_nGroupActionId, vTarget, oidArea,
                        oidTarget, bRun, fMoveRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                        vOrientation, 0, 0, bRanged);

                    if (GetInParty() && fDistanceSquared > NWSCREATURE_ATTACK_MOVE_MESSAGE_DISTANCE_SQUARED)
                    {
                        CClientExoApp* pClient = g_pAppManager->GetClientExoApp(); int nMember = pClient->GetSWParty()->GetIndex(pClient->ServerToClientObjectId(GetId()));
                        if (nMember >= 0)
                        {
#ifdef _XBOX
                            CSWPartyMemberData* pMember = pClient->GetSWParty()->GetMemberData(nMember); pMember->SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_CLOSING_TO_ATTACK);
#else
                            CSWParty* pParty = pClient->GetSWParty(); pParty->m_aPartyMemberData[nMember].SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_CLOSING_TO_ATTACK);
#endif
                        }
                    }
                }
                goto Done;
            }
        }

        if (m_pcCombatRound != NULL)
        {
            if (g_pAppManager->GetServerExoApp()->GetPauseState(CServerExoAppInternal::PAUSE_TYPE_COMBAT_MASK) || m_pcCombatRound->m_bRoundPaused)
                return ACTION_IN_PROGRESS;
            bEngaged = m_pcCombatRound->ResolveEngagedState(oidTarget);
            BOOL bMaster = GetCombatRound()->ResolveMasterState(oidTarget, bEngaged);
            if (bEngaged)
            {
                if (IsCreature() || (pTarget->AsSWSCreature() != NULL &&
                                    pTarget->AsSWSCreature()->IsCreature()))
                    nAnimation = CREATURE_ANIMATION_MELEE_SEQUENCE;
                if (bMaster)
                {
                    m_pcCombatRound->StartCombatRound(oidTarget, bEngaged, bMaster,
                        nFeat, bUseAttackResult);
                    CSWSCreature* pCreature =
                        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
                    if (pCreature != NULL)
                    {
                        pCreature->m_pcCombatRound->StartCombatRound(GetId(), bEngaged,
                            FALSE, 0, bUseAttackResult);
                        pCreature->m_bResolveInitiative = TRUE;
                    }
                }
            }
            else
            {
                nAnimation = CSWSCombatRound::ATTACK_ANIMATION_DEFAULT;
                m_pcCombatRound->StartCombatRound(oidTarget, FALSE, bMaster, nFeat, bUseAttackResult);
            }
            if (!m_pcCombatRound->m_bRoundStarted)
                return ACTION_IN_PROGRESS;
            if ((nActionType == CSWSCombatRoundAction::ACTION_SPECIAL_ATTACK || bForceJump) &&
                m_nGuardStanceFeat == 0 && m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL)
                m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack)->m_nAttackType =
                    nFeat;
            SetAnimation(nAnimation);
            m_oidAttemptedAttackTarget = oidTarget;
            m_pcCombatRound->SetRoundPaused(TRUE, GetId());
            m_pcCombatRound->SetPauseTimer(nAnimationTime);
            m_pcCombatRound->IncrementNumActionsTaken(1);
            if (bEngaged)
            {
                CSWSCreature* pCreature;
                if (bMaster)
                {
                    pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                        m_pcCombatRound->GetMasterTarget());
                    if (pCreature != NULL)
                    {
                        pCreature->m_pcCombatRound->SetRoundPaused(TRUE, pCreature->m_pcCombatRound->m_oidMaster);
                        pCreature->m_pcCombatRound->SetPauseTimer(nAnimationTime, TRUE);
                    }
                }
                else
                {
                    pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
                    if (pCreature != NULL)
                    {
                        pCreature->m_pcCombatRound->SetRoundPaused(TRUE, pCreature->m_pcCombatRound->m_oidMasterTarget);
                        pCreature->m_pcCombatRound->SetPauseTimer(nAnimationTime);
                    }
                }
            }
            OBJECT_ID oidNewTarget = m_pcCombatRound->m_oidNewAttackTarget;
            if (oidNewTarget != OBJECT_INVALID)
            {
                InitializeNewAttackTarget(oidNewTarget, pAction);
                m_pcCombatRound->m_oidNewAttackTarget = OBJECT_INVALID;
                oidTarget = oidNewTarget;
            }
            SetLockOrientationToObject(oidTarget, FALSE);
            ResolveAttack(oidTarget, nAttacks, nAnimationTime, bUseAttackResult,
                          nAttackResult, nAttackRollResult, nDamage);
            return ACTION_COMPLETE;
        }
    }
    else
        return ACTION_COMPLETE;
    CancelAllCombatModes(1);
    return ACTION_FAILED;
Done:
    return ACTION_COMPLETE;
}
// PC 0x005B6210  Xbox 0x001ED890
unsigned long CSWSCreature::AIActionCombat(CSWSObjectActionNode* pNode)
{
    BOOL bRoundPaused = GetCombatRound()->m_bRoundPaused;
    if (bRoundPaused ||
        g_pAppManager->GetServerExoApp()->GetPauseState(
            CServerExoAppInternal::PAUSE_TYPE_COMBAT_MASK))
    {
        return ACTION_IN_PROGRESS;
    }

    if (GetCombatRound()->m_pCurrentAction != NULL)
    {
        delete GetCombatRound()->m_pCurrentAction;
        GetCombatRound()->m_pCurrentAction = NULL;
    }

    if (GetCombatRound()->GetActionPending() &&
        GetCombatRound()->GetNumActionsTaken() < 1)
    {
        pNode->m_pParameter[0] = NULL;
        CSWSCombatRoundAction* pAction = GetCombatRound()->GetAction();
        if (pAction == NULL)
            return ACTION_IN_PROGRESS;

        unsigned short nAnimation = pAction->m_nAnimation;
        OBJECT_ID oidTarget = pAction->m_oidTarget;
        int nAnimationTime = pAction->m_nAnimationTime;
        int nAttacks = pAction->m_nNumAttacks;
        unsigned char nActionType = pAction->m_nActionType;
        unsigned short nSpecialAttack = pAction->m_nSpecialAttack;
        BOOL bCutsceneAttack = pAction->m_bCutsceneAttack;

        GetCombatRound()->m_pCurrentAction = pAction;
        GetCombatRound()->SetCurrentAction(nActionType);
        if (nActionType != CSWSCombatRoundAction::ACTION_ITEM_CAST_SPELL)
            SetActivity(ACTIVITY_STEALTH, FALSE, 0);

        switch (nActionType)
        {
        case CSWSCombatRoundAction::ACTION_ATTACK:
        case CSWSCombatRoundAction::ACTION_SPECIAL_ATTACK:
        {
            unsigned long nDay = 0;
            unsigned long nTime = 0;
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
                &nDay, &nTime);
            if (bCutsceneAttack)
            {
                AddAttackActions(oidTarget, 0, 0, FALSE, FALSE, TRUE, TRUE, nActionType,
                    nAnimation, nAnimationTime, nAttacks, TRUE,
                    pAction->m_nCutsceneAnimation, pAction->m_nCutsceneAttackResult,
                    pAction->m_nCutsceneDamage);
            }
            else
            {
                AddAttackActions(oidTarget, nSpecialAttack, 0, FALSE, FALSE, TRUE, TRUE,
                    nActionType, nAnimation, nAnimationTime, nAttacks, FALSE,
                    0, CSWSCombatRound::ATTACK_ACTION_OPTION_DEFAULT, 0);
            }
            return ACTION_IN_DELAY;
        }
        case CSWSCombatRoundAction::ACTION_PAUSE:
            GetCombatRound()->SetRoundPaused(TRUE, GetId());
            GetCombatRound()->SetPauseTimer(nAnimationTime);
            return ACTION_IN_PROGRESS;
        case CSWSCombatRoundAction::ACTION_EQUIP_ITEM:
            GetCombatRound()->SetRoundPaused(TRUE, GetId());
            GetCombatRound()->SetPauseTimer(nAnimationTime);
            RunEquip(oidTarget, pAction->m_nInventorySlot, pAction->m_nEquipFlags);
            return ACTION_IN_PROGRESS;
        case CSWSCombatRoundAction::ACTION_UNEQUIP_ITEM:
            GetCombatRound()->SetRoundPaused(TRUE, GetId());
            GetCombatRound()->SetPauseTimer(nAnimationTime);
            RunUnequip(oidTarget, pAction->m_oidTargetRepository, TRUE, NULL,
                       pAction->m_nEquipFlags);
            return ACTION_IN_PROGRESS;
        case CSWSCombatRoundAction::ACTION_CAST_SPELL:
            AddCastSpellActions(pAction->m_nSpellId,
                pAction->m_aSpellParams[0], pAction->m_aSpellParams[1],
                pAction->m_aSpellParams[2], pAction->m_aSpellParams[3],
                pAction->m_vTarget, pAction->m_oidSpellTarget,
                pAction->m_nAttackFlags, pAction->m_bTargetLocation, TRUE,
                pAction->m_bFake, pAction->m_nProjectilePath,
                pAction->m_nEquipFlags, pAction->m_nSpecialAttack,
                pAction->m_nSpellLikeClass, TRUE);
            if (GetCombatRound()->m_pCurrentAction != NULL)
                delete GetCombatRound()->m_pCurrentAction;
            GetCombatRound()->m_pCurrentAction = NULL;
            return ACTION_IN_DELAY;
        case CSWSCombatRoundAction::ACTION_ITEM_CAST_SPELL:
        {
            CGameObject* pTarget = g_pAppManager->GetServerExoApp()->
                GetGameObject(pAction->m_oidSpellTarget);
            if (pTarget != NULL && pTarget->AsSWSObject() != NULL &&
                pTarget->AsSWSCreature() != NULL &&
                pTarget->AsSWSCreature()->GetDead())
                return ACTION_IN_PROGRESS;

            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->
                GetItemByGameObjectID(pAction->m_oidSpellItem);
            if (pItem != NULL)
            {
                CSWItemProperty* pProperty = pItem->GetActiveProperty(
                    pAction->m_nItemProperty);
                if (pProperty != NULL)
                {
                    int nSpell = pProperty->m_nSubtype;
                    int nForceHostile = 0;
                    g_pRules->Get2DArrays()->GetSpells()->GetINTEntry(
                        nSpell, "FORCEHOSTILE", &nForceHostile);
                    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
                    if (pSpell != NULL && pSpell->m_bHostileSetting)
                        SetActivity(ACTIVITY_STEALTH, FALSE, 0);
                    if (nForceHostile <= 0 && pAction->m_oidSpellTarget != GetId())
                        pAction->m_oidSpellTarget = OBJECT_INVALID;
                }
            }
            AddItemCastSpellActions(pAction->m_oidSpellItem,
                pAction->m_nItemProperty, pAction->m_nItemOption,
                pAction->m_vTarget, pAction->m_oidSpellTarget,
                pAction->m_nAttackFlags, pAction->m_bTargetLocation, TRUE, TRUE);
            if (GetCombatRound()->m_pCurrentAction != NULL)
                delete GetCombatRound()->m_pCurrentAction;
            GetCombatRound()->m_pCurrentAction = NULL;
            return ACTION_IN_DELAY;
        }
        case CSWSCombatRoundAction::ACTION_CUTSCENE_MOVE:
        {
            OBJECT_ID oidArea = GetArea()->GetId();
            {
                CGameObject* pTarget = g_pAppManager->GetServerExoApp()->
                    GetGameObject(pAction->m_oidTarget);
                if (pTarget == NULL || pTarget->AsSWSObject() == NULL ||
                    pAction->m_oidTarget == OBJECT_INVALID)
                    goto MoveToPoint;
                BOOL bStopAtUseRange = FALSE;
                BOOL bUseRange = FALSE;
                float fRange = 0.2f;
                BOOL bUsePath = TRUE;
                AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, pNode->m_nGroupActionId,
                    ACTION_PARAM_OBJECT, &pAction->m_oidTarget,
                    ACTION_PARAM_INTEGER, &pAction->m_nEquipFlags,
                    ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_FLOAT, &fRange,
                    ACTION_PARAM_INTEGER, &bUsePath, ACTION_PARAM_INTEGER, &bUseRange,
                    ACTION_PARAM_INTEGER, &bStopAtUseRange,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                Vector vOrientation;
                CSWSObject* pObject = pTarget->AsSWSObject();
                AddMoveToPointActionToFront(pNode->m_nGroupActionId,
                    pObject->m_vPosition, oidArea, pAction->m_oidTarget,
                    pAction->m_nEquipFlags, 0.2f, 0.1f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                    vOrientation, 0, 0, FALSE);
                if (GetCombatRound()->m_pCurrentAction != NULL)
                {
                    delete GetCombatRound()->m_pCurrentAction;
                    GetCombatRound()->m_pCurrentAction = NULL;
                    return ACTION_IN_DELAY;
                }
                goto Done;
            }
MoveToPoint:
            {
                BOOL bStopAtUseRange = FALSE;
                float fRange = 0.2f;
                OBJECT_ID oidMoveTarget = OBJECT_INVALID;
                AddActionToFront(ACTION_CHECK_MOVE_TO_POINT_RADIUS, pNode->m_nGroupActionId,
                    ACTION_PARAM_FLOAT, &pAction->m_vTarget.m_fX,
                    ACTION_PARAM_FLOAT, &pAction->m_vTarget.m_fY,
                    ACTION_PARAM_FLOAT, &pAction->m_vTarget.m_fZ,
                    ACTION_PARAM_OBJECT, &oidArea, ACTION_PARAM_OBJECT, &oidMoveTarget,
                    ACTION_PARAM_INTEGER, &pAction->m_nEquipFlags,
                    ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_INTEGER, &bStopAtUseRange,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                Vector vOrientation;
                AddMoveToPointActionToFront(pNode->m_nGroupActionId,
                    pAction->m_vTarget, oidArea, OBJECT_INVALID,
                    pAction->m_nEquipFlags, 0.2f, 0.1f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                    vOrientation, 0, 0, FALSE);
                if (GetCombatRound()->m_pCurrentAction != NULL)
                    delete GetCombatRound()->m_pCurrentAction;
            }
Done:
            GetCombatRound()->m_pCurrentAction = NULL;
            return ACTION_IN_DELAY;
        }
        default:
            return ACTION_IN_PROGRESS;
        }
    }

    GetCombatRound()->GetActionPending();
    if (!GetCombatRound()->m_bRoundStarted)
        return ACTION_COMPLETE;
    return ACTION_IN_PROGRESS;
}
// PC 0x005B6980  Xbox 0x001EE060
void CSWSCreature::CreateNewAttackActions(BOOL bFindNewTarget,
                                         BOOL bCheckCleaveRange,
                                         OBJECT_ID oidKilledCreature)
{
    BOOL bValidTarget = FALSE;
    OBJECT_ID oidTarget;
    if (bCheckCleaveRange)
    {
        oidTarget = m_oidAttemptedSpellTarget;
    }
    else
    {
        oidTarget = m_pcCombatRound->m_oidRoundTarget;
    }

    if (oidTarget != OBJECT_INVALID)
    {
        if (m_pcCombatRound->m_pScheduledActions->GetHeadPos() == NULL)
        {
            bValidTarget = TRUE;
            CGameObject* pObject =
                g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
            if (pObject != NULL)
            {
                if (pObject->AsSWSCreature() != NULL)
                {
                    CSWSCreature* pTarget = pObject->AsSWSCreature();
                    if (!pTarget->GetDead() && !pTarget->GetDeadTemp() &&
                        !GetDead() && !GetDeadTemp())
                    {
                        if (GetReputation(oidTarget, FALSE) >
                            CSWSObject::MAX_HOSTILE_REPUTATION)
                        {
                            bValidTarget = FALSE;
                        }
                        else if (bCheckCleaveRange)
                        {
                            Vector vDelta = pTarget->m_vPosition - m_vPosition;
                            float fRange = MaxCleaveRange(pTarget->GetId(), FALSE, TRUE);
                            if (vDelta.m_fX * vDelta.m_fX +
                                vDelta.m_fY * vDelta.m_fY +
                                vDelta.m_fZ * vDelta.m_fZ > fRange * fRange)
                            {
                                bValidTarget = FALSE;
                            }
                        }
                    }
                    else
                    {
                        bValidTarget = FALSE;
                    }
                }
            }
            else
            {
                m_pcCombatRound->m_oidRoundTarget = OBJECT_INVALID;
                bValidTarget = FALSE;
            }
        }
    }

    if ((oidTarget == OBJECT_INVALID &&
         m_pcCombatRound->m_pScheduledActions->GetHeadPos() == NULL) ||
        bFindNewTarget)
    {
        CSWSCreature* pKilledCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidKilledCreature);
        OBJECT_ID oidNewTarget = OBJECT_INVALID;
        if (pKilledCreature != NULL)
        {
            oidNewTarget = pKilledCreature->GetNearestEnemy(
                MaxCleaveRange(GetId(), FALSE, TRUE), GetId(), GetId());
        }
        if (oidNewTarget == OBJECT_INVALID)
        {
            oidNewTarget = GetNearestEnemy(MaxCleaveRange(GetId(), FALSE, TRUE),
                                           GetId(), OBJECT_INVALID);
        }
        if (oidNewTarget != OBJECT_INVALID)
        {
            CGameObject* pObject =
                g_pAppManager->GetServerExoApp()->GetGameObject(oidNewTarget);
            if (pObject->AsSWSCreature() == NULL)
            {
                CancelAllCombatModes(1);
                return;
            }
            InitializeNewAttackTarget(oidNewTarget, NULL);
            oidTarget = oidNewTarget;
            g_pAppManager->GetClientExoApp()->SetLastTarget(
                g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
                    oidNewTarget), TRUE);
        }
        else
        {
            CancelAllCombatModes(1);
            return;
        }
    }
    else if (!bValidTarget)
    {
        return;
    }

    m_pcCombatRound->AddAttackAction(oidTarget, 0, 0,
                                    CSWSCombatRound::ATTACK_ACTION_TIME, 1);
    if (m_oidAttemptedMoveToTarget == oidTarget)
    {
        m_oidAttemptedMoveToTarget = OBJECT_INVALID;
    }
}
// PC 0x005B6C40  Xbox 0x001EE360
void CSWSCreature::ResolveRangedAnimations(CSWSObject* pTarget,
                                         int nAnimationLength,
                                         BOOL bForceReaction)
{
    if (pTarget != NULL)
    {
        int nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(nCurrentAttack);
        pAttack->m_nAnimationLength = (unsigned short)nAnimationLength;
        pAttack->m_nReactionDelay = 0;
        m_pcCombatRound->DecrementRoundLength(nAnimationLength);

        CSWSCreature* pCreature = pTarget->AsSWSCreature();
        if (pCreature != NULL)
        {
            m_pcCombatRound->m_bTargetDebilitated = pCreature->IsDebilitated();
            if (!bForceReaction && !pCreature->IsLightsaberEquipped() &&
                !pCreature->IsSpellCastingAnimation(CREATURE_ANIMATION_CURRENT) &&
                pCreature->GetCombatRound()->m_bEngaged)
            {
                pAttack->m_nReactionAnimation = CREATURE_ANIMATION_DODGE;
            }
            else
            {
                pAttack->m_nReactionAnimation = CREATURE_ANIMATION_COMBAT_READY;
            }

            if (pCreature->IsDebilitated())
            {
                pAttack->m_nReactionAnimation = CREATURE_ANIMATION_COMBAT_READY;
            }
            else
            {
                OBJECT_ID oidAttacker = GetId();
                CSWSCreature* pTargetCreature = pTarget->AsSWSCreature();
                CSWSCombatRound* pTargetRound = pTargetCreature->GetCombatRound();
                if (pTargetRound->CheckActionLengthAtTime(
                        oidAttacker, nAnimationLength, 0) &&
                    m_pcCombatRound->m_bEngaged)
                {
                    SetCombatReactionTime(nCurrentAttack, nAnimationLength, 0);
                    pCreature->SetAnimation(pAttack->m_nReactionAnimation);
                    pCreature->GetCombatRound()->DecrementRoundLength(
                        nAnimationLength);
                }
            }
        }
    }
}
// PC 0x005B6DB0  Xbox 0x001EE4D0
void CSWSCreature::ResolveRangedHit(CSWSObject* pTarget)
{
    if (pTarget != NULL)
    {
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);

        if (IsAttackResultHit(pAttack->m_nAttackResult))
        {
            pAttack->m_nReactionAnimation = CREATURE_ANIMATION_DAMAGE;
        }
        else if (IsAttackResultParried(pAttack->m_nAttackResult))
        {
            pAttack->m_nReactionAnimation = CREATURE_ANIMATION_PARRY;
        }

        const Vector& vTargetPosition = pTarget->m_vPosition;

        pAttack->m_vRangedTarget = vTargetPosition;

        Vector vDelta;
        vDelta.m_fX = vTargetPosition.m_fX - m_vPosition.m_fX;
        vDelta.m_fY = vTargetPosition.m_fY - m_vPosition.m_fY;
        vDelta.m_fZ = vTargetPosition.m_fZ - m_vPosition.m_fZ;
        pAttack->m_nReactionDelay =
            (unsigned short)(magnitude(vDelta) * 23.809525f);
    }
}
// PC 0x005B6E90  Xbox 0x001EE5C0
void CSWSCreature::ResolveRangedMiss(CSWSObject* pTarget)
{
    if (pTarget != NULL)
    {
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);

        pAttack->m_vRangedTarget = ResolveProjectileMissLocation(pTarget);
        pAttack->m_nReactionDelay =
            (unsigned short)CalculateProjectileTimeToTarget(
                pAttack->m_vRangedTarget, FALSE);
    }
}
// PC 0x005B4AA0  Xbox 0x001EBFD0
Vector CSWSCreature::ResolveProjectileMissLocation(CSWSObject* pTarget)
{
    Vector vHit;
    if (pTarget != NULL)
    {
        float fMissRadius = 0.6f * 0.6667f;
        float fMissSpread = 1.0f;
        if (pTarget->AsSWSCreature() != NULL)
        {
            fMissRadius = pTarget->AsSWSCreature()
                              ->GetPathfindInformation()->m_fPersonalSpace * 0.6667f;

            CSWSCreature* pTargetCreature = pTarget->AsSWSCreature();
            CSWSCreature* pCombatTarget = pTarget->AsSWSCreature();
            if (pCombatTarget->m_pcCombatRound->GetAttack(
                    pCombatTarget->m_pcCombatRound->m_nCurrentAttack)->m_nAttackResult ==
                CSWSCombatAttackData::ATTACK_RESULT_WIDE_MISS)
            {
                fMissSpread = (float)(rand() % 3 + rand() % 3 + rand() % 3);
            }
        }

        Vector vDelta = m_vPosition - pTarget->m_vPosition;
        Vector vDirection = normalize(vDelta);
        Vector vSide = cross(vDirection, Vector(0.0f, 0.0f, 1.0f));
        if (rand() % 2)
        {
            vSide = -vSide;
        }
        vSide = vSide * fMissSpread;
        Vector vMiss = pTarget->m_vPosition + vSide * fMissRadius;
        float fHeightRange = (vDelta * vDelta) * 1.5f / 100.0f;
        float fRandomHeight = (float)(rand() % 1000) / 1000.0f;
        float fHeightOffset = 1.5f - fHeightRange / 1.5f;
        fHeightOffset += fRandomHeight * fHeightRange * 0.75f;
        vMiss.m_fZ += fHeightOffset;

        Vector vStart = m_vPosition;
        vStart.m_fZ += 1.5f;
        Vector vRay = normalize(vMiss - vStart);
        Vector vEnd = vStart + vRay * 1000.0f;
        Vector vIntersection;
        OBJECT_ID oidHit = OBJECT_INVALID;
        if (GetArea()->ClearLineOfSight(vStart, vEnd, &vIntersection, &oidHit,
                                        GetId(), pTarget->GetId(), TRUE, TRUE))
        {
            vHit = vEnd;
        }
        else
        {
            vHit = vIntersection;
        }
    }
    return vHit;
}
// PC 0x005B4E30  Xbox 0x001EC400
BOOL CSWSCreature::ResolveProjectileMissImpact(const Vector& vImpact, int nDelay)
{
    CGameEffect* pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
    pEffect->SetCreator(m_nId);
    pEffect->SetInteger(0, CSWSEffectListHandler::VFX_COM_BLASTER_IMPACT_GROUND);
    pEffect->SetFloat(0, vImpact.m_fX);
    pEffect->SetFloat(1, vImpact.m_fY);
    pEffect->SetFloat(2, vImpact.m_fZ);
    OBJECT_ID oidArea = GetArea()->GetId();
    OBJECT_ID oidSelf = m_nId;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    return pServer->GetServerAIMaster()->AddEventDeltaTime(
        0, nDelay, oidSelf, oidArea, CServerAIMaster::EVENT_APPLY_EFFECT, pEffect);
}
// Dead code: not in the PC executable
int CSWSCreature::GetWeaponImpactHits(int nWeapon)
{
    CExoString sRow(nWeapon);
    int nHits = 0;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = p2DArrays->m_pCombatAnimations;
    CExoString sColumn("Hits");

    pTable->GetINTEntry(sRow, sColumn, &nHits);
    return nHits;
}
// PC 0x005B4F30  Xbox 0x001EC500
int CSWSCreature::GetWeaponImpactTime(int nWeapon, int nImpact)
{
    CExoString sColumn(nWeapon);
    int nTime = 0;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = p2DArrays->m_pCombatAnimations;

    pTable->GetINTEntry(sColumn, nImpact + 1, &nTime);
    return nTime;
}
// PC 0x005B4FB0  Xbox 0x001EC580
CExoString CSWSCreature::GetWeaponDischargeRow(int nWeapon)
{
    CExoString sRow(nWeapon);
    BOOL bDroid = FALSE;
    {
        CExoString sColumn("Droid");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pWeaponDischarge);
        C2DA* pTable = p2DArrays->m_pWeaponDischarge;

        pTable->GetINTEntry(sRow, sColumn, &bDroid);
    }

    if (bDroid)
    {
        CExoString sWeapon(nWeapon);
        CExoString sRace;
        CExoString sPrefix;

        {
            CExoString sColumn("RACE");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pTable = p2DArrays->m_pAppearance;

            pTable->GetCExoStringEntry(m_cAppearanceInfo.m_nAppearance, sColumn, &sRace);
        }
        {
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pDroidDischarge);
            C2DA* pTable = p2DArrays->m_pDroidDischarge;

            pTable->GetCExoStringEntry(sRace, sWeapon, &sPrefix);
        }
        sRow = sPrefix + "_" + sRow;
    }
    else if (m_cAppearanceInfo.m_nAppearance == 3)
    {
        sRow = CExoString("3_") + CExoString(nWeapon);
    }

    return sRow;
}
// PC 0x005B5230  Xbox 0x001EC810
int CSWSCreature::GetWeaponDischargeShots(int nWeapon)
{
    CExoString sRow = GetWeaponDischargeRow(nWeapon);
    int nShots = 0;
    {
        CExoString sColumn("Shots");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pWeaponDischarge);
        C2DA* pTable = p2DArrays->m_pWeaponDischarge;

        pTable->GetINTEntry(sRow, sColumn, &nShots);
    }
    return nShots;
}
// PC 0x005B52E0  Xbox 0x001EC8D0
int CSWSCreature::GetWeaponHitShots(int nWeapon)
{
    CExoString sRow = GetWeaponDischargeRow(nWeapon);
    int nShots = 0;
    {
        CExoString sColumn("Hits");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pWeaponDischarge);
        C2DA* pTable = p2DArrays->m_pWeaponDischarge;

        pTable->GetINTEntry(sRow, sColumn, &nShots);
    }
    return nShots;
}
// PC 0x005B5390  Xbox 0x001EC990
int CSWSCreature::GetWeaponDischargeTime(int nWeapon, int nDischarge)
{
    CExoString sRow = GetWeaponDischargeRow(nWeapon);
    int nTime = 0;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pWeaponDischarge);
    C2DA* pTable = p2DArrays->m_pWeaponDischarge;

    pTable->GetINTEntry(sRow, nDischarge + 4, &nTime);
    return nTime;
}
// PC 0x005B5420  Xbox 0x001ECA30
int CSWSCreature::GetWeaponDischargeHand(int nWeapon, int nDischarge)
{
    CExoString sRow = GetWeaponDischargeRow(nWeapon);
    CExoString sSwitchMask;
    {
        CExoString sColumn("SwitchMask");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pWeaponDischarge);
        C2DA* pTable = p2DArrays->m_pWeaponDischarge;

        pTable->GetCExoStringEntry(sRow, sColumn, &sSwitchMask);
    }
    return sSwitchMask.SubString(nDischarge, 1).AsINT();
}
// PC 0x005B6F30  Xbox 0x001EE670
void CSWSCreature::SignalRangedDamage(OBJECT_ID oidTarget)
{
    int nAttack = m_pcCombatRound->m_nCurrentAttack;
    CSWSCombatAttackData* pAttack = m_pcCombatRound->GetAttack(nAttack);
    int nTime = pAttack->m_nReactionDelay;
    CSWSCombatSubAttack subAttack = pAttack->GetTopSubAttack();
    BOOL bHit = subAttack.m_bHit;
    int nWeaponHand = subAttack.m_nDischargeHand;
    BOOL bAttacked = subAttack.m_bAttacked;
    CServerAIMaster* pAIMaster =
        g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    if (bAttacked)
    {
        pAIMaster->AddEventDeltaTime(0, nAttack, GetId(), oidTarget,
            CServerAIMaster::EVENT_ON_MELEE_ATTACKED, pAttack);
    }
    int nEffect;
    CExoArrayList<CSWCCMessageData*>& lstFeedback = pAttack->m_alstPendingFeedback;
    for (nEffect = 0; nEffect < lstFeedback.num; nEffect++)
    {
        pAIMaster->AddEventDeltaTime(0, nTime, GetId(), oidTarget,
            CServerAIMaster::EVENT_FEEDBACK_MESSAGE, lstFeedback[nEffect]);
    }
    lstFeedback.num = 0;
    if (bHit)
    {
        BOOL bReflected = FALSE;
        BOOL bDeflected = FALSE;
        CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->
            GetCreatureByGameObjectID(oidTarget);
        if (IsAttackResultParried(pAttack->m_nAttackResult) && pTarget != NULL)
        {
            if (pAttack->m_nAttackResult == CSWSCombatAttackData::ATTACK_RESULT_PARRIED ||
                pAttack->m_nAttackResult == CSWSCombatAttackData::ATTACK_RESULT_WIDE_MISS)
            {
                bDeflected = TRUE;
            }
            else
            {
                bReflected = TRUE;
            }
        }
        if (bDeflected)
        {
                Vector vMiss = pTarget->ResolveProjectileMissLocation(this);
                int nMissTime = pTarget->CalculateProjectileTimeToTarget(vMiss, FALSE);
                pTarget->ResolveProjectileMissImpact(vMiss, nMissTime);
                pAttack->m_vRangedTarget = vMiss;
                pAttack->m_nMissedBy = nMissTime;
        }
        else
        {
            CGameEffect* pDamage = new CGameEffect;
            pDamage->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE;
            pDamage->m_nSubType = (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
                                 CGameEffect::DURATION_TYPE_INSTANTANEOUS;
            pDamage->SetCreator(GetId());
            pDamage->SetNumIntegers(CSWSEffectListHandler::APPLIED_DAMAGE_INTEGER_COUNT);
            for (int nDamage = 0; nDamage < CSWSEffectListHandler::APPLIED_DAMAGE_TYPE_COUNT; nDamage++)
            {
                pDamage->SetInteger(nDamage, pAttack->m_nDamage[nDamage]);
            }
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_ANIMATION_DELAY, nTime);
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_MELEE, 1);
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_RANGED, 1);
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_COMBAT, 1);
            if (bReflected)
            {
                if (pTarget != NULL)
                {
                    int nBaseDamage = pAttack->m_nDamage[CSWSCombatAttackData::BASE_DAMAGE_INDEX];
                    int nResistedDamage = DoDamageResistance(this, nBaseDamage, GetDamageFlags(), FALSE, TRUE, TRUE);
                    int nDamage = DoDamageImmunity(this, nResistedDamage, GetDamageFlags(), FALSE, TRUE);
                    pDamage->SetInteger(Log_Base2(GetDamageFlags()), nDamage);
                    pDamage->SetInteger(CSWSCombatAttackData::BASE_DAMAGE_INDEX, nDamage);
                    pAIMaster->AddEventDeltaTime(0, nTime * 2, oidTarget, GetId(),
                        CServerAIMaster::EVENT_APPLY_EFFECT, pDamage);
                }
            }
            else
            {
                pAIMaster->AddEventDeltaTime(0, nTime, GetId(), oidTarget,
                    CServerAIMaster::EVENT_APPLY_EFFECT, pDamage);
            }
        }
        CExoArrayList<CGameEffect*>& lstEffects = pAttack->m_lstEffects;
        for (nEffect = 0; nEffect < lstEffects.num; nEffect++)
        {
            pAIMaster->AddEventDeltaTime(0, nTime, GetId(), oidTarget,
                CServerAIMaster::EVENT_APPLY_EFFECT, lstEffects[nEffect]);
            if (lstEffects[nEffect]->m_nType == CSWSEffectListHandler::EFFECT_SETSTATE)
            {
                SetAttackSummaryFeedbackEffectData(lstEffects[nEffect]->GetInteger(0), oidTarget);
            }
            lstEffects[nEffect] = NULL;
        }
        lstEffects.num = 0;
        CExoArrayList<unsigned long>& lstSpellImpacts = pAttack->m_lstSpellImpacts;
        for (nEffect = 0; nEffect < lstSpellImpacts.num; nEffect++)
        {
            pAIMaster->AddEventDeltaTime(0, nTime, GetId(), GetId(),
                CServerAIMaster::EVENT_ITEM_ON_HIT_SPELL_IMPACT,
                (void*)lstSpellImpacts[nEffect]);
        }
        lstSpellImpacts.num = 0;
    }
    else
    {
        ResolveProjectileMissImpact(pAttack->m_vRangedTarget, nTime);
    }
    ResolveSafeProjectile(nAttack, nTime, bHit, nWeaponHand);
}
// PC 0x005B7400  Xbox 0x001EEB30
inline int CSWSCreature::SetAttackResult(int nAttackResult)
{
    int nResult = nAttackResult;

    if (nAttackResult == -1)
    {
        nResult = m_nAttackResult;
        if (nResult == 0)
        {
            m_nAttackResult = 0;
        }
        else if (nResult == 1)
        {
            m_nAttackResult = 1;
        }
        else if (nResult == 2)
        {
            m_nAttackResult = 2;
        }
        return nResult;
    }

    if (IsAttackResultHit(nAttackResult))
    {
        m_nAttackResult = 0;
    }
    else if (IsAttackResultMiss(nAttackResult))
    {
        m_nAttackResult = 1;
    }
    else if (nAttackResult >= CSWSCombatAttackData::ATTACK_RESULT_PARRIED && nAttackResult <= CSWSCombatAttackData::ATTACK_RESULT_WIDE_MISS)
    {
        m_nAttackResult = 2;
    }

    return nResult;
}
// PC 0x005B7470  Xbox 0x001EEBA0
void CSWSCreature::ResolveMeleeAnimations(int nAttackNumber, int nTotalAttacks,
                                          CSWSObject* pTarget,
                                          int nAnimationLength,
                                          BOOL bTimeAnimation)
{
    if (pTarget == NULL)
    {
        return;
    }

    int nCurrentAttack = m_pcCombatRound->m_nCurrentAttack;
    CSWSCombatAttackData* pAttack = GetCombatRound()->GetAttack(nCurrentAttack);
    pAttack->m_nAnimationLength = nAnimationLength;
    m_pcCombatRound->DecrementRoundLength(nAnimationLength);

    CSWSCreature* pCreature = pTarget->AsSWSCreature();
    if (pCreature == NULL)
    {
        return;
    }

    if (IsAttackResultHit(pAttack->m_nAttackResult))
    {
        pAttack->m_nReactionAnimation = CREATURE_ANIMATION_DAMAGE;
    }
    else if (IsAttackResultParried(pAttack->m_nAttackResult))
    {
        pAttack->m_nReactionAnimation = CREATURE_ANIMATION_PARRY;
    }
    else if (IsAttackResultMiss(pAttack->m_nAttackResult))
    {
        pAttack->m_nReactionAnimation = CREATURE_ANIMATION_DODGE;
    }

    m_pcCombatRound->m_bTargetDebilitated = pCreature->IsDebilitated();

    if (!pCreature->IsDebilitated() &&
        (pCreature->GetCombatRound()->CheckActionLengthAtTime(
             GetId(), nAnimationLength, 0) ||
         bTimeAnimation) &&
        m_pcCombatRound->m_bEngaged)
    {
        SetCombatReactionTime(nCurrentAttack, nAnimationLength, 0);
        pCreature->SetAnimation(pAttack->m_nReactionAnimation);
        pCreature->GetCombatRound()->DecrementRoundLength(nAnimationLength);
    }
    else
    {
        pAttack->m_nReactionAnimation = CSWSObject::ANIMATION_COMBAT_READY;
    }
}

// Dead code: not in the PC executable
void CSWSCreature::SetCombatPaused(OBJECT_ID oidPauser, int nTime)
{
    m_pcCombatRound->SetRoundPaused(TRUE, oidPauser);
    m_pcCombatRound->SetPauseTimer(nTime);
}
// PC 0x005B75D0  Xbox 0x001EED00
void CSWSCreature::SignalMeleeDamage(OBJECT_ID oidTarget, int nAttacks)
{
    CServerAIMaster* pAIMaster =
        g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    CSWSCombatRound* pCombatRound = m_pcCombatRound;
    int nTime = 0;
    int nAttack;
    for (nAttack = 0; nAttack < nAttacks; nAttack++)
    {
        CSWSCombatAttackData* pAttack = pCombatRound->GetAttack(nAttack);
        pAIMaster->AddEventDeltaTime(0, nAttack, GetId(), oidTarget,
                                   CServerAIMaster::EVENT_ON_MELEE_ATTACKED,
                                   pAttack);

        m_pcCombatRound->GetAttack(nAttack);
        if (IsAttackResultHit(pAttack->m_nAttackResult))
        {
            CGameEffect* pDamage = new CGameEffect;
            unsigned short nSubType = pDamage->m_nSubType;
            pDamage->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE;
            pDamage->m_nSubType = (nSubType & ~CGameEffect::DURATION_MASK) |
                                 CGameEffect::DURATION_TYPE_INSTANTANEOUS;
            pDamage->SetCreator(GetId());
            pDamage->SetNumIntegers(CSWSEffectListHandler::APPLIED_DAMAGE_INTEGER_COUNT);
            for (int nDamage = 0; nDamage < CSWSEffectListHandler::APPLIED_DAMAGE_TYPE_COUNT; nDamage++)
            {
                pDamage->SetInteger(nDamage, pAttack->m_nDamage[nDamage]);
            }
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_FROM_ATTACK, 1);
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_ANIMATION_DELAY,
                                pAttack->m_nAnimationLength / 2);
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_MELEE, 1);
            pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_COMBAT, 1);
            pAIMaster->AddEventDeltaTime(0, nTime, GetId(), oidTarget,
                                       CServerAIMaster::EVENT_APPLY_EFFECT, pDamage);
            int nEffect;
            CExoArrayList<CSWCCMessageData*>& lstFeedback = pAttack->m_alstPendingFeedback;
            for (nEffect = 0; nEffect < lstFeedback.num; nEffect++)
            {
                pAIMaster->AddEventDeltaTime(0, nTime, GetId(), oidTarget,
                    CServerAIMaster::EVENT_FEEDBACK_MESSAGE,
                    lstFeedback[nEffect]);
            }
            lstFeedback.num = 0;
            CExoArrayList<CGameEffect*>& lstEffects = pAttack->m_lstEffects;
            for (nEffect = 0; nEffect < lstEffects.num; nEffect++)
            {
                CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->
                    GetCreatureByGameObjectID(oidTarget);
                if (pTarget != NULL)
                {
                    pTarget->ApplyEffect(lstEffects[nEffect]);
                }
                else
                {
                    pAIMaster->AddEventDeltaTime(0, nTime, GetId(), oidTarget,
                        CServerAIMaster::EVENT_APPLY_EFFECT,
                        lstEffects[nEffect]);
                }
                lstEffects[nEffect] = NULL;
            }
            lstEffects.num = 0;
            CExoArrayList<unsigned long>& lstSpellImpacts = pAttack->m_lstSpellImpacts;
            for (nEffect = 0; nEffect < lstSpellImpacts.num; nEffect++)
            {
                pAIMaster->AddEventDeltaTime(0, nTime, GetId(), GetId(),
                    CServerAIMaster::EVENT_ITEM_ON_HIT_SPELL_IMPACT,
                    (void*)lstSpellImpacts[nEffect]);
            }
            lstSpellImpacts.num = 0;
        }
        else
        {
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            if (pClient->ServerToClientObjectId(GetId()) == pClient->GetPlayerCreatureId())
            {
                pClient->AddFloatyText(pClient->ServerToClientObjectId(oidTarget),
                                  CClientExoApp::FLOATY_TEXT_MISS, 0);
            }
        }
        nTime += pAttack->m_nReactionAnimationLength / 2;
    }
}
// Dead code: not in the PC executable
BOOL CSWSCreature::IsAttackSuccessful(int nAttackResult)
{
    BOOL bHit = FALSE;

    if (nAttackResult == -1)
    {
        if (m_nAttackResult == 0)
        {
            bHit = TRUE;
        }
        return bHit;
    }

    if (nAttackResult > 0 && nAttackResult <= ATTACK_RESULT_AUTOMATIC_HIT)
    {
        bHit = TRUE;
    }

    return bHit;
}
// Dead code: not in the PC executable
BOOL CSWSCreature::IsAttackMiss(int nAttackResult)
{
    BOOL bMiss = FALSE;

    if (nAttackResult == -1)
    {
        if (m_nAttackResult == 1)
        {
            bMiss = TRUE;
        }
        return bMiss;
    }

    if (nAttackResult >= CSWSCombatAttackData::ATTACK_RESULT_MISS && nAttackResult <= ATTACK_RESULT_ATTACK_FAILED)
    {
        bMiss = TRUE;
    }

    return bMiss;
}
// Dead code: not in the PC executable
BOOL CSWSCreature::IsAttackParried(int nAttackResult)
{
    BOOL bParried = FALSE;

    if (nAttackResult == -1)
    {
        if (m_nAttackResult == 2)
        {
            bParried = TRUE;
        }
        return bParried;
    }

    if (nAttackResult >= CSWSCombatAttackData::ATTACK_RESULT_PARRIED && nAttackResult <= CSWSCombatAttackData::ATTACK_RESULT_WIDE_MISS)
    {
        bParried = TRUE;
    }

    return bParried;
}
// PC 0x005B5510  Xbox 0x001ECB30
BOOL CSWSCreature::IsAttackResultHit(int nAttackResult)
{
    BOOL bHit = FALSE;

    if (nAttackResult == -1)
    {
        if (m_nAttackResult == 0)
        {
            bHit = TRUE;
        }
        return bHit;
    }

    if (nAttackResult > 0 && nAttackResult <= ATTACK_RESULT_AUTOMATIC_HIT)
    {
        bHit = TRUE;
    }

    return bHit;
}
// PC 0x005B5540  Xbox 0x001ECB60
BOOL CSWSCreature::IsAttackResultMiss(int nAttackResult)
{
    BOOL bMiss = FALSE;

    if (nAttackResult == -1)
    {
        if (m_nAttackResult == 1)
        {
            bMiss = TRUE;
        }
        return bMiss;
    }

    if (nAttackResult >= CSWSCombatAttackData::ATTACK_RESULT_MISS && nAttackResult <= ATTACK_RESULT_ATTACK_FAILED)
    {
        bMiss = TRUE;
    }

    return bMiss;
}
// PC 0x005B5570  Xbox 0x001ECB90
BOOL CSWSCreature::IsAttackResultParried(int nAttackResult)
{
    BOOL bParried = FALSE;

    if (nAttackResult == -1)
    {
        if (m_nAttackResult == 2)
        {
            bParried = TRUE;
        }
        return bParried;
    }

    if (nAttackResult >= CSWSCombatAttackData::ATTACK_RESULT_PARRIED && nAttackResult <= CSWSCombatAttackData::ATTACK_RESULT_WIDE_MISS)
    {
        bParried = TRUE;
    }

    return bParried;
}
// PC 0x005B55A0  Xbox 0x001ECBC0
BOOL CSWSCreature::IsSpellCastingAnimation(unsigned short nAnimation)
{
    if ((int)nAnimation == CREATURE_ANIMATION_DEFAULT)
    {
        nAnimation = (unsigned short)m_nAnimation;
    }

    BOOL bSpellCastingAnimation = FALSE;
    int nSpellCastingAnimation = nAnimation;

    if (nSpellCastingAnimation <= 10071)
    {
        if (nSpellCastingAnimation >= 10070)
        {
            bSpellCastingAnimation = TRUE;
        }
        else if (nSpellCastingAnimation >= CREATURE_ANIMATION_CONJURE_1)
        {
            if (nSpellCastingAnimation <= CREATURE_ANIMATION_SPELLCAST_4)
            {
                bSpellCastingAnimation = TRUE;
            }
            else if (nSpellCastingAnimation != CREATURE_ANIMATION_THROW_SABER_LOOP)
            {
                return bSpellCastingAnimation;
            }
            else
            {
                bSpellCastingAnimation = TRUE;
            }
        }
    }
    else if (nSpellCastingAnimation == CREATURE_ANIMATION_SPELLCAST_11 ||
             nSpellCastingAnimation == CREATURE_ANIMATION_CONJURE_3)
    {
        bSpellCastingAnimation = TRUE;
    }

    return bSpellCastingAnimation;
}
// PC 0x005B5600  Xbox 0x001ECC20
void CSWSCreature::SetCombatReactionTime(int nAttack, int nTime,
                                         int nReactionDelay)
{
    m_pcCombatRound->GetAttack(nAttack)->m_nReactionAnimationLength = nTime;
    m_pcCombatRound->GetAttack(nAttack)->m_nReactionDelay = nReactionDelay;
}
// PC 0x005B5640  Xbox 0x001ECC60
int CSWSCreature::CalculateMaxElementalDamage(CSWSObject* pObject, BOOL)
{
    if (pObject == NULL || pObject->m_bPlotObject)
    {
        return 0;
    }

    int nElementalDamage = 0;

    return GetTotalEffectBonus(EFFECT_BONUS_DAMAGE, pObject, nElementalDamage, TRUE, TRUE, 0, 0, EFFECT_BONUS_FILTER_ALL,
                               EFFECT_BONUS_FILTER_ALL, FALSE);
}
// PC 0x005B78E0  Xbox 0x001EF000
BOOL CSWSCreature::IsProjectileParryable(CSWSObject* pTarget, BOOL bRangedAttack,
                                       BOOL bCheckShield, int& nShield,
                                       int nWeaponHand)
{
    BOOL bResult = FALSE;
    CSWSCombatAttackData* pAttack =
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
    if (pTarget->AsSWSCreature() != NULL && pAttack->m_bRangedAttack)
    {
        CSWSCreature* pCreature = pTarget->AsSWSCreature();
        if ((pCreature->m_pStats->HasFeat(CSWFeat::FEAT_JEDI_DEFENSE) ||
             pCreature->m_pStats->HasFeat(CSWFeat::FEAT_ADVANCED_JEDI_DEFENSE) ||
             pCreature->m_pStats->HasFeat(CSWFeat::FEAT_MASTER_JEDI_DEFENSE)) &&
            !pCreature->IsDebilitated())
        {
            if (pCreature->GetClientCreature() != NULL &&
                pCreature->IsLightsaberEquipped() &&
                !pCreature->m_bLightsaberThrow)
            {
                CSWCCreature* pClientCreature = pCreature->GetClientCreature();
                Vector vOrientation = pClientCreature->m_vOrientation;
                if (vOrientation * m_vOrientation <= 0.0f)
                    bResult = TRUE;
            }
        }
        else if (bCheckShield && bRangedAttack &&
                 pCreature->GetClientCreature() != NULL &&
                 pCreature->GetClientCreature()->GetForceShield())
        {
            unsigned long nSlot = 0;
            if (nWeaponHand == 0)
                nSlot = INVENTORY_SLOT_RIGHTHAND;
            else if (nWeaponHand == 1)
                nSlot = INVENTORY_SLOT_LEFTHAND;
            CSWInventory* pInventory = m_pInventory;
            CSWSItem* pWeapon = pInventory->GetItemInSlot(nSlot);
            if (pWeapon != NULL)
            {
                unsigned char nAmmunitionType = pWeapon->GetBaseItem()->m_nAmmunitionType;
                BOOL bShieldHit = FALSE;
                {
                    CExoString sColumn("ShieldHit");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    C2DA* pTable = p2DArrays->m_pAmmunitionTypes;
                    pTable->GetINTEntry(nAmmunitionType, sColumn, &bShieldHit);
                }
                if (bShieldHit)
                    bResult = TRUE;
            }
            nShield = pCreature->GetClientCreature()->GetForceShield();
        }
    }
    return bResult;
}
// Dead code: not in the PC executable
BOOL CSWSCreature::ResolveRangedMissToParry(CSWSObject* pTarget, BOOL bCheckWeapon,
                                            int nWeaponHand)
{
    int nShield = 0;
    BOOL bParried = IsProjectileParryable(pTarget, bCheckWeapon, TRUE, nShield, nWeaponHand);
    if (bParried)
    {
        CSWSCombatAttackData* pCurrentAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        if (nShield)
        {
            pCurrentAttack->m_nAttackResult = CSWSCombatAttackData::ATTACK_RESULT_WIDE_MISS;
        }
        else
        {
            pCurrentAttack->m_nAttackResult = ATTACK_RESULT_PARRIED;
        }
    }
    return bParried;
}
// PC 0x005B7B30  Xbox 0x001EF250
BOOL CSWSCreature::ResolveMoveToForceJump(CSWSObject* pTarget,
                                       unsigned short& nFeat)
{
    BOOL bResult = FALSE;
    if (pTarget != NULL && pTarget->AsSWSCreature() != NULL &&
        nFeat == 0 && m_pStats->HasFeat(CSWFeat::FEAT_FORCE_JUMP) &&
        IsLightsaberEquipped())
    {
        Vector vDifference = m_vPosition - pTarget->m_vPosition;
        if (vDifference * vDifference >= 100.0f)
        {
            GetPathfindInformation()->m_oidMovingTo =
                pTarget->GetId();
            float fDistance = GetPathfindInformation()->m_fPersonalSpace;
            CResRef cAreaResRef("");
            float fWidth = GetPathfindInformation()->m_fHeight;
            if (g_pAppManager->GetServerExoApp()->TestDirectLine(
                    GetId(), cAreaResRef, m_vPosition, pTarget->m_vPosition,
                    fDistance, fWidth, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
            {
                CGameEffect* pEffect = new CGameEffect;
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_FORCEJUMP;
                pEffect->SetObjectID(0, pTarget->GetId());
                pEffect->SetInteger(0, 0);
                ApplyEffect(pEffect);
                if (m_pStats->HasFeat(CSWFeat::FEAT_FORCE_JUMP_MASTERY))
                {
                    nFeat = CSWFeat::FEAT_FORCE_JUMP_MASTERY;
                }
                else if (m_pStats->HasFeat(CSWFeat::FEAT_FORCE_JUMP_ADVANCED))
                {
                    nFeat = CSWFeat::FEAT_FORCE_JUMP_ADVANCED;
                }
                else
                {
                    nFeat = CSWFeat::FEAT_FORCE_JUMP;
                }
                bResult = TRUE;
            }
        }
    }
    return bResult;
}
// PC 0x005B7D10  Xbox 0x001EF470
void CSWSCreature::ResolveDamageShields(CSWSCreature* pAttacker)
{
    int nNumDice;
    int nDie;
    CExoArrayList<CGameEffect*>* pEffects = &m_appliedEffects;
    int nEffect = GetStats()->m_nDamageShieldPtr;

    if (pAttacker != NULL)
    {
        for (; nEffect < pEffects->num &&
               (*pEffects)[nEffect]->m_nType <=
                   CSWSEffectListHandler::EFFECT_DAMAGE_SHIELD;
             nEffect++)
        {
            CGameEffect* pEffect = (*pEffects)[nEffect];
            if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_DAMAGE_SHIELD)
            {
                int nDamageAmount = pEffect->GetInteger(0);
                int nRandomAmount = pEffect->GetInteger(1);
                int nDamageFlags = pEffect->GetInteger(2);

                if (nRandomAmount > 5)
                {
                    {
                        CExoString sColumn("NumDice");
                        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                        C2DA* pTable = p2DArrays->m_pIPRPDamage;
                        pTable->GetINTEntry(nRandomAmount, sColumn, &nNumDice);
                    }
                    {
                        CExoString sColumn("Die");
                        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                        C2DA* pTable = p2DArrays->m_pIPRPDamage;
                        pTable->GetINTEntry(nRandomAmount, sColumn, &nDie);
                    }
                    nRandomAmount = g_pRules->RollDice(nNumDice, nDie);
                }

                int nDamage = nDamageAmount + nRandomAmount;
                int nDamageIndex = Log_Base2(nDamageFlags);

                CGameEffect* pDamageEffect = new CGameEffect;
                pDamageEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE;
                pDamageEffect->m_nSubType =
                    (pDamageEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                pDamageEffect->SetCreator(GetId());
                pDamageEffect->SetNumIntegers(21);
                for (int nIndex = 0; nIndex < 15; nIndex++)
                {
                    if (nIndex != nDamageIndex)
                    {
                        pDamageEffect->SetInteger(nIndex, -1);
                    }
                    else
                    {
                        pDamageEffect->SetInteger(nDamageIndex, nDamage);
                    }
                }
                pDamageEffect->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_ANIMATION_DELAY, DAMAGE_SHIELD_ANIMATION_TIME);
                pAttacker->ApplyEffect(pDamageEffect);

                CGameEffect* pVisualEffect = new CGameEffect;
                pVisualEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
                pVisualEffect->m_nSubType =
                    (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                pVisualEffect->SetCreator(GetId());

                pVisualEffect->SetInteger(0, 0);
                pAttacker->ApplyEffect(pVisualEffect);
            }
        }
    }
}
// PC 0x005B7FE0  Xbox 0x001EF740
OBJECT_ID CSWSCreature::GetNextAttacker()
{
    OBJECT_ID oidAttacker = OBJECT_INVALID;
    CExoArrayList<OBJECT_ID>* pAttackerList = m_pAttackerList;

    if (pAttackerList != NULL)
    {
        int nAttacker = m_nNextAttacker;
        if (nAttacker < pAttackerList->num)
        {
            m_nNextAttacker = nAttacker + 1;
            oidAttacker = (*pAttackerList)[nAttacker];
        }
    }

    return oidAttacker;
}
// PC 0x005B5690  Xbox 0x001ECCB0
BOOL CSWSCreature::IsLightsaberEquipped()
{
    BOOL bLightsaberEquipped = FALSE;
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    if (pItem != NULL)
    {
        if (pItem->IsLightsaber())
        {
            bLightsaberEquipped = TRUE;
        }
    }

    pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    if (pItem != NULL && pItem->IsLightsaber())
    {
        return TRUE;
    }
    return bLightsaberEquipped;
}
// PC 0x005B56E0  Xbox 0x001ECD00
void CSWSCreature::DoCombatStep(unsigned char nStep, int nTime,
                              OBJECT_ID oidTarget)
{
    Vector vNewPosition;
    BOOL bClear = FALSE;
    CGameObject* pGameObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        if (GetArea() == NULL)
        {
            m_pcCombatRound->SetRoundPaused(FALSE);
            m_pcCombatRound->SetPauseTimer(0);
            SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
            return;
        }
        else
        {
            CSWSObject* pTarget = pGameObject->AsSWSObject();
            if (!(m_nAIState & AI_STATE_CAN_MOVE))
            {
                m_pcCombatRound->SetRoundPaused(FALSE);
                m_pcCombatRound->SetPauseTimer(0);
                SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
                return;
            }
            else
            {
                float fDistance = magnitude(m_vPosition - pTarget->m_vPosition);
                Vector vDirection;
                vDirection = normalize(m_vPosition - pTarget->m_vPosition);
                Vector vStepDirection;
                float fRange;
                float fPersonalSpace;
                int nAnimation;
                if (nStep == COMBAT_STEP_AUTOMATIC ||
                    nStep == COMBAT_STEP_ADJUST_RANGE)
                {
                    fRange = DesiredAttackRange(oidTarget);
                    float fTargetRange;
                    if (pTarget->AsSWSCreature() != NULL)
                    {
                        pTarget->AsSWSCreature()->DesiredAttackRange(GetId());
                        fTargetRange =
                            pTarget->AsSWSCreature()->DesiredAttackRange(GetId(), TRUE);
                    }
                    else
                    {
                        fTargetRange = 1.0f;
                    }
                    BOOL bRanged = RangeWeaponEquipped();
                    if ((fRange - NWSCREATURE_COMBAT_STEP_RANGE_MARGIN > fDistance && !bRanged) ||
                        (bRanged == TRUE && fDistance < fTargetRange))
                    {
                        nAnimation = CREATURE_ANIMATION_FOOTSTEP_2;
                    }
                    else if (fRange + NWSCREATURE_COMBAT_STEP_RANGE_MARGIN < fDistance)
                    {
                        nAnimation = CREATURE_ANIMATION_FOOTSTEP_1;
                    }
                    else if (nStep == COMBAT_STEP_ADJUST_RANGE)
                    {
                        m_pcCombatRound->SetRoundPaused(FALSE);
                        m_pcCombatRound->SetPauseTimer(0);
                        SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
                        return;
                    }
                    else
                    {
                        nAnimation = rand() % 2 ?
                            CREATURE_ANIMATION_FOOTSTEP_3 :
                            CREATURE_ANIMATION_FOOTSTEP_4;
                    }
                    if (bRanged == TRUE && nAnimation != CREATURE_ANIMATION_FOOTSTEP_2)
                    {
                        m_pcCombatRound->SetRoundPaused(FALSE);
                        m_pcCombatRound->SetPauseTimer(0);
                        SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
                        return;
                    }
                }

                else if (nStep == COMBAT_STEP_FORWARD)
                    nAnimation = CREATURE_ANIMATION_FOOTSTEP_1;
                else if (nStep == COMBAT_STEP_BACKWARD)
                    nAnimation = CREATURE_ANIMATION_FOOTSTEP_2;
                else if (nStep == COMBAT_STEP_LEFT)
                    nAnimation = CREATURE_ANIMATION_FOOTSTEP_3;
                else if (nStep == COMBAT_STEP_RIGHT)
                    nAnimation = CREATURE_ANIMATION_FOOTSTEP_4;
                else
                {
                    m_pcCombatRound->SetRoundPaused(FALSE);
                    m_pcCombatRound->SetPauseTimer(0);
                    SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
                    return;
                }

                if (nAnimation == CREATURE_ANIMATION_FOOTSTEP_3)
                {
                    float fAngle = (float)atan2(vDirection.m_fY, vDirection.m_fX);
                    float fStepAngle = (float)asin(NWSCREATURE_COMBAT_STEP_SIDE_HALF_CHORD / fDistance);
                    fAngle -= fStepAngle * 2.0f;
                    if (fAngle < 0.0f)
                        fAngle += TWO_PI;
                    vNewPosition.m_fX = (float)cos(fAngle);
                    vNewPosition.m_fY = (float)sin(fAngle);
                    vNewPosition = pTarget->m_vPosition + vNewPosition * fDistance;
                }
                else if (nAnimation == CREATURE_ANIMATION_FOOTSTEP_4)
                {
                    float fAngle = (float)atan2(vDirection.m_fY, vDirection.m_fX);
                    float fStepAngle = (float)asin(NWSCREATURE_COMBAT_STEP_SIDE_HALF_CHORD / fDistance);
                    fAngle += fStepAngle * 2.0f;
                    if (fAngle > TWO_PI)
                        fAngle = TWO_PI - fAngle;
                    vNewPosition.m_fX = (float)cos(fAngle);
                    vNewPosition.m_fY = (float)sin(fAngle);
                    vNewPosition = pTarget->m_vPosition + vNewPosition * fDistance;
                }
                else if (nAnimation == CREATURE_ANIMATION_FOOTSTEP_1)
                {
                    vStepDirection = -vDirection;
                    float fStep;
                    if (nStep == COMBAT_STEP_AUTOMATIC ||
                        nStep == COMBAT_STEP_ADJUST_RANGE)
                    {
                        fStep = fDistance - fRange > NWSCREATURE_COMBAT_STEP_MAX_DISTANCE ? NWSCREATURE_COMBAT_STEP_MAX_DISTANCE : fDistance - fRange;
                    }
                    else
                    {
                        fStep = NWSCREATURE_COMBAT_STEP_MAX_DISTANCE;
                    }
                    vNewPosition = m_vPosition + fStep * vStepDirection;
                }
                else if (nAnimation == CREATURE_ANIMATION_FOOTSTEP_2)
                {
                    vStepDirection = vDirection;
                    float fStep;
                    if (nStep == COMBAT_STEP_AUTOMATIC ||
                        nStep == COMBAT_STEP_ADJUST_RANGE)
                    {
                        fStep = fRange - fDistance > NWSCREATURE_COMBAT_STEP_MAX_DISTANCE ? NWSCREATURE_COMBAT_STEP_MAX_DISTANCE : fRange - fDistance;
                    }
                    else
                    {
                        fStep = NWSCREATURE_COMBAT_STEP_MAX_DISTANCE;
                    }
                    vNewPosition = m_vPosition + fStep * vStepDirection;
                }

                fPersonalSpace = GetPathfindInformation()->m_fCreaturePersonalSpace;
                float fHalfStep = GetPathfindInformation()->m_fHeight;
                GetArea()->m_pSearchInfo = GetPathfindInformation();
                OBJECT_ID oidOldTarget =
                    GetPathfindInformation()->m_oidMovingTo;
                GetPathfindInformation()->m_oidMovingTo = OBJECT_INVALID;
                if (GetArea()->TestDirectLine(m_vPosition, vNewPosition,
                    fPersonalSpace, fHalfStep, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
                {
                    bClear = TRUE;
                }
                GetPathfindInformation()->m_oidMovingTo = oidOldTarget;
                if (!(vNewPosition.m_fX < 0.0f ||
                    vNewPosition.m_fX > GetArea()->m_nWidth * 10.0f ||
                    vNewPosition.m_fY < 0.0f ||
                    vNewPosition.m_fY > GetArea()->m_nHeight * 10.0f))
                {
                    if (bClear == TRUE)
                    {
                        UpdateSubareasOnMoveTo(m_vPosition, vNewPosition);
                        SetPosition(vNewPosition, TRUE, TRUE, FALSE);
                        return;
                    }
                    else
                    {
                        m_pcCombatRound->SetRoundPaused(FALSE);
                        m_pcCombatRound->SetPauseTimer(0);
                        SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
                        return;
                    }
                }
            }
        }
        m_pcCombatRound->SetRoundPaused(FALSE);
        m_pcCombatRound->SetPauseTimer(0);
        SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
        return;
    }
    m_pcCombatRound->SetRoundPaused(FALSE);
    m_pcCombatRound->SetPauseTimer(0);
    SetAnimation(CREATURE_ANIMATION_PAUSE_READY);
}
// Dead code: not in the PC executable
BOOL CSWSCreature::GetFlatFooted()
{
    if (m_nState == CSWSEffectListHandler::STATE_STUN)
    {
        return TRUE;
    }
    if (!(m_nAIState & AI_STATE_CAN_MOVE) ||
        !(m_nAIState & AI_STATE_CAN_USE_HANDS))
    {
        return TRUE;
    }
    if (GetBlind())
    {
        return TRUE;
    }
    switch (m_nAIStateAction)
    {
    case AI_STATE_ACTION_NONE:
    case AI_STATE_ACTION_PICK_UP_ITEM:
    case AI_STATE_ACTION_DROP_ITEM:
    case AI_STATE_ACTION_EQUIP_ITEM:
    case AI_STATE_ACTION_UNEQUIP_ITEM:
    case AI_STATE_ACTION_OPEN_DOOR:
    case AI_STATE_ACTION_CLOSE_DOOR:
    case AI_STATE_ACTION_DISARM_MINE:
    case AI_STATE_ACTION_RECOVER_MINE:
    case AI_STATE_ACTION_FLAG_MINE:
    case AI_STATE_ACTION_EXAMINE_MINE:
    case AI_STATE_ACTION_SET_MINE:
    case AI_STATE_ACTION_GIVE_ITEM:
    case AI_STATE_ACTION_TAKE_ITEM:
    case AI_STATE_ACTION_UNLOCK_OBJECT:
    case AI_STATE_ACTION_LOCK_OBJECT:
    case AI_STATE_ACTION_USE_OBJECT:
    case AI_STATE_ACTION_ANIMAL_EMPATHY:
    case AI_STATE_ACTION_REST:
    case AI_STATE_ACTION_PICK_POCKET:
    case AI_STATE_ACTION_HEAL:
    case 31:
        return TRUE;
    }
    return FALSE;
}
// Dead code: not in the PC executable
BOOL CSWSCreature::GetFlanked(CSWSCreature* pTarget)
{
    if (pTarget == NULL)
    {
        return FALSE;
    }
    if (pTarget->m_oidAttackTarget == m_nId ||
        pTarget->m_oidAttemptedAttackTarget == m_nId ||
        pTarget->m_oidAttemptedSpellTarget == m_nId ||
        pTarget->m_oidAttemptedSpellTarget == m_oidArea ||
        pTarget->m_oidAttemptedSpellTarget == pTarget->GetId() ||
        pTarget->m_oidSpellTarget == m_nId ||
        pTarget->m_oidSpellTarget == m_oidArea ||
        pTarget->m_oidSpellTarget == pTarget->GetId())
    {
        return FALSE;
    }
    if (pTarget->m_oidAttackTarget == OBJECT_INVALID &&
        pTarget->m_oidAttemptedAttackTarget == OBJECT_INVALID &&
        pTarget->m_oidAttemptedSpellTarget == OBJECT_INVALID &&
        pTarget->m_oidSpellTarget == OBJECT_INVALID)
    {
        return FALSE;
    }
    return TRUE;
}

inline unsigned long CSWSCreature::CalculateProjectileTimeToTarget(const Vector& vTarget,
                                                          BOOL bFast)
{
    Vector vDelta(vTarget.m_fX - m_vPosition.m_fX,
                  vTarget.m_fY - m_vPosition.m_fY,
                  vTarget.m_fZ - m_vPosition.m_fZ);
    float fDistance = magnitude(vDelta);
    float fSpeed;
    if (bFast)
    {
        fSpeed = 37.0f;
    }
    else
    {
        fSpeed = 42.0f;
    }
    return (unsigned long)(fDistance / fSpeed * 1000.0f);
}
// PC 0x005B5C40  Xbox 0x001ED380
CGameEffect* CSWSCreature::CreateLinkedEffect(int nEffectType,
                                              int nEffectInteger,
                                              int nLinkedEffectType,
                                              int nLinkedEffectInteger)
{
    CGameEffect* pLeftEffect = new CGameEffect;
    if (pLeftEffect == NULL)
    {
        return NULL;
    }

    CGameEffect* pRightEffect = new CGameEffect;
    if (pRightEffect == NULL)
    {
        return NULL;
    }

    CGameEffect* pLinkEffect = new CGameEffect;
    if (pLinkEffect == NULL)
    {
        return NULL;
    }

    pLeftEffect->m_nType = nEffectType;
    pLeftEffect->SetInteger(0, nEffectInteger);
    pRightEffect->m_nType = nLinkedEffectType;
    pRightEffect->SetInteger(0, nLinkedEffectInteger);
    pLinkEffect->m_nType = CSWSEffectListHandler::EFFECT_LINK;
    pLinkEffect->SetCreator(m_nId);
    pLinkEffect->SetLinked(pLeftEffect, pRightEffect);
    return pLinkEffect;
}
inline int CSWSCreature::GetClientRangedAnimation(int nAttackType, BOOL bOverride,
                                                   int nOption2)
{
    return g_pAppManager->GetClientExoApp()->GetClientRangedAnimation(
        GetId(), nAttackType, bOverride, nOption2);
}
// PC 0x005B5DA0  Xbox 0x001ED4E0
CGameEffect* CSWSCreature::CreateLinkedEffect(CGameEffect* pEffect,
                                              int nEffectType,
                                              int nEffectInteger)
{
    CGameEffect* pRightEffect = new CGameEffect;
    if (pRightEffect == NULL)
    {
        return NULL;
    }

    CGameEffect* pLinkEffect = new CGameEffect;
    if (pLinkEffect == NULL)
    {
        return NULL;
    }

    pRightEffect->m_nType = nEffectType;
    pRightEffect->SetInteger(0, nEffectInteger);
    pLinkEffect->m_nType = CSWSEffectListHandler::EFFECT_LINK;
    pLinkEffect->SetCreator(m_nId);
    pLinkEffect->SetLinked(pEffect, pRightEffect);
    return pLinkEffect;
}
// PC 0x005B5E90
void CSWSCreature::ApplyOnHitSlayAlignmentGroup(
    CSWSObject* pObject, CSWItemProperty* pItemProperty)
{
}
// PC 0x005B5EA0  Xbox 0x001ED5D0
void CSWSCreature::SendAttackSummaryFeedback(OBJECT_ID oidTarget)
{
    CSWSCombatRound* pCombatRound = m_pcCombatRound;
    CSWCCMessageData* pMessage = new CSWCCMessageData;
    CSWSCreature* pTarget =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);

    if (pCombatRound != NULL)
    {
        CSWSCombatAttackData* pAttack =
            pCombatRound->GetAttack(pCombatRound->m_nCurrentAttack);
        int nDamage = pAttack->GetBaseDamage();

        if (pTarget != NULL)
        {
            CSWPartyTable* pParty = g_pAppManager->GetServerExoApp()->GetPartyTable();
            if ((pParty != NULL && pParty->GetIsMember(oidTarget)) ||
                pTarget->m_bPlayerCharacter)
            {
                unsigned char nDifficulty =
                    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel;
                int nRow = nDifficulty;
                float fMultiplier;
                BOOL bFound;
                {
                    CExoString sColumn("MULTIPLIER");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    C2DA* pTable = p2DArrays->m_pDifficultyOptions;
                    bFound = pTable->GetFLOATEntry(nRow, sColumn, &fMultiplier);
                }
                if (bFound)
                {
                    nDamage = (int)(nDamage * fMultiplier);
                }
            }
        }

        pMessage->SetInteger(CSWCCMessageData::SUMMARY_ATTACK_RESULT, pAttack->m_nAttackResult);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_ATTACK_TYPE, pAttack->m_nAttackType);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_DEFENSE_TOTAL,
            pAttack->m_AttackBreakdown.m_nAttackRoll + (char)pAttack->m_AttackBreakdown.m_nAttackModifier);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_ATTACK_FLAGS, (char)pAttack->m_Flags.m_nArmorClass);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_BASE_DAMAGE, nDamage);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_DAMAGE_DETAIL, pAttack->m_ThreatBreakdown.m_bCriticalConfirmed);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_SNEAK_ATTACK, pAttack->m_bSneakAttack);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_COUP_DE_GRACE, pAttack->m_bCoupDeGrace);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_HIT_DETAIL, pAttack->m_EffectBreakdown.m_nState);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_HIT_MODIFIER, pAttack->m_EffectBreakdown.m_bStateImmune);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_DEFENSE_ROLL, pAttack->m_AttackBreakdown.m_bAutomaticHit);
        pMessage->SetInteger(CSWCCMessageData::SUMMARY_DEFENSE_MODIFIER, pAttack->m_AttackBreakdown.m_bAutomaticMiss);
        pMessage->SetObjectID(CSWCCMessageData::SUMMARY_ATTACKER, m_nId);
        pMessage->SetObjectID(CSWCCMessageData::SUMMARY_TARGET, oidTarget);
        BroadcastAttackSummaryToParty(pMessage);
        if (pTarget != NULL)
        {
            pTarget->BroadcastAttackSummaryToParty(pMessage);
        }
    }

    delete pMessage;
}
// PC 0x005B60F0  Xbox 0x001ED770
void CSWSCreature::SetAttackSummaryFeedbackEffectData(int nState, OBJECT_ID oidTarget)
{
    CSWSCreature* pTarget =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
    if (pTarget != NULL)
    {
        CSWSCombatAttackData* pAttack =
            m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
        switch (pAttack->m_EffectBreakdown.m_nState)
        {
        case CSWSEffectListHandler::STATE_SLEEP:
        {
            CSWSCreatureStats* pStats = pTarget->m_pStats;
            if (pStats->GetEffectImmunity(CSWSEffectListHandler::IMMUNITY_TYPE_SLEEP, this))
                pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
            break;
        }
        case CSWSEffectListHandler::STATE_HOLD:
        {
            CSWSCreatureStats* pStats = pTarget->m_pStats;
            if (pStats->GetEffectImmunity(CSWSEffectListHandler::IMMUNITY_TYPE_PARALYSIS, this) ||
                pTarget->m_pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_PARALYSIS))
                pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
            break;
        }
        case CSWSEffectListHandler::STATE_STUN:
        {
            CSWSCreatureStats* pStats = pTarget->m_pStats;
            if (pStats->GetEffectImmunity(CSWSEffectListHandler::IMMUNITY_TYPE_STUN, this) ||
                pTarget->m_pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_STUN) ||
                pTarget->m_pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_PARALYSIS))
                pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
            break;
        }
        case CSWSEffectListHandler::STATE_CONFUSION:
        {
            CSWSCreatureStats* pStats = pTarget->m_pStats;
            if (pStats->GetEffectImmunity(CSWSEffectListHandler::IMMUNITY_TYPE_CONFUSED, this))
                pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
            break;
        }
        case CSWSEffectListHandler::STATE_FEAR:
        {
            CSWSCreatureStats* pStats = pTarget->m_pStats;
            if (pStats->GetEffectImmunity(CSWSEffectListHandler::IMMUNITY_TYPE_FEAR, this) ||
                pTarget->m_pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_FEAR) ||
                pTarget->m_pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_STUN) ||
                pTarget->m_pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_PARALYSIS))
                pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
            break;
        }
        }
    }
}

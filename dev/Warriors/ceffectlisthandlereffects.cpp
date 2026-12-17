///////////////////////////////////////////////////////////////////////////////
//  ceffectlisthandlereffects.cpp
//
//  The handlers of the effect list: what each type of game effect does to a
//  game object when it is applied, pulsed and removed.
///////////////////////////////////////////////////////////////////////////////

#include "ceffectlisthandler.h"
#include "cgameobject.h"
#include "cgameeffect.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "canimbase.h"
#include "ccombatanimation.h"
#include "ccrusteffect.h"
#include "cfloatymanager.h"
#include "cstyledescriptor.h"
#include "cscriptevent.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "aimaster.h"
#include "crules.h"
#include "../Aurora/aurmodel.h"

// Columns of damagearmor.2da
#define DAMAGEARMOR_COLUMN_DURATIONVFX          6

// Columns of modstatovertime.2da
#define MODSTATOVERTIME_COLUMN_ADDITIONALSTATUS 14

// Columns of statmodifybase.2da
#define STATMODIFYBASE_COLUMN_DURATION          1
#define STATMODIFYBASE_COLUMN_COMPOUND          2
#define STATMODIFYBASE_COLUMN_HEALTH            3
#define STATMODIFYBASE_COLUMN_INVULNERABLE      10
#define STATMODIFYBASE_COLUMN_UNLIMITEDCHI      11
#define STATMODIFYBASE_COLUMN_MODIFYSTAT        12
#define STATMODIFYBASE_COLUMN_FLOATY            13
#define STATMODIFYBASE_COLUMN_CRUSTEFFECT       14
#define STATMODIFYBASE_COLUMN_STATUS            15
#define STATMODIFYBASE_NUM_STATS                7

// Floaty texts
#define TLK_STRREF_INVULNERABLE                 60210
#define TLK_STRREF_UNLIMITED_CHI                60211

// TODO 0x0050CF70 OnApplyEffectStatModify

// PC 0x00505A70
int CEffectListHandler::OnRemoveEffectStatModify(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00505A80
int CEffectListHandler::OnApplyEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        C2DA* pStatModifyBase = g_pRules->m_p2DArrays->Get2DA(TWODA_STATMODIFYBASE);
        int nRow = pEffect->m_nRowIndex;

        float fDuration = 0.0f;
        pStatModifyBase->GetFLOATEntry(nRow, STATMODIFYBASE_COLUMN_DURATION, &fDuration);
        pEffect->m_fDuration = fDuration;

        int nFloaty = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_FLOATY, &nFloaty);
        int bCompound = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_COMPOUND, &bCompound);
        int bModifyStat = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_MODIFYSTAT, &bModifyStat);

        for (int nStat = 0; nStat < STATMODIFYBASE_NUM_STATS; nStat++)
        {
            int nAmount = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_HEALTH + nStat, &nAmount);
            if (nAmount > 0)
            {
                if (bCompound > 0)
                {
                    nAmount *= pEffect->GetInteger(0);
                }

                if (pObject->AsCPlayerCreature() != NULL)
                {
                    pCreature->ModifyStatBase(nStat, nAmount, bModifyStat);
                }
                else
                {
                    g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "OnApplyEffectStatModifyBase : Can only modify a stat base for the PLAYER");
                }
            }
        }

        int bInvulnerable = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_INVULNERABLE, &bInvulnerable);
        if (bInvulnerable > 0)
        {
            pCreature->SetBit(GAMEOBJECT_BIT_PLOT);
            bool bShowFloaty = nFloaty > 0 && CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->GetId());
            if (bShowFloaty)
            {
                CFloatyManager().CreateFloatyTextFireAndForget(pCreature, nFloaty, TLK_STRREF_INVULNERABLE);
            }
        }

        int bUnlimitedChi = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_UNLIMITEDCHI, &bUnlimitedChi);
        if (bUnlimitedChi > 0)
        {
            bool bShowFloaty = nFloaty > 0 && CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->GetId());
            if (bShowFloaty)
            {
                CFloatyManager().CreateFloatyTextFireAndForget(pCreature, nFloaty, TLK_STRREF_UNLIMITED_CHI);
            }
        }

        int nCrustEffect = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_CRUSTEFFECT, &nCrustEffect);
        if (nCrustEffect > 0)
        {
            CCrustEffect::Create(nCrustEffect, pCreature->GetId(), EFFECT_LOD_ALWAYS, -2, TRUE, FALSE, TRUE);
        }

        int nStatus = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_STATUS, &nStatus);
        if (nStatus > 0)
        {
            pCreature->SetStatus(nStatus, TRUE, nRow, 2.0f);
        }

        if (pEffect->IsTemporaryDuration())
        {
            return STORE_EFFECT;
        }
        return nResult;
    }
    return nResult;
}

// PC 0x00505DD0
int CEffectListHandler::OnRemoveEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            C2DA* pStatModifyBase = g_pRules->m_p2DArrays->Get2DA(TWODA_STATMODIFYBASE);
            int nRow = pEffect->m_nRowIndex;

            if (pEffect->m_nGemSlot >= 0 && pCreature->AsCPlayerCreature() != NULL)
            {
                pCreature->AsCPlayerCreature()->MoveGemFromAmuletToInventory(pEffect->m_nGemSlot);
            }

            int bInvulnerable = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_INVULNERABLE, &bInvulnerable);
            if (bInvulnerable > 0)
            {
                pCreature->ClearBit(GAMEOBJECT_BIT_PLOT);
            }

            int bUnlimitedChi = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_UNLIMITEDCHI, &bUnlimitedChi);
            if (bUnlimitedChi > 0)
            {
                pCreature->SetStatus(STATUS_CHI_LOCKED, FALSE, (unsigned long)-1, 2.0f);
                pCreature->SetStatus(STATUS_CHI_MODE, FALSE, (unsigned long)-1, 2.0f);
            }

            int nStatus = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_STATUS, &nStatus);
            if (nStatus > 0)
            {
                pCreature->SetStatus(nStatus, FALSE, (unsigned long)-1, 2.0f);
            }

            int nCrustEffect = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_CRUSTEFFECT, &nCrustEffect);
            if (nCrustEffect > 0)
            {
                CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
            }
        }
    }
    return DELETE_EFFECT;
}

// PC 0x00505F20
int CEffectListHandler::OnApplyEffectStatTransfer(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            CCreature* pCreator = g_pAppBase->m_pCampaign->GetCreature(pEffect->m_oidCreator);
            if (pCreator != NULL)
            {
                int nRow = pEffect->m_nRowIndex;
                C2DA* pStatTransfer = g_pRules->m_p2DArrays->Get2DA(TWODA_STATTRANSFER);

                int nTargetAmount = 0;
                int nAttackerAmount = 0;
                int bCompound = 0;
                pStatTransfer->GetINTEntry(nRow, CExoString("Compound"), &bCompound);
                if (bCompound > 0)
                {
                    nTargetAmount = pEffect->GetInteger(0);
                    nAttackerAmount = pEffect->GetInteger(0);
                }

                int nStatToCheck = -1;
                pStatTransfer->GetINTEntry(nRow, CExoString("StatToCheck"), &nStatToCheck);
                if (nStatToCheck < 0 || pCreature->GetStat(nStatToCheck) > 0)
                {
                    int nTargetEffect = 0;
                    pStatTransfer->GetINTEntry(nRow, CExoString("TargetEffect"), &nTargetEffect);
                    CGameEffect* pTargetEffect = g_pAppBase->m_pCampaign->Create2DAEffect(EFFECT_2DA_STATMODIFY, nTargetEffect);
                    pTargetEffect->m_nSpellId = pEffect->m_nSpellId;
                    pTargetEffect->SetCreator(pEffect->m_oidCreator);
                    pTargetEffect->SetInteger(0, nTargetAmount);
                    pTargetEffect->SetFloat(0, pEffect->GetFloat(0));
                    pCreature->ApplyEffect(pTargetEffect, FALSE, FALSE);

                    int nAttackerEffect = 0;
                    pStatTransfer->GetINTEntry(nRow, CExoString("AttackerEffect"), &nAttackerEffect);
                    CGameEffect* pAttackerEffect = g_pAppBase->m_pCampaign->Create2DAEffect(EFFECT_2DA_STATMODIFY, nAttackerEffect);
                    pAttackerEffect->m_nSpellId = pEffect->m_nSpellId;
                    pAttackerEffect->SetCreator(pEffect->m_oidCreator);
                    pAttackerEffect->SetInteger(0, nAttackerAmount);
                    pAttackerEffect->SetFloat(0, pEffect->GetFloat(1));
                    pCreator->ApplyEffect(pAttackerEffect, FALSE, FALSE);
                }
            }
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectStatTransfer(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0050D6A0
int CEffectListHandler::OnApplyEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        g_pExoBase->m_pExoDebug->Assert(__LINE__, __FILE__, "NULL effect passed to OnApplyEffectStyleDescriptorMod");
        return STORE_EFFECT;
    }

    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature != NULL)
        {
            int nStyle = pEffect->GetInteger(0);
            int nStat = pEffect->m_nRowIndex;
            float fAmount = pEffect->GetFloat(0);
            for (int nIndex = 0; nIndex < pCreature->m_lStyles.num; nIndex++)
            {
                if (pCreature->m_lStyles[nIndex]->m_nStyle == nStyle)
                {
                    pCreature->m_lStyles[nIndex]->ModStat(nStat, fAmount, FALSE);
                }
            }
        }
    }

    unsigned short nDurationType = pEffect->GetDurationType();
    if (nDurationType == CGameEffect::DURATION_TYPE_PERMANENT || nDurationType == CGameEffect::DURATION_TYPE_INNATE)
    {
        return DELETE_EFFECT;
    }
    return STORE_EFFECT;
}

// PC 0x0050D7A0
int CEffectListHandler::OnRemoveEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect)
{
    unsigned short nDurationType = pEffect->GetDurationType();
    if (nDurationType == CGameEffect::DURATION_TYPE_PERMANENT || nDurationType == CGameEffect::DURATION_TYPE_INNATE)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL)
    {
        return DELETE_EFFECT;
    }

    int nStyle = pEffect->GetInteger(0);
    int nStat = pEffect->m_nRowIndex;
    float fAmount = pEffect->GetFloat(0);
    for (int nIndex = 0; nIndex < pCreature->m_lStyles.num; nIndex++)
    {
        if (pCreature->m_lStyles[nIndex]->m_nStyle == nStyle)
        {
            pCreature->m_lStyles[nIndex]->ModStat(nStat, fAmount * -1.0f, FALSE);
        }
    }
    return DELETE_EFFECT;
}

// TODO 0x005061C0 OnApplyEffectDebilitation

// TODO 0x00506700 OnRemoveEffectDebilitation

// TODO 0x00506A60 OnApplyEffectMultipleEffect

int CEffectListHandler::OnRemoveEffectMultipleEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x00506DB0 OnApplyEffectDecapitation

int CEffectListHandler::OnRemoveEffectDecapitation(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x0050D8C0 OnApplyEffectDamageOverTime

// TODO 0x00507060 OnPulseEffectDamageOverTime

// TODO 0x005071B0 OnRemoveEffectDamageOverTime

// TODO 0x005073E0 OnApplyEffectEffectOverTime

// PC 0x005075E0
int CEffectListHandler::OnPulseEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        int n2DAEffect = pEffect->GetInteger(0);
        CExoString sRowIndex = pEffect->GetString(0);
        CGameEffect* pNewEffect = g_pAppBase->m_pCampaign->Create2DAEffect(n2DAEffect, sRowIndex.AsINT());
        if (pNewEffect != NULL)
        {
            pNewEffect->SetCreator(pEffect->m_oidCreator);
            pNewEffect->m_nSpellId = pEffect->m_nSpellId;
            pObject->AsCCreature()->ApplyEffect(pNewEffect, FALSE, FALSE);
        }
    }
    return STORE_EFFECT;
}

// PC 0x005076C0
int CEffectListHandler::OnRemoveEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        pCreature->SetStatus(STATUS_EFFECT_OVER_TIME, FALSE, pEffect->m_nRowIndex, 2.0f);
    }
    return DELETE_EFFECT;
}

// TODO 0x00507710 OnApplyEffectTransformation

// PC 0x00507B60
int CEffectListHandler::OnRemoveEffectTransformation(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature->GetStatus(STATUS_TRANSFORMING))
        {
            pCreature->SetStatus(STATUS_TRANSFORMING, FALSE, (unsigned long)-1, 2.0f);
            CCrustEffect::RestorePostponedEffects(pCreature->GetId());
        }
        pCreature->SetStatus(STATUS_NO_TRANSFORMATION, FALSE, (unsigned long)-1, 2.0f);
        pCreature->SetStatus(STATUS_HELPLESS, FALSE, (unsigned long)-1, 2.0f);
        pCreature->SetStatus(STATUS_HEALING, FALSE, (unsigned long)-1, 2.0f);
        pCreature->SetStatus(STATUS_TRANSFORMATION_DONE, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// TODO 0x00507C20 OnApplyEffectTransform

int CEffectListHandler::OnRemoveEffectTransform(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x00507EE0 OnApplyEffectTransformed

// TODO 0x005080B0 OnPulseEffectTransformed

// TODO 0x00508300 OnRemoveEffectTransformed

// TODO 0x00508460 OnApplyEffectViralEffect

// PC 0x00508610
int CEffectListHandler::OnRemoveEffectViralEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_VIRAL, FALSE, pEffect->m_nRowIndex, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x00508660
int CEffectListHandler::OnApplyEffectArmor(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature->m_nCombatState != 0)
        {
            int nRow = pEffect->m_nRowIndex;
            if (nRow > 0)
            {
                C2DA* pDamageArmor = g_pRules->m_p2DArrays->Get2DA(TWODA_DAMAGEARMOR);
                int nCrustEffect = 0;
                pDamageArmor->GetINTEntry(nRow, DAMAGEARMOR_COLUMN_DURATIONVFX, &nCrustEffect);
                if (nCrustEffect > 0)
                {
                    CCrustEffect::Create(nCrustEffect, pCreature->GetId(), EFFECT_LOD_NEVER, -2, TRUE, FALSE, TRUE);
                }
                pCreature->SetStatus(STATUS_DAMAGE_ARMOR, TRUE, nRow, 2.0f);
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// PC 0x00508730
int CEffectListHandler::OnRemoveEffectArmor(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pCreature->GetStatusFlag(STATUS_DAMAGE_ARMOR);
        int nCrustEffect = 0;
        g_pRules->m_p2DArrays->Get2DA(TWODA_DAMAGEARMOR)->GetINTEntry(nRow, DAMAGEARMOR_COLUMN_DURATIONVFX, &nCrustEffect);
        CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
        pCreature->SetStatus(STATUS_DAMAGE_ARMOR, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// TODO 0x0050E1B0 OnApplyEffectAreaEffect

int CEffectListHandler::OnRemoveEffectAreaEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x0050DCC0 OnApplyEffectKnockback

int CEffectListHandler::OnRemoveEffectKnockback(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x0050EB90 OnApplyEffectFloaty

int CEffectListHandler::OnRemoveEffectFloaty(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x005087C0 OnApplyEffectDying

// TODO 0x00508A20 OnRemoveEffectDying

// TODO 0x00508B20 OnApplyEffectDeath

// PC 0x00508F60
int CEffectListHandler::OnRemoveEffectDeath(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAnimBase() != NULL)
    {
        pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(false);
        if (pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) != NULL)
        {
            pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(false);
        }
    }
    return DELETE_EFFECT;
}

// PC 0x00509000
int CEffectListHandler::OnApplyEffectCountdownEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    return STORE_EFFECT;
}

// TODO 0x00509010 OnRemoveEffectCountdownEffect

// TODO 0x00509160 OnApplyEffectDelayedEffect

int CEffectListHandler::OnRemoveEffectDelayedEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x00509330 OnApplyEffectRingOut

int CEffectListHandler::OnRemoveEffectRingOut(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x00509690 OnApplyEffectResurrection

int CEffectListHandler::OnRemoveEffectResurrection(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x005098E0
int CEffectListHandler::OnApplyEffectModIntimidate(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature != NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->m_nRowIndex;
    pCreature->AsCPlayerCreature()->m_nIntimidate = pCreature->AsCPlayerCreature()->m_nIntimidate + nAmount;
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00509980
int CEffectListHandler::OnRemoveEffectModIntimidate(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
        {
            g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
            return DELETE_EFFECT;
        }

        int nAmount = pEffect->m_nRowIndex;
        pCreature->AsCPlayerCreature()->m_nIntimidate = pCreature->AsCPlayerCreature()->m_nIntimidate - nAmount;
    }
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00509A00
int CEffectListHandler::OnApplyEffectModIntuition(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->m_nRowIndex;
    pCreature->AsCPlayerCreature()->m_nIntuition = pCreature->AsCPlayerCreature()->m_nIntuition + nAmount;
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00509AA0
int CEffectListHandler::OnRemoveEffectModIntuition(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
        {
            g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
            return DELETE_EFFECT;
        }

        int nAmount = pEffect->m_nRowIndex;
        pCreature->AsCPlayerCreature()->m_nIntuition = pCreature->AsCPlayerCreature()->m_nIntuition - nAmount;
    }
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00509B20
int CEffectListHandler::OnApplyEffectModCharm(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->m_nRowIndex;
    pCreature->AsCPlayerCreature()->m_nCharm = pCreature->AsCPlayerCreature()->m_nCharm + nAmount;
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00509BC0
int CEffectListHandler::OnRemoveEffectModCharm(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
        {
            g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
            return DELETE_EFFECT;
        }

        int nAmount = pEffect->m_nRowIndex;
        pCreature->AsCPlayerCreature()->m_nCharm = pCreature->AsCPlayerCreature()->m_nCharm - nAmount;
    }
    return DELETE_EFFECT;
}

// TODO 0x00509C40 OnApplyEffectEvade

// TODO 0x00509EF0 OnRemoveEffectEvade

// TODO 0x0050A060 OnApplyEffectStatBattery

// PC 0x0050A240
int CEffectListHandler::OnPulseEffectStatBattery(CGameObject* pObject, CGameEffect* pEffect)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        CGameEffect* pNewEffect = g_pAppBase->m_pCampaign->Create2DAEffect(EFFECT_2DA_PROJECTILE, pEffect->m_nRowIndex);
        pNewEffect->SetCreator(pEffect->m_oidCreator);
        pNewEffect->SetObjectID(0, pCreature->GetId());
        pNewEffect->SetObjectID(1, pEffect->m_oidCreator);
        pCreature->ApplyEffect(pNewEffect, FALSE, FALSE);
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// TODO 0x0050A2E0 OnRemoveEffectStatBattery

// TODO 0x0050A3F0 OnApplyEffectStatBatteryProjectile

int CEffectListHandler::OnRemoveEffectStatBatteryProjectile(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x0050A690 OnApplyEffectConfusion

// TODO 0x0050AC90 OnRemoveEffectConfusion

// TODO 0x0050B060 OnApplyEffectModStatOverTime

// TODO 0x0050B1C0 OnPulseEffectModStatOverTime

// PC 0x0050B470
int CEffectListHandler::OnRemoveEffectModStatOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pEffect->m_nRowIndex;
        int nStatus = 0;
        g_pRules->m_p2DArrays->Get2DA(TWODA_MODSTATOVERTIME)->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_ADDITIONALSTATUS, &nStatus);
        if (nStatus > 0)
        {
            pCreature->SetStatus(nStatus, FALSE, nRow, 2.0f);
        }

        CCreature* pCreator = g_pAppBase->m_pCampaign->GetCreature(pEffect->m_oidCreator);
        if (pCreator != NULL)
        {
            pCreator->m_pCombatAnimation->Reset(FALSE, FALSE);
        }
    }
    return DELETE_EFFECT;
}

// TODO 0x0050B520 OnApplyEffectModStatPercentageBased

int CEffectListHandler::OnRemoveEffectModStatPercentageBased(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x0050B770 OnApplyEffectModStyleTypeDamage

// PC 0x0050B8E0
int CEffectListHandler::OnRemoveEffectModStyleTypeDamage(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
        pPlayer->m_nBonusStyleType = -1;
        pPlayer->m_fBonusStyleDamageModifier = -1.0f;

        CCreature* pCreator = g_pAppBase->m_pCampaign->GetCreature(pEffect->m_oidCreator);
        if (pCreator != NULL)
        {
            pCreator->m_pCombatAnimation->Reset(FALSE, FALSE);
        }
    }
    return DELETE_EFFECT;
}

// TODO 0x0050B960 OnApplyEffectReleasePowerUp

// TODO 0x0050BA40 OnPulseEffectReleasePowerUp

// PC 0x0050BC60
int CEffectListHandler::OnRemoveEffectReleasePowerUp(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreator = g_pAppBase->m_pCampaign->GetCreature(pEffect->m_oidCreator);
        if (pCreator != NULL)
        {
            pCreator->m_pCombatAnimation->Reset(FALSE, FALSE);
        }
    }
    return DELETE_EFFECT;
}

// PC 0x0050BCB0
int CEffectListHandler::OnApplyEffectCrustEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCrustEffect::Create(pEffect->m_nRowIndex, pObject->GetId(), EFFECT_LOD_HIGH, -1, TRUE, FALSE, TRUE);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectCrustEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// TODO 0x0050BD00 OnApplyEffectStealth

// TODO 0x0050BFB0 OnRemoveEffectStealth

// PC 0x0050C170
int CEffectListHandler::OnApplyEffectTextureReplace(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        if (pObject->AsCCreature()->ResolveTextureReplace(pEffect->m_nRowIndex))
        {
            nResult = STORE_EFFECT;
        }
    }
    return nResult;
}

// PC 0x0050C1D0
int CEffectListHandler::OnRemoveEffectTextureReplace(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->ResolveTextureReplace(0);
    }
    return DELETE_EFFECT;
}

// PC 0x0050C210
int CEffectListHandler::OnApplyEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pEffect->m_fDuration = 10.0f;
        pEffect->m_fHeartbeatInterval = 0.033f;
        pEffect->SetFloat(0, 1.0f);
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050C260
int CEffectListHandler::OnPulseEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL || pEffect == NULL)
    {
        return STORE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature->GetAnimBase() == NULL || pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) == NULL)
    {
        return STORE_EFFECT;
    }

    Gob* pModel = pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    float fScale = pEffect->GetFloat(0) - 0.025f;
    pModel->SetObjectScale(fScale, true);
    pEffect->SetFloat(0, fScale);
    return STORE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050C320
int CEffectListHandler::OnApplyEffectSignalEvent(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        int nEventNumber = pEffect->m_nRowIndex;
        CScriptEvent* pScriptEvent = new CScriptEvent();
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_USERDEFINED;
        pScriptEvent->SetInteger(0, nEventNumber);
        g_pAppBase->m_pAIMaster->AddEventDeltaTime(0, 0, pEffect->m_oidCreator, pEffect->m_oidCreator, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectSignalEvent(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050C3F0
int CEffectListHandler::OnApplyEffectUnblockable(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_UNBLOCKABLE, TRUE, (unsigned long)-1, 2.0f);
        if (CCrustEffect::IsEffectActive(pObject->GetId(), CRUST_EFFECT_GENERIC_UNBLOCKABLE, TRUE))
        {
            CCrustEffect::Finish(pObject->GetId(), CRUST_EFFECT_GENERIC_UNBLOCKABLE, FALSE);
        }
        CCrustEffect::Create(CRUST_EFFECT_UNBLOCKABLE_STATUS, pObject->GetId(), EFFECT_LOD_NEVER, -2, TRUE, FALSE, TRUE);
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050C4B0
int CEffectListHandler::OnRemoveEffectUnblockable(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_UNBLOCKABLE, FALSE, (unsigned long)-1, 2.0f);
        CCrustEffect::Finish(pObject->GetId(), CRUST_EFFECT_UNBLOCKABLE_STATUS, FALSE);
    }
    return DELETE_EFFECT;
}

// TODO 0x0050C510 OnApplyEffectStatShield

// TODO 0x0050C660 OnRemoveEffectStatShield

// TODO 0x0050C760 OnApplyEffectTimeStop

// TODO 0x0050C8A0 OnRemoveEffectTimeStop

// TODO 0x0050C9B0 OnApplyEffectHarmonicStart

int CEffectListHandler::OnRemoveEffectHarmonicStart(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CB90
int CEffectListHandler::OnApplyEffectNoWeaponDrain(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_NO_WEAPON_DRAIN, TRUE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050CBD0
int CEffectListHandler::OnRemoveEffectNoWeaponDrain(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_NO_WEAPON_DRAIN, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050CC10
int CEffectListHandler::OnApplyEffectDamageIncrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_DAMAGE_BONUS, TRUE, pEffect->m_nRowIndex, 2.0f);
    }
    return nResult;
}

// PC 0x0050CC60
int CEffectListHandler::OnRemoveEffectDamageIncrease(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_DAMAGE_BONUS, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050CCA0
int CEffectListHandler::OnApplyEffectAddFocusPacket(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        pCreature->m_cFocus.SetPacketsMax((int)pCreature->m_cFocus.m_fPacketsMax + (int)pEffect->GetFloat(0));
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusPacket(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CD30
int CEffectListHandler::OnApplyEffectAddFocusDamageBonus(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        pCreature->m_cFocus.m_fDamage = pEffect->GetFloat(0);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusDamageBonus(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CD80
int CEffectListHandler::OnApplyEffectAddFocusSpeed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        pCreature->m_cFocus.m_fTimeFactor = pEffect->GetFloat(0);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusSpeed(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CDD0
int CEffectListHandler::OnApplyEffectAddFocusInvul(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pEffect->GetFloat(0) > 0.0f)
        {
            pCreature->m_cFocus.m_bInvulnerable = TRUE;
        }
        else
        {
            pCreature->m_cFocus.m_bInvulnerable = FALSE;
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusInvul(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CE40
int CEffectListHandler::OnApplyEffectAddFocusVul(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pEffect->GetFloat(0) > 0.0f)
        {
            pCreature->m_cFocus.m_bVulnerable = TRUE;
        }
        else
        {
            pCreature->m_cFocus.m_bVulnerable = FALSE;
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusVul(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CEB0
int CEffectListHandler::OnApplyEffectAddFocusDazed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        pCreature->m_cFocus.m_fDazed = pEffect->GetFloat(0);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusDazed(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CF00
int CEffectListHandler::OnApplyEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// TODO 0x0050DFF0 OnPulseEffectDEBUGShowDuration

int CEffectListHandler::OnRemoveEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

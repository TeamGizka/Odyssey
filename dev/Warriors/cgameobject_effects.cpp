///////////////////////////////////////////////////////////////////////////////
//  cgameobject_effects.cpp
//  The game effects applied to a game object: applying, timing out, pulsing
//  and removing them.
///////////////////////////////////////////////////////////////////////////////

#include "cgameobject_effects.h"
#include "cgameobject.h"
#include "cgameeffect.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ccrusteffect.h"
#include "cfloatymanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "aimaster.h"
#include "ceffectlisthandler.h"
#include "crules.h"
#include "worldtimer.h"
#include "resgff.h"

// Lets every effect through, whatever the state of the object
extern int g_boForceAllowEffects;

// The crust effects shown when an effect is resisted
#define CRUSTEFFECT_RESIST          185
#define CRUSTEFFECT_RESIST_LARGE    192

// The sound set entry and floaty text of a resisted effect
#define SOUNDSET_RESIST             28
#define TLK_STRREF_RESISTED         116743
#define FLOATY_TYPE_RESIST          17

// PC 0x004E03E0
CGameObject_Effects::CGameObject_Effects()
{
    m_pParent = NULL;
    m_nApplyDepth = 0;
    m_nEffectListPosition = 0;
    m_bEffectsChanged = FALSE;
    m_nCurrentEffect = -1;
}

// PC 0x004E0440
void CGameObject_Effects::Clean()
{
    if (m_lEffects.num > 0 && m_pParent)
    {
        m_pParent->ClearAllEffects();
    }

    m_lEffectTargets.RemoveAll();

    while (m_lPendingEffects.num > 0)
    {
        CGameEffect* pEffect = m_lPendingEffects[0];
        m_lPendingEffects.DelIndex(0);
        delete pEffect;
    }
    m_lPendingEffects.RemoveAll();

    while (m_lDelayedEffects.num > 0)
    {
        CGameEffect* pEffect = m_lDelayedEffects[0];
        m_lDelayedEffects.DelIndex(0);
        delete pEffect;
    }
    m_lDelayedEffects.RemoveAll();
}

// PC 0x004E05B0
BOOL CGameObject_Effects::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cEffectList;
    CResStruct cEffect;
    int bSuccess = TRUE;

    m_nEffectListPosition = pRes->ReadFieldWORD(pStruct, "EffectListPosition", bSuccess, 0);
    if (pRes->GetList(&cEffectList, pStruct, "EffectList"))
    {
        for (unsigned int i = 0; i < pRes->GetListCount(&cEffectList); i++)
        {
            if (pRes->GetListElement(&cEffect, &cEffectList, i))
            {
                CGameEffect* pEffect = new CGameEffect(FALSE);
                pEffect->LoadGameEffect(pRes, &cEffect);
                m_lPendingEffects.Add(pEffect);
            }
        }
    }
    return TRUE;
}

// PC 0x004E0080
BOOL CGameObject_Effects::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cEffectList;
    CResStruct cEffect;

    if (m_nEffectListPosition != 0)
    {
        pRes->WriteFieldWORD(pStruct, m_nEffectListPosition, "EffectListPosition");
    }

    pRes->AddList(&cEffectList, pStruct, "EffectList");
    for (int i = 0; i < m_lEffects.num; i++)
    {
        pRes->AddListElement(&cEffect, &cEffectList, 0);
        m_lEffects[i]->SaveGameEffect(pRes, &cEffect);
    }
    return TRUE;
}

// PC 0x004E1530
void CGameObject_Effects::Activate()
{
    for (int i = 0; i < m_lPendingEffects.num; i++)
    {
        ApplyEffect(m_lPendingEffects[i], TRUE, FALSE);
    }
    m_lPendingEffects.num = 0;
}

// PC 0x004E0D90
BOOL CGameObject_Effects::ApplyEffect(CGameEffect* pEffect, int bLoadingGame, int bLinked)
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    int nResisted = 0;
    BOOL bShowResist = TRUE;

    CWorldTimer* pTimer;
    if (pEffect->m_bScripted)
    {
        pTimer = g_pAppBase->m_pWorldTimer;
    }
    else
    {
        pTimer = g_pAppBase->m_pGameTimer;
    }
    pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);

    pEffect->m_bSkipOnLoad = m_nApplyDepth != 0 || !pEffect->m_bExpose;

    BOOL bResisted = FALSE;
    BOOL bCanResist = FALSE;
    if (GetParent()->GetId() != pEffect->m_oidCreator)
    {
        if ((pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL) || pEffect->m_bScripted)
        {
            bCanResist = TRUE;
        }
        bResisted = pEffect->m_nEffectiveDamage < (unsigned int)GetParent()->GetEffectResistance(pEffect->m_nSpellId, bCanResist, pEffect->m_oidCreator.GetId(), nResisted);
    }

    if (GetParent()->AsCCreature())
    {
        if (bResisted)
        {
            if (nResisted || GetParent()->AsCCreature()->GetStatus(STATUS_BLOCKING) || pEffect->m_nType == EFFECT_TYPE_KNOCKBACK)
            {
                bShowResist = FALSE;
            }
        }

        if (bCanResist && !bResisted && (pEffect->m_nType != EFFECT_TYPE_KNOCKBACK || !pEffect->GetInteger(2)) && !pEffect->m_bKeepBlockEffect)
        {
            if (GetParent()->AsCCreature()->GetStatus(STATUS_BLOCKING))
            {
                GetParent()->AsCCreature()->BreakBlock();
            }
        }
    }

    BOOL bKnockedDown = FALSE;
    if (GetParent()->AsCCreature() && GetParent()->AsCCreature()->GetStatus(STATUS_KNOCKED_DOWN))
    {
        if (pEffect->m_nType != EFFECT_TYPE_RESURRECTION && pEffect->m_nType != EFFECT_TYPE_DEATH)
        {
            bKnockedDown = TRUE;
        }
    }

    if (!g_boForceAllowEffects && (!GetParent()->IsActive() || bResisted || bKnockedDown))
    {
        if (pEffect->m_nType == CEffectListHandler::EFFECT_LINKEFFECTS && bLinked == TRUE)
        {
            if (m_bUpdatingEffects == TRUE)
            {
                RemoveEffectById(pEffect->m_nID, FALSE);
                return FALSE;
            }
        }
        else if (bResisted && bShowResist)
        {
            int nCrustEffect = CRUSTEFFECT_RESIST;
            if (GetParent()->AsCCreature() && GetParent()->AsCCreature()->IsLarge())
            {
                nCrustEffect = CRUSTEFFECT_RESIST_LARGE;
            }

            if (GetParent()->AsCCreature())
            {
                CCrustEffect::Create(nCrustEffect, GetParent()->GetId(), EFFECT_LOD_HIGH, -1, TRUE, FALSE, TRUE);
                CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
                if (pCreator && pCreator->AsCPlayerCreature() && pCreator->IsValidCombatTarget(GetParent()->AsCCreature()))
                {
                    pCreator->SoundSource_PlaySoundSet(SOUNDSET_RESIST);
                }
            }

            if (g_pAppBase->GetCampaign()->GetPlayerCreature() &&
                g_pAppBase->GetCampaign()->GetPlayerCreature()->SameCombatArea(GetParent()->AsCCreature()))
            {
                CFloatyManager().CreateFloatyTextFireAndForget(GetParent(), FLOATY_TYPE_RESIST, TLK_STRREF_RESISTED);
            }
        }

        delete pEffect;
        return FALSE;
    }

    if (pEffect->m_fDelay > 0.0f)
    {
        DelayEffect(pEffect);
        return TRUE;
    }

    unsigned short nDurationType = pEffect->m_nSubType & CGameEffect::DURATION_MASK;
    if ((nDurationType == CGameEffect::DURATION_TYPE_TEMPORARY || nDurationType == CGameEffect::DURATION_TYPE_HEARTBEAT) &&
        !m_bEffectsChanged && pEffect->m_nType != EFFECT_TYPE_LINK)
    {
        int i = 0;
        while (i < m_lEffects.num)
        {
            CGameEffect* pOther = m_lEffects[i];
            unsigned short nOtherDurationType;
            if (pOther == NULL ||
                ((nOtherDurationType = pOther->m_nSubType & CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_TEMPORARY &&
                 nOtherDurationType != CGameEffect::DURATION_TYPE_HEARTBEAT) ||
                (GetParent()->AsCPlayerCreature() &&
                 (pOther->m_nType == EFFECT_TYPE_RELEASEPOWERUP || pOther->m_nType == EFFECT_TYPE_MODSTATOVERTIME || pOther->m_nType == EFFECT_TYPE_MODSTYLETYPEDAMAGE)))
            {
                i++;
            }
            else
            {
                RemoveEffectById(pOther->m_nID, FALSE);
            }
        }
    }

    if (g_pAppBase->GetAIMaster()->OnEffectApplied(GetParent(), pEffect, bLoadingGame) != CEffectListHandler::DELETE_EFFECT)
    {
        m_bUpdatingEffects = FALSE;
        if (pEffect->IsTemporaryDuration())
        {
            float fDuration = pEffect->m_fOverrideDuration;
            if (fDuration <= 0.0f)
            {
                fDuration = pEffect->m_fDuration;
            }

            if (pEffect->m_bScripted)
            {
                pTimer = g_pAppBase->m_pWorldTimer;
            }
            else
            {
                pTimer = g_pAppBase->m_pGameTimer;
            }
            unsigned long nAddCalendarDay = pTimer->GetCalendarDayFromSeconds(fDuration);
            unsigned long nAddTimeOfDay = pTimer->GetTimeOfDayFromSeconds(fDuration);
            unsigned long nExpiryCalendarDay = 0;
            unsigned long nExpiryTimeOfDay = 0;
            pTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nAddCalendarDay, nAddTimeOfDay, &nExpiryCalendarDay, &nExpiryTimeOfDay);
            pEffect->SetExpiryTime(nExpiryCalendarDay, nExpiryTimeOfDay);

            if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT2)
            {
                unsigned long nIntervalCalendarDay = 0;
                unsigned long nIntervalTimeOfDay = 0;
                if (!pEffect->m_bImmediatePulse)
                {
                    nIntervalCalendarDay = pTimer->GetCalendarDayFromSeconds(pEffect->GetHeartbeatInterval());
                    nIntervalTimeOfDay = pTimer->GetTimeOfDayFromSeconds(pEffect->GetHeartbeatInterval());
                }
                pTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nIntervalCalendarDay, nIntervalTimeOfDay, &nExpiryCalendarDay, &nExpiryTimeOfDay);
                pEffect->SetNextHeartbeatTime(nExpiryCalendarDay, nExpiryTimeOfDay);
            }
        }

        int nPosition;
        for (nPosition = 0; nPosition < m_lEffects.num; nPosition++)
        {
            if (pEffect->m_nType < m_lEffects[nPosition]->m_nType)
            {
                break;
            }
        }
        m_lEffects.Insert(pEffect, nPosition);

        CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(pEffect->m_oidCreator);
        if (pCreator && pCreator->GetCGameObject_Effects())
        {
            pCreator->GetCGameObject_Effects()->AddEffectTarget(GetParent()->GetId().GetId());
        }
    }
    else if (pEffect->m_nType == CEffectListHandler::EFFECT_LINKEFFECTS && bLinked == TRUE && m_bUpdatingEffects == TRUE)
    {
        RemoveEffectById(pEffect->m_nID, FALSE);
    }
    else
    {
        delete pEffect;
    }
    return TRUE;
}

// PC 0x004E09C0
BOOL CGameObject_Effects::RemoveEffectById(unsigned __int64 nID, int bRemoveLinked)
{
    CAIMaster* pAIMaster = g_pAppBase->m_pAIMaster;
    BOOL bRemoved = FALSE;

    int i = 0;
    while (i < m_lEffects.num)
    {
        CGameEffect* pEffect = m_lEffects[i];
        if (pEffect->m_nID == nID)
        {
            CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(pEffect->m_oidCreator);
            pEffect->m_bBeingRemoved = TRUE;
            if (pAIMaster->OnEffectRemoved(m_pParent, pEffect) == CEffectListHandler::DELETE_EFFECT)
            {
                int nIndex;
                for (nIndex = 0; nIndex < m_lEffects.num; nIndex++)
                {
                    if (m_lEffects[nIndex] == pEffect)
                    {
                        break;
                    }
                }
                m_lEffects.DelIndex(nIndex);
                delete pEffect;
                bRemoved = TRUE;
                if (pCreator && pCreator->GetCGameObject_Effects())
                {
                    pCreator->GetCGameObject_Effects()->RemoveEffectTarget(m_pParent->GetId().GetId());
                }
                continue;
            }
            pEffect->m_bBeingRemoved = FALSE;
        }
        i++;
    }

    if (!bRemoved && !bRemoveLinked)
    {
        for (int j = 0; j < m_lDelayedEffects.num; j++)
        {
            CGameEffect* pDelayed = m_lDelayedEffects[j];
            if (pDelayed->m_nID == nID)
            {
                delete pDelayed;
                m_lDelayedEffects.DelIndex(j);
                break;
            }
        }
    }
    return bRemoved;
}

// PC 0x004E0720
void CGameObject_Effects::DelayEffect(CGameEffect* pEffect)
{
    if (pEffect)
    {
        CWorldTimer* pTimer;
        if (pEffect->m_bScripted)
        {
            pTimer = g_pAppBase->m_pWorldTimer;
        }
        else
        {
            pTimer = g_pAppBase->m_pGameTimer;
        }

        unsigned long nTimeOfDay = 0;
        unsigned long nCalendarDay = 0;
        pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);

        unsigned long nAddCalendarDay = pTimer->GetCalendarDayFromSeconds(pEffect->GetDelay());
        unsigned long nAddTimeOfDay = pTimer->GetTimeOfDayFromSeconds(pEffect->GetDelay());
        unsigned long nDelayCalendarDay = 0;
        unsigned long nDelayTimeOfDay = 0;
        pTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nAddCalendarDay, nAddTimeOfDay, &nDelayCalendarDay, &nDelayTimeOfDay);
        pEffect->SetDelayTime(nDelayCalendarDay, nDelayTimeOfDay);
        pEffect->m_fDelay = 0.0f;
        m_lDelayedEffects.Add(pEffect);
    }
}

// PC 0x004E0900
void CGameObject_Effects::RemoveEffect(CGameEffect* pEffect)
{
    CAIMaster* pAIMaster = g_pAppBase->m_pAIMaster;
    pEffect->m_bBeingRemoved = TRUE;
    if (pAIMaster->OnEffectRemoved(GetParent(), pEffect) == CEffectListHandler::DELETE_EFFECT)
    {
        m_lEffects.DelIndex(m_lEffects.IndexOf(pEffect));

        CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(pEffect->m_oidCreator);
        if (pCreator && pCreator->GetCGameObject_Effects())
        {
            pCreator->GetCGameObject_Effects()->RemoveEffectTarget(m_pParent->GetId().GetId());
        }
        delete pEffect;
    }
    else
    {
        pEffect->m_bBeingRemoved = FALSE;
    }
}

// PC 0x004E0800
void CGameObject_Effects::RemoveEffectTarget(unsigned long oidTarget)
{
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidTarget));
    if (pTarget && pTarget->GetCGameObject_Effects() && m_lEffectTargets.num > 0)
    {
        CExoArrayList<CGameEffect*>& lEffects = pTarget->GetCGameObject_Effects()->m_lEffects;
        BOOL bFound = FALSE;
        for (unsigned int i = 0; i < (unsigned int)lEffects.num && !bFound; i++)
        {
            if (lEffects[i]->m_oidCreator == GetParent()->m_oidSelf)
            {
                bFound = TRUE;
            }
        }

        if (!bFound && m_lEffectTargets.Contains(oidTarget))
        {
            m_lEffectTargets.Remove(oidTarget);
        }
    }
}

// PC 0x004E03A0
void CGameObject_Effects::AddEffectTarget(unsigned long oidTarget)
{
    m_lEffectTargets.AddUnique(oidTarget);
}

// PC 0x004E0BC0
void CGameObject_Effects::RemoveEffectByCreator(unsigned long oidCreator)
{
    if (m_lEffects.num > 0)
    {
        for (int i = 0; i < m_lEffects.num; i++)
        {
            if (m_lEffects[i]->m_oidCreator.m_nId == oidCreator)
            {
                RemoveEffect(m_lEffects[i]);
            }
        }
    }
}

// PC 0x004E13E0
void CGameObject_Effects::UpdateEffectList(unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    int i;
    for (i = m_lEffects.num - 1; i >= 0; i--)
    {
        if (i >= m_lEffects.num)
        {
            i = m_lEffects.num;
            continue;
        }

        CGameEffect* pEffect = m_lEffects[i];
        if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_TEMPORARY || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_TEMPORARY2)
        {
            if (HasEffectExpired(pEffect))
            {
                RemoveEffectById(pEffect->m_nID, FALSE);
            }
        }
        else if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT2)
        {
            if (UpdateHeartbeatEffect(pEffect) && g_pAppBase->GetAIMaster()->OnEffectPulsed(GetParent(), pEffect) == CEffectListHandler::DELETE_EFFECT)
            {
                RemoveEffect(pEffect);
            }
        }
    }

    for (i = m_lDelayedEffects.num - 1; i >= 0; i--)
    {
        if (i >= m_lDelayedEffects.num)
        {
            i = m_lDelayedEffects.num;
            continue;
        }

        CGameEffect* pEffect = m_lDelayedEffects[i];
        if (HasDelayExpired(pEffect))
        {
            if (i >= 0 && i < m_lDelayedEffects.num)
            {
                m_lDelayedEffects.DelIndex(i);
            }
            pEffect->m_fDelay = 0.0f;
            ApplyEffect(pEffect, FALSE, FALSE);
        }
    }
}

// PC 0x004DFFE0
BOOL CGameObject_Effects::HasEffectExpired(CGameEffect* pEffect)
{
    BOOL bExpired = FALSE;
    if (pEffect->m_fDuration != -1.0f)
    {
        CWorldTimer* pTimer;
        unsigned long nCalendarDay = 0;
        unsigned long nTimeOfDay = 0;
        unsigned long nExpiryCalendarDay = 0;
        unsigned long nExpiryTimeOfDay = 0;
        if (pEffect->m_bScripted)
        {
            pTimer = g_pAppBase->m_pWorldTimer;
        }
        else
        {
            pTimer = g_pAppBase->m_pGameTimer;
        }

        pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        pEffect->GetExpiryTime(&nExpiryCalendarDay, &nExpiryTimeOfDay);
        if (pTimer->CompareWorldTimes(nCalendarDay, nTimeOfDay, nExpiryCalendarDay, nExpiryTimeOfDay) == 1)
        {
            bExpired = TRUE;
        }
    }
    return bExpired;
}

// PC 0x004E0C50
BOOL CGameObject_Effects::UpdateHeartbeatEffect(CGameEffect* pEffect)
{
    BOOL bPulse = FALSE;
    if (HasEffectExpired(pEffect))
    {
        RemoveEffectById(pEffect->m_nID, FALSE);
    }
    else if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT2)
    {
        CWorldTimer* pTimer;
        if (pEffect->m_bScripted)
        {
            pTimer = g_pAppBase->m_pWorldTimer;
        }
        else
        {
            pTimer = g_pAppBase->m_pGameTimer;
        }

        unsigned long nCalendarDay = 0;
        unsigned long nTimeOfDay = 0;
        unsigned long nHeartbeatCalendarDay = 0;
        unsigned long nHeartbeatTimeOfDay = 0;
        pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        pEffect->GetNextHeartbeatTime(&nHeartbeatCalendarDay, &nHeartbeatTimeOfDay);
        bPulse = pTimer->CompareWorldTimes(nCalendarDay, nTimeOfDay, nHeartbeatCalendarDay, nHeartbeatTimeOfDay) == 1;
        if (bPulse)
        {
            unsigned long nNextCalendarDay = 0;
            unsigned long nNextTimeOfDay = 0;
            unsigned long nAddCalendarDay = pTimer->GetCalendarDayFromSeconds(pEffect->GetHeartbeatInterval());
            unsigned long nAddTimeOfDay = pTimer->GetTimeOfDayFromSeconds(pEffect->GetHeartbeatInterval());
            pTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nAddCalendarDay, nAddTimeOfDay, &nNextCalendarDay, &nNextTimeOfDay);
            pEffect->SetNextHeartbeatTime(nNextCalendarDay, nNextTimeOfDay);
        }
    }
    return bPulse;
}

// PC 0x004DFF40
BOOL CGameObject_Effects::HasDelayExpired(CGameEffect* pEffect)
{
    BOOL bExpired = FALSE;
    unsigned long nCalendarDay = 0;
    unsigned long nTimeOfDay = 0;
    unsigned long nDelayCalendarDay = 0;
    unsigned long nDelayTimeOfDay = 0;

    CWorldTimer* pTimer;
    if (pEffect->m_bScripted)
    {
        pTimer = g_pAppBase->m_pWorldTimer;
    }
    else
    {
        pTimer = g_pAppBase->m_pGameTimer;
    }

    pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    pEffect->GetDelayTime(&nDelayCalendarDay, &nDelayTimeOfDay);
    if (pTimer->CompareWorldTimes(nCalendarDay, nTimeOfDay, nDelayCalendarDay, nDelayTimeOfDay) == 1)
    {
        bExpired = TRUE;
    }
    return bExpired;
}

// PC 0x004E0130
BOOL CGameObject_Effects::HasSpellEffectApplied(unsigned long nSpellId)
{
    if (nSpellId != 0xFFFFFFFF)
    {
        for (int i = 0; i < m_lEffects.num; i++)
        {
            if (m_lEffects[i]->m_nSpellId == nSpellId)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// PC 0x004E0190
CGameEffect* CGameObject_Effects::GetEffect(int nIndex)
{
    CGameEffect* pEffect = NULL;
    if (nIndex >= 0 && nIndex < m_lEffects.num)
    {
        pEffect = m_lEffects[nIndex];
    }
    return pEffect;
}

// PC 0x004E01B0
CGameEffect* CGameObject_Effects::FindEffect(int nType, int nRowIndex)
{
    CGameEffect* pEffect = NULL;
    for (int i = 0; i < m_lEffects.num; i++)
    {
        if (m_lEffects[i]->m_nType == nType && (nRowIndex == -1 || m_lEffects[i]->m_nRowIndex == nRowIndex))
        {
            pEffect = m_lEffects[i];
            break;
        }
    }
    return pEffect;
}

// PC 0x004E0280
CGameEffect* CGameObject_Effects::Find2DAEffect(int nRow, int nRowIndex)
{
    int nEffectId = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_EFFECTS)->GetINTEntry(nRow, "EffectID", &nEffectId);
    return FindEffect(nEffectId, nRowIndex);
}

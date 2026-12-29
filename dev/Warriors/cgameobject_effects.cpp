///////////////////////////////////////////////////////////////////////////////
//  cgameobject_effects.cpp
//  The game effects applied to a game object: applying, timing out, pulsing
//  and removing them.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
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

// PC 0x004E03A0
void CGameObject_Effects::AddEffectTarget(unsigned long oidTarget)
{
    m_lEffectTargets.AddUnique(oidTarget);
}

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

    m_lEffectTargets.SetSize(0);

    while (m_lPendingEffects.num > 0)
    {
        CGameEffect* pEffect = m_lPendingEffects[0];
        m_lPendingEffects.DelIndex(0);
        delete pEffect;
    }
    m_lPendingEffects.SetSize(0);

    while (m_lDelayedEffects.num > 0)
    {
        CGameEffect* pEffect = m_lDelayedEffects[0];
        m_lDelayedEffects.DelIndex(0);
        delete pEffect;
    }
    m_lDelayedEffects.SetSize(0);
}

// PC 0x004E05B0
BOOL CGameObject_Effects::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cEffectList;
    CResStruct cEffect;
    BOOL bSuccess = TRUE;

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
BOOL CGameObject_Effects::ApplyEffect(CGameEffect* pEffect, BOOL bLoadingGame, BOOL bLinked)
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    int nResisted = 0;
    BOOL bShowResist = TRUE;

    if (pEffect->m_bScripted)
    {
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    }
    else
    {
        g_pAppBase->GetGameTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    }

    pEffect->m_bSkipOnLoad = m_nApplyDepth != 0 || !pEffect->m_bExpose;

    BOOL bResisted = FALSE;
    BOOL bCanResist = FALSE;
    unsigned long oidCreator = pEffect->GetCreator().GetId();
    if (GetParent()->GetId().GetId() != oidCreator)
    {
        bCanResist = (pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL) || pEffect->m_bScripted;
        bResisted = pEffect->m_nEffectiveDamage < (unsigned int)GetParent()->GetEffectResistance(pEffect->GetSpellId(), bCanResist, oidCreator, nResisted);
    }

    if (GetParent()->AsCCreature())
    {
        if (bResisted)
        {
            if (nResisted || GetParent()->AsCCreature()->GetStatus(STATUS_BLOCKING) || pEffect->GetType() == EFFECT_TYPE_KNOCKBACK)
            {
                bShowResist = FALSE;
            }
        }

        if (bCanResist && !bResisted && (pEffect->GetType() != EFFECT_TYPE_KNOCKBACK || !pEffect->GetInteger(2)) && !pEffect->m_bKeepBlockEffect)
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
        if (pEffect->GetType() != EFFECT_TYPE_RESURRECTION && pEffect->GetType() != EFFECT_TYPE_DEATH)
        {
            bKnockedDown = TRUE;
        }
    }

    if (!g_boForceAllowEffects && (!GetParent()->IsActive() || bResisted || bKnockedDown))
    {
        if (pEffect->GetType() == CEffectListHandler::EFFECT_LINK && bLinked == TRUE)
        {
            if (m_bUpdatingEffects == TRUE)
            {
                RemoveEffectById(pEffect->GetID(), FALSE);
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
                CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->GetCreator());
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

    if (pEffect->GetDelay() > 0.0f)
    {
        DelayEffect(pEffect);
        return TRUE;
    }

    if (pEffect->HasExpiryTime() &&
        !m_bEffectsChanged && pEffect->GetType() != EFFECT_TYPE_LINK)
    {
        int i = 0;
        while (i < m_lEffects.GetSize())
        {
            CGameEffect* pOther = m_lEffects[i];
            if (pOther == NULL ||
                !pOther->HasExpiryTime() ||
                (GetParent()->AsCPlayerCreature() &&
                 (pOther->GetType() == EFFECT_TYPE_RELEASEPOWERUP || pOther->GetType() == EFFECT_TYPE_MODSTATOVERTIME || pOther->GetType() == EFFECT_TYPE_MODSTYLETYPEDAMAGE)))
            {
                i++;
            }
            else
            {
                RemoveEffectById(pOther->GetID(), FALSE);
            }
        }
    }

    if (g_pAppBase->GetAIMaster()->OnEffectApplied(GetParent(), pEffect, bLoadingGame) != CEffectListHandler::DELETE_EFFECT)
    {
        m_bUpdatingEffects = FALSE;
        if (pEffect->IsTemporaryDuration())
        {
            float fDuration = pEffect->GetOverrideDuration();
            if (!(fDuration > 0.0f))
            {
                fDuration = pEffect->GetDuration();
            }

            CWorldTimer* pTimer;
            if (pEffect->m_bScripted)
            {
                pTimer = g_pAppBase->GetWorldTimer();
            }
            else
            {
                pTimer = g_pAppBase->GetGameTimer();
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
        for (nPosition = 0; nPosition < m_lEffects.GetSize(); nPosition++)
        {
            if (pEffect->GetType() < m_lEffects[nPosition]->GetType())
            {
                break;
            }
        }
        m_lEffects.Insert(pEffect, nPosition);

        CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(pEffect->GetCreator());
        if (pCreator && pCreator->GetCGameObject_Effects())
        {
            pCreator->GetCGameObject_Effects()->AddEffectTarget(GetParent()->GetId().GetId());
        }
    }
    else if (pEffect->GetType() == CEffectListHandler::EFFECT_LINK && bLinked == TRUE && m_bUpdatingEffects == TRUE)
    {
        RemoveEffectById(pEffect->GetID(), FALSE);
    }
    else
    {
        delete pEffect;
    }
    return TRUE;
}

// PC 0x004E0720
void CGameObject_Effects::DelayEffect(CGameEffect* pEffect)
{
    if (pEffect)
    {
        CWorldTimer* pTimer;
        if (pEffect->m_bScripted)
        {
            pTimer = g_pAppBase->GetWorldTimer();
        }
        else
        {
            pTimer = g_pAppBase->GetGameTimer();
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
    CAIMaster* pAIMaster = g_pAppBase->GetAIMaster();
    pEffect->m_bBeingRemoved = TRUE;
    if (pAIMaster->OnEffectRemoved(GetParent(), pEffect) == CEffectListHandler::DELETE_EFFECT)
    {
        m_lEffects.DelIndex(m_lEffects.IndexOf(pEffect));

        CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(pEffect->GetCreator());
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

// PC 0x004E09C0
BOOL CGameObject_Effects::RemoveEffectById(unsigned __int64 nID, BOOL bRemoveLinked)
{
    BOOL bRemoved = FALSE;
    CAIMaster* pAIMaster = g_pAppBase->GetAIMaster();
    CExoArrayList<CGameEffect*>& lEffects = m_lEffects;

    int i = 0;
    while (i < lEffects.num)
    {
        CGameEffect* pEffect = lEffects[i];
        if (pEffect->GetID() == nID)
        {
            CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(pEffect->GetCreator());
            pEffect->m_bBeingRemoved = TRUE;
            if (pAIMaster->OnEffectRemoved(GetParent(), pEffect) == CEffectListHandler::DELETE_EFFECT)
            {
                int nIndex;
                for (nIndex = 0; nIndex < lEffects.num; nIndex++)
                {
                    if (lEffects[nIndex] == pEffect)
                    {
                        break;
                    }
                }
                lEffects.DelIndex(nIndex);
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
            if (pDelayed->GetID() == nID)
            {
                delete pDelayed;
                m_lDelayedEffects.DelIndex(j);
                break;
            }
        }
    }
    return bRemoved;
}

// PC 0x004E0BC0
void CGameObject_Effects::RemoveEffectByCreator(unsigned long oidCreator)
{
    if (m_lEffects.num > 0)
    {
        for (int i = 0; i < m_lEffects.num; i++)
        {
            if (m_lEffects[i]->GetCreator().GetId() == oidCreator)
            {
                RemoveEffect(m_lEffects[i]);
            }
        }
    }
}

void CGameObject_Effects::RemoveSomeEffectsOfDurationType(unsigned short nDurationType)
{
    unsigned long nRemoved = 0;

    for (unsigned long i = 0; i < m_lEffects.num; i++)
    {
        if (m_lEffects[i]->GetDurationType() == nDurationType)
        {
            RemoveEffectById(m_lEffects[i]->GetID(), FALSE);
            i = 0;
            if (++nRemoved > 20)
            {
                break;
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
                RemoveEffectById(pEffect->GetID(), FALSE);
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

void CGameObject_Effects::PulseHeartbeatEffect(CGameEffect* pEffect)
{
    if (g_pAppBase->GetAIMaster()->OnEffectPulsed(GetParent(), pEffect) == CEffectListHandler::DELETE_EFFECT)
    {
        RemoveEffect(pEffect);
    }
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
        pTimer = g_pAppBase->GetWorldTimer();
    }
    else
    {
        pTimer = g_pAppBase->GetGameTimer();
    }

    pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    pEffect->GetDelayTime(&nDelayCalendarDay, &nDelayTimeOfDay);
    if (pTimer->CompareWorldTimes(nCalendarDay, nTimeOfDay, nDelayCalendarDay, nDelayTimeOfDay) == 1)
    {
        bExpired = TRUE;
    }
    return bExpired;
}

// PC 0x004DFFE0
BOOL CGameObject_Effects::HasEffectExpired(CGameEffect* pEffect)
{
    BOOL bExpired = FALSE;
    if (pEffect->GetDuration() != -1.0f)
    {
        CWorldTimer* pTimer;
        unsigned long nCalendarDay = 0;
        unsigned long nTimeOfDay = 0;
        unsigned long nExpiryCalendarDay = 0;
        unsigned long nExpiryTimeOfDay = 0;
        if (pEffect->m_bScripted)
        {
            pTimer = g_pAppBase->GetWorldTimer();
        }
        else
        {
            pTimer = g_pAppBase->GetGameTimer();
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
            if (lEffects[i]->GetCreator() == GetParent()->GetId())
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

void CGameObject_Effects::RemoveDelayedEffect(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lDelayedEffects.num)
    {
        m_lDelayedEffects.DelIndex(nIndex);
    }
}

void CGameObject_Effects::ClearSpellEffectsOnOthers()
{
    for (int i = m_lEffectTargets.num - 1; i >= 0; i--)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(m_lEffectTargets[i]));
        if (pObject != NULL && pObject->GetCGameObject_Effects() != NULL)
        {
            CGameObject_Effects* pTarget = pObject->GetCGameObject_Effects();
            for (int j = 0; j < pTarget->m_lEffects.num; j++)
            {
                if (pTarget->m_lEffects[j]->GetCreator() == GetParent()->GetId())
                {
                    pObject->GetCGameObject_Effects()->RemoveEffectById(pTarget->m_lEffects[j]->GetID(), FALSE);
                    j = 0;
                }
            }
        }
    }
    m_lEffectTargets.RemoveAll();
}

// PC 0x004E0130
BOOL CGameObject_Effects::HasSpellEffectApplied(unsigned long nSpellId)
{
    if (nSpellId != 0xFFFFFFFF)
    {
        for (int i = 0; i < m_lEffects.num; i++)
        {
            if (m_lEffects[i]->GetSpellId() == nSpellId)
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

CGameEffect* CGameObject_Effects::GetEffectByID(unsigned __int64 nID)
{
    return NULL;
}

// PC 0x004E01B0
CGameEffect* CGameObject_Effects::FindEffect(int nType, int nRowIndex)
{
    CGameEffect* pEffect = NULL;
    for (int i = 0; i < m_lEffects.num; i++)
    {
        if (m_lEffects[i]->m_nType == nType && (nRowIndex == -1 || m_lEffects[i]->GetRowIndex() == nRowIndex))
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

// PC 0x004E0C50
BOOL CGameObject_Effects::UpdateHeartbeatEffect(CGameEffect* pEffect)
{
    BOOL bPulse = FALSE;
    if (HasEffectExpired(pEffect))
    {
        RemoveEffectById(pEffect->GetID(), FALSE);
    }
    else if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT2)
    {
        CWorldTimer* pTimer;
        if (pEffect->m_bScripted)
        {
            pTimer = g_pAppBase->GetWorldTimer();
        }
        else
        {
            pTimer = g_pAppBase->GetGameTimer();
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

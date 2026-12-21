///////////////////////////////////////////////////////////////////////////////
//  ctargetingsystem.cpp
//
//  The combat target of a creature: the choice of it, its lock and whether it
//  may be attacked.
///////////////////////////////////////////////////////////////////////////////

#include "ctargetingsystem.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "ccombatai.h"
#include "ccombataiqueue.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "cfactions.h"
#include "crules.h"
#include "ctrigger.h"
#include "cfloatymanager.h"
#include "ccreatureappearance.h"
#include "artplaceable.h"

// how high over the target its health bar stands
#define TARGET_FLOATY_HEIGHT    1.8f

#define COMBAT_COOKIE_RANGE 3.0f

#define VISUALEFFECT_COMBAT_COOKIE      8016

#define REPUTATION_HOSTILE              0
#define REPUTATION_FRIENDLY             100

// PC 0x0046F150
CTargetingSystem::CTargetingSystem()
{
    m_oidTarget = CObjectId::INVALID_OID;
    m_oidLastTarget = CObjectId::INVALID_OID;
    m_nTargetType = TARGET_TYPE_NONE;
    m_nReserved12 = 0;
    m_bCombatCookie = FALSE;
    m_nReserved20 = 0;
    m_pCreature = NULL;
    m_nFavoredTargetClass = 0;
    m_nTargetChangeDelay = 0;
    m_nReserved36 = 0;
    m_bStealthed = FALSE;
}

// PC 0x0046F1A0
void CTargetingSystem::Init(CCreature* pCreature)
{
    if (m_bCombatCookie)
    {
        pCreature->VisualEffect_Destroy(VISUALEFFECT_COMBAT_COOKIE);
    }
    m_oidTarget = CObjectId::INVALID_OID;
    m_nTargetType = TARGET_TYPE_NONE;
    m_nReserved12 = 0;
    m_bCombatCookie = FALSE;
    m_nReserved20 = 0;
    m_nFavoredTargetClass = 0;
    m_nTargetChangeDelay = 0;
    m_nReserved36 = 0;
    m_bStealthed = FALSE;
    m_pCreature = pCreature;
    m_oidLastTarget = CObjectId::INVALID_OID;
}

// PC 0x0046F240
CObjectId CTargetingSystem::GetMainCombatTarget()
{
    CObjectId oidTarget;
    if (m_nTargetType == TARGET_TYPE_MAIN)
    {
        oidTarget = m_oidTarget;
    }
    return oidTarget;
}

// PC 0x0046F270
void CTargetingSystem::SetHasCombatCookie(CObjectId oidTarget)
{
    if (m_pCreature && !m_pCreature->AsCPlayerCreature())
    {
        if (!m_bCombatCookie && oidTarget != CObjectId::INVALID_ID)
        {
            m_oidTarget = oidTarget;
            m_bCombatCookie = TRUE;
            m_nTargetType = TARGET_TYPE_MAIN;
            m_pCreature->m_pCombatAI->m_pCombatQueue->RemoveAll();
        }
        else if (m_bCombatCookie)
        {
            m_bCombatCookie = FALSE;
            m_oidTarget = CObjectId::INVALID_ID;
            m_nTargetType = TARGET_TYPE_NONE;
        }
    }
}

// PC 0x0046F2E0
void CTargetingSystem::SetFavoredTargetClass(unsigned int nTargetClass)
{
    if (m_nFavoredTargetClass != nTargetClass)
    {
        switch (nTargetClass)
        {
        case 0:
            m_oidTarget = CObjectId::INVALID_OID;
            break;
        case TARGET_CLASS_PLAYER_TARGET:
        case TARGET_CLASS_OTHER:
        {
            m_nFavoredTargetClass = g_pRules->GetReputation(m_pCreature->GetCGameObject_AI()->m_nFaction, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_AI()->m_nFaction) == REPUTATION_FRIENDLY ? nTargetClass : 0;
            break;
        }
        }
    }
}

// PC 0x0046F350
void CTargetingSystem::SetBackgroundCombatTarget(CObjectId oidTarget)
{
    m_oidTarget = oidTarget;
    m_nTargetType = TARGET_TYPE_BACKGROUND;
    m_pCreature->ReorientToCombatTarget(NULL, TRUE, FALSE);
}

// PC 0x0046F370
CObjectId CTargetingSystem::GetBackgroundCombatTarget()
{
    if (m_nTargetType == TARGET_TYPE_BACKGROUND)
    {
        return m_oidTarget;
    }
    return CObjectId::INVALID_OID;
}

// PC 0x0046F3A0
int CTargetingSystem::GetCombatTargetValidity(CCreature* pTarget, int bCheckArea)
{
    if (pTarget == NULL)
    {
        return TARGET_VALIDITY_NEUTRAL;
    }
    if (m_pCreature->GetIsStunnedOrKnockedDown() || pTarget->GetIsStunnedOrKnockedDown() || !m_pCreature->IsActive() || !pTarget->IsActive())
    {
        return TARGET_VALIDITY_NONE;
    }
    if (m_pCreature == pTarget)
    {
        return TARGET_VALIDITY_NEUTRAL;
    }
    if (bCheckArea && !m_pCreature->SameCombatArea(pTarget))
    {
        return TARGET_VALIDITY_OTHER_AREA;
    }
    if (pTarget->m_cTargetingSystem.m_bStealthed)
    {
        return TARGET_VALIDITY_STEALTHED;
    }

    CCreature* pObserver;
    CCreature* pObserved;
    if (pTarget->AsCPlayerCreature())
    {
        pObserver = m_pCreature;
        pObserved = pTarget;
    }
    else
    {
        pObserver = pTarget;
        pObserved = m_pCreature;
    }
    unsigned char nReputation = g_pRules->GetReputation(pObserver->GetCGameObject_AI()->m_nFaction, pObserved->GetCGameObject_AI()->m_nFaction);
    if (nReputation == REPUTATION_FRIENDLY)
    {
        return TARGET_VALIDITY_FRIENDLY;
    }
    return nReputation == REPUTATION_NEUTRAL ? TARGET_VALIDITY_NEUTRAL : TARGET_VALIDITY_VALID;
}

// PC 0x0046F4D0
BOOL CTargetingSystem::LockTarget(CObjectId oidTarget)
{
    BOOL bLocked = FALSE;
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pTarget && !m_pCreature->AsCPlayerCreature())
    {
        if (g_pRules->GetReputation(m_pCreature->GetCGameObject_AI()->m_nFaction, pTarget->GetCGameObject_AI()->m_nFaction) == REPUTATION_HOSTILE)
        {
            m_oidLastTarget = oidTarget;
            bLocked = TRUE;
        }
    }
    return bLocked;
}

// PC 0x0046F550
BOOL CTargetingSystem::UnlockTarget()
{
    BOOL bUnlocked = FALSE;
    if (m_oidLastTarget != CObjectId::INVALID_OID)
    {
        m_oidLastTarget = CObjectId::INVALID_OID;
        bUnlocked = TRUE;
    }
    return bUnlocked;
}

// PC 0x0046F570
BOOL CTargetingSystem::HasLockedPlayer()
{
    if (m_oidLastTarget != CObjectId::INVALID_OID && m_oidLastTarget == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId())
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x0046F5B0
void CTargetingSystem::VerifyTargetClass(int bClearTarget)
{
    switch (m_nFavoredTargetClass)
    {
    case TARGET_CLASS_PLAYER_TARGET:
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (m_oidLastTarget != pPlayer->m_cTargetingSystem.GetMainCombatTarget())
        {
            m_oidLastTarget = pPlayer->m_cTargetingSystem.GetMainCombatTarget();
        }
        break;
    }
    case TARGET_CLASS_OTHER:
        if (bClearTarget)
        {
            if (m_oidTarget == g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cTargetingSystem.GetMainCombatTarget())
            {
                m_oidTarget = CObjectId::INVALID_OID;
            }
        }
        break;
    }
}

// PC 0x0046F650
void CTargetingSystem::CheckForChangesInStatus()
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned int nArea = pCampaign->GetActiveArea()->GetId().GetIndex();
    unsigned int nIndex = 0;
    for (CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
    {
        if (pCreature->m_cTargetingSystem.m_bCombatCookie)
        {
            pCreature->m_cTargetingSystem.SetHasCombatCookie(CObjectId());
        }
        if (pCreature != m_pCreature && pCreature->m_cTargetingSystem.m_nReserved12)
        {
            pCreature->m_cTargetingSystem.m_nReserved12 = 0;
        }
        if (pCreature->m_cTargetingSystem.m_nFavoredTargetClass)
        {
            pCreature->m_cTargetingSystem.VerifyTargetClass(TRUE);
        }
    }
}

// PC 0x0046F790
void CTargetingSystem::CheckCombatCookie()
{
    if (m_pCreature == NULL || (!m_nReserved12 && !m_bCombatCookie))
    {
        return;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
    if (m_nReserved12 && !m_nReserved20 &&
        (m_pCreature->m_pCombatAI->m_fMinAttackRange + COMBAT_COOKIE_RANGE < m_pCreature->m_pCombatAI->m_fTargetDistance ||
         m_pCreature->GetStatus(STATUS_HELPLESS) == TRUE || m_pCreature->GetStatus(STATUS_POISON_HELPLESS) == TRUE))
    {
        unsigned int nArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetIndex();
        unsigned int nIndex = 0;
        for (CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
        {
            if (pCreature != m_pCreature && !pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN))
            {
                if ((pCreature->m_cTargetingSystem.m_oidLastTarget == CObjectId::INVALID_OID || pCreature->m_cTargetingSystem.HasLockedPlayer()) &&
                    !pCreature->GetStatus(STATUS_HELPLESS) && !pCreature->GetStatus(STATUS_POISON_HELPLESS) && pCreature->IsValidCombatTarget(pPlayer))
                {
                    if (fastmag(pCreature->m_cPositional.m_vPosition - pPlayer->m_cPositional.m_vPosition) < m_pCreature->m_pCombatAI->m_fTargetDistance)
                    {
                        pCreature->m_cTargetingSystem.SetHasCombatCookie(pPlayer->GetId());
                        m_pCreature->m_cTargetingSystem.SetHasCombatCookie(CObjectId());
                        m_nReserved20 = TRUE;
                        return;
                    }
                }
            }
        }
    }
    else if (m_bCombatCookie)
    {
        CCreature* pTarget = pCampaign->GetCreature(pPlayer->GetMainCombatTarget());
        if (pTarget)
        {
            if (m_pCreature->GetStatus(STATUS_HELPLESS) == TRUE || m_pCreature->GetStatus(STATUS_POISON_HELPLESS) == TRUE ||
                m_pCreature->m_pCombatAI->m_fTargetDistance > pTarget->m_pCombatAI->m_fTargetDistance ||
                m_pCreature->GetIsStunnedOrKnockedDown() == TRUE ||
                (pTarget->m_pCombatAI->m_fMinAttackRange + COMBAT_COOKIE_RANGE > pTarget->m_pCombatAI->m_fTargetDistance &&
                 !pTarget->GetStatus(STATUS_HELPLESS) && !pTarget->GetStatus(STATUS_POISON_HELPLESS)))
            {
                SetHasCombatCookie(CObjectId());
                pTarget->m_cTargetingSystem.m_nReserved20 = FALSE;
            }
        }
        else if (m_pCreature->GetIsStunnedOrKnockedDown() == TRUE)
        {
            SetHasCombatCookie(CObjectId());
            unsigned int nArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetIndex();
            unsigned int nIndex = 0;
            for (CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
            {
                if (!pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN) && pCreature != m_pCreature &&
                    !pCreature->GetStatus(STATUS_HELPLESS) && !pCreature->GetStatus(STATUS_POISON_HELPLESS) && pCreature->IsValidCombatTarget(pPlayer))
                {
                    pCreature->m_cTargetingSystem.SetHasCombatCookie(pPlayer->GetId());
                    return;
                }
            }
        }
    }
}

// PC 0x0046FB20
void CTargetingSystem::FindNewTargetForPlayer(CPlayerCreature* pPlayer)
{
    CCreature* pClosest = NULL;
    float fClosest = FLT_MAX;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned int nArea = pCampaign->GetActiveArea()->GetId().GetIndex();
    unsigned int nIndex = 0;
    for (CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
    {
        if (pCreature != m_pCreature && !pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN))
        {
            if ((pCreature->m_cTargetingSystem.m_oidLastTarget == CObjectId::INVALID_OID || pCreature->m_cTargetingSystem.m_oidLastTarget == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId()) &&
                !pCreature->GetStatus(STATUS_HELPLESS) && !pCreature->GetStatus(STATUS_POISON_HELPLESS) && pCreature->IsValidCombatTarget(pPlayer))
            {
                float fDistance = fastmag(pCreature->m_cPositional.m_vPosition - pPlayer->m_cPositional.m_vPosition);
                if (fDistance < fClosest)
                {
                    fClosest = fDistance;
                    pClosest = pCreature;
                }
            }
        }
    }
    if (pClosest)
    {
        pClosest->m_cTargetingSystem.SetTarget(pPlayer->GetId(), 2);
    }
}

// PC 0x0046FCC0
BOOL CTargetingSystem::IsValidTargetClass(CCreature* pTarget)
{
    if (pTarget == NULL)
    {
        return FALSE;
    }
    BOOL bValid = TRUE;
    switch (m_nFavoredTargetClass)
    {
    case TARGET_CLASS_PLAYER_TARGET:
        if (pTarget->GetId() != g_pAppBase->GetCampaign()->GetPlayerCreature()->GetMainCombatTarget())
        {
            bValid = FALSE;
        }
        break;
    case TARGET_CLASS_OTHER:
        if (pTarget->GetId() == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetMainCombatTarget())
        {
            bValid = FALSE;
        }
        break;
    }
    return bValid;
}

// PC 0x0046FD40
BOOL CTargetingSystem::ShareSameCombatAreas(CCreature* pFirst, CCreature* pSecond)
{
    if (pFirst && pSecond && pFirst->m_pTriggerList->GetCombatAreaCount(TRUE) > 0 && pSecond->m_pTriggerList->GetCombatAreaCount(TRUE) > 0)
    {
        CExoArrayList<CObjectId> lDifference;
        pFirst->m_pTriggerList->m_lTriggers.Difference(pSecond->m_pTriggerList->m_lTriggers, lDifference);
        for (int i = 0; i < lDifference.num; i++)
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(lDifference[i]);
            if (pObject && pObject->AsCTrigger() && pObject->AsCTrigger()->m_pCombatAreaInfo && pObject->AsCTrigger()->m_pCombatAreaInfo->m_bActive)
            {
                return FALSE;
            }
        }
        lDifference.num = 0;
        pSecond->m_pTriggerList->m_lTriggers.Difference(pFirst->m_pTriggerList->m_lTriggers, lDifference);
        for (int i = 0; i < lDifference.num; i++)
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(lDifference[i]);
            if (pObject && pObject->AsCTrigger() && pObject->AsCTrigger()->m_pCombatAreaInfo && pObject->AsCTrigger()->m_pCombatAreaInfo->m_bActive)
            {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x0046FF70
void CTargetingSystem::SetMainCombatTarget(CObjectId oidTarget, int bForce)
{
    if (m_pCreature == NULL)
    {
        return;
    }
    if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0)
    {
        if (m_pCreature->AsCPlayerCreature())
        {
            CCreature* pOldTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
            if (pOldTarget)
            {
                pOldTarget->VisualEffect_Destroy(VFX_PAUSED_SELECTION);
                CFloatyManager().KillElementManaged(m_pCreature->AsCPlayerCreature()->m_nTargetFloaty, CObjectId::INVALID_OID);
            }
            else
            {
                CGameObject* pOldObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget);
                if (pOldObject && pOldObject->AsCArtPlaceable())
                {
                    pOldObject->VisualEffect_Destroy(VFX_PAUSED_SELECTION);
                    CFloatyManager().KillElementManaged(m_pCreature->AsCPlayerCreature()->m_nTargetFloaty, CObjectId::INVALID_OID);
                }
            }
        }
        if (!bForce)
        {
            return;
        }
    }
    CObjectId oidPrevious;
    if (m_oidTarget != oidTarget)
    {
        oidPrevious = m_oidTarget;
    }
    m_oidTarget = oidTarget;
    m_nTargetType = TARGET_TYPE_MAIN;
    if (m_pCreature->AsCPlayerCreature())
    {
        CGameObject* pTarget = NULL;
        g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pTarget);
        if (pTarget)
        {
            if (pTarget->AsCCreature() || pTarget->AsCArtPlaceable())
            {
                pTarget->VisualEffect_Create(VFX_PAUSED_SELECTION, FALSE, EFFECT_LOD_NEVER, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
            }
            if (pTarget->AsCCreature())
            {
                CTargetingSystem* pTargetingSystem = &pTarget->AsCCreature()->m_cTargetingSystem;
                pTargetingSystem->CheckForChangesInStatus();
                pTargetingSystem->m_nReserved20 = 0;
                pTargetingSystem->m_nReserved12 = 1;
            }
        }
        if (oidPrevious != CObjectId::INVALID_ID)
        {
            CGameObject* pPrevious = NULL;
            g_pAppBase->GetCampaign()->GetGameObject(oidPrevious, &pPrevious);
            if (pPrevious && (pPrevious->AsCCreature() || pPrevious->AsCArtPlaceable()))
            {
                pPrevious->VisualEffect_Destroy(VFX_PAUSED_SELECTION);
                if (pTarget && !pTarget->AsCCreature() && pPrevious->AsCCreature())
                {
                    if (pPrevious->AsCCreature()->m_cTargetingSystem.m_nReserved20 == 0)
                    {
                        pPrevious->AsCCreature()->m_cTargetingSystem.SetHasCombatCookie(m_pCreature->m_oidSelf);
                    }
                    pPrevious->AsCCreature()->m_cTargetingSystem.m_nReserved12 = 0;
                }
            }
        }
        CFloatyManager().KillElementManaged(m_pCreature->AsCPlayerCreature()->m_nTargetFloaty, CObjectId::INVALID_OID);
        if (pTarget && (!pTarget->AsCArtPlaceable() || !pTarget->GetPlotFlag()))
        {
            CFloatyProgressBar cProgressBar;
            cProgressBar.m_pObject = pTarget;
            cProgressBar.m_fScale = TARGET_FLOATY_HEIGHT;
            cProgressBar.m_fHeight = TARGET_FLOATY_HEIGHT;
            if (pTarget->AsCCreature())
            {
                cProgressBar.SetHook(pTarget->AsCCreature()->m_pAppearance->GetSkeletonType());
                cProgressBar.m_nMaximum = pTarget->AsCCreature()->GetHealthBase();
            }
            m_pCreature->AsCPlayerCreature()->m_nTargetFloaty = CFloatyManager().AddElementManaged(cProgressBar);
        }
    }
    else
    {
        m_pCreature->m_pCombatAI->OpponentChanged();
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pTarget)
        {
            pTarget->m_cTargetingSystem.m_nReserved12 = 0;
            m_pCreature->ReorientToCombatTarget(pTarget, TRUE, FALSE);
        }
    }
    if (m_oidTarget != CObjectId::INVALID_OID)
    {
        ResolveTargettingChanges();
    }
}

// PC 0x00470420
int CTargetingSystem::IsValidSubAreaCombatTarget(CCreature* pTarget, int bCheckArea)
{
    if (!bCheckArea)
    {
        return GetCombatTargetValidity(pTarget, FALSE);
    }
    if (ShareSameCombatAreas(m_pCreature, pTarget))
    {
        return GetCombatTargetValidity(pTarget, FALSE);
    }
    return TARGET_VALIDITY_OTHER_AREA;
}

// PC 0x004708F0
void CTargetingSystem::ResolveTargettingChanges()
{
    if (m_pCreature)
    {
        if (m_nTargetChangeDelay > 0)
        {
            m_nTargetChangeDelay--;
            if (m_nTargetChangeDelay != 0)
            {
                return;
            }
        }
        CObjectId oidTarget = GetMainCombatTarget();
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pTarget && pTarget->GetMainCombatTarget() != m_pCreature->GetId() && !pTarget->AsCPlayerCreature())
        {
            if (pTarget->m_cTargetingSystem.m_oidLastTarget == CObjectId::INVALID_OID || pTarget->m_cTargetingSystem.m_oidLastTarget == m_pCreature->GetId())
            {
                pTarget->SetMainCombatTarget(m_pCreature->GetId(), FALSE);
            }
        }
    }
}

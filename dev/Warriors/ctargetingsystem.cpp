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
#include "ccombatai_npc.h"
#include "ccombataiqueue.h"
#include "ccreatureappearance.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "cfactions.h"
#include "crules.h"
#include "ctrigger.h"
#include "cfloatymanager.h"
#include "artplaceable.h"
#include "ccombatanimation.h"

// how high over the target its health bar stands
#define TARGET_FLOATY_HEIGHT    1.8f

// how likely a creature turns between the player and the henchman, and helps the player
#define TARGET_HENCHMAN_CHANCE  0.005f
#define TARGET_PLAYER_CHANCE    0.3f
#define TARGET_ASSIST_CHANCE    0.7f
#define TARGET_HENCHMAN_UPDATES 120
#define COMBAT_COOKIE_RANGE 3.0f

#define VISUALEFFECT_COMBAT_COOKIE      8016

#define REPUTATION_HOSTILE              0
#define REPUTATION_FRIENDLY             100

// Switch: a creature that is not its target's target turns that target onto itself
const int enabletargetchanges = 1;

// PC 0x0046F150
CTargetingSystem::CTargetingSystem()
{
    m_oidTarget = CObjectId::INVALID_OID;
    m_oidLastTarget = CObjectId::INVALID_OID;
    m_nTargetType = TARGET_TYPE_NONE;
    m_bPlayerTarget = 0;
    m_bCombatCookie = FALSE;
    m_bCombatCookiePassed = 0;
    m_pCreature = NULL;
    m_nFavoredTargetClass = 0;
    m_nTargetChangeDelay = 0;
    m_nHenchmanTargetUpdates = 0;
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
    m_oidLastTarget = CObjectId::INVALID_OID;
    m_nTargetType = TARGET_TYPE_NONE;
    m_pCreature = pCreature;
    m_bPlayerTarget = 0;
    m_bCombatCookie = FALSE;
    m_bCombatCookiePassed = 0;
    m_nFavoredTargetClass = 0;
    m_nTargetChangeDelay = 0;
    m_nHenchmanTargetUpdates = 0;
    m_bStealthed = FALSE;
}

// PC 0x004709C0
BOOL CTargetingSystem::VerifyTarget()
{
    if (m_pCreature == NULL || m_pCreature->GetCombatAIDisabled())
    {
        return FALSE;
    }
    if (m_nHenchmanTargetUpdates > 0)
    {
        m_nHenchmanTargetUpdates++;
    }
    if (m_pCreature->AsCPlayerCreature())
    {
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
        if (pTarget && !pTarget->IsActive())
        {
            SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
        }
        else if (m_nTargetChangeDelay > 0)
        {
            ResolveTargettingChanges();
        }
        return FALSE;
    }
    CCreature* pCreature = m_pCreature;
    if (pCreature->GetIsStunnedOrKnockedDown())
    {
        if (m_pCreature->GetIsStunnedOrKnockedDown() && m_bCombatCookie)
        {
            CheckCombatCookie();
            return FALSE;
        }
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if ((GetMainCombatTarget() == pPlayer->GetId() || GetBackgroundCombatTarget() == pPlayer->GetId()) && !pPlayer->GetTargetLock())
        {
            FindNewTargetForPlayer(pPlayer);
            m_pCreature->SetMainCombatTarget(CObjectId::INVALID_ID, FALSE);
        }
        return FALSE;
    }

    CheckCombatCookie();
    if (m_nFavoredTargetClass)
    {
        VerifyTargetClass(FALSE);
    }
    if (m_oidLastTarget != CObjectId::INVALID_OID)
    {
        if (!m_pCreature->IsValidCombatTarget(g_pAppBase->GetCampaign()->GetCreature(m_oidLastTarget)))
        {
            UnlockTarget();
            m_oidTarget = CObjectId::INVALID_OID;
            goto SelectTarget;
        }
        if (m_oidLastTarget != m_oidTarget)
        {
            m_oidTarget = CObjectId::INVALID_OID;
            goto SelectTarget;
        }
    }
    if (m_oidTarget != CObjectId::INVALID_OID)
    {
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
        if (pTarget && pTarget->m_cTargetingSystem.m_bStealthed)
        {
            goto SelectTarget;
        }
        if (!m_bCombatCookie && !m_bPlayerTarget && m_nTargetType == TARGET_TYPE_MAIN)
        {
            if (!pTarget)
            {
                goto SelectTarget;
            }
            if (pTarget->GetMainCombatTarget() != m_pCreature->GetId() &&
                !(pTarget->AsCPlayerCreature() && pTarget->m_cTargetingSystem.m_nTargetChangeDelay > 0) &&
                !(pTarget->AsCPlayerCreature() && !pTarget->AsCPlayerCreature()->GetTargetLock()) &&
                !(pTarget->AsCPlayerCreature() && pTarget->GetMainCombatTarget() == CObjectId::INVALID_OID))
            {
                goto SelectTarget;
            }
        }
        else if (!m_bCombatCookie && !m_bPlayerTarget && m_nTargetType == TARGET_TYPE_BACKGROUND)
        {
            if (!pTarget || (pTarget->GetMainCombatTarget() != m_pCreature->GetId() &&
                             pTarget->m_cTargetingSystem.GetBackgroundCombatTarget() != CObjectId::INVALID_OID))
            {
                goto SelectTarget;
            }
        }
        if (pTarget)
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if ((pPlayer && pPlayer->GetMainCombatTarget() == m_pCreature->GetId()) || m_nHenchmanTargetUpdates > 0)
            {
                CObjectId oidHenchman = pPlayer->GetCurrentHenchmenObjectId();
                if (oidHenchman != CObjectId::INVALID_OID)
                {
                    if (pTarget->AsCPlayerCreature())
                    {
                        CCreature* pHenchman = g_pAppBase->GetCampaign()->GetCreature(oidHenchman);
                        if (pHenchman && m_pCreature->m_oidLastTarget.GetId() == oidHenchman.GetId() && pHenchman->GetBackgroundCombatTarget() == m_pCreature->GetId() &&
                            m_pCreature->GetCombatAI()->ThrowCoin(TARGET_HENCHMAN_CHANCE))
                        {
                            m_pCreature->SetMainCombatTarget(oidHenchman, FALSE);
                            m_nHenchmanTargetUpdates = 1;
                            return TRUE;
                        }
                    }
                    else if (pTarget->GetId() == oidHenchman && m_nHenchmanTargetUpdates > TARGET_HENCHMAN_UPDATES && m_pCreature->GetCombatAI()->ThrowCoin(TARGET_PLAYER_CHANCE))
                    {
                        m_nHenchmanTargetUpdates = 0;
                        goto SelectTarget;
                    }
                }
            }
            if (m_pCreature->IsValidCombatTarget(pTarget))
            {
                return TRUE;
            }
        }
    }

SelectTarget:
    BOOL bResult = SelectCombatTarget(TRUE);
    if (!bResult && m_oidTarget != CObjectId::INVALID_OID)
    {
        m_pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
        Init(m_pCreature);
    }
    return bResult;
}

// PC 0x00470470
BOOL CTargetingSystem::SelectCombatTarget(BOOL bCheckArea)
{
    if (m_pCreature == NULL || m_pCreature->AsCPlayerCreature())
    {
        return FALSE;
    }
    CCreature* pMain = NULL;
    CCreature* pBackground = NULL;
    CCreature* pAssist = NULL;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    float fNearest = FLT_MAX;
    CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
    if (m_oidLastTarget != CObjectId::INVALID_OID)
    {
        CCreature* pLocked = pCampaign->GetCreature(m_oidLastTarget);
        if (pLocked)
        {
            if (pLocked == pPlayer)
            {
                pBackground = pLocked;
            }
            else if (pLocked->m_cTargetingSystem.m_bPlayerTarget || pLocked->m_cTargetingSystem.m_bCombatCookie)
            {
                pBackground = pLocked;
            }
            else
            {
                pMain = pLocked;
            }
        }
    }
    else
    {
        BOOL bPlayerNear = FALSE;
        if (m_pCreature->m_cTargetingSystem.GetCombatTargetValidity(pPlayer, TRUE) == TARGET_VALIDITY_FRIENDLY)
        {
            if (m_pCreature->GetCombatAI()->ThrowCoin(TARGET_ASSIST_CHANCE))
            {
                CCreature* pPlayerTarget = pCampaign->GetCreature(pPlayer->GetMainCombatTarget());
                if (pPlayerTarget && IsValidTargetClass(pPlayerTarget))
                {
                    pAssist = pPlayer;
                }
            }
        }
        else if (m_pCreature->IsValidCombatTarget(pPlayer))
        {
            if (fastmag(pPlayer->m_cPositional.m_vPosition - m_pCreature->m_cPositional.m_vPosition) < 4.0f)
            {
                pBackground = pPlayer;
                bPlayerNear = TRUE;
            }
        }
        if (!bPlayerNear)
        {
            for (int nArea = 0; nArea < m_pCreature->GetTriggerList()->m_lTriggers.num; nArea++)
            {
                CTrigger* pArea = m_pCreature->GetTriggerList()->GetCombatArea(nArea, TRUE);
                if (pArea)
                {
                    int nParticipants = pArea->GetCombatAreaInfo()->m_lParticipants.num;
                    CObjectId oidParticipant;
                    for (int nParticipant = 0; nParticipant < nParticipants; nParticipant++)
                    {
                        oidParticipant = pArea->GetCombatAreaInfo()->GetParticipant(nParticipant);
                        CCreature* pCreature = pCampaign->GetCreature(oidParticipant);
                        if (pCreature && pCreature != m_pCreature)
                        {
                            if (IsValidSubAreaCombatTarget(pCreature, bCheckArea) == TARGET_VALIDITY_VALID && IsValidTargetClass(pCreature))
                            {
                                if (pCreature->GetMainCombatTarget() != CObjectId::INVALID_OID || pCreature->m_cTargetingSystem.m_oidLastTarget != CObjectId::INVALID_OID ||
                                    pCreature->m_cTargetingSystem.m_bPlayerTarget || pCreature->m_cTargetingSystem.m_bCombatCookie)
                                {
                                    pBackground = pCreature;
                                }
                                else
                                {
                                    float fDistance = fastmag(m_pCreature->m_cPositional.m_vPosition - pCreature->m_cPositional.m_vPosition);
                                    if (fDistance < fNearest)
                                    {
                                        fNearest = fDistance;
                                        pMain = pCreature;
                                    }
                                }
                            }
                            else if (!pAssist && IsValidSubAreaCombatTarget(pCreature, bCheckArea) == TARGET_VALIDITY_FRIENDLY &&
                                     m_pCreature->GetCombatTeam() == pCreature->GetCombatTeam() && pCreature->GetMainCombatTarget() != CObjectId::INVALID_OID)
                            {
                                if (IsValidTargetClass(pCampaign->GetCreature(pCreature->GetMainCombatTarget())))
                                {
                                    pAssist = pCreature;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (pMain)
    {
        SetMainCombatTarget(pMain->GetId(), FALSE);
        return TRUE;
    }
    if (pAssist)
    {
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(pAssist->m_cTargetingSystem.GetMainCombatTarget());
        if (pTarget)
        {
            SetBackgroundCombatTarget(pTarget->GetId());
            return TRUE;
        }
    }
    else if (m_oidLastTarget == CObjectId::INVALID_OID && m_pCreature->IsValidCombatTarget(pPlayer))
    {
        if (pPlayer->GetMainCombatTarget() == m_pCreature->GetId())
        {
            SetMainCombatTarget(pPlayer->GetId(), FALSE);
            return TRUE;
        }
        SetBackgroundCombatTarget(pPlayer->GetId());
        return TRUE;
    }
    else if (pBackground)
    {
        SetBackgroundCombatTarget(pBackground->GetId());
        return TRUE;
    }
    else if (m_nFavoredTargetClass == TARGET_CLASS_OTHER)
    {
        SetBackgroundCombatTarget(pPlayer->GetMainCombatTarget());
    }
    if (bCheckArea)
    {
        return SelectCombatTarget(FALSE);
    }
    return FALSE;
}

// PC 0x0046FF70
void CTargetingSystem::SetMainCombatTarget(CObjectId oidTarget, BOOL bForce)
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
                CFloatyManager().KillElementManaged(m_pCreature->AsCPlayerCreature()->GetTargetFloaty(), CObjectId::INVALID_OID);
            }
            else
            {
                CGameObject* pOldObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget);
                if (pOldObject && pOldObject->AsCArtPlaceable())
                {
                    pOldObject->VisualEffect_Destroy(VFX_PAUSED_SELECTION);
                    CFloatyManager().KillElementManaged(m_pCreature->AsCPlayerCreature()->GetTargetFloaty(), CObjectId::INVALID_OID);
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
                pTarget->AsCCreature()->GetTargetingSystem()->SetIsPlayerTarget(TRUE);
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
                    if (pPrevious->AsCCreature()->m_cTargetingSystem.m_bCombatCookiePassed == 0)
                    {
                        pPrevious->AsCCreature()->GetTargetingSystem()->SetHasCombatCookie(m_pCreature->GetId());
                    }
                    pPrevious->AsCCreature()->GetTargetingSystem()->SetIsPlayerTarget(FALSE);
                }
            }
        }
        CFloatyManager().KillElementManaged(m_pCreature->AsCPlayerCreature()->GetTargetFloaty(), CObjectId::INVALID_OID);
        if (pTarget && (!pTarget->AsCArtPlaceable() || !pTarget->GetPlotFlag()))
        {
            CFloatyProgressBar cProgressBar;
            cProgressBar.m_pObject = pTarget;
            cProgressBar.m_fStartHeight = TARGET_FLOATY_HEIGHT;
            cProgressBar.m_fEndHeight = TARGET_FLOATY_HEIGHT;
            if (pTarget->AsCCreature())
            {
                cProgressBar.SetHook(pTarget->AsCCreature()->GetAppearance()->GetFloatyHook());
                cProgressBar.m_nMaximum = pTarget->AsCCreature()->GetHealthBase();
            }
            unsigned int nFloaty = CFloatyManager().AddElementManaged(cProgressBar);
            m_pCreature->AsCPlayerCreature()->m_nTargetFloaty = nFloaty;
        }
    }
    else
    {
        m_pCreature->GetCombatAI()->OpponentChanged();
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pTarget)
        {
            pTarget->m_cTargetingSystem.m_bPlayerTarget = 0;
            m_pCreature->ReorientToCombatTarget(pTarget, TRUE, FALSE);
        }
    }
    if (m_oidTarget != CObjectId::INVALID_OID)
    {
        ResolveTargettingChanges();
    }
}

void CTargetingSystem::SetIsPlayerTarget(BOOL bIsPlayerTarget)
{
    if (bIsPlayerTarget)
    {
        CheckForChangesInStatus();
        m_bCombatCookiePassed = 0;
    }
    m_bPlayerTarget = bIsPlayerTarget;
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
            m_pCreature->GetCombatAI()->GetCombatQueue()->RemoveAll();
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
void CTargetingSystem::SetFavoredTargetClass(unsigned long nTargetClass)
{
    if (m_nFavoredTargetClass != nTargetClass)
    {
        switch (nTargetClass)
        {
        case TARGET_CLASS_NONE:
            m_oidTarget = CObjectId::INVALID_OID;
            break;
        case TARGET_CLASS_PLAYER_TARGET:
        case TARGET_CLASS_OTHER:
        {
            m_nFavoredTargetClass = g_pRules->GetReputation(m_pCreature->GetCGameObject_AI()->GetFaction(), g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_AI()->GetFaction()) == REPUTATION_FRIENDLY ? nTargetClass : 0;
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

// PC 0x0046F650
void CTargetingSystem::CheckForChangesInStatus()
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = pCampaign->GetActiveArea()->GetId().GetIndex();
    unsigned long nIndex = 0;
    CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex);
    while (pCreature)
    {
        if (pCreature->m_cTargetingSystem.m_bCombatCookie)
        {
            pCreature->m_cTargetingSystem.SetHasCombatCookie(CObjectId());
        }
        if (pCreature != m_pCreature && pCreature->m_cTargetingSystem.m_bPlayerTarget)
        {
            pCreature->m_cTargetingSystem.m_bPlayerTarget = 0;
        }
        if (pCreature->m_cTargetingSystem.m_nFavoredTargetClass)
        {
            pCreature->m_cTargetingSystem.VerifyTargetClass(TRUE);
        }
        pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex);
    }
}

// PC 0x004708F0
void CTargetingSystem::ResolveTargettingChanges()
{
    if (enabletargetchanges && m_pCreature)
    {
        if (m_nTargetChangeDelay > 0)
        {
            m_nTargetChangeDelay--;
            if (m_nTargetChangeDelay != 0)
            {
                return;
            }
        }
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        CCreature* pTarget = pCampaign->GetCreature(GetMainCombatTarget());
        if (pTarget && pTarget->GetMainCombatTarget() != m_pCreature->GetId() && !pTarget->AsCPlayerCreature())
        {
            if (pTarget->m_cTargetingSystem.m_oidLastTarget == CObjectId::INVALID_OID || CObjectId(pTarget->m_cTargetingSystem.m_oidLastTarget) == m_pCreature->GetId())
            {
                pTarget->SetMainCombatTarget(m_pCreature->GetId(), FALSE);
            }
        }
    }
}

// PC 0x0046F790
void CTargetingSystem::CheckCombatCookie()
{
    if (m_pCreature == NULL || (!m_bPlayerTarget && !m_bCombatCookie))
    {
        return;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
    if (m_bPlayerTarget && !m_bCombatCookiePassed &&
        (m_pCreature->GetCombatAI()->m_fMinAttackRange + COMBAT_COOKIE_RANGE < m_pCreature->GetCombatAI()->m_fTargetDistance ||
         m_pCreature->GetStatus(STATUS_HELPLESS) == TRUE || m_pCreature->GetStatus(STATUS_POISON_HELPLESS) == TRUE))
    {
        unsigned long nArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetIndex();
        unsigned long nIndex = 0;
        for (CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
        {
            if (pCreature != m_pCreature && !pCreature->GetIsStunnedOrKnockedDown())
            {
                if ((pCreature->m_cTargetingSystem.m_oidLastTarget == CObjectId::INVALID_OID || pCreature->m_cTargetingSystem.HasLockedPlayer()) &&
                    !pCreature->GetStatus(STATUS_HELPLESS) && !pCreature->GetStatus(STATUS_POISON_HELPLESS) && pCreature->IsValidCombatTarget(pPlayer))
                {
                    if (fastmag(pCreature->m_cPositional.m_vPosition - pPlayer->m_cPositional.m_vPosition) < m_pCreature->m_pCombatAI->m_fTargetDistance)
                    {
                        pCreature->m_cTargetingSystem.SetHasCombatCookie(pPlayer->GetId());
                        m_pCreature->m_cTargetingSystem.SetHasCombatCookie(CObjectId());
                        m_bCombatCookiePassed = TRUE;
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
                m_pCreature->GetCombatAI()->m_fTargetDistance > pTarget->GetCombatAI()->m_fTargetDistance ||
                m_pCreature->GetIsStunnedOrKnockedDown() == TRUE ||
                (pTarget->GetCombatAI()->m_fMinAttackRange + COMBAT_COOKIE_RANGE > pTarget->GetCombatAI()->m_fTargetDistance &&
                 !pTarget->GetStatus(STATUS_HELPLESS) && !pTarget->GetStatus(STATUS_POISON_HELPLESS)))
            {
                SetHasCombatCookie(CObjectId());
                pTarget->m_cTargetingSystem.m_bCombatCookiePassed = FALSE;
            }
        }
        else if (m_pCreature->GetIsStunnedOrKnockedDown() == TRUE)
        {
            SetHasCombatCookie(CObjectId());
            unsigned long nArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetIndex();
            unsigned long nIndex = 0;
            for (CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
            {
                if (!pCreature->GetIsStunnedOrKnockedDown() && pCreature != m_pCreature &&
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
    unsigned long nArea = pCampaign->GetActiveArea()->GetId().GetIndex();
    unsigned long nIndex = 0;
    for (CCreature* pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nIndex); pCreature; pCreature = (CCreature*)pCampaign->GetElementAt(nArea, OBJECT_TYPE_CREATURE, ++nIndex))
    {
        if (pCreature != m_pCreature && !pCreature->GetIsStunnedOrKnockedDown())
        {
            if ((pCreature->m_cTargetingSystem.m_oidLastTarget == CObjectId::INVALID_OID || pCreature->m_cTargetingSystem.HasLockedPlayer()) &&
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
        pClosest->m_cTargetingSystem.SetTarget(pPlayer->GetId(), TARGET_TYPE_BACKGROUND);
    }
}

BOOL CTargetingSystem::IsCombatAlly(const CObjectId& oidTarget, BOOL bCheckArea)
{
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pTarget)
    {
        int nValidity = GetCombatTargetValidity(pTarget, bCheckArea);
        return nValidity == TARGET_VALIDITY_FRIENDLY || nValidity == TARGET_VALIDITY_NEUTRAL;
    }
    return FALSE;
}

// PC 0x00470420
int CTargetingSystem::IsValidSubAreaCombatTarget(CCreature* pTarget, BOOL bCheckArea)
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

// PC 0x0046FD40
BOOL CTargetingSystem::ShareSameCombatAreas(CCreature* pFirst, CCreature* pSecond)
{
    if (pFirst && pSecond && pFirst->GetTriggerList()->GetCombatAreaCount(TRUE) > 0 && pSecond->GetTriggerList()->GetCombatAreaCount(TRUE) > 0)
    {
        CExoArrayList<CObjectId> lDifference;
        CTriggerList* pFirstList = pFirst->GetTriggerList();
        CTriggerList* pSecondList = pSecond->GetTriggerList();
        pFirstList->m_lTriggers.Difference(pSecondList->m_lTriggers, lDifference);
        for (int i = 0; i < lDifference.num; i++)
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(lDifference[i]);
            if (pObject && pObject->AsCTrigger() && pObject->AsCTrigger()->GetCombatAreaInfo() && pObject->AsCTrigger()->GetCombatAreaInfo()->m_bActive)
            {
                return FALSE;
            }
        }
        lDifference.num = 0;
        pFirstList = pFirst->GetTriggerList();
        pSecondList = pSecond->GetTriggerList();
        pSecondList->m_lTriggers.Difference(pFirstList->m_lTriggers, lDifference);
        for (int i = 0; i < lDifference.num; i++)
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(lDifference[i]);
            if (pObject && pObject->AsCTrigger() && pObject->AsCTrigger()->GetCombatAreaInfo() && pObject->AsCTrigger()->GetCombatAreaInfo()->m_bActive)
            {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x0046F3A0
int CTargetingSystem::GetCombatTargetValidity(CCreature* pTarget, BOOL bCheckArea)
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
    CGameObject_AI* pAI = pObserved->GetCGameObject_AI();
    unsigned char nReputation = g_pRules->GetReputation(pObserver->GetCGameObject_AI()->GetFaction(), pAI->GetFaction());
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
        if (g_pRules->GetReputation(m_pCreature->GetCGameObject_AI()->GetFaction(), pTarget->GetCGameObject_AI()->GetFaction()) == REPUTATION_HOSTILE)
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
void CTargetingSystem::VerifyTargetClass(BOOL bClearTarget)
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

BOOL CTargetingSystem::HasLockedTarget()
{
    return m_oidLastTarget != CObjectId::INVALID_OID;
}

// PC 0x0046FCC0
BOOL CTargetingSystem::IsValidTargetClass(CCreature* pTarget)
{
    if (pTarget == NULL)
    {
        return FALSE;
    }
    BOOL bValid = TRUE;
    CPlayerCreature* pPlayer;
    if (m_nFavoredTargetClass != TARGET_CLASS_NONE)
    {
        switch (m_nFavoredTargetClass)
        {
        case TARGET_CLASS_PLAYER_TARGET:
            pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pTarget->GetId() != pPlayer->GetMainCombatTarget())
            {
                bValid = FALSE;
            }
            break;
        case TARGET_CLASS_OTHER:
            pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pTarget->GetId() == pPlayer->GetMainCombatTarget())
            {
                bValid = FALSE;
            }
            break;
        }
    }
    return bValid;
}


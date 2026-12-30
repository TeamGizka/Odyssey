///////////////////////////////////////////////////////////////////////////////
//  ccutscenemoves.cpp
//
//  The style moves a script queues for the creatures of a cutscene.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "ccutscenemoves.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatai_npc.h"
#include "ccombataiqueue.h"
#include "ccombatanimation.h"
#include "ccombatstyles.h"
#include "CCreature.h"
#include "cobjectstorage.h"
#include "cstatuslist.h"
#include "ctrigger.h"

#define MOVE_STATE_CIRCLE_LEFT              2
#define MOVE_STATE_CIRCLE_RIGHT             3
#define COMBAT_ANIMATION_CUTSCENE_BLOCK     74

// PC 0x00451CE0
void CCutsceneMoveSystem::ExecuteNextCutsceneMove(int nIndex, BOOL bInterruptible)
{
    CCutsceneStyleMove* pMove = GetCutsceneMove(nIndex);
    if (pMove && pMove->m_pPerformer)
    {
        CCreature* pPerformer = pMove->m_pPerformer;
        CCreature* pTarget = pMove->m_pTarget;
        if (!pPerformer->GetIsStunnedOrKnockedDown())
        {
            if (pTarget && pTarget->GetIsStunnedOrKnockedDown())
            {
                RemoveCutsceneMove(nIndex, TRUE, TRUE);
            }
            else
            {
                if (pMove->m_nReactionAnim == CUTSCENE_REACTION_BLOCK && pTarget)
                {
                    CCombatAnimationElement cElement;
                    cElement.m_nAnimation = COMBAT_ANIMATION_CUTSCENE_BLOCK;
                    cElement.m_nStyle = pTarget->GetCurrentStyle();
                    cElement.m_nStyleLevel = pTarget->GetCurrentStyleLevel();
                    cElement.m_nType = COMBAT_ANIM_TYPE_BLOCK;
                    pTarget->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE);
                }
                pPerformer->m_nCutsceneMove = nIndex;
                pMove->m_bStarted = TRUE;
                if ((pPerformer->GetCombatAnimation() && pPerformer->GetCombatAnimation()->IsAnimationPlaying()) ||
                    pPerformer->m_bCombatAITargetted)
                {
                    pMove->m_bWaiting = TRUE;
                }
                else if (!bInterruptible)
                {
                    g_pAppBase->GetCombat()->GetCombatStyles()->ExecuteCutSceneMoveByLineNumber(pMove->m_nMove, pMove->m_pPerformer, pMove->m_pTarget, FALSE);
                }
                else
                {
                    g_pAppBase->GetCombat()->GetCombatStyles()->ExecuteCutSceneMoveByLineNumber(pMove->m_nMove, pMove->m_pPerformer, pMove->m_pTarget, pMove->m_bInterruptible);
                }
            }
        }
        else
        {
            RemoveCutsceneMove(nIndex, TRUE, TRUE);
        }
    }
    else
    {
        RemoveCutsceneMove(nIndex, TRUE, TRUE);
    }
}

// PC 0x00451A50
void CCutsceneMoveSystem::AddNewCutsceneMove(CCreature* pPerformer, CCreature* pTarget, int nMove, int nReactionAnim, int nEffect, int nEffectParam, float fEffectDuration, BOOL bInterruptible, BOOL bInterrupts)
{
    CCutsceneStyleMove cMove;
    cMove.m_pPerformer = pPerformer;
    cMove.m_pTarget = pTarget;
    cMove.m_nMove = nMove;
    cMove.m_nReactionAnim = nReactionAnim;
    cMove.m_nEffect = nEffect;
    cMove.m_nEffectParam = nEffectParam;
    cMove.m_fEffectDuration = fEffectDuration;
    cMove.m_nLastAnimation = -1;
    cMove.m_bWaiting = FALSE;
    cMove.m_bInterruptible = bInterruptible;
    cMove.m_bInterrupts = bInterrupts;
    cMove.m_bStarted = FALSE;
    cMove.m_nStartTime = 0;
    cMove.m_bReactionPlayed = FALSE;
    m_lMoves.Add(cMove);
}

void CCutsceneMoveSystem::AddNewCutsceneMoveToTheTop(CCreature* pPerformer, CCreature* pTarget, int nMove, int nReactionAnim, int nEffect, int nEffectParam, float fEffectDuration, BOOL bInterruptible, BOOL bInterrupts)
{
    CCutsceneStyleMove cMove;
    cMove.m_pPerformer = pPerformer;
    cMove.m_pTarget = pTarget;
    cMove.m_nMove = nMove;
    cMove.m_nReactionAnim = nReactionAnim;
    cMove.m_nEffect = nEffect;
    cMove.m_nEffectParam = nEffectParam;
    cMove.m_fEffectDuration = fEffectDuration;
    cMove.m_nLastAnimation = -1;
    cMove.m_bWaiting = FALSE;
    cMove.m_bInterruptible = bInterruptible;
    cMove.m_bInterrupts = bInterrupts;
    cMove.m_bStarted = FALSE;
    cMove.m_nStartTime = 0;
    cMove.m_bReactionPlayed = FALSE;
    m_lMoves.Insert(cMove, 0);
}

// PC 0x00451BF0
void CCutsceneMoveSystem::RemoveCutsceneMove(int nIndex, BOOL bResetCreatures, BOOL bSelectNext)
{
    CCutsceneStyleMove* pMove = GetCutsceneMove(nIndex);
    if (pMove)
    {
        if (!bResetCreatures)
        {
            ExecuteReactionParameters(pMove);
        }
        else if (pMove->m_nReactionAnim == CUTSCENE_REACTION_BLOCK && pMove->m_pTarget)
        {
            pMove->m_pTarget->GetCombatAI()->StopBlocking();
        }
        CCreature* pPerformer = pMove->m_pPerformer;
        if (pPerformer)
        {
            pPerformer->m_nCutsceneMove = -1;
        }
        pPerformer = pMove->m_pPerformer;
        if (pPerformer)
        {
            pPerformer->SetMainCombatTarget(CObjectId::INVALID_ID, TRUE);
        }
        for (int i = nIndex + 1; i < m_lMoves.num; i++)
        {
            CCutsceneStyleMove* pNextMove = GetCutsceneMove(i);
            if (pNextMove && pNextMove->m_bStarted && pNextMove->m_pPerformer)
            {
                pNextMove->m_pPerformer->m_nCutsceneMove--;
            }
        }
        if (m_lMoves.num > nIndex)
        {
            m_lMoves.DelIndex(nIndex);
        }
        if (bSelectNext)
        {
            SelectNextMove();
        }
    }
}

// PC 0x00451AD0
CCutsceneStyleMove* CCutsceneMoveSystem::GetCutsceneMove(int nIndex)
{
    CCutsceneStyleMove* pMove = NULL;
    if (nIndex >= 0 && nIndex < m_lMoves.GetSize())
    {
        pMove = &m_lMoves[nIndex];
    }
    return pMove;
}

// PC 0x00451710
void CCutsceneMoveSystem::ExecuteReactionParameters(CCutsceneStyleMove* pMove)
{
    if (pMove)
    {
        CCreature* pTarget = pMove->m_pTarget;
        if (pTarget && !pTarget->GetStatus(STATUS_STUNNED) && !pTarget->GetStatus(STATUS_KNOCKED_DOWN))
        {
            if (pMove->m_nReactionAnim == CUTSCENE_REACTION_BLOCK)
            {
                pTarget->GetCombatAnimation()->RemoveAllOfType(COMBAT_ANIM_TYPE_BLOCK_HOLD, FALSE);
                pTarget->GetCombatAnimation()->RemoveAllOfType(COMBAT_ANIM_TYPE_BLOCK, FALSE);
                pTarget->GetCombatAnimation()->Reset(FALSE, FALSE);
            }
            else if (pMove->m_nReactionAnim > 0 && !pMove->m_bReactionPlayed)
            {
                pTarget->GetCombatAnimation()->PlayDamageAnimation(pMove->m_nReactionAnim, 1, FALSE, FALSE);
            }
        }
    }
}

// PC 0x00451E40
void CCutsceneMoveSystem::SelectNextMove()
{
    if (!m_lMoves.num)
    {
        return;
    }
    if (GetCutsceneMove(0) && GetCutsceneMove(0)->m_bStarted)
    {
        return;
    }

    CExoArrayList<CObjectId> lPerformers;
    CExoArrayList<CObjectId> lTargets;
    BOOL bContinue = TRUE;
    for (int i = 0; bContinue; i++)
    {
        CCutsceneStyleMove* pMove = GetCutsceneMove(i);
        if (pMove == NULL)
        {
            break;
        }
        CCreature* pTarget = pMove->m_pTarget;
        if (pMove->m_pPerformer == NULL ||
            lPerformers.Contains(pMove->m_pPerformer->GetId()) || lTargets.Contains(pMove->m_pPerformer->GetId()))
        {
            break;
        }
        if (pTarget && (lPerformers.Contains(pTarget->GetId()) || lTargets.Contains(pTarget->GetId())))
        {
            break;
        }
        lPerformers.AddUnique(pMove->m_pPerformer->GetId());
        if (pTarget)
        {
            lTargets.AddUnique(pTarget->GetId());
        }
        else
        {
            bContinue = FALSE;
        }
        unsigned __int64 nTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        pMove->m_nStartTime = nTime;
        ExecuteNextCutsceneMove(i, TRUE);
    }
}

void CCutsceneMoveSystem::PostMessage(int nMessage, CCutsceneStyleMove* pMove)
{
}

// PC 0x00451AF0
void CCutsceneMoveSystem::CleanCreatures()
{
    CCutsceneStyleMove* pMove = GetCutsceneMove(0);
    if (pMove && pMove->m_pPerformer)
    {
        CTriggerList* pTriggerList = pMove->m_pPerformer->GetTriggerList();
        CTrigger* pCombatArea = pTriggerList->GetFirstCombatArea(TRUE);
        if (pCombatArea)
        {
            CObjectId oidParticipant;
            for (int i = 0; i < pCombatArea->GetCombatAreaInfo()->m_lParticipants.num; i++)
            {
                oidParticipant = pCombatArea->GetCombatAreaInfo()->GetParticipant(i);
                CCreature* pParticipant = g_pAppBase->GetCampaign()->GetCreature(oidParticipant);
                if (pParticipant && !pParticipant->GetStatus(STATUS_STUNNED) && !pParticipant->GetStatus(STATUS_KNOCKED_DOWN))
                {
                    pParticipant->GetCombatAI()->Reset();
                    pParticipant->GetCombatAI()->StopBlocking();
                    if (pParticipant->AsCPlayerCreature())
                    {
                        pParticipant->GetCombatAnimation()->ResetExcludingMeta(TRUE, FALSE);
                    }
                    else
                    {
                        pParticipant->GetCombatAnimation()->Reset(FALSE, FALSE);
                    }
                    pParticipant->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
                }
            }
        }
    }
}

// PC 0x004517A0
void CCutsceneMoveSystem::StartCreatureMovement(CCreature* pCreature)
{
    if (pCreature->GetCombatAI()->GetCombatQueue()->CalculateDesiredPosition(pCreature))
    {
        pCreature->GetCombatAI()->m_bRotating = TRUE;
    }
    else
    {
        pCreature->m_bCombatAITargetted = FALSE;
        pCreature->GetCombatAI()->CleanMovementVariables();
    }
    pCreature->GetCombatAI()->GetCombatQueue()->RemoveAll();
}

// PC 0x00451800
void CCutsceneMoveSystem::CalculateNewPosition(CCreature* pCreature, int nMoveState, Vector vPosition)
{
    Vector vNewPosition(0.0f, 0.0f, 0.0f);
    Vector vOrientation = pCreature->m_cPositional.GetOrientation();
    vOrientation.FastNormalize();

    CCombatAI* pCombatAI = pCreature->GetCombatAI();
    Vector vCurrent = pCreature->m_cPositional.m_vPosition;
    vCurrent.m_fZ = 0.0f;
    float fDistance = fastmag(vCurrent - vPosition);
    switch (nMoveState)
    {
    case MOVE_STATE_CIRCLE_LEFT:
        vNewPosition = pCreature->m_cPositional.m_vPosition + Vector(-vOrientation.m_fY, vOrientation.m_fX, 0.0f) * fDistance;
        break;
    case MOVE_STATE_CIRCLE_RIGHT:
        vNewPosition = pCreature->m_cPositional.m_vPosition + Vector(vOrientation.m_fY, -vOrientation.m_fX, 0.0f) * fDistance;
        break;
    }
    pCombatAI->m_nMoveState = nMoveState;
    pCombatAI->m_vMovePosition = vNewPosition;
    Vector vDesiredOrientation = vOrientation;
    pCombatAI->SetDesiredOrientation(vDesiredOrientation);
}

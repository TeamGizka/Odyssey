///////////////////////////////////////////////////////////////////////////////
//  ccombatanimation.cpp
//
//  The combat animations of a creature: the queue of its moves, the switch of
//  its style and the animations of damage, death and getting up.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>

#include "../Math3D/math3d.h"
#include "ccombatanimation.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatcd.h"
#include "ccombatdamage.h"
#include "ccombatstyles.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "ccrusteffect.h"
#include "cplayercreature.h"
#include "crules.h"

// The moves of a style that are not attacks (CCombatAnimationElement::m_nAnimation)
#define COMBAT_ANIM_REMOVED             4
#define COMBAT_ANIM_BLOCK_STYLE_SWITCH  2
#define COMBAT_ANIM_NONE                0xC8

// The kinds of a queued animation
#define COMBAT_ANIM_TYPE_EVASION        4
#define COMBAT_ANIM_TYPE_KNOCKDOWN      5
#define COMBAT_ANIM_TYPE_DEATH          7
#define COMBAT_ANIM_TYPE_GETUP          10
#define COMBAT_ANIM_TYPE_NONE           15

// The meta animations
#define META_ANIMATION_RESET            0
#define META_ANIMATION_RESET_IF_ALIVE   1
#define META_ANIMATION_SWITCH_STYLE     2
#define META_ANIMATION_BLOCK            3
#define META_ANIMATION_IGNORE           4

// The input of a move (CMoveStorage::m_nInput) and what kind of move it is
#define MOVE_INPUT_ATTACK               1
#define MOVE_INPUT_EVASION              0x100
#define MOVE_INPUT_BLOCK                0x101
#define MOVE_TYPE_NONE                  0
#define MOVE_TYPE_FIRST                 1
#define MOVE_TYPE_SECOND                2
#define MOVE_TYPE_THIRD                 3
#define MOVE_TYPE_EVASION               4
#define MOVE_TYPE_BLOCK                 5

// The animations of getting up and dying
#define GETUP_ANIMATION                 48
#define GETUP_ANIMATION_INSTANT         59
#define DEATH_ANIMATION_FRONT           63
#define DEATH_ANIMATION_DEFAULT         65
#define DEATH_ANIMATION_BACK            184

#define STATUS_KNOCKED_BACK             24
#define STATUS_BLOCK_EFFECTS            44
#define STATUS_DEAD_FRONT               85
#define STATUS_DEAD_BACK                86

#define PLAYANIMATION_LOOP              0x40
#define GETUP_PERSONAL_SPACE            1.0f

// PC 0x0043F860
BOOL CCombatAnimation::RemoveMetaAnimation(int nAnimation)
{
    BOOL bRemoved = FALSE;
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_cAdvAnimQueue.m_aQueue[i].m_nAnimation == nAnimation)
        {
            m_cAdvAnimQueue.m_aQueue[i].m_nAnimation = COMBAT_ANIM_REMOVED;
            bRemoved = TRUE;
        }
    }
    return bRemoved;
}

// PC 0x0043F930
BOOL CCombatAnimation::RemoveLastInputBasedMoveAndFollowUp()
{
    BOOL bRemoved = FALSE;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying())
    {
        bRemoved = m_cAdvAnimQueue.RemoveLastInputBasedMoveAndFollowUpButNotHead();
    }
    return bRemoved;
}

// PC 0x0043F950
void CCombatAnimation::CancelPendingStyleSwitches()
{
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_cAdvAnimQueue.m_aQueue[i].m_nType == COMBAT_ANIM_TYPE_TRANSITION && m_cAdvAnimQueue.m_aQueue[i].m_nAnimation == META_ANIMATION_SWITCH_STYLE)
        {
            m_cAdvAnimQueue.RemoveElement(i);
            m_cAdvAnimQueue.ResynchAnimQueue();
            break;
        }
    }
}

// PC 0x0043F990
void CCombatAnimation::CountDownDelay(int bCancel)
{
    if (m_nDelayTime || m_nDelay)
    {
        if (bCancel)
        {
            m_nDelayLeft = 0;
            m_nDelayTimeLeft = 0;
        }
        if (m_nDelayLeft > 0 && m_nDelay)
        {
            m_nDelayLeft--;
        }
        if (m_nDelayTimeLeft > 0 && m_nDelayTime)
        {
            m_nDelayTimeLeft--;
        }
        if (m_nDelayLeft <= 0 && m_nDelay)
        {
            m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_TRANSITION, FALSE, FALSE, TRUE);
            m_nDelay = 0;
            if (m_pCreature->AsCPlayerCreature())
            {
                g_pAppBase->GetCombat()->m_pCombatStyles->m_cMove.m_nPreviousMove = MOVE_ANY;
            }
        }
        if (m_nDelayTimeLeft <= 0 && m_nDelayTime)
        {
            if (m_cAdvAnimQueue.NumberOfAnimsPlaying() <= 1)
            {
                if (m_pCreature->AsCPlayerCreature())
                {
                    g_pAppBase->GetCombat()->m_pCombatStyles->m_cMove.m_nPreviousMove = MOVE_ANY;
                }
            }
            m_nDelayTime = 0;
        }
    }
}

// PC 0x0043FA50
BOOL CCombatAnimation::IsAnimationPlaying()
{
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || ((m_nDelay || m_nDelayTime) && m_nDelayLeft))
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x0043FA80
void CCombatAnimation::PlayGetUpAnimation(int bInstant, int nAnimation)
{
    CCombatAnimationElement cElement;
    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, 0xFFFFFFFF, 2.0f);
    m_pCreature->SetStatus(STATUS_KNOCKED_BACK, TRUE, 0xFFFFFFFF, 2.0f);
    int nBlock = m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK);
    ResetExcludingMeta(nBlock != -1 ? TRUE : FALSE, FALSE);
    if (nAnimation > 0)
    {
        cElement.m_nAnimation = nAnimation;
    }
    else if (bInstant)
    {
        cElement.m_nAnimation = rand() % 2 ? GETUP_ANIMATION_INSTANT + 1 : GETUP_ANIMATION_INSTANT;
    }
    else if (!m_pCreature->m_pAppearance->m_bNoCombatWalk && !(m_pCreature->GetPersonalSpace() >= GETUP_PERSONAL_SPACE))
    {
        cElement.m_nAnimation = rand() % 2 ? GETUP_ANIMATION + 1 : GETUP_ANIMATION;
    }
    else
    {
        cElement.m_nAnimation = GETUP_ANIMATION;
    }
    cElement.m_nStyle = m_pCreature->GetCurrentStyle();
    cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
    cElement.m_bCombo = TRUE;
    cElement.m_nType = COMBAT_ANIM_TYPE_GETUP;
    cElement.m_fBlendTime = 0.4f;
    QueueCombatAnimation(cElement, FALSE);
    if (nBlock != -1)
    {
        g_pAppBase->GetCombat()->m_pCombatStyles->ActivateBlocking(nBlock, m_pCreature);
    }
}

// PC 0x00440060
void CCombatAnimation::AddFollowUpAnimationsToQueue(int nAnimation, unsigned int nStyle, unsigned char nStyleLevel, int nType, int bShared, int nMove)
{
    if (nType != COMBAT_ANIM_TYPE_TRANSITION)
    {
        int nNext = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nAnimation, nStyle);
        if (nNext != -1)
        {
            CCombatAnimationElement cElement;
            if (nAnimation == DEATH_ANIMATION_DEFAULT && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
            {
                cElement.m_fSpeed = 1.5f;
            }
            cElement.m_nStyleLevel = nStyleLevel;
            cElement.m_nStyle = nStyle;
            cElement.m_bCombo = TRUE;
            cElement.m_nType = nType;
            cElement.m_bFollowUp = TRUE;
            cElement.m_nReserved4 = nMove;
            do
            {
                if (bShared)
                {
                    nNext += g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves;
                }
                cElement.m_nAnimation = nNext;
                m_cAdvAnimQueue.AddToQueue(cElement);
                nNext = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nNext, nStyle);
            } while (nNext != -1);
        }
    }
}

// PC 0x00440150
void CCombatAnimation::AddFakeTransitionAnimationsToQueue(int nAnimation, unsigned long nStyle, unsigned char nStyleLevel)
{
    CCombatAnimationElement cElement;
    cElement.m_nAnimation = nAnimation;
    cElement.m_nStyle = nStyle;
    cElement.m_nStyleLevel = nStyleLevel;
    cElement.m_bTransition = TRUE;
    m_cAdvAnimQueue.AddToQueue(cElement);
}

// PC 0x004403B0
int CCombatAnimation::GetMoveType(int nMove, int nAnimation, int nStyle)
{
    int nType = MOVE_TYPE_NONE;
    CStyleStorage* pStyleStorage = g_pAppBase->GetCombat()->m_pCombatStyles->GetStyleTree()->GetStyleStorage(nStyle);
    int nInput = pStyleStorage->GetMove(nMove)->m_nInput;
    if (nInput == MOVE_INPUT_ATTACK)
    {
        const char* szName = g_pAppBase->GetCombat()->GetMoveName(nAnimation, nStyle);
        if (strcmp(szName, "m2") == 0 || strcmp(szName, "m1") == 0)
        {
            nType = MOVE_TYPE_FIRST;
        }
        else if (strcmp(szName, "m2b") == 0 || strcmp(szName, "m1b") == 0)
        {
            nType = MOVE_TYPE_SECOND;
        }
        else if (strcmp(szName, "m2c") == 0 || strcmp(szName, "m1c") == 0)
        {
            nType = MOVE_TYPE_THIRD;
        }
    }
    else if (nInput == MOVE_INPUT_EVASION)
    {
        nType = MOVE_TYPE_EVASION;
    }
    else if (nInput == MOVE_INPUT_BLOCK)
    {
        nType = MOVE_TYPE_BLOCK;
    }
    return nType;
}

// PC 0x00440530
void CCombatAnimation::FinishCurrentCrustEffects()
{
    if (m_cAdvAnimQueue.GetHeadAnimation() != -1)
    {
        int nEffect = g_pAppBase->GetCombat()->GetMoveCrustEffect(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
        if (nEffect > 0)
        {
            m_pCreature->RemoveSlamVisualEffect();
            if (CCrustEffect::IsEffectActive(m_pCreature->GetId(), nEffect, TRUE))
            {
                CCrustEffect::Finish(m_pCreature->GetId(), nEffect, FALSE);
            }
        }
    }
}

// PC 0x004405C0
BOOL CCombatAnimation::IsMovementAllowed()
{
    if (m_pCreature->m_nCombatState)
    {
        if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_pCreature->GetStatus(STATUS_EVASION) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_EVASION, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_pCreature->GetStatus(STATUS_KNOCKED_BACK) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_KNOCKED_BACK, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_bMovementAllowed || !IsAnimationPlaying())
        {
            return TRUE;
        }
    }
    else
    {
        if (!m_pCreature->AsCPlayerCreature() || m_pCreature->m_cAnimationController.m_nCurrentAnimation < 0 || g_pRules->m_cAnimations.GetMoveSpeedFactor(m_pCreature->m_cAnimationController.m_nCurrentAnimation, NULL) != 0.0f)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x004409A0
void CCombatAnimation::PlayDeadAnimation()
{
    m_cAdvAnimQueue.RemoveElement(m_cAdvAnimQueue.m_nHead);
    m_cAdvAnimQueue.RemoveElement(COMBAT_ANIM_QUEUE_SIZE);
    m_pCreature->ToggleWeaponStreak(FALSE);
    if (m_pCreature->GetStatus(STATUS_DEAD_FRONT))
    {
        PlayAnimationSafe("deadfnt2", 1.0f, PLAYANIMATION_LOOP, 0.0f, -1.0f);
        m_pCreature->SetStatus(STATUS_DEAD_FRONT, FALSE, 0xFFFFFFFF, 2.0f);
    }
    else if (m_pCreature->GetStatus(STATUS_DEAD_BACK))
    {
        PlayAnimationSafe("deadfnt3", 1.0f, PLAYANIMATION_LOOP, 0.0f, -1.0f);
        m_pCreature->SetStatus(STATUS_DEAD_BACK, FALSE, 0xFFFFFFFF, 2.0f);
    }
    else
    {
        PlayAnimationSafe("deadbck2", 1.0f, PLAYANIMATION_LOOP, 0.0f, -1.0f);
    }
}

// PC 0x00440A50
int CCombatAnimation::GetCurrentAnimationIndex()
{
    int nAnimation = -1;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || (m_nDelay && m_nDelayLeft))
    {
        nAnimation = m_cAdvAnimQueue.GetHeadAnimation();
    }
    return nAnimation;
}

// PC 0x00440A90
int CCombatAnimation::GetCurrentMoveIndex()
{
    int nMove = -1;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || (m_nDelay && m_nDelayLeft))
    {
        nMove = m_cAdvAnimQueue.GetHeadMove();
    }
    return nMove;
}

// PC 0x00440AD0
int CCombatAnimation::GetCurrentAnimationType()
{
    int nType = COMBAT_ANIM_TYPE_NONE;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || (m_nDelay && m_nDelayLeft))
    {
        nType = m_cAdvAnimQueue.GetHeadType();
    }
    return nType;
}

// PC 0x00440B10
void CCombatAnimation::SoftReset()
{
    m_nDelayTime = 0;
    m_nDelay = 0;
    m_nReserved800 = 0;
    m_nDelayLeft = 0;
    m_nDelayTimeLeft = 0;
    m_bMovementAllowed = FALSE;
    m_nReserved828 = 0;
    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
    if (m_pCreature->AsCPlayerCreature())
    {
        g_pAppBase->GetCombat()->m_pCombatStyles->m_cMove.m_nPreviousMove = MOVE_ANY;
    }
    m_pCreature->ToggleWeaponStreak(FALSE);
    m_cPlayingAnimation.m_nAnimation = -1;
    m_cPlayingAnimation.m_nStyle = 0;
    m_nReserved796 = 0;
    FinishCurrentCrustEffects();
    m_pCreature->RemoveSlamVisualEffect();
}

// PC 0x00440FD0
void CCombatAnimation::Reset(int bResetQueue, int bResetMeta)
{
    if (bResetMeta || !m_pCreature->GetIsStunnedOrKnockedDown() || bResetQueue)
    {
        m_cAdvAnimQueue.Reset();
        g_pAppBase->GetCombat()->StopCollisionCheck(m_pCreature->GetId());
        SoftReset();
    }
}

// PC 0x00441870
CCombatAnimation::CCombatAnimation(CCreature* pCreature)
{
    m_nNeutralAnimation = -1;
    m_nNewStyle = 0;
    m_nNewStyleLevel = 0;
    m_nReserved816 = 0;
    m_lReserved832.num = 0;
    m_pCreature = pCreature;
    m_nReserved844 = 0;
    Reset(FALSE, TRUE);
}

// PC 0x004419A0
void CCombatAnimation::FinishKnockdownAnimation()
{
    if (m_pCreature->GetStatus(STATUS_KNOCKED_DOWN))
    {
        m_pCreature->DoDeath();
        return;
    }
    if (m_pCreature->GetStatus(STATUS_STUNT_MODEL_LOADED))
    {
        FinishStyleSwitchAnimations(m_nNewStyle, m_nNewStyleLevel);
    }
    if (!m_pCreature->GetStatus(STATUS_HELPLESS, STATUS_HEALING))
    {
        if (m_pCreature->m_pKnockbackInfo->m_nLandAnimation != -1)
        {
            PlayGetUpAnimation(FALSE, m_pCreature->m_pKnockbackInfo->m_nLandAnimation);
        }
        else if (m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nType == COMBAT_ANIM_TYPE_KNOCKDOWN || m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nType == COMBAT_ANIM_TYPE_DEATH)
        {
            PlayGetUpAnimation(TRUE, -1);
        }
        else
        {
            PlayGetUpAnimation(FALSE, -1);
        }
    }
}

// PC 0x00442200
void CCombatAnimation::PlayMetaAnimation()
{
    if (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_TRANSITION)
    {
        switch (m_cAdvAnimQueue.GetHeadAnimation())
        {
        case META_ANIMATION_IGNORE:
            NotifyAnimationDone("ignore", FALSE);
            break;
        case META_ANIMATION_RESET:
            m_cAdvAnimQueue.Reset();
            break;
        case META_ANIMATION_RESET_IF_ALIVE:
            Reset(FALSE, FALSE);
            break;
        case META_ANIMATION_SWITCH_STYLE:
            StartStyleSwitchAnimations(m_cAdvAnimQueue.GetHeadStyle(), m_cAdvAnimQueue.GetHeadStyleLevel(), m_cAdvAnimQueue.GetHeadMove(), FALSE);
            break;
        case META_ANIMATION_BLOCK:
            m_pCreature->m_cAnimationController.SetAnimation(m_cAdvAnimQueue.GetHeadMove(), m_cAdvAnimQueue.GetHeadSpeed(), FALSE, 0.0f, NULL);
            m_pCreature->EndBlockEffects(TRUE);
            m_pCreature->SetStatus(STATUS_BLOCK_EFFECTS, TRUE, 0xFFFFFFFF, 2.0f);
            break;
        }
    }
}

// PC 0x00442370
BOOL CCombatAnimation::RemoveAllOfType(int nType, int bNoAdvance)
{
    BOOL bHeadRemoved = FALSE;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying())
    {
        if (m_cAdvAnimQueue.GetHeadType() == nType)
        {
            bHeadRemoved = TRUE;
        }
        m_cAdvAnimQueue.RemoveAllOfTypeButHead(nType);
        if (bHeadRemoved)
        {
            if (!bNoAdvance)
            {
                char szDone[256];
                const char* szName = g_pAppBase->GetCombat()->GetMoveName(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
                CExoString sName;
                if (m_cAdvAnimQueue.GetHeadTransition())
                {
                    sName.Format("%s%s", szName, "tran");
                    szName = sName.CStr();
                }
                sprintf(szDone, "done%s", szName);
                NotifyAnimationDone(szDone, FALSE);
            }
            else
            {
                m_cAdvAnimQueue.AdvanceQueue();
            }
        }
    }
    return bHeadRemoved;
}

// PC 0x004430F0
void CCombatAnimation::ResetExcludingMeta(int bAdvance, int bKeepFollowUps)
{
    if (!m_pCreature->GetIsStunnedOrKnockedDown())
    {
        m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_TRANSITION, bAdvance, bKeepFollowUps, TRUE);
        SoftReset();
        if (bAdvance && GetCurrentAnimationIndex() != -1)
        {
            PlayNextAnimationInQueue(FALSE, 0.0f);
        }
    }
}

// PC 0x00443150
void CCombatAnimation::ResetAndRemoveAllOfType(int nType)
{
    if (!m_pCreature->GetIsStunnedOrKnockedDown())
    {
        BOOL bHeadRemoved = RemoveAllOfType(nType, TRUE);
        SoftReset();
        if (bHeadRemoved && GetCurrentAnimationIndex() != -1)
        {
            PlayNextAnimationInQueue(FALSE, 0.0f);
        }
    }
}

// PC 0x00444150
void CCombatAnimation::PlayDeathAnimation(int nAnimation)
{
    CCombatAnimationElement cElement;
    Reset(TRUE, FALSE);
    m_pCreature->SetStatus(STATUS_STUNT_MODEL_LOADED, FALSE, 0xFFFFFFFF, 2.0f);
    if (nAnimation > 0)
    {
        cElement.m_nAnimation = nAnimation;
    }
    else
    {
        cElement.m_nAnimation = DEATH_ANIMATION_DEFAULT;
        if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !m_pCreature->IsLarge())
        {
            cElement.m_fSpeed = 1.5f;
        }
    }
    if (cElement.m_nAnimation == DEATH_ANIMATION_FRONT)
    {
        m_pCreature->SetStatus(STATUS_DEAD_FRONT, TRUE, 0xFFFFFFFF, 2.0f);
    }
    else if (cElement.m_nAnimation == DEATH_ANIMATION_BACK)
    {
        m_pCreature->SetStatus(STATUS_DEAD_BACK, TRUE, 0xFFFFFFFF, 2.0f);
    }
    cElement.m_nStyle = m_pCreature->GetCurrentStyle();
    cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
    cElement.m_nType = COMBAT_ANIM_TYPE_EVASION;
    QueueCombatAnimation(cElement, FALSE);
}

// PC 0x004444D0
void CCombatAnimation::PlayBlockingAnimation(CCombatAnimationElement& cElement)
{
    if (m_pCreature->GetStatus(STATUS_KNOCKED_BACK))
    {
        m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_GETUP, FALSE, FALSE, TRUE);
        QueueCombatAnimation(cElement, FALSE);
    }
    else
    {
        m_pCreature->ReorientToCombatTarget(NULL, TRUE, TRUE);
        m_cAdvAnimQueue.RemoveAllExceptHeadAndFollowUps(FALSE, FALSE);
        QueueCombatAnimation(cElement, FALSE);
    }
}

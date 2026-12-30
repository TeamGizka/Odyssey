///////////////////////////////////////////////////////////////////////////////
//  ccombatadvanimqueue.cpp
//
//  The ring of combat animations queued for a creature.
///////////////////////////////////////////////////////////////////////////////

#include "ccombatadvanimqueue.h"
#include "crules.h"
#include "cappbase.h"
#include "ccombat.h"

// PC 0x00435D80
void CCombatAdvAnimQueue::Reset()
{
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE + 1; i++)
    {
        RemoveElement(i);
    }
    m_nTail = 0;
    m_nHead = 0;
}

// PC 0x00435DF0
void CCombatAdvAnimQueue::AdvanceQueue()
{
    RemoveElement(m_nHead);
    m_nHead = GetValidComboValue(++m_nHead);
    while (m_aQueue[m_nHead].m_bRemoved || (NumberOfAnimsPlaying() != 0 && m_aQueue[m_nHead].m_nAnimation == -1))
    {
        RemoveElement(m_nHead);
        m_nHead = GetValidComboValue(++m_nHead);
    }
    m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[m_nHead];
}

// PC 0x00435EC0
void CCombatAdvAnimQueue::AddToQueue(const CCombatAnimationElement& cElement)
{
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[i].m_bRemoved)
        {
            RemoveElement(i);
        }
    }

    if (NumberOfAnimsPlaying() != 0)
    {
        m_nTail = GetValidComboValue(++m_nTail);
        if (cElement.m_nType == COMBAT_ANIM_TYPE_BLOCK && GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK) != -1)
        {
            return;
        }
    }

    if (m_aQueue[m_nTail].m_nAnimation == -1 || m_aQueue[m_nTail].m_bRemoved)
    {
        m_aQueue[m_nTail] = cElement;
        if (cElement.m_nType != COMBAT_ANIM_TYPE_TRANSITION)
        {
            if (cElement.m_fSpeed != 1.0f && cElement.m_fSpeed > 0.0f)
            {
                m_aQueue[m_nTail].m_fSpeed = cElement.m_fSpeed;
            }
            else
            {
                m_aQueue[m_nTail].m_fSpeed = g_pAppBase->GetCombat()->GetMoveAnimSpeed(cElement.m_nAnimation, cElement.m_nStyle);
            }
            m_aQueue[m_nTail].m_nRefractTime = g_pAppBase->GetCombat()->GetMoveRefractTime(cElement.m_nAnimation, cElement.m_nStyle);
            m_aQueue[m_nTail].m_nTimeBuffer = g_pAppBase->GetCombat()->GetMoveTimeBuffer(cElement.m_nAnimation, cElement.m_nStyle);
        }
        if (NumberOfAnimsPlaying() == 1)
        {
            m_nHead = m_nTail;
            m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[m_nHead];
        }
    }
    else
    {
        m_nTail = GetValidComboValue(--m_nTail);
    }
}

// PC 0x00435AF0
void CCombatAdvAnimQueue::RemoveElement(int nIndex)
{
    m_aQueue[nIndex].m_nAnimation = -1;
    m_aQueue[nIndex].m_nReserved4 = -1;
    m_aQueue[nIndex].m_nStyle = 0;
    m_aQueue[nIndex].m_nStyleLevel = 0;
    m_aQueue[nIndex].m_fSpeed = 1.0f;
    m_aQueue[nIndex].m_nRefractTime = 0;
    m_aQueue[nIndex].m_nTimeBuffer = 0;
    m_aQueue[nIndex].m_bHold = TRUE;
    m_aQueue[nIndex].m_nType = 0;
    m_aQueue[nIndex].m_bInputBased = FALSE;
    m_aQueue[nIndex].m_bTransition = FALSE;
    m_aQueue[nIndex].m_nInput = 0;
    m_aQueue[nIndex].m_bCombo = FALSE;
    m_aQueue[nIndex].m_bFollowUp = FALSE;
    m_aQueue[nIndex].m_fBlendTime = 0.0f;
    m_aQueue[nIndex].SetRemoved(FALSE);
}

// PC 0x00435B50
int CCombatAdvAnimQueue::NumberOfAnimsPlaying()
{
    int nPlaying = 0;
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[i].m_nAnimation != -1 && !m_aQueue[i].m_bRemoved)
        {
            nPlaying++;
        }
    }
    return nPlaying;
}

// PC 0x00435C20
int CCombatAdvAnimQueue::NumberOfInputBasedMovesOnQueue()
{
    int nMoves = 0;
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[i].m_nAnimation != -1 && m_aQueue[i].m_bInputBased && !m_aQueue[i].m_bRemoved)
        {
            nMoves++;
        }
    }
    return nMoves;
}

// PC 0x00436160
void CCombatAdvAnimQueue::RemoveAllExceptHead(BOOL bTransitions)
{
    int nIndex = GetValidComboValue(m_nHead + 1);
    while (nIndex != m_nHead)
    {
        if (nIndex != m_nHead && (bTransitions || m_aQueue[nIndex].GetType() != COMBAT_ANIM_TYPE_TRANSITION))
        {
            m_aQueue[nIndex].SetRemoved(TRUE);
            nIndex = GetValidComboValue(nIndex + 1);
        }
    }
}

// PC 0x004361D0
void CCombatAdvAnimQueue::RemoveAllExceptHeadAndFollowUps(BOOL bTransitions, BOOL bUnused)
{
    int nIndex = GetValidComboValue(m_nHead + 1);
    BOOL bPastFollowUps = FALSE;
    BOOL bRemove = FALSE;
    for (; nIndex != m_nHead; nIndex = GetValidComboValue(nIndex + 1))
    {
        if (!bPastFollowUps)
        {
            if (!m_aQueue[nIndex].m_bFollowUp)
            {
                bPastFollowUps = TRUE;
                bRemove = TRUE;
            }
        }
        else
        {
            bRemove = TRUE;
        }
        if (m_aQueue[nIndex].GetType() == COMBAT_ANIM_TYPE_TRANSITION)
        {
            if (bTransitions)
            {
                bRemove = TRUE;
            }
            else
            {
                bRemove = FALSE;
            }
        }
        if (bRemove)
        {
            m_aQueue[nIndex].SetRemoved(TRUE);
            bRemove = FALSE;
        }
    }
}

// PC 0x00436260
void CCombatAdvAnimQueue::RemoveAllOfTypeButHead(int nType)
{
    for (int nIndex = GetValidComboValue(m_nHead + 1); nIndex != m_nHead; nIndex = GetValidComboValue(nIndex + 1))
    {
        if (m_aQueue[nIndex].GetType() == nType)
        {
            m_aQueue[nIndex].SetRemoved(TRUE);
        }
    }
}

// PC 0x004362D0
void CCombatAdvAnimQueue::RemoveAllNotOfType(int nType, BOOL bAdvance, BOOL bKeepFollowUps, BOOL bKeepTransitions)
{
    int nIndex = GetValidComboValue(m_nHead + 1);
    int nLastType = 0;
    BOOL bPastFollowUps = !bKeepFollowUps;
    for (; nIndex != m_nHead; nIndex = GetValidComboValue(nIndex + 1))
    {
        if (bPastFollowUps)
        {
            nLastType = m_aQueue[nIndex].GetType();
            if (m_aQueue[nIndex].GetType() != nType &&
                (!bKeepTransitions || nLastType != COMBAT_ANIM_TYPE_TRANSITION))
            {
                m_aQueue[nIndex].SetRemoved(TRUE);
            }
        }
        else if (!m_aQueue[nIndex].m_bFollowUp)
        {
            bPastFollowUps = TRUE;
            if (m_aQueue[nIndex].GetType() != nType &&
                (!bKeepTransitions || nLastType != COMBAT_ANIM_TYPE_TRANSITION))
            {
                m_aQueue[nIndex].SetRemoved(TRUE);
            }
        }
    }

    if (bAdvance && m_aQueue[m_nHead].GetType() != nType)
    {
        AdvanceQueue();
    }
}

// PC 0x00436390
void CCombatAdvAnimQueue::RemoveAllNonComboNonBlockExceptHead()
{
    int nIndex = GetValidComboValue(m_nHead + 1);
    BOOL bPastCombo = FALSE;
    for (; nIndex != m_nHead; nIndex = GetValidComboValue(nIndex + 1))
    {
        if (bPastCombo)
        {
            if (m_aQueue[nIndex].GetType() != COMBAT_ANIM_TYPE_BLOCK && m_aQueue[nIndex].GetType() != COMBAT_ANIM_TYPE_TRANSITION)
            {
                m_aQueue[nIndex].SetRemoved(TRUE);
            }
        }
        else if (!m_aQueue[nIndex].GetCombo())
        {
            bPastCombo = TRUE;
            if (m_aQueue[nIndex].GetType() != COMBAT_ANIM_TYPE_BLOCK && m_aQueue[nIndex].GetType() != COMBAT_ANIM_TYPE_TRANSITION)
            {
                m_aQueue[nIndex].SetRemoved(TRUE);
            }
        }
    }
}

// PC 0x00435CC0
int CCombatAdvAnimQueue::GetTypeOnQueue(int nType)
{
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].GetType() == nType &&
            !m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_bRemoved)
        {
            return (m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE;
        }
    }
    return -1;
}

// PC 0x00436420
BOOL CCombatAdvAnimQueue::RemoveLastInputBasedMoveAndFollowUpButNotHead()
{
    int nIndex = m_nHead - 1;
    while (nIndex != m_nHead)
    {
        if (m_aQueue[nIndex].m_bInputBased)
        {
            break;
        }
        nIndex = GetValidComboValue(nIndex - 1);
    }

    while (nIndex != m_nHead)
    {
        if (!m_aQueue[nIndex].m_bInputBased && !m_aQueue[nIndex].m_bFollowUp)
        {
            break;
        }
        m_aQueue[nIndex].SetRemoved(TRUE);
        nIndex = GetValidComboValue(nIndex + 1);
    }

    return m_aQueue[m_nHead].m_bInputBased != FALSE;
}

// PC 0x00435D20
int CCombatAdvAnimQueue::GetInputOfLastInputBasedMove()
{
    for (int i = COMBAT_ANIM_QUEUE_SIZE - 1; i >= 0; i--)
    {
        if (m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_bInputBased &&
            !m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_bRemoved)
        {
            return m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].GetInput();
        }
    }
    return 0;
}

// PC 0x004364B0
void CCombatAdvAnimQueue::RemoveAllButFirstInputBasedMoveAndFollowUp()
{
    int nIndex = GetValidComboValue(m_nHead + 1);
    int nMoves = 0;
    if (m_aQueue[m_nHead].m_bInputBased)
    {
        nMoves = 1;
    }
    for (; nIndex != m_nHead; nIndex = GetValidComboValue(nIndex + 1))
    {
        if (nMoves > 0)
        {
            if (m_aQueue[nIndex].m_bInputBased || m_aQueue[nIndex].m_bFollowUp)
            {
                m_aQueue[nIndex].SetRemoved(TRUE);
            }
            else
            {
                nMoves--;
            }
        }
        else if (m_aQueue[nIndex].m_bInputBased)
        {
            nMoves++;
            m_aQueue[nIndex].SetRemoved(TRUE);
        }
    }
}

// PC 0x00436550
void CCombatAdvAnimQueue::AddTransitionAnimationsToEndOfQueue(unsigned long nStyle, unsigned char nStyleLevel)
{
    for (int i = COMBAT_ANIM_QUEUE_SIZE - 1; i >= 0; i--)
    {
        if (m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_nAnimation != -1 &&
            !m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_bTransition &&
            !m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_bRemoved)
        {
            CCombatAnimationElement cElement;
            cElement = m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE];
            cElement.m_bHold = TRUE;
            cElement.m_nType = 0;
            cElement.m_bInputBased = FALSE;
            cElement.m_nInput = 0;
            cElement.m_bCombo = FALSE;
            cElement.m_bTransition = TRUE;
            AddToQueue(cElement);
            return;
        }
        if (m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_nAnimation != -1 &&
            m_aQueue[(m_nHead + i) % COMBAT_ANIM_QUEUE_SIZE].m_bTransition)
        {
            return;
        }
    }
}

int CCombatAdvAnimQueue::GetValidComboValue(int nCombo)
{
    if (nCombo < 0)
    {
        nCombo = COMBAT_ANIM_QUEUE_SIZE - 1;
    }
    else if (nCombo >= COMBAT_ANIM_QUEUE_SIZE)
    {
        nCombo = 0;
    }
    return nCombo;
}

// PC 0x00436600
void CCombatAdvAnimQueue::RecalculateEndOfQueue()
{
    if (m_aQueue[m_nHead].m_nAnimation == -1)
    {
        Reset();
        return;
    }

    int nIndex = GetValidComboValue(m_nHead + 1);
    while (m_aQueue[nIndex].m_nAnimation != -1)
    {
        nIndex = GetValidComboValue(nIndex + 1);
        if (nIndex == m_nHead)
        {
            break;
        }
    }
    m_nTail = nIndex - 1;
    if (m_nTail < 0)
    {
        m_nTail = COMBAT_ANIM_QUEUE_SIZE - 1;
    }
}

// PC 0x00436680
BOOL CCombatAdvAnimQueue::ResynchAnimQueue()
{
    BOOL bFound = FALSE;
    int nIndex = m_nHead;
    int nTries = COMBAT_ANIM_QUEUE_SIZE + 1;
    do
    {
        if (m_aQueue[nIndex].m_nAnimation == -1)
        {
            nIndex = m_nHead + 1 >= COMBAT_ANIM_QUEUE_SIZE ? 0 : m_nHead + 1;
        }
        else
        {
            bFound = TRUE;
        }
        nTries--;
    }
    while (!bFound && nTries > 0);

    if (bFound == TRUE)
    {
        m_nHead = nIndex;
        RecalculateEndOfQueue();
        m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[m_nHead];
        return TRUE;
    }
    return FALSE;
}

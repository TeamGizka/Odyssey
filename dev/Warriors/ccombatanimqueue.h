#ifndef _CCOMBATANIMQUEUE_H_
#define _CCOMBATANIMQUEUE_H_

#include "ccombatadvanimqueue.h"

///////////////////////////////////////////////////////////////////////////////
//  CCombatAnimQueue
//
//  The first ring of combat animations, before CCombatAdvAnimQueue: an
//  animation that leaves the queue is taken out at once and the rest moves up.
//  The slot after the ring holds a copy of the animation at its head.
///////////////////////////////////////////////////////////////////////////////

class CCombatAnimQueue
{
public:
    void Reset();
    void RemoveElement(int nIndex);
    void AdvanceQueue();
    int GetValidComboValue(int nCombo);
    void AddToQueue(const CCombatAnimationElement& cElement);
    int NumberOfAnimsPlaying();
    int NumberOfInputBasedMovesOnQueue();
    void DumpState();
    void RemoveAllExceptHead(BOOL bTransitions);
    void RecalculateEndOfQueue();
    void RemoveAllExceptHeadAndFollowUps(BOOL bTransitions, BOOL bCombo);
    void RemoveAllOfTypeButHead(int nType);
    void RemoveAllNotOfType(int nType, BOOL bAdvance, BOOL bKeepFollowUps);
    void RemoveAllNonComboNonBlockExceptHead();
    int GetTypeOnQueue(int nType);
    BOOL RemoveLastInputBasedMoveAndFollowUpButNotHead();
    int GetInputOfLastInputBasedMove();
    void RemoveAllButFirstInputBasedMoveAndFollowUp();
    void AddTransitionAnimationsToEndOfQueue(unsigned long nStyle, unsigned char nStyleLevel);
    BOOL ResynchAnimQueue();

    CCombatAnimationElement m_aQueue[COMBAT_ANIM_QUEUE_SIZE + 1];   // +0
    int m_nEndOfQueue;                      // +704
    int m_nCurrentPlaceInQueue;             // +708
};

#endif

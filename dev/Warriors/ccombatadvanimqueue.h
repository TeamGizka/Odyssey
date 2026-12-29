#ifndef _CCOMBATADVANIMQUEUE_H_
#define _CCOMBATADVANIMQUEUE_H_

#include "exobase.h"

#define COMBAT_ANIM_QUEUE_SIZE          10
#define COMBAT_ANIMATION_TYPE_STYLE_SWITCH 14

#define COMBAT_ANIM_TYPE_DAMAGE         1
#define COMBAT_ANIM_TYPE_BLOCK          2
#define COMBAT_ANIM_TYPE_KNOCKDOWN      5
#define COMBAT_ANIM_TYPE_GET_UP         6
#define COMBAT_ANIM_TYPE_EVADE          10
#define COMBAT_ANIM_TYPE_PAUSE          18
#define COMBAT_ANIM_TYPE_BLOCK_HOLD     13
#define COMBAT_ANIM_TYPE_TRANSITION     14

#define PLAYANIMATION_HOLD              0x01
#define PLAYANIMATION_QUEUE             0x20
#define PLAYANIMATION_LOOP              0x40

///////////////////////////////////////////////////////////////////////////////
//  CCombatAnimationElement
//
//  One combat animation of the queue of a creature (64 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatAnimationElement
{
public:
    // PC 0x00435AA0
    CCombatAnimationElement()
    {
        m_nAnimation = -1;
        m_nReserved4 = -1;
        m_nStyle = 0;
        m_nStyleLevel = 0;
        m_fSpeed = 1.0f;
        m_nRefractTime = 0;
        m_nTimeBuffer = 0;
        m_bHold = TRUE;
        m_nType = 0;
        m_bInputBased = FALSE;
        m_bTransition = FALSE;
        m_nInput = 0;
        m_bCombo = FALSE;
        m_fBlendTime = 0.0f;
        m_bFollowUp = FALSE;
        m_bRemoved = FALSE;
    }

    void SetRemoved(BOOL bRemoved)
    {
        if (m_nAnimation != -1)
        {
            m_bRemoved = bRemoved;
        }
    }

    unsigned long GetStyle()
    {
        return m_nStyle;
    }

    int GetType()
    {
        return m_nType;
    }

    int GetInput()
    {
        return m_nInput;
    }

    int GetCombo()
    {
        return m_bCombo;
    }

    int m_nAnimation;                       // +0
    int m_nReserved4;                       // +4, not named yet
    int m_nStyle;                           // +8
    unsigned char m_nStyleLevel;            // +12
    float m_fSpeed;                         // +16
    int m_nRefractTime;                     // +20
    int m_nTimeBuffer;                      // +24
    BOOL m_bHold;                            // +28
    int m_nType;                            // +32
    BOOL m_bInputBased;                      // +36
    BOOL m_bTransition;                      // +40
    int m_nInput;                           // +44
    BOOL m_bCombo;                           // +48
    float m_fBlendTime;                     // +52
    BOOL m_bFollowUp;                        // +56
    BOOL m_bRemoved;                         // +60
};

///////////////////////////////////////////////////////////////////////////////
//  CCombatAdvAnimQueue
//
//  The ring of combat animations queued for a creature (712 bytes). The slot
//  after the ring holds a copy of the animation at its head.
///////////////////////////////////////////////////////////////////////////////

class CCombatAdvAnimQueue
{
public:
    CCombatAdvAnimQueue() {}
    void RemoveElement(int nIndex);
    int NumberOfAnimsPlaying();
    int NumberOfInputBasedMovesOnQueue();
    int GetTypeOnQueue(int nType);
    int GetInputOfLastInputBasedMove();
    void Reset();
    void AdvanceQueue();
    void AddToQueue(const CCombatAnimationElement& cElement);
    void RemoveAllExceptHead(BOOL bTransitions);
    void RemoveAllExceptHeadAndFollowUps(BOOL bTransitions, BOOL bUnused);
    void RemoveAllOfTypeButHead(int nType);
    void RemoveAllNotOfType(int nType, BOOL bAdvance, BOOL bKeepFollowUps, BOOL bKeepTransitions);
    void RemoveAllNonComboNonBlockExceptHead();
    BOOL RemoveLastInputBasedMoveAndFollowUpButNotHead();
    void RemoveAllButFirstInputBasedMoveAndFollowUp();
    void AddTransitionAnimationsToEndOfQueue(unsigned long nStyle, unsigned char nStyleLevel);
    void RecalculateEndOfQueue();
    BOOL ResynchAnimQueue();
    int GetValidComboValue(int);

    void RemoveHead() { RemoveElement(m_nHead); }
    int GetHeadAnimation() { return GetHead()->m_nAnimation; }
    int GetHeadMove() { return GetHead()->m_nReserved4; }
    int GetHeadStyle() { return GetHead()->m_nStyle; }
    unsigned char GetHeadStyleLevel() { return GetHead()->m_nStyleLevel; }
    float GetHeadSpeed() { return GetHead()->m_fSpeed; }
    int GetHeadType() { return GetHead()->m_nType; }
    int GetCurrentTransition() { return m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_bTransition; }
    int GetHeadTransition() { return GetHead()->m_bTransition; }
    int GetHeadIndex() { return m_nHead; }
    void SetHeadAnimation(int nAnimation) { m_aQueue[GetHeadIndex()].m_nAnimation = nAnimation; }
    void SetHeadMove(int nMove) { m_aQueue[GetHeadIndex()].m_nReserved4 = nMove; }
    int GetHeadHold() { return GetHead()->m_bHold; }
    int GetHeadFollowUp() { return GetHead()->m_bFollowUp; }
    float GetHeadBlendTime() { return m_aQueue[m_nHead].m_fBlendTime; }
    CCombatAnimationElement* GetHead() { return &m_aQueue[m_nHead]; }

    int GetNextIndex()
    {
        if (m_nHead + 1 >= COMBAT_ANIM_QUEUE_SIZE)
            return 0;
        return m_nHead + 1;
    }


    static int WrapIndex(int nIndex)
    {
        if (nIndex < 0)
        {
            nIndex = COMBAT_ANIM_QUEUE_SIZE - 1;
        }
        else if (nIndex >= COMBAT_ANIM_QUEUE_SIZE)
        {
            nIndex = 0;
        }
        return nIndex;
    }

    CCombatAnimationElement m_aQueue[COMBAT_ANIM_QUEUE_SIZE + 1];   // +0
    int m_nTail;                            // +704
    int m_nHead;                            // +708
};

#endif

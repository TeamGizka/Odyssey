#ifndef _CCOMBATANIMATION_H_
#define _CCOMBATANIMATION_H_

#include "exobase.h"
#include "ccombatadvanimqueue.h"

class CCreature;


///////////////////////////////////////////////////////////////////////////////
//  CCombatAnimation
//
//  The combat animations of a creature: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CCombatAnimation
{
public:
    void NotifyAnimationDone(char* szAnimation, int bTransition);
    void StartStyleSwitchAnimations(unsigned int nStyle, unsigned char nStyleLevel, unsigned int nStyleIndex, int bInstant);
    void ResetExcludingMeta(int bResetQueue, int bResetMeta);
    void Reset(int bResetQueue, int bResetMeta);
    int QueueCombatAnimation(CCombatAnimationElement& cElement, int bInstant);
    BOOL IsAnimationPlaying();
    int PlayGetUpAnimation(int bInstant, int nAnimation);
    int GetCurrentAnimationIndex();
    int GetCurrentAnimationType();
    int GetCurrentMoveIndex();
    void PlayReadyAnimation(float fBlend);
    void RemoveAllOfType(int nType, int bUnused);
    void SoftReset();
    BOOL IsMovementAllowed();
    void PlayDamageAnimation(int nAnimation, int nType, int bInstant, int bLoop);

    unsigned char m_pReserved0[20];         // +0, not named yet
    CCombatAdvAnimQueue m_cAdvAnimQueue;    // +20
    unsigned char m_pReserved732[92];       // +732, not named yet
    int m_nNeutralAnimation;                // +824
};

#endif

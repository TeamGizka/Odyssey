#ifndef _CCOMBATANIMATION_H_
#define _CCOMBATANIMATION_H_

#include "exobase.h"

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
    void ResetExcludingMeta(int bResetQueue, int bResetMeta);
    int PlayGetUpAnimation(int bInstant, int nAnimation);
    int GetCurrentAnimationIndex();
    void PlayReadyAnimation(float fBlend);
    BOOL IsMovementAllowed();
    void PlayDamageAnimation(int nAnimation, int nType, int bInstant, int bLoop);

    unsigned char m_pReserved0[824];        // +0, not named yet
    int m_nNeutralAnimation;                // +824
};

#endif

#ifndef _CCOMBATANIMATION_H_
#define _CCOMBATANIMATION_H_

#include "exobase.h"
#include "ccombatadvanimqueue.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CCombatAnimationElement
//
//  One combat animation of the queue of a creature (64 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatAnimationElement
{
public:
    CCombatAnimationElement();

    int m_nAnimation;                       // +0
    int m_nReserved4;                       // +4, not named yet
    int m_nStyle;                           // +8
    unsigned char m_nStyleLevel;            // +12
    float m_fSpeed;                         // +16
    int m_nReserved20;                      // +20, not named yet
    int m_nReserved24;                      // +24, not named yet
    int m_bHold;                            // +28
    int m_nType;                            // +32
    int m_nReserved36;                      // +36, not named yet
    int m_nReserved40;                      // +40, not named yet
    int m_nReserved44;                      // +44, not named yet
    int m_nReserved48;                      // +48, not named yet
    int m_nReserved52;                      // +52, not named yet
    int m_nReserved56;                      // +56, not named yet
    int m_nReserved60;                      // +60, not named yet
};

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
    void Reset(int bResetQueue, int bResetMeta);
    int QueueCombatAnimation(CCombatAnimationElement& cElement, int bInstant);
    BOOL IsAnimationPlaying();
    int PlayGetUpAnimation(int bInstant, int nAnimation);
    int GetCurrentAnimationIndex();
    void PlayReadyAnimation(float fBlend);
    void SoftReset();
    BOOL IsMovementAllowed();
    void PlayDamageAnimation(int nAnimation, int nType, int bInstant, int bLoop);

    unsigned char m_pReserved0[20];         // +0, not named yet
    CCombatAdvAnimQueue m_cAdvAnimQueue;    // +20
    unsigned char m_pReserved732[92];       // +732, not named yet
    int m_nNeutralAnimation;                // +824
};

#endif

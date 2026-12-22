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
    void RemoveStuntModel(int nStyle);
    void NotifyAnimationDone(char* szAnimation, int bTransition);
    BOOL StartStyleSwitchAnimations(unsigned int nStyle, unsigned char nStyleLevel, unsigned int nStyleIndex, int bInstant);
    void ResetExcludingMeta(int bResetQueue, int bResetMeta);
    void Reset(int bResetQueue, int bResetMeta);
    int QueueCombatAnimation(CCombatAnimationElement& cElement, int bInstant);
    int QueueMetaAnimation(CCombatAnimationElement& cElement);
    int CheckEligibleForQueuing(int nType, int bCombo);
    BOOL CheckStyleLoadStatus();
    BOOL IsAnimationPlaying();
    void PlayGetUpAnimation(int bInstant, int nAnimation);
    int GetCurrentAnimationIndex();
    int GetCurrentAnimationType();
    int GetCurrentMoveIndex();
    void PlayReadyAnimation(float fBlend);
    BOOL RemoveAllOfType(int nType, int bNoAdvance);
    void SoftReset();
    BOOL IsMovementAllowed();
    // PC 0x00436990
    BOOL IsTypeOnQueue(int nType) { return m_cAdvAnimQueue.GetTypeOnQueue(nType) != -1; }
    CCombatAnimation(CCreature* pCreature);
    BOOL RemoveMetaAnimation(int nAnimation);
    BOOL RemoveLastInputBasedMoveAndFollowUp();
    void CancelPendingStyleSwitches();
    int PlayAnimationSafe(char* szAnimation, float fSpeed, int nFlags, float fBlend, float fDelay);
    void AddFollowUpAnimationsToQueue(int nAnimation, unsigned int nStyle, unsigned char nStyleLevel, int nType, int bShared, int nMove);
    void AddFakeTransitionAnimationsToQueue(int nAnimation, unsigned long nStyle, unsigned char nStyleLevel);
    int GetMoveType(int nMove, int nAnimation, int nStyle);
    void GetReadyAnimInfo(CExoString& sAnimation, float* pfSpeed, float* pfBlendTime);
    void HandleLastAnimationOnQueue(int nAnimation, int bTransition, int bBlend);
    void FinishCurrentCrustEffects();
    void PlayDeadAnimation();
    void FinishStyleSwitchAnimations(unsigned int nStyle, unsigned char nStyleLevel);
    void FinishKnockdownAnimation();
    void PlayMetaAnimation();
    void Update();
    void PlayNextAnimationInQueue(int bTransition, float fBlend);
    void PlayDeathAnimation(int nAnimation);
    void CountDownDelay(int bCancel);
    void PlayBlockingAnimation(CCombatAnimationElement& cElement);
    void ResetAndRemoveAllOfType(int nType);
    int GetTypeOnQueue(int nType) { return m_cAdvAnimQueue.GetTypeOnQueue(nType); }
    // PC 0x004369B0
    BOOL IsDelayed() { return m_nDelay != 0 || m_nDelayTime != 0; }
    void PlayDamageAnimation(int nAnimation, int nType, int bInstant, int bLoop);

    CCreature* m_pCreature;                 // +0
    int m_nDelayLeft;                       // +4
    int m_nDelayTimeLeft;                   // +8
    int m_nDelay;                           // +12
    int m_nDelayTime;                       // +16
    CCombatAdvAnimQueue m_cAdvAnimQueue;    // +20
    CCombatAnimationElement m_cPlayingAnimation; // +732
    float m_fAnimationTime;                 // +796, how long the animation at the head has been playing
    int m_nReserved800;                     // +800, not named yet
    unsigned int m_nNewStyle;               // +804, the style of a style switch
    unsigned char m_nNewStyleLevel;         // +808
    int m_nReserved812;                     // +812, not named yet
    int m_nReserved816;                     // +816, not named yet
    int m_bMovementAllowed;                 // +820
    int m_nNeutralAnimation;                // +824
    int GetNeutralAnimation() const { return m_nNeutralAnimation; }
    int m_nReserved828;                     // +828, not named yet
    CExoArrayList<int> m_lReserved832;      // +832, not named yet
    int m_nReserved844;                     // +844, not named yet
};

#endif

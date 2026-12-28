#ifndef _CCOMBATSTYLES_H_
#define _CCOMBATSTYLES_H_

#include "exobase.h"
#include "cstyletreestorage.h"
#include "cstylestorage.h"
#include "exoresman.h"
#include "cstyleanimstorage.h"

class CCombat;
class CCreature;
class CPlayerCreature;

///////////////////////////////////////////////////////////////////////////////
//  CCombatStyles
//
//  The styles of the combat system (140 bytes): the style list and the moves
//  the player has queued.
///////////////////////////////////////////////////////////////////////////////

class CCombatStyles
{
public:
    static const int QUEUE_RULES;           // which QUEUE_RULE_ flags hold for the moves the player asks for
    static const int MAX_QUEUED_MOVES;      // of the moves the player asks for

    CCombatStyles(CCombat* pCombat);

    int ExecuteMoveByLineNumber(int nLineNumber, CCreature* pCreature);
    int ExecuteCutSceneMoveByLineNumber(int nLineNumber, CCreature* pPerformer, CCreature* pTarget, BOOL bInterruptible);

    // PC 0x00436740
    int GetMoveAnimation(int nMove, unsigned int nStyle)
    {
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nAnimation : 0;
    }

    // PC 0x004B5FB0
    float GetMoveHarmonicDuration(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_fHarmonicDuration;
        }
        return 0.0f;
    }
    const char* GetMoveName(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_sAnim.CStr();
        }
        return NULL;
    }
    int GetMoveCrustEffect(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nCrustEffect;
        }
        return 0;
    }
    const char* GetMoveSwingSound(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->GetSwingSound();
        }
        return NULL;
    }
    int GetMoveWeaponStreak(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nWeaponStreak;
        }
        return 0;
    }
    int GetMoveFixedSpeed(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bFixedSpeed;
        }
        return 0;
    }
    int GetMoveIgnoreTimeFactor(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bIgnoreTimeFactor;
        }
        return 0;
    }
    int GetMoveCameraBehavior(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nCameraBehavior;
        }
        return 0;
    }
    int GetMoveUninterruptible(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bUninterruptible;
        }
        return 0;
    }
    int GetMoveNextMove(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nNextMove;
        }
        return 0;
    }
    int GetMoveAIMoveType(int nAnimation, unsigned int nStyle)
    {
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->GetAIMoveType() : 0;
    }
    float GetMoveMinRange(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_fMinRange;
        }
        return 0.0f;
    }
    float GetMoveMaxRange(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_fMaxRange;
        }
        return 0.0f;
    }
    float GetMoveAnimSpeed(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_fAnimSpeed;
        }
        return 0.0f;
    }
    int GetMoveRefractTime(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nRefractTime;
        }
        return 0;
    }
    int GetMoveTimeBuffer(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nTimeBuffer;
        }
        return 0;
    }
    int GetMove2DAEffect(int nAnimation, unsigned int nStyle)
    {
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->GetNextMove() : 0;
    }
    float GetMoveEffectDuration(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_fEffectDuration;
        }
        return 0.0f;
    }
    int GetMoveEffectParameter(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nEffectParameter;
        }
        return 0;
    }
    int GetMoveBreaksSlam(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bBreaksSlam;
        }
        return 0;
    }
    int GetMoveSpellId(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nSpellId;
        }
        return 0;
    }
    int GetMoveChiDamage(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nChiDamage;
        }
        return 0;
    }
    int GetMoveFocusDamage(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nFocusDamage;
        }
        return 0;
    }
    int GetMoveDrunkDamage(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nDrunkDamage;
        }
        return 0;
    }
    int GetMoveEnergyDamage(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nEnergyDamage;
        }
        return 0;
    }
    int GetMoveHitSound(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nHitSound;
        }
        return 0;
    }
    int GetMoveImpactEffect(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nImpactEffect;
        }
        return 0;
    }
    int GetMoveImpactCrust(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nImpactCrust;
        }
        return 0;
    }
    int GetMoveActiveParts(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nActiveParts;
        }
        return 0;
    }
    int GetMoveDamageReaction(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nDamageReaction;
        }
        return 0;
    }
    int GetMoveKnockback(int nAnimation, unsigned int nStyle)
    {
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->GetKnockback() : 0;
    }
    const char* GetMoveImpactScript(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->GetImpactScript();
        }
        return NULL;
    }
    int GetMoveHealthDamage(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nHealthDamage;
        }
        return 0;
    }
    int Reset();
    // PC 0x0043F360
    BOOL RemoveStuntModel(unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleGroup(nStyle))
        {
            CStyleGroup* pStyleGroup = m_cStyleTree.GetStyleGroup(nStyle);
            pStyleGroup->m_nStuntModelCount--;
            if (pStyleGroup->m_nStuntModelCount <= 0)
            {
                pStyleGroup->m_nStuntModelCount = 0;
                return FALSE;
            }
            return TRUE;
        }
        return FALSE;
    }
    CCombat* GetCombat() { return m_pCombat; }
    CStyleTreeStorage* GetStyleTree() { return &m_cStyleTree; }
    unsigned int GetStyleNameStrRef(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nNameStrRef : 0; }
    unsigned int GetStyleDescriptionStrRef(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nDescriptionStrRef : 0; }
    CResRef& GetStyleIcon(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_cIcon : m_cDefaultResRef; }
    int GetStyleDuration(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nDuration : 0; }
    float GetStyleHealRate(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_fHealRate : 0.0f; }
    float GetStyleChiHealCost(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_fChiHealCost : 0.0f; }
    int GetStyleWeaponCount(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nWeaponCount : 0; }
    CResRef& GetStyleWeapon(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_cWeapon : m_cDefaultResRef; }
    int GetStyleSecondaryWeaponCount(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nSecondaryWeaponCount : 0; }
    CResRef& GetStyleSecondaryWeapon(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_cSecondaryWeaponModel : m_cDefaultResRef; }
    int DoMoveLookup(unsigned int nInput, int nPreviousMove, int nCharge, BOOL bRelease, int* pnAnimation, CPlayerCreature* pCreature);
    void UpdateCombo(int nButton);
    void ActivateBlocking(int nAnimation, CCreature* pCreature);
    void DeactivateBlocking(int nAnimation, CCreature* pCreature, BOOL bInstant);
    void FireMonitoredButtonEvent(int nEvent);
    int GetContinuingAnimation(int nAnimation, unsigned int nStyle);
    void ExecuteMovement(float fSideways, float fForward, CPlayerCreature* pCreature);
    int DoMoveReleaseResolution(CSimpleMoveStorage* pMove, CPlayerCreature* pCreature);
    int GetLastMoveAnimation(int nAnimation, CCreature* pCreature);
    void CheckMonitoredCombo(int nMove);
    void ReleaseMove(unsigned int nInput, CPlayerCreature* pCreature);
    int DoMoveResolution(CSimpleMoveStorage* pMove, int* pnAnimation, CPlayerCreature* pCreature, BOOL bUnused);
    void ExecuteMove(unsigned int nInput, CPlayerCreature* pCreature);
    void ChargeChi(int, CCreature*);
    int DoComboMoveLookup(unsigned long, int, int, int, int*, CPlayerCreature*);
    BOOL DoPreBoundMove();
    void DumpState();
    void PrintLastFiveMoves();
    void StopChargingChi(int, CCreature*);

    unsigned int m_nInput;                  // +0, the buttons held
    CSimpleMoveStorage m_cMove;             // +4, the move asked for last
    unsigned char m_pReserved16[56];        // +16, not named yet
    CCombat* m_pCombat;                     // +72
    CStyleTreeStorage m_cStyleTree;         // +76
    int m_nMaxMoves;                        // +88
    int m_anReserved92[7];                  // +92, not named yet, 0 to 6
    BOOL m_bActivatingBlock;                 // +120
    CResRef m_cDefaultResRef;               // +124, for a style without a group
};

void PlayMoveByLineNumber(char* sArguments);

#endif

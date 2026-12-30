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
    CCombatStyles(CCombat* pCombat);
    int ExecuteMoveByLineNumber(int nLineNumber, CCreature* pCreature);
    int ExecuteCutSceneMoveByLineNumber(int nLineNumber, CCreature* pPerformer, CCreature* pTarget, BOOL bMoveToTarget);

    // PC 0x00436740
    int GetMoveAnimation(int nMove, unsigned int nStyle)
    {
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nAnimation : 0;
    }

    // PC 0x004B5FB0
    float GetMoveSynergyDuration(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_fSynergyDuration;
        }
        return 0.0f;
    }
    char* GetMoveName(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_sAnim.CStr();
        }
        return NULL;
    }
    int GetMoveVisualEffectId(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nMoveVisualEffectId;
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
            return pMove->m_bWeaponStreak;
        }
        return 0;
    }
    BOOL GetMoveGrabFail(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bGrabFail;
        }
        return FALSE;
    }
    BOOL GetMovePlayFullSpeed(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bPlayFullSpeed;
        }
        return FALSE;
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
    BOOL GetMoveGrabSuccess(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bGrabSuccess;
        }
        return FALSE;
    }
    int GetMoveEffectId(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nEffectId;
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
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->GetEffectId() : 0;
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
    BOOL GetMoveUnblockable(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_bUnblockable;
        }
        return FALSE;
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
    int GetMoveImpactVisualVFXId(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nImpactVisualVFXId;
        }
        return 0;
    }
    int GetMoveImpactVisualEffectId(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nImpactVisualEffectId;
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
    int GetMoveKnockdownAvailable(int nAnimation, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle))
        {
            CAnimMoveStorage* pMove = m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation);
            return pMove->m_nKnockdownAvailable;
        }
        return 0;
    }
    int GetMoveKnockbackEffect(int nAnimation, unsigned int nStyle)
    {
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->GetKnockbackEffect() : 0;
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
    STRREF GetStyleNameStrRef(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nNameStrRef : 0; }
    STRREF GetStyleDescriptionStrRef(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nDescriptionStrRef : 0; }
    CResRef& GetStyleIcon(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_cIcon : m_cDefaultResRef; }
    int GetStyleDuration(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nDuration : 0; }
    float GetStyleHealRate(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_fHealRate : 0.0f; }
    float GetStyleChiHealCost(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_fChiHealCost : 0.0f; }
    int GetStyleWeaponCount(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nWeaponCount : 0; }
    CResRef& GetStyleWeapon(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_cWeapon : m_cDefaultResRef; }
    int GetStyleSecondaryWeaponCount(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_nSecondaryWeaponCount : 0; }
    CResRef& GetStyleSecondaryWeapon(unsigned int nStyle) { return m_cStyleTree.GetStyleGroup(nStyle) ? m_cStyleTree.GetStyleGroup(nStyle)->m_cSecondaryWeaponModel : m_cDefaultResRef; }
    int DoMoveLookup(unsigned long nInput, int nPreviousMove, int nCharge, BOOL bRelease, int* pnAnimation, CPlayerCreature* pCreature);
    void UpdateCombo(int nButton);
    void ActivateBlocking(int nAnimation, CCreature* pCreature);
    void DeactivateBlocking(int nAnimation, CCreature* pCreature, BOOL bInstant);
    void FireMonitoredButtonEvent(int nEvent);
    int GetContinuingAnimation(int nAnimation, unsigned long nStyle);
    void ExecuteMovement(float fSideways, float fForward, CPlayerCreature* pCreature);
    int DoMoveReleaseResolution(CSimpleMoveStorage* pMove, CPlayerCreature* pCreature);
    int GetLastMoveAnimation(int nAnimation, CCreature* pCreature);
    void CheckMonitoredCombo(int nMove);
    void ReleaseMove(unsigned long nInput, CPlayerCreature* pCreature);
    int DoMoveResolution(CSimpleMoveStorage* pMove, int* pnAnimation, CPlayerCreature* pCreature, BOOL bRelease);
    void ExecuteMove(unsigned long nInput, CPlayerCreature* pCreature);
    void ChargeChi(int, CCreature*);
    int DoComboMoveLookup(unsigned long, int, int, BOOL, int*, CPlayerCreature*);
    BOOL DoPreBoundMove();
    void DumpState();
    void PrintLastFiveMoves();
    void StopChargingChi(int, CCreature*);

    unsigned int m_nInput;                  // +0, the buttons held
    CSimpleMoveStorage m_cMove;             // +4, the move asked for last
    unsigned char m_pMoveHistory[56];       // +16
    CCombat* m_pCombat;                     // +72
    CStyleTreeStorage m_cStyleTree;         // +76
    int m_nMaxMoves;                        // +88
    int m_anStyleOrder[7];                  // +92, 0 to 6
    BOOL m_bActivatingBlock;                 // +120
    CResRef m_cDefaultResRef;               // +124, for a style without a group
};

char* PlayMoveByLineNumber(char* sArguments);
extern const int combatinputstyle;              // which QUEUE_RULE_ flags hold for the moves the player asks for
extern const int combatinputstylemaxmoves;      // of the moves the player asks for

#endif

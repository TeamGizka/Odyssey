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
    int ExecuteCutSceneMoveByLineNumber(int nLineNumber, CCreature* pPerformer, CCreature* pTarget, int bInterruptible);

    // PC 0x00436740
    int GetMoveAnimation(int nMove, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nAnimation;
        }
        return 0;
    }

    // PC 0x004B5FB0
    float GetMoveHarmonicDuration(int nAnimation, unsigned int nStyle) { return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_fHarmonicDuration : 0.0f; }
    int GetMoveHealthDamage(int nAnimation, unsigned int nStyle)
    {
        return m_cStyleTree.GetStyleStorage(nStyle) ? m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nHealthDamage : 0;
    }
    int Reset();
    // PC 0x0043F360
    BOOL RemoveStuntModel(unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleGroup(nStyle))
        {
            CStyleGroup* pStyleGroup = m_cStyleTree.GetStyleGroup(nStyle);
            pStyleGroup->m_nStuntModelCount--;
            if (pStyleGroup->m_nStuntModelCount > 0)
            {
                return TRUE;
            }
            pStyleGroup->m_nStuntModelCount = 0;
        }
        return FALSE;
    }
    CStyleTreeStorage* GetStyleTree() { return &m_cStyleTree; }
    int DoMoveLookup(unsigned int nInput, int nPreviousMove, int nCharge, int bRelease, int* pnAnimation, CPlayerCreature* pCreature);
    void UpdateCombo(int nButton);
    void ActivateBlocking(int nAnimation, CCreature* pCreature);
    void DeactivateBlocking(int nAnimation, CCreature* pCreature, int bInstant);
    void FireMonitoredButtonEvent(int nEvent);
    int GetContinuingAnimation(int nAnimation, unsigned int nStyle);
    void ExecuteMovement(float fSideways, float fForward, CPlayerCreature* pCreature);
    int DoMoveReleaseResolution(CSimpleMoveStorage* pMove, CPlayerCreature* pCreature);
    int GetLastMoveAnimation(int nAnimation, CCreature* pCreature);
    void CheckMonitoredCombo(int nMove);
    void ReleaseMove(unsigned int nInput, CPlayerCreature* pCreature);
    int DoMoveResolution(CSimpleMoveStorage* pMove, int* pnAnimation, CPlayerCreature* pCreature, int bUnused);
    void ExecuteMove(unsigned int nInput, CPlayerCreature* pCreature);

    unsigned int m_nInput;                  // +0, the buttons held
    CSimpleMoveStorage m_cMove;             // +4, the move asked for last
    unsigned char m_pReserved16[56];        // +16, not named yet
    CCombat* m_pCombat;                     // +72
    CStyleTreeStorage m_cStyleTree;         // +76
    int m_nMaxMoves;                        // +88
    int m_anReserved92[7];                  // +92, not named yet, 0 to 6
    int m_bActivatingBlock;                 // +120
    CResRef m_cDefaultResRef;               // +124, for a style without a group
};

#endif

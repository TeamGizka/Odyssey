#ifndef _CCOMBATSTYLES_H_
#define _CCOMBATSTYLES_H_

#include "exobase.h"
#include "cstyletreestorage.h"
#include "cstylestorage.h"

class CCombat;
class CCreature;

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

    void ExecuteMoveByLineNumber(int nLineNumber, CCreature* pCreature);
    void ExecuteCutSceneMoveByLineNumber(int nLineNumber, CCreature* pPerformer, CCreature* pTarget, int bInterruptible);

    // PC 0x00436740
    int GetMoveAnimation(int nMove, unsigned int nStyle)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nAnimation;
        }
        return 0;
    }

    unsigned char m_pReserved0[76];         // +0, not named yet
    CStyleTreeStorage m_cStyleTree;         // +76
    unsigned char m_pReserved88[36];        // +88, not named yet
    CResRef m_cDefaultResRef;               // +124, for a style without a group
};

#endif

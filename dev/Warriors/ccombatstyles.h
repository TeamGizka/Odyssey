#ifndef _CCOMBATSTYLES_H_
#define _CCOMBATSTYLES_H_

#include "exobase.h"
#include "cstyletreestorage.h"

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

    unsigned char m_pReserved0[76];         // +0, not named yet
    CStyleTreeStorage m_cStyleTree;         // +76
    unsigned char m_pReserved88[52];        // +88, not named yet
};

#endif

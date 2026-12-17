#ifndef _CCOMBATAIQUEUE_H_
#define _CCOMBATAIQUEUE_H_

#include "exobase.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CCombatAIElement
//
//  One move queued by a creature's combat AI (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatAIElement
{
public:
    CCombatAIElement()
    {
        m_nInput = 0;
        m_bSent = 0;
        m_nFlags = 0;
    }

    int m_nMove;                            // +0
    int m_nType;                            // +4
    int m_nTarget;                          // +8
    int m_nInput;                           // +12
    int m_bSent;                            // +16
    int m_nFlags;                           // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CCombatAIQueue
//
//  The queued combat moves of a creature's combat AI (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatAIQueue
{
public:
    CCombatAIQueue();

    int CheckClearEvasion(CCreature* pCreature, int bForce);
    int ValidOrientation(CCreature* pCreature);
    int GetMove(int nIndex);
    int GetType(int nIndex);
    void RemoveAllOfType(int nType);
    void AddElement(int nMove, int nType, int nTarget, int nInput, int bSent, int nFlags);
    void CleanCombatQueue();

    CExoArrayList<CCombatAIElement> m_lElements;    // +0
    unsigned char m_pReserved12[8];         // +12, not named yet
    int m_nReserved20;                      // +20, not named yet
};

#endif

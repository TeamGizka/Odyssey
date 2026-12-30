#ifndef _CCOMBATAIQUEUE_H_
#define _CCOMBATAIQUEUE_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CCombatAIElement
//
//  One move queued by a creature's combat AI (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatAIElement
{
public:
    int m_nMove;                            // +0
    int m_nType;                            // +4
    float m_fDistance;                      // +8
    Vector m_vPosition;                     // +12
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

    BOOL CheckClearEvasion(CCreature* pCreature, int nMove);
    BOOL ValidOrientation(CCreature* pCreature);
    int GetMove(int nIndex);
    void SendNextElementToCombatAnimationSystem(CCreature* pCreature);
    int GetType(int nIndex);
    void RemoveAll();
    BOOL CanQueueMove(CCreature* pCreature);
    void RemoveAllOfType(int nType);
    void AddElement(int nMove, int nType, float fDistance, Vector vPosition);
    void CleanCombatQueue();
    BOOL CalculateDesiredPosition(CCreature* pCreature);
    BOOL VerifyNextMovePosition(CCreature* pCreature);
    void AddToQueue(int, int, float, Vector);
    void RemoveElement(int);

    CExoArrayList<CCombatAIElement> m_lElements;    // +0
    BOOL m_bMoveExecuted;                    // +12
    BOOL m_bMovedAway;                       // +16
    BOOL m_bClearEvasion;                    // +20
};

#endif

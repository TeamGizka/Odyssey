#ifndef _CCUTSCENEMOVES_H_
#define _CCUTSCENEMOVES_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneStyleMove
//
//  One style move of a cutscene: the declaration the scripts need.
///////////////////////////////////////////////////////////////////////////////

class CCutsceneStyleMove
{
public:
    unsigned char m_pReserved0[48];         // +0, not named yet
    unsigned __int64 m_nStartTime;          // +48
};

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneMoveSystem
//
//  The queue of the cutscene style moves (12 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCutsceneMoveSystem
{
public:
    CCutsceneMoveSystem();

    int AddNewCutsceneMove(CCreature* pPerformer, CCreature* pTarget, int nMove, int nReactionAnim, int nEffect, int nEffectParam, float fEffectDuration, int bInterruptible, int bInterrupts);
    CCutsceneStyleMove* GetCutsceneMove(int nIndex);
    void CleanCreatures();
    void RemoveCutsceneMove(int nIndex, int bResetCreatures, int bUnused);
    int ExecuteNextCutsceneMove(int nIndex, int bStart);
    void PostMessage(int nMessage, CCutsceneStyleMove* pMove);
    void StartCreatureMovement(CCreature* pCreature);
    void CalculateNewPosition(CCreature* pCreature, int nMoveState, Vector vPosition);

    CExoArrayList<CCutsceneStyleMove*> m_lMoves; // +0
};

#endif

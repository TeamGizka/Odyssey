#ifndef _CCUTSCENEMOVES_H_
#define _CCUTSCENEMOVES_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CCreature;

// The reaction animation of a move that the target blocks
#define CUTSCENE_REACTION_BLOCK     -10

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneStyleMove
//
//  One style move of a cutscene (64 bytes): who performs it on whom, the
//  animation the target answers with and the effect it leaves.
///////////////////////////////////////////////////////////////////////////////

class CCutsceneStyleMove
{
public:
    CCreature* m_pPerformer;                // +0
    CCreature* m_pTarget;                   // +4
    int m_nMove;                            // +8
    int m_nReactionAnim;                    // +12
    int m_nEffect;                          // +16
    int m_nEffectParam;                     // +20
    float m_fEffectDuration;                // +24
    int m_nReserved28;                      // +28, not named yet, starts as -1
    int m_bWaiting;                         // +32
    int m_bInterruptible;                   // +36
    int m_bInterrupts;                      // +40
    int m_bStarted;                         // +44
    unsigned __int64 m_nStartTime;          // +48
    int m_bReactionPlayed;                  // +56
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

    void AddNewCutsceneMove(CCreature* pPerformer, CCreature* pTarget, int nMove, int nReactionAnim, int nEffect, int nEffectParam, float fEffectDuration, int bInterruptible, int bInterrupts);
    CCutsceneStyleMove* GetCutsceneMove(int nIndex)
    {
        CCutsceneStyleMove* pMove = NULL;
        if (nIndex >= 0 && nIndex < m_lMoves.num)
        {
            pMove = &m_lMoves.element[nIndex];
        }
        return pMove;
    }
    void CleanCreatures();
    void RemoveCutsceneMove(int nIndex, int bResetCreatures, int bUnused);
    void ExecuteNextCutsceneMove(int nIndex, int bInterruptible);
    void ExecuteReactionParameters(CCutsceneStyleMove* pMove);
    void SelectNextMove();
    void PostMessage(int nMessage, CCutsceneStyleMove* pMove);
    void StartCreatureMovement(CCreature* pCreature);
    void CalculateNewPosition(CCreature* pCreature, int nMoveState, Vector vPosition);

    CExoArrayList<CCutsceneStyleMove> m_lMoves; // +0
};

#endif

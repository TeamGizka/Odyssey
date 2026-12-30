#ifndef _CCUTSCENEMOVES_H_
#define _CCUTSCENEMOVES_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CCreature;

//
#define CUTSCENE_REACTION_BLOCK     -10
//
#define CUTSCENE_MOVE_LIST_SIZE     5

//
//
//
//
//
//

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
    int m_nLastAnimation;                   // +28
    BOOL m_bWaiting;                        // +32
    BOOL m_bMoveToTarget;                   // +36
    BOOL m_bTargetReorients;                // +40
    BOOL m_bStarted;                        // +44
    unsigned __int64 m_nStartTime;          // +48
    BOOL m_bReactionPlayed;                 // +56
};

//
//
//
//
//

class CCutsceneMoveSystem
{
public:
    // PC 0x004353F0
    CCutsceneMoveSystem() { m_lMoves.Allocate(CUTSCENE_MOVE_LIST_SIZE); }

    void AddNewCutsceneMove(CCreature* pPerformer, CCreature* pTarget, int nMove, int nReactionAnim, int nEffect, int nEffectParam, float fEffectDuration, BOOL bMoveToTarget, BOOL bTargetReorients);
    CCutsceneStyleMove* GetCutsceneMove(int nIndex);
    void CleanCreatures();
    void RemoveCutsceneMove(int nIndex, BOOL bResetCreatures, BOOL bSelectNext = TRUE);
    void ExecuteNextCutsceneMove(int nIndex, BOOL bMoveToTarget);
    void ExecuteReactionParameters(CCutsceneStyleMove* pMove);
    void SelectNextMove();
    void PostMessage(int nMessage, CCutsceneStyleMove* pMove);
    void StartCreatureMovement(CCreature* pCreature);
    void CalculateNewPosition(CCreature* pCreature, int nMoveState, Vector vPosition);
    void AddNewCutsceneMoveToTheTop(CCreature* pPerformer, CCreature* pTarget, int nMove, int nReactionAnim, int nEffect, int nEffectParam, float fEffectDuration, BOOL bMoveToTarget, BOOL bTargetReorients);

    CExoArrayList<CCutsceneStyleMove> m_lMoves; // +0
};

#endif

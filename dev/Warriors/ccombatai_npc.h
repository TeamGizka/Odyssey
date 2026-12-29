#ifndef _CCOMBATAI_NPC_H_
#define _CCOMBATAI_NPC_H_

#include "exobase.h"
#include "cobjectid.h"
#include "../Math3D/math3d.h"

#include "cstatuslist.h"

class CCreature;
class CCombatAIQueue;

// The neutral statuses of a creature's combat AI
#define NEUTRAL_STATUS_COMBAT_WALK      1
#define NEUTRAL_STATUS_INVULNERABLE     2
#define NEUTRAL_STATUS_NO_READY         3
#define NEUTRAL_STATUS_NO_ORIENT        4
#define NEUTRAL_STATUS_BEHAVIOR         5

// The columns of combatneutrals.2da
#define COMBATNEUTRALS_COLUMN_WALK             1
#define COMBATNEUTRALS_COLUMN_VULNERABLE       2
#define COMBATNEUTRALS_COLUMN_READY            3
#define COMBATNEUTRALS_COLUMN_ORIENT           4
#define COMBATNEUTRALS_COLUMN_ANIMATION        5
#define COMBATNEUTRALS_COLUMN_EFFECT           6
#define COMBATNEUTRALS_COLUMN_EFFECT_INDEX     7

#define NEUTRAL_ANIMATION_DEFAULT       8

///////////////////////////////////////////////////////////////////////////////
//  CCombatAI
//
//  The combat decisions of a creature that is not the player (376 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatAI
{
public:
    CCombatAI();
    ~CCombatAI();

    BOOL UpdateCombatPosition(float fDeltaTime);

    void StopBlocking();
    void Reset();
    void Initialize(CObjectId oidCreature);
    int SetCreatureVariables(CObjectId oidCreature, CObjectId oidTarget, BOOL bInitial);
    void SetInitialProbabilities();
    int SetAttackPattern(int nPattern);
    void SetCreature(unsigned long oidCreature, CCreature* pCreature)
    {
        m_oidCreature.m_nId = oidCreature;
        m_pCreature = pCreature;
    }
    int SetAvoidState(int nState, BOOL bAvoid);
    BOOL GetIsMoving(BOOL bIncludeRotate);
    void CleanMovementVariables();
    BOOL ShouldMoveToPowerUp();
    int FindTargetOrientation(Vector vTarget, Vector vPosition, BOOL bSideOnly);
    void MoveCloser(float fDistance);
    void MoveAway(float fDistance);
    void Rotate(float fDistance, BOOL bLeft);
    BOOL GetNeutralStatus(unsigned short nStatus);
    BOOL GetNeutralStatus(unsigned short nStatus, unsigned long nFlags);
    unsigned long GetNeutralStatusFlag(unsigned short nStatus);
    void ClearNeutralStatus();
    void SetNeutralStatus(unsigned short nStatus, BOOL bSet, unsigned int nFlag);
    void BuildCDF(float* pfProbabilities, float* pfCDF, int nCount);
    int SelectIndexUsingCDF(float* pfCDF, int nCount);
    BOOL DoFastAttack();
    BOOL ReactToTargetCombo();
    BOOL DoFastBlock();
    BOOL IAmBeingDamaged();
    void ResetCombatAnimation();
    BOOL GetIdle();
    void Init();
    void NormalizeProbabilities(int nCount, float* pfProbabilities);
    void NormalizeModifiers(int nCount, float* pfModifiers);
    int DoFavoredMoveLookup(unsigned int nFavored);
    BOOL UseSlamAttack();
    BOOL CheckOrientation();
    int SelectState();
    void GetStateProbabilities(float* pfProbabilities);
    void UpdateProbabilities(float* pfProbabilities);
    int DoBlock(BOOL bMoveAway);
    int DoIdle();
    void FleeFromClosestCreature();
    BOOL MoveAwayFromClosestCreature();
    void AvoidObstacle();
    BOOL CheckAdvancedEvasionRules();
    int DoAttack(int nMove);
    void TakeCombatDecision();
    void UpdateCreatureRankVariables();
    void SetDamageRanges();
    void FindAttackingMoves();
    void MoveToPosition(Vector vPosition, int nMove);
    void DoEvasion(int nDirection);
    int DoMove();
    void HandleReflexiveBGCombat();
    void HandleReflexiveTargetCombat();
    void HandleReflexiveNonTargetCombat();
    BOOL DoQuickAttackToBreakSlam();
    float GetMoveMinRange(int nAnimation, int nStyle);
    float GetMoveMaxRange(int nAnimation, int nStyle);
    void QueueEvasion(int nDirection);
    int WaitForScriptedMoveReorientation();
    void OpponentChanged();
    int GetAvoidCombatState(int nState);
    void CleanAvoidStates();
    int GetDamageRange(int nDamage);
    float GetSlamBreakChance();
    BOOL ThrowCoin(float fChance);
    BOOL CheckLineOfSight();
    CCreature* GetClosestCreature(float fDistance);
    float GetCombatSpeed();
    void AddTauntingAnimation();
    BOOL CanExecuteMove(int nMove);
    void VerifyFocusMode();
    BOOL WithinTargetRange();
    int InsertPatternIdle(int nDuration);
    int DoHeal();
    int DoSwitchStyle();
    void CalculateCDF(float*, float*, int);
    void CalculateCenter(Vector&, Vector&, Vector&);
    void CleanReflexMovementVariables();
    BOOL FindInitialPosition(Vector&, Vector&, Vector&);
    int GetAvoidState(int);
    void RemoveAllNeutralStatus();
    BOOL VerifyInCameraCone();
    BOOL VerifyNPCPosition(Vector&);

    CObjectId m_oidCreature;                // +0
    CCreature* m_pCreature;                 // +4
    CObjectId m_oidTarget;                  // +8
    CCreature* m_pTarget;                   // +12
    BOOL m_bInitial;                         // +16
    float m_fTargetDistance;                // +20
    CExoArrayList<int> m_lHealAnimations;   // +24
    CExoArrayList<int> m_lIdleAnimations;   // +36
    float m_afBaseProbabilities[6];         // +48
    float m_afStateProbabilities[6];        // +72
    int m_abAvoidCombatState[6];            // +96
    int m_nReserved120;                     // +120, not named yet
    int GetRecoveryTime() const { return m_nReserved120; }  // name inferred: the 2DA column RecoveryTime it is read from
    int m_nAggressiveness;                  // +124
    CCombatAIQueue* m_pCombatQueue;         // +128
    CCombatAIQueue* GetCombatQueue() const { return m_pCombatQueue; }
    CExoArrayList<CExoArrayList<int> > m_lAttackingMoves; // +132, the moves of each damage range
    int m_nDamageRangeLow;                  // +144
    int m_nDamageRangeHigh;                 // +148
    float m_fMinAttackRange;                // +152
    float m_fMaxAttackRange;                // +156
    BOOL m_bCheckChi;                        // +160
    int m_nChiThreshold;                    // +164
    Vector m_vDesiredOrientation;           // +168
    void SetDesiredOrientation(Vector vOrientation) { m_vDesiredOrientation = vOrientation; }
    Vector m_vMovePosition;                 // +180
    int m_nMoveState;                       // +192
    int m_nCombatAIState;                   // +196
    int m_anFavoredInputs[4];               // +200, the button combination of each favored move

    BOOL m_bScriptedMove;                    // +216
    int m_nForcedState;                     // +220
    BOOL m_bStatusChanged;                   // +224
    float m_fReactionDelay;                 // +228
    BOOL m_bRotating;                        // +232
    BOOL m_bMoving;                          // +236
    BOOL m_bMovingToPosition;                // +240
    int m_nCombatSpeed;                     // +244
    int m_nMoveDirection;                   // +248
    int m_nRotateDirection;                 // +252
    int m_nMoveTime;                        // +256
    int m_nReserved260;                     // +260, not named yet
    int m_nAttackPattern;                   // +264
    CExoArrayList<int> m_lAttackPattern;    // +268
    int m_nAttackPatternCount;              // +280
    int m_nAttackPatternIndex;              // +284
    int m_nPreviousFaction;                 // +288
    int m_nPreviousAggressiveness;          // +292
    CStatusList m_cNeutralStatusList;       // +296
    int m_nReserved308;                     // +308, not named yet
    CExoArrayList<int> m_lReserved312;      // +312, not named yet
    int m_nReserved324;                     // +324, not named yet
    BOOL m_bFastAttackDisabled;              // +328
    BOOL m_bFastBlockDisabled;               // +332
    BOOL m_bCheckLineOfSight;                // +336
    int m_nTurnFrames;                      // +340, frames spent turning
    BOOL m_bBoss;                            // +344, rank.2da columns from here
    BOOL m_bFocusMode;                       // +348
    int m_nEvasion;                         // +352
    BOOL m_bBossEffects;                     // +356
    int m_nIntelligence;                    // +360
    int m_nSlamChance;                      // +364
    int m_nAdvancedEvasionChance;           // +368
    int m_nAAABlockChance;                  // +372
};

#endif

#ifndef _CCOMBATAI_H_
#define _CCOMBATAI_H_

#include "exobase.h"
#include "cobjectid.h"
#include "../Math3D/math3d.h"

#include "cstatuslist.h"

class CCreature;
class CCombatAIQueue;

// The neutral statuses of a creature's combat AI
#define NEUTRAL_STATUS_COMBAT_WALK      1
#define NEUTRAL_STATUS_INVULNERABLE     2
#define NEUTRAL_STATUS_BEHAVIOR         5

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

    void UpdateCombatPosition(float fDeltaTime);

    void StopBlocking();
    void Reset();
    void Initialize(CObjectId oidCreature);
    void SetCreatureVariables(CObjectId oidCreature, CObjectId oidTarget, int bInitial);
    void SetInitialProbabilities();
    int SetAttackPattern(int nPattern);
    int SetAvoidState(int nState, int bAvoid);
    BOOL GetIsMoving(int bIncludeRotate);
    void CleanMovementVariables();
    int FindTargetOrientation(Vector vTarget, Vector vPosition, int bReserved);
    void MoveCloser(float fDistance);
    void MoveAway(float fDistance);
    void Rotate(float fDistance, int bLeft);
    BOOL GetNeutralStatus(unsigned short nStatus);
    unsigned long GetNeutralStatusFlag(unsigned short nStatus);
    void ClearNeutralStatus();
    void SetNeutralStatus(unsigned short nStatus, int bSet, unsigned int nFlag);
    void BuildCDF(float* pfProbabilities, float* pfCDF, int nCount);
    int SelectIndexUsingCDF(float* pfCDF, int nCount);
    BOOL DoFastAttack();
    BOOL DoFastBlock();
    BOOL IAmBeingDamaged();
    void ResetCombatAnimation();
    BOOL GetIdle();
    void Init();
    BOOL UseSlamAttack();
    BOOL CheckOrientation();
    int SelectState();
    void GetStateProbabilities(float* pfProbabilities);
    void UpdateCreatureRankVariables();
    void SetDamageRanges();
    void FindAttackingMoves();
    int GetAvoidCombatState(int nState);
    void CleanAvoidStates();
    int GetDamageRange(int nDamage);
    float GetSlamBreakChance();
    BOOL RandomChance(float fChance);

    CObjectId m_oidCreature;                // +0
    CCreature* m_pCreature;                 // +4
    CObjectId m_oidTarget;                  // +8
    CCreature* m_pTarget;                   // +12
    unsigned char m_pReserved16[32];        // +16, not named yet
    float m_fSlamPower;                     // +48
    unsigned char m_pReserved52[20];        // +52, not named yet
    float m_afStateProbabilities[6];        // +72
    int m_abAvoidCombatState[6];            // +96
    unsigned char m_pReserved120[4];        // +120, not named yet
    int m_nAggressiveness;                  // +124
    CCombatAIQueue* m_pCombatQueue;         // +128
    unsigned char m_pReserved132[12];       // +132, not named yet
    int m_nDamageRangeLow;                  // +144
    int m_nDamageRangeHigh;                 // +148
    unsigned char m_pReserved152[16];       // +152, not named yet
    Vector m_vDesiredOrientation;           // +168
    float m_fMoveDistance;                  // +180
    float m_fRotateDistance;                // +184
    unsigned char m_pReserved188[8];        // +188, not named yet
    int m_nCombatAIState;                   // +196
    unsigned char m_pReserved200[16];       // +200, not named yet
    int m_bScriptedMove;                    // +216
    unsigned char m_pReserved220[4];        // +220, not named yet
    int m_bStatusChanged;                   // +224
    unsigned char m_pReserved228[4];        // +228, not named yet
    int m_bRotating;                        // +232
    int m_bMoving;                          // +236
    int m_bMovingToPosition;                // +240
    int m_nCombatSpeed;                     // +244
    int m_nMoveDirection;                   // +248
    int m_nRotateDirection;                 // +252
    int m_nMoveTime;                        // +256
    unsigned char m_pReserved260[4];        // +260, not named yet
    int m_nAttackPattern;                   // +264
    unsigned char m_pReserved268[28];       // +268, not named yet
    CStatusList m_cNeutralStatusList;       // +296
    unsigned char m_pReserved308[20];       // +308, not named yet
    int m_bFastAttackDisabled;              // +328
    int m_bFastBlockDisabled;               // +332
    unsigned char m_pReserved336[8];        // +336, not named yet
    int m_bBoss;                            // +344
    unsigned char m_pReserved348[12];       // +348, not named yet
    int m_nDifficulty;                      // +360
    int m_nSlamChance;                      // +364
    unsigned char m_pReserved368[8];        // +368, not named yet
};

#endif

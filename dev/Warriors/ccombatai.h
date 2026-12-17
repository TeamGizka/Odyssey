#ifndef _CCOMBATAI_H_
#define _CCOMBATAI_H_

#include "exobase.h"
#include "cobjectid.h"

#include "cstatuslist.h"

class CCreature;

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
    BOOL GetNeutralStatus(unsigned short nStatus);
    unsigned long GetNeutralStatusFlag(unsigned short nStatus);
    void ClearNeutralStatus();
    int GetAvoidCombatState(unsigned int nState) { if (nState > 5) { return 0; } return m_abAvoidCombatState[nState]; }

    unsigned char m_pReserved0[96];         // +0, not named yet
    int m_abAvoidCombatState[6];            // +96
    unsigned char m_pReserved120[4];        // +120, not named yet
    int m_nAggressiveness;                  // +124
    unsigned char m_pReserved128[96];       // +128, not named yet
    int m_bStatusChanged;                   // +224
    unsigned char m_pReserved228[36];       // +228, not named yet
    int m_nAttackPattern;                   // +264
    unsigned char m_pReserved268[28];       // +268, not named yet
    CStatusList m_cNeutralStatusList;       // +296
    unsigned char m_pReserved308[36];       // +308, not named yet
    int m_bBoss;                            // +344
    unsigned char m_pReserved348[28];       // +348, not named yet
};

#endif

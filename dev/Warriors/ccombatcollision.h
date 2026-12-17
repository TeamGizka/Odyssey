#ifndef _CCOMBATCOLLISION_H_
#define _CCOMBATCOLLISION_H_

#include "exobase.h"
#include "cobjectid.h"

///////////////////////////////////////////////////////////////////////////////
//  CCombatCollisionManager
//
//  The weapon collision volumes of the creatures in combat: the declaration
//  the creature needs. The first COMBATCOLLISION_PLAYER_ENTRIES entries are
//  the player's.
///////////////////////////////////////////////////////////////////////////////

#define COMBATCOLLISION_PLAYER_ENTRIES  15
#define COMBATCOLLISION_OTHER_ENTRIES   40

class CCombatCollisionEntry
{
public:
    CObjectId m_oidOwner;                   // +0
    unsigned char m_pReserved4[20];         // +4, not named yet
    int m_bActive;                          // +24
    int m_bEnabled;                         // +28
};

class CCombatCollisionManager
{
public:
    int GetMoveCrustEffect(int nAnimation, int nStyle);

    unsigned char m_pReserved0[16];         // +0, not named yet
    CCombatCollisionEntry* m_pEntries;      // +16
    unsigned char m_pReserved20[24];        // +20, not named yet
    int m_bSignalBlockBroken;               // +44
};

#endif

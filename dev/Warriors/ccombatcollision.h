#ifndef _CCOMBATCOLLISION_H_
#define _CCOMBATCOLLISION_H_

#include "exobase.h"
#include "cobjectid.h"

///////////////////////////////////////////////////////////////////////////////
//  CCombatCollisionManager
//
//  The weapon collision volumes of the creatures in combat (1760 bytes): the
//  declaration the creature needs. The first COMBATCOLLISION_PLAYER_ENTRIES
//  entries are the player's.
///////////////////////////////////////////////////////////////////////////////

#define COMBATCOLLISION_PLAYER_ENTRIES  15
#define COMBATCOLLISION_OTHER_ENTRIES   40
#define COMBATCOLLISION_NUM_ENTRIES     (COMBATCOLLISION_PLAYER_ENTRIES + COMBATCOLLISION_OTHER_ENTRIES)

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
    CCombatCollisionEntry m_aEntries[COMBATCOLLISION_NUM_ENTRIES]; // +0
};

#endif

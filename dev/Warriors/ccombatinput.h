#ifndef _CCOMBATINPUT_H_
#define _CCOMBATINPUT_H_

#include "exobase.h"

class CCombat;

// The monitored button events of the combat input
#define COMBATINPUT_EVENT_BLOCK         21
#define COMBATINPUT_MOVE_BLOCK_HIT      1066

// The combat buttons of the combat input
#define COMBAT_BUTTON_COUNT             14

///////////////////////////////////////////////////////////////////////////////
//  CCombatInput
//
//  The combat input of the player (156 bytes): the declaration the creature
//  needs.
///////////////////////////////////////////////////////////////////////////////

class CCombatInput
{
public:
    CCombatInput(CCombat* pCombat);

    void FireMonitoredButtonEvent(int nEvent, int nMove);
    void Reset();
    void SetButtonActiveState(int nButton, int bActive);

    unsigned char m_pReserved0[12];         // +0, not named yet
    int m_nMoveX;                           // +12, the movement held, cleared when a cutscene takes the input
    int m_nMoveY;                           // +16
    unsigned char m_pReserved20[136];       // +20, not named yet
};

#endif

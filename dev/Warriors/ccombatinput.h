#ifndef _CCOMBATINPUT_H_
#define _CCOMBATINPUT_H_

#include "exobase.h"

class CCombat;
class CActionTrigger;

// The monitored button events of the combat input
#define COMBATINPUT_EVENT_BLOCK         21
#define COMBATINPUT_MOVE_BLOCK_HIT      1066
#define COMBATINPUT_MOVE_OTHER          1065

// An empty slot of the event lists, and their length
#define COMBATINPUT_NO_EVENT            9999
#define COMBATINPUT_EVENT_COUNT         7

// The events of a button (negative ones while the game is paused)
#define COMBATINPUT_PRESS               1
#define COMBATINPUT_RELEASE             2
#define COMBATINPUT_HOLD                3

// The combat buttons of the combat input
#define COMBAT_BUTTON_COUNT             14

///////////////////////////////////////////////////////////////////////////////
//  CCombatInput
//
//  The combat input of the player (156 bytes): the declaration the creature
//  needs.
///////////////////////////////////////////////////////////////////////////////

class CCombatInputEventStorage
{
public:
    void Reset();
    void Clear()
    {
        m_nEvent = COMBATINPUT_NO_EVENT;
        m_nButton = COMBATINPUT_NO_EVENT;
    }
    CCombatInputEventStorage()
    {
        m_nEvent = COMBATINPUT_NO_EVENT;
        m_nButton = COMBATINPUT_NO_EVENT;
    }

    int m_nEvent;                           // +0
    int m_nButton;                          // +4
};

class CCombatInput
{
public:
    CCombatInput(CCombat* pCombat);

    void FireMonitoredButtonEvent(int nEvent, int nMove);
    void Reset();
    void SoftReset();
    void HandleInputEvent(CActionTrigger* pTrigger);
    void Update();
    BOOL HasPendingEvents()
    {
        for (int i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
        {
            if (m_aReleaseEvents[i].m_nButton != COMBATINPUT_NO_EVENT || m_aPressEvents[i].m_nButton != COMBATINPUT_NO_EVENT)
            {
                return TRUE;
            }
        }
        return FALSE;
    }
    void FlushInput();
    void AddEvent(int nEvent, int nButton);
    void CheckYButtonPounding();
    void SetButtonActiveState(int nButton, BOOL bActive);
    void ChangeAllButtonStates(BOOL bActive)
    {
        for (int nButton = 0; nButton < COMBAT_BUTTON_COUNT; nButton++)
        {
            SetButtonActiveState(nButton, bActive);
        }
    }
    int GetButtonActiveState(int nButton);
    BOOL IsQueueEmpty();

    unsigned int m_nButtons;                // +0, the buttons held
    int m_nReserved4;                       // +4, not named yet
    int m_nFlushDelay;                      // +8
    int m_nMoveX;                           // +12, the movement held, cleared when a cutscene takes the input
    int m_nMoveY;                           // +16
    int m_nActiveButtons;                   // +20, a bit for each button
    int m_nReserved24;                      // +24, not named yet
    BOOL m_bReleasePending;                  // +28
    int m_nInputDelay;                      // +32
    CCombatInputEventStorage m_aPressEvents[COMBATINPUT_EVENT_COUNT]; // +36
    CCombatInputEventStorage m_aReleaseEvents[COMBATINPUT_EVENT_COUNT]; // +92
    CCombat* m_pCombat;                     // +148
    int m_nReserved152;                     // +152, not named yet
};

#endif

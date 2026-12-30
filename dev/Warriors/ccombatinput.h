#ifndef _CCOMBATINPUT_H_
#define _CCOMBATINPUT_H_

#include "exobase.h"

class CCombat;
class CActionTrigger;

//
#define ACTION_COMBAT_BLOCKED           21
#define EVENT_TUTORIAL_BLOCKED          1066
#define EVENT_TUTORIAL_BAD_EVENT        1065

//
#define COMBATINPUT_NO_EVENT            9999
#define COMBATINPUT_EVENT_COUNT         7

//
#define COMBATINPUT_PRESS               1
#define COMBATINPUT_RELEASE             2
#define COMBATINPUT_HOLD                3

//
#define COMBAT_BUTTON_COUNT             14

//
//
//
//
//
//

class CCombatInputEventStorage
{
public:
    void Reset();
    CCombatInputEventStorage();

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
    BOOL GetButtonActiveState(int nButton);
    BOOL IsQueueEmpty();

    unsigned int m_nButtons;                                            // +0
    int m_nMoves;                                                       // +4
    int m_nFlushDelay;                                                  // +8
    int m_nMoveX;                                                       // +12
    int m_nMoveY;                                                       // +16
    int m_nActiveButtons;                                               // +20
    BOOL m_bAcceptHold;                                                 // +24
    BOOL m_bReleasePending;                                             // +28
    int m_nInputDelay;                                                  // +32
    CCombatInputEventStorage m_aPressEvents[COMBATINPUT_EVENT_COUNT];   // +36
    CCombatInputEventStorage m_aReleaseEvents[COMBATINPUT_EVENT_COUNT]; // +92
    CCombat* m_pCombat;                                                 // +148
    BOOL m_bFlyCamInput;                                                // +152
};

#endif

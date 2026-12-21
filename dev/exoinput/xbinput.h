#ifndef _XBINPUT_H_
#define _XBINPUT_H_

#include "../Warriors/Lti/inputsettings.h"

struct _DIMOUSESTATE;

// The state of the mouse read this frame
extern _DIMOUSESTATE* g_MouseState;

///////////////////////////////////////////////////////////////////////////////
//  CXbInput
//
//  The input devices of the game (60076 bytes): the declaration the panels
//  need.
///////////////////////////////////////////////////////////////////////////////

class CActionTrigger;

class CXbInput
{
public:
    const CActionTrigger* GetGUIInput(int nGamepad); const CActionTrigger* GetCombatInput(); const CActionTrigger** GetMinigameInput(); void GetMovieInput();
    CActionTrigger* GetPCInput(); const CActionTrigger* GetPlaceableInput(); int UpdateGamepads();
    void SetActiveGamepad(int nGamepad, int nReserved);
    unsigned char GetControllerType(int nGamepad);
    void ResetReserved58748()
    {
        delete m_pReserved58748;
        m_pReserved58748 = new char[364];
    }
    void SetRumble(unsigned char nMotor, float fMagnitude, unsigned long nDuration, int nGamepad);

    unsigned char m_pReserved0[1228];       // +0, not named yet
    int m_bGamepadPresent;                  // +1228
    unsigned char m_pReserved1232[88];      // +1232, not named yet
    InputSettings m_cInputSettings;         // +1320
    unsigned char m_pReserved14280[39848];  // +14280, not named yet
    int m_nReserved54128;                   // +54128, not named yet (a minigame reboot keeps it)
    int m_nReserved54132;                   // +54132, not named yet
    unsigned char m_pReserved54136[4];      // +54136, not named yet
    int m_nNumGamepads;                     // +54140
    unsigned char m_pReserved54144[4];      // +54144, not named yet
    int m_nReserved54148;                   // +54148, not named yet (kept by a new game reboot)
    unsigned char m_pReserved54152[476];    // +54152, not named yet
    int m_nActiveGamepad;                   // +54628
    unsigned char m_pReserved54632[4116];   // +54632, not named yet
    char* m_pReserved58748;                 // +58748, not named yet
    unsigned char m_pReserved58752[1324];   // +58752, not named yet
};

#endif

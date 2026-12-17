#ifndef _XBINPUT_H_
#define _XBINPUT_H_

#include "../Warriors/Lti/inputsettings.h"

///////////////////////////////////////////////////////////////////////////////
//  CXbInput
//
//  The input devices of the game (60076 bytes): the declaration the panels
//  need.
///////////////////////////////////////////////////////////////////////////////

class CXbInput
{
public:
    int GetGUIInput(int nGamepad);

    unsigned char m_pReserved0[1320];       // +0, not named yet
    InputSettings m_cInputSettings;         // +1320
    unsigned char m_pReserved14280[45796];  // +14280, not named yet
};

#endif

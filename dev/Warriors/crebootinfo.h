#ifndef _CREBOOTINFO_H_
#define _CREBOOTINFO_H_

#include "exobase.h"

#define REBOOT_TYPE_END_GAME    1

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfo
//
//  What the game does after a reboot of the application (108 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfo
{
public:
    CRebootInfo()
    {
        m_nReserved16 = -1;
        m_nReserved20 = 0;
        m_nReserved24 = 0;
        m_nReserved28 = 0;
        m_bReserved32 = 0;
        m_nScreenIndex = -1;
        m_nReserved8 = -1;
        m_nReserved12 = 0;
        m_nMovieIndex = -1;
        m_nType = REBOOT_TYPE_END_GAME;
        m_nReserved100 = 0;
        m_nReserved104 = 0;
    }

    int m_nType;                            // +0
    int m_nScreenIndex;                     // +4
    int m_nReserved8;                       // +8, not named yet
    int m_nReserved12;                      // +12, not named yet
    int m_nReserved16;                      // +16, not named yet
    int m_nReserved20;                      // +20, not named yet
    int m_nReserved24;                      // +24, not named yet
    int m_nReserved28;                      // +28, not named yet
    unsigned char m_bReserved32;            // +32, not named yet
    unsigned char m_pReserved33[63];        // +33, not named yet
    int m_nMovieIndex;                      // +96
    int m_nReserved100;                     // +100, not named yet
    int m_nReserved104;                     // +104, not named yet
};

#endif

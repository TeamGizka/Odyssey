#ifndef _CREBOOTINFO_H_
#define _CREBOOTINFO_H_

#include "exobase.h"

#define REBOOT_TYPE_END_GAME    1
#define REBOOT_TYPE_AUTO_LOAD   7
#define REBOOT_TYPE_DISK_FULL   8
#define REBOOT_TYPE_DEMOS       9

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfo
//
//  What the game does after a reboot of the application (100 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfo
{
public:
    CRebootInfo(int nType)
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
        m_nType = nType;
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
};

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfoEndGame
//
//  A reboot to the end of the game or to the title screen (108 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfoEndGame : public CRebootInfo
{
public:
    CRebootInfoEndGame()
        : CRebootInfo(REBOOT_TYPE_END_GAME)
    {
        m_bFromMiniGame = 0;
        m_nReserved104 = 0;
    }

    int m_bFromMiniGame;                    // +100
    int m_nReserved104;                     // +104, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfoDemos
//
//  A reboot into the game demos (100 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfoDemos : public CRebootInfo
{
public:
    CRebootInfoDemos()
        : CRebootInfo(REBOOT_TYPE_DEMOS)
    {
    }
};

#endif

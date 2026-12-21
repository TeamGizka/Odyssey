#ifndef _CREBOOTINFO_H_
#define _CREBOOTINFO_H_

#include "exobase.h"

extern int g_nE3Num;

#define REBOOT_TYPE_NONE        0
#define REBOOT_TYPE_END_GAME    1
#define REBOOT_TYPE_NEW_GAME    3
#define REBOOT_TYPE_LOAD_GAME   4
#define REBOOT_TYPE_MINIGAME    5
#define REBOOT_TYPE_QUICK_START 6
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
        m_nLoadMovie = -1;
        m_nReserved12 = 0;
        m_nMovieIndex = -1;
        m_nType = nType;
    }

    int m_nType;                            // +0
    int m_nScreenIndex;                     // +4
    int m_nLoadMovie;                       // +8, the load movie shown behind the reboot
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
//  CRebootInfoStartGame
//
//  What the reboots into a new or a saved game share (152 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfoStartGame : public CRebootInfo
{
public:
    CRebootInfoStartGame()
        : CRebootInfo(REBOOT_TYPE_NONE)
    {
        m_nBuildType = g_nE3Num;
    }

    int m_nGamepad;                         // +100
    int m_nBody;                            // +104
    int m_nMind;                            // +108
    int m_nSpirit;                          // +112
    int m_nHealth;                          // +116
    int m_nFocus;                           // +120
    int m_nChi;                             // +124
    int m_nStyle1;                          // +128
    int m_nStyle2;                          // +132
    CExoString m_sName;                     // +136
    int m_nBuildType;                       // +148
};

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfoNewGame
//
//  A reboot into a new game with the chosen character (160 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfoNewGame : public CRebootInfoStartGame
{
public:
    // PC 0x0040AB60
    CRebootInfoNewGame()
    {
        m_nType = REBOOT_TYPE_NEW_GAME;
    }

    int m_nAppearance;                      // +152
    unsigned char m_nGender;                // +156
};

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfoQuickStart
//
//  A new game from a directory of the demonstration disc (176 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfoQuickStart : public CRebootInfoNewGame
{
public:
    // PC 0x0040ABB0
    CRebootInfoQuickStart()
    {
        m_nType = REBOOT_TYPE_QUICK_START;
    }
    // PC 0x00408ED0
    void SetDirectory(CExoString sDirectory) { m_sDirectory = sDirectory; }

    CExoString m_sDirectory;                // +160
    int m_nReserved172;                     // +172, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfoLoadGame
//
//  A reboot into a saved game (248 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfoLoadGame : public CRebootInfoStartGame
{
public:
    // PC 0x00408D30
    CRebootInfoLoadGame()
    {
        m_nReserved164 = -1;
        m_nReserved168 = 0;
        m_nReserved172 = 0;
        m_nReserved176 = 0;
        m_sScratchPath[0] = 0;
        m_bJadeMaster = false;
        m_nType = REBOOT_TYPE_LOAD_GAME;
    }

    // PC 0x00408E10
    void SetSaveName(CExoString sSaveName)
    {
        m_sSaveName = sSaveName;
    }

    CExoString m_sSaveName;                 // +152
    int m_nReserved164;                     // +164, not named yet
    int m_nReserved168;                     // +168, not named yet
    int m_nReserved172;                     // +172, not named yet
    int m_nReserved176;                     // +176, not named yet
    char m_sScratchPath[64];                // +180
    bool m_bJadeMaster;                     // +244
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

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfoMiniGame
//
//  A reboot into a minigame (196 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfoMiniGame : public CRebootInfo
{
public:
    CRebootInfoMiniGame()
        : CRebootInfo(REBOOT_TYPE_MINIGAME)
    {
        m_nMissionGroup = -1;
        m_nReserved104 = -1;
        m_nReserved108 = -1;
        m_bReserved112 = FALSE;
        m_bFromMenu = false;
        m_bReturnToGame = false;
        memset(m_sScratchPath, 0, sizeof(m_sScratchPath));
        m_nWeapon1 = -1;
        m_nWeapon2 = -1;
        m_nWeapon3 = -1;
    }

    int m_nMissionGroup;                    // +100
    int m_nReserved104;                     // +104, not named yet
    int m_nReserved108;                     // +108, not named yet
    unsigned char m_bReserved112;           // +112, not named yet
    bool m_bFromMenu;                       // +113
    char m_sScratchPath[64];                // +114
    int m_nWeapon1;                         // +180
    int m_nWeapon2;                         // +184
    int m_nWeapon3;                         // +188
    bool m_bReturnToGame;                   // +192
};

#endif

#ifndef _CREBOOTINFO_H_
#define _CREBOOTINFO_H_

#include "exobase.h"
#include "exoresman.h"

extern int E3;

#define REBOOT_TYPE_NONE        0
#define REBOOT_TYPE_END_GAME    1
#define REBOOT_TYPE_RESTART     2
#define REBOOT_TYPE_NEW_GAME    3
#define REBOOT_TYPE_LOAD_GAME   4
#define REBOOT_TYPE_MINIGAME    5
#define REBOOT_TYPE_QUICK_START 6
#define REBOOT_TYPE_AUTO_LOAD   7
#define REBOOT_TYPE_DISK_FULL   8
#define REBOOT_TYPE_DEMOS       9

///////////////////////////////////////////////////////////////////////////////
//  CMiniGameStats
//
//  What a minigame leaves for the script that resumes the game (80 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMiniGameStats
{
public:
    CMiniGameStats()
    {
        m_nScore = -1;
        m_nNumDeaths = 0;
        m_nNumEnemiesKilled = 0;
        m_nNumFriendliesKilled = 0;
        m_sResumeScript[0] = 0;
    }

    CMiniGameStats& operator=(const CMiniGameStats& cStats)
    {
        m_nScore = cStats.m_nScore;
        m_nNumDeaths = cStats.m_nNumDeaths;
        m_nNumEnemiesKilled = cStats.m_nNumEnemiesKilled;
        m_nNumFriendliesKilled = cStats.m_nNumFriendliesKilled;
        strncpy(m_sResumeScript, cStats.m_sResumeScript, sizeof(m_sResumeScript));
        return *this;
    }

    // PC 0x006818D0
    void SetResumeScript(CResRef cResRef)
    {
        strncpy(m_sResumeScript, cResRef.GetResRefStr(), sizeof(m_sResumeScript));
    }

    int m_nScore;                           // +0
    int m_nNumDeaths;                       // +4
    int m_nNumEnemiesKilled;                // +8
    int m_nNumFriendliesKilled;             // +12
    char m_sResumeScript[64];               // +16
};

///////////////////////////////////////////////////////////////////////////////
//  CRebootInfo
//
//  What the game does after a reboot of the application (100 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRebootInfo
{
public:
    CRebootInfo()
    {
        m_nType = REBOOT_TYPE_NONE;
        m_nScreenIndex = -1;
        m_nLoadMovie = -1;
        m_nMessage = 0;
        m_nMovieIndex = -1;
    }

    CRebootInfo(int nType)
    {
        m_nScreenIndex = -1;
        m_nLoadMovie = -1;
        m_nMessage = 0;
        m_nMovieIndex = -1;
        m_nType = nType;
    }

    void SetScreenIndex(int nScreenIndex) { m_nScreenIndex = nScreenIndex; }
    void SetMovieIndex(int nMovieIndex) { m_nMovieIndex = nMovieIndex; }
    int GetScreenIndex() { return m_nScreenIndex; }
    int GetLoadMovie() { return m_nLoadMovie; }
    int GetMovieIndex() { return m_nMovieIndex; }

    int GetType() { return m_nType; }
    int m_nType;                            // +0
    int m_nScreenIndex;                     // +4
    int m_nLoadMovie;                       // +8, the load movie shown behind the reboot
    unsigned int m_nMessage;                // +12, the text shown over the menu
    CMiniGameStats m_cMiniGameStats;        // +16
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
    // PC 0x00408D00
    CRebootInfoEndGame()
    {
        m_nType = REBOOT_TYPE_END_GAME;
        m_bFromMiniGame = 0;
        m_nReserved104 = 0;
    }

    BOOL m_bFromMiniGame;                    // +100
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
    {
        m_nBuildType = E3;
    }

    void SetGamepad(int nGamepad) { m_nGamepad = nGamepad; }
    int GetBody() { return m_nBody; }
    int GetMind() { return m_nMind; }
    int GetSpirit() { return m_nSpirit; }
    int GetHealth() { return m_nHealth; }
    int GetFocus() { return m_nFocus; }
    int GetChi() { return m_nChi; }
    int GetStyle1() { return m_nStyle1; }
    int GetStyle2() { return m_nStyle2; }
    int GetBuildType() { return m_nBuildType; }
    int GetGamepad() { return m_nGamepad; }
    const CExoString& GetName() { return m_sName; }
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

    int GetAppearance() { return m_nAppearance; }
    unsigned char GetGender() { return m_nGender; }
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
    // PC 0x00408EA0
    CExoString GetDirectory() { return m_sDirectory; }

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
        m_bJadeMaster = false;
        m_nType = REBOOT_TYPE_LOAD_GAME;
    }

    // PC 0x00408E10
    void SetSaveName(CExoString sSaveName)
    {
        m_sSaveName = sSaveName;
    }

    // PC 0x00408DE0
    CExoString GetSaveName() { return m_sSaveName; }
    // PC 0x00408E60
    void SetMiniGameStats(const CMiniGameStats& cStats)
    {
        m_cResults = cStats;
    }

    CExoString m_sSaveName;                 // +152
    CMiniGameStats m_cResults;              // +164, the minigame that was played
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
    {
        m_nType = REBOOT_TYPE_DEMOS;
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
    // PC 0x00408F30
    CRebootInfoMiniGame()
    {
        m_nType = REBOOT_TYPE_MINIGAME;
        m_nMissionGroup = -1;
        m_nReserved104 = -1;
        m_nReserved108 = -1;
        m_bReserved112 = false;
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
    bool m_bReserved112;                    // +112, not named yet
    bool m_bFromMenu;                       // +113
    char m_sScratchPath[64];                // +114
    int m_nWeapon1;                         // +180
    int m_nWeapon2;                         // +184
    int m_nWeapon3;                         // +188
    bool m_bReturnToGame;                   // +192
};

#endif

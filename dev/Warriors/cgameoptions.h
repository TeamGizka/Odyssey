#ifndef _CGAMEOPTIONS_H_
#define _CGAMEOPTIONS_H_

#include "exobase.h"
#include "exoresman.h"

///////////////////////////////////////////////////////////////////////////////
//  CGameOptions
//
//  The options of the game, kept in the options file and the settings
//  (544 bytes).
///////////////////////////////////////////////////////////////////////////////

extern int Kiosk;
extern int CoverMount;

#define GAME_DIFFICULTY_EASY                0
#define GAME_DIFFICULTY_NORMAL              1
#define GAME_DIFFICULTY_HARD                2
#define GAME_DIFFICULTY_JADEMASTER          3

#define GAME_DIFFICULTY_TYPE_COMBAT         0
#define GAME_DIFFICULTY_TYPE_INC            1
#define GAME_DIFFICULTY_TYPE_MINIGAME       2

#define GAMEOPTIONS_NUM_DIFFICULTIES        5
#define GAMEOPTIONS_NUM_BUTTONS             10
#define GAMEOPTIONS_NUM_ACTIONS             8
#define GAMEOPTIONS_NUM_MG_SPECIALS         3
#define GAMEOPTIONS_NUM_MG_WEAPONS          10
#define GAMEOPTIONS_NUM_MG_WEAPON_SLOTS     3
#define GAMEOPTIONS_NUM_MG_HIGHSCORES       20
#define GAMEOPTIONS_NUM_MG_MISSIONS         32

#define GAMEOPTIONS_BUTTON_A            0
#define GAMEOPTIONS_BUTTON_B            1
#define GAMEOPTIONS_BUTTON_X            2
#define GAMEOPTIONS_BUTTON_Y            3
#define GAMEOPTIONS_BUTTON_BLACK        4
#define GAMEOPTIONS_BUTTON_WHITE        5
#define GAMEOPTIONS_BUTTON_LEFT_TRIGGER 6
#define GAMEOPTIONS_BUTTON_RIGHT_TRIGGER 7
#define GAMEOPTIONS_BUTTON_LEFT_THUMB   8
#define GAMEOPTIONS_BUTTON_RIGHT_THUMB  9

#define GAMEOPTIONS_CONTROLLER_STANDARD     0
#define GAMEOPTIONS_CONTROLLER_TYPE_S       1
#define GAMEOPTIONS_CONTROLLER_TYPE_S2      2
#define GAMEOPTIONS_CONTROLLER_TYPE_S3      3

class CGameOptions
{
public:
    CGameOptions();
    ~CGameOptions();

    void SetCombatDifficulty(unsigned long nDifficulty);
    void RestoreCombatDifficulty();
    int SetMinigameDifficulty(unsigned long nDifficulty);
    void SetControllerType(int nType);
    char* GetImageForButton(int nButton);
    void SetActionForButton(unsigned long nType, int nButton, int nAction);
    BOOL GetHideStats();
    int GetActionForButton(unsigned long nType, int nButton);
    int GetInputIDForButton(unsigned long nType, int nButton);
    void LoadDamageModifiers();
    void AddMGWeapon(int nWeapon);
    BOOL GetMGUnlocked(int nMission);
    void SetDefaults();
    unsigned int GetMusicVolume() { return m_nMusicVolume; }
    unsigned int GetMovieVolume() { return m_nMovieVolume; }
    unsigned int GetVoiceVolume() { return m_nVoiceVolume; }
    unsigned int GetSoundFXVolume() { return m_nSoundFXVolume; }
    int GetHeadphones() { return m_nReserved160; }
    void SaveToDisk();
    void LoadFromDisk();
    int GetInputIDForAction(unsigned long nType, int nAction);
    BOOL SetMGHighScore(int nMinigame, int nScore);
    int GetMGHighScore(int nMinigame);
    BOOL SetMGLastMission(int nMission);
    int GetButtonForAction(unsigned long nType, int nAction);
    void SetButtonForAction(unsigned long nType, int nAction, int nButton);

    CExoString m_sFileName;                 // +0
    CResRef m_cControllerLayout;            // +12
    int m_nControllerType;                  // +28
    int m_nReserved32;                      // +32, not named yet
    unsigned int m_nSavedCombatDifficulty;  // +36
    unsigned int m_nSavedMinigameDifficulty;    // +40
    float m_afDamageTakenModifier[GAMEOPTIONS_NUM_DIFFICULTIES];    // +44
    float m_afDamageGivenModifier[GAMEOPTIONS_NUM_DIFFICULTIES];    // +64
    float m_afMinigameDamageModifier[GAMEOPTIONS_NUM_DIFFICULTIES]; // +84
    char* m_asButtonImages[GAMEOPTIONS_NUM_BUTTONS];                // +104
    unsigned int m_nSoundFXVolume;          // +144
    unsigned int m_nMusicVolume;            // +148
    unsigned int m_nMovieVolume;            // +152
    unsigned int m_nVoiceVolume;            // +156
    int m_nReserved160;                     // +160, not named yet
    int m_nReserved164;                     // +164, not named yet
    int m_nReserved168;                     // +168, not named yet
    float m_fGamma;                         // +172
    unsigned int m_nCombatDifficulty;       // +176
    unsigned int GetCombatDifficulty() const { return m_nCombatDifficulty; }
    unsigned int m_nIncDifficulty;          // +180
    unsigned int m_nMinigameDifficulty;     // +184
    int m_nReserved188;                     // +188, not named yet
    int m_nReserved192;                     // +192, not named yet
    int m_nSubtitles;                       // +196
    int m_nReserved200;                     // +200, not named yet
    BOOL m_bRumble;                          // +204
    int m_nMiniMapMode;                     // +208
    BOOL m_bGore;                            // +212
    BOOL m_bHideStats;                       // +216
    int m_nReserved220;                     // +220, not named yet
    int m_nReserved224;                     // +224, not named yet
    int m_nReserved228;                     // +228, not named yet
    int m_anButtonActions1[GAMEOPTIONS_NUM_BUTTONS];    // +232
    int m_anButtonActions0[GAMEOPTIONS_NUM_BUTTONS];    // +272
    int m_anActionButtons1[GAMEOPTIONS_NUM_ACTIONS];    // +312
    int m_anActionButtons0[GAMEOPTIONS_NUM_BUTTONS];    // +344
    int m_nCombatControlScheme;             // +384
    int m_nExploreControlScheme;            // +388
    int m_nReserved392;                     // +392, not named yet
    int m_nShellChapter;                    // +396
    BOOL m_bSaveGameSortAscending;           // +400
    unsigned int m_nMGStatus;               // +404
    int m_anMGSpecial[GAMEOPTIONS_NUM_MG_SPECIALS];         // +408
    int m_anMGUnlocked[GAMEOPTIONS_NUM_MG_WEAPONS];         // +420
    int m_anMGHighScore[GAMEOPTIONS_NUM_MG_HIGHSCORES];     // +460
    int m_nReserved540;                     // +540, not named yet
};

// The two sets of actions a button can be given
#define GAMEOPTIONS_TYPE_EXPLORE            0
#define GAMEOPTIONS_TYPE_COMBAT             1

// the actions outside combat
#define GAMEOPTIONS_EXPLORE_EXPLORE     0
#define GAMEOPTIONS_EXPLORE_CHI_HEAL    1
#define GAMEOPTIONS_EXPLORE_STAND_STILL 2
#define GAMEOPTIONS_EXPLORE_HEAD_CAM 3
#define GAMEOPTIONS_EXPLORE_COMBAT   4
#define GAMEOPTIONS_EXPLORE_TARGET_LEFT 5
#define GAMEOPTIONS_EXPLORE_TARGET_RIGHT 6
#define GAMEOPTIONS_EXPLORE_FOCUS       7
#define GAMEOPTIONS_EXPLORE_KICK    8
#define GAMEOPTIONS_EXPLORE_PAUSE       9

// the actions in combat
#define GAMEOPTIONS_COMBAT_ATTACK       0
#define GAMEOPTIONS_COMBAT_STRONG_ATTACK 1
#define GAMEOPTIONS_COMBAT_BLOCK        2
#define GAMEOPTIONS_COMBAT_CHI_HEAL     3
#define GAMEOPTIONS_COMBAT_CHI_STRIKE   4
#define GAMEOPTIONS_COMBAT_FOCUS        5
#define GAMEOPTIONS_COMBAT_TARGET_RIGHT 6
#define GAMEOPTIONS_COMBAT_TARGET_LEFT  7

#endif

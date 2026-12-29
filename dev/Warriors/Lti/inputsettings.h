#ifndef _INPUTSETTINGS_H_
#define _INPUTSETTINGS_H_

///////////////////////////////////////////////////////////////////////////////
//  inputsettings.h
//
//  The key, mouse and joystick settings of the PC build, their options and
//  the state of the devices they are read from (12960 bytes).
///////////////////////////////////////////////////////////////////////////////

#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif
#include <dinput.h>

#define INPUT_OPTION_INVERT_MOUSE_Y         0
#define INPUT_OPTION_MOUSE_SENSITIVITY      1
#define INPUT_OPTION_CONTROLLER_SENSITIVITY 2
#define INPUT_OPTION_EVADE_METHOD           3
#define INPUT_OPTION_CAMERA_DELAY           4
#define NUM_INPUT_OPTIONS                   7

#define EVADE_METHOD_DOUBLE_TAP             0
#define EVADE_METHOD_BLOCK_BUTTON           1
#define EVADE_METHOD_BOTH                   2

#define INPUT_OPTION_FREE_LOOK              5

// The actions a key can have
#define KEYACTION_MOVE_UP                   0
#define KEYACTION_MOVE_DOWN                 1
#define KEYACTION_MOVE_LEFT                 2
#define KEYACTION_MOVE_RIGHT                3
#define KEYACTION_ATTACK                    4
#define KEYACTION_BLOCK                     5
#define KEYACTION_STRONG_ATTACK             6
#define KEYACTION_FOCUS                     7
#define KEYACTION_CHI_STRIKE                8
#define KEYACTION_CHI_HEAL                  9
#define KEYACTION_TARGET_LEFT               10
#define KEYACTION_TARGET_RIGHT              11
#define KEYACTION_COMBAT_PAUSE              12
#define KEYACTION_MENU                      13
#define KEYACTION_NO_TARGET                 14
#define KEYACTION_LOOK_UP                   15
#define KEYACTION_LOOK_DOWN                 16
#define KEYACTION_FIGHT_STYLE_1             17
#define KEYACTION_FIGHT_STYLE_2             18
#define KEYACTION_FIGHT_STYLE_3             19
#define KEYACTION_FIGHT_STYLE_4             20
#define KEYACTION_FIGHT_STYLE_5             21
#define KEYACTION_FIGHT_STYLE_6             22
#define KEYACTION_FIGHT_STYLE_7             23
#define KEYACTION_FIGHT_STYLE_8             24
#define KEYACTION_FIGHT_STYLE_9             25
#define KEYACTION_FIGHT_STYLE_10            26
#define KEYACTION_QUICK_1                   27
#define KEYACTION_QUICK_2                   28
#define KEYACTION_SCREENSHOT                29
#define KEYACTION_SHORTCUT_1                30
#define KEYACTION_SHORTCUT_2                31
#define KEYACTION_SHORTCUT_3                32
#define KEYACTION_SHORTCUT_4                33
#define KEYACTION_SHORTCUT_5                34
#define KEYACTION_FREE_LOOK                 35

// The actions a control of the joystick can have
#define JOYACTION_MOVE_X                    0
#define JOYACTION_MOVE_Y                    1
#define JOYACTION_LOOK_X                    2
#define JOYACTION_LOOK_Y                    3
#define JOYACTION_MENU                      4
#define JOYACTION_COMBAT_PAUSE              5
#define JOYACTION_FIGHT_STYLE_1             6
#define JOYACTION_FIGHT_STYLE_2             7
#define JOYACTION_FIGHT_STYLE_3             8
#define JOYACTION_FIGHT_STYLE_4             9
#define JOYACTION_ATTACK                    10
#define JOYACTION_BLOCK                     11
#define JOYACTION_STRONG_ATTACK             12
#define JOYACTION_FOCUS                     13
#define JOYACTION_CHI_STRIKE                14
#define JOYACTION_CHI_HEAL                  15
#define JOYACTION_TARGET_LEFT               16
#define JOYACTION_TARGET_RIGHT              17
#define JOYACTION_NO_TARGET                 18
#define JOYACTION_FREE_LOOK                 19

#define KEY_MOUSE_LEFT                      256
#define KEY_MOUSE_RIGHT                     257
#define KEY_MOUSE_MIDDLE                    258

#define NUM_KEYS                            266
#define NUM_KEY_ACTIONS                     36
#define NUM_KEY_SETTINGS                    3
#define NUM_JOYSTICKS                       16
#define NUM_JOYSTICK_ACTIONS                20
#define NUM_JOYSTICK_SETTINGS               44
#define NUM_BUTTON_NAMES                    21

#define INPUT_DEVICE_KEYBOARD_MOUSE         0
#define INPUT_DEVICE_JOYSTICK               1

struct InputOptionInfo
{
    unsigned int m_nStrRef;
    int m_nDefault;
    int m_nMin;
    int m_nMax;
};

struct JoystickInfo
{
    char m_szName[260];
    int m_anSettings[NUM_JOYSTICK_ACTIONS];
};

extern const InputOptionInfo g_aInputOptions[NUM_INPUT_OPTIONS];
extern const JoystickInfo g_aJoysticks[NUM_JOYSTICKS];
extern int nWhichController;
extern bool bIs360Controller;
extern int STR_to_DIJ[NUM_JOYSTICK_SETTINGS];

class InputSettings
{
public:
    InputSettings();
    InputSettings(const InputSettings& cSettings);
    ~InputSettings();

    void CopyOptions(InputSettings* pSettings);
    int GetDIJtoSTR(int nOffset);
    int GetKeySetting(int nAction, int nSetting);
    int GetDefaultKeySetting(int nAction, int nSetting);
    int GetMouseSetting(int nKey, int nSetting);
    const char* GetKeySettingName(int nAction, int nSetting, char* szName);
    char* GetKeyName(int nKey, char* szName);
    void GetActionName(int nAction, char* szName);
    const char* GetJoystickSettingName(int nAction);
    const char* GetJoystickActionName(int nAction);
    int GetDefaultJoystickSetting(int nAction);
    void UpdateJoyState(DIJOYSTATE* pState);
    int GetJoystickSetting(int nAction);
    void UpdateKeyState(unsigned char* pState);
    void UpdateMouseState(DIMOUSESTATE* pState);
    int GetLastUsedDevice();
    int GetEvadeMethod() { return m_anOptions[INPUT_OPTION_EVADE_METHOD]; }
    int GetKeyState(int nAction);
    void RestoreDefaultOptions();
    int StrToStrRef(const char* szName);
    void SaveJoystick();
    void Save();
    void Load();
    void LoadJoystick(char* szJoystick);
    void CopyKeyConfig(InputSettings*);
    int GetDefaultMouseSetting(int, int);
    int GetDefaultSafeKeySetting(int, int);
    int GetSafeKeySetting(int, int);

    int GetKeyStatus(int nKey)
    {
        if (nKey <= 0 || nKey > 255)
            return 0;
        if (m_anKeyState[nKey] & 0x80)
            return (m_anLastKeyState[nKey] & 0x80) ? 2 : 1;
        return (m_anLastKeyState[nKey] & 0x80) ? -1 : 0;
    }

    int m_anKeys[NUM_KEY_ACTIONS][NUM_KEY_SETTINGS];    // +0
    int m_anOptions[NUM_INPUT_OPTIONS];     // +432
    BOOL m_bJoystickLoaded;                  // +460
    char m_szJoystick[260];                 // +464
    int m_anJoystick[NUM_JOYSTICK_ACTIONS]; // +724
    int m_nLastDevice;                      // +804, INPUT_DEVICE_*
    unsigned char m_anKeyState[256];        // +808
    unsigned char m_anLastKeyState[256];    // +1064
    DIMOUSESTATE m_cMouseState;             // +1320
    DIMOUSESTATE m_cLastMouseState;         // +1336
    DIJOYSTATE m_cJoyState;                 // +1352
    DIJOYSTATE m_cLastJoyState;             // +1432
    BOOL m_bMouseUpdated;                    // +1512
    BOOL m_bJoystickUpdated;                 // +1516
    char m_aszButtonNames[NUM_JOYSTICK_SETTINGS][260];  // +1520
};

#endif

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
extern int g_nJoystick;
extern bool g_bSharedTriggers;
extern int g_anJoystickOffsets[NUM_JOYSTICK_SETTINGS];

class InputSettings
{
public:
    InputSettings(); ~InputSettings();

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
    void UpdateJoyState(DIJOYSTATE* pState); int GetJoystickSetting(int nAction); void UpdateKeyState(unsigned char* pState);
    void UpdateMouseState(DIMOUSESTATE* pState);
    int GetLastUsedDevice();
    int GetKeyState(int nAction);
    void RestoreDefaultOptions();
    int StrToStrRef(const char* szName);
    void SaveJoystick();
    void Save();
    void Load();
    void LoadJoystick(char* szJoystick);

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
    int m_bJoystickLoaded;                  // +460
    char m_szJoystick[260];                 // +464
    int m_anJoystick[NUM_JOYSTICK_ACTIONS]; // +724
    int m_nLastDevice;                      // +804, INPUT_DEVICE_*
    unsigned char m_anKeyState[256];        // +808
    unsigned char m_anLastKeyState[256];    // +1064
    DIMOUSESTATE m_cMouseState;             // +1320
    DIMOUSESTATE m_cLastMouseState;         // +1336
    DIJOYSTATE m_cJoyState;                 // +1352
    DIJOYSTATE m_cLastJoyState;             // +1432
    int m_bMouseUpdated;                    // +1512
    int m_bJoystickUpdated;                 // +1516
    char m_aszButtonNames[NUM_JOYSTICK_SETTINGS][260];  // +1520
};

#endif

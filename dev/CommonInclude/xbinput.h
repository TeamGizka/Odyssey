#ifndef _XBINPUT_H_
#define _XBINPUT_H_

#include <math.h>
#include "../Warriors/Lti/inputsettings.h"
#include "../exoinput/inputclass.h"

#define NUM_GAMEPADS                    4
#define NUM_PLAYERS                     2

// The numbers of actions in the input classes
#define NUM_GUI_ACTIONS                 29
#define NUM_PC_ACTIONS                  41
#define NUM_COMBAT_ACTIONS              43
#define NUM_MINIGAME_ACTIONS            13
#define NUM_MOVIE_ACTIONS               3
#define NUM_PLACEABLE_ACTIONS           6

#define GUIACTION_SELECT                5
#define GUIACTION_START                 9
#define GUIACTION_GAMEPAD               17  // the gamepad that selected

#define THUMB_THRESHOLD                 20480   // from here on a stick counts as pushed

#define INPUT_TAP_TIME                  250     // the longest press that is a tap, in milliseconds
#define THUMB_SCALE                     32768.0f
#define MOUSE_SCALE                     0.02475f
#define TRIGGER_SCALE                   0.0039215689f   // 1 / 255
#define TRIGGER_THRESHOLD               160
#define BUTTON_THRESHOLD                40

#define RUMBLE_LEFT_MOTOR               1
#define RUMBLE_RIGHT_MOTOR              2

// The state of the keyboard and the mouse read this frame
extern unsigned char* g_KeyState;
extern DIMOUSESTATE* g_MouseState;
extern DIJOYSTATE* g_JoyState;
extern int g_MouseWheelGranularity;
extern bool g_bMousePresent;
extern bool bIs360Controller;

///////////////////////////////////////////////////////////////////////////////
//  The state of a gamepad, as on the console with the keys of the PC build
///////////////////////////////////////////////////////////////////////////////

// The bits of the buttons
#define XINPUT_GAMEPAD_DPAD_UP          0x00000001
#define XINPUT_GAMEPAD_DPAD_DOWN        0x00000002
#define XINPUT_GAMEPAD_DPAD_LEFT        0x00000004
#define XINPUT_GAMEPAD_DPAD_RIGHT       0x00000008
#define XINPUT_GAMEPAD_START            0x00000010
#define XINPUT_GAMEPAD_BACK             0x00000020
#define XINPUT_GAMEPAD_LEFT_THUMB       0x00000040
#define XINPUT_GAMEPAD_RIGHT_THUMB      0x00000080
#define XINPUT_GAMEPAD_QUICK_1          0x00000100
#define XINPUT_GAMEPAD_QUICK_2          0x00000200
#define XINPUT_GAMEPAD_QUICK_3          0x00000400
#define XINPUT_GAMEPAD_QUICK_4          0x00000800
#define XINPUT_GAMEPAD_MOUSE_LEFT       0x00001000
#define XINPUT_GAMEPAD_MOUSE_MIDDLE     0x00002000
#define XINPUT_GAMEPAD_MOUSE_RIGHT      0x00004000
#define XINPUT_GAMEPAD_KEY_1            0x00008000
#define XINPUT_GAMEPAD_KEY_2            0x00010000
#define XINPUT_GAMEPAD_KEY_3            0x00020000
#define XINPUT_GAMEPAD_KEY_4            0x00040000
#define XINPUT_GAMEPAD_KEY_5            0x00080000
#define XINPUT_GAMEPAD_KEY_6            0x00100000
#define XINPUT_GAMEPAD_KEY_7            0x00200000
#define XINPUT_GAMEPAD_KEY_8            0x00400000
#define XINPUT_GAMEPAD_KEY_9            0x00800000
#define XINPUT_GAMEPAD_KEY_10           0x01000000
#define XINPUT_GAMEPAD_KEY_11           0x02000000
#define XINPUT_GAMEPAD_KEY_12           0x04000000
#define XINPUT_GAMEPAD_KEY_13           0x08000000
#define XINPUT_GAMEPAD_KEY_14           0x10000000
#define XINPUT_GAMEPAD_KEY_15           0x20000000

struct _XINPUT_GAMEPAD
{
    DWORD wButtons;                         // +0, a bit for each button and quick key
    BYTE bAnalogButtons[8];                 // +4
    SHORT sThumbLX;                         // +12
    SHORT sThumbLY;                         // +14
    SHORT sThumbRX;                         // +16
    SHORT sThumbRY;                         // +18
    SHORT sMouseWheel;                      // +20
};

struct _XINPUT_STATE
{
    DWORD dwPacketNumber;                   // +0
    _XINPUT_GAMEPAD Gamepad;                // +4
};

///////////////////////////////////////////////////////////////////////////////
//  CXbGamepad
//
//  One gamepad, and the keyboard, the mouse and the joystick that stand in
//  for it (13224 bytes).
///////////////////////////////////////////////////////////////////////////////

class CXbGamepad
{
public:
    void Init();
    int GetState(int nPort, bool bGUI);
    void SetRumble(unsigned char nMotor, float fMagnitude, unsigned long nDuration);
    void DoRumble();
    void StopRumble();
    void Calibrate();

    _XINPUT_STATE m_cState;                 // +0
    _XINPUT_STATE m_cLastState;             // +28
    unsigned char m_pReserved56[32];        // +56, not named yet
    InputSettings m_cInputSettings;         // +88
    IDirectInputDevice8* m_pKeyboard;       // +13048, NULL while the port is empty
    unsigned char* m_pKeyState;             // +13052
    IDirectInputDevice8* m_pMouse;          // +13056
    DIMOUSESTATE* m_pMouseState;            // +13060
    IDirectInputDevice8* m_pJoystick;       // +13064
    DIJOYSTATE* m_pJoyState;                // +13068
    unsigned char m_pReserved13072[48];     // +13072, not named yet
    float m_fDeadZoneLX;                    // +13120
    float m_fDeadZoneLY;                    // +13124
    float m_fDeadZoneRX;                    // +13128
    float m_fDeadZoneRY;                    // +13132
    unsigned char m_pReserved13136[72];     // +13136, not named yet
    unsigned long m_nLeftDuration;          // +13208, how long the motors run
    unsigned long m_nRightDuration;         // +13212
    unsigned long m_nLeftStartTime;         // +13216
    unsigned long m_nRightStartTime;        // +13220
};

///////////////////////////////////////////////////////////////////////////////
//  CXbInput
//
//  The input devices of the game and what their controls do (60076 bytes).
///////////////////////////////////////////////////////////////////////////////

class CXbInput
{
public:
    CXbInput();
    ~CXbInput();

    int OpenGamepad(int nPort);
    void CloseGamepad(int nPort)
    {
        m_aGamepads[nPort].Init();
        m_nNumGamepads--;
        m_nOpenGamepads ^= 1 << nPort;
    }
    void SetActiveGamepad(int nGamepad, int nPlayer);
    int GetActiveGamepad(int nPlayer) { return m_anActiveGamepads[nPlayer]; }  // name inferred: the getter beside SetActiveGamepad
    int UpdateGamepads();
    unsigned char GetControllerType(int nGamepad);
    int SetRumble(unsigned char nMotor, float fMagnitude, unsigned long nDuration, int nGamepad);

    const CActionTrigger* GetGUIInput(int nPort);
    CActionTrigger* GetMovieInput();
    CActionTrigger* GetPCInput();
    CActionTrigger* GetCombatInput();
    const CActionTrigger** GetMinigameInput();
    const CActionTrigger* GetPlaceableInput();
    CActionTrigger* GetInputDefault(CActionTrigger* pActions, int* pnActions, int* pnModes, int nNumActions, int nPlayer);
    void SetAction(CActionTrigger* pAction, int nPort, int nControl, int nMode);

    int GetRawValue(_XINPUT_GAMEPAD* pGamepad, int nControl);
    int GetMappedAction(int, int);
    int GetMappedControl(int, int);
    BOOL GetXBLInputState(int, _XINPUT_STATE*);
    BOOL HasMUs(int);
    BOOL IsApproved(unsigned char);
    void MapControl(int, int, int, int);

    // The last direction and the present one in one value.
    // PC 0x006660A0
    int GetTransition(int nLastValue, int nValue)
    {
        switch (nLastValue)
        {
            case -1:
                switch (nValue)
                {
                    case -1: return -3;
                    case 0: return -2;
                    default: return nValue == 1 ? 4 : 0;
                }
            case 0:
                switch (nValue)
                {
                    case -1: return -1;
                    case 0: break;
                    default: return nValue == 1;
                }
                break;
            case 1:
                switch (nValue)
                {
                    case -1: return 5;
                    case 0: return 2;
                    default: return nValue == 1 ? 3 : 0;
                }
        }
        return 0;
    }

    // PC 0x00666130
    int GetThumbDirection(int nValue)
    {
        if (nValue < -THUMB_THRESHOLD)
            return -1;
        if (nValue > THUMB_THRESHOLD)
            return 1;
        return 0;
    }

    // PC 0x00666150
    int GetDPadDirection(int nControl, int nValue, _XINPUT_GAMEPAD* pGamepad)
    {
        int nSign;
        int nOpposite;
        switch (nControl)
        {
            case CONTROL_DPAD_UP:
                nOpposite = CONTROL_DPAD_DOWN;
                nSign = 1;
                break;
            case CONTROL_DPAD_DOWN:
                nOpposite = CONTROL_DPAD_UP;
                nSign = -1;
                break;
            case CONTROL_DPAD_LEFT:
                nOpposite = CONTROL_DPAD_RIGHT;
                nSign = -1;
                break;
            case CONTROL_DPAD_RIGHT:
                nOpposite = CONTROL_DPAD_LEFT;
                nSign = 1;
                break;
            default:
                nSign = 0;
                nOpposite = -1;
                break;
        }
        int nDirection;
        if (nValue == 0)
            nDirection = -(GetRawValue(pGamepad, nOpposite) * nSign);
        else
            nDirection = nSign * nValue;
        return nDirection;
    }

    // PC 0x006661D0
    float ApplyDeadZone(int nPort, int nControl, float fValue)
    {
        float fDeadZone;
        float fSize = (float)fabs(fValue);
        switch (nControl)
        {
            case CONTROL_THUMB_LX:
                fDeadZone = m_aGamepads[nPort].m_fDeadZoneLX;
                break;
            case CONTROL_THUMB_LY:
                fDeadZone = m_aGamepads[nPort].m_fDeadZoneLY;
                break;
            case CONTROL_THUMB_RX:
                fDeadZone = m_aGamepads[nPort].m_fDeadZoneRX;
                break;
            case CONTROL_THUMB_RY:
                fDeadZone = m_aGamepads[nPort].m_fDeadZoneRY;
                break;
            default:
                fDeadZone = 1.0f;
                break;
        }
        if (fSize > fDeadZone)
        {
            fSize = (fSize - fDeadZone) / (1.0f - fDeadZone);
            if (fValue < 0.0f)
                return -fSize;
            return fSize;
        }
        return 0.0f;
    }
    BOOL GetKeyDown(int nKey) { return m_aKeyState[nKey] & 0x80; }
    BOOL GetKeyPressed(int nKey) { return GetKeyDown(nKey) && !(m_aLastKeyState[nKey] & 0x80); }
    unsigned char m_aKeyState[256];         // +0
    unsigned char m_aLastKeyState[256];     // +256
    DIMOUSESTATE m_cLastMouseState;         // +512
    DIMOUSESTATE m_cMouseState;             // +528
    DIDEVICEINSTANCE m_cJoystickInfo;       // +544
    IDirectInputEffect* m_pEffect;          // +1124, the rumble of a joystick
    int m_nReserved1128;                    // +1128, not named yet
    DIJOYSTATE m_cJoyState;                 // +1132
    int m_nNumJoysticks;                    // +1212
    IDirectInput8* m_pDirectInput;          // +1216
    IDirectInputDevice8* m_pKeyboard;       // +1220
    IDirectInputDevice8* m_pMouse;          // +1224
    IDirectInputDevice8* m_pJoystick;       // +1228
    CXbGamepad m_aGamepads[NUM_GAMEPADS];   // +1232
    int m_anActiveGamepads[NUM_PLAYERS];    // +54128, or -1
    int m_nReserved54136;                   // +54136, not named yet
    int m_nNumGamepads;                     // +54140
    unsigned long m_nOpenGamepads;          // +54144, a bit for each port
    int m_nLastGamepad;                     // +54148, that selected in the menus
    CInputClass<NUM_GUI_ACTIONS> m_cGUIInput;               // +54152
    CInputClass<NUM_PC_ACTIONS> m_cPCInput;                 // +55320
    CInputClass<NUM_COMBAT_ACTIONS> m_cCombatInput;         // +56824
    CInputClass<NUM_MINIGAME_ACTIONS> m_cMinigameInput;     // +58384
    CInputClass<NUM_MOVIE_ACTIONS> m_cMovieInput;           // +59104
    CInputClass<NUM_PLACEABLE_ACTIONS> m_cPlaceableInput;   // +59544
    int m_nNumFrames;                       // +60068, since an action was last set
    float m_fIdleTime;                      // +60072, the seconds of those frames
};

// The numbers of the actions, as CAppBase::SetEventDescriptions maps them

// of the menus
#define GUIACTION_MOUSE_LEFT            0
#define GUIACTION_MOUSE_MIDDLE          1
#define GUIACTION_MOUSE_RIGHT           2
#define GUIACTION_WHEEL_UP              3
#define GUIACTION_WHEEL_DOWN            4
#define GUIACTION_BACK                  6
#define GUIACTION_CANCEL                7
#define GUIACTION_BLACK                 8
#define GUIACTION_WHITE                 10
#define GUIACTION_X                     11
#define GUIACTION_Y                     12
#define GUIACTION_LSTICK_X              15
#define GUIACTION_RSTICK_X              16
#define GUIACTION_LTRIGGER              20
#define GUIACTION_RTRIGGER              24
#define GUIACTION_LSTICK_Y              27
#define GUIACTION_RSTICK_Y              28

// of the player outside combat
#define PCACTION_EXPLORE                0
#define PCACTION_LOOK_X                 2
#define PCACTION_LOOK_Y                 3
#define PCACTION_FREE_LOOK              6
#define PCACTION_CHI_HEAL               7
#define PCACTION_MOVE_Y                 10
#define PCACTION_RESET_CAMERA           11
#define PCACTION_STAND_STILL            13
#define PCACTION_TARGET_RIGHT           14
#define PCACTION_TARGET_LEFT            15
#define PCACTION_MENU                   16
#define PCACTION_MOVE_X                 17
#define PCACTION_FOCUS                  18
#define PCACTION_PAUSE                  19
#define PCACTION_STYLE_DOWN             20
#define PCACTION_STYLE_LEFT             21
#define PCACTION_STYLE_RIGHT            22
#define PCACTION_STYLE_UP               23
#define PCACTION_FIGHT_STYLE_1          24
#define PCACTION_FIGHT_STYLE_2          25
#define PCACTION_FIGHT_STYLE_3          26
#define PCACTION_FIGHT_STYLE_4          27
#define PCACTION_FIGHT_STYLE_5          28
#define PCACTION_FIGHT_STYLE_6          29
#define PCACTION_FIGHT_STYLE_7          30
#define PCACTION_FIGHT_STYLE_8          31
#define PCACTION_FIGHT_STYLE_9          32
#define PCACTION_FIGHT_STYLE_10         33
#define PCACTION_QUICK_1                34
#define PCACTION_AMULET                 35
#define PCACTION_HENCHMEN               36
#define PCACTION_JOURNAL                37
#define PCACTION_MINI_MAP               38
#define PCACTION_QUICK_LOAD             39
#define PCACTION_QUICK_SAVE             40

// of the player in combat
#define COMBATACTION_BLOCK              0
#define COMBATACTION_LOOK_Y             1
#define COMBATACTION_LOOK_X             2
#define COMBATACTION_CHI_STRIKE         3
#define COMBATACTION_FOCUS              11
#define COMBATACTION_CHI_HEAL           13
#define COMBATACTION_STRONG_ATTACK      14
#define COMBATACTION_MOVE_Y             15
#define COMBATACTION_PAUSE              16
#define COMBATACTION_ATTACK             17
#define COMBATACTION_MENU               18
#define COMBATACTION_MOVE_X             19
#define COMBATACTION_STYLE_DOWN         20
#define COMBATACTION_STYLE_LEFT         21
#define COMBATACTION_STYLE_RIGHT        23
#define COMBATACTION_STYLE_UP           24
#define COMBATACTION_TARGET_RIGHT       25
#define COMBATACTION_TARGET_LEFT        26
#define COMBATACTION_FIGHT_STYLE_1      28
#define COMBATACTION_FIGHT_STYLE_2      29
#define COMBATACTION_FIGHT_STYLE_3      30
#define COMBATACTION_FIGHT_STYLE_4      31
#define COMBATACTION_FIGHT_STYLE_5      32
#define COMBATACTION_FIGHT_STYLE_6      33
#define COMBATACTION_FIGHT_STYLE_7      34
#define COMBATACTION_FIGHT_STYLE_8      35
#define COMBATACTION_FIGHT_STYLE_9      36
#define COMBATACTION_FIGHT_STYLE_10     37
#define COMBATACTION_QUICK_LOAD         41

// of a movie
#define MOVIEACTION_START               0
#define MOVIEACTION_SKIP                1

// of a placeable that takes the input
#define PLACEABLEACTION_EXIT            0
#define PLACEABLEACTION_MOVE_X          1
#define PLACEABLEACTION_MOVE_Y          2
#define PLACEABLEACTION_PAUSE           3
#define PLACEABLEACTION_LOOK_X          4
#define PLACEABLEACTION_LOOK_Y          5

#endif

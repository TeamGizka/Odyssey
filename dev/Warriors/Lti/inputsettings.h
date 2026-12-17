#ifndef _INPUTSETTINGS_H_
#define _INPUTSETTINGS_H_

///////////////////////////////////////////////////////////////////////////////
//  inputsettings.h
//
//  The key, mouse and joystick settings of the PC build and their options
//  (12960 bytes): the declaration the options panels need.
///////////////////////////////////////////////////////////////////////////////

#define INPUT_OPTION_INVERT_MOUSE_Y         0
#define INPUT_OPTION_MOUSE_SENSITIVITY      1
#define INPUT_OPTION_CONTROLLER_SENSITIVITY 2
#define INPUT_OPTION_EVADE_METHOD           3
#define INPUT_OPTION_CAMERA_DELAY           4
#define NUM_INPUT_OPTIONS                   7

#define EVADE_METHOD_DOUBLE_TAP             0
#define EVADE_METHOD_BLOCK_BUTTON           1
#define EVADE_METHOD_BOTH                   2

struct InputOptionInfo
{
    unsigned int m_nStrRef;
    int m_nDefault;
    int m_nMin;
    int m_nMax;
};

extern const InputOptionInfo g_aInputOptions[NUM_INPUT_OPTIONS];

class InputSettings
{
public:
    InputSettings();

    void CopyOptions(InputSettings* pSettings);
    void RestoreDefaultOptions();
    void Save();

    unsigned char m_pReserved0[432];        // +0, not named yet
    int m_anOptions[NUM_INPUT_OPTIONS];     // +432
    unsigned char m_pReserved460[12500];    // +460, not named yet
};

#endif

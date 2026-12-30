///////////////////////////////////////////////////////////////////////////////
//  xbinput.cpp
//  The input devices of the game.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "exobase.h"
#include "xbinput.h"
#include "../Math3D/math3d.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/cgameoptions.h"
#include "../Warriors/cinputtypemanager.h"

BOOL CALLBACK cbCtrlAxisSetup(LPCDIDEVICEOBJECTINSTANCE pObject, LPVOID pContext);

extern HWND g_hWnd;
extern int WindowActive;
extern float FPS;
extern bool g_PrevJadeTimeout;

#define RELEASE_DEVICE(p)               if (p) { (p)->Unacquire(); (p)->Release(); (p) = NULL; }

int g_MouseWheelGranularity = 1;
BOOL bFirstTime = TRUE;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00666850
BOOL CALLBACK cbCtrlEnum(LPCDIDEVICEINSTANCE pInstance, LPVOID pContext)
{
    CXbInput* pInput = (CXbInput*)pContext;
    memcpy(&pInput->m_cJoystickInfo, pInstance, sizeof(DIDEVICEINSTANCE));
    pInput->m_nNumJoysticks = 1;
    pInput->m_pDirectInput->CreateDevice(pInput->m_cJoystickInfo.guidInstance, &pInput->m_pJoystick, NULL);
    pInput->m_pJoystick->SetDataFormat(&c_dfDIJoystick);
    pInput->m_pJoystick->EnumObjects(cbCtrlAxisSetup, pInput->m_pJoystick, DIDFT_AXIS);
    return DIENUM_STOP;
}

// PC 0x00665B10
bool CreateForceFeedBack(IDirectInputDevice8* pDevice, CXbInput* pInput)
{
    DWORD anAxes[2] = { DIJOFS_X, DIJOFS_Y };
    LONG anDirections[2] = { 0, 0 };
    DICONSTANTFORCE cForce = { DI_FFNOMINALMAX };
    IDirectInputEffect* pEffect = NULL;
    DIEFFECT cEffect;

    cEffect.dwSize = sizeof(DIEFFECT);
    cEffect.dwFlags = DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS;
    cEffect.dwDuration = INFINITE;
    cEffect.dwSamplePeriod = 0;
    cEffect.dwGain = DI_FFNOMINALMAX;
    cEffect.dwTriggerButton = DIEB_NOTRIGGER;
    cEffect.dwTriggerRepeatInterval = 0;
    cEffect.cAxes = 2;
    cEffect.rgdwAxes = anAxes;
    cEffect.rglDirection = anDirections;
    cEffect.lpEnvelope = NULL;
    cEffect.cbTypeSpecificParams = sizeof(DICONSTANTFORCE);
    cEffect.lpvTypeSpecificParams = &cForce;
    cEffect.dwStartDelay = 0;
    if (pDevice->CreateEffect(GUID_ConstantForce, &cEffect, &pEffect, NULL) < 0)
        return false;
    pInput->m_pEffect = pEffect;
    pDevice->SendForceFeedbackCommand(DISFFC_RESET);
    pDevice->SendForceFeedbackCommand(DISFFC_SETACTUATORSON);
    pEffect->Start(1, 0);
    return true;
}

// PC 0x006668B0
BOOL CALLBACK cbCtrlFFEnum(LPCDIDEVICEINSTANCE pInstance, LPVOID pContext)
{
    CXbInput* pInput = (CXbInput*)pContext;
    memcpy(&pInput->m_cJoystickInfo, pInstance, sizeof(DIDEVICEINSTANCE));
    pInput->m_nNumJoysticks = 1;
    pInput->m_pDirectInput->CreateDevice(pInput->m_cJoystickInfo.guidInstance, &pInput->m_pJoystick, NULL);
    pInput->m_pJoystick->SetDataFormat(&c_dfDIJoystick);
    pInput->m_pJoystick->EnumObjects(cbCtrlAxisSetup, pInput->m_pJoystick, DIDFT_AXIS);
    CreateForceFeedBack(pInput->m_pJoystick, pInput);
    return DIENUM_STOP;
}

// PC 0x00665BF0
BOOL CALLBACK cbCtrlAxisSetup(LPCDIDEVICEOBJECTINSTANCE pObject, LPVOID pContext)
{
    IDirectInputDevice8* pDevice = (IDirectInputDevice8*)pContext;
    DIPROPRANGE cRange;
    cRange.diph.dwSize = sizeof(DIPROPRANGE);
    cRange.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    cRange.diph.dwHow = DIPH_BYID;
    cRange.diph.dwObj = pObject->dwType;
    cRange.lMin = -32767;
    cRange.lMax = 32767;
    pDevice->SetProperty(DIPROP_RANGE, &cRange.diph);
    return DIENUM_CONTINUE;
}

// Dead code: not in the PC executable
BOOL CALLBACK EnumDevicesProcCB(LPCDIDEVICEINSTANCE pInstance, LPVOID pContext)
{
    return DIENUM_CONTINUE;
}

void getMouseGranularity(IDirectInputDevice8* pMouse)
{
    DIPROPDWORD cGranularity;
    cGranularity.diph.dwSize = sizeof(DIPROPDWORD);
    cGranularity.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    cGranularity.diph.dwHow = DIPH_BYOFFSET;
    cGranularity.diph.dwObj = DIMOFS_Z;
    if (pMouse->GetProperty(DIPROP_GRANULARITY, &cGranularity.diph) >= 0)
        g_MouseWheelGranularity = cGranularity.dwData;
}

// PC 0x00667200
CXbInput::CXbInput()
{
    DirectInput8Create(GetModuleHandle(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&m_pDirectInput, NULL);
    m_pDirectInput->CreateDevice(GUID_SysKeyboard, &m_pKeyboard, NULL);
    m_pKeyboard->SetDataFormat(&c_dfDIKeyboard);
    memset(m_aKeyState, 0, sizeof(m_aKeyState));
    m_pDirectInput->CreateDevice(GUID_SysMouse, &m_pMouse, NULL);
    m_pMouse->SetDataFormat(&c_dfDIMouse);
    getMouseGranularity(m_pMouse);
    m_nNumEffects = 0;
    m_pEffect = NULL;
    m_nNumJoysticks = 0;
    m_pDirectInput->EnumDevices(DI8DEVCLASS_GAMECTRL, cbCtrlFFEnum, this, DIEDFL_ATTACHEDONLY | DIEDFL_FORCEFEEDBACK);
    if (m_nNumJoysticks == 0)
        m_pDirectInput->EnumDevices(DI8DEVCLASS_GAMECTRL, cbCtrlEnum, this, DIEDFL_ATTACHEDONLY);
    if (m_nNumJoysticks <= 0)
        m_pJoystick = NULL;
    m_nOpenGamepads = 0;
    m_nNumGamepads = 0;
    unsigned long nInserted = 1;
    for (unsigned int i = 0; i < NUM_GAMEPADS; i++)
    {
        m_aGamepads[i].Init();
        if (nInserted & (1 << i))
            OpenGamepad(i);
    }
    m_anActiveGamepads[0] = -1;
    m_anActiveGamepads[1] = -1;
    m_nNumFrames = 0;
    m_fIdleTime = 0.0f;
}

// PC 0x00666920
CXbInput::~CXbInput()
{
    for (int i = 0; i < NUM_GAMEPADS; i++)
    {
        if (m_aGamepads[i].m_pKeyboard)
            CloseGamepad(i);
    }
    RELEASE_DEVICE(m_pKeyboard);
    RELEASE_DEVICE(m_pMouse);
    RELEASE_DEVICE(m_pJoystick);
    if (m_pDirectInput)
    {
        m_pDirectInput->Release();
        m_pDirectInput = NULL;
    }
}

void CXbInput::CloseGamepad(int nPort)
{
    m_aGamepads[nPort].Init();
    m_nNumGamepads--;
    m_nOpenGamepads ^= 1 << nPort;
}

// Dead code: not in the PC executable
void CXbInput::MapControl(int nInputClass, int nControl, int nAction, int nMode)
{
    switch (nInputClass)
    {
        case INPUT_CLASS_COMBAT:
            m_cCombatInput.MapControl(nControl, nAction, nMode);
            break;
        case INPUT_CLASS_GUI:
            m_cGUIInput.MapControl(nControl, nAction, nMode);
            break;
        case INPUT_CLASS_MINIGAME:
            m_cMinigameInput.MapControl(nControl, nAction, nMode);
            break;
        case INPUT_CLASS_MOVIE:
            m_cMovieInput.MapControl(nControl, nAction, nMode);
            break;
        case INPUT_CLASS_PC:
            m_cPCInput.MapControl(nControl, nAction, nMode);
            break;
    }
}

// Dead code: not in the PC executable
int CXbInput::GetMappedControl(int nInputClass, int nAction)
{
    int nControl = -1;
    switch (nInputClass)
    {
        case INPUT_CLASS_COMBAT:
            nControl = m_cCombatInput.GetMappedControl(nAction);
            break;
        case INPUT_CLASS_GUI:
            nControl = m_cGUIInput.GetMappedControl(nAction);
            break;
        case INPUT_CLASS_MINIGAME:
            nControl = m_cMinigameInput.GetMappedControl(nAction);
            break;
        case INPUT_CLASS_MOVIE:
            nControl = m_cMovieInput.GetMappedControl(nAction);
            break;
        case INPUT_CLASS_PC:
            nControl = m_cPCInput.GetMappedControl(nAction);
            break;
        case INPUT_CLASS_PLACE:
            nControl = m_cPlaceableInput.GetMappedControl(nAction);
            break;
    }
    return nControl;
}

// Dead code: not in the PC executable
int CXbInput::GetMappedAction(int nInputClass, int nControl)
{
    int nAction = -1;
    switch (nInputClass)
    {
        case INPUT_CLASS_COMBAT:
            if (nControl >= 0 && nControl < NUM_CONTROLS)
                nAction = m_cCombatInput.m_anActions[nControl];
            break;
        case INPUT_CLASS_GUI:
            if (nControl >= 0 && nControl < NUM_CONTROLS)
                nAction = m_cGUIInput.m_anActions[nControl];
            break;
        case INPUT_CLASS_MINIGAME:
            if (nControl >= 0 && nControl < NUM_CONTROLS)
                nAction = m_cMinigameInput.m_anActions[nControl];
            break;
        case INPUT_CLASS_MOVIE:
            if (nControl >= 0 && nControl < NUM_CONTROLS)
                nAction = m_cMovieInput.m_anActions[nControl];
            break;
        case INPUT_CLASS_PC:
            if (nControl >= 0 && nControl < NUM_CONTROLS)
                nAction = m_cPCInput.m_anActions[nControl];
            break;
        case INPUT_CLASS_PLACE:
            if (nControl >= 0 && nControl < NUM_CONTROLS)
                nAction = m_cPlaceableInput.m_anActions[nControl];
            break;
    }
    return nAction;
}

// PC 0x00665C70
void CXbInput::SetActiveGamepad(int nGamepad, int nPlayer)
{
    m_anActiveGamepads[0] = 0;
}

// PC 0x00667420
const CActionTrigger* CXbInput::GetGUIInput(int nPort)
{
    BOOL bSelected = FALSE;

    memset(m_cGUIInput.GetActions(), 0, sizeof(m_cGUIInput.m_aActions));
    m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState = -1;
    if (nPort == -1)
    {
        for (int i = 0; i < NUM_GAMEPADS; i++)
        {
            if (m_aGamepads[i].m_pKeyboard)
            {
                m_aGamepads[i].GetState(i, true);
                for (int j = 0; j < NUM_CONTROLS; j++)
                {
                    int nAction = m_cGUIInput.m_anActions[j];
                    if (nAction != -1 && m_cGUIInput.GetActions()[nAction].m_nState == 0)
                    {
                        SetAction(&m_cGUIInput.GetActions()[nAction], i, j, m_cGUIInput.m_anModes[j]);
                        if ((nAction == GUIACTION_SELECT || nAction == GUIACTION_START) && m_cGUIInput.GetActions()[nAction].m_nState == 1 && !bSelected)
                        {
                            m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState = i;
                            m_nLastGamepad = i;
                            bSelected = TRUE;
                        }
                    }
                }
            }
        }
    }
    else if (nPort > -1 && nPort < NUM_GAMEPADS)
    {
        if (m_aGamepads[nPort].m_pKeyboard)
        {
            m_aGamepads[nPort].GetState(nPort, true);
            for (int j = 0; j < NUM_CONTROLS; j++)
            {
                int nAction = m_cGUIInput.m_anActions[j];
                if (nAction != -1)
                    SetAction(&m_cGUIInput.GetActions()[nAction], nPort, j, m_cGUIInput.m_anModes[j]);
            }
            m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState = nPort;
        }
        else
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CXbInput::GetGUIInput(): No controller connected to given port");
        }
    }
    else
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CXbInput::GetGUIInput(): Invalid controller port");
    }
    return m_cGUIInput.GetActions();
}

// PC 0x006677D0
CActionTrigger* CXbInput::GetPCInput()
{
    return GetInputDefault(m_cPCInput.GetActions(), m_cPCInput.m_anActions, m_cPCInput.m_anModes, NUM_PC_ACTIONS, 0);
}

// PC 0x006677F0
CActionTrigger* CXbInput::GetCombatInput()
{
    return GetInputDefault(m_cCombatInput.GetActions(), m_cCombatInput.m_anActions, m_cCombatInput.m_anModes, NUM_COMBAT_ACTIONS, 0);
}

// PC 0x00667810
const CActionTrigger** CXbInput::GetMinigameInput()
{
    static const CActionTrigger* rv[NUM_PLAYERS];
    rv[0] = GetInputDefault(m_cMinigameInput.GetActions(), m_cMinigameInput.m_anActions, m_cMinigameInput.m_anModes, NUM_MINIGAME_ACTIONS, 0);
    if (m_cMinigameInput.m_pActionsSec && m_anActiveGamepads[1] != -1)
        rv[1] = GetInputDefault(m_cMinigameInput.m_pActionsSec, m_cMinigameInput.m_anActions, m_cMinigameInput.m_anModes, NUM_MINIGAME_ACTIONS, 1);
    else
        rv[1] = NULL;
    return rv;
}

// PC 0x00667610
CActionTrigger* CXbInput::GetMovieInput()
{
    memset(m_cMovieInput.GetActions(), 0, sizeof(m_cMovieInput.m_aActions));
    for (int i = 0; i < NUM_GAMEPADS; i++)
    {
        if (m_aGamepads[i].m_pKeyboard)
        {
            m_aGamepads[i].GetState(i, false);
            for (int j = 0; j < NUM_CONTROLS; j++)
            {
                int nAction = m_cMovieInput.m_anActions[j];
                if (nAction != -1)
                    SetAction(&m_cMovieInput.GetActions()[nAction], i, j, m_cMovieInput.m_anModes[j]);
            }
        }
    }
    return m_cMovieInput.GetActions();
}

// PC 0x00667880
const CActionTrigger* CXbInput::GetPlaceableInput()
{
    return GetInputDefault(m_cPlaceableInput.GetActions(), m_cPlaceableInput.m_anActions, m_cPlaceableInput.m_anModes, NUM_PLACEABLE_ACTIONS, 0);
}

// PC 0x006676C0
CActionTrigger* CXbInput::GetInputDefault(CActionTrigger* pActions, int* pnActions, int* pnModes, int nNumActions, int nPlayer)
{
    if (bFirstTime)
    {
        memset(pActions, 0, nNumActions * sizeof(CActionTrigger));
        bFirstTime = FALSE;
    }
    else
    {
        for (int i = 0; i < nNumActions; i++)
            pActions[i].m_nState = 0;
    }
    if (m_anActiveGamepads[nPlayer] >= 0 && m_anActiveGamepads[nPlayer] < NUM_GAMEPADS && m_aGamepads[m_anActiveGamepads[nPlayer]].m_pKeyboard)
    {
        m_aGamepads[m_anActiveGamepads[nPlayer]].GetState(m_anActiveGamepads[nPlayer], false);
        for (int i = 0; i < NUM_CONTROLS; i++)
        {
            int nAction = pnActions[i];
            if (nAction != -1)
                SetAction(&pActions[nAction], m_anActiveGamepads[nPlayer], i, pnModes[i]);
        }
    }
    return pActions;
}

// PC 0x00666AA0
void CXbInput::SetAction(CActionTrigger* pAction, int nPort, int nControl, int nMode)
{
    int nValue = GetRawValue(&m_aGamepads[nPort].m_cState.Gamepad, nControl);
    int nLastValue = GetRawValue(&m_aGamepads[nPort].m_cLastState.Gamepad, nControl);

    if (nValue == 0)
    {
        if (nLastValue != 0)
        {
            if (pAction->m_nHoldTime < INPUT_TAP_TIME)
            {
                pAction->m_nReleaseTime = GetTickCount();
                pAction->m_bReleased = TRUE;
                pAction->m_nLastValue = nLastValue;
                if (nControl == CONTROL_THUMB_LX)
                {
                    if (m_aGamepads[0].m_cInputSettings.GetKeyState(2) > 0 && m_aGamepads[0].m_cInputSettings.GetKeyState(3) > 0)
                        pAction->m_bOpposite = TRUE;
                    else
                        pAction->m_bOpposite = FALSE;
                }
                else if (nControl == CONTROL_THUMB_LY)
                {
                    if (m_aGamepads[0].m_cInputSettings.GetKeyState(0) > 0 && m_aGamepads[0].m_cInputSettings.GetKeyState(1) > 0)
                        pAction->m_bOpposite = TRUE;
                    else
                        pAction->m_bOpposite = FALSE;
                }
                else
                    pAction->m_bOpposite = FALSE;
            }
            pAction->m_nHoldTime = 0;
        }
        if (pAction->m_nNumTaps != 0 && GetTickCount() - pAction->m_nReleaseTime > INPUT_TAP_TIME)
            pAction->m_nNumTaps = 0;
    }
    else if (pAction->m_bReleased)
    {
        if ((pAction->m_nLastValue > 0 && nValue > 0) || (pAction->m_nLastValue < 0 && nValue < 0))
        {
            unsigned long nTime = GetTickCount() - pAction->m_nReleaseTime;
            pAction->m_nReleaseTime = 0;
            pAction->m_bReleased = FALSE;
            pAction->m_nHoldTime = 0;
            if (nTime > INPUT_TAP_TIME)
                pAction->m_nNumTaps = 0;
            else
            {
                pAction->m_nNumTaps++;
                if (pAction->m_bOpposite)
                    pAction->m_nLastValue = -nValue;
                else
                    pAction->m_nLastValue = nValue;
            }
        }
        else
        {
            pAction->m_nReleaseTime = 0;
            pAction->m_bReleased = FALSE;
            pAction->m_nHoldTime = 0;
            pAction->m_nNumTaps = 0;
        }
    }
    else
        pAction->m_nHoldTime += (int)(g_pAppBase->GetFrameTime() * 1000.0f);

    switch (nMode)
    {
        case INPUT_MODE_ANALOG:
            if (nControl == CONTROL_THUMB_LX || nControl == CONTROL_THUMB_LY || nControl == CONTROL_THUMB_RX || nControl == CONTROL_THUMB_RY)
            {
                float fSensitivity = (float)m_aGamepads[m_anActiveGamepads[0]].m_cInputSettings.m_anOptions[INPUT_OPTION_MOUSE_SENSITIVITY];
                if (nControl == CONTROL_THUMB_RX)
                {
                    float fSpeed = fSensitivity * 0.5f + 2.5f;
                    fSpeed = fSpeed * fSpeed * MOUSE_SCALE;
                    pAction->m_fValue += fSpeed * g_MouseState->lX;
                }
                else if (nControl == CONTROL_THUMB_RY)
                {
                    float fSpeed = fSensitivity * 0.5f + 2.5f;
                    fSpeed = fSpeed * fSpeed * MOUSE_SCALE;
                    pAction->m_fValue += fSpeed * g_MouseState->lY;
                    if (m_aGamepads[m_anActiveGamepads[0]].m_cInputSettings.m_anOptions[INPUT_OPTION_INVERT_MOUSE_Y])
                        pAction->m_fValue = -pAction->m_fValue;
                }
                if (pAction->m_fValue == 0.0f)
                {
                    if (nControl == CONTROL_THUMB_RX || nControl == CONTROL_THUMB_RY)
                        pAction->m_fValue = ApplyDeadZone(nPort, nControl, nValue / THUMB_SCALE) * (m_aGamepads[m_anActiveGamepads[0]].m_cInputSettings.m_anOptions[INPUT_OPTION_CONTROLLER_SENSITIVITY] * 3);
                    else
                        pAction->m_fValue = ApplyDeadZone(nPort, nControl, nValue / THUMB_SCALE);
                }
            }
            else if (pAction->m_fValue == 0.0f)
            {
                if (nControl == CONTROL_DPAD_LEFT || nControl == CONTROL_DPAD_DOWN)
                    pAction->m_fValue = nValue * -1.0f;
                else if (nControl == CONTROL_DPAD_RIGHT || nControl == CONTROL_DPAD_UP)
                    pAction->m_fValue = (float)nValue;
            }
            break;
        case INPUT_MODE_PRESSED:
            if (nControl == CONTROL_THUMB_LX || nControl == CONTROL_THUMB_LY || nControl == CONTROL_THUMB_RX || nControl == CONTROL_THUMB_RY)
            {
                int nDirection = GetThumbDirection(nValue);
                if (nDirection != GetThumbDirection(nLastValue))
                    pAction->m_nState = nDirection;
            }
            else if (nValue != 0 && nLastValue == 0)
            {
                if (nControl == CONTROL_DPAD_LEFT || nControl == CONTROL_DPAD_DOWN)
                    pAction->m_nState = -1;
                else
                    pAction->m_nState = 1;
            }
            break;
        case INPUT_MODE_TRIGGER:
            if (nValue > 0)
                pAction->m_fValue = nValue * TRIGGER_SCALE;
            break;
        case INPUT_MODE_BUTTON:
            if (nControl == CONTROL_WHEEL_UP || nControl == CONTROL_WHEEL_DOWN)
                pAction->m_nState = nValue;
            else if (nValue != 0 && nLastValue == 0)
                pAction->m_nState = 1;
            else if (nValue == 0 && nLastValue != 0)
                pAction->m_nState = -1;
            break;
        case INPUT_MODE_STATE:
            if (nControl == CONTROL_DPAD_LEFT || nControl == CONTROL_DPAD_RIGHT || nControl == CONTROL_DPAD_UP || nControl == CONTROL_DPAD_DOWN ||
                nControl == CONTROL_KEY_1 || nControl == CONTROL_KEY_2 || nControl == CONTROL_KEY_3 || nControl == CONTROL_KEY_4 || nControl == CONTROL_KEY_5 ||
                nControl == CONTROL_KEY_6 || nControl == CONTROL_KEY_7 || nControl == CONTROL_KEY_8 || nControl == CONTROL_KEY_9 || nControl == CONTROL_KEY_10 ||
                nControl == CONTROL_MOUSE_LEFT || nControl == CONTROL_MOUSE_MIDDLE || nControl == CONTROL_MOUSE_RIGHT || nControl == CONTROL_START || nControl == CONTROL_BACK)
                pAction->m_nState = nValue | (nLastValue << 1);
            else if (nControl == CONTROL_LEFT_TRIGGER || nControl == CONTROL_RIGHT_TRIGGER)
                pAction->m_nState = (nValue > TRIGGER_THRESHOLD) | ((nLastValue > TRIGGER_THRESHOLD) << 1);
            else
                pAction->m_nState = (nValue > BUTTON_THRESHOLD) | ((nLastValue > BUTTON_THRESHOLD) << 1);
            break;
        case INPUT_MODE_TRANSITION:
            if (nControl == CONTROL_THUMB_LX || nControl == CONTROL_THUMB_LY || nControl == CONTROL_THUMB_RX || nControl == CONTROL_THUMB_RY)
            {
                if (pAction->m_nState == 0)
                    pAction->m_nState = GetTransition(GetThumbDirection(nLastValue), GetThumbDirection(nValue));
            }
            else if (pAction->m_nState == 0)
            {
                pAction->m_nState = GetTransition(GetDPadDirection(nControl, nLastValue, &m_aGamepads[nPort].m_cLastState.Gamepad),
                                                  GetDPadDirection(nControl, nValue, &m_aGamepads[nPort].m_cState.Gamepad));
            }
            break;
        default:
            pAction->m_nState = 0;
            break;
    }
    if (pAction->m_nState != 0 && pAction->m_fValue != 0.0f)
    {
        m_nNumFrames = 0;
        CAppBase* pAppBase = g_pAppBase;
        pAppBase->m_nLastInputTime = pAppBase->m_nFadeEndTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        g_PrevJadeTimeout = false;
    }
}

// PC 0x00665C80
int CXbInput::GetRawValue(_XINPUT_GAMEPAD* pGamepad, int nControl)
{
    switch (nControl)
    {
        case CONTROL_DPAD_UP: return (pGamepad->wButtons & XINPUT_GAMEPAD_DPAD_UP) > 0;
        case CONTROL_DPAD_DOWN: return (pGamepad->wButtons & XINPUT_GAMEPAD_DPAD_DOWN) > 0;
        case CONTROL_DPAD_LEFT: return (pGamepad->wButtons & XINPUT_GAMEPAD_DPAD_LEFT) > 0;
        case CONTROL_DPAD_RIGHT: return (pGamepad->wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) > 0;
        case CONTROL_START: return (pGamepad->wButtons & XINPUT_GAMEPAD_START) > 0;
        case CONTROL_BACK: return (pGamepad->wButtons & XINPUT_GAMEPAD_BACK) > 0;
        case CONTROL_LEFT_THUMB: return (pGamepad->wButtons & XINPUT_GAMEPAD_LEFT_THUMB) > 0;
        case CONTROL_RIGHT_THUMB: return (pGamepad->wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) > 0;
        case CONTROL_QUICK_1: return (pGamepad->wButtons & XINPUT_GAMEPAD_QUICK_1) > 0;
        case CONTROL_QUICK_2: return (pGamepad->wButtons & XINPUT_GAMEPAD_QUICK_2) > 0;
        case CONTROL_QUICK_3: return (pGamepad->wButtons & XINPUT_GAMEPAD_QUICK_3) > 0;
        case CONTROL_QUICK_4: return (pGamepad->wButtons & XINPUT_GAMEPAD_QUICK_4) > 0;
        case CONTROL_MOUSE_LEFT: return (pGamepad->wButtons & XINPUT_GAMEPAD_MOUSE_LEFT) > 0;
        case CONTROL_MOUSE_MIDDLE: return (pGamepad->wButtons & XINPUT_GAMEPAD_MOUSE_MIDDLE) > 0;
        case CONTROL_MOUSE_RIGHT: return (pGamepad->wButtons & XINPUT_GAMEPAD_MOUSE_RIGHT) > 0;
        case CONTROL_KEY_1: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_1) > 0;
        case CONTROL_KEY_2: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_2) > 0;
        case CONTROL_KEY_3: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_3) > 0;
        case CONTROL_KEY_4: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_4) > 0;
        case CONTROL_KEY_5: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_5) > 0;
        case CONTROL_KEY_6: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_6) > 0;
        case CONTROL_KEY_7: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_7) > 0;
        case CONTROL_KEY_8: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_8) > 0;
        case CONTROL_KEY_9: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_9) > 0;
        case CONTROL_KEY_10: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_10) > 0;
        case CONTROL_KEY_11: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_11) > 0;
        case CONTROL_KEY_12: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_12) > 0;
        case CONTROL_KEY_13: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_13) > 0;
        case CONTROL_KEY_14: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_14) > 0;
        case CONTROL_KEY_15: return (pGamepad->wButtons & XINPUT_GAMEPAD_KEY_15) > 0;
        case CONTROL_WHEEL_UP:
            if (pGamepad->sMouseWheel > 0)
                return pGamepad->sMouseWheel;
            break;
        case CONTROL_WHEEL_DOWN:
            if (pGamepad->sMouseWheel < 0)
                return pGamepad->sMouseWheel;
            break;
        case CONTROL_A: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_A];
        case CONTROL_B: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_B];
        case CONTROL_X: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_X];
        case CONTROL_Y: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_Y];
        case CONTROL_BLACK: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_BLACK];
        case CONTROL_WHITE: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_WHITE];
        case CONTROL_LEFT_TRIGGER: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER];
        case CONTROL_RIGHT_TRIGGER: return pGamepad->bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER];
        case CONTROL_THUMB_LX: return pGamepad->sThumbLX;
        case CONTROL_THUMB_LY: return pGamepad->sThumbLY;
        case CONTROL_THUMB_RX: return pGamepad->sThumbRX;
        case CONTROL_THUMB_RY: return pGamepad->sThumbRY;
    }
    return 0;
}

// PC 0x006660A0
int CXbInput::GetTransition(int nLastValue, int nValue)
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
inline int CXbInput::GetThumbDirection(int nValue)
{
    if (nValue < -THUMB_THRESHOLD)
        return -1;
    if (nValue > THUMB_THRESHOLD)
        return 1;
    return 0;
}

// PC 0x00666150
int CXbInput::GetDPadDirection(int nControl, int nValue, _XINPUT_GAMEPAD* pGamepad)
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
float CXbInput::ApplyDeadZone(int nPort, int nControl, float fValue)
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

// PC 0x00666290
BOOL CXbInput::OpenGamepad(int nPort)
{
    m_aGamepads[nPort].m_pKeyboard = m_pKeyboard;
    m_aGamepads[nPort].m_pKeyState = m_aKeyState;
    m_aGamepads[nPort].m_pMouse = m_pMouse;
    m_aGamepads[nPort].m_pMouseState = &m_cMouseState;
    if (m_nNumJoysticks > 0)
    {
        m_aGamepads[nPort].m_pJoystick = m_pJoystick;
        m_aGamepads[nPort].m_pJoyState = &m_cJoyState;
        for (int i = 0; i < NUM_JOYSTICK_SETTINGS; i++)
        {
            DIDEVICEOBJECTINSTANCE cObject;
            memset(&cObject, 0, sizeof(cObject));
            cObject.dwSize = sizeof(cObject);
            if (m_pJoystick->GetObjectInfo(&cObject, STR_to_DIJ[i], DIPH_BYOFFSET) >= 0)
                strcpy(m_aGamepads[nPort].m_cInputSettings.m_aszButtonNames[i], cObject.tszName);
            else
                strcpy(m_aGamepads[nPort].m_cInputSettings.m_aszButtonNames[i], "-");
        }
        m_aGamepads[nPort].m_cInputSettings.LoadJoystick(m_cJoystickInfo.tszProductName);
    }
    else
    {
        m_aGamepads[nPort].m_pJoystick = NULL;
        m_aGamepads[nPort].m_pJoyState = NULL;
    }
    m_nOpenGamepads |= 1 << nPort;
    m_aGamepads[nPort].StopRumble();
    m_aGamepads[nPort].GetState(nPort, false);
    m_nNumGamepads++;
    return TRUE;
}

// Reads the devices, and takes them back when the game had lost them.
// PC 0x00666420
BOOL CXbInput::UpdateGamepads()
{
    HRESULT hResult;
    if (FPS == 0.0f)
        FPS = 0.000001f;
    m_fIdleTime = m_nNumFrames++ / FPS;

    memcpy(m_aLastKeyState, m_aKeyState, sizeof(m_aKeyState));
    if (m_pKeyboard)
    {
        m_pKeyboard->Poll();
        memset(m_aKeyState, 0, sizeof(m_aKeyState));
        if (WindowActive)
        {
            hResult = m_pKeyboard->GetDeviceState(sizeof(m_aKeyState), m_aKeyState);
            if ((hResult == DIERR_INPUTLOST || hResult == DIERR_NOTACQUIRED) && g_hWnd)
            {
                m_pKeyboard->SetCooperativeLevel(g_hWnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
                if (m_pKeyboard->Acquire() >= 0)
                {
                    m_pKeyboard->Poll();
                    if (m_pKeyboard->GetDeviceState(sizeof(m_aKeyState), m_aKeyState) < 0)
                        memset(m_aKeyState, 0, sizeof(m_aKeyState));
                }
                else
                    memset(m_aKeyState, 0, sizeof(m_aKeyState));
            }
        }
    }

    if (m_pMouse)
    {
        m_pMouse->Poll();
        m_cLastMouseState = m_cMouseState;
        if (!WindowActive)
            memset(&m_cMouseState, 0, sizeof(m_cMouseState));
        else
        {
            hResult = m_pMouse->GetDeviceState(sizeof(m_cMouseState), &m_cMouseState);
            if ((hResult == DIERR_INPUTLOST || hResult == DIERR_NOTACQUIRED) && g_hWnd)
            {
                m_pMouse->SetCooperativeLevel(g_hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
                if (m_pMouse->Acquire() >= 0)
                {
                    m_pMouse->Poll();
                    if (m_pMouse->GetDeviceState(sizeof(m_cMouseState), &m_cMouseState) < 0)
                        memset(&m_cMouseState, 0, sizeof(m_cMouseState));
                }
                else
                    memset(&m_cMouseState, 0, sizeof(m_cMouseState));
            }
        }
    }

    if (m_pJoystick)
    {
        m_pJoystick->Poll();
        memset(&m_cJoyState, 0, sizeof(m_cJoyState));
        if (WindowActive)
        {
            hResult = m_pJoystick->GetDeviceState(sizeof(m_cJoyState), &m_cJoyState);
            if ((hResult == DIERR_INPUTLOST || hResult == DIERR_NOTACQUIRED) && g_hWnd)
            {
                m_pJoystick->SetCooperativeLevel(g_hWnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
                hResult = m_pJoystick->Acquire();
                if (hResult >= 0)
                {
                    m_pJoystick->Poll();
                    hResult = m_pJoystick->GetDeviceState(sizeof(m_cJoyState), &m_cJoyState);
                }
            }
            if (hResult < 0)
                m_aGamepads[0].m_pJoystick = NULL;
            else
                m_aGamepads[0].m_pJoystick = m_pJoystick;
        }
    }

    if (m_nNumGamepads > 0)
    {
        if (m_anActiveGamepads[0] != -1 && g_pAppBase->GetGameOptions()->m_bRumble)
            m_aGamepads[m_anActiveGamepads[0]].DoRumble();
        if (m_anActiveGamepads[1] != -1 && g_pAppBase->GetGameOptions()->m_bRumble)
            m_aGamepads[m_anActiveGamepads[1]].DoRumble();
    }
    if (m_anActiveGamepads[0] != -1 && m_aGamepads[m_anActiveGamepads[0]].m_pKeyboard == NULL)
        m_anActiveGamepads[0] = -1;
    return m_nNumGamepads > 0 && m_anActiveGamepads[0] != -1 && m_aGamepads[m_anActiveGamepads[0]].m_pKeyboard != NULL;
}

BOOL CXbInput::IsApproved(unsigned char nControllerType)
{
    return TRUE;
}

unsigned char CXbInput::GetControllerType(int nGamepad)
{
    return 0;
}

BOOL CXbInput::HasMUs(int nGamepad)
{
    return FALSE;
}

// PC 0x00666760
BOOL CXbInput::SetRumble(unsigned char nMotor, float fMagnitude, unsigned long nDuration, int nGamepad)
{
    BOOL bResult = FALSE;
    if (g_pAppBase->GetGameOptions()->m_bRumble)
    {
        if (nGamepad == -1)
        {
            if (m_anActiveGamepads[0] != -1)
            {
                m_aGamepads[m_anActiveGamepads[0]].SetRumble(nMotor, fMagnitude, nDuration);
                bResult = TRUE;
            }
        }
        else if (nGamepad >= 0 && nGamepad < NUM_GAMEPADS && m_aGamepads[nGamepad].m_pKeyboard)
        {
            m_aGamepads[nGamepad].SetRumble(nMotor, fMagnitude, nDuration);
            bResult = TRUE;
        }
    }
    return bResult;
}

BOOL CXbInput::GetXBLInputState(int nGamepad, _XINPUT_STATE* pState)
{
    return TRUE;
}

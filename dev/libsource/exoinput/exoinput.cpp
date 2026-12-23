#include "exoinput.h"
#include "exoinputinternal.h"
#include "swmain.h"

#define EXOINPUT_DEBUG 0

#ifndef _XBOX
const int CExoInput::INPUTDEVICE_NONE = -1;
const int CExoInput::INPUTDEVICE_KEYBOARD = 0;
const int CExoInput::INPUTDEVICE_MOUSE = 1;
const int CExoInput::INPUTDEVICE_JOYSTICKSTART = 2;

const int CExoInput::MOUSE_START = 0;
const int CExoInput::KEYBOARD_START = 6;
const int CExoInput::JOYSTICK_START = 110;

const int CExoInput::MOUSE_BUTTON0 = 0;
const int CExoInput::MOUSE_BUTTON1 = 1;
const int CExoInput::MOUSE_BUTTON2 = 2;
const int CExoInput::MOUSE_XAXIS = 3;
const int CExoInput::MOUSE_YAXIS = 4;
const int CExoInput::MOUSE_ZAXIS = 5;

const int CExoInput::KEYBOARD_RETURN = 6;
const int CExoInput::KEYBOARD_LEFT_ARROW = 7;
const int CExoInput::KEYBOARD_RIGHT_ARROW = 8;
const int CExoInput::KEYBOARD_UP_ARROW = 9;
const int CExoInput::KEYBOARD_DOWN_ARROW = 10;
const int CExoInput::KEYBOARD_NUMPAD1 = 11;
const int CExoInput::KEYBOARD_NUMPAD2 = 12;
const int CExoInput::KEYBOARD_NUMPAD3 = 13;
const int CExoInput::KEYBOARD_NUMPAD4 = 14;
const int CExoInput::KEYBOARD_NUMPAD5 = 15;
const int CExoInput::KEYBOARD_NUMPAD6 = 16;
const int CExoInput::KEYBOARD_NUMPAD7 = 17;
const int CExoInput::KEYBOARD_NUMPAD8 = 18;
const int CExoInput::KEYBOARD_NUMPAD9 = 19;
const int CExoInput::KEYBOARD_NUMPAD0 = 20;
const int CExoInput::KEYBOARD_NUMPADDECIMAL = 21;
const int CExoInput::KEYBOARD_NUMPADMINUS = 22;
const int CExoInput::KEYBOARD_NUMPADPLUS = 23;
const int CExoInput::KEYBOARD_LEFTSHIFT = 24;
const int CExoInput::KEYBOARD_RIGHTSHIFT = 25;
const int CExoInput::KEYBOARD_LEFTALT = 26;
const int CExoInput::KEYBOARD_RIGHTALT = 27;
const int CExoInput::KEYBOARD_LEFTCTRL = 28;
const int CExoInput::KEYBOARD_RIGHTCTRL = 29;
const int CExoInput::KEYBOARD_TAB = 30;
const int CExoInput::KEYBOARD_ESC = 31;
const int CExoInput::KEYBOARD_HOME = 32;
const int CExoInput::KEYBOARD_END = 33;
const int CExoInput::KEYBOARD_PAGEUP = 34;
const int CExoInput::KEYBOARD_PAGEDOWN = 35;
const int CExoInput::KEYBOARD_INSERT = 36;
const int CExoInput::KEYBOARD_DELETE = 37;
const int CExoInput::KEYBOARD_PRINTSCREEN = 38;
const int CExoInput::KEYBOARD_F1 = 39;
const int CExoInput::KEYBOARD_F2 = 40;
const int CExoInput::KEYBOARD_F3 = 41;
const int CExoInput::KEYBOARD_F4 = 42;
const int CExoInput::KEYBOARD_F5 = 43;
const int CExoInput::KEYBOARD_F6 = 44;
const int CExoInput::KEYBOARD_F7 = 45;
const int CExoInput::KEYBOARD_F8 = 46;
const int CExoInput::KEYBOARD_F9 = 47;
const int CExoInput::KEYBOARD_F10 = 48;
const int CExoInput::KEYBOARD_F11 = 49;
const int CExoInput::KEYBOARD_F12 = 50;
const int CExoInput::KEYBOARD_A = 51;
const int CExoInput::KEYBOARD_B = 52;
const int CExoInput::KEYBOARD_C = 53;
const int CExoInput::KEYBOARD_D = 54;
const int CExoInput::KEYBOARD_E = 55;
const int CExoInput::KEYBOARD_F = 56;
const int CExoInput::KEYBOARD_G = 57;
const int CExoInput::KEYBOARD_H = 58;
const int CExoInput::KEYBOARD_I = 59;
const int CExoInput::KEYBOARD_J = 60;
const int CExoInput::KEYBOARD_K = 61;
const int CExoInput::KEYBOARD_L = 62;
const int CExoInput::KEYBOARD_M = 63;
const int CExoInput::KEYBOARD_N = 64;
const int CExoInput::KEYBOARD_O = 65;
const int CExoInput::KEYBOARD_P = 66;
const int CExoInput::KEYBOARD_Q = 67;
const int CExoInput::KEYBOARD_R = 68;
const int CExoInput::KEYBOARD_S = 69;
const int CExoInput::KEYBOARD_T = 70;
const int CExoInput::KEYBOARD_U = 71;
const int CExoInput::KEYBOARD_V = 72;
const int CExoInput::KEYBOARD_W = 73;
const int CExoInput::KEYBOARD_X = 74;
const int CExoInput::KEYBOARD_Y = 75;
const int CExoInput::KEYBOARD_Z = 76;
const int CExoInput::KEYBOARD_1 = 77;
const int CExoInput::KEYBOARD_2 = 78;
const int CExoInput::KEYBOARD_3 = 79;
const int CExoInput::KEYBOARD_4 = 80;
const int CExoInput::KEYBOARD_5 = 81;
const int CExoInput::KEYBOARD_6 = 82;
const int CExoInput::KEYBOARD_7 = 83;
const int CExoInput::KEYBOARD_8 = 84;
const int CExoInput::KEYBOARD_9 = 85;
const int CExoInput::KEYBOARD_0 = 86;
const int CExoInput::KEYBOARD_SPACE = 87;
const int CExoInput::KEYBOARD_NUMPADENTER = 88;
const int CExoInput::KEYBOARD_CAPSLOCK = 89;
const int CExoInput::KEYBOARD_PAUSE = 90;
const int CExoInput::KEYBOARD_F13 = 91;
const int CExoInput::KEYBOARD_F14 = 92;
const int CExoInput::KEYBOARD_F15 = 93;
const int CExoInput::KEYBOARD_MINUS = 94;
const int CExoInput::KEYBOARD_EQUALS = 95;
const int CExoInput::KEYBOARD_BACK = 96;
const int CExoInput::KEYBOARD_LBRACKET = 97;
const int CExoInput::KEYBOARD_RBRACKET = 98;
const int CExoInput::KEYBOARD_SEMICOLON = 99;
const int CExoInput::KEYBOARD_APOSTROPHE = 100;
const int CExoInput::KEYBOARD_GRAVE = 101;
const int CExoInput::KEYBOARD_BACKSLASH = 102;
const int CExoInput::KEYBOARD_COMMA = 103;
const int CExoInput::KEYBOARD_PERIOD = 104;
const int CExoInput::KEYBOARD_SLASH = 105;
const int CExoInput::KEYBOARD_MULTIPLY = 106;
const int CExoInput::KEYBOARD_NUMPADCOMMA = 107;
const int CExoInput::KEYBOARD_DIVIDE = 108;
const int CExoInput::KEYBOARD_OEM_102 = 109;
const int CExoInput::JOYSTICK_XAXIS = 110;
const int CExoInput::JOYSTICK_YAXIS = 111;
const int CExoInput::JOYSTICK_HAT = 112;
const int CExoInput::JOYSTICK_SLIDER0 = 113;
const int CExoInput::JOYSTICK_SLIDER1 = 114;
const int CExoInput::JOYSTICK_SLIDER2 = 115;
const int CExoInput::JOYSTICK_BUTTON0 = 116;
const int CExoInput::JOYSTICK_BUTTON1 = 117;
const int CExoInput::JOYSTICK_BUTTON2 = 118;
const int CExoInput::JOYSTICK_BUTTON3 = 119;
const int CExoInput::JOYSTICK_BUTTON4 = 120;
const int CExoInput::JOYSTICK_BUTTON5 = 121;
const int CExoInput::JOYSTICK_BUTTON6 = 122;
const int CExoInput::JOYSTICK_BUTTON7 = 123;
const int CExoInput::JOYSTICK_BUTTON8 = 124;
const int CExoInput::JOYSTICK_BUTTON9 = 125;
const int CExoInput::JOYSTICK_BUTTON10 = 126;
const int CExoInput::JOYSTICK_BUTTON11 = 127;
const int CExoInput::JOYSTICK_BUTTON12 = 128;
const int CExoInput::JOYSTICK_BUTTON13 = 129;
const int CExoInput::JOYSTICK_BUTTON14 = 130;
const int CExoInput::JOYSTICK_BUTTON15 = 131;
#else

const int CExoInput::INPUTDEVICE_NONE = -1;
const int CExoInput::INPUTDEVICE_KEYBOARD = 0;
const int CExoInput::INPUTDEVICE_MOUSE = 1;
const int CExoInput::INPUTDEVICE_JOYSTICKSTART = 0;

const int CExoInput::MOUSE_START = 0;
const int CExoInput::KEYBOARD_START = 5;
const int CExoInput::JOYSTICK_START = 87;

const int CExoInput::MOUSE_BUTTON0 = 0;
const int CExoInput::MOUSE_BUTTON1 = 1;
const int CExoInput::MOUSE_BUTTON2 = 2;
const int CExoInput::MOUSE_XAXIS = 3;
const int CExoInput::MOUSE_YAXIS = 4;
const int CExoInput::KEYBOARD_RETURN = 5;
const int CExoInput::KEYBOARD_LEFT_ARROW = 6;
const int CExoInput::KEYBOARD_RIGHT_ARROW = 7;
const int CExoInput::KEYBOARD_UP_ARROW = 8;
const int CExoInput::KEYBOARD_DOWN_ARROW = 9;
const int CExoInput::KEYBOARD_NUMPAD1 = 10;
const int CExoInput::KEYBOARD_NUMPAD2 = 11;
const int CExoInput::KEYBOARD_NUMPAD3 = 12;
const int CExoInput::KEYBOARD_NUMPAD4 = 13;
const int CExoInput::KEYBOARD_NUMPAD5 = 14;
const int CExoInput::KEYBOARD_NUMPAD6 = 15;
const int CExoInput::KEYBOARD_NUMPAD7 = 16;
const int CExoInput::KEYBOARD_NUMPAD8 = 17;
const int CExoInput::KEYBOARD_NUMPAD9 = 18;
const int CExoInput::KEYBOARD_NUMPAD0 = 19;
const int CExoInput::KEYBOARD_NUMPADDECIMAL = 20;
const int CExoInput::KEYBOARD_NUMPADMINUS = 21;
const int CExoInput::KEYBOARD_NUMPADPLUS = 22;
const int CExoInput::KEYBOARD_LEFTSHIFT = 23;
const int CExoInput::KEYBOARD_RIGHTSHIFT = 24;
const int CExoInput::KEYBOARD_LEFTALT = 25;
const int CExoInput::KEYBOARD_RIGHTALT = 26;
const int CExoInput::KEYBOARD_LEFTCTRL = 27;
const int CExoInput::KEYBOARD_RIGHTCTRL = 28;
const int CExoInput::KEYBOARD_TAB = 29;
const int CExoInput::KEYBOARD_ESC = 30;
const int CExoInput::KEYBOARD_HOME = 31;
const int CExoInput::KEYBOARD_END = 32;
const int CExoInput::KEYBOARD_PAGEUP = 33;
const int CExoInput::KEYBOARD_PAGEDOWN = 34;
const int CExoInput::KEYBOARD_INSERT = 35;
const int CExoInput::KEYBOARD_DELETE = 36;
const int CExoInput::KEYBOARD_PRINTSCREEN = 37;
const int CExoInput::KEYBOARD_F1 = 38;
const int CExoInput::KEYBOARD_F2 = 39;
const int CExoInput::KEYBOARD_F3 = 40;
const int CExoInput::KEYBOARD_F4 = 41;
const int CExoInput::KEYBOARD_F5 = 42;
const int CExoInput::KEYBOARD_F6 = 43;
const int CExoInput::KEYBOARD_F7 = 44;
const int CExoInput::KEYBOARD_F8 = 45;
const int CExoInput::KEYBOARD_F9 = 46;
const int CExoInput::KEYBOARD_F10 = 47;
const int CExoInput::KEYBOARD_F11 = 48;
const int CExoInput::KEYBOARD_F12 = 49;
const int CExoInput::KEYBOARD_A = 50;
const int CExoInput::KEYBOARD_B = 51;
const int CExoInput::KEYBOARD_C = 52;
const int CExoInput::KEYBOARD_D = 53;
const int CExoInput::KEYBOARD_E = 54;
const int CExoInput::KEYBOARD_F = 55;
const int CExoInput::KEYBOARD_G = 56;
const int CExoInput::KEYBOARD_H = 57;
const int CExoInput::KEYBOARD_I = 58;
const int CExoInput::KEYBOARD_J = 59;
const int CExoInput::KEYBOARD_K = 60;
const int CExoInput::KEYBOARD_L = 61;
const int CExoInput::KEYBOARD_M = 62;
const int CExoInput::KEYBOARD_N = 63;
const int CExoInput::KEYBOARD_O = 64;
const int CExoInput::KEYBOARD_P = 65;
const int CExoInput::KEYBOARD_Q = 66;
const int CExoInput::KEYBOARD_R = 67;
const int CExoInput::KEYBOARD_S = 68;
const int CExoInput::KEYBOARD_T = 69;
const int CExoInput::KEYBOARD_U = 70;
const int CExoInput::KEYBOARD_V = 71;
const int CExoInput::KEYBOARD_W = 72;
const int CExoInput::KEYBOARD_X = 73;
const int CExoInput::KEYBOARD_Y = 74;
const int CExoInput::KEYBOARD_Z = 75;
const int CExoInput::KEYBOARD_1 = 76;
const int CExoInput::KEYBOARD_2 = 77;
const int CExoInput::KEYBOARD_3 = 78;
const int CExoInput::KEYBOARD_4 = 79;
const int CExoInput::KEYBOARD_5 = 80;
const int CExoInput::KEYBOARD_6 = 81;
const int CExoInput::KEYBOARD_7 = 82;
const int CExoInput::KEYBOARD_8 = 83;
const int CExoInput::KEYBOARD_9 = 84;
const int CExoInput::KEYBOARD_0 = 85;
const int CExoInput::KEYBOARD_SPACE = 86;
const int CExoInput::JOYSTICK_XAXIS = 87;
const int CExoInput::JOYSTICK_YAXIS = 88;
const int CExoInput::JOYSTICK_HAT = 89;
const int CExoInput::JOYSTICK_SLIDER0 = 90;
const int CExoInput::JOYSTICK_SLIDER1 = 91;
const int CExoInput::JOYSTICK_SLIDER2 = 92;
const int CExoInput::JOYSTICK_BUTTON0 = 93;
const int CExoInput::JOYSTICK_BUTTON1 = 94;
const int CExoInput::JOYSTICK_BUTTON2 = 95;
const int CExoInput::JOYSTICK_BUTTON3 = 96;
const int CExoInput::JOYSTICK_BUTTON4 = 97;
const int CExoInput::JOYSTICK_BUTTON5 = 98;
const int CExoInput::JOYSTICK_BUTTON6 = 99;
const int CExoInput::JOYSTICK_BUTTON7 = 100;
const int CExoInput::JOYSTICK_BUTTON8 = 101;
const int CExoInput::JOYSTICK_BUTTON9 = 102;
const int CExoInput::JOYSTICK_BUTTON10 = 103;
const int CExoInput::JOYSTICK_BUTTON11 = 104;
const int CExoInput::JOYSTICK_BUTTON12 = 105;
const int CExoInput::JOYSTICK_BUTTON13 = 106;
const int CExoInput::JOYSTICK_BUTTON14 = 107;
const int CExoInput::JOYSTICK_BUTTON15 = 108;
#endif
// PC 0x0062B6F0 GOG 0x0062B5F0 Xbox 0x0014D970
CExoInput::CExoInput()
{
#ifdef _XBOX
    m_pcExoInputInternal = new CExoInputInternal;
#else
    m_pcExoInputInternal = new CExoInputInternal(g_hInst, g_hRenderWnd);
#endif
}
// PC 0x0062B760 GOG 0x0062B660 Xbox 0x0014D9B0
BOOL CExoInput::CreateNewEvent(unsigned long nEvent, int nType, int nClass,
                               unsigned long nControl, unsigned long nControl2)
{
    return m_pcExoInputInternal->CreateNewEvent(nEvent, nType, nClass, nControl,
                                                nControl2);
}
// PC 0x0062B770 GOG 0x0062B670 Xbox 0x0014D9C0
void CExoInput::AddEvent(unsigned long nEvent, unsigned long nInputClass)
{
    m_pcExoInputInternal->AddEvent(nEvent, nInputClass);
}
// PC 0x0062B780 GOG 0x0062B680 Xbox 0x0014D9D0
BOOL CExoInput::ScaleEvent(unsigned long nEvent, float fScale, float fExponent)
{
    return m_pcExoInputInternal->ScaleEvent(nEvent, fScale, fExponent);
}
// PC 0x0062B790 GOG 0x0062B690 Xbox 0x0014D9E0
BOOL CExoInput::SetEventRepeatable(unsigned long nEvent, unsigned long nDelay,
                                   unsigned long nRate)
{
    return m_pcExoInputInternal->SetEventRepeatable(nEvent, nDelay, nRate);
}

#ifdef _XBOX
void CExoInput::SetEventNonRepeatable(unsigned long nEvent)  // Xbox 0x0014D9F0
{
    m_pcExoInputInternal->SetEventNonRepeatable(nEvent);
}
#endif
// PC 0x0062B7A0 GOG 0x0062B6A0 Xbox 0x0014DA00
void CExoInput::ClearEventRepeat(unsigned long nEvent)
{
    m_pcExoInputInternal->ClearEventRepeat(nEvent);
}
// PC 0x0062B7B0 GOG 0x0062B6B0 Xbox 0x0014DA10
void CExoInput::CoolDownEvent(unsigned long nEvent, unsigned long nCoolDown)
{
    m_pcExoInputInternal->CoolDownEvent(nEvent, nCoolDown);
}
// PC 0x0062B7C0 GOG 0x0062B6C0 Xbox 0x0014DA20
CExoInputEventDesc* CExoInput::GetEvent(unsigned long nEvent, int nEventClass)
{
    return m_pcExoInputInternal->GetEvent(nEvent, nEventClass);
}
// PC 0x0062B7D0 GOG 0x0062B6D0 Xbox 0x0014DA20
float CExoInput::PollInput(unsigned long nEvent, int nEventClass)
{
    return m_pcExoInputInternal->PollInput(nEvent, nEventClass);
}
// PC 0x0062B7E0 GOG 0x0062B6E0 Xbox 0x0014DA30
void CExoInput::ClearEvents()
{
    m_pcExoInputInternal->ClearEvents();
}
// PC 0x0062B7F0 GOG 0x0062B6F0 Xbox 0x0014DA40
void CExoInput::WriteEventToFile(unsigned long nTimeStamp, int nEvent,
                                 CExoFile* pFile)
{
    m_pcExoInputInternal->WriteEventToFile(nTimeStamp, nEvent, pFile);
}
// PC 0x0062B800 GOG 0x0062B700 Xbox 0x0014DA50
void CExoInput::Configure()
{
    m_pcExoInputInternal->Configure();
}
// PC 0x0062B810 GOG 0x0062B710 Xbox 0x0014DA60
BOOL CExoInput::GetActive()
{
    return m_pcExoInputInternal->GetActive();
}
// PC 0x0062B820 GOG 0x0062B720 Xbox 0x0014DA70
void CExoInput::KeyboardModeOn()
{
    m_pcExoInputInternal->KeyboardModeOn();
}
// PC 0x0062B830 GOG 0x0062B730 Xbox 0x0014DA80
void CExoInput::KeyboardModeOff()
{
    m_pcExoInputInternal->KeyboardModeOff();
}
// PC 0x00638950 GOG 0x00638840 Xbox 0x0014DBD0
BOOL CExoInput::GetKeyboardMode()
{
    return m_pcExoInputInternal->m_bKeyboardMode;
}

#ifndef _XBOX
void CExoInput::UpdateJoysticks()  // PC 0x0062B870 GOG 0x00638C70
{
    m_pcExoInputInternal->UpdateJoysticks();
}
#endif

// Dead code: not in the PC executable
CExoInput::~CExoInput()
{
    if (m_pcExoInputInternal)
    {
        delete m_pcExoInputInternal;
        m_pcExoInputInternal = NULL;
    }
}
// PC 0x0062B840 GOG 0x0062B740 Xbox 0x0014DA90
void CExoInput::SetActive(BOOL bActive)
{
    m_pcExoInputInternal->SetActive(bActive);
}
// PC 0x0062B850 GOG 0x0062B750 Xbox 0x0014DAA0
BOOL CExoInput::SetRumble(int nJoystick, float fLeft, float fRight,
                          unsigned long nDuration)
{
    return m_pcExoInputInternal->SetRumble(nJoystick, fLeft, fRight, nDuration);
}

#ifdef _XBOX
int CExoInput::GetAutoCalInfo()  // Xbox 0x0014DAB0
{
    return m_pcExoInputInternal->GetAutoCalInfo();
}

int CExoInput::GetPortBinding()  // Xbox 0x0014DAC0
{
    return m_pcExoInputInternal->GetPortBinding();
}

int CExoInput::SetAutoCalInfo(unsigned long nFlags)  // Xbox 0x0014DAD0
{
    return m_pcExoInputInternal->SetAutoCalInfo(nFlags);
}

int CExoInput::SetPortBinding(unsigned long nBinding)  // Xbox 0x0014DAE0
{
    return m_pcExoInputInternal->SetPortBinding(nBinding);
}
#endif
// PC 0x0062B860 GOG 0x0062B760 Xbox 0x0014DB00
BOOL CExoInput::GetMainDeviceLost()
{
    return m_pcExoInputInternal->GetMainDeviceLost();
}

#ifdef _XBOX
void CExoInput::UpdateJoysticks()  // Xbox 0x0014DB10
{
    m_pcExoInputInternal->UpdateJoysticks();
}
#endif
// PC 0x0062B870 GOG 0x00638C70 Xbox 0x0014DAF0
void CExoInput::EndAttemptedBind()
{
    m_pcExoInputInternal->EndAttemptedBind();
}
// PC 0x0062B880 GOG 0x0062B770 Xbox 0x0014DB20
void CExoInput::PauseRumble()
{
    m_pcExoInputInternal->PauseRumble();
}
// PC 0x0062B890 GOG 0x0062B780 Xbox 0x0014DB30
void CExoInput::UnpauseRumble()
{
    m_pcExoInputInternal->UnpauseRumble();
}

#ifdef _XBOX
BOOL CExoInput::GetCheatCombo(unsigned char nCombo)  // Xbox 0x0014DB40
{
    return m_pcExoInputInternal->GetCheatCombo(nCombo);
}

int CExoInput::GetDebugOption()  // Xbox 0x0014DB50
{
    return m_pcExoInputInternal->GetDebugOption();
}

void CExoInput::StartAttemptedBind()  // Xbox 0x0014DB60
{
    if (m_pcExoInputInternal != NULL)
    {
        m_pcExoInputInternal->StartAttemptedBind();
    }
}
#endif

#ifndef _XBOX
void CExoInput::BufferEvent(void* pEvent)  // PC 0x0062B8A0 GOG 0x0062B790
{
    m_pcExoInputInternal->BufferEvent(pEvent);
}
// PC 0x0062B8B0 GOG 0x0062B7A0
BOOL CExoInput::SetMouseMode(unsigned char nMode)
{
    return m_pcExoInputInternal->SetMouseMode(nMode);
}
// PC 0x0062B8C0 GOG 0x0062B7B0
void CExoInput::RefreshMouseCursor(BOOL bMouseDown)
{
    m_pcExoInputInternal->RefreshMouseCursor(bMouseDown);
}
// PC 0x0062B8D0 GOG 0x0062B7C0
int CExoInput::SetMouseCursor(int nCursor, BOOL bCentered, BOOL bMouseDown)
{
    return m_pcExoInputInternal->SetMouseCursor(nCursor, bCentered, bMouseDown);
}
// PC 0x0062B8E0 GOG 0x0062B7D0
void CExoInput::SetMousePos(int nX, int nY, bool bKeepWarpState)
{
    m_pcExoInputInternal->SetMousePos(nX, nY, bKeepWarpState);
}
// PC 0x0062B8F0 GOG 0x0062B7E0
void CExoInput::HideMouse()
{
    m_pcExoInputInternal->HideMouse();
}
// PC 0x0062B900 GOG 0x0062B7F0
void CExoInput::ShowMouse()
{
    m_pcExoInputInternal->ShowMouse();
}
#endif
// PC 0x0062B910 GOG 0x0062B800
void CExoInput::ClearAllInputEventDescriptions()
{
    m_pcExoInputInternal->ClearAllInputEventDescriptions();
}

#ifndef _XBOX
void CExoInput::GetMouseDelta(float* pfX, float* pfY)  // PC 0x0062B920 GOG 0x0062B810
{
    m_pcExoInputInternal->GetMouseDelta(pfX, pfY);
}
// PC 0x0062B930 GOG 0x0062B820
void CExoInput::UpdateMouseDelta(float fElapsed)
{
    m_pcExoInputInternal->UpdateMouseDelta(fElapsed);
}

// Dead code: not in the PC executable
BOOL CExoInput::IsModalKeyDown_Shift()
{
    return m_pcExoInputInternal->IsModalKeyDown_Shift();
}

// Dead code: not in the PC executable
BOOL CExoInput::IsModalKeyDown_Ctrl()
{
    return m_pcExoInputInternal->IsModalKeyDown_Ctrl();
}

// Dead code: not in the PC executable
BOOL CExoInput::IsModalKeyDown_Alt()
{
    return m_pcExoInputInternal->IsModalKeyDown_Alt();
}
// PC 0x0062B940 GOG 0x0062B830
int CExoInput::GetLastCapturedKeyboardKey()
{
    return m_pcExoInputInternal->GetLastCapturedKeyboardKey();
}
// PC 0x0062B950 GOG 0x0062B840
CExoString CExoInput::GetDisplayCharacterForKey(int nKey)
{
    return m_pcExoInputInternal->GetDisplayCharacterForKey(nKey);
}
#endif
// PC 0x0062B9C0 GOG 0x0062B8B0 Xbox 0x0014DBB0
CExoArrayList<CExoInputEvent> CExoInput::GetEvents(int& nEvents, int nEventClass)
{
    return m_pcExoInputInternal->GetEvents(nEvents, nEventClass);
}

#ifndef _XBOX
unsigned char CExoInput::GetMouseMode()  // PC 0x0062B9F0 GOG 0x0062B8E0
{
    if (EXOINPUT_DEBUG)
    {
        int nEvents = 0;
        EXOLOG("CExoInput::GetMouseMode() events %d\n", GetEvents(nEvents, 0).num);
    }
    return m_pcExoInputInternal->m_nMouseMode;
}
#endif
// PC 0x0062BA00 GOG 0x0062B8F0
BOOL CExoInput::EventExists(unsigned long nEvent)
{
    if (m_pcExoInputInternal->m_lstEvents.num > (int)nEvent &&
        m_pcExoInputInternal->m_lstEvents[nEvent] != NULL)
    {
        return TRUE;
    }

    return FALSE;
}

#ifndef _XBOX
void CExoInput::SetCaptureKeyboardKeys(BOOL bCapture)  // PC 0x0062BA30 GOG 0x0062B920
{
    if (EXOINPUT_DEBUG)
    {
        EXOLOG("CExoInput: mouse mode %d\n", GetMouseMode());
    }
    m_pcExoInputInternal->m_bCaptureKeyboardKeys = bCapture;
}
// PC 0x0062BA40 GOG 0x0062B930
int CExoInput::GetLastSetMouseDownState()
{
    if (EXOINPUT_DEBUG)
    {
        EXOLOG("CExoInput: mouse mode %d\n", GetMouseMode());
    }
    return m_pcExoInputInternal->m_nLastSetMouseDownState;
}
#endif

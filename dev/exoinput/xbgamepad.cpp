///////////////////////////////////////////////////////////////////////////////
//  xbgamepad.cpp
//
//  A gamepad: on the PC its state comes from the keys, the mouse and the
//  joystick the player has set.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <ctype.h>
#include "exobase.h"
#include "exotlktable.h"
#include "xbinput.h"
#include "Lti/RenderSystem.h"
#include "../Math3D/math3d.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/cguimanager.h"
#include "../Warriors/cguikeyboard.h"

#define THUMB_MAX                       32767
#define THUMB_DEAD_ZONE                 6535
// The languages of the talk table with keys of their own
#define LANGUAGE_FRENCH                 1
#define LANGUAGE_GERMAN                 2
#define LANGUAGE_ITALIAN                3
#define LANGUAGE_SPANISH                4
#define NUM_LANGUAGES                   5
#define RUMBLE_THRESHOLD                10000   // a weaker rumble is not felt

struct XINPUT_VIBRATION
{
    WORD wLeftMotorSpeed;
    WORD wRightMotorSpeed;
};

extern "C" DWORD WINAPI XInputSetState(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration);

extern int WindowActive;
extern bool g_bDxScreenshot;
extern bool g_ShuttingDown;
extern int entertext;

DIMOUSESTATE* g_MouseState = NULL;
unsigned char* g_KeyState = NULL;
DIJOYSTATE* g_JoyState = NULL;
unsigned char g_PrevKeyState[256];
DIMOUSESTATE g_PrevMouseState;
DIJOYSTATE g_PrevJoyState;
int g_CurMWheelStyle = 0;
bool g_ChangingInputScheme = false;
bool g_CursorShown = true;
int g_MWheelStyles[4] = { 1, 8, 2, 4 };
int g_InputScheme = -1;

// PC 0x006678A0
void CXbGamepad::Init()
{
    memset(this, 0, sizeof(CXbGamepad));
    m_fDeadZoneLX = 0.6f;
    m_fDeadZoneLY = 0.6f;
    m_fDeadZoneRX = 0.6f;
    m_fDeadZoneRY = 0.6f;
    m_pKeyState = NULL;
}

// Name inferred
static unsigned char GetKeyDown(int nKey)
{
    return g_KeyState[nKey] & 0x80;
}

// PC 0x006678E0
BOOL CXbGamepad::GetState(int nPort, bool bGUI)
{
    if (m_pKeyboard)
    {
    memcpy(&m_cLastState, &m_cState, sizeof(m_cState));
    if (m_pKeyState != NULL && !entertext)
    {
        g_KeyState = m_pKeyState;
        memset(&m_cState, 0, sizeof(m_cState));
        m_cInputSettings.UpdateKeyState(g_KeyState);
        memcpy(g_PrevKeyState, g_KeyState, sizeof(g_PrevKeyState));
        if (GetKeyDown(DIK_LMENU) && GetKeyDown(DIK_F4))
            g_ShuttingDown = true;
        if (bGUI)
        {
          if (WindowActive)
          {
            if (g_pAppBase && g_pAppBase->m_pGuiManager && g_pAppBase->m_pGuiManager->GetPanel(PANEL_CHARACTER_SELECT) && g_pAppBase->m_pGuiManager->m_pKeyBoard)
            {
                if (GetKeyDown(DIK_LEFT))
                    m_cState.Gamepad.sThumbLX -= THUMB_MAX;
                if (GetKeyDown(DIK_RIGHT))
                    m_cState.Gamepad.sThumbLX += THUMB_MAX;
                if (GetKeyDown(DIK_UP))
                    m_cState.Gamepad.sThumbLY += THUMB_MAX;
                if (GetKeyDown(DIK_DOWN))
                    m_cState.Gamepad.sThumbLY -= THUMB_MAX;

                // The letters the languages have beside the common ones
                char acSpecial[256][NUM_LANGUAGES][2];
                memset(acSpecial, 0, sizeof(acSpecial));
                acSpecial[DIK_MINUS][LANGUAGE_GERMAN][0] = (char)0xDF;
                acSpecial[DIK_MINUS][LANGUAGE_GERMAN][1] = (char)0xDF;
                acSpecial[DIK_SEMICOLON][LANGUAGE_GERMAN][0] = (char)0xF6;
                acSpecial[DIK_SEMICOLON][LANGUAGE_GERMAN][1] = (char)0xD6;
                acSpecial[DIK_APOSTROPHE][LANGUAGE_GERMAN][0] = (char)0xE4;
                acSpecial[DIK_APOSTROPHE][LANGUAGE_GERMAN][1] = (char)0xC4;
                acSpecial[DIK_LBRACKET][LANGUAGE_GERMAN][0] = (char)0xFC;
                acSpecial[DIK_LBRACKET][LANGUAGE_GERMAN][1] = (char)0xDC;
                acSpecial[DIK_APOSTROPHE][LANGUAGE_ITALIAN][0] = (char)0xE0;
                acSpecial[DIK_APOSTROPHE][LANGUAGE_ITALIAN][1] = (char)0xC0;
                acSpecial[DIK_BACKSLASH][LANGUAGE_ITALIAN][0] = (char)0xF9;
                acSpecial[DIK_BACKSLASH][LANGUAGE_ITALIAN][1] = (char)0xD9;
                acSpecial[DIK_EQUALS][LANGUAGE_ITALIAN][0] = (char)0xEC;
                acSpecial[DIK_EQUALS][LANGUAGE_ITALIAN][1] = (char)0xCC;
                acSpecial[DIK_LBRACKET][LANGUAGE_ITALIAN][0] = (char)0xE8;
                acSpecial[DIK_LBRACKET][LANGUAGE_ITALIAN][1] = (char)0xC8;
                acSpecial[DIK_SEMICOLON][LANGUAGE_ITALIAN][0] = (char)0xF2;
                acSpecial[DIK_SEMICOLON][LANGUAGE_ITALIAN][1] = (char)0xD2;
                acSpecial[DIK_SEMICOLON][LANGUAGE_SPANISH][0] = (char)0xF1;
                acSpecial[DIK_SEMICOLON][LANGUAGE_SPANISH][1] = (char)0xD1;
                acSpecial[DIK_BACKSLASH][LANGUAGE_SPANISH][0] = (char)0xE7;
                acSpecial[DIK_BACKSLASH][LANGUAGE_SPANISH][1] = (char)0xC7;
                acSpecial[DIK_SEMICOLON][LANGUAGE_FRENCH][0] = 'm';
                acSpecial[DIK_SEMICOLON][LANGUAGE_FRENCH][1] = 'M';
                static unsigned char lastKeyState[256];
                int nLanguage;
                CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
                if (pTlkTable->m_pTlkFile[0])
                    nLanguage = pTlkTable->m_pTlkFile[0]->m_header.LanguageType;
                else
                    nLanguage = -1;
                for (int i = 0; i < 256; i++)
                {
                    if (!GetKeyDown(i) || (lastKeyState[i] & 0x80))
                        continue;
                    BOOL bSpecial = FALSE;
                    char szText[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
                    switch (i)
                    {
                        case DIK_0:
                            szText[0] = '0';
                            break;
                        case DIK_1:
                            szText[0] = '1';
                            break;
                        case DIK_2:
                            szText[0] = '2';
                            break;
                        case DIK_3:
                            szText[0] = '3';
                            break;
                        case DIK_4:
                            szText[0] = '4';
                            break;
                        case DIK_5:
                            szText[0] = '5';
                            break;
                        case DIK_6:
                            szText[0] = '6';
                            break;
                        case DIK_7:
                            szText[0] = '7';
                            break;
                        case DIK_8:
                            szText[0] = '8';
                            break;
                        case DIK_9:
                            szText[0] = '9';
                            break;
                        case DIK_A:
                            szText[0] = nLanguage == LANGUAGE_FRENCH ? 'q' : 'a';
                            break;
                        case DIK_B:
                            szText[0] = 'b';
                            break;
                        case DIK_C:
                            szText[0] = 'c';
                            break;
                        case DIK_D:
                            szText[0] = 'd';
                            break;
                        case DIK_E:
                            szText[0] = 'e';
                            break;
                        case DIK_F:
                            szText[0] = 'f';
                            break;
                        case DIK_G:
                            szText[0] = 'g';
                            break;
                        case DIK_H:
                            szText[0] = 'h';
                            break;
                        case DIK_I:
                            szText[0] = 'i';
                            break;
                        case DIK_J:
                            szText[0] = 'j';
                            break;
                        case DIK_K:
                            szText[0] = 'k';
                            break;
                        case DIK_L:
                            szText[0] = 'l';
                            break;
                        case DIK_M:
                            if (nLanguage != LANGUAGE_FRENCH)
                                szText[0] = 'm';
                            break;
                        case DIK_N:
                            szText[0] = 'n';
                            break;
                        case DIK_O:
                            szText[0] = 'o';
                            break;
                        case DIK_P:
                            szText[0] = 'p';
                            break;
                        case DIK_Q:
                            szText[0] = nLanguage == LANGUAGE_FRENCH ? 'a' : 'q';
                            break;
                        case DIK_R:
                            szText[0] = 'r';
                            break;
                        case DIK_S:
                            szText[0] = 's';
                            break;
                        case DIK_T:
                            szText[0] = 't';
                            break;
                        case DIK_U:
                            szText[0] = 'u';
                            break;
                        case DIK_V:
                            szText[0] = 'v';
                            break;
                        case DIK_W:
                            szText[0] = nLanguage == LANGUAGE_FRENCH ? 'z' : 'w';
                            break;
                        case DIK_X:
                            szText[0] = 'x';
                            break;
                        case DIK_Y:
                            szText[0] = nLanguage == LANGUAGE_GERMAN ? 'z' : 'y';
                            break;
                        case DIK_Z:
                            if (nLanguage == LANGUAGE_GERMAN)
                                szText[0] = 'y';
                            else
                                szText[0] = nLanguage == LANGUAGE_FRENCH ? 'w' : 'z';
                            break;
                        case DIK_SPACE:
                            szText[0] = ' ';
                            break;
                        case DIK_BACK:
                            if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_KEYBOARD_SYMBOLS) && g_pAppBase->m_pGuiManager->GetPanel(PANEL_KEYBOARD_SYMBOLS)->GetVisible())
                                ((CGuiKeyBoardSymbols*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_KEYBOARD_SYMBOLS))->OnBackSpace(NULL, 1);
                            else
                                ((CGuiKeyBoard*)g_pAppBase->m_pGuiManager->m_pKeyBoard)->OnBackSpace(NULL, 1);
                            continue;
                        default:
                        {
                            BOOL bShift = GetKeyDown(DIK_RSHIFT) || GetKeyDown(DIK_LSHIFT);
                            szText[0] = acSpecial[i][nLanguage][bShift ? 1 : 0];
                            if (szText[0] == 0)
                                continue;
                            bSpecial = TRUE;
                            break;
                        }
                    }
                    if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_KEYBOARD_SYMBOLS) && g_pAppBase->m_pGuiManager->GetPanel(PANEL_KEYBOARD_SYMBOLS)->GetVisible() && szText[0] == ' ')
                    {
                        ((CGuiKeyBoardSymbols*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_KEYBOARD_SYMBOLS))->OnSpaceBar(NULL, 1);
                        continue;
                    }
                    if (bSpecial)
                    {
                        WCHAR szWide[2] = L" ";
                        int nCharacter = (unsigned char)szText[0];
                        szText[0] = 0;
                        szWide[0] = nCharacter;
                        int nLength = WideCharToMultiByte(CP_UTF8, 0, szWide, 1, szText, 0, NULL, NULL);
                        if (nLength > 0)
                        {
                            WideCharToMultiByte(CP_UTF8, 0, szWide, 1, szText, 5, NULL, NULL);
                            szText[nLength] = 0;
                        }
                    }
                    else if (GetKeyDown(DIK_RSHIFT) || GetKeyDown(DIK_LSHIFT))
                    {
                        szText[0] = toupper(szText[0]);
                    }
                    if (szText[0] != 0)
                        ((CGuiKeyBoard*)g_pAppBase->m_pGuiManager->m_pKeyBoard)->AddCharacter(szText);
                }
                memcpy(lastKeyState, g_KeyState, sizeof(lastKeyState));
            }
            else
            {
                if (GetKeyDown(DIK_LEFT) || GetKeyDown(DIK_A))
                    m_cState.Gamepad.sThumbLX -= THUMB_MAX;
                if (GetKeyDown(DIK_RIGHT) || GetKeyDown(DIK_D))
                    m_cState.Gamepad.sThumbLX += THUMB_MAX;
                if (GetKeyDown(DIK_UP) || GetKeyDown(DIK_W))
                    m_cState.Gamepad.sThumbLY += THUMB_MAX;
                if (GetKeyDown(DIK_DOWN) || GetKeyDown(DIK_S))
                    m_cState.Gamepad.sThumbLY -= THUMB_MAX;
            }
            if (GetKeyDown(DIK_ESCAPE))
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_B] = 0xFF;
            if (GetKeyDown(DIK_RETURN))
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_A] = 0xFF;
            if (GetKeyDown(DIK_TAB))
            {
                if ((g_KeyState[DIK_LSHIFT] | g_KeyState[DIK_RSHIFT]) & 0x80)
                    m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER] = 0xFF;
                else
                    m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER] = 0xFF;
            }
          }
        }
        else if (WindowActive)
        {
            if (m_cInputSettings.GetKeyState(KEYACTION_MOVE_LEFT) > 0)
                m_cState.Gamepad.sThumbLX -= THUMB_MAX;
            if (m_cInputSettings.GetKeyState(KEYACTION_MOVE_RIGHT) > 0)
                m_cState.Gamepad.sThumbLX += THUMB_MAX;
            if (m_cInputSettings.GetKeyState(KEYACTION_MOVE_DOWN) > 0)
                m_cState.Gamepad.sThumbLY -= THUMB_MAX;
            if (m_cInputSettings.GetKeyState(KEYACTION_MOVE_UP) > 0)
                m_cState.Gamepad.sThumbLY += THUMB_MAX;
            if (m_cInputSettings.GetKeyState(KEYACTION_LOOK_DOWN) > 0)
                m_cState.Gamepad.sThumbRY -= THUMB_MAX;
            if (m_cInputSettings.GetKeyState(KEYACTION_LOOK_UP) > 0)
                m_cState.Gamepad.sThumbRY += THUMB_MAX;
            if (m_cInputSettings.GetKeyState(KEYACTION_MENU) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_START;
            if (m_cInputSettings.GetKeyState(KEYACTION_COMBAT_PAUSE) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_BACK;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_1) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_1;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_2) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_2;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_3) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_3;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_4) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_4;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_5) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_5;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_6) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_6;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_7) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_7;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_8) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_8;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_9) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_9;
            if (m_cInputSettings.GetKeyState(KEYACTION_FIGHT_STYLE_10) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_10;
            if (m_cInputSettings.GetKeyState(KEYACTION_ATTACK) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_A] = 0xFF;
            if (m_cInputSettings.GetKeyState(KEYACTION_BLOCK) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_B] = 0xFF;
            if (m_cInputSettings.GetKeyState(KEYACTION_STRONG_ATTACK) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_X] = 0xFF;
            if (m_cInputSettings.GetKeyState(KEYACTION_FOCUS) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_Y] = 0xFF;
            if (m_cInputSettings.GetKeyState(KEYACTION_CHI_STRIKE) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_BLACK] = 0xFF;
            if (m_cInputSettings.GetKeyState(KEYACTION_CHI_HEAL) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_WHITE] = 0xFF;
            if (m_cInputSettings.GetKeyState(KEYACTION_TARGET_LEFT) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER] = 0xFF;
            else if (m_cInputSettings.GetKeyState(KEYACTION_TARGET_RIGHT) > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER] = 0xFF;
            if (m_cInputSettings.GetKeyState(KEYACTION_QUICK_1) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_QUICK_1;
            if (m_cInputSettings.GetKeyState(KEYACTION_QUICK_2) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_QUICK_4;
            if (m_cInputSettings.m_anOptions[INPUT_OPTION_FREE_LOOK])
            {
                if (m_cInputSettings.GetKeyState(KEYACTION_FREE_LOOK) > 0)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_RIGHT_THUMB;
                else
                    m_cState.Gamepad.wButtons &= ~XINPUT_GAMEPAD_RIGHT_THUMB;
            }
            if (m_cInputSettings.GetKeyState(KEYACTION_NO_TARGET) > 0)
            {
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER] = 0xFF;
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER] = 0xFF;
            }
            if (m_cInputSettings.GetKeyState(KEYACTION_SHORTCUT_1) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_11;
            if (m_cInputSettings.GetKeyState(KEYACTION_SHORTCUT_2) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_12;
            if (m_cInputSettings.GetKeyState(KEYACTION_SHORTCUT_3) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_13;
            if (m_cInputSettings.GetKeyState(KEYACTION_SHORTCUT_4) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_14;
            if (m_cInputSettings.GetKeyState(KEYACTION_SHORTCUT_5) > 0)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_KEY_15;
        }
        if (m_cInputSettings.GetKeyState(KEYACTION_SCREENSHOT) == 1)
            g_bDxScreenshot = true;
    }

    if (m_pMouse)
    {
        g_MouseState = m_pMouseState;
        m_cInputSettings.UpdateMouseState(g_MouseState);
        g_PrevMouseState = *g_MouseState;
        if (g_MouseState->rgbButtons[0] & 0x80)
            m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_MOUSE_LEFT;
        if (g_MouseState->rgbButtons[1] & 0x80)
            m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_MOUSE_RIGHT;
        if (g_MouseState->rgbButtons[2] & 0x80)
            m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_MOUSE_MIDDLE;
        if (!bGUI)
        {
            int nKeyLeft = m_cInputSettings.GetMouseSetting(KEY_MOUSE_LEFT, 1);
            if (nKeyLeft == -1)
                nKeyLeft = m_cInputSettings.GetMouseSetting(KEY_MOUSE_LEFT, 2);
            int nKeyRight = m_cInputSettings.GetMouseSetting(KEY_MOUSE_RIGHT, 1);
            if (nKeyRight == -1)
                nKeyRight = m_cInputSettings.GetMouseSetting(KEY_MOUSE_RIGHT, 2);
            int nKeyMiddle = m_cInputSettings.GetMouseSetting(KEY_MOUSE_MIDDLE, 1);
            if (nKeyMiddle == -1)
                nKeyMiddle = m_cInputSettings.GetMouseSetting(KEY_MOUSE_MIDDLE, 2);
            if ((g_MouseState->rgbButtons[0] & 0x80) && nKeyLeft > -1)
                m_cState.Gamepad.bAnalogButtons[nKeyLeft] = 0xFF;
            if ((g_MouseState->rgbButtons[1] & 0x80) && nKeyRight > -1)
                m_cState.Gamepad.bAnalogButtons[nKeyRight] = 0xFF;
            if ((g_MouseState->rgbButtons[2] & 0x80) && nKeyMiddle > -1)
                m_cState.Gamepad.bAnalogButtons[nKeyMiddle] = 0xFF;
        }
        m_cState.Gamepad.sMouseWheel = (short)(g_MouseState->lZ / g_MouseWheelGranularity);
        if (!bGUI || g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
        {
            if (g_MouseState->lZ > 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER] = 0xFF;
            if (g_MouseState->lZ < 0)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER] = 0xFF;
        }
    }
    else
    {
        g_MouseState = NULL;
        g_CursorShown = false;
    }

    if (m_pJoystick)
    {
        DIJOYSTATE* pJoyState = m_pJoyState;
        g_JoyState = pJoyState;
        m_cInputSettings.UpdateJoyState(pJoyState);
        memcpy(&g_PrevJoyState, g_JoyState, sizeof(g_PrevJoyState));
        if (m_cInputSettings.m_anJoystick[JOYACTION_MOVE_X] != -1)
        {
            short nAxis = *(short*)((char*)pJoyState + m_cInputSettings.m_anJoystick[JOYACTION_MOVE_X]);
            if (nAxis < -THUMB_DEAD_ZONE || nAxis > THUMB_DEAD_ZONE)
            {
                if (m_cState.Gamepad.sThumbLX + nAxis > THUMB_MAX)
                    m_cState.Gamepad.sThumbLX = THUMB_MAX;
                else if (m_cState.Gamepad.sThumbLX + nAxis < -THUMB_MAX + 1)
                    m_cState.Gamepad.sThumbLX = -THUMB_MAX + 1;
                else
                    m_cState.Gamepad.sThumbLX += nAxis;
            }
        }
        if (m_cInputSettings.m_anJoystick[JOYACTION_MOVE_Y] != -1)
        {
            short nAxis = *(short*)((char*)pJoyState + m_cInputSettings.m_anJoystick[JOYACTION_MOVE_Y]);
            if (nAxis < -THUMB_DEAD_ZONE || nAxis > THUMB_DEAD_ZONE)
            {
                if (m_cState.Gamepad.sThumbLY - nAxis > THUMB_MAX)
                    m_cState.Gamepad.sThumbLY = THUMB_MAX;
                else if (m_cState.Gamepad.sThumbLY - nAxis < -THUMB_MAX + 1)
                    m_cState.Gamepad.sThumbLY = -THUMB_MAX + 1;
                else
                    m_cState.Gamepad.sThumbLY -= nAxis;
            }
        }
        if (m_cInputSettings.m_anJoystick[JOYACTION_LOOK_X] != -1)
        {
            short nAxis = *(short*)((char*)pJoyState + m_cInputSettings.m_anJoystick[JOYACTION_LOOK_X]);
            if (nAxis < -THUMB_DEAD_ZONE || nAxis > THUMB_DEAD_ZONE)
            {
                if (m_cState.Gamepad.sThumbRX + nAxis > THUMB_MAX)
                    m_cState.Gamepad.sThumbRX = THUMB_MAX;
                else if (m_cState.Gamepad.sThumbRX + nAxis < -THUMB_MAX + 1)
                    m_cState.Gamepad.sThumbRX = -THUMB_MAX + 1;
                else
                    m_cState.Gamepad.sThumbRX += nAxis;
            }
        }
        if (m_cInputSettings.m_anJoystick[JOYACTION_LOOK_Y] != -1)
        {
            short nAxis = *(short*)((char*)pJoyState + m_cInputSettings.m_anJoystick[JOYACTION_LOOK_Y]);
            if (nAxis < -THUMB_DEAD_ZONE || nAxis > THUMB_DEAD_ZONE)
            {
                if (m_cState.Gamepad.sThumbRY - nAxis > THUMB_MAX)
                    m_cState.Gamepad.sThumbRY = THUMB_MAX;
                else if (m_cState.Gamepad.sThumbRY - nAxis < -THUMB_MAX + 1)
                    m_cState.Gamepad.sThumbRY = -THUMB_MAX + 1;
                else
                    m_cState.Gamepad.sThumbRY -= nAxis;
            }
        }
        if (m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_1] == DIJOFS_POV(0))
        {
            long nPOV = *(long*)((char*)pJoyState + DIJOFS_POV(0));
            if (LOWORD(nPOV) != 0xFFFF)
            {
                if (nPOV == 0)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_UP;
                else if (nPOV == 4500)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_RIGHT;
                else if (nPOV == 9000)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_RIGHT;
                else if (nPOV == 13500)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_RIGHT | XINPUT_GAMEPAD_DPAD_DOWN;
                else if (nPOV == 18000)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_DOWN;
                else if (nPOV == 22500)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT;
                else if (nPOV == 27000)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_LEFT;
                else if (nPOV == 31500)
                    m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_UP;
            }
        }
        else if (m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_1] == DIJOFS_RX && m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_2] == DIJOFS_RX && m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_4] == DIJOFS_SLIDER(0) && m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_3] == DIJOFS_SLIDER(0))
        {
            if (*(short*)((char*)pJoyState + DIJOFS_RX) < -THUMB_MAX * 0.2f)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_UP;
            if (*(short*)((char*)pJoyState + DIJOFS_RX) > THUMB_MAX * 0.2f)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_DOWN;
            if (*(short*)((char*)pJoyState + DIJOFS_SLIDER(0)) < -THUMB_MAX * 0.2f)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_LEFT;
            if (*(short*)((char*)pJoyState + DIJOFS_SLIDER(0)) > THUMB_MAX * 0.2f)
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_RIGHT;
        }
        else
        {
            if (m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_1] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_1]] & 0x80))
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_UP;
            if (m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_2] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_2]] & 0x80))
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_DOWN;
            if (m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_3] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_3]] & 0x80))
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_LEFT;
            if (m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_4] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_4]] & 0x80))
                m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_DPAD_RIGHT;
        }
        if (m_cInputSettings.m_anJoystick[JOYACTION_ATTACK] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_ATTACK]] & 0x80))
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_A] = 0xFF;
        if (m_cInputSettings.m_anJoystick[JOYACTION_BLOCK] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_BLOCK]] & 0x80))
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_B] = 0xFF;
        if (m_cInputSettings.m_anJoystick[JOYACTION_STRONG_ATTACK] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_STRONG_ATTACK]] & 0x80))
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_X] = 0xFF;
        if (m_cInputSettings.m_anJoystick[JOYACTION_FOCUS] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_FOCUS]] & 0x80))
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_Y] = 0xFF;
        if (m_cInputSettings.m_anJoystick[JOYACTION_CHI_STRIKE] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_CHI_STRIKE]] & 0x80))
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_BLACK] = 0xFF;
        if (m_cInputSettings.m_anJoystick[JOYACTION_CHI_HEAL] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_CHI_HEAL]] & 0x80))
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_WHITE] = 0xFF;
        if (m_cInputSettings.m_anJoystick[JOYACTION_TARGET_LEFT] != -1)
        {
            if (m_cInputSettings.m_anJoystick[JOYACTION_TARGET_LEFT] == DIJOFS_RZ)
            {
                if (g_JoyState->lZ > 0x5C00 && g_JoyState->lZ < 0xEFFF)
                    m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER] = 0xFF;
            }
            else if (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_TARGET_LEFT]] & 0x80)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER] = 0xFF;
        }
        if (m_cInputSettings.m_anJoystick[JOYACTION_TARGET_RIGHT] != -1)
        {
            if (m_cInputSettings.m_anJoystick[JOYACTION_TARGET_RIGHT] == DIJOFS_RZ)
            {
                if ((DWORD)g_JoyState->lZ < 0xFFFFA400 && (DWORD)g_JoyState->lZ > 0xFFFF0000)
                    m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER] = 0xFF;
            }
            else if (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_TARGET_RIGHT]] & 0x80)
                m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER] = 0xFF;
        }
        if (m_cInputSettings.m_anJoystick[JOYACTION_MENU] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_MENU]] & 0x80))
            m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_START;
        if (m_cInputSettings.m_anJoystick[JOYACTION_COMBAT_PAUSE] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_COMBAT_PAUSE]] & 0x80))
            m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_BACK;
        if (m_cInputSettings.m_anJoystick[JOYACTION_NO_TARGET] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_NO_TARGET]] & 0x80))
        {
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_LEFT_TRIGGER] = 0xFF;
            m_cState.Gamepad.bAnalogButtons[XINPUT_GAMEPAD_RIGHT_TRIGGER] = 0xFF;
        }
        if (m_cInputSettings.m_anOptions[INPUT_OPTION_FREE_LOOK] && m_cInputSettings.m_anJoystick[JOYACTION_FREE_LOOK] != -1 && (((char*)pJoyState)[m_cInputSettings.m_anJoystick[JOYACTION_FREE_LOOK]] & 0x80))
            m_cState.Gamepad.wButtons |= XINPUT_GAMEPAD_RIGHT_THUMB;
    }

    int nDevice = m_cInputSettings.GetLastUsedDevice();
    if (nDevice == INPUT_DEVICE_KEYBOARD_MOUSE)
    {
        if (g_pExoBase && g_pExoBase->GetTlkTable())
        {
            g_pExoBase->GetTlkTable()->SetDevice(CTlkTable::INPUT_DEVICE_KEYBOARD);
            return TRUE;
        }
    }
    else if (nDevice == INPUT_DEVICE_JOYSTICK)
    {
        if (!g_pExoBase || !g_pExoBase->GetTlkTable())
        {
            return TRUE;
        }
        g_pExoBase->GetTlkTable()->SetDevice(CTlkTable::INPUT_DEVICE_GAMEPAD);
    }
    return TRUE;
    }
    return FALSE;
}

// Widens the range each stick axis has shown, and narrows its dead zone once it went from side to side
void CXbGamepad::Calibrate()
{
    if (!m_pReserved13072[0][2])
    {
        if (m_cState.Gamepad.sThumbLX > m_pReserved13072[0][1])
            m_pReserved13072[0][1] = m_cState.Gamepad.sThumbLX;
        if (m_cState.Gamepad.sThumbLX < m_pReserved13072[0][0])
            m_pReserved13072[0][0] = m_cState.Gamepad.sThumbLX;
        if (m_pReserved13072[0][1] >= 32767 * 0.8f && m_pReserved13072[0][0] <= -32768 * 0.8f)
        {
            m_fDeadZoneLX = 0.35f;
            m_pReserved13072[0][2] = TRUE;
        }
    }
    if (!m_pReserved13072[1][2])
    {
        if (m_cState.Gamepad.sThumbLY > m_pReserved13072[1][1])
            m_pReserved13072[1][1] = m_cState.Gamepad.sThumbLY;
        if (m_cState.Gamepad.sThumbLY < m_pReserved13072[1][0])
            m_pReserved13072[1][0] = m_cState.Gamepad.sThumbLY;
        if (m_pReserved13072[1][1] >= 32767 * 0.8f && m_pReserved13072[1][0] <= -32768 * 0.8f)
        {
            m_fDeadZoneLY = 0.35f;
            m_pReserved13072[1][2] = TRUE;
        }
    }
    if (!m_pReserved13072[2][2])
    {
        if (m_cState.Gamepad.sThumbRX > m_pReserved13072[2][1])
            m_pReserved13072[2][1] = m_cState.Gamepad.sThumbRX;
        if (m_cState.Gamepad.sThumbRX < m_pReserved13072[2][0])
            m_pReserved13072[2][0] = m_cState.Gamepad.sThumbRX;
        if (m_pReserved13072[2][1] >= 32767 * 0.8f && m_pReserved13072[2][0] <= -32768 * 0.8f)
        {
            m_fDeadZoneRX = 0.35f;
            m_pReserved13072[2][2] = TRUE;
        }
    }
    if (!m_pReserved13072[3][2])
    {
        if (m_cState.Gamepad.sThumbRY > m_pReserved13072[3][1])
            m_pReserved13072[3][1] = m_cState.Gamepad.sThumbRY;
        if (m_cState.Gamepad.sThumbRY < m_pReserved13072[3][0])
            m_pReserved13072[3][0] = m_cState.Gamepad.sThumbRY;
        if (m_pReserved13072[3][1] >= 32767 * 0.8f && m_pReserved13072[3][0] <= -32768 * 0.8f)
        {
            m_fDeadZoneRY = 0.35f;
            m_pReserved13072[3][2] = TRUE;
        }
    }
}

// PC 0x006689B0
void CXbGamepad::SetRumble(unsigned char nMotor, float fMagnitude, unsigned long nDuration)
{
    if ((WORD)(fMagnitude * 65535.0f) > RUMBLE_THRESHOLD)
    {
        CXbInput* pInput = g_pAppBase ? &g_pAppBase->m_cXbInput : NULL;
        if (pInput)
        {
            switch (nMotor)
            {
                case RUMBLE_LEFT_MOTOR:
                    m_nLeftDuration += nDuration;
                    break;
                case RUMBLE_RIGHT_MOTOR:
                    m_nRightDuration += nDuration;
                    break;
            }
            if (bIs360Controller)
            {
                XINPUT_VIBRATION cVibration;
                memset(&cVibration, 0, sizeof(cVibration));
                if (nMotor == RUMBLE_LEFT_MOTOR)
                    cVibration.wLeftMotorSpeed = (WORD)(fMagnitude * 65335.0f);
                else if (nMotor == RUMBLE_RIGHT_MOTOR)
                    cVibration.wRightMotorSpeed = (WORD)(fMagnitude * 65335.0f);
                XInputSetState(0, &cVibration);
            }
            else
            {
                IDirectInputEffect* pEffect = g_pAppBase->m_cXbInput.m_pEffect;
                if (pEffect && pEffect->Start(1, 0) < 0)
                    RenderSystem::Log("Rumble could not be started!\n");
            }
        }
    }
}

// PC 0x00668AA0
void CXbGamepad::DoRumble()
{
    DWORD nTime = GetTickCount();
    if (nTime - m_nLeftStartTime > m_nLeftDuration)
    {
        m_nLeftDuration = 0;
        m_nLeftStartTime = -1;
        if (bIs360Controller)
        {
            XINPUT_VIBRATION cVibration;
            memset(&cVibration, 0, sizeof(cVibration));
            XInputSetState(0, &cVibration);
        }
        else if (g_pAppBase && &g_pAppBase->m_cXbInput)
        {
            IDirectInputEffect* pEffect = g_pAppBase->m_cXbInput.m_pEffect;
            if (pEffect)
                pEffect->Stop();
        }
    }
    if (nTime - m_nRightStartTime > m_nRightDuration)
    {
        m_nRightDuration = 0;
        m_nRightStartTime = -1;
        if (bIs360Controller)
        {
            XINPUT_VIBRATION cVibration;
            memset(&cVibration, 0, sizeof(cVibration));
            XInputSetState(0, &cVibration);
        }
        else if (g_pAppBase && &g_pAppBase->m_cXbInput)
        {
            IDirectInputEffect* pEffect = g_pAppBase->m_cXbInput.m_pEffect;
            if (pEffect)
                pEffect->Stop();
        }
    }
}

// PC 0x00668B70
void CXbGamepad::StopRumble()
{
    if (bIs360Controller)
    {
        XINPUT_VIBRATION cVibration;
        memset(&cVibration, 0, sizeof(cVibration));
        XInputSetState(0, &cVibration);
    }
    else if (g_pAppBase && &g_pAppBase->m_cXbInput)
    {
        IDirectInputEffect* pEffect = g_pAppBase->m_cXbInput.m_pEffect;
        if (pEffect)
            pEffect->Stop();
    }
    m_nLeftStartTime = -1;
    m_nRightStartTime = -1;
    m_nLeftDuration = 0;
    m_nRightDuration = 0;
}

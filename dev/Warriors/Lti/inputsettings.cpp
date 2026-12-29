// inputsettings.cpp: the key, mouse and joystick settings of the PC build
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exobase.h"
#include "exotlktable.h"
#include "inputsettings.h"
#include "Lti/SettingsSerializer.h"

#define INPUTSETTINGS_DEBUG     0

#define STRREF_NO_KEY           130287

#define JOYSTICK_XBOX360        11
#define JOYSTICK_XBOX360_B      12

// The keys of an action: the game shell's, the first and the second one.
static const int s_anDefaultKeys[NUM_KEY_ACTIONS][NUM_KEY_SETTINGS] =
{
    { 0, DIK_W, DIK_UP },
    { 0, DIK_S, DIK_DOWN },
    { 0, DIK_A, DIK_LEFT },
    { 0, DIK_D, DIK_RIGHT },
    { 0, KEY_MOUSE_LEFT, DIK_COMMA },
    { 0, DIK_SPACE, KEY_MOUSE_MIDDLE },
    { 0, KEY_MOUSE_RIGHT, DIK_PERIOD },
    { 0, DIK_F, 0 },
    { 0, DIK_E, 0 },
    { 0, DIK_LSHIFT, 0 },
    { 0, DIK_Q, DIK_END },
    { 0, DIK_TAB, DIK_HOME },
    { 0, DIK_P, DIK_RETURN },
    { 0, DIK_ESCAPE, 0 },
    { 0, DIK_T, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, DIK_1, DIK_NUMPAD1 },
    { 0, DIK_2, DIK_NUMPAD2 },
    { 0, DIK_3, DIK_NUMPAD3 },
    { 0, DIK_4, DIK_NUMPAD4 },
    { 0, DIK_5, DIK_NUMPAD5 },
    { 0, DIK_6, DIK_NUMPAD6 },
    { 0, DIK_7, DIK_NUMPAD7 },
    { 0, DIK_8, DIK_NUMPAD8 },
    { 0, DIK_9, DIK_NUMPAD9 },
    { 0, DIK_0, DIK_NUMPAD0 },
    { 0, DIK_LCONTROL, 0 },
    { 0, DIK_I, 0 },
    { 0, DIK_SYSRQ, 0 },
    { 0, DIK_H, 0 },
    { 0, DIK_J, 0 },
    { 0, DIK_M, 0 },
    { 0, DIK_F9, 0 },
    { 0, DIK_F5, 0 },
    { 0, 0, 0 },
};

const InputOptionInfo g_aInputOptions[NUM_INPUT_OPTIONS] =
{
    { 130147, 0, 0, 1 },
    { 130553, 5, 1, 10 },
    { 130554, 5, 1, 10 },
    { 130150, 0, 0, 2 },
    { 130151, 2, 0, 10 },
    { 130567, 0, 0, 1 },
    { 130555, 0, 0, 1 },
};

static const int s_anActionStrRefs[NUM_KEY_ACTIONS][NUM_KEY_SETTINGS] =
{
    { 130556, 130556, 130556 },
    { 130557, 130557, 130557 },
    { 130558, 130558, 130558 },
    { 130559, 130559, 130559 },
    { 130560, 130560, 130560 },
    { 235, 235, 235 },
    { 130561, 130561, 130561 },
    { 237, 237, 237 },
    { 130562, 130562, 130562 },
    { 378, 378, 378 },
    { 130563, 130563, 130563 },
    { 130564, 130564, 130564 },
    { 130565, 130565, 130565 },
    { 130566, 130566, 130566 },
    { 130568, 130568, 130568 },
    { 130569, 130569, 130569 },
    { 130570, 130570, 130570 },
    { 130573, 130573, 130573 },
    { 130574, 130574, 130574 },
    { 130575, 130575, 130575 },
    { 130576, 130576, 130576 },
    { 130577, 130577, 130577 },
    { 130578, 130578, 130578 },
    { 130579, 130579, 130579 },
    { 130580, 130580, 130580 },
    { 130581, 130581, 130581 },
    { 130582, 130582, 130582 },
    { 130583, 130583, 130583 },
    { 122770, 122770, 122770 },
    { 130586, 130586, 130586 },
    { 130588, 130588, 130588 },
    { 130589, 130589, 130589 },
    { 130590, 130590, 130590 },
    { 130591, 130591, 130591 },
    { 130592, 130592, 130592 },
    { 130567, 130567, 130567 },
};

// What the known controllers start with.
extern const JoystickInfo g_aJoysticks[NUM_JOYSTICKS] =
{
    { "Unknown Controller",
      { 0, 4, 8, 20, 58, 59, 32, 32, 32, 32, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57 } },
    { "Logitech Dual Action",
      { 0, 4, 8, 20, 57, 56, 32, 32, 32, 32, 49, 48, 50, 51, 52, 53, 54, 55, 58, 59 } },
    { "AxisPad",
      { 0, 4, 8, 20, 59, 58, 32, 32, 32, 32, 50, 48, 51, 49, 52, 53, 54, 55, 56, 57 } },
    { "GGE908 PC Recoil Pad",
      { 0, 4, 20, 8, 57, 56, 32, 32, 32, 32, 50, 51, 49, 48, 52, 53, 54, 55, 58, 59 } },
    { "Game Elements Wireless Controller",
      { 0, 4, 20, 8, 57, 56, 32, 32, 32, 32, 50, 51, 49, 48, 52, 53, 54, 55, 58, 59 } },
    { "Logitech Cordless RumblePad 2",
      { 0, 4, 8, 20, 57, 56, 32, 32, 32, 32, 49, 48, 50, 51, 52, 53, 54, 55, 58, 59 } },
    { "Logitech RumblePad 2 USB",
      { 0, 4, 8, 20, 57, 56, 32, 32, 32, 32, 49, 50, 48, 51, 52, 53, 54, 55, 58, 59 } },
    { "Eliminator AfterShock   ",
      { 0, 4, 20, 8, 57, 56, 12, 12, 24, 24, 49, 50, 48, 51, 52, 53, 54, 55, 58, 59 } },
    { "Thrustmaster FireStorm(TM) Dual Power Gamepad",
      { 0, 4, 20, 24, 56, 53, 32, 32, 32, 32, 48, 50, 49, 51, 57, 58, 52, 54, 59, 60 } },
    { "Logitech WingMan RumblePad USB",
      { 0, 4, 20, 24, 56, 57, 32, 32, 32, 32, 48, 49, 51, 52, 53, 50, 54, 55, 59, 60 } },
    { "Logitech Cordless RumblePad 2 USB",
      { 0, 4, 8, 20, 57, 56, 32, 32, 32, 32, 49, 50, 48, 51, 52, 53, 54, 55, 58, 59 } },
    { "XBOX 360 For Windows (Controller)",
      { 0, 4, 12, 16, 55, 54, 32, 44, 40, 36, 48, 49, 50, 51, 53, 52, 58, 59, 56, 57 } },
    { "Controller (XBOX 360 For Windows)",
      { 0, 4, 12, 16, 55, 54, 32, 44, 40, 36, 48, 49, 50, 51, 53, 52, 58, 59, 56, 57 } },
    { "WingMan RumblePad",
      { 0, 4, 20, 24, 56, 57, 32, 32, 32, 32, 48, 49, 51, 52, 53, 50, 54, 55, 59, 60 } },
    { "4 axis 13 button gamepad with hat switch",
      { 0, 4, 20, 8, 58, 56, 32, 32, 32, 32, 48, 49, 50, 51, 54, 52, 53, 55, 60, 59 } },
    { "2 axis 10 button gamepad",
      { 0, 4, 20, 8, 57, 56, 32, 32, 32, 32, 48, 49, 50, 51, 54, 52, 53, 55, 60, 59 } },
};

static const int s_anJoystickActionStrRefs[NUM_JOYSTICK_ACTIONS] =
{
    130640, 130641, 130642, 130643, 27661, 130565, 130573, 130574, 130575, 130576,
    130560, 235, 130561, 237, 236, 378, 184, 177, 130568, 130567,
};

static const int s_anJoystickSettingStrRefs[NUM_JOYSTICK_SETTINGS] =
{
    130596, 130597, 130598, 130599, 130600, 130601, 130602, 130603, 130604, 130605,
    130606, 130607, 130608, 130609, 130610, 130611, 130612, 130613, 130614, 130615,
    130616, 130617, 130618, 130619, 130620, 130621, 130622, 130623, 130624, 130625,
    130626, 130627, 130628, 130629, 130630, 130631, 130632, 130633, 130634, 130635,
    130636, 130637, 130638, 130639,
};

int DIK_to_STR[NUM_KEYS] =
{
    130287, 130288, 130289, 130290, 130291, 130292, 130293, 130294, 130295, 130296,
    130297, 130298, 130299, 130300, 130301, 130302, 130303, 130304, 130305, 130306,
    130307, 130308, 130309, 130310, 130311, 130312, 130313, 130314, 130315, 130316,
    130317, 130318, 130319, 130320, 130321, 130322, 130323, 130324, 130325, 130326,
    130327, 130328, 130329, 130330, 130331, 130332, 130333, 130334, 130335, 130336,
    130337, 130338, 130339, 130340, 130341, 130342, 130343, 130344, 130345, 130346,
    130347, 130348, 130349, 130350, 130351, 130352, 130353, 130354, 130355, 130356,
    130357, 130358, 130359, 130360, 130361, 130362, 130363, 130364, 130365, 130366,
    130367, 130368, 130369, 130370, 130371, 130372, 130373, 130374, 130375, 130376,
    130377, 130378, 130379, 130380, 130381, 130382, 130383, 130384, 130385, 130386,
    130387, 130388, 130389, 130390, 130391, 130392, 130393, 130394, 130395, 130396,
    130397, 130398, 130399, 130400, 130401, 130402, 130403, 130404, 130405, 130406,
    130407, 130408, 130409, 130410, 130411, 130412, 130413, 130414, 130415, 130416,
    130417, 130418, 130419, 130420, 130421, 130422, 130423, 130424, 130425, 130426,
    130427, 130428, 130429, 130430, 130431, 130432, 130433, 130434, 130435, 130436,
    130437, 130438, 130439, 130440, 130441, 130442, 130443, 130444, 130445, 130446,
    130447, 130448, 130449, 130450, 130451, 130452, 130453, 130454, 130455, 130456,
    130457, 130458, 130459, 130460, 130461, 130462, 130463, 130464, 130465, 130466,
    130467, 130468, 130469, 130470, 130471, 130472, 130473, 130474, 130475, 130476,
    130477, 130478, 130479, 130480, 130481, 130482, 130483, 130484, 130485, 130486,
    130487, 130488, 130489, 130490, 130491, 130492, 130493, 130494, 130495, 130496,
    130497, 130498, 130499, 130500, 130501, 130502, 130503, 130504, 130505, 130506,
    130507, 130508, 130509, 130510, 130511, 130512, 130513, 130514, 130515, 130516,
    130517, 130518, 130519, 130520, 130521, 130522, 130523, 130524, 130525, 130526,
    130527, 130528, 130529, 130530, 130531, 130532, 130533, 130534, 130535, 130536,
    130537, 130538, 130539, 130540, 130541, 130542, 130543, 130544, 130545, 130546,
    130547, 130548, 130549, 130550, 130551, 130552,
};

const char* config_names[NUM_KEY_SETTINGS] =
{
    "Shell", "Config1", "Config2",
};

const char* joystick_action[NUM_JOYSTICK_ACTIONS] =
{
    "Movement L/R", "Movement U/D", "Look L/R", "Look U/D",
    "Menu", "Combat Pause", "Fight Style 1", "Fight Style 2",
    "Fight Style 3", "Fight Style 4", "Attack", "Block",
    "Strong Attack", "Focus", "Chi Strike", "Chi Heal",
    "Target Left", "Target Right", "No Target", "Free Look",
};

const char* DIJ_to_STR_def[NUM_JOYSTICK_SETTINGS] =
{
    "Left StickX", "Left StickY", "Left StickZ", "Right StickX",
    "Right StickY", "Right StickZ", "First Slider", "Second Slider",
    "Hat 1", "Hat 2", "Hat 3", "Hat 4",
    "Button 1", "Button 2", "Button 3", "Button 4",
    "Button 5", "Button 6", "Button 7", "Button 8",
    "Button 9", "Button 10", "Button 11", "Button 12",
    "Button 13", "Button 14", "Button 15", "Button 16",
    "Button 17", "Button 18", "Button 19", "Button 20",
    "Button 21", "Button 22", "Button 23", "Button 24",
    "Button 25", "Button 26", "Button 27", "Button 28",
    "Button 29", "Button 30", "Button 31", "Button 32",
};

int STR_to_DIJ[NUM_JOYSTICK_SETTINGS] =
{
    0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
    60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 74, 75, 76, 77, 78, 79,
};

// The names on the buttons of the known controllers.
const char* CtrlMapEasyNames[NUM_JOYSTICKS][NUM_JOYSTICK_SETTINGS] =
{
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "A", "B", "C", "X", "Y", "Z", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "A", "B", "X", "Y", "Left Button", "Right Button", "Back", "Start", "Left Stick", "Right Stick", "Left Trigger", "Right Trigger",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "A", "B", "X", "Y", "Left Button", "Right Button", "Back", "Start", "Left Stick", "Right Stick", "Left Trigger", "Right Trigger",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "A", "B", "C", "X", "Y", "Z", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "T3", "T4", "T1", "T2", "ESC", "MOUSE", "ENTER", "Right Stick",
        "Left Stick", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
    {
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "T3", "T4", "T1", "T2", "ESC", "ENTER", "", "",
        "", "", "", "", "", "", "", "", "", "", "", "",
        "", "", "", "", "", "", "", "",
    },
};

int joystick_button_strrefs[NUM_BUTTON_NAMES] =
{
    130700, 130701, 130702, 130703, 130704, 130705, 130706,
    130707, 130708, 130709, 130710, 130711, 130712, 130713,
    130714, 130715, 130716, 130717, 130718, 130719, 130720,
};

const char* joystick_button_names[NUM_BUTTON_NAMES] =
{
    "A", "B", "C", "X", "Y", "Z", "Left Button",
    "Right Button", "Left Trigger", "Right Trigger", "Left Stick", "Right Stick", "Back", "Start",
    "ESC", "MOUSE", "ENTER", "T1", "T2", "T3", "T4",
};
// The controller in use, a row of g_aJoysticks.
int nWhichController = -1;
// The two triggers of the controller share one axis.
bool bIs360Controller;

// PC 0x005E5400
InputSettings::~InputSettings()
{
}

void InputSettings::CopyKeyConfig(InputSettings* pSettings)
{
    memcpy(m_anKeys, pSettings->m_anKeys, sizeof(m_anKeys));
}

// PC 0x00594170
void InputSettings::CopyOptions(InputSettings* pSettings)
{
    memcpy(m_anOptions, pSettings->m_anOptions, sizeof(m_anOptions));
}

// PC 0x00594F70
void InputSettings::Load()
{
    int i;
    memset(m_anKeys, 0, sizeof(m_anKeys));
    for (i = 0; i < NUM_JOYSTICK_SETTINGS; i++)
        strcpy(m_aszButtonNames[i], DIJ_to_STR_def[i]);
    for (int nSetting = 1; nSetting < NUM_KEY_SETTINGS; nSetting++)
    {
        for (i = 0; i < NUM_KEY_ACTIONS; i++)
        {
            char szKey[80];
            char* szSetting;
            m_anKeys[i][nSetting] = s_anDefaultKeys[i][nSetting];
            bool bShift = false;
            if (INPUTSETTINGS_DEBUG)
            {
                sprintf(szKey, "%s: %s: %s\n", CExoString(DIK_to_STR[s_anDefaultKeys[i][nSetting]]).CStr(), CExoString(s_anActionStrRefs[i][nSetting]).CStr(), CExoString(i).CStr());
                OutputDebugString(szKey);
            }
            {
                STR_RES strSetting;
                STR_RES strAction;
                CTlkTable* pActionTable = g_pExoBase->GetTlkTable();
                pActionTable->Fetch(s_anActionStrRefs[i][nSetting], strAction, 0, TRUE, TRUE);
                STR_RES strKey;
                CTlkTable* pKeyTable = g_pExoBase->GetTlkTable();
                pKeyTable->Fetch(DIK_to_STR[s_anDefaultKeys[i][nSetting]], strKey, 0, TRUE, TRUE);
                szSetting = SettingsSerializer::GetSetting(config_names[nSetting], strAction.m_sString.CStr(), strKey.m_sString.CStr(), false, false);
            }
            if (strnicmp("SHIFT", szSetting, 5) == 0)
            {
                char szDelimiter[2];
                bShift = true;
                strcpy(szDelimiter, "+");
                strtok(szSetting, szDelimiter);
                char* szToken = strtok(NULL, szDelimiter);
                if (szToken)
                {
                    strcpy(szKey, szToken);
                    szSetting = szKey;
                }
                else
                {
                    m_anKeys[i][nSetting] = 0;
                    szSetting = NULL;
                }
            }
            int nKey;
            for (nKey = 0; nKey < 256; nKey++)
            {
                STR_RES strRes;
                CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
                pTlkTable->Fetch(DIK_to_STR[nKey], strRes, 0, TRUE, TRUE);
                if (szSetting && stricmp(strRes.m_sString.CStr(), szSetting) == 0)
                {
                    // a key does one thing only
                    for (int nOther = 1; nOther < NUM_KEY_SETTINGS; nOther++)
                    {
                        for (int j = 0; j < i; j++)
                        {
                            if (m_anKeys[j][nOther] == nKey && !bShift)
                            {
                                m_anKeys[i][nSetting] = 0;
                                goto KeyFound;
                            }
                        }
                    }
                    m_anKeys[i][nSetting] = nKey;
KeyFound:
                    break;
                }
            }
            if (nKey == 255)
                m_anKeys[i][nSetting] = 0;
        }
    }
    for (i = 0; i < NUM_INPUT_OPTIONS; i++)
    {
        STR_RES strRes;
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(g_aInputOptions[i].m_nStrRef, strRes, 0, FALSE, TRUE);
        m_anOptions[i] = SettingsSerializer::GetSetting("InputOptions", strRes.m_sString.CStr(), g_aInputOptions[i].m_nDefault, false, false);
        m_anOptions[i] = m_anOptions[i] < g_aInputOptions[i].m_nMin ? g_aInputOptions[i].m_nMin :
                         m_anOptions[i] > g_aInputOptions[i].m_nMax ? g_aInputOptions[i].m_nMax : m_anOptions[i];
    }
    Save();
}

// PC 0x00595340
void InputSettings::LoadJoystick(char* szJoystick)
{
    nWhichController = 0;
    for (int i = 0; i < NUM_JOYSTICKS; i++)
    {
        if (stricmp(g_aJoysticks[i].m_szName, szJoystick) == 0)
        {
            nWhichController = i;
            break;
        }
    }
    if (nWhichController == JOYSTICK_XBOX360 || nWhichController == JOYSTICK_XBOX360_B)
        bIs360Controller = true;
    strcpy(m_szJoystick, szJoystick);
    for (int nAction = 0; nAction < NUM_JOYSTICK_ACTIONS; nAction++)
    {
        char* szSetting = SettingsSerializer::GetSetting(szJoystick, joystick_action[nAction],
                                                         DIJ_to_STR_def[GetDIJtoSTR(g_aJoysticks[nWhichController].m_anSettings[nAction])],
                                                         false, false);
        BOOL bFound = FALSE;
        if (stricmp(szSetting, "-") != 0)
        {
            for (int i = 0; i < sizeof(DIJ_to_STR_def) / sizeof(DIJ_to_STR_def[0]); i++)
            {
                char szName[128];
                sprintf(szName, "%s", DIJ_to_STR_def[i]);
                if (stricmp(szSetting, szName) == 0)
                {
                    m_anJoystick[nAction] = STR_to_DIJ[i];
                    bFound = TRUE;
                    break;
                }
            }
        }
        if (!bFound)
        {
            m_anJoystick[nAction] = -1;
        }
    }
    m_bJoystickLoaded = TRUE;
    SaveJoystick();
}

// PC 0x00594190
int InputSettings::GetDIJtoSTR(int nOffset)
{
    if (nOffset >= DIJOFS_BUTTON0 && nOffset <= DIJOFS_BUTTON31)
        return nOffset - DIJOFS_BUTTON0 + 12;
    if (nOffset == DIJOFS_POV(0))
        return 8;
    if (nOffset == DIJOFS_POV(1))
        return 9;
    if (nOffset == DIJOFS_POV(2))
        return 10;
    if (nOffset == DIJOFS_POV(3))
        return 11;
    if (nOffset == DIJOFS_SLIDER(0))
        return 6;
    if (nOffset == DIJOFS_SLIDER(1))
        return 7;
    if (nOffset == DIJOFS_X)
        return 0;
    if (nOffset == DIJOFS_Y)
        return 1;
    if (nOffset == DIJOFS_Z)
        return 2;
    if (nOffset == DIJOFS_RX)
        return 3;
    if (nOffset == DIJOFS_RY)
        return 4;
    if (nOffset == DIJOFS_RZ)
        return 5;
    return 0;
}

// PC 0x00594240
int InputSettings::GetKeySetting(int nAction, int nSetting)
{
    return m_anKeys[nAction][nSetting];
}

int InputSettings::GetSafeKeySetting(int nAction, int nSetting)
{
    return m_anKeys[nAction][nSetting];
}

int InputSettings::GetDefaultSafeKeySetting(int nAction, int nSetting)
{
    return s_anDefaultKeys[nAction][nSetting];
}

// PC 0x00594260
int InputSettings::GetDefaultKeySetting(int nAction, int nSetting)
{
    return s_anDefaultKeys[nAction][nSetting];
}

// PC 0x00594280
int InputSettings::GetMouseSetting(int nKey, int nSetting)
{
    for (int i = 0; i < NUM_KEY_ACTIONS; i++)
    {
        if (nKey == m_anKeys[i][nSetting])
        {
            if (i >= 4 && i <= 11)
                return i - 4;
            return -1;
        }
    }
    return -1;
}

int InputSettings::GetDefaultMouseSetting(int nKey, int nSetting)
{
    for (int i = 0; i < NUM_KEY_ACTIONS; i++)
    {
        if (nKey == s_anDefaultKeys[i][nSetting])
        {
            if (i >= 4 && i <= 11)
                return i - 4;
            return -1;
        }
    }
    return -1;
}

// PC 0x005942C0
const char* InputSettings::GetKeySettingName(int nAction, int nSetting, char* szName)
{
    int nKey = m_anKeys[nAction][nSetting];
    if (nKey < NUM_KEYS)
    {
        if (INPUTSETTINGS_DEBUG)
        {
            OutputDebugString(CExoString(nKey).CStr());
        }
        STR_RES strRes;
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(DIK_to_STR[nKey], strRes, 0, TRUE, TRUE);
        strcpy(szName, strRes.m_sString.CStr());
        return strRes.m_sString.CStr();
    }
    return NULL;
}

// PC 0x00594390
char* InputSettings::GetKeyName(int nKey, char* szName)
{
    if (nKey >= 0 && nKey < NUM_KEYS)
    {
        STR_RES strRes;
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(DIK_to_STR[nKey], strRes, 0, TRUE, TRUE);
        strcpy(szName, strRes.m_sString.CStr());
        return szName;
    }
    if (INPUTSETTINGS_DEBUG)
    {
        OutputDebugString(CExoString(nKey).CStr());
    }
    strcpy(szName, "INVALID");
    return szName;
}

// PC 0x00594460
void InputSettings::GetActionName(int nAction, char* szName)
{
    if (nAction < NUM_KEY_ACTIONS)
    {
        STR_RES strRes;
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(s_anActionStrRefs[nAction][0], strRes, 0, TRUE, TRUE);
        strcpy(szName, strRes.m_sString.CStr());
    }
}

// PC 0x00594500
int InputSettings::GetJoystickSetting(int nAction)
{
    if (nAction >= 0 && nAction < NUM_JOYSTICK_ACTIONS)
        return m_anJoystick[nAction];
    return 0;
}

// PC 0x00594520
const char* InputSettings::GetJoystickSettingName(int nAction)
{
    if (nAction >= 0 && nAction < NUM_JOYSTICK_ACTIONS && m_anJoystick[nAction] >= 0)
    {
        if (nWhichController != -1)
        {
            int nName = GetDIJtoSTR(m_anJoystick[nAction]);
            if (stricmp("", CtrlMapEasyNames[nWhichController][nName]) != 0)
                return CtrlMapEasyNames[nWhichController][nName];
            return m_aszButtonNames[GetDIJtoSTR(m_anJoystick[nAction])];
        }
        return m_aszButtonNames[GetDIJtoSTR(m_anJoystick[nAction])];
    }
    return "-";
}

// PC 0x005945F0
const char* InputSettings::GetJoystickActionName(int nAction)
{
    if (nAction >= 0 && nAction < NUM_JOYSTICK_ACTIONS)
        return joystick_action[nAction];
    return NULL;
}

// PC 0x00594610
int InputSettings::GetDefaultJoystickSetting(int nAction)
{
    for (int i = 0; i < NUM_JOYSTICKS; i++)
    {
        if (stricmp(m_szJoystick, g_aJoysticks[i].m_szName) == 0)
            return g_aJoysticks[i].m_anSettings[nAction];
    }
    return g_aJoysticks[0].m_anSettings[nAction];
}

// PC 0x00594670
void InputSettings::UpdateKeyState(unsigned char* pState)
{
    m_bMouseUpdated = TRUE;
    memcpy(m_anLastKeyState, m_anKeyState, sizeof(m_anLastKeyState));
    memcpy(m_anKeyState, pState, sizeof(m_anKeyState));
}

// PC 0x005946B0
void InputSettings::UpdateJoyState(DIJOYSTATE* pState)
{
    if (bIs360Controller)
    {
        if (pState->lZ > 100)
            pState->rgbButtons[10] = 0x80;
        else if (pState->lZ < -100)
            pState->rgbButtons[11] = 0x80;
    }
    m_bJoystickUpdated = TRUE;
    m_cLastJoyState = m_cJoyState;
    m_cJoyState = *pState;
}

// PC 0x00594710
void InputSettings::UpdateMouseState(DIMOUSESTATE* pState)
{
    m_bMouseUpdated = TRUE;
    m_cLastMouseState = m_cMouseState;
    m_cMouseState = *pState;
}

// PC 0x00594760
int InputSettings::GetLastUsedDevice()
{
    int i;
    if (m_bMouseUpdated)
    {
        for (i = 0; i < 256; i++)
        {
            if (m_anLastKeyState[i] || m_anKeyState[i])
            {
                m_nLastDevice = INPUT_DEVICE_KEYBOARD_MOUSE;
                return INPUT_DEVICE_KEYBOARD_MOUSE;
            }
        }
        if (abs(m_cMouseState.lX) > 5 || abs(m_cLastMouseState.lX) > 5 ||
            abs(m_cMouseState.lY) > 5 || abs(m_cLastMouseState.lY) > 5 ||
            m_cMouseState.lZ || m_cLastMouseState.lZ ||
            m_cMouseState.rgbButtons[0] || m_cLastMouseState.rgbButtons[0] ||
            m_cMouseState.rgbButtons[1] || m_cLastMouseState.rgbButtons[1] ||
            m_cMouseState.rgbButtons[2] || m_cLastMouseState.rgbButtons[2] ||
            m_cMouseState.rgbButtons[3] || m_cLastMouseState.rgbButtons[3])
        {
            m_nLastDevice = INPUT_DEVICE_KEYBOARD_MOUSE;
        }
    }
    if (m_bJoystickUpdated)
    {
        if (abs(m_cJoyState.lRx) > 0x4000 || abs(m_cLastJoyState.lRx) > 0x4000)
        {
            m_nLastDevice = INPUT_DEVICE_JOYSTICK;
        }
        else if (abs(m_cJoyState.lRy) > 0x4000 || abs(m_cLastJoyState.lRy) > 0x4000)
        {
            m_nLastDevice = INPUT_DEVICE_JOYSTICK;
        }
        else if (abs(m_cJoyState.lRz) > 0x4000 || abs(m_cLastJoyState.lRz) > 0x4000)
        {
            m_nLastDevice = INPUT_DEVICE_JOYSTICK;
        }
        else if (abs(m_cJoyState.lX) > 0x4000 || abs(m_cLastJoyState.lX) > 0x4000)
        {
            m_nLastDevice = INPUT_DEVICE_JOYSTICK;
        }
        else if (abs(m_cJoyState.lY) > 0x4000 || abs(m_cLastJoyState.lY) > 0x4000)
        {
            m_nLastDevice = INPUT_DEVICE_JOYSTICK;
        }
        else if (abs(m_cJoyState.lZ) > 0x4000 || abs(m_cLastJoyState.lZ) > 0x4000)
        {
            m_nLastDevice = INPUT_DEVICE_JOYSTICK;
        }
        else
        {
            for (i = 0; i < 32; i++)
            {
                if ((i < 2 && (m_cJoyState.rglSlider[i] || m_cLastJoyState.rglSlider[i])) ||
                    (i < 4 && (LOWORD(m_cJoyState.rgdwPOV[i]) != 0xFFFF || LOWORD(m_cLastJoyState.rgdwPOV[i]) != 0xFFFF)) ||
                    m_cJoyState.rgbButtons[i] || m_cLastJoyState.rgbButtons[i])
                {
                    m_nLastDevice = INPUT_DEVICE_JOYSTICK;
                    return INPUT_DEVICE_JOYSTICK;
                }
            }
        }
    }
    m_bMouseUpdated = FALSE;
    m_bJoystickUpdated = FALSE;
    return m_nLastDevice;
}

// PC 0x005949D0
int InputSettings::GetKeyState(int nAction)
{
    int nKey1 = m_anKeys[nAction][1] & 0xFFFF;
    int nKey2 = m_anKeys[nAction][2] & 0xFFFF;
    int nState1;
    int nState2;
    // Alt and Tab belong to Windows
    if ((nKey1 == DIK_TAB || nKey2 == DIK_TAB) && (m_anKeyState[DIK_LALT] || m_anKeyState[DIK_RALT]))
        nState1 = 0;
    else
        nState1 = GetKeyStatus(nKey1);
    if (nKey2 == DIK_TAB && (m_anKeyState[DIK_LALT] || m_anKeyState[DIK_RALT]))
        nState2 = 0;
    else
        nState2 = GetKeyStatus(nKey2);
    return nState1 ? nState1 : nState2;
}

// PC 0x00594AA0
void InputSettings::RestoreDefaultOptions()
{
    for (int i = 0; i < NUM_INPUT_OPTIONS; i++)
        m_anOptions[i] = g_aInputOptions[i].m_nDefault;
}

// PC 0x00594AE0
int InputSettings::StrToStrRef(const char* szName)
{
    int i;
    for (i = 0; i < NUM_JOYSTICK_SETTINGS; i++)
    {
        if (stricmp(DIJ_to_STR_def[i], szName) == 0)
            return s_anJoystickSettingStrRefs[i];
    }
    for (i = 0; i < NUM_JOYSTICK_ACTIONS; i++)
    {
        if (stricmp(joystick_action[i], szName) == 0)
            return s_anJoystickActionStrRefs[i];
    }
    for (i = 0; i < NUM_BUTTON_NAMES; i++)
    {
        if (stricmp(joystick_button_names[i], szName) == 0)
            return joystick_button_strrefs[i];
    }
    return STRREF_NO_KEY;
}

// PC 0x00594B80
InputSettings::InputSettings()
{
    for (int i = 0; i < NUM_KEY_ACTIONS; i++)
    {
        m_anKeys[i][0] = s_anDefaultKeys[i][0];
        m_anKeys[i][1] = s_anDefaultKeys[i][1];
        m_anKeys[i][2] = s_anDefaultKeys[i][2];
    }
    RestoreDefaultOptions();
    m_bJoystickLoaded = FALSE;
    memset(m_anKeyState, 0, sizeof(m_anKeyState));
    memset(m_anLastKeyState, 0, sizeof(m_anLastKeyState));
    memset(&m_cMouseState, 0, sizeof(m_cMouseState));
    memset(&m_cLastMouseState, 0, sizeof(m_cLastMouseState));
    memset(&m_cJoyState, 0, sizeof(m_cJoyState));
    memset(&m_cLastJoyState, 0, sizeof(m_cLastJoyState));
}

InputSettings::InputSettings(const InputSettings& cSettings)
{
    for (int i = 0; i < NUM_KEY_ACTIONS; i++)
    {
        m_anKeys[i][0] = cSettings.m_anKeys[i][0];
        m_anKeys[i][1] = cSettings.m_anKeys[i][1];
        m_anKeys[i][2] = cSettings.m_anKeys[i][2];
    }
    memcpy(m_anOptions, cSettings.m_anOptions, sizeof(m_anOptions));
    m_bJoystickLoaded = cSettings.m_bJoystickLoaded;
    memcpy(m_szJoystick, cSettings.m_szJoystick, sizeof(m_szJoystick));
    memcpy(m_anJoystick, cSettings.m_anJoystick, sizeof(m_anJoystick));
    memcpy(m_anLastKeyState, cSettings.m_anLastKeyState, sizeof(m_anLastKeyState));
    memcpy(m_anKeyState, cSettings.m_anKeyState, sizeof(m_anKeyState));
    memcpy(m_aszButtonNames, cSettings.m_aszButtonNames, sizeof(m_aszButtonNames));
    m_cJoyState = cSettings.m_cJoyState;
    m_cLastJoyState = cSettings.m_cLastJoyState;
    m_cLastMouseState = cSettings.m_cLastMouseState;
    m_cMouseState = cSettings.m_cMouseState;
}

// PC 0x00594C50
void InputSettings::SaveJoystick()
{
    if (!m_bJoystickLoaded)
        return;
    for (int i = 0; i < NUM_JOYSTICK_ACTIONS; i++)
    {
        if (m_anJoystick[i] != -1)
        {
            char szAction[128];
            char szSetting[128];
            sprintf(szAction, "%s", joystick_action[i]);
            sprintf(szSetting, "%s", DIJ_to_STR_def[GetDIJtoSTR(m_anJoystick[i])]);
            SettingsSerializer::WriteSetting(m_szJoystick, szAction, szSetting, false);
        }
        else
        {
            char szAction[128];
            sprintf(szAction, "%s", joystick_action[i]);
            SettingsSerializer::WriteSetting(m_szJoystick, szAction, "-", false);
        }
    }
}

// PC 0x00594D30
void InputSettings::Save()
{
    int i;
    char szBuffer[64];
    for (i = 0; i < NUM_KEY_ACTIONS; i++)
    {
        {
            if (INPUTSETTINGS_DEBUG)
            {
                sprintf(szBuffer, "%s: %s\n", CExoString(DIK_to_STR[m_anKeys[i][1]]).CStr(), CExoString(s_anActionStrRefs[i][1]).CStr());
                OutputDebugString(szBuffer);
            }
            STR_RES strKey;
            CTlkTable* pKeyTable = g_pExoBase->GetTlkTable();
            pKeyTable->Fetch(DIK_to_STR[m_anKeys[i][1]], strKey, 0, TRUE, TRUE);
            STR_RES strAction;
            CTlkTable* pActionTable = g_pExoBase->GetTlkTable();
            pActionTable->Fetch(s_anActionStrRefs[i][1], strAction, 0, TRUE, TRUE);
            SettingsSerializer::WriteSetting(config_names[1], strAction.m_sString.CStr(), strKey.m_sString.CStr(), false);
        }
        {
            if (INPUTSETTINGS_DEBUG)
            {
                sprintf(szBuffer, "%s: %s\n", CExoString(DIK_to_STR[m_anKeys[i][2]]).CStr(), CExoString(s_anActionStrRefs[i][2]).CStr());
                OutputDebugString(szBuffer);
            }
            STR_RES strAction;
            CTlkTable* pActionTable = g_pExoBase->GetTlkTable();
            pActionTable->Fetch(s_anActionStrRefs[i][2], strAction, 0, TRUE, TRUE);
            STR_RES strKey;
            CTlkTable* pKeyTable = g_pExoBase->GetTlkTable();
            pKeyTable->Fetch(DIK_to_STR[m_anKeys[i][2]], strKey, 0, TRUE, TRUE);
            SettingsSerializer::WriteSetting(config_names[2], strAction.m_sString.CStr(), strKey.m_sString.CStr(), false);
        }
    }
    for (i = 0; i < NUM_INPUT_OPTIONS; i++)
    {
        STR_RES strRes;
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(g_aInputOptions[i].m_nStrRef, strRes, 0, FALSE, TRUE);
        SettingsSerializer::WriteSetting("InputOptions", strRes.m_sString.CStr(), m_anOptions[i], false);
    }
    SaveJoystick();
}

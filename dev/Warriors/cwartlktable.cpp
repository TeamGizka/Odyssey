///////////////////////////////////////////////////////////////////////////////
//  cwartlktable.cpp
//
//  The tokens of the game's strings: names, colours and the keys of actions.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "cgameobject.h"
#include "cplayercreature.h"
#include "cwartlktable.h"

// The action codes of the StringTokens table
enum
{
    TOKEN_ACTION_STRREF             = 0,
    TOKEN_ACTION_STRREF_GENDER      = 1,
    TOKEN_ACTION_PLAYER_NAME        = 2,
    TOKEN_ACTION_PLAYER_FIRST_NAME  = 3,
    TOKEN_ACTION_PLAYER_LAST_NAME   = 4,
    TOKEN_ACTION_PLAYER_5           = 5,
    TOKEN_ACTION_PLAYER_6           = 6,
    TOKEN_ACTION_PLAYER_7           = 7,
    TOKEN_ACTION_PLAYER_8           = 8,
    TOKEN_ACTION_PLAYER_9           = 9,
    TOKEN_ACTION_PLAYER_10          = 10,
    TOKEN_ACTION_PLAYER_11          = 11,
    TOKEN_ACTION_PLAYER_12          = 12,
    TOKEN_ACTION_PLAYER_STRREF      = 13,
    TOKEN_ACTION_PLAYER_STRREF_2    = 14,
    TOKEN_ACTION_NONE_1             = 15,
    TOKEN_ACTION_NONE_2             = 16,
    TOKEN_ACTION_NONE_3             = 17,
    TOKEN_ACTION_STRREF_2           = 18,
    TOKEN_ACTION_START_CHECK        = 19,
    TOKEN_ACTION_START_ACTION       = 20,
    TOKEN_ACTION_START_HIGHLIGHT    = 21,
    TOKEN_ACTION_END_COLOR          = 22,
    TOKEN_ACTION_BUTTON_ATTACK      = 23,
    TOKEN_ACTION_BUTTON_BLOCK       = 24,
    TOKEN_ACTION_BUTTON_CHI_HEAL    = 25,
    TOKEN_ACTION_BUTTON_STRONG_ATTACK= 26,
    TOKEN_ACTION_BUTTON_CHI_STRIKE  = 27,
    TOKEN_ACTION_BUTTON_MENU        = 28,
    TOKEN_ACTION_BUTTON_COMBAT_PAUSE= 29,
    TOKEN_ACTION_BUTTON_FIGHT_STYLE_1= 30,
    TOKEN_ACTION_BUTTON_FIGHT_STYLE_2= 31,
    TOKEN_ACTION_BUTTON_FIGHT_STYLE_3= 32,
    TOKEN_ACTION_BUTTON_FIGHT_STYLE_4= 33,
    TOKEN_ACTION_BUTTON_FORWARD     = 34,
    TOKEN_ACTION_BUTTON_BACKWARD    = 35,
    TOKEN_ACTION_BUTTON_LEFT        = 36,
    TOKEN_ACTION_BUTTON_RIGHT       = 37,
    TOKEN_ACTION_BUTTON_NO_TARGET   = 38,
    TOKEN_ACTION_BUTTON_TARGET_RIGHT= 39,
    TOKEN_ACTION_BUTTON_FOCUS       = 40,
    TOKEN_ACTION_BUTTON_FREE_LOOK   = 41,
    TOKEN_ACTION_BUTTON_TARGET_LEFT = 42,
    TOKEN_ACTION_BUTTON_NEXT_TARGET = 43,
};

// The colours of a token, one byte each for red, green and blue
#define TOKEN_COLOR_CHECK       "<c\x01\xFE\x01>"
#define TOKEN_COLOR_ACTION      "<c\xFE\x01\x01>"
#define TOKEN_COLOR_HIGHLIGHT   "<c\x01\x01\xFE>"
#define TOKEN_COLOR_END         "</c>"

// PC 0x004734C0
unsigned char CWarTlkTable::GetObjectGender()
{
    unsigned char nGender = 0;
    if (m_pObject && m_pObject->m_pStaticCResObject)
        nGender = m_pObject->GetGender();
    return nGender;
}

// PC 0x004734E0
unsigned int CWarTlkTable::GetGameVersion()
{
    return g_pAppBase->m_nBuildNumber;
}

// PC 0x004734F0
BOOL CWarTlkTable::GetCombatStatus()
{
    return g_pAppBase->m_nInputClass == 0;
}

// PC 0x00473500
int CWarTlkTable::GetInputClass()
{
    return g_pAppBase->m_nInputClass;
}

// PC 0x00473510
const char* CWarTlkTable::GetAreaName()
{
    if (g_pAppBase->m_pCampaign == NULL)
        return NULL;
    if (g_pAppBase->GetCampaign()->GetActiveArea() == NULL)
        return NULL;
    if (g_pAppBase->GetCampaign()->GetActiveArea()->GetTag() == NULL)
        return NULL;
    return g_pAppBase->GetCampaign()->GetActiveArea()->GetTag().CStr();
}

// PC 0x00473570
unsigned int CWarTlkTable::GetAreaId()
{
    if (g_pAppBase->m_pCampaign == NULL)
        return (unsigned int)-1;
    if (g_pAppBase->GetCampaign()->GetActiveArea() == NULL)
        return (unsigned int)-1;
    return g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex();
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004735D0
void CWarTlkTable::GetTokenValue(const CTlkTableToken& cTlkTableToken, CExoString& sToken)
{
    STR_RES strRes;
    CTlkTable* pTlkTable = g_pExoBase->m_pTlkTable;
    int nDevice = pTlkTable->m_nDevice;
    InputSettings* pSettings = &g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings;
    STR_RES strKey;
    char szKey[32];

    m_pObject = g_pAppBase->GetCampaign()->GetPlayerCreature();
    switch (cTlkTableToken.m_nActionCode)
    {
    case TOKEN_ACTION_STRREF:
        FetchInternal(cTlkTableToken.m_nStrRef[0], strRes, FALSE, TRUE);
        sToken = strRes.m_sString;
        break;
    case TOKEN_ACTION_STRREF_GENDER:
        FetchInternal(cTlkTableToken.m_nStrRef[m_currentGender], strRes, FALSE, TRUE);
        sToken = strRes.m_sString;
        break;
    case TOKEN_ACTION_PLAYER_NAME:
    case TOKEN_ACTION_PLAYER_FIRST_NAME:
    case TOKEN_ACTION_PLAYER_LAST_NAME:
    case TOKEN_ACTION_PLAYER_5:
    case TOKEN_ACTION_PLAYER_6:
    case TOKEN_ACTION_PLAYER_7:
    case TOKEN_ACTION_PLAYER_8:
    case TOKEN_ACTION_PLAYER_9:
    case TOKEN_ACTION_PLAYER_10:
    case TOKEN_ACTION_PLAYER_11:
    case TOKEN_ACTION_PLAYER_12:
    case TOKEN_ACTION_PLAYER_STRREF:
    case TOKEN_ACTION_PLAYER_STRREF_2:
        if (m_pObject == NULL)
        {
            FetchInternal(cTlkTableToken.m_nStrRefDefault, strRes, FALSE, TRUE);
            sToken = strRes.m_sString;
            break;
        }
        if (m_pObject->AsCPlayerCreature() == NULL)
        {
            FetchInternal(cTlkTableToken.m_nStrRefDefault, strRes, FALSE, TRUE);
            sToken = strRes.m_sString;
            break;
        }
        else
        {
            unsigned char nGender = m_currentGender;
            switch (cTlkTableToken.m_nActionCode)
            {
            case TOKEN_ACTION_PLAYER_NAME:
                sToken = m_pObject->AsCPlayerCreature()->GetFullName().GetString(0);
                break;
            case TOKEN_ACTION_PLAYER_FIRST_NAME:
                sToken = m_pObject->AsCCreature()->GetFullName().GetString(0);
                break;
            case TOKEN_ACTION_PLAYER_LAST_NAME:
                sToken = m_pObject->AsCCreature()->GetFullName().GetString(0);
                break;
            case TOKEN_ACTION_PLAYER_STRREF:
            case TOKEN_ACTION_PLAYER_STRREF_2:
                FetchInternal(cTlkTableToken.m_nStrRef[0], strRes, FALSE, TRUE);
                sToken = strRes.m_sString;
                break;
            }
            m_currentGender = nGender;
        }
        break;
    case TOKEN_ACTION_NONE_1:
        break;
    case TOKEN_ACTION_NONE_2:
        break;
    case TOKEN_ACTION_NONE_3:
        break;
    case TOKEN_ACTION_BUTTON_ATTACK:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(10)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(4, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_BLOCK:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(11)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(5, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_CHI_HEAL:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(15)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(9, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_CHI_STRIKE:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(14)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(8, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_STRONG_ATTACK:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(12)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(6, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_MENU:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(4)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(13, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_COMBAT_PAUSE:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(5)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(12, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_FIGHT_STYLE_1:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(17, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_FIGHT_STYLE_2:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(18, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_FIGHT_STYLE_3:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(19, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_FIGHT_STYLE_4:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(20, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_FORWARD:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(0, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_BACKWARD:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(1, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_LEFT:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(2, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_RIGHT:
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(3, 1, szKey);
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_NO_TARGET:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(18)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(14, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_TARGET_RIGHT:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(17)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(11, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_FOCUS:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(13)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(7, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_FREE_LOOK:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(19)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(35, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_TARGET_LEFT:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(16)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(10, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_BUTTON_NEXT_TARGET:
        if (nDevice == INPUT_DEVICE_GAMEPAD)
        {
            Fetch(pSettings->StrToStrRef(pSettings->GetJoystickSettingName(17)), strKey, 0, TRUE, TRUE);
            strcpy(szKey, strKey.m_sString.CStr());
        }
        else
        {
            g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetKeySettingName(11, 1, szKey);
        }
        strcpy(sToken.CStr(), szKey);
        break;
    case TOKEN_ACTION_STRREF_2:
        FetchInternal(cTlkTableToken.m_nStrRef[0], strRes, FALSE, TRUE);
        sToken = strRes.m_sString;
        break;
    case TOKEN_ACTION_START_CHECK:
        m_bRemove = m_nReserved88;
        if (m_bRemove || m_bUseObject)
            sToken = "";
        else
            sToken = TOKEN_COLOR_CHECK;
        break;
    case TOKEN_ACTION_START_ACTION:
        m_bRemove = m_nReserved88;
        if (m_bRemove || m_bUseObject)
            sToken = "";
        else
            sToken = TOKEN_COLOR_ACTION;
        break;
    case TOKEN_ACTION_START_HIGHLIGHT:
        if (m_bUseObject)
            sToken = "";
        else
            sToken = TOKEN_COLOR_HIGHLIGHT;
        break;
    case TOKEN_ACTION_END_COLOR:
        if (m_bRemove || m_bUseObject)
            sToken = "";
        else
            sToken = TOKEN_COLOR_END;
        m_bRemove = FALSE;
        break;
    default:
        EXOWARNING(FALSE, "Unknown action code in StringTokens 2DA file");
        break;
    }
}

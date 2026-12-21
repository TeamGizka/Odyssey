///////////////////////////////////////////////////////////////////////////////
//  settingsserializer.cpp
//
//  The settings of the game in its ini file.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "Lti/SettingsSerializer.h"

#define SETTING_MAX_LENGTH      128
#define SETTING_MAX_DEFAULT     256

static char s_szIniFile[MAX_PATH];

static HKEY s_hKey = NULL;

// PC 0x00597DA0
void CloseSettingsKey()
{
    if (s_hKey)
    {
        RegCloseKey(s_hKey);
        s_hKey = NULL;
    }
}

// PC 0x00597DC0
void SettingsSerializer::GetGameDrive(char* sDrive)
{
    int nLength = strchr(s_szIniFile, '\\') - s_szIniFile + 1;
    strncpy(sDrive, s_szIniFile, nLength);
    sDrive[nLength] = 0;
}

// PC 0x00597E00
void SettingsSerializer::WriteSetting(const char* sSection, const char* sName, const char* sValue, bool bUseRegistry)
{
    char szDefault[SETTING_MAX_DEFAULT];
    char szValue[SETTING_MAX_LENGTH];
    strcpy(szDefault, sValue);
    strcat(szDefault, "_test");
    GetPrivateProfileStringA(sSection, sName, szDefault, szValue, SETTING_MAX_LENGTH, s_szIniFile);
    if (strcmp(szValue, sValue) != 0)
        WritePrivateProfileStringA(sSection, sName, sValue, s_szIniFile);
}

// PC 0x00597EF0
void SettingsSerializer::WriteSetting(const char* sSection, const char* sName, int nValue, bool bUseRegistry)
{
    char szValue[32];
    if (GetPrivateProfileIntA(sSection, sName, nValue + 1, s_szIniFile) != nValue)
    {
        sprintf(szValue, "%i", nValue);
        WritePrivateProfileStringA(sSection, sName, szValue, s_szIniFile);
    }
}

// PC 0x00597F60
char* SettingsSerializer::GetSetting(const char* sSection, const char* sName, const char* sDefault, bool bUseRegistry, bool bReadOnly)
{
    static char s_szValue[SETTING_MAX_LENGTH];
    char szDefault[32];
    GetPrivateProfileStringA(sSection, sName, sDefault, s_szValue, SETTING_MAX_LENGTH, s_szIniFile);
    if (stricmp(sSection, "Debug") != 0 && !bReadOnly)
        WriteSetting(sSection, sName, s_szValue, false);
    return s_szValue;
}

// PC 0x00597FD0
int SettingsSerializer::GetSetting(const char* sSection, const char* sName, int nDefault, bool bUseRegistry, bool bReadOnly)
{
    char szValue[32];
    int nValue = GetPrivateProfileIntA(sSection, sName, nDefault, s_szIniFile);
    if (stricmp(sSection, "Debug") != 0 && !bReadOnly)
        WriteSetting(sSection, sName, nValue, false);
    return nValue;
}

// TODO 0x00598030 SettingsSerializer::Init(char const*)

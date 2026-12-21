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

#define SETTINGS_REGISTRY_KEY   "Software\\BioWare\\JadeEmpire"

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

// PC 0x00598030
void SettingsSerializer::Init(const char* sGame)
{
    GetModuleFileNameA(NULL, s_szIniFile, MAX_PATH);
    char* pName = strrchr(s_szIniFile, '\\');
    if (pName == NULL)
        pName = strrchr(s_szIniFile, '/');
    char cSeparator = *pName;
    *pName = 0;
    SetCurrentDirectoryA(s_szIniFile);
    *pName = cSeparator;
    sprintf(pName + 1, "%s.ini", sGame);
    if (s_hKey == NULL && RegOpenKeyExA(HKEY_LOCAL_MACHINE, SETTINGS_REGISTRY_KEY, 0, KEY_ALL_ACCESS, &s_hKey) != ERROR_SUCCESS)
    {
        OutputDebugStringA("SettingsSerializer::Init(): Registry key not found!\r\n");
        s_hKey = NULL;
    }
    // Reading a setting writes its first value into a new file
    GetSetting("Difficulty", "Combat", 1, false, false);
    GetSetting("Difficulty", "Minigame", 1, false, false);
    GetSetting("Feedback", "Subtitles", 2, false, false);
    GetSetting("Feedback", "Rumble", 1, false, false);
    GetSetting("Feedback", "MiniMapMode", 1, false, false);
    GetSetting("Game", "ShellChapter", 1, false, false);
    GetSetting("Game", "SaveGameSortAscending", 0, false, false);
    GetSetting("Game", "ScreenShotJpg", 1, false, false);
    GetSetting("Game", "ClampFPS", 1, false, false);
    GetSetting("Minigame", "MGStatus", 0, false, false);
    GetSetting("Minigame", "WeaponStatus", 0, false, false);
    GetSetting("Debug", "ShowFPS", 0, false, false);
    GetSetting("Sound", "EnviroFX", 1, false, false);
    GetSetting("Sound", "NoSound", 0, false, false);
    GetSetting("Sound", "SoundFXVolume", 80, false, false);
    GetSetting("Sound", "MusicVolume", 80, false, false);
    GetSetting("Sound", "MovieVolume", 80, false, false);
    GetSetting("Sound", "VoiceVolume", 80, false, false);
    GetSetting("Render", "D3DAdapter", 0, false, false);
    GetSetting("Render", "Widescreen", 0, false, false);
    GetSetting("Render", "ScrW", 640, false, false);
    GetSetting("Render", "ScrH", 480, false, false);
    GetSetting("Render", "DispFmt", 1, false, false);
    GetSetting("Render", "Windowed", 0, false, false);
    GetSetting("Render", "SkinSW", 0, false, false);
    GetSetting("Render", "SoftShadows", 1, false, false);
    GetSetting("Render", "FSAA", 0, false, false);
    GetSetting("Render", "BloomLighting", 1, false, false);
    GetSetting("Render", "FrameBufferFx", 1, false, false);
    GetSetting("Render", "FocusTrails", 1, false, false);
    GetSetting("Render", "ForceShader1", 0, false, false);
    GetSetting("Render", "NoMovies", 0, false, false);
    GetSetting("Render", "NoLogos", 0, false, false);
    GetSetting("Render", "FontScale", 50, false, false);
    GetSetting("Render", "AllowAtiFSAA", 0, false, false);
    GetSetting("Render", "PresentImmediate", 0, false, false);
    GetSetting("Render", "VertexOpt", 1, false, false);
}

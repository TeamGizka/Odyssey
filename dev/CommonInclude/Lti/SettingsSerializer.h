#ifndef SETTINGSSERIALIZER_H
#define SETTINGSSERIALIZER_H

#define SETTING_MAX_LENGTH      128

class SettingsSerializer
{
public:
    static void Init(const char* sGame);
    static char* GetSetting(const char* sSection, const char* sName, const char* sDefault, bool bUseRegistry, bool bReadOnly);
    static int GetSetting(const char* sSection, const char* sName, int nDefault, bool bUseRegistry, bool bReadOnly);
    static void WriteSetting(const char* sSection, const char* sName, const char* sValue, bool bUseRegistry = false);
    static void WriteSetting(const char* sSection, const char* sName, int nValue, bool bUseRegistry = false);
    static void GetGameDrive(char* sDrive);
    static void Shutdown();
    static int getRegistryInt(const char* sName, int nDefault);
    static void getRegistryString(const char* sName, char* sValue, int nSize, const char* sDefault);
    static void setRegistryInt(const char* sName, int nValue);
    static void setRegistryString(const char* sName, const char* sValue);

    static char IniPath[MAX_PATH];
    static char ValueStr[SETTING_MAX_LENGTH];
    static HKEY GameRegKey;
};

#endif

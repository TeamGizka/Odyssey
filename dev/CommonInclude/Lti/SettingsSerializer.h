#ifndef SETTINGSSERIALIZER_H
#define SETTINGSSERIALIZER_H

#define SETTING_MAX_LENGTH      128

class SettingsSerializer
{
public:
    static void Init(const char* sGame);
    static char* GetSetting(const char* sSection, const char* sName, const char* sDefault, bool bUseRegistry, bool bReadOnly);
    static int GetSetting(const char* sSection, const char* sName, int nDefault, bool bUseRegistry, bool bReadOnly);
    static void WriteSetting(const char* sSection, const char* sName, const char* sValue, bool bUseRegistry);
    static void WriteSetting(const char* sSection, const char* sName, int nValue, bool bUseRegistry);
    static void GetGameDrive(char* sDrive);
    void Shutdown();
    int getRegistryInt(const char*, int);
    void getRegistryString(const char*, char*, int, const char*);
    void setRegistryInt(const char*, int);
    void setRegistryString(const char*, const char*);

    static char IniPath[MAX_PATH];
    static char ValueStr[SETTING_MAX_LENGTH];
    static HKEY GameRegKey;
};

#endif

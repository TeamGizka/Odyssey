#ifndef SETTINGSSERIALIZER_H
#define SETTINGSSERIALIZER_H

class SettingsSerializer
{
public:
    static void Init(const char* sGame);
    static char* GetSetting(const char* sSection, const char* sName, const char* sDefault, bool bUseRegistry, bool bReadOnly);
    static int GetSetting(const char* sSection, const char* sName, int nDefault, bool bUseRegistry, bool bReadOnly);
    static void WriteSetting(const char* sSection, const char* sName, const char* sValue, bool bUseRegistry);
    static void WriteSetting(const char* sSection, const char* sName, int nValue, bool bUseRegistry);
    static void GetGameDrive(char* sDrive);
};

#endif

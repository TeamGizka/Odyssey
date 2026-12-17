#ifndef SETTINGSSERIALIZER_H
#define SETTINGSSERIALIZER_H

class SettingsSerializer
{
public:
    static int GetSetting(const char* sSection, const char* sName, int nDefault, bool bWrite, bool bUseRegistry);
};

#endif

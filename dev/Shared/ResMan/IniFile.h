#ifndef INIFILE_H
#define INIFILE_H

#include "../BaseClasses/ECString.h"

class IniFile
{
public:
    enum
    {
        INI_VALUE_LENGTH = 256
    };

    IniFile();
    ~IniFile();

    bool ReadString(ECBase::ECString& a_sValue, const ECBase::ECString& a_sFileName, const ECBase::ECString& a_sSection, const ECBase::ECString& a_sKey);
    bool WriteString(const ECBase::ECString& a_sValue, const ECBase::ECString& a_sFileName, const ECBase::ECString& a_sSection, const ECBase::ECString& a_sKey);

    ECBase::ECString m_sFileName;
};

#endif // INIFILE_H

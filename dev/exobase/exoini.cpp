#include "exobase.h"
#include <string.h>

// PC 0x0065E6B0
BOOL CExoIni::ReadIniEntry(CExoString& sValue, const CExoString& sFile,
                           const CExoString& sSection, const CExoString& sEntry,
                           BOOL bCreate)
{
    char szValue[256];
    memset(szValue, 0, sizeof(szValue));

    if (GetPrivateProfileString(sSection.CStr(), sEntry.CStr(), "", szValue, sizeof(szValue), sFile.CStr()) <= 0)
    {
        return FALSE;
    }

    sValue = szValue;
    return TRUE;
}

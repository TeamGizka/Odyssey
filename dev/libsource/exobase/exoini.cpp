#include "exobase.h"
#include "exoiniinternal.h"
#ifndef _XBOX
CExoIni::CExoIni()  // PC 0x00632080 GOG 0x00631F70
{
    m_pcExoIniInternal = new CExoIniInternal();
}
// PC 0x006320F0 GOG 0x00631FE0
BOOL CExoIni::ReadIniEntry(CExoString& sValue, const CExoString& sSection,
                           const CExoString& sKey, const CExoString& sDefault)
{
    return m_pcExoIniInternal->ReadIniEntry(sValue, sSection, sKey, sDefault);
}
// PC 0x00632100 GOG 0x00631FF0
BOOL CExoIni::WriteIniEntry(const CExoString& sSection, const CExoString& sKey,
                            const CExoString& sValue, const CExoString& sDefault)
{
    return m_pcExoIniInternal->WriteIniEntry(sSection, sKey, sValue, sDefault);
}
// PC 0x00632110 GOG 0x00632000
CExoIni::~CExoIni()
{
    delete m_pcExoIniInternal;
    m_pcExoIniInternal = 0;
}
#else

CExoIni::CExoIni()  // Xbox 0x0025DD00
{
}

BOOL CExoIni::ReadIniEntry(CExoString& sValue, const CExoString& sSection,  // Xbox 0x00306280
                           const CExoString& sKey, const CExoString& sDefault)
{
    return FALSE;
}

BOOL CExoIni::WriteIniEntry(const CExoString& sSection, const CExoString& sKey,  // Xbox 0x00306280
                            const CExoString& sValue, const CExoString& sDefault)
{
    return FALSE;
}

CExoIni::~CExoIni()  // Xbox 0x001A2B40
{
}
#endif

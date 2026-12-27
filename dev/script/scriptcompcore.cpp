#include "script.h"

#define STRREF_CSCRIPTCOMPILER_ERROR_FILE_NOT_FOUND -44

// PC 0x0069C2A0
template void CResHelper<CResNSS, RESTYPE_NSS>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x0069C400
CScriptSourceFile::CScriptSourceFile()
{
}

// PC 0x0069C450
int CScriptSourceFile::LoadScript(const CExoString& sFileName, char** ppScript, unsigned int* pnScriptLength)
{
    SetResRef(sFileName, FALSE);

    if (!m_pRes->Demand())
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_FILE_NOT_FOUND;
    }

    *ppScript = m_pRes->GetNSSDataPtr();
    *pnScriptLength = m_pRes->GetNSSSize();
    return 0;
}

// PC 0x0069C4B0
void CScriptSourceFile::UnloadScript()
{
    m_pRes->Release();
    SetResRef("", FALSE);
}

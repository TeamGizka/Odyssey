///////////////////////////////////////////////////////////////////////////////
//  cresstaticfile.cpp
//
//  A resource that is parsed once into the members of its class.
///////////////////////////////////////////////////////////////////////////////

#include "cresstaticfile.h"

// Dead code: not in the PC executable
BOOL CResStaticFile::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}

// PC 0x004A7130
BOOL CResStaticFile::OnResourceServiced()
{
    if (m_pResource == NULL)
        return FALSE;
    if (!m_bLoaded)
    {
        if (!CResGFF::OnResourceServiced())
            return FALSE;
        ParseFile(m_pResource);
        if ((m_nResId & 0xC0000000) != 0x40000000)
        {
            delete[] (char*)m_pResource;
            m_nSize = 0;
            m_pResource = NULL;
        }
    }
    return TRUE;
}

// PC 0x004A7190
void* CResStaticFile::Demand()
{
    if (!m_bLoaded)
    {
        if (!CRes::Demand())
            return NULL;
    }
    else
    {
        if ((m_nResId & 0xC0000000) == 0x40000000)
            (*g_pExoResMan->GetTable(this)->m_pExoPackedFile)->AddRefCount();
        m_nDemands++;
    }
    return this;
}

// PC 0x004A71E0
int CResStaticFile::Release()
{
    if (m_nDemands > 1)
    {
        if ((m_nResId & 0xC0000000) == 0x40000000)
            (*g_pExoResMan->GetTable(this)->m_pExoPackedFile)->DeleteRefCount();
        return m_nDemands--;
    }
    return CRes::Release();
}

// PC 0x004A7230
CResStaticScriptArray::CResStaticScriptArray()
{
    for (int i = 0; i < GAMEOBJECT_NUM_SCRIPTS; i++)
    {
        m_apScripts[i] = NULL;
    }
}

// PC 0x004A7290
CResStaticScriptArray::~CResStaticScriptArray()
{
    for (int i = 0; i < GAMEOBJECT_NUM_SCRIPTS; i++)
    {
        delete m_apScripts[i];
    }
}

// PC 0x004A72B0
BOOL CResStaticScriptArray::SetScript(int nScript, CResGFF* pRes, CResStruct* pStruct, char* szLabel)
{
    CResRef cScript;
    BOOL bSuccess = FALSE;
    cScript = pRes->ReadFieldCResRef(pStruct, szLabel, bSuccess, "");
    if (cScript.IsValid())
        m_apScripts[nScript] = new CResRef(cScript);
    else
        m_apScripts[nScript] = NULL;
    return bSuccess;
}

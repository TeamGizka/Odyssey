#include "exoresman.h"
// PC 0x005C0260
CResMDL::CResMDL()
{
    m_bServiced = FALSE;
    m_nMDLSize = 0;
    m_pMDLData = NULL;
    m_bAllocPrefix = TRUE;
}
CResMDL::~CResMDL()
{
}

unsigned char* CResMDL::GetMDLDataPtr()
{
    return m_pMDLData;
}
unsigned long CResMDL::GetMDLSize()
{
    return m_nMDLSize;
}
BOOL CResMDL::IsLoaded()
{
    return m_bServiced;
}

BOOL CResMDL::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nMDLSize = 0;
    m_pMDLData = NULL;
    return TRUE;
}

BOOL CResMDL::OnResourceServiced()
{
    unsigned char* pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bServiced != FALSE)
    {
        return TRUE;
    }

    m_nMDLSize = m_nSize;
    m_pMDLData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

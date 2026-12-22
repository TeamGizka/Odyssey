#include "exoresman.h"
// PC 0x005CEA50  Xbox 0x00228BF0
CResMDL::CResMDL()
{
    m_bServiced = FALSE;
    m_nMDLSize = 0;
    m_pMDLData = 0;
    m_bAllocPrefix = TRUE;
}
// PC 0x005CEA80  Xbox 0x00228C20
CResMDL::~CResMDL()
{
}
// PC 0x00710E60  Xbox 0x00168C50
BOOL CResMDL::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nMDLSize = 0;
    m_pMDLData = 0;
    return TRUE;
}
// PC 0x00404DD0
unsigned char* CResMDL::GetMDLDataPtr()
{
    return m_pMDLData;
}
// PC 0x00710E50
unsigned long CResMDL::GetMDLSize()
{
    return m_nMDLSize;
}
// Dead code: not in the PC executable
BOOL CResMDL::IsLoaded()
{
    return m_bServiced;
}
// PC 0x005D4C60
BOOL CResMDL::OnResourceServiced()
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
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

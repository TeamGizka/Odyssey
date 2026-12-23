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
int CResMDL::OnResourceFreed()
{
    m_bServiced = 0;
    m_nMDLSize = 0;
    m_pMDLData = NULL;
    return 1;
}
unsigned char* CResMDL::GetMDLDataPtr()
{
    return m_pMDLData;
}
unsigned int CResMDL::GetMDLSize()
{
    return m_nMDLSize;
}
int CResMDL::IsLoaded()
{
    return m_bServiced;
}
int CResMDL::OnResourceServiced()
{
    unsigned char* pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return 0;
    }

    if (m_bServiced != 0)
    {
        return 1;
    }

    m_nMDLSize = m_nSize;
    m_pMDLData = pData;
    m_bServiced = 1;
    return 1;
}

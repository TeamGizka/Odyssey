#include "exoresman.h"
// PC 0x0064FD40
CResMDX::CResMDX()
{
    m_bServiced = 0;
    m_nMDXSize = 0;
    m_pMDXData = NULL;
    m_bAllocSuffix = 1;
}
CResMDX::~CResMDX()
{
}
unsigned char* CResMDX::GetMDXDataPtr()
{
    return m_pMDXData;
}
unsigned int CResMDX::GetMDXSize()
{
    return m_nMDXSize;
}
int CResMDX::IsLoaded()
{
    return m_bServiced;
}
int CResMDX::OnResourceFreed()
{
    m_bServiced = 0;
    m_nMDXSize = 0;
    m_pMDXData = NULL;
    return 1;
}
int CResMDX::OnResourceServiced()
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return 0;
    }

    if (m_bServiced != 0)
    {
        return 1;
    }

    m_nMDXSize = m_nSize;
    m_pMDXData = pData;
    m_bServiced = 1;
    return 1;
}

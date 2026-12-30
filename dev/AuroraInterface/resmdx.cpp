#include "exoresman.h"
// PC 0x0064FD40
CResMDX::CResMDX()
{
    m_bLoaded = FALSE;
    m_nMDXSize = 0;
    m_pMDXData = NULL;
    m_bAllocSuffix = TRUE;
}
CResMDX::~CResMDX()
{
}
unsigned char* CResMDX::GetMDXDataPtr()
{
    return m_pMDXData;
}
unsigned long CResMDX::GetMDXSize()
{
    return m_nMDXSize;
}
BOOL CResMDX::IsLoaded()
{
    return m_bLoaded;
}
BOOL CResMDX::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nMDXSize = 0;
    m_pMDXData = NULL;
    return TRUE;
}
BOOL CResMDX::OnResourceServiced()
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded != FALSE)
    {
        return TRUE;
    }

    m_nMDXSize = m_nSize;
    m_pMDXData = pData;
    m_bLoaded = TRUE;
    return TRUE;
}

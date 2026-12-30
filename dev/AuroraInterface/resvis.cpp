#include "exoresman.h"
// PC 0x0064FBA0
CResVIS::CResVIS()
{
    m_bLoaded = FALSE;
    m_nVISSize = 0;
    m_pVISData = NULL;
    m_bAllocPrefix = TRUE;
}
CResVIS::~CResVIS()
{
}
// PC 0x00664DA0
unsigned char* CResVIS::GetVISDataPtr()
{
    return m_pVISData;
}
unsigned long CResVIS::GetVISSize()
{
    return m_nVISSize;
}
BOOL CResVIS::IsLoaded()
{
    return m_bLoaded;
}
BOOL CResVIS::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nVISSize = 0;
    m_pVISData = NULL;
    return TRUE;
}
BOOL CResVIS::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }
    if (m_bLoaded != FALSE)
    {
        return TRUE;
    }
    m_nVISSize = m_nSize;
    m_pVISData = (unsigned char*)m_pResource;
    m_bLoaded = TRUE;
    return TRUE;
}

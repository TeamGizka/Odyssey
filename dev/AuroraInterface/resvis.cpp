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
unsigned int CResVIS::GetVISSize()
{
    return m_nVISSize;
}
int CResVIS::IsLoaded()
{
    return m_bLoaded;
}
int CResVIS::OnResourceFreed()
{
    m_bLoaded = 0;
    m_nVISSize = 0;
    m_pVISData = NULL;
    return 1;
}
int CResVIS::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return 0;
    }
    if (m_bLoaded != 0)
    {
        return 1;
    }
    m_nVISSize = m_nSize;
    m_pVISData = (unsigned char*)m_pResource;
    m_bLoaded = 1;
    return 1;
}

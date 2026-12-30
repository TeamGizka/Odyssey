#include "exoresman.h"
// PC 0x0064FCE0
CResTXI::CResTXI()
{
    m_bLoaded = FALSE;
    m_nTXISize = 0;
    m_pTXIData = NULL;
    m_bAllocPrefix = TRUE;
}
CResTXI::~CResTXI()
{
}
unsigned char* CResTXI::GetTXIDataPtr()
{
    return m_pTXIData;
}
unsigned long CResTXI::GetTXISize()
{
    return m_nTXISize;
}
BOOL CResTXI::IsLoaded()
{
    return m_bLoaded;
}
BOOL CResTXI::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nTXISize = 0;
    m_pTXIData = NULL;
    return TRUE;
}
BOOL CResTXI::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }
    if (m_bLoaded)
    {
        return TRUE;
    }
    m_nTXISize = m_nSize;
    m_pTXIData = (unsigned char*)m_pResource;
    m_bLoaded = TRUE;
    return TRUE;
}

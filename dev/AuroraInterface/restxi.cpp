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
void* CResTXI::GetTXIDataPtr()
{
    return m_pTXIData;
}
unsigned int CResTXI::GetTXISize()
{
    return m_nTXISize;
}
int CResTXI::IsLoaded()
{
    return m_bLoaded;
}
int CResTXI::OnResourceFreed()
{
    m_bLoaded = 0;
    m_nTXISize = 0;
    m_pTXIData = NULL;
    return 1;
}
int CResTXI::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return 0;
    }
    if (m_bLoaded != 0)
    {
        return 1;
    }
    m_nTXISize = m_nSize;
    m_pTXIData = (unsigned char*)m_pResource;
    m_bLoaded = 1;
    return 1;
}

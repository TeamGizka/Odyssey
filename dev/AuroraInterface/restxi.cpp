#include "exoresman.h"
// PC 0x0064FCE0
CResTXI::CResTXI()
{
    m_bServiced = FALSE;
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
    return m_bServiced;
}
int CResTXI::OnResourceFreed()
{
    m_bServiced = 0;
    m_nTXISize = 0;
    m_pTXIData = NULL;
    return 1;
}
int CResTXI::OnResourceServiced()
{
    if (m_pResource == 0)
    {
        return 0;
    }
    if (m_bServiced != 0)
    {
        return 1;
    }
    m_nTXISize = m_nSize;
    m_pTXIData = (unsigned char*)m_pResource;
    m_bServiced = 1;
    return 1;
}

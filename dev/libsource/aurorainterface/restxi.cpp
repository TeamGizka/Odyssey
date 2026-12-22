#include "exoresman.h"
// PC 0x00710DB0  Xbox 0x002FAFE0
CResTXI::CResTXI()
{
    m_bServiced = FALSE;
    m_nTXISize = 0;
    m_pTXIData = 0;
    m_bAllocPrefix = TRUE;
}
// PC 0x00710DE0  Xbox 0x002FB010
CResTXI::~CResTXI()
{
}
// PC 0x00404DD0
void* CResTXI::GetTXIDataPtr()
{
    return m_pTXIData;
}
// PC 0x00710E50
unsigned long CResTXI::GetTXISize()
{
    return m_nTXISize;
}
// Dead code: not in the PC executable
BOOL CResTXI::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00710E60
BOOL CResTXI::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nTXISize = 0;
    m_pTXIData = 0;
    return TRUE;
}
// PC 0x005D4C60
BOOL CResTXI::OnResourceServiced()
{
    if (m_pResource == 0)
    {
        return FALSE;
    }
    if (m_bServiced != FALSE)
    {
        return TRUE;
    }
    m_nTXISize = m_nSize;
    m_pTXIData = (unsigned char*)m_pResource;
    m_bServiced = TRUE;
    return TRUE;
}

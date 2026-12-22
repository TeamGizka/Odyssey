#include "exoresman.h"
// PC 0x00784600 GOG 0x007843B0 Xbox 0x00331900
CResTXI::CResTXI()
{
    m_bServiced = FALSE;
    m_nTXISize = 0;
    m_pTXIData = 0;
    m_bAllocPrefix = TRUE;
}
// PC 0x00784630 GOG 0x007843E0
CResTXI::~CResTXI()
{
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
void* CResTXI::GetTXIDataPtr()
{
    return m_pTXIData;
}
// PC 0x007846A0 GOG 0x00784450 Xbox 0x0015B870
unsigned long CResTXI::GetTXISize()
{
    return m_nTXISize;
}

// Dead code: not in the PC executable
BOOL CResTXI::IsLoaded()
{
    return m_bServiced;
}
// PC 0x007845C0 GOG 0x00784460 Xbox 0x00331990
BOOL CResTXI::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nTXISize = 0;
    m_pTXIData = 0;
    return TRUE;
}
// PC 0x0077FE60 GOG 0x0062B5A0 Xbox 0x00161470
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

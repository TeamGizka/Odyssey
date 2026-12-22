#include "exoresman.h"
// PC 0x0062B6A0 GOG 0x0062B570 Xbox 0x00161400
CResLYT::CResLYT()
{
    m_bServiced = FALSE;
    m_nLYTSize = 0;
    m_pLYTData = 0;
}
// PC 0x0062B6C0 GOG 0x0062B590
CResLYT::~CResLYT()
{
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
unsigned char* CResLYT::GetLYTDataPtr()
{
    return m_pLYTData;
}
// PC 0x007846A0 GOG 0x00784450 Xbox 0x0015B870
int CResLYT::GetLYTSize()
{
    return m_nLYTSize;
}

// Dead code: not in the PC executable
BOOL CResLYT::IsLoaded()
{
    return m_bServiced;
}
// PC 0x007845C0 GOG 0x00784460 Xbox 0x00331990
BOOL CResLYT::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nLYTSize = 0;
    m_pLYTData = 0;
    return TRUE;
}
// PC 0x0077FE60 GOG 0x0062B5A0 Xbox 0x00161470
BOOL CResLYT::OnResourceServiced()
{
    if (m_pResource == 0)
    {
        return FALSE;
    }

    if (m_bServiced != FALSE)
    {
        return TRUE;
    }

    m_nLYTSize = m_nSize;
    m_pLYTData = (unsigned char*)m_pResource;
    m_bServiced = TRUE;
    return TRUE;
}

#include "exoresman.h"
// PC 0x005DF3A0  Xbox 0x0014ED60
CResLYT::CResLYT()
{
    m_bServiced = FALSE;
    m_nLYTSize = 0;
    m_pLYTData = 0;
}
// PC 0x005DF3C0  Xbox 0x0014ED80
CResLYT::~CResLYT()
{
}
// PC 0x00404DD0
unsigned char* CResLYT::GetLYTDataPtr()
{
    return m_pLYTData;
}
// PC 0x00710E50
int CResLYT::GetLYTSize()
{
    return m_nLYTSize;
}
// Dead code: not in the PC executable
BOOL CResLYT::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00710E60
BOOL CResLYT::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nLYTSize = 0;
    m_pLYTData = 0;
    return TRUE;
}
// PC 0x005D4C60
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

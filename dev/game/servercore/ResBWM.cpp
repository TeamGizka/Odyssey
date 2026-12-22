#include <string.h>

#include "ResBWM.h"
// PC 0x006160B0 GOG 0x00616090 Xbox 0x002659A0
CResBWM::CResBWM()
{
    m_bServiced = FALSE;
}
// PC 0x006160D0 GOG 0x006160B0
CResBWM::~CResBWM()
{
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
unsigned char* CResBWM::GetBWMDataPtr()
{
    return m_pBWMData;
}
// PC 0x007846A0 GOG 0x00784450 Xbox 0x0015B870
unsigned long CResBWM::GetBWMSize()
{
    return m_nBWMSize;
}
// PC 0x006160E0 GOG 0x006160C0 Xbox 0x002659E0
int CResBWM::OnResourceServiced()
{
    int nResult = (int)m_pResource;
    if (nResult == 0)
    {
        return nResult;
    }
    if (m_bServiced != FALSE)
    {
        return 1;
    }
    m_nBWMSize = m_nSize;
    m_pBWMData = (unsigned char*)m_pResource;
    m_pBWMHeader = (_CSWWalkMeshHeader*)m_pBWMData;
    if (strncmp((const char*)m_pBWMData, "BWM V1.0", 8) != 0)
    {
        m_pBWMHeader = NULL;
    }
    m_bServiced = TRUE;
    return 1;
}
// PC 0x00784760 GOG 0x00784610 Xbox 0x002659C0
BOOL CResBWM::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nBWMSize = 0;
    m_pBWMData = 0;
    m_pBWMHeader = 0;
    return TRUE;
}
// PC 0x00616130 GOG 0x00616110 Xbox 0x00265A30
BOOL CResBWM::IsBinary()
{
    return strncmp((const char*)m_pBWMData, "BWM V1.0", 8) == 0;
}

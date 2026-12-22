#include "exoresman.h"
// PC 0x00784580 GOG 0x00784350 Xbox 0x003318A0
CResVIS::CResVIS()
{
    m_bServiced = FALSE;
    m_nVISSize = 0;
    m_pVISData = 0;
    m_bAllocPrefix = TRUE;
}
// PC 0x007845B0 GOG 0x00784380
CResVIS::~CResVIS()
{
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
unsigned char* CResVIS::GetVISDataPtr()
{
    return m_pVISData;
}
// PC 0x007846A0 GOG 0x00784450 Xbox 0x0015B870
unsigned long CResVIS::GetVISSize()
{
    return m_nVISSize;
}

// Dead code: not in the PC executable
BOOL CResVIS::IsLoaded()
{
    return m_bServiced;
}
// PC 0x007845C0 GOG 0x00784460 Xbox 0x00331990
BOOL CResVIS::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nVISSize = 0;
    m_pVISData = 0;
    return TRUE;
}
// PC 0x0077FE60 GOG 0x0062B5A0 Xbox 0x00161470
BOOL CResVIS::OnResourceServiced()
{
    if (m_pResource == 0)
    {
        return FALSE;
    }
    if (m_bServiced != FALSE)
    {
        return TRUE;
    }
    m_nVISSize = m_nSize;
    m_pVISData = (unsigned char*)m_pResource;
    m_bServiced = TRUE;
    return TRUE;
}

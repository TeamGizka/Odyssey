#include "exoresman.h"
// PC 0x0077FE30 GOG 0x0077FC30 Xbox 0x00161450
CResLIP::CResLIP()
{
    m_bServiced = FALSE;
    m_nLIPSize = 0;
    m_pLIPData = 0;
}
// PC 0x0077FE50 GOG 0x0077FC50
CResLIP::~CResLIP()
{
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
char* CResLIP::GetLIPDataPtr()
{
    return m_pLIPData;
}

// Dead code: not in the PC executable
unsigned long CResLIP::GetLIPSize()
{
    return m_nLIPSize;
}

// Dead code: not in the PC executable
BOOL CResLIP::IsLoaded()
{
    return m_bServiced;
}
// PC 0x007845C0 GOG 0x00784460 Xbox 0x00331990
BOOL CResLIP::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nLIPSize = 0;
    m_pLIPData = 0;
    return TRUE;
}
// PC 0x0077FE60 GOG 0x0062B5A0 Xbox 0x00161470
BOOL CResLIP::OnResourceServiced()
{
    char* pData;

    pData = (char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bServiced != FALSE)
    {
        return TRUE;
    }

    m_nLIPSize = m_nSize;
    m_pLIPData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

#include "exoresman.h"
// PC 0x007847E0 GOG 0x00784590 Xbox 0x00331AD0
CRes4PC::CRes4PC()
{
    m_bLoaded = FALSE;
    m_n4PCSize = 0;
    m_p4PCData = NULL;
    m_pHeader = NULL;
    m_bAllocPrefix = TRUE;
}
// PC 0x00784810 GOG 0x007845C0
CRes4PC::~CRes4PC()
{
}

// Dead code: not in the PC executable
BOOL CRes4PC::Copy4PCData(unsigned char* p4PCData)
{
    if (!m_bLoaded)
    {
        return FALSE;
    }
    memcpy(p4PCData, m_p4PCData, m_n4PCSize);
    return TRUE;
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
unsigned char* CRes4PC::Get4PCDataPtr()
{
    return m_p4PCData;
}
// PC 0x00784820 GOG 0x007845D0 Xbox 0x00331B00
BOOL CRes4PC::Get4PCAttrib(unsigned long* pnWidth, unsigned long* pnHeight, float* pfAlpha, int* pnFormat)
{
    if (m_pHeader == NULL)
    {
        return FALSE;
    }
    *pnWidth = m_pHeader[0];
    *pnHeight = m_pHeader[1];
    *pfAlpha = ((float*)m_pHeader)[2];
    *pnFormat = m_pHeader[3];
    return TRUE;
}

// Dead code: not in the PC executable
unsigned long* CRes4PC::Get4PCHeaderPtr()
{
    return m_pHeader;
}

// Dead code: not in the PC executable
unsigned long CRes4PC::Get4PCSize()
{
    return m_n4PCSize;
}

// Dead code: not in the PC executable
BOOL CRes4PC::IsLoaded()
{
    return m_bLoaded;
}
// PC 0x00784760 GOG 0x00784610 Xbox 0x002659C0
BOOL CRes4PC::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_n4PCSize = 0;
    m_p4PCData = NULL;
    m_pHeader = NULL;
    return TRUE;
}
// PC 0x00784860 GOG 0x00784630 Xbox 0x00331B50
BOOL CRes4PC::OnResourceServiced()
{
    unsigned char* pResource = (unsigned char*)m_pResource;
    if (pResource == NULL)
    {
        return FALSE;
    }
    if (m_bLoaded)
    {
        return TRUE;
    }
    if (m_pHeader != NULL)
    {
        return FALSE;
    }
    if (m_p4PCData != NULL)
    {
        return FALSE;
    }
    m_pHeader = (unsigned long*)pResource;
    m_p4PCData = pResource + 16;
    m_bLoaded = TRUE;
    return TRUE;
}

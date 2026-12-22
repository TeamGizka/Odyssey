#include "exoresman.h"
// PC 0x0041FF20 GOG 0x0041FF30 Xbox 0x00161310
CRes2DA::CRes2DA()
{
    m_bServiced = FALSE;
    m_n2DASize = 0;
    m_p2DAData = 0;
    m_p2DAHeader = 0;
    m_bPacked = FALSE;
}
// PC 0x0041FF50 GOG 0x0041FF60
CRes2DA::~CRes2DA()
{
}

// Dead code: not in the PC executable
unsigned long* CRes2DA::Get2DAHeaderPtr()
{
    return m_p2DAHeader;
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
void* CRes2DA::Get2DADataPtr()
{
    return m_p2DAData;
}
// PC 0x007846A0 GOG 0x00784450 Xbox 0x0015B870
unsigned long CRes2DA::Get2DASize()
{
    return m_n2DASize;
}

// Dead code: not in the PC executable
BOOL CRes2DA::IsLoaded()
{
    return m_bServiced;
}
// PC 0x0041FF60 GOG 0x0041FF70 Xbox 0x00161350
BOOL CRes2DA::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_n2DASize = 0;
    m_p2DAData = 0;
    m_p2DAHeader = 0;
    m_bPacked = FALSE;
    return TRUE;
}
// PC 0x0041FF80 GOG 0x0041FF90 Xbox 0x00161370
BOOL CRes2DA::OnResourceServiced()
{
    unsigned long* pData = (unsigned long*)m_pResource;
    if (pData == 0)
    {
        return FALSE;
    }

    if (m_bServiced != FALSE)
    {
        return TRUE;
    }

    m_n2DASize = m_nSize - 8;
    m_p2DAHeader = pData;
    if (pData[0] != 0x20414432)
    {
        OnResourceFreed();
        return FALSE;
    }

    if (pData[1] == 0x622E3256)
    {
        m_bPacked = TRUE;
    }
    else if (pData[1] != 0x302E3256)
    {
        OnResourceFreed();
        return FALSE;
    }

    m_p2DAData = pData + 2;
    m_bServiced = TRUE;
    return TRUE;
}

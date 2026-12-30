#include "res2da.h"

// PC 0x0065E5C0
CRes2DA::CRes2DA()
{
    m_bLoaded = FALSE;
    m_n2DASize = 0;
    m_p2DAData = NULL;
    m_p2DAHeader = 0;
    m_bPacked = FALSE;
}

// PC 0x0065E5F0
CRes2DA::~CRes2DA()
{
}

void* CRes2DA::Get2DADataPtr()
{
    return m_p2DAData;
}

unsigned int CRes2DA::Get2DASize()
{
    return m_n2DASize;
}

BOOL CRes2DA::IsLoaded()
{
    return m_bLoaded;
}

// PC 0x0065E610
BOOL CRes2DA::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_n2DASize = 0;
    m_p2DAData = NULL;
    m_p2DAHeader = 0;
    m_bPacked = FALSE;
    return TRUE;
}

// PC 0x0065E630
BOOL CRes2DA::OnResourceServiced()
{
    unsigned int* pData = (unsigned int*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded != FALSE)
    {
        return TRUE;
    }

    m_n2DASize = m_nSize - 8;
    m_p2DAHeader = (unsigned int)pData;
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
    m_bLoaded = TRUE;
    return TRUE;
}

unsigned int* CRes2DA::Get2DAHeaderPtr()
{
    return (unsigned int*)m_p2DAHeader;
}

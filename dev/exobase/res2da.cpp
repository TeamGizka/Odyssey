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

unsigned long CRes2DA::Get2DASize()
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
    unsigned long* pData = (unsigned long*)m_pResource;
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
    if (pData[0] != EXO2DA_FILE_TYPE)
    {
        OnResourceFreed();
        return FALSE;
    }

    if (pData[1] == EXO2DA_FILE_VERSION_BINARY)
    {
        m_bPacked = TRUE;
    }
    else if (pData[1] != EXO2DA_FILE_VERSION)
    {
        OnResourceFreed();
        return FALSE;
    }

    m_p2DAData = pData + 2;
    m_bLoaded = TRUE;
    return TRUE;
}

unsigned long* CRes2DA::Get2DAHeaderPtr()
{
    return (unsigned long*)m_p2DAHeader;
}

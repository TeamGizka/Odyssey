#include "exoresman.h"

// PC 0x0065E5C0
CRes2DA::CRes2DA()
{
    m_bServiced = FALSE;
    m_n2DASize = 0;
    m_p2DAData = NULL;
    m_p2DAHeader = 0;
    m_bPacked = FALSE;
}

// PC 0x0065E5F0
CRes2DA::~CRes2DA()
{
}

// PC 0x0065E610
int CRes2DA::OnResourceFreed()
{
    m_bServiced = 0;
    m_n2DASize = 0;
    m_p2DAData = NULL;
    m_p2DAHeader = 0;
    m_bPacked = 0;
    return 1;
}

// PC 0x0065E630
int CRes2DA::OnResourceServiced()
{
    unsigned int* pData = (unsigned int*)m_pResource;
    if (pData == 0)
    {
        return 0;
    }

    if (m_bServiced != 0)
    {
        return 1;
    }

    m_n2DASize = m_nSize - 8;
    m_p2DAHeader = (unsigned int)pData;
    if (pData[0] != 0x20414432)
    {
        OnResourceFreed();
        return 0;
    }

    if (pData[1] == 0x622E3256)
    {
        m_bPacked = 1;
    }
    else if (pData[1] != 0x302E3256)
    {
        OnResourceFreed();
        return 0;
    }

    m_p2DAData = pData + 2;
    m_bServiced = 1;
    return 1;
}


unsigned int* CRes2DA::Get2DAHeaderPtr()
{
    return (unsigned int*)m_p2DAHeader;
}

void* CRes2DA::Get2DADataPtr()
{
    return m_p2DAData;
}

unsigned int CRes2DA::Get2DASize()
{
    return m_n2DASize;
}

int CRes2DA::IsLoaded()
{
    return m_bServiced;
}

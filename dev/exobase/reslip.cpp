#include "exoresman.h"

// PC 0x00664DD0
CResLIP::CResLIP()
{
    m_bServiced = FALSE;
    m_nLIPSize = 0;
    m_pLIPData = NULL;
}

// PC 0x00664DF0
CResLIP::~CResLIP()
{
}

// PC 0x00664E00
CResBIP::CResBIP()
{
    m_bServiced = 0;
    m_nBIPSize = 0;
    m_pBIPData = 0;
}

// PC 0x00664E20
CResBIP::~CResBIP()
{
}

// PC 0x00664E30
int CResLIP::OnResourceServiced()
{
    char* pData;

    pData = (char*)m_pResource;
    if (pData == NULL)
    {
        return 0;
    }

    if (m_bServiced != 0)
    {
        return 1;
    }

    m_nLIPSize = m_nSize;
    m_pLIPData = pData;
    m_bServiced = 1;
    return 1;
}

int CResLIP::OnResourceFreed()
{
    m_bServiced = 0;
    m_nLIPSize = 0;
    m_pLIPData = NULL;
    return 1;
}

int CResBIP::OnResourceServiced()
{
    char* pData;

    pData = (char*)m_pResource;
    if (pData == NULL)
    {
        return 0;
    }

    if (m_bServiced != 0)
    {
        return 1;
    }

    m_nBIPSize = m_nSize;
    m_pBIPData = pData;
    m_bServiced = 1;
    return 1;
}

int CResBIP::OnResourceFreed()
{
    m_bServiced = 0;
    m_nBIPSize = 0;
    m_pBIPData = 0;
    return 1;
}

#include "exoresman.h"

// PC 0x00664DD0
CResLIP::CResLIP()
{
    m_bLoaded = FALSE;
    m_nLIPSize = 0;
    m_pLIPData = NULL;
}

// PC 0x00664DF0
CResLIP::~CResLIP()
{
}

BOOL CResLIP::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nLIPSize = 0;
    m_pLIPData = NULL;
    return TRUE;
}

// PC 0x00664E30
BOOL CResLIP::OnResourceServiced()
{
    char* pData;

    pData = (char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded != FALSE)
    {
        return TRUE;
    }

    m_nLIPSize = m_nSize;
    m_pLIPData = pData;
    m_bLoaded = TRUE;
    return TRUE;
}

// PC 0x00664E00
CResBIP::CResBIP()
{
    m_bServiced = FALSE;
    m_nBIPSize = 0;
    m_pBIPData = NULL;
}

// PC 0x00664E20
CResBIP::~CResBIP()
{
}

void* CResBIP::GetLIPDataPtr()
{
    return m_pBIPData;
}

unsigned long CResBIP::GetLIPSize()
{
    return m_nBIPSize;
}

BOOL CResBIP::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nBIPSize = 0;
    m_pBIPData = NULL;
    return TRUE;
}

BOOL CResBIP::OnResourceServiced()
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

    m_nBIPSize = m_nSize;
    m_pBIPData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

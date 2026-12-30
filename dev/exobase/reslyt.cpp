#include "exoresman.h"

// PC 0x00664D70
CResLYT::CResLYT()
{
    m_bLoaded = FALSE;
    m_nLYTSize = 0;
    m_pLYTData = NULL;
}


CResLYT::~CResLYT()
{
}

unsigned char* CResLYT::GetLYTDataPtr()
{
    return m_pLYTData;
}

int CResLYT::GetLYTSize()
{
    return m_nLYTSize;
}

BOOL CResLYT::IsLoaded()
{
    return m_bLoaded;
}

BOOL CResLYT::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nLYTSize = 0;
    m_pLYTData = NULL;
    return TRUE;
}

BOOL CResLYT::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded != FALSE)
    {
        return TRUE;
    }

    m_nLYTSize = m_nSize;
    m_pLYTData = (unsigned char*)m_pResource;
    m_bLoaded = TRUE;
    return TRUE;
}

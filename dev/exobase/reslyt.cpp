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

int CResLYT::IsLoaded()
{
    return m_bLoaded;
}

int CResLYT::OnResourceFreed()
{
    m_bLoaded = 0;
    m_nLYTSize = 0;
    m_pLYTData = NULL;
    return 1;
}

int CResLYT::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return 0;
    }

    if (m_bLoaded != 0)
    {
        return 1;
    }

    m_nLYTSize = m_nSize;
    m_pLYTData = (unsigned char*)m_pResource;
    m_bLoaded = 1;
    return 1;
}

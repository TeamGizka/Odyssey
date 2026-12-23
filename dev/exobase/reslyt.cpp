#include "exoresman.h"

// PC 0x00664D70
CResLYT::CResLYT()
{
    m_bServiced = FALSE;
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
    return m_bServiced;
}

int CResLYT::OnResourceFreed()
{
    m_bServiced = 0;
    m_nLYTSize = 0;
    m_pLYTData = NULL;
    return 1;
}

int CResLYT::OnResourceServiced()
{
    if (m_pResource == 0)
    {
        return 0;
    }

    if (m_bServiced != 0)
    {
        return 1;
    }

    m_nLYTSize = m_nSize;
    m_pLYTData = (unsigned char*)m_pResource;
    m_bServiced = 1;
    return 1;
}

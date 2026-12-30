#include "exoresman.h"

// PC 0x00697B80
CResNCS::CResNCS()
{
    m_bLoaded = FALSE;
    m_nNCSSize = 0;
    m_pNCSData = NULL;
}

CResNCS::~CResNCS()
{
}

char* CResNCS::GetNCSDataPtr()
{
    return (char*)m_pNCSData;
}

unsigned long CResNCS::GetNCSSize()
{
    return m_nNCSSize;
}

BOOL CResNCS::IsLoaded()
{
    return m_bLoaded;
}

BOOL CResNCS::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nNCSSize = 0;
    m_pNCSData = NULL;
    return TRUE;
}

BOOL CResNCS::OnResourceServiced()
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded)
    {
        return TRUE;
    }

    m_nNCSSize = m_nSize;
    m_pNCSData = pData;
    m_bLoaded = TRUE;
    return TRUE;
}

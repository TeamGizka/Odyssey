#include "exoresman.h"

// PC 0x00697B80
CResNCS::CResNCS()
{
    m_bServiced = FALSE;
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

unsigned int CResNCS::GetNCSSize()
{
    return m_nNCSSize;
}

int CResNCS::IsLoaded()
{
    return m_bServiced;
}

int CResNCS::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nNCSSize = 0;
    m_pNCSData = NULL;
    return TRUE;
}

int CResNCS::OnResourceServiced()
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bServiced)
    {
        return TRUE;
    }

    m_nNCSSize = m_nSize;
    m_pNCSData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

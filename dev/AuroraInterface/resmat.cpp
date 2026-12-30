#include "exoresman.h"
// PC 0x0064FC20
CResMAT::CResMAT()
{
    m_bServiced = FALSE;
    m_nMATSize = 0;
    m_pMATData = NULL;
    m_bAllocPrefix = TRUE;
}
// PC 0x0064FC50
CResMAT::~CResMAT()
{
}

unsigned char* CResMAT::GetMATDataPtr()
{
    return m_pMATData;
}
unsigned int CResMAT::GetMATSize()
{
    return m_nMATSize;
}
BOOL CResMAT::IsLoaded()
{
    return m_bServiced;
}
BOOL CResMAT::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nMATSize = 0;
    m_pMATData = NULL;
    return TRUE;
}
BOOL CResMAT::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }
    if (m_bServiced != FALSE)
    {
        return TRUE;
    }
    m_nMATSize = m_nSize;
    m_pMATData = (unsigned char*)m_pResource;
    m_bServiced = TRUE;
    return TRUE;
}

// PC 0x0064FC60
CResMAB::CResMAB()
{
    m_bServiced = FALSE;
    m_nMABSize = 0;
    m_pMABData = NULL;
    m_bAllocPrefix = TRUE;
}
// PC 0x0064FC90
CResMAB::~CResMAB()
{
}

unsigned char* CResMAB::GetMABDataPtr()
{
    return m_pMABData;
}
unsigned int CResMAB::GetMABSize()
{
    return m_nMABSize;
}
BOOL CResMAB::IsLoaded()
{
    return m_bServiced;
}
BOOL CResMAB::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nMABSize = 0;
    m_pMABData = NULL;
    return TRUE;
}
BOOL CResMAB::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }
    if (m_bServiced != FALSE)
    {
        return TRUE;
    }
    m_nMABSize = m_nSize;
    m_pMABData = (unsigned char*)m_pResource;
    m_bServiced = TRUE;
    return TRUE;
}

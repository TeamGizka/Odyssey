#include "exoresman.h"
#include "scriptinternal.h"

// PC 0x0069C550
CResNSS::CResNSS()
{
    m_bLoaded = FALSE;
    m_nNSSSize = 0;
    m_pNSSData = NULL;
}

// PC 0x0069C570
CResNSS::~CResNSS()
{
}

unsigned char* CResNSS::GetNSSDataPtr()
{
    return m_pNSSData;
}

unsigned long CResNSS::GetNSSSize()
{
    return m_nNSSSize;
}

BOOL CResNSS::IsLoaded()
{
    return m_bLoaded;
}

BOOL CResNSS::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nNSSSize = 0;
    m_pNSSData = NULL;
    return TRUE;
}

BOOL CResNSS::OnResourceServiced()
{
    unsigned char* pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded)
    {
        return TRUE;
    }

    m_nNSSSize = m_nSize;
    m_pNSSData = pData;
    m_bLoaded = TRUE;
    return TRUE;
}

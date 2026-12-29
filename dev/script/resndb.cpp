#include "exoresman.h"
#include "scriptinternal.h"

// PC 0x0069C500
CResNDB::CResNDB()
{
    m_bServiced = FALSE;
    m_nNDBSize = 0;
    m_pNDBData = NULL;
}

// PC 0x0069C520
CResNDB::~CResNDB()
{
}

char* CResNDB::GetNDBDataPtr()
{
    return (char*)m_pNDBData;
}

unsigned long CResNDB::GetNDBSize()
{
    return m_nNDBSize;
}

BOOL CResNDB::IsLoaded()
{
    return m_bServiced;
}

BOOL CResNDB::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nNDBSize = 0;
    m_pNDBData = NULL;
    return TRUE;
}

BOOL CResNDB::OnResourceServiced()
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

    m_nNDBSize = m_nSize;
    m_pNDBData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

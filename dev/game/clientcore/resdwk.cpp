#include "exoresman.h"

// Dead code: not in the PC executable
CResDWK::CResDWK()
{
    m_bServiced = FALSE;
    m_nDWKSize = 0;
    m_pDWKData = 0;
    m_bAllocPrefix = TRUE;
}

// Dead code: not in the PC executable
CResDWK::~CResDWK()
{
}

// Dead code: not in the PC executable
unsigned char* CResDWK::GetDWKDataPtr()
{
    return m_pDWKData;
}

// Dead code: not in the PC executable
unsigned long CResDWK::GetDWKSize()
{
    return m_nDWKSize;
}

// Dead code: not in the PC executable
BOOL CResDWK::IsLoaded()
{
    return m_bServiced;
}

// Dead code: not in the PC executable
BOOL CResDWK::OnResourceFreed()  // Xbox 0x00331990
{
    m_bServiced = FALSE;
    m_nDWKSize = 0;
    m_pDWKData = 0;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResDWK::OnResourceServiced()  // Xbox 0x00161470
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bServiced != FALSE)
    {
        return TRUE;
    }

    m_nDWKSize = m_nSize;
    m_pDWKData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

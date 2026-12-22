#include "exoresman.h"
#include "nwscriptinternal.h"
// Dead code: not in the PC executable
CResNSS::CResNSS()
{
    m_bLoaded = FALSE;
    m_nNSSSize = 0;
    m_pNSSData = NULL;
}
// Dead code: not in the PC executable
CResNSS::~CResNSS()
{
}
// Dead code: not in the PC executable
unsigned char* CResNSS::GetNSSDataPtr()
{
    return m_pNSSData;
}
// Dead code: not in the PC executable
unsigned long CResNSS::GetNSSSize()
{
    return m_nNSSSize;
}
// Dead code: not in the PC executable
BOOL CResNSS::IsLoaded()
{
    return m_bLoaded;
}
// Dead code: not in the PC executable
BOOL CResNSS::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nNSSSize = 0;
    m_pNSSData = 0;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL CResNSS::OnResourceServiced()
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded != FALSE)
    {
        return TRUE;
    }

    m_nNSSSize = m_nSize;
    m_pNSSData = pData;
    m_bLoaded = TRUE;
    return TRUE;
}

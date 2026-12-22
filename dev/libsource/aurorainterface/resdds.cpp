#include "exoresman.h"
// PC 0x007846D0 GOG 0x007844A0 Xbox 0x003319E0
CResDDS::CResDDS()
{
    m_bServiced = FALSE;
    m_nDDSSize = 0;
    m_pDDSData = NULL;
    m_pHeader = NULL;
    m_bAllocPrefix = TRUE;
}
// PC 0x00784700 GOG 0x007844D0
CResDDS::~CResDDS()
{
}

// Dead code: not in the PC executable
BOOL CResDDS::CopyDDSData(unsigned char* pDDSData)
{
    if (!m_bServiced)
    {
        return FALSE;
    }
    memcpy(pDDSData, m_pDDSData, m_nDDSSize);
    return TRUE;
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
unsigned char* CResDDS::GetDDSDataPtr()
{
    return m_pDDSData;
}
// PC 0x00784710 GOG 0x007844E0 Xbox 0x00331A10
BOOL CResDDS::GetDDSAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnBpp, unsigned long* pnSize, float* pfAlpha)
{
    if (m_pHeader == NULL)
    {
        return FALSE;
    }
    *pnWidth = m_pHeader[0];
    *pnHeight = m_pHeader[1];
    *pnBpp = ((unsigned char*)m_pHeader)[8];
    *pnSize = m_pHeader[3];
    *pfAlpha = ((float*)m_pHeader)[4];
    return TRUE;
}

// Dead code: not in the PC executable
unsigned long* CResDDS::GetDDSHeaderPtr()
{
    return m_pHeader;
}

// Dead code: not in the PC executable
int CResDDS::GetDDSSize()
{
    return m_nDDSSize;
}

// Dead code: not in the PC executable
BOOL CResDDS::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00784760 GOG 0x00784610 Xbox 0x002659C0
BOOL CResDDS::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nDDSSize = 0;
    m_pDDSData = NULL;
    m_pHeader = NULL;
    return TRUE;
}
// PC 0x00784780 GOG 0x00784530 Xbox 0x00331A60
BOOL CResDDS::OnResourceServiced()
{
    unsigned char* pResource = (unsigned char*)m_pResource;
    if (pResource == NULL)
    {
        return FALSE;
    }
    if (m_bServiced)
    {
        return TRUE;
    }
    if (m_pHeader != NULL)
    {
        return FALSE;
    }
    if (m_pDDSData != NULL)
    {
        return FALSE;
    }
    m_pHeader = (unsigned long*)pResource;
    m_pDDSData = pResource + 20;
    m_bServiced = TRUE;
    return TRUE;
}

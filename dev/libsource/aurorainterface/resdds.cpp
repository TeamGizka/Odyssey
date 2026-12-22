#include "exoresman.h"
// PC 0x00710EA0  Xbox 0x002FB0F0
CResDDS::CResDDS()
{
    m_bServiced = FALSE;
    m_nDDSSize = 0;
    m_pDDSData = NULL;
    m_pHeader = NULL;
    m_bAllocPrefix = TRUE;
}
// PC 0x00710ED0  Xbox 0x002FB120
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
// PC 0x00404DD0
unsigned char* CResDDS::GetDDSDataPtr()
{
    return m_pDDSData;
}
// PC 0x00711010
BOOL CResDDS::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nDDSSize = 0;
    m_pDDSData = NULL;
    m_pHeader = NULL;
    return TRUE;
}
// PC 0x00710EE0  Xbox 0x002FB130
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
// PC 0x00710F30  Xbox 0x002FB180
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

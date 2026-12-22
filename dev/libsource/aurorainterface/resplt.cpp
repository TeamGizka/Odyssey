#include "exoresman.h"
// PC 0x00710B50  Xbox 0x002FAD80
CResPLT::CResPLT()
{
    m_bDecoded = FALSE;
    m_bCompressed = FALSE;
    m_bServiced = FALSE;
    m_nPLTSize = 0;
    m_nDataSize = 0;
    m_pPLTData = 0;
    m_pPLTHeader = 0;
    m_bAllocSuffix = TRUE;
}
// PC 0x00710B80  Xbox 0x002FADB0
CResPLT::~CResPLT()
{
}
// Dead code: not in the PC executable
BOOL CResPLT::CopyPLTData(unsigned char* pPLTData)
{
    if (m_bServiced == FALSE)
    {
        return FALSE;
    }
    memcpy(pPLTData, m_pPLTData, m_nPLTSize);
    return TRUE;
}
// PC 0x00710B90  Xbox 0x002FADC0
BOOL CResPLT::GetPLTAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned long* pnReserved)
{
    if (m_pPLTHeader == 0)
    {
        return FALSE;
    }
    *pnWidth = m_pPLTHeader[4];
    *pnHeight = m_pPLTHeader[5];
    *pnReserved = m_pPLTHeader[2];
    return TRUE;
}
// PC 0x00710BD0  Xbox 0x002FAE00
BOOL CResPLT::OnResourceFreed()
{
    if (m_bDecoded != FALSE && m_pPLTData != 0)
    {
        delete m_pPLTData;
    }
    m_bDecoded = FALSE;
    m_bCompressed = FALSE;
    m_bServiced = FALSE;
    m_nPLTSize = 0;
    m_nDataSize = 0;
    m_pPLTData = 0;
    m_pPLTHeader = 0;
    return TRUE;
}
// PC 0x00710CC0  Xbox 0x002FAEF0
BOOL CResPLT::OnResourceServiced()
{
    unsigned long* pHeader = (unsigned long*)m_pResource;
    if (pHeader == 0)
    {
        return FALSE;
    }
    if (m_bServiced == FALSE)
    {
        if (m_pPLTHeader != 0)
        {
            return FALSE;
        }
        if (m_pPLTData != 0)
        {
            return FALSE;
        }
        m_pPLTHeader = pHeader;
        if (pHeader[0] != PLT_FILE_SIGNATURE)
        {
            return FALSE;
        }
        BOOL bResult;
        if (pHeader[3] != 0)
        {
            m_bCompressed = TRUE;
            m_nDataSize = m_nSize - 24;
            m_pPLTData = (unsigned char*)(pHeader + 6);
            bResult = ReadRLEPLT();
        }
        else
        {
            m_bCompressed = FALSE;
            m_bDecoded = FALSE;
            m_nPLTSize = m_nSize - 24;
            m_nDataSize = m_nSize - 24;
            m_pPLTData = (unsigned char*)(pHeader + 6);
            bResult = TRUE;
        }
        if (bResult == FALSE)
        {
            OnResourceFreed();
            return FALSE;
        }
        m_bServiced = TRUE;
    }
    return TRUE;
}
// PC 0x00710C10  Xbox 0x002FAE40
BOOL CResPLT::ReadRLEPLT()
{
    unsigned char* pSource = m_pPLTData;
    m_pPLTData = (unsigned char*)operator new(m_nPLTSize);
    if (m_pPLTData == 0)
    {
        return FALSE;
    }
    unsigned long nSource = 0;
    unsigned long nDest = 0;
    while (nDest < m_nPLTSize)
    {
        unsigned long nEnd = (pSource[nSource] & 0x7F) + nDest + 1;
        if (pSource[nSource++] & 0x80)
        {
            unsigned char nValue = pSource[nSource];
            ++nSource;
            for (; nDest < nEnd; ++nDest)
            {
                m_pPLTData[nDest] = nValue;
            }
        }
        else
        {
            for (; nDest < nEnd; ++nSource)
            {
                m_pPLTData[nDest] = pSource[nSource];
                ++nDest;
            }
        }
    }
    m_bDecoded = TRUE;
    return TRUE;
}
// PC 0x00712F90
unsigned char* CResPLT::GetPLTDataPtr()
{
    return m_pPLTData;
}
// Dead code: not in the PC executable
unsigned long* CResPLT::GetPLTHeaderPtr()
{
    return m_pPLTHeader;
}
// Dead code: not in the PC executable
unsigned long CResPLT::GetPLTSize()
{
    return m_nPLTSize;
}
// Dead code: not in the PC executable
BOOL CResPLT::IsCompressed()
{
    return m_bCompressed;
}
// Dead code: not in the PC executable
BOOL CResPLT::IsLoaded()
{
    return m_bServiced;
}

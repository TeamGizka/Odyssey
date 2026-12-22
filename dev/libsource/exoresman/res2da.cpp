#include "exoresman.h"
// PC 0x0041D730  Xbox 0x0014EC80
CRes2DA::CRes2DA()
{
    m_bLoaded = FALSE;
    m_n2DASize = 0;
    m_p2DAData = NULL;
    m_p2DAHeader = 0;
    m_bPacked = FALSE;
}
// PC 0x0041D760  Xbox 0x0014ECB0
CRes2DA::~CRes2DA()
{
}
// Dead code: not in the PC executable
unsigned long* CRes2DA::Get2DAHeaderPtr()
{
    return (unsigned long*)m_p2DAHeader;
}
// PC 0x00404DD0
unsigned char* CRes2DA::Get2DADataPtr()
{
    return m_p2DAData;
}
// PC 0x00710E50
unsigned long CRes2DA::Get2DASize()
{
    return m_n2DASize;
}
// Dead code: not in the PC executable
BOOL CRes2DA::IsLoaded()
{
    return m_bLoaded;
}
// PC 0x0041D770  Xbox 0x0014ECC0
BOOL CRes2DA::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_n2DASize = 0;
    m_p2DAData = NULL;
    m_p2DAHeader = 0;
    m_bPacked = FALSE;
    return TRUE;
}
// PC 0x0041D790  Xbox 0x0014ECE0
BOOL CRes2DA::OnResourceServiced()
{
    unsigned long* pData = (unsigned long*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded)
    {
        return TRUE;
    }

    m_n2DASize = m_nSize - 8;
    m_p2DAHeader = (unsigned long)pData;
    if (pData[0] != EXO2DA_FILE_TYPE)
    {
        OnResourceFreed();
        return FALSE;
    }

    if (pData[1] == 0x622E3256)
    {
        m_bPacked = TRUE;
    }
    else if (pData[1] != EXO2DA_FILE_VERSION)
    {
        OnResourceFreed();
        return FALSE;
    }

    m_p2DAData = (unsigned char*)(pData + 2);
    m_bLoaded = TRUE;
    return TRUE;
}

#include "exoresman.h"
// PC 0x0070C690  Xbox 0x0014EDB0
CResLIP::CResLIP()
{
    m_bServiced = FALSE;
    m_nLIPSize = 0;
    m_pLIPData = 0;
}
// PC 0x0070C6B0  Xbox 0x0014EDD0
CResLIP::~CResLIP()
{
}
// PC 0x00404DD0
char* CResLIP::GetLIPDataPtr()
{
    return m_pLIPData;
}
// Dead code: not in the PC executable
unsigned long CResLIP::GetLIPSize()
{
    return m_nLIPSize;
}
// Dead code: not in the PC executable
BOOL CResLIP::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00710E60
BOOL CResLIP::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nLIPSize = 0;
    m_pLIPData = 0;
    return TRUE;
}
// PC 0x005D4C60
BOOL CResLIP::OnResourceServiced()
{
    char* pData;

    pData = (char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bServiced != FALSE)
    {
        return TRUE;
    }

    m_nLIPSize = m_nSize;
    m_pLIPData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

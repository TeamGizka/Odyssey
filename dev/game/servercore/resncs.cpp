#include "exoresman.h"
// PC 0x005D4C30  Xbox 0x0015BA10
CResNCS::CResNCS()
{
    m_bServiced = FALSE;
    m_nNCSSize = 0;
    m_pNCSData = NULL;
}
// PC 0x005D4C50  Xbox 0x0015BA30
CResNCS::~CResNCS()
{
}
// PC 0x00404DD0
char* CResNCS::GetNCSDataPtr()
{
    return (char*)m_pNCSData;
}
// PC 0x00710E50
unsigned long CResNCS::GetNCSSize()
{
    return m_nNCSSize;
}
// Dead code: not in the PC executable
BOOL CResNCS::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00710E60
BOOL CResNCS::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nNCSSize = 0;
    m_pNCSData = 0;
    return TRUE;
}
// PC 0x005D4C60
BOOL CResNCS::OnResourceServiced()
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

    m_nNCSSize = m_nSize;
    m_pNCSData = pData;
    m_bServiced = TRUE;
    return TRUE;
}
// PC 0x005D4C60
BOOL CResMDX::OnResourceServiced()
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

    m_nMDXSize = m_nSize;
    m_pMDXData = pData;
    m_bServiced = TRUE;
    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  reswok.cpp
//
//  The walkmesh of a room (WOK), as the resource manager holds it.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "reswok.h"

// PC 0x00478400
CResWOK::CResWOK()
{
    m_bServiced = FALSE;
}

// PC 0x00478420
CResWOK::~CResWOK()
{
}

// PC 0x00478430
BOOL CResWOK::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nWOKSize = 0;
    m_pWOKData = NULL;
    m_pWOKHeader = NULL;
    return TRUE;
}

// PC 0x00478450
int CResWOK::OnResourceServiced()
{
    int nResult = (int)m_pResource;
    if (nResult == 0)
    {
        return nResult;
    }
    if (m_bServiced != 0)
    {
        return TRUE;
    }
    m_nWOKSize = m_nSize;
    m_pWOKData = (unsigned char*)m_pResource;
    m_pWOKHeader = (_CWalkMeshHeader*)m_pWOKData;
    if (strncmp((const char*)m_pWOKData, "WOK V1.0", 8) != 0)
    {
        m_pWOKHeader = NULL;
    }
    m_bServiced = TRUE;
    return TRUE;
}

unsigned char* CResWOK::GetWOKDataPtr()
{
    return m_pWOKData;
}

unsigned long CResWOK::GetWOKSize()
{
    return m_nWOKSize;
}

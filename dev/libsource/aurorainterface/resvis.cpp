#include "exoresman.h"
// PC 0x00710D50  Xbox 0x002FAF80
CResVIS::CResVIS()
{
    m_bLoaded = FALSE;
    m_nVISSize = 0;
    m_pVISData = NULL;
    m_bAllocPrefix = TRUE;
}
// PC 0x00710D80  Xbox 0x002FAFB0
CResVIS::~CResVIS()
{
}
// PC 0x00404DD0
unsigned char* CResVIS::GetVISDataPtr()
{
    return m_pVISData;
}
// PC 0x00710E50
unsigned long CResVIS::GetVISSize()
{
    return m_nVISSize;
}
// Dead code: not in the PC executable
BOOL CResVIS::IsLoaded()
{
    return m_bLoaded;
}
// PC 0x00710E60  Xbox 0x002FB020
BOOL CResVIS::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nVISSize = 0;
    m_pVISData = NULL;
    return TRUE;
}
// PC 0x005D4C60  Xbox 0x002FB0A0
BOOL CResVIS::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }
    if (m_bLoaded)
    {
        return TRUE;
    }
    m_nVISSize = m_nSize;
    m_pVISData = (unsigned char*)m_pResource;
    m_bLoaded = TRUE;
    return TRUE;
}

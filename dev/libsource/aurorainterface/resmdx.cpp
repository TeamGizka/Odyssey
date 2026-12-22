#include "exoresman.h"
// PC 0x00710E10  Xbox 0x002FB060
CResMDX::CResMDX()
{
    m_bServiced = FALSE;
    m_nMDXSize = 0;
    m_pMDXData = 0;
    m_bAllocPrefix = TRUE;
}
// PC 0x00710E40  Xbox 0x002FB090
CResMDX::~CResMDX()
{
}
// PC 0x00404DD0
unsigned char* CResMDX::GetMDXDataPtr()
{
    return m_pMDXData;
}
// PC 0x00710E50
unsigned long CResMDX::GetMDXSize()
{
    return m_nMDXSize;
}
// Dead code: not in the PC executable
BOOL CResMDX::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00710E60
BOOL CResMDX::OnResourceFreed()
{
    m_bServiced = FALSE;
    m_nMDXSize = 0;
    m_pMDXData = 0;
    return TRUE;
}

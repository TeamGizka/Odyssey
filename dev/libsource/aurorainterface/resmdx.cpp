#include "exoresman.h"
// PC 0x00784660 GOG 0x00784410 Xbox 0x00331960
CResMDX::CResMDX()
{
    m_bLoaded = FALSE;
    m_nMDXSize = 0;
    m_pMDXData = NULL;
    m_bAllocPrefix = TRUE;
}
// PC 0x00784690 GOG 0x00784440
CResMDX::~CResMDX()
{
}
// PC 0x00404CF0 GOG 0x00404CF0 Xbox 0x00161340
unsigned char* CResMDX::GetMDXDataPtr()
{
    return m_pMDXData;
}
// PC 0x007846A0 GOG 0x00784450 Xbox 0x0015B870
unsigned long CResMDX::GetMDXSize()
{
    return m_nMDXSize;
}

// Dead code: not in the PC executable
BOOL CResMDX::IsLoaded()
{
    return m_bLoaded;
}
// PC 0x007845C0 GOG 0x00784460 Xbox 0x00331990
BOOL CResMDX::OnResourceFreed()
{
    m_bLoaded = FALSE;
    m_nMDXSize = 0;
    m_pMDXData = NULL;
    return TRUE;
}

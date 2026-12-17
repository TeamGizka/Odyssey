#include "exoresman.h"
// PC 0x0064FD40
CResMDX::CResMDX()
{
    m_bServiced = 0;
    m_nMDXSize = 0;
    m_pMDXData = 0;
    m_bAllocSuffix = 1;
}
CResMDX::~CResMDX()
{
}
unsigned char* CResMDX::GetMDXDataPtr()
{
    return m_pMDXData;
}
unsigned int CResMDX::GetMDXSize()
{
    return m_nMDXSize;
}
int CResMDX::IsLoaded()
{
    return m_bServiced;
}
int CResMDX::OnResourceFreed()
{
    m_bServiced = 0;
    m_nMDXSize = 0;
    m_pMDXData = 0;
    return 1;
}

#include "exoresman.h"
// PC 0x0064FC20
CResMAT::CResMAT()
{
    m_bServiced = 0;
    m_nMATSize = 0;
    m_pMATData = 0;
    m_bAllocPrefix = 1;
}
// PC 0x0064FC50
CResMAT::~CResMAT()
{
}
// PC 0x0064FC60
CResMAB::CResMAB()
{
    m_bServiced = 0;
    m_nMABSize = 0;
    m_pMABData = 0;
    m_bAllocPrefix = 1;
}
// PC 0x0064FC90
CResMAB::~CResMAB()
{
}
unsigned char* CResMAT::GetMATDataPtr()
{
    return m_pMATData;
}
unsigned int CResMAT::GetMATSize()
{
    return m_nMATSize;
}
int CResMAT::IsLoaded()
{
    return m_bServiced;
}
int CResMAT::OnResourceFreed()
{
    m_bServiced = 0;
    m_nMATSize = 0;
    m_pMATData = 0;
    return 1;
}
int CResMAT::OnResourceServiced()
{
    if (m_pResource == 0)
    {
        return 0;
    }
    if (m_bServiced != 0)
    {
        return 1;
    }
    m_nMATSize = m_nSize;
    m_pMATData = (unsigned char*)m_pResource;
    m_bServiced = 1;
    return 1;
}
unsigned char* CResMAB::GetMABDataPtr()
{
    return m_pMABData;
}
unsigned int CResMAB::GetMABSize()
{
    return m_nMABSize;
}
int CResMAB::IsLoaded()
{
    return m_bServiced;
}
int CResMAB::OnResourceFreed()
{
    m_bServiced = 0;
    m_nMABSize = 0;
    m_pMABData = 0;
    return 1;
}
int CResMAB::OnResourceServiced()
{
    if (m_pResource == 0)
    {
        return 0;
    }
    if (m_bServiced != 0)
    {
        return 1;
    }
    m_nMABSize = m_nSize;
    m_pMABData = (unsigned char*)m_pResource;
    m_bServiced = 1;
    return 1;
}

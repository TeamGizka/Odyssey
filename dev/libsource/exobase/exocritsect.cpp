#include "exobase.h"
// PC 0x005E9290  Xbox 0x00139D60
CExoCriticalSection::CExoCriticalSection()
{
    m_pcExoCriticalSectionInternal = new CExoCriticalSectionInternal;
}
// PC 0x005E9300  Xbox 0x00139DD0
void CExoCriticalSection::EnterCriticalSection()
{
    m_pcExoCriticalSectionInternal->EnterCriticalSection();
}
// PC 0x005E9310  Xbox 0x00139DE0
void CExoCriticalSection::LeaveCriticalSection()
{
    m_pcExoCriticalSectionInternal->LeaveCriticalSection();
}
// PC 0x005E9320  Xbox 0x00139DF0
CExoCriticalSection::~CExoCriticalSection()
{
    delete m_pcExoCriticalSectionInternal;
    m_pcExoCriticalSectionInternal = 0;
}

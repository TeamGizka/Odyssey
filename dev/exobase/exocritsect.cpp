#include "exobase.h"

CExoCriticalSection::CExoCriticalSection()
{
    ::InitializeCriticalSection(&m_CriticalSection);
}

CExoCriticalSection::~CExoCriticalSection()
{
    ::DeleteCriticalSection(&m_CriticalSection);
}

void CExoCriticalSection::EnterCriticalSection()
{
    ::EnterCriticalSection(&m_CriticalSection);
}

void CExoCriticalSection::LeaveCriticalSection()
{
    ::LeaveCriticalSection(&m_CriticalSection);
}

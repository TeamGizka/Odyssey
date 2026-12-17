#include "CriticalSection.h"

namespace Multithreading
{

// PC 0x004CB280
CriticalSection::CriticalSection(bool a_bRecursive, int a_nProfileCategory)
{
    if (InitializeCriticalSectionAndSpinCount(&m_CriticalSection, 100))
    {
        m_bRecursive = a_bRecursive;
        m_nLockCount = 0;
    }
}

// PC 0x004CB2B0
bool CriticalSection::Lock(DWORD a_nTimeout)
{
    if (!TryEnterCriticalSection(&m_CriticalSection))
    {
        if (a_nTimeout != INFINITE)
        {
            return false;
        }
        EnterCriticalSection(&m_CriticalSection);
    }
    if (!m_bRecursive && m_nLockCount > 0)
    {
        LeaveCriticalSection(&m_CriticalSection);
        return false;
    }
    m_nLockCount++;
    return true;
}

// PC 0x004CB300
bool CriticalSection::Unlock()
{
    m_nLockCount--;
    LeaveCriticalSection(&m_CriticalSection);
    return true;
}

// PC 0x004CB310
CriticalSection::~CriticalSection()
{
    while (m_nLockCount > 0)
    {
        Unlock();
    }
    DeleteCriticalSection(&m_CriticalSection);
}

}

#include "Semaphore.h"

namespace Multithreading
{

// PC 0x004E64D0
Semaphore::Semaphore(LONG a_nInitialCount, LONG a_nMaximumCount)
{
    m_hSemaphore = CreateSemaphoreW(NULL, a_nInitialCount, a_nMaximumCount, NULL);
}

// PC 0x004E64F0
Semaphore::~Semaphore()
{
    CloseHandle(m_hSemaphore);
}

// PC 0x004E6500
bool Semaphore::Wait(DWORD a_nTimeout)
{
    switch (WaitForSingleObject(m_hSemaphore, a_nTimeout))
    {
    case WAIT_OBJECT_0:
        return true;
    case WAIT_ABANDONED:
        return false;
    case WAIT_TIMEOUT:
        return false;
    case WAIT_FAILED:
        return false;
    }
    return false;
}

// PC 0x004E6530
bool Semaphore::Release(LONG a_nCount)
{
    ReleaseSemaphore(m_hSemaphore, a_nCount, NULL);
    return true;
}

}

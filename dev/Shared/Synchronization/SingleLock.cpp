#include "SingleLock.h"

namespace Multithreading
{

// PC 0x004C4D00
SingleLock::SingleLock(CriticalSection* a_pSyncObject, bool a_bInitialLock)
{
    m_bAcquired = false;
    m_pSyncObject = a_pSyncObject;
    if (a_bInitialLock == true)
    {
        if (m_pSyncObject->Lock(INFINITE) == true)
        {
            m_bAcquired = true;
        }
    }
}

// PC 0x004C4D30
SingleLock::~SingleLock()
{
    if (m_bAcquired == true)
    {
        while (!m_pSyncObject->Unlock())
        {
        }
    }
}

// PC 0x004C4D50
bool SingleLock::Lock(DWORD a_nTimeout)
{
    if (m_bAcquired == true)
    {
        return true;
    }
    bool bResult = m_pSyncObject->Lock(0);
    if (!bResult)
    {
        bResult = m_pSyncObject->Lock(a_nTimeout);
    }
    m_bAcquired = bResult;
    return bResult;
}

// PC 0x004C4D80
bool SingleLock::Unlock()
{
    if (!m_bAcquired)
    {
        return false;
    }
    if (!m_pSyncObject->Unlock())
    {
        return false;
    }
    m_bAcquired = false;
    return true;
}

}

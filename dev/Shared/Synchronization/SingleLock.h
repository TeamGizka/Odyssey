#ifndef SINGLELOCK_H
#define SINGLELOCK_H

#include "CriticalSection.h"

namespace Multithreading
{

class SingleLock
{
public:
    SingleLock(CriticalSection* a_pSyncObject, bool a_bInitialLock);
    ~SingleLock();

    bool Lock(DWORD a_nTimeout);
    bool Unlock();

private:
    bool             m_bAcquired;
    CriticalSection* m_pSyncObject;
};

}

#endif // SINGLELOCK_H

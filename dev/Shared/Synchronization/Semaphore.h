#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#include <windows.h>

namespace Multithreading
{

class Semaphore
{
public:
    Semaphore(LONG a_nInitialCount, LONG a_nMaximumCount);
    ~Semaphore();

    bool Wait(DWORD a_nTimeout);
    bool Release(LONG a_nCount);

private:
    HANDLE m_hSemaphore;
};

}

#endif // SEMAPHORE_H

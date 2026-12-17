#ifndef CRITICALSECTION_H
#define CRITICALSECTION_H

#include <windows.h>

namespace ECBase
{
DWORD GetTickCount();
}

extern "C" BOOL WINAPI SwitchToThread(void);

namespace Multithreading
{

class CriticalSection
{
public:
    CriticalSection(bool a_bRecursive, int a_nProfileCategory);
    ~CriticalSection();

    bool Lock(DWORD a_nTimeout);
    bool Unlock();

private:
    CRITICAL_SECTION m_CriticalSection;
    unsigned int     m_nLockCount;
    bool             m_bRecursive;
};

}

#endif // CRITICALSECTION_H

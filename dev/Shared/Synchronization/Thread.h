#ifndef THREAD_H
#define THREAD_H

#include <windows.h>
#include "../BaseClasses/ECString.h"
#include "CriticalSection.h"

namespace ECBase
{
BOOL SwitchToThread();
void Sleep(DWORD a_nMilliseconds);
}

namespace Multithreading
{

class Thread
{
public:
    Thread(unsigned int a_nThreadIndex, const ECBase::ECString& a_sName, bool a_bRunFinalTask, bool a_bOwnsTasks,
           bool a_bSuspended);
    virtual ~Thread();
    virtual int Run();

    bool Resume();
    bool Stop();
    bool WaitForExit();

    static DWORD WINAPI ThreadProc(LPVOID a_pParameter);

    enum
    {
        EXIT_TIMEOUT = 10000
    };

    HANDLE           m_hThread;
    DWORD            m_nThreadId;
    ECBase::ECString m_sName;
    CriticalSection  m_cCriticalSection;
    Thread*          m_pThis;
    unsigned int     m_nThreadIndex;
    bool             m_bRunning;
    bool             m_bStopped;
    bool             m_bRunFinalTask;
    bool             m_bOwnsTasks;
    bool             m_bFinalTaskRun;
};

}

#endif // THREAD_H

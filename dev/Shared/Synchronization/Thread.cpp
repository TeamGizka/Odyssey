#include "Thread.h"
#include "SingleLock.h"
#include "ThreadManager.h"

// PC 0x004E6160
BOOL ECBase::SwitchToThread()
{
    return ::SwitchToThread();
}

// PC 0x004E6170
void ECBase::Sleep(DWORD a_nMilliseconds)
{
    ::Sleep(a_nMilliseconds);
}

namespace Multithreading
{

// PC 0x004E6180
DWORD WINAPI Thread::ThreadProc(LPVOID a_pParameter)
{
    return ((Thread*)a_pParameter)->Run();
}

// PC 0x004E6190
Thread::Thread(unsigned int a_nThreadIndex, const ECBase::ECString& a_sName, bool a_bRunFinalTask, bool a_bOwnsTasks,
               bool a_bSuspended)
    : m_sName(a_sName)
    , m_cCriticalSection(true, 0)
{
    m_nThreadIndex = a_nThreadIndex;
    m_bOwnsTasks = a_bOwnsTasks;
    m_bRunning = false;
    m_bStopped = false;
    m_bRunFinalTask = a_bRunFinalTask;
    m_bFinalTaskRun = false;
    m_pThis = this;
    m_nThreadId = 0;
    m_hThread = CreateThread(NULL, 0, ThreadProc, this, (a_bSuspended == true) ? CREATE_SUSPENDED : 0, &m_nThreadId);
}

// PC 0x004E6240
bool Thread::Resume()
{
    if (m_hThread != NULL)
    {
        return (ResumeThread(m_hThread) != (DWORD)-1) ? true : false;
    }
    return false;
}

// PC 0x004E6260
bool Thread::Stop()
{
    SingleLock cLock(&m_cCriticalSection, false);
    while (!cLock.Lock(INFINITE))
    {
    }
    m_bStopped = true;
    cLock.Unlock();
    return true;
}

// PC 0x004E62E0
bool Thread::WaitForExit()
{
    return (WaitForSingleObject(m_hThread, EXIT_TIMEOUT) == WAIT_OBJECT_0) ? true : false;
}

// PC 0x004E6300
Thread::~Thread()
{
    Stop();
    if (m_hThread != NULL)
    {
        CloseHandle(m_hThread);
    }
}

// PC 0x004E63A0
int Thread::Run()
{
    ThreadManager* pManager = ThreadManager::GetInstance();
    pManager->SetThreadName((DWORD)-1, m_sName.ToAnsi().c_str());
    Task* pTask;
    for (;;)
    {
        pTask = pManager->GetTask(m_nThreadIndex);
        if (pManager->IsShutdown())
        {
            if (pTask == NULL)
            {
                break;
            }
        }
        else if (pTask == NULL)
        {
            continue;
        }
        if (pTask->Execute(1.0f / 60.0f) == Task::TASK_RESULT_FAILED)
        {
            ThreadManager::GetInstance()->QueueTask(pTask, pTask->m_pRequest);
        }
    }
    if (m_bRunFinalTask == true)
    {
        m_bFinalTaskRun = true;
        do
        {
            pTask = pManager->GetTask(m_nThreadIndex);
        }
        while (pTask == NULL);
        pTask->Execute(100.0f);
    }
    m_bStopped = true;
    return 0;
}

}

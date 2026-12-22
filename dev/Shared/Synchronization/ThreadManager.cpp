#include "ThreadManager.h"
#include "Thread.h"

namespace Multithreading
{

#define MS_VC_EXCEPTION 0x406D1388

typedef struct tagTHREADNAME_INFO
{
    DWORD  dwType;
    LPCSTR szName;
    DWORD  dwThreadID;
    DWORD  dwFlags;
} THREADNAME_INFO;

ThreadManager* ThreadManager::s_pInstance = NULL;
DWORD ThreadManager::s_nRenderThreadId = 0;
DWORD ThreadManager::s_nMainThreadId = 0;

// PC 0x004BBD50
bool ThreadManager::ClearShutdown()
{
    return m_ShutdownEvent.Reset();
}

// PC 0x004BBD60
bool ThreadManager::WaitForShutdown()
{
    return m_ShutdownEvent.Wait(INFINITE);
}

// PC 0x004BBD70
void ThreadManager::SetThreadName(DWORD a_nThreadId, const char* a_szName)
{
    THREADNAME_INFO info;
    info.dwType = 0x1000;
    info.szName = _strdup(a_szName);
    info.dwThreadID = a_nThreadId;
    info.dwFlags = 0;
    __try
    {
        RaiseException(MS_VC_EXCEPTION, 0, sizeof(info) / sizeof(DWORD), (ULONG_PTR*)&info);
    }
    __except (EXCEPTION_CONTINUE_EXECUTION)
    {
    }
}

// PC 0x004BBE00
ThreadManager* ThreadManager::GetInstance()
{
    return s_pInstance;
}

// PC 0x004BBE10
void ThreadManager::DestroyInstance()
{
    if (s_pInstance != NULL)
    {
        delete s_pInstance;
        s_pInstance = NULL;
    }
}

// PC 0x004BBE30
bool ThreadManager::IsShutdown()
{
    return m_ShutdownEvent.Wait(0);
}

// PC 0x004BC2F0
void ThreadManager::RunThreads()
{
    for (Thread** ppThread = m_aThreads.GetData(); ppThread != m_aThreads.GetDataEnd(); ppThread++)
    {
        (*ppThread)->Resume();
    }
    m_bRunning = true;
    m_ShutdownEvent.Wait(INFINITE);
}

// PC 0x004BC3A0
void ThreadManager::Shutdown()
{
    m_ShutdownEvent.Set();
    for (TaskQueue** ppQueue = m_aThreadQueues.GetData(); ppQueue != m_aThreadQueues.GetDataEnd(); ppQueue++)
    {
        (*ppQueue)->m_Semaphore.Release(1);
    }
}

// PC 0x004BC450
Task* ThreadManager::GetTask(unsigned int a_nThreadIndex)
{
    TaskQueue* pQueue = m_aThreadQueues[a_nThreadIndex];
    pQueue->m_CriticalSection.Lock(INFINITE);
    if (pQueue->m_aTasks.IsEmpty() && !IsShutdown())
    {
        pQueue->m_CriticalSection.Unlock();
        pQueue->m_Semaphore.Wait(INFINITE);
        pQueue->m_CriticalSection.Lock(INFINITE);
    }
    Task* pTask = pQueue->m_aTasks.GetFront();
    if (pTask != NULL)
    {
        pTask = pTask->Dequeue(pQueue);
    }
    pQueue->m_CriticalSection.Unlock();
    return pTask;
}

// PC 0x004BC6A0
bool ThreadManager::FlushTasks()
{
    for (TaskQueue** ppQueue = m_aQueues.GetData(); ppQueue != m_aQueues.GetDataEnd(); ppQueue++)
    {
        TaskQueue* pQueue = *ppQueue;
        pQueue->m_CriticalSection.Lock(INFINITE);
        while (!pQueue->m_aTasks.IsEmpty())
        {
            pQueue->m_aTasks.Pop();
        }
        pQueue->m_CriticalSection.Unlock();
    }
    return true;
}

// PC 0x004BD4B0
bool ThreadManager::RemoveTask(Task* a_pTask)
{
    TaskQueue* pQueue = m_apTaskQueues[a_pTask->m_nType];
    if (pQueue == NULL)
    {
        return false;
    }
    pQueue->m_CriticalSection.Lock(INFINITE);
    bool bResult = pQueue->m_aTasks.Remove(a_pTask);
    if (bResult)
    {
        pQueue->m_Semaphore.Wait(0);
    }
    pQueue->m_CriticalSection.Unlock();
    return bResult;
}

// PC 0x004BDCF0
TaskQueue::~TaskQueue()
{
}

// PC 0x004BDE40
TaskQueue::TaskQueue()
    : m_CriticalSection(true, 8)
    , m_Semaphore(0, 0x7FFFFFFF)
{
}

// PC 0x004BE090
ThreadManager::ThreadManager()
    : m_ShutdownEvent(false, true)
{
    m_bTerminating = false;
    m_bRunning = false;
    m_aQueues.Add(new TaskQueue());
    memset(m_apTaskQueues, 0, sizeof(m_apTaskQueues));
    m_apTaskQueues[Task::TASK_TYPE_WORKER] = m_aQueues[0];
}

// PC 0x004BE1A0
void ThreadManager::AddThread(const wchar_t* a_szName, BOOL a_bMainQueue, int a_nTaskType, bool a_bOwnsTasks)
{
    bool bFirst = m_aThreads.GetSize() == 0;
    Thread* pThread = new Thread(m_aThreads.GetSize(), a_szName, bFirst, a_bOwnsTasks, true);
    m_aThreads.Add(pThread);
    if (!a_bMainQueue)
    {
        m_aQueues.Add(new TaskQueue());
        m_aThreadQueues.Add(m_aQueues.GetLast());
        m_apTaskQueues[a_nTaskType] = m_aQueues.GetLast();
    }
    else
    {
        m_aThreadQueues.Add(m_aQueues[0]);
        m_apTaskQueues[a_nTaskType] = m_aQueues[0];
    }
}

// PC 0x004BE560
ThreadManager::~ThreadManager()
{
    m_aThreads.DeleteAllPointers(false);
    m_aQueues.DeleteAllPointers(false);
}

// PC 0x004BE610
bool ThreadManager::QueueTask(Task* a_pTask, ECResMan::ReadRequest* a_pRequest)
{
    if (a_pRequest != NULL)
    {
        a_pRequest->m_eState = ECResMan::ReadRequest::READ_STATE_QUEUED;
    }
    a_pTask->m_pRequest = a_pRequest;
    TaskQueue* pQueue = m_apTaskQueues[a_pTask->m_nType];
    if (pQueue == NULL)
    {
        a_pTask->Run();
        return true;
    }
    pQueue->m_CriticalSection.Lock(INFINITE);
    pQueue->m_aTasks.Push(a_pTask);
    pQueue->m_CriticalSection.Unlock();
    pQueue->m_Semaphore.Release(a_pTask->GetThreadCount());
    return true;
}

// PC 0x004BE6A0
bool ThreadManager::StopThreads()
{
    TaskQueue* pUpdateQueue = m_apTaskQueues[Task::TASK_TYPE_UPDATE];
    for (unsigned int nType = 0; nType < Task::TASK_TYPE_COUNT; nType++)
    {
        if (nType != Task::TASK_TYPE_UPDATE)
        {
            m_apTaskQueues[nType] = NULL;
        }
    }
    unsigned int nCount = m_aQueues.GetSize();
    for (unsigned int nQueue = 0; nQueue < nCount; nQueue++)
    {
        TaskQueue* pQueue = m_aQueues[nQueue];
        if (pQueue != pUpdateQueue && pQueue != NULL)
        {
            pQueue->m_CriticalSection.Lock(INFINITE);
            while (!pQueue->m_aTasks.IsEmpty())
            {
                Task* pTask = pQueue->m_aTasks.GetFront();
                pQueue->m_aTasks.Pop();
                QueueTask(pTask, pTask->m_pRequest);
            }
            pQueue->m_CriticalSection.Unlock();
        }
    }
    for (Thread** ppThread = m_aThreads.GetData(); ppThread != m_aThreads.GetDataEnd(); ppThread++)
    {
        if (m_bTerminating || !(*ppThread)->m_bRunFinalTask)
        {
            (*ppThread)->WaitForExit();
        }
    }
    while (!m_bTerminating)
    {
        Thread* pThread = m_aThreads[0];
        if (pThread->m_bRunFinalTask && pThread->m_bFinalTaskRun)
        {
            break;
        }
        ECBase::SwitchToThread();
    }
    return true;
}

// PC 0x004BE860
bool ThreadManager::Terminate()
{
    m_bTerminating = true;
    bool bResult = true;
    if (!StopThreads() || !FlushTasks())
    {
        bResult = false;
    }
    m_aThreads.DeleteAllPointers(false);
    return bResult;
}

}

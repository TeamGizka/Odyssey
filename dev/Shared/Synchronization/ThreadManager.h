#ifndef THREADMANAGER_H
#define THREADMANAGER_H

#include <windows.h>
#include "../BaseClasses/ECDynArray.h"
#include "../BaseClasses/ECQueue.h"
#include "CriticalSection.h"
#include "Semaphore.h"
#include "Event.h"
#include "Task.h"

namespace Multithreading
{

class Thread;

class TaskQueue
{
public:
    TaskQueue();
    ~TaskQueue();

    CriticalSection                                  m_CriticalSection;
    Semaphore                                        m_Semaphore;
    ECBase::ECPriorityQueue<Task*, TaskPriority>     m_aTasks;
};

class ThreadManager
{
public:
    ThreadManager();
    virtual ~ThreadManager();
    virtual Task* GetTask(unsigned int a_nThreadIndex);
    virtual void CreateThreads(bool a_bSingleThreaded) = 0;
    virtual bool IsMultithreaded()
    {
        return false;
    }

    static ThreadManager* GetInstance();
    static bool HasInstance()
    {
        return s_pInstance != NULL;
    }
    static void DestroyInstance();

    bool ClearShutdown();
    bool WaitForShutdown();
    void SetThreadName(DWORD a_nThreadId, const char* a_szName);
    bool IsShutdown();
    void RunThreads();
    void Shutdown();
    bool FlushTasks();
    bool RemoveTask(Task* a_pTask);
    void AddThread(const wchar_t* a_szName, BOOL a_bMainQueue, int a_nTaskType, bool a_bOwnsTasks);
    bool QueueTask(Task* a_pTask, ECResMan::ReadRequest* a_pRequest);
    bool StopThreads();
    bool Terminate();

    static DWORD s_nRenderThreadId;
    static DWORD s_nMainThreadId;

protected:
    ECBase::ECDynArray<Thread*>    m_aThreads;
    ECBase::ECDynArray<TaskQueue*> m_aQueues;
    TaskQueue*                     m_apTaskQueues[Task::TASK_TYPE_COUNT];
    ECBase::ECDynArray<TaskQueue*> m_aThreadQueues;
    Event                          m_ShutdownEvent;
    bool                           m_bTerminating;
    bool                           m_bRunning;

    static ThreadManager* s_pInstance;
};

}

#endif // THREADMANAGER_H

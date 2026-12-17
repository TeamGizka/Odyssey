#ifndef TASK_H
#define TASK_H

#include <windows.h>
#include "CriticalSection.h"

class Resource;

namespace ECResMan
{

class ReadRequest
{
public:
    enum ReadState
    {
        READ_STATE_IDLE = 0,
        READ_STATE_QUEUED = 1,
        READ_STATE_READING = 2,
        READ_STATE_COMPLETE = 3,
        READ_STATE_CANCELLED = 4,
        READ_STATE_FAILED = 5
    };

    ReadRequest(Resource* a_pResource);

    bool Unlock()
    {
        return m_CriticalSection.Unlock();
    }

    Resource*                       m_pResource;
    int                             m_eState;
    Multithreading::CriticalSection m_CriticalSection;
};

}

namespace Multithreading
{

class Task
{
public:
    enum TaskResult
    {
        TASK_RESULT_CONTINUE = 0,
        TASK_RESULT_WAIT = 1,
        TASK_RESULT_FAILED = 2,
        TASK_RESULT_COMPLETE = 3,
        TASK_RESULT_SHUTDOWN = 4,
        TASK_RESULT_ABORTED = 5
    };

    Task(int a_nType);
    virtual ~Task()
    {
    }

    virtual int Run();
    virtual int Execute(float a_fTimeSlice) = 0;
    virtual void OnComplete(void* a_pThread);
    virtual bool IsReady();

    int GetPriority()
    {
        return m_nPriority;
    }
    void SetPriority(int a_nPriority)
    {
        m_nPriority = a_nPriority;
    }

    enum
    {
        DEFAULT_PRIORITY = 100
    };

    int          m_nPriority;
    ECResMan::ReadRequest* m_pRequest;
    int          m_nType;
    unsigned int m_nMemoryPool;
    unsigned int m_nAffinity;
};

unsigned int GetCurrentThreadIndex();
unsigned int GetAnyThreadAffinity();

class ThreadManager
{
public:
    virtual ~ThreadManager();
    virtual Task* GetTask(unsigned int a_nThreadIndex);

    static ThreadManager* GetInstance();

    bool QueueTask(Task* a_pTask, ECResMan::ReadRequest* a_pRequest);
    bool IsShutdown();
    void SetThreadName(DWORD a_nThreadId, const char* a_szName);
};

}

#endif // TASK_H

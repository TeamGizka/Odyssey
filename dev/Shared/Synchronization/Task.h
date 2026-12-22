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

class TaskQueue;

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

    enum TaskType
    {
        TASK_TYPE_WORKER = 0,
        TASK_TYPE_UPDATE = 1,
        TASK_TYPE_RENDER = 2,
        TASK_TYPE_FILE_IO = 3,
        TASK_TYPE_NETWORK = 4,
        TASK_TYPE_STREAMING = 5,
        TASK_TYPE_STACK_DUMP = 6,
        TASK_TYPE_COUNT = 11
    };

    Task(int a_nType);
    virtual ~Task()
    {
    }

    virtual void Run()
    {
        Execute(1000.0f);
    }
    virtual int Execute(float a_fTimeSlice) = 0;
    virtual Task* Dequeue(TaskQueue* a_pQueue);
    virtual int GetThreadCount()
    {
        return 1;
    }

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

class TaskPriority
{
public:
    unsigned int operator()(Task* a_pTask) const;
};

unsigned int GetCurrentThreadIndex();
unsigned int GetAnyThreadAffinity();

}

#endif // TASK_H

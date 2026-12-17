#ifndef TASK_H
#define TASK_H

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

    enum
    {
        DEFAULT_PRIORITY = 100
    };

    int          m_nPriority;
    Task*        m_pNext;
    int          m_nType;
    unsigned int m_nOwnerThread;
    unsigned int m_nAffinity;
};

unsigned int GetCurrentThreadIndex();
unsigned int GetAnyThreadAffinity();

class ThreadManager
{
public:
    static ThreadManager* GetInstance();

    bool QueueTask(Task* a_pTask, int a_nThread);
    bool IsShutdown();
};

}

#endif // TASK_H

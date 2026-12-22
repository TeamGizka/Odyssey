#ifndef TASKGROUP_H
#define TASKGROUP_H

#include <windows.h>
#include "Task.h"
#include "../BaseClasses/ECDynArray.h"

namespace Multithreading
{

class AtomicInteger
{
public:
    AtomicInteger()
        : m_nValue(0)
    {
    }

    int Get();
    void Set(int a_nValue);
    int Decrement();

private:
    LONG m_nValue;
};

class TaskGroup : public Task
{
public:
    TaskGroup();
    virtual ~TaskGroup();

    virtual void Run();
    virtual int Execute(float a_fTimeSlice);
    virtual Task* Dequeue(TaskQueue* a_pQueue);
    virtual int GetThreadCount()
    {
        return m_aTasks.GetSize();
    }
    virtual const wchar_t* GetName();

    void Prepare();
    void Wait();
    void ExecuteNextTask();

    bool                            m_bComplete;
    bool                            m_bDequeued;
    AtomicInteger                   m_nNext;
    AtomicInteger                   m_nIncomplete;
    ECBase::ECDynArray<Task*>       m_aTasks;
};

}

#endif // TASKGROUP_H

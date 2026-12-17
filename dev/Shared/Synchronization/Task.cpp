#include <stddef.h>
#include "Task.h"
#include "ThreadManager.h"

namespace Multithreading
{

// PC 0x004C4DA0
Task::Task(int a_nType)
{
    m_nPriority = DEFAULT_PRIORITY;
    m_pRequest = NULL;
    m_nType = a_nType;
    m_nMemoryPool = GetCurrentThreadIndex();
    m_nAffinity = GetAnyThreadAffinity();
}

}

namespace ECResMan
{

// PC 0x004C4DE0
ReadRequest::ReadRequest(Resource* a_pResource)
    : m_CriticalSection(true, 9)
{
    m_pResource = a_pResource;
    m_eState = READ_STATE_IDLE;
}

}

namespace Multithreading
{

// PC 0x004C4E10
unsigned int TaskPriority::operator()(Task* a_pTask) const
{
    return a_pTask->GetPriority();
}

// PC 0x004C4E20
Task* Task::Dequeue(TaskQueue* a_pQueue)
{
    a_pQueue->m_aTasks.Pop();
    return this;
}

}

#include <stddef.h>
#include "Task.h"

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

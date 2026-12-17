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

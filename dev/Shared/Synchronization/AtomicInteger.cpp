#include "TaskGroup.h"

namespace Multithreading
{

int AtomicInteger::Get()
{
    return m_nValue;
}

// PC 0x004EBB40
void AtomicInteger::Set(int a_nValue)
{
    InterlockedExchange(&m_nValue, a_nValue);
}

// PC 0x004EBB50
int AtomicInteger::Decrement()
{
    return InterlockedDecrement(&m_nValue) + 1;
}

}

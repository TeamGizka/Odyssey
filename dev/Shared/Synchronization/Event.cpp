#include "Event.h"

namespace Multithreading
{

// PC 0x004E60D0
Event::Event(bool a_bInitialState, bool a_bManualReset)
{
    m_hEvent = CreateEventW(NULL, a_bManualReset, a_bInitialState, NULL);
}

// PC 0x004E6100
bool Event::Set()
{
    return (SetEvent(m_hEvent) == TRUE) ? true : false;
}

// PC 0x004E6110
bool Event::Reset()
{
    return (ResetEvent(m_hEvent) == TRUE) ? true : false;
}

// PC 0x004E6120
bool Event::Wait(DWORD a_nTimeout)
{
    return (WaitForSingleObject(m_hEvent, a_nTimeout) == WAIT_OBJECT_0) ? true : false;
}

// PC 0x004E6140
Event::~Event()
{
    Set();
    CloseHandle(m_hEvent);
}

}

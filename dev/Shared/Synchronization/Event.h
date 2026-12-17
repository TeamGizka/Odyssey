#ifndef EVENT_H
#define EVENT_H

#include <windows.h>

namespace Multithreading
{

class Event
{
public:
    Event(bool a_bInitialState, bool a_bManualReset);
    ~Event();

    bool Set();
    bool Reset();
    bool Wait(DWORD a_nTimeout);

private:
    HANDLE m_hEvent;
};

}

#endif // EVENT_H

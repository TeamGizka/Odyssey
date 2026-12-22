#include "TaskGroup.h"
#include "ThreadManager.h"
#include "../Logging.h"

namespace Multithreading
{

// PC 0x004D7EA0
TaskGroup::TaskGroup()
    : Task(TASK_TYPE_WORKER)
{
    m_nNext.Set(-1);
    m_bDequeued = true;
    m_bComplete = true;
}

// PC 0x004D7E60
Task* TaskGroup::Dequeue(TaskQueue* a_pQueue)
{
    if (m_nNext.Get() < 0)
    {
        if (a_pQueue->m_aTasks.GetFront() == this)
        {
            a_pQueue->m_aTasks.Pop();
            m_bDequeued = true;
        }
    }
    return this;
}

// PC 0x004D7E30
const wchar_t* TaskGroup::GetName()
{
    return L"TaskGroup";
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004D7DC0
TaskGroup::~TaskGroup()
{
    if (ThreadManager::HasInstance())
    {
        if (ThreadManager::GetInstance()->RemoveTask(this))
        {
            EC_LOG(EC::LogType_FW_General, L"Queued task group being deleted");
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004D7D60
void TaskGroup::Prepare()
{
    EC_ASSERT(m_nIncomplete.Get() == 0 && m_nNext.Get() < 0, L"Modifying taskgroup during execution. Incomplete=%i, Next=%i", m_nIncomplete.Get(), m_nNext.Get());
    if (!ThreadManager::GetInstance()->IsShutdown())
    {
        m_nNext.Set(m_aTasks.GetSize() - 1);
        m_nIncomplete.Set(m_aTasks.GetSize());
    }
}

// PC 0x004D7D40
int TaskGroup::Execute(float a_fTimeSlice)
{
    ExecuteNextTask();
    if (m_bDequeued)
    {
        m_bComplete = true;
    }
    return TASK_RESULT_COMPLETE;
}

//
// PC 0x004D7CD0
void TaskGroup::Wait()
{
    do
    {
        ExecuteNextTask();
    } while (m_nNext.Get() >= 0);
    while (!m_bComplete)
    {
        ECBase::SwitchToThread();
    }
    DWORD nStartTime = ECBase::GetTickCount();
    int nRemaining = m_nIncomplete.Get();
    while (nRemaining > 0)
    {
        if (ECBase::GetTickCount() - nStartTime > 1000)
        {
            EC_LOG(EC::LogType_Warning, L"Taskgroup - Waiting for more than 1 second, possibly stuck with %i remaining tasks.\nAttempting to continue.", nRemaining);
            break;
        }
        ECBase::SwitchToThread();
        nRemaining = m_nIncomplete.Get();
    }
}

// PC 0x004D7CA0
void TaskGroup::Run()
{
    do
    {
        ExecuteNextTask();
    } while (m_nNext.Get() >= 0);
    m_bDequeued = true;
    m_bComplete = true;
}

// PC 0x004D7C40
void TaskGroup::ExecuteNextTask()
{
    int nTask = m_nNext.Decrement();
    if (nTask >= 0)
    {
        m_aTasks[nTask]->Execute(1.0f);
        m_nIncomplete.Decrement();
    }
    else
    {
        m_nNext.Set(-1);
    }
}

}

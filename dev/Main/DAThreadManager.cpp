#include "DAThreadManager.h"
#include "IGraphicsInterface.h"
#include "../Shared/Logging.h"
#include "../Shared/Synchronization/Thread.h"
#include "../Shared/ResMan/ResourceManager.h"

using namespace Multithreading;

namespace Eclipse
{

// PC 0x00401000
DAThreadManager::DAThreadManager()
{
    m_bMultithreaded = true;
}

// PC 0x00401030
DAThreadManager::~DAThreadManager()
{
}

// PC 0x004010C0
void DAThreadManager::CreateInstance()
{
    s_pInstance = new DAThreadManager();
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

// PC 0x004017D0
void DAThreadManager::CreateThreads(bool a_bSingleThreaded)
{
    SetThreadName((DWORD)-1, "Eclipse::StartupThread");
    DWORD_PTR nProcessAffinityMask;
    DWORD_PTR nSystemAffinityMask;
    int nProcessorCount = 0;
    if (a_bSingleThreaded)
    {
        SetProcessAffinityMask(GetCurrentProcess(), 1);
        nProcessorCount = 1;
        m_bMultithreaded = false;
    }
    else
    {
        if (GetProcessAffinityMask(GetCurrentProcess(), &nProcessAffinityMask, &nSystemAffinityMask))
        {
            while (nProcessAffinityMask > 0)
            {
                if (nProcessAffinityMask & 1)
                {
                    nProcessorCount++;
                }
                nProcessAffinityMask >>= 1;
            }
        }
    }
    int nCoreCount = nProcessorCount;
    if (nProcessorCount > 1)
    {
        UseThreadedDriver(true);
        ECLOG(EC::LogType_Platform, L"Multi-core system detected. Using multi-threaded renderer.");
    }
    else
    {
        //
        //
        UseThreadedDriver(false);
        ECLOG(EC::LogType_Platform, L"Single-core system detected. Using single-threaded renderer.");
    }
    //
    //
    //
    //
    //
    //
    //
    AddThread(L"DragonAge::Update", FALSE, Task::TASK_TYPE_UPDATE, false);
    nProcessorCount--;
    AddThread(L"DragonAge::Render", FALSE, Task::TASK_TYPE_RENDER, false);
    Thread* pRenderThread = m_aThreads.GetLast();
    s_nRenderThreadId = pRenderThread->m_nThreadId;
    AddThread(L"DragonAge::Streaming", FALSE, Task::TASK_TYPE_STREAMING, false);
    Thread* pStreamingThread = m_aThreads.GetLast();
    ResourceManager::s_nMainThreadId = pStreamingThread->m_nThreadId;
    AddThread(L"DragonAge::FileIO", FALSE, Task::TASK_TYPE_FILE_IO, false);
    AddThread(L"DragonAge::Network", FALSE, Task::TASK_TYPE_NETWORK, false);
    AddThread(L"DragonAge::StackDump", FALSE, Task::TASK_TYPE_STACK_DUMP, false);
    //
    //
    //
    //
    //
    int nWorkerThreadCount = 0;
    if (!a_bSingleThreaded)
    {
        for (; nProcessorCount > 0; nProcessorCount--)
        {
            AddThread(L"DragonAge::WorkerThread", TRUE, -1, false);
            nWorkerThreadCount++;
        }
    }
    ECLOG(EC::LogType_Platform, L"%d core(s) detected, %d worker thread(s) created.", nCoreCount, nWorkerThreadCount);
    if (nWorkerThreadCount == 0)
    {
        m_apTaskQueues[Task::TASK_TYPE_WORKER] = NULL;
        m_bMultithreaded = false;
    }
    else
    {
        m_bMultithreaded = true;
    }
    m_apTaskQueues[ECResMan::TASK_TYPE_DELETE_SOURCE] = m_apTaskQueues[Task::TASK_TYPE_FILE_IO];
}

}

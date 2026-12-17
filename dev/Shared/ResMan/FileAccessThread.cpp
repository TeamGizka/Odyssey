#include "FileAccessThread.h"
#include "Resource.h"
#include "../Synchronization/ThreadManager.h"
#include "../Logging.h"
#include "../../MemoryMan/MemManager.h"
#include "../../include/ECRecycler.h"
#include "../../../3rdparty/zlib-1.2.3/zlib.h"

using namespace ECBase;
using namespace ECFileAccess;
using namespace Multithreading;

namespace ECResMan
{

static ECRecycler<ReadRequestTask> s_ReadRequestTasks(4);

// PC 0x004E9AE0
bool DecompressBuffer(const void* a_pSource, unsigned int a_nSourceSize, void* a_pDestination, unsigned int* a_pnDestinationSize)
{
    uLongf nDestinationSize = *a_pnDestinationSize;
    int nResult = uncompress((Bytef*)a_pDestination, &nDestinationSize, (const Bytef*)a_pSource, a_nSourceSize);
    *a_pnDestinationSize = nDestinationSize;
    return nResult == Z_OK;
}

// PC 0x004E9B20
ReadRequestTask::ReadRequestTask()
    : Task(3)
{
    m_pFile = NULL;
    m_pCompletionTask = NULL;
    m_nRequestMemoryPool = 0;
    m_nRequestAffinity = 0;
    m_eAccessPattern = AccessPattern_Default;
}

// PC 0x004E9B90
ReadRequestTask::~ReadRequestTask()
{
}

// PC 0x004E9BF0
void ReadRequestTask::Initialize(FileAccess* a_pFile, int a_nPriority, AccessPattern a_eAccessPattern, Task* a_pCompletionTask, unsigned int a_nMemoryPool, unsigned int a_nAffinity)
{
    m_pFile = a_pFile;
    m_pCompletionTask = a_pCompletionTask;
    m_nRequestMemoryPool = a_nMemoryPool;
    m_nRequestAffinity = a_nAffinity;
    m_eAccessPattern = a_eAccessPattern;
    SetPriority(a_nPriority);
}

// PC 0x004E9C20
void ReadRequestTask::Initialize(const ECString& a_sFileName, int a_nPriority, AccessPattern a_eAccessPattern, Task* a_pCompletionTask, unsigned int a_nMemoryPool, unsigned int a_nAffinity)
{
    m_pFile = NULL;
    m_sFileName = a_sFileName;
    m_pCompletionTask = a_pCompletionTask;
    m_nRequestMemoryPool = a_nMemoryPool;
    m_nRequestAffinity = a_nAffinity;
    m_eAccessPattern = a_eAccessPattern;
    SetPriority(a_nPriority);
}

// PC 0x004E9E20
int ReadRequestTask::Execute(float a_fTimeSlice)
{
    ECMemoryPoolScope memoryPool(m_nRequestMemoryPool);
    if (m_pRequest == NULL)
    {
        EC_LOG(EC::LogType_Error, L"No result provided to ReadRequestTask, read failed");
        return TASK_RESULT_ABORTED;
    }
    FileAccess* pFile = m_pFile;
    m_pRequest->m_CriticalSection.Lock(INFINITE);
    int eResult = m_pRequest->m_eState;
    if (eResult != ReadRequest::READ_STATE_CANCELLED)
    {
        eResult = ReadRequest::READ_STATE_FAILED;
        Resource* pResource = m_pRequest->m_pResource;
        if (pFile == NULL && m_sFileName.size() > 0)
        {
            pFile = new FileAccess(m_sFileName, FileAccess::ACCESS_READ, FileAccess::CREATION_OPEN_EXISTING, m_eAccessPattern);
        }
        if (pFile != NULL && pFile->IsOpen())
        {
            if (pFile->SetOffset(FileAccess::MOVE_BEGIN, pResource->m_nOffset) == INVALID_SET_FILE_POINTER)
            {
                EC_LOG(EC::LogType_FW_ResMan, L"Unable to move to specified offset in async read (%ls)", m_sFileName.c_str());
            }
            else
            {
                unsigned int nSize = pResource->m_nStoredSize;
                pResource->m_pData = new unsigned char[nSize];
                if (pResource->m_pData != NULL && pFile->Read(pResource->m_pData, nSize, 1) == nSize)
                {
                    eResult = ReadRequest::READ_STATE_COMPLETE;
                }
            }
        }
    }
    if (pFile != NULL && m_pFile == NULL)
    {
        delete pFile;
    }
    m_pRequest->m_eState = eResult;
    m_pRequest->m_CriticalSection.Unlock();
    if (eResult == ReadRequest::READ_STATE_CANCELLED)
    {
        delete m_pRequest;
    }
    if (m_pCompletionTask != NULL && eResult == ReadRequest::READ_STATE_COMPLETE)
    {
        ThreadManager::GetInstance()->QueueTask(m_pCompletionTask, NULL);
    }
    ReadRequestTask* pTask = this;
    s_ReadRequestTasks.Free(pTask);
    return eResult;
}

// PC 0x004EA310
ReadRequestTask* ReadRequestTask::Create(FileAccess* a_pFile, int a_nPriority, AccessPattern a_eAccessPattern, Task* a_pCompletionTask)
{
    ReadRequestTask* pTask = s_ReadRequestTasks.New();
    if (pTask != NULL)
    {
        pTask->Initialize(a_pFile, a_nPriority, a_eAccessPattern, a_pCompletionTask, GetCurrentThreadIndex(), GetAnyThreadAffinity());
    }
    return pTask;
}

// PC 0x004EA350
ReadRequestTask* ReadRequestTask::Create(const ECString& a_sFileName, int a_nPriority, AccessPattern a_eAccessPattern, Task* a_pCompletionTask)
{
    ReadRequestTask* pTask = s_ReadRequestTasks.New();
    if (pTask != NULL)
    {
        pTask->Initialize(a_sFileName, a_nPriority, a_eAccessPattern, a_pCompletionTask, GetCurrentThreadIndex(), GetAnyThreadAffinity());
    }
    return pTask;
}

}

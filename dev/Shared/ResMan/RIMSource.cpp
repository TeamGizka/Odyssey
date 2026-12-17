#include <float.h>
#include <limits>
#include "RIMSource.h"
#include "Resource.h"
#include "ResourceManager.h"
#include "FileAccessThread.h"
#include "../Synchronization/ThreadManager.h"
#include "../BaseClasses/FileAccess.h"
#include "../Utilities.h"
#include "../Logging.h"
#include "../../MemoryMan/MemManager.h"
#include "../../Graphics/TextureManager/TextureManager.h"

using namespace ECBase;
using namespace ECFileAccess;

static const float s_fUnlimitedTime = std::numeric_limits<float>::infinity();

namespace ECResMan
{

// PC 0x004CC0A0
unsigned int RIMSource::GetResourceCount()
{
    unsigned int nResourceCount = 0;
    if (ReadHeader(&nResourceCount, &m_nUncompressedSize, &m_nRIMFlags) == true)
    {
        m_pResourceNames = new ECString[nResourceCount];
        if (m_pResourceNames != NULL && ReadIndex(nResourceCount, m_pResourceNames) == true)
        {
            m_bInitialized = true;
        }
    }
    if (!m_bInitialized)
    {
        EC_LOG(EC::LogType_FW_ResMan, L"Located but failed to load RIM %ls", m_sName.c_str());
        if (m_pFile != NULL)
        {
            delete m_pFile;
            m_pFile = NULL;
        }
    }
    return nResourceCount;
}

// PC 0x004CC1B0
bool RIMSource::ReadResource(Resource* a_pResource, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking)
{
    bool bResult = false;
    if (Lock(false))
    {
        if (!m_bRemoved && m_bInitialized)
        {
            bResult = true;
        }
        Unlock();
    }
    return bResult;
}

// PC 0x004CC1E0
ECString RIMSource::GetRIMName()
{
    int nPosition = m_sName.FindLastOf(L"\\:");
    if (nPosition > 0)
    {
        return m_sName.SubString(nPosition + 1, ECString::npos);
    }
    return m_sName;
}

// PC 0x004CC230
void RIMSource::GetGPURIMName(ECString& a_sName)
{
    int nPosition = a_sName.FindLastOf(L"\\:");
    if (nPosition >= 0)
    {
        a_sName = a_sName.SubString(nPosition + 1, ECString::npos);
    }
    nPosition = a_sName.ReverseFind(L'.');
    if (nPosition >= 0)
    {
        a_sName.Insert(L".gpu", nPosition);
    }
    else
    {
        a_sName = L"";
    }
}

// PC 0x004CC2F0
bool RIMSource::IsGPURIM(const ECString& a_sName)
{
    return a_sName.LowerCase().Find(L".gpu.rim", 0) != -1;
}

// PC 0x004CC370
bool RIMSource::DecompressData()
{
    void* pData;
    bool bResult = true;
    if (m_nUncompressedSize == 0)
    {
        m_pData = m_pCompressedData;
        m_pCompressedData = NULL;
        return bResult;
    }
    if (!(m_nRIMFlags & ERF_FLAG_GPU))
    {
        pData = operator new(m_nUncompressedSize);
    }
    else
    {
        Utilities::BeginProfile(3);
        pData = operator new(m_nUncompressedSize);
        Utilities::EndProfile(3);
    }
    if (pData != NULL)
    {
        if (DecompressBuffer(m_pCompressedData, m_nCompressedSize, pData, &m_nUncompressedSize))
        {
            m_pData = pData;
        }
        else
        {
            operator delete(pData);
            bResult = false;
        }
    }
    else
    {
        bResult = false;
    }
    operator delete(m_pCompressedData);
    m_pCompressedData = NULL;
    return bResult;
}

// PC 0x004CC5A0
bool RIMSource::ReadTableOfContents(bool a_bBackground, Multithreading::Task* a_pTask, ReadRequest* a_pRequest)
{
    AddReference();
    m_bAsync = true;
    m_nType = 3;
    if (!a_bBackground)
    {
        SetPriority(GetPriority() + 1);
    }
    m_pTask = a_pTask;
    m_pTaskRequest = a_pRequest;
    EC_LOG(EC::LogType_FW_ResMan, L"Scheduling RIM Load %ls", m_sName.c_str());
    if (m_bAsync == true && m_pRequest == NULL)
    {
        m_pRequest = new ReadRequest(NULL);
        m_bOwnsRequest = true;
    }
    return Multithreading::ThreadManager::GetInstance()->QueueTask(this, m_pRequest);
}

// PC 0x004CC680
void RIMSource::SetLoadPhase(int a_eLoadPhase)
{
    if (m_pRequest != NULL)
    {
        m_pRequest->m_CriticalSection.Lock(INFINITE);
        m_eLoadPhase = a_eLoadPhase;
        m_pRequest->Unlock();
    }
    else
    {
        m_eLoadPhase = a_eLoadPhase;
    }
}

// PC 0x004CC6D0
int RIMSource::GetLoadPhase()
{
    if (m_pRequest != NULL)
    {
        m_pRequest->m_CriticalSection.Lock(INFINITE);
        int eLoadPhase = m_eLoadPhase;
        m_pRequest->Unlock();
        return eLoadPhase;
    }
    return m_eLoadPhase;
}

// PC 0x004CC710
void RIMSource::SetRIMStatus(int a_eStatus)
{
    ECString sName = GetRIMName();
    ResourceManager::GetInstance()->SetRIMStatus(sName, a_eStatus);
}

// PC 0x004CC7A0
void RIMSource::FinishLoad()
{
    if (Lock(false))
    {
        int eLoadPhase = GetLoadPhase();
        if (eLoadPhase == LOAD_PHASE_PROCESS)
        {
            Execute(s_fUnlimitedTime);
        }
        else if (eLoadPhase == LOAD_PHASE_COMPLETE)
        {
            SetRIMStatus(ResourceManager::RIM_STATUS_LOADED);
        }
        Unlock();
    }
}

// PC 0x004CC800
void RIMSource::EndLoad()
{
    RemoveReference();
    if (GetLoadPhase() == LOAD_PHASE_FAILED)
    {
        ResourceManager::GetInstance()->RemoveResourceSource(m_sName);
    }
}

// PC 0x004CC830
bool RIMSource::BeginRead(int* a_peState)
{
    bool bResult = true;
    int eState = ReadRequest::READ_STATE_IDLE;
    if (m_pRequest != NULL)
    {
        m_pRequest->m_CriticalSection.Lock(INFINITE);
        eState = m_pRequest->m_eState;
        if (!m_bReading && m_eLoadPhase == LOAD_PHASE_COMPLETE)
        {
            eState = ReadRequest::READ_STATE_COMPLETE;
            m_pRequest->m_eState = eState;
            bResult = false;
        }
        else if (!m_bReading && m_eLoadPhase != LOAD_PHASE_COMPLETE)
        {
            m_bReading = true;
            m_pRequest->m_eState = ReadRequest::READ_STATE_READING;
            eState = ReadRequest::READ_STATE_READING;
        }
        else
        {
            bResult = false;
        }
        m_pRequest->Unlock();
        if (bResult == true && eState == ReadRequest::READ_STATE_CANCELLED)
        {
            delete m_pRequest;
            m_pRequest = NULL;
            SetLoadPhase(LOAD_PHASE_FAILED);
        }
    }
    *a_peState = eState;
    return bResult;
}

// PC 0x004CC9A0
RIMSource::~RIMSource()
{
    if (m_pData != NULL)
    {
        operator delete(m_pData);
        m_pData = NULL;
    }
    if (m_pCompressedData != NULL)
    {
        operator delete(m_pCompressedData);
        m_pCompressedData = NULL;
    }
    if (m_pResourceNames != NULL)
    {
        delete[] m_pResourceNames;
        m_pResourceNames = NULL;
    }
    if (m_pTask != NULL)
    {
        delete m_pTask;
        m_pTask = NULL;
    }
    if (m_bOwnsRequest == true && m_pRequest != NULL)
    {
        delete m_pRequest;
        m_pRequest = NULL;
    }
    if (m_pFile != NULL)
    {
        delete m_pFile;
        m_pFile = NULL;
    }
    SetRIMStatus(ResourceManager::RIM_STATUS_UNLOADED);
}

// PC 0x004CCB00
void RIMSource::Unload()
{
    if (Lock(false))
    {
        SetRIMStatus(ResourceManager::RIM_STATUS_REMOVED);
        ResourceManager::GetInstance()->NotifyListeners(0, this);
        if (!(m_nRIMFlags & ERF_FLAG_GPU))
        {
            ECString sGPUName(m_sName);
            GetGPURIMName(sGPUName);
            if (sGPUName.length() != 0)
            {
                ResourceManager::GetInstance()->UnloadRIM(sGPUName);
            }
        }
        m_bRemoved = true;
        ErfSource::Unload();
        Unlock();
    }
}

// PC 0x004CCBE0
bool RIMSource::CompleteLoad()
{
    if (!(m_nRIMFlags & ERF_FLAG_GPU))
    {
        ECString sGPUName(m_sName);
        GetGPURIMName(sGPUName);
        if (sGPUName.length() != 0 && ResourceManager::GetInstance()->IsRIMRegistered(sGPUName) == true)
        {
            Multithreading::Task* pTask = m_pTask;
            ReadRequest* pRequest = m_pTaskRequest;
            m_pTask = NULL;
            m_pTaskRequest = NULL;
            m_bReportStatus = false;
            ResourceManager::GetInstance()->LoadRIM(sGPUName, m_bAsync, pTask, pRequest, -1, m_nMemoryPool, m_nGPUMemoryPool);
        }
    }
    if (m_pTask != NULL)
    {
        if (m_bAsync == true)
        {
            bool bResult = Multithreading::ThreadManager::GetInstance()->QueueTask(m_pTask, m_pTaskRequest);
            m_pTask = NULL;
            m_pTaskRequest = NULL;
            return bResult;
        }
        m_pTask->m_pRequest = m_pTaskRequest;
        int eResult = m_pTask->Execute(FLT_MAX);
        while (eResult == TASK_RESULT_FAILED)
        {
            eResult = m_pTask->Execute(FLT_MAX);
        }
        bool bResult = eResult == TASK_RESULT_COMPLETE;
        m_pTask = NULL;
        m_pTaskRequest = NULL;
        m_bReportStatus = false;
        return bResult;
    }
    return true;
}

// PC 0x004CE270
RIMSource::RIMSource(const ECString& a_sName, int a_nPriority, bool a_bOverride)
    : Task(3)
{
    m_sName = a_sName;
    m_nMemoryPool = MemManager::INVALID_POOL;
    m_nGPUMemoryPool = MemManager::INVALID_POOL;
    ResourceSource::m_nPriority = a_nPriority;
    m_bOverride = a_bOverride;
    m_pData = NULL;
    m_pCompressedData = NULL;
    m_pResourceNames = NULL;
    m_pTask = NULL;
    m_pTaskRequest = NULL;
    m_eLoadPhase = LOAD_PHASE_READ;
    m_nDataOffset = 0;
    m_nCompressedSize = 0;
    m_nUncompressedSize = 0;
    m_nRIMFlags = 0;
    m_bAsync = true;
    m_bReading = false;
    m_bOwnsRequest = false;
    m_bReportStatus = true;
    m_pFile = NULL;
    m_bInitialized = true;
}

// PC 0x004CE370
ResourceSource* __stdcall RIMSource::Create(const ECString& a_sName, int a_nPriority, const ECDynArray<ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride)
{
    return new RIMSource(a_sName, a_nPriority, a_bOverride);
}

// PC 0x004CE5B0
bool RIMSource::ReadData()
{
    if (m_pFile == NULL)
    {
        return false;
    }
    unsigned int nResourceCount = m_Resources.size();
    bool bResult = true;
    if (m_nDataOffset == 0)
    {
        m_nDataOffset = nResourceCount * sizeof(ErfEntry) + sizeof(ErfHeader);
        if (nResourceCount > 0 && m_pResourceNames != NULL)
        {
            Resource* pResource = m_Resources[&m_pResourceNames[0]];
            if (pResource != NULL)
            {
                m_nDataOffset = pResource->m_nOffset;
            }
        }
    }
    m_nCompressedSize = m_pFile->GetSize() - m_nDataOffset;
    m_pFile->SetOffset(FileAccess::MOVE_BEGIN, m_nDataOffset);
    if (m_nUncompressedSize > 0)
    {
        Utilities::BeginProfile(3);
        m_pCompressedData = operator new(m_nCompressedSize);
        Utilities::EndProfile(3);
    }
    else if (!(m_nRIMFlags & ERF_FLAG_GPU))
    {
        if (m_nMemoryPool != MemManager::INVALID_POOL)
        {
            ECPushMemoryPool(m_nMemoryPool);
            m_pCompressedData = operator new(m_nCompressedSize);
            ECPopMemoryPool(m_nMemoryPool);
        }
        else
        {
            m_pCompressedData = operator new(m_nCompressedSize);
        }
    }
    else
    {
        if (m_nGPUMemoryPool != MemManager::INVALID_POOL)
        {
            ECPushMemoryPool(m_nGPUMemoryPool);
            m_pCompressedData = operator new(m_nCompressedSize);
            ECPopMemoryPool(m_nGPUMemoryPool);
        }
        else
        {
            m_pCompressedData = operator new(m_nCompressedSize);
        }
    }
    if (m_pCompressedData == NULL)
    {
        bResult = false;
    }
    else if (m_pFile->Read(m_pCompressedData, m_nCompressedSize, 1) != m_nCompressedSize)
    {
        operator delete(m_pCompressedData);
        m_pCompressedData = NULL;
        bResult = false;
    }
    if (m_pFile != NULL)
    {
        delete m_pFile;
    }
    m_pFile = NULL;
    return bResult;
}

// PC 0x004CE760
void RIMSource::Reload()
{
    if ((m_nRIMFlags & ERF_FLAG_GPU) && Lock(false))
    {
        EC_ASSERT(GetLoadPhase() == LOAD_PHASE_COMPLETE, L"Attempting to reload RIM that is not loaded.");
        if (Initialize() == true)
        {
            if (ReadData() == true && DecompressData() == true)
            {
                ResourceMap::Position position;
                m_Resources.GetFirstPosition(position);
                while (position.m_bValid)
                {
                    if (GetResourceExtension(*m_Resources.GetKey(position)) == TexManager::TextureManager::s_sDDSExtension)
                    {
                        Resource* pResource = m_Resources.GetValue(position);
                        if (pResource != NULL)
                        {
                            void* pTexture = pResource->GetData();
                            if (pTexture != NULL)
                            {
                                TexManager::TextureManager::ReloadTextureData(pTexture, (char*)m_pData + pResource->m_nOffset - m_nDataOffset, pResource->m_nSize);
                            }
                        }
                    }
                    m_Resources.Next(position);
                }
            }
            operator delete(m_pData);
            m_pData = NULL;
        }
        Unlock();
    }
}

// PC 0x004CE8E0
bool RIMSource::LinkResources()
{
    unsigned int nResourceCount = m_Resources.size();
    if (Lock(false))
    {
        for (unsigned int i = 0; i < nResourceCount; i++)
        {
            const ECString* pName = &m_pResourceNames[i];
            Resource* pResource = m_Resources[pName];
            if (pResource != NULL)
            {
                pResource->SetExternalData((char*)m_pData + pResource->m_nOffset - m_nDataOffset, pResource->m_nSize);
            }
            else
            {
                pName = &m_pResourceNames[i];
                m_Resources.erase(pName);
            }
        }
        Unlock();
    }
    return true;
}

// PC 0x004CE970
int RIMSource::Execute(float a_fTimeSlice)
{
    ECMemoryPoolScope memoryPool(Task::m_nMemoryPool);
    int eResult = 0;
    if (!BeginRead(&eResult))
    {
        EndLoad();
        return eResult;
    }
    if (Lock(false))
    {
        if (GetLoadPhase() == LOAD_PHASE_READ)
        {
            SetLoadPhase(ReadData() == true ? LOAD_PHASE_PROCESS : LOAD_PHASE_FAILED);
        }
        if (m_bAsync && m_nType == 3 && GetLoadPhase() == LOAD_PHASE_PROCESS)
        {
            m_nType = 7;
        }
        else if (GetLoadPhase() == LOAD_PHASE_PROCESS)
        {
            bool bProcessed = DecompressData();
            if (bProcessed)
            {
                bProcessed = LinkResources();
                if (bProcessed)
                {
                    bProcessed = CompleteLoad();
                }
            }
            SetLoadPhase(bProcessed ? LOAD_PHASE_COMPLETE : LOAD_PHASE_FAILED);
        }
        int eLoadPhase = GetLoadPhase();
        if (eLoadPhase == LOAD_PHASE_COMPLETE)
        {
            eResult = TASK_RESULT_COMPLETE;
            SetRIMStatus(ResourceManager::RIM_STATUS_LOADED);
        }
        else if (eLoadPhase == LOAD_PHASE_FAILED)
        {
            eResult = TASK_RESULT_ABORTED;
            SetRIMStatus(ResourceManager::RIM_STATUS_REMOVED);
            if (m_pTask != NULL && (m_nRIMFlags & ERF_FLAG_GPU))
            {
                CompleteLoad();
            }
        }
        if (eResult != TASK_RESULT_FAILED)
        {
            if (m_nRIMFlags & ERF_FLAG_GPU)
            {
                operator delete(m_pData);
                m_pData = NULL;
            }
            if (m_pResourceNames != NULL)
            {
                delete[] m_pResourceNames;
            }
            m_pResourceNames = NULL;
            if (m_pTask != NULL)
            {
                m_pTask = NULL;
            }
            if (m_pTaskRequest != NULL)
            {
                m_pTaskRequest->m_eState = ReadRequest::READ_STATE_CANCELLED;
                m_pTaskRequest = NULL;
            }
        }
        if (m_pRequest != NULL)
        {
            m_pRequest->m_CriticalSection.Lock(INFINITE);
            if (m_bReportStatus == true)
            {
                m_pRequest->m_eState = eResult;
            }
            m_bReading = false;
            m_pRequest->Unlock();
        }
        EndLoad();
        Unlock();
    }
    if (eResult == TASK_RESULT_COMPLETE)
    {
        ResourceManager::GetInstance()->NotifyListeners(1, this);
    }
    return eResult;
}

}

#include "ResourceManager.h"
#include "Resource.h"
#include "ResourceSource.h"
#include "RIMSource.h"
#include "DirectorySource.h"
#include "../Synchronization/ThreadManager.h"

using namespace ECBase;
using namespace ECResMan;

enum
{
    RESOURCE_NAME_MAX_LENGTH = 32,
    RESOURCE_EXTENSION_MAX_LENGTH = 4,
    RESOURCE_TYPE_LENGTH = 3,
    FULL_UPDATE_INTERVAL = 5
};

enum
{
    SOURCE_EVENT_ADDED = 0
};

static ResourceManager* s_pResourceManager = NULL;
static unsigned int s_nUpdateCount = 0;

unsigned long ResourceManager::s_nMainThreadId = 0xFFFFFFFF;

// PC 0x004C5390
bool ResourceManager::Lock(bool a_bTry)
{
    return m_CriticalSection.Lock(a_bTry ? 0 : INFINITE) != false;
}

// PC 0x004C53B0
bool ResourceManager::Unlock()
{
    return m_CriticalSection.Unlock() != false;
}

// PC 0x004C5400
RIMLoadTask::RIMLoadTask(RIMSource* a_pSource, Multithreading::Task* a_pTask, ReadRequest* a_pRequest)
    : Task(TASK_TYPE_RIM_LOAD)
{
    m_pSource = a_pSource;
    m_pTask = a_pTask;
    m_pTaskRequest = a_pRequest;
}

// PC 0x004C5430
DeleteSourceTask::DeleteSourceTask(ResourceSource* a_pSource)
    : Task(TASK_TYPE_DELETE_SOURCE)
{
    m_pSource = a_pSource;
}

// PC 0x004C5450
void ResourceManager::ReleaseResource(Resource* a_pResource)
{
    if (a_pResource != NULL)
    {
        ResourceSource* pSource = a_pResource->m_pSource;
        if (pSource != NULL && pSource->Lock(false))
        {
            a_pResource->RemoveReference();
            pSource->Unlock();
        }
    }
}

// PC 0x004C55F0
bool ResourceManager::IsValidResourceName(const ECString& a_sName, bool a_bSingleExtension)
{
    int nLength = a_sName.length();
    int nDot = -1;
    if (nLength == 0 || nLength > RESOURCE_NAME_MAX_LENGTH)
    {
        return false;
    }
    for (int i = 0; i < nLength; i++)
    {
        wchar_t cChar = a_sName.c_str()[i];
        if (cChar == L'.')
        {
            if (nDot > 0 && a_bSingleExtension == true)
            {
                return false;
            }
            nDot = i;
        }
        else if ((cChar < L'a' || cChar > L'z') && (cChar < L'A' || cChar > L'Z') && (cChar < L'0' || cChar > L'9') &&
                 cChar != L'_' && cChar != L'-' && cChar != L'(' && cChar != L')' && cChar != L' ')
        {
            return false;
        }
    }
    return nDot >= 1 && nLength - nDot <= RESOURCE_EXTENSION_MAX_LENGTH;
}

// PC 0x004C56B0
bool ResourceManager::EnumerateResources(ECLinkedList<ECString>* a_pList, const ECString& a_sSource, const ECString& a_sType, unsigned char a_nFlags, const ECString& a_sExclude)
{
    bool bSingleSource = a_sSource.length() != 0;
    bool bResult = true;
    bool bExclude = a_sExclude.length() != 0;
    SourceList::Position position;
    if (Lock(false) == true)
    {
        for (ResourceSource* pSource = m_lSources.First(position); position.m_bValid; pSource = m_lSources.Next(position))
        {
            if (bResult != true)
            {
                break;
            }
            if (!pSource->m_bRemoved && (!bSingleSource || pSource->m_sName == a_sSource))
            {
                if (!bExclude || pSource->m_sName.Find(a_sExclude, 0) < 0)
                {
                    bResult = pSource->EnumerateResources(a_pList, a_sType, a_nFlags, bSingleSource);
                }
                if (bSingleSource == true)
                {
                    break;
                }
            }
        }
        Unlock();
    }
    return bResult;
}

// PC 0x004C57A0
void ResourceManager::NotifyListeners(int a_nEvent, ResourceSource* a_pSource)
{
    unsigned int nCount = m_aListeners.GetSize();
    for (unsigned int i = 0; i < nCount; i++)
    {
        m_aListeners[i](a_nEvent, a_pSource);
    }
}

// PC 0x004C5950
bool ResourceManager::GetFullPath(ECString& a_sName)
{
    SourceList::Position position;
    ECString sName;
    a_sName.LowerCase(sName);
    if (Lock(false) == true)
    {
        for (ResourceSource* pSource = m_lSources.First(position); position.m_bValid; pSource = m_lSources.Next(position))
        {
            if (pSource->m_bInitialized && !pSource->m_bRemoved &&
                (pSource->GetSourceType() == SOURCE_TYPE_DIRECTORY || pSource->GetSourceType() == SOURCE_TYPE_DIRECTORY_TREE) &&
                pSource->FindResource(sName) != NULL)
            {
                a_sName = pSource->m_sName + a_sName;
                Unlock();
                return true;
            }
        }
        Unlock();
    }
    return false;
}

// PC 0x004C5AB0
void ResourceManager::ReloadRIMs()
{
    if (Lock(false) == true)
    {
        SourceList::Position position;
        for (ResourceSource* pSource = m_lSources.First(position); position.m_bValid; pSource = m_lSources.Next(position))
        {
            if (!pSource->m_bRemoved && pSource->GetSourceType() == SOURCE_TYPE_RIM)
            {
                ((RIMSource*)pSource)->Reload();
            }
        }
        Unlock();
    }
}

// PC 0x004C5BA0
ResourceSource* ResourceManager::CreateResourceSource(const ECString& a_sName, SourceType a_eType, int a_nPriority, bool a_bDetectChanges, bool a_bOverride)
{
    if (a_sName.length() != 0)
    {
        SourceCreator pCreator = m_SourceCreators[a_eType];
        if (pCreator != NULL)
        {
            ResourceSource* pSource = pCreator(a_sName, a_nPriority, NULL, a_bDetectChanges, a_bOverride);
            if (pSource != NULL)
            {
                if (pSource->m_bInitialized)
                {
                    return pSource;
                }
                delete pSource;
            }
        }
    }
    return NULL;
}

// PC 0x004C5C80
Resource* ResourceManager::GetResource(const ECString& a_sName, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking)
{
    SourceList::Position position;
    Resource* pResource = NULL;
    ECString sName;
    a_sName.LowerCase(sName);
    if (Lock(false))
    {
        BucketMap::Position bucket = m_Buckets.Find(sName.Right(RESOURCE_TYPE_LENGTH));
        if (bucket.m_bValid)
        {
            SourceList* pBucket = m_Buckets.GetValue(bucket);
            for (ResourceSource* pSource = pBucket->First(position); position.m_bValid; pSource = pBucket->Next(position))
            {
                if (!pSource->m_bRemoved)
                {
                    pResource = pSource->FindResource(sName);
                    if (pResource != NULL)
                    {
                        pResource->AddReference();
                        break;
                    }
                }
            }
        }
        Unlock();
        if (pResource != NULL)
        {
            if (a_bBlocking && pResource->GetStatus() == Resource::RESOURCE_STATUS_LOADING)
            {
                do
                {
                    ECBase::SwitchToThread();
                }
                while (pResource->GetStatus() == Resource::RESOURCE_STATUS_LOADING);
            }
            if (pResource->m_pSource->Lock(false))
            {
                if (pResource->GetStatus() == Resource::RESOURCE_STATUS_UNLOADED)
                {
                    pResource->Load(a_nPriority, a_pCompletionTask, a_bBlocking);
                }
                pResource->m_pSource->Unlock();
            }
        }
    }
    return pResource;
}

// PC 0x004C5E40
bool ResourceManager::ResourceExists(const ECString& a_sName)
{
    bool bFound = false;
    SourceList::Position position;
    ECString sName;
    a_sName.LowerCase(sName);
    if (Lock(false) == true)
    {
        BucketMap::Position bucket = m_Buckets.Find(sName.Right(RESOURCE_TYPE_LENGTH));
        if (bucket.m_bValid)
        {
            SourceList* pBucket = m_Buckets.GetValue(bucket);
            for (ResourceSource* pSource = pBucket->First(position); position.m_bValid; pSource = pBucket->Next(position))
            {
                if (bFound)
                {
                    break;
                }
                if (!pSource->m_bRemoved)
                {
                    bFound = pSource->FindResource(sName) != NULL;
                }
            }
        }
        Unlock();
    }
    return bFound;
}

// PC 0x004C5FA0
int ResourceManager::GetRIMStatus(const ECString& a_sName)
{
    int eStatus = RIM_STATUS_UNLOADED;
    ECString sName;
    a_sName.LowerCase(sName);
    if (m_RIMCriticalSection.Lock(INFINITE) == true)
    {
        RIMMap::Position position = m_RIMs.Find(sName);
        if (position.m_bValid == true)
        {
            RIMEntry& entry = m_RIMs.GetValue(position);
            eStatus = entry.m_eStatus;
            if (eStatus == RIM_STATUS_LOADED && !entry.m_bLoaded)
            {
                eStatus = RIM_STATUS_LOADING;
            }
        }
        m_RIMCriticalSection.Unlock();
    }
    return eStatus;
}

// PC 0x004C6090
int ResourceManager::GetRIMUserData(const ECString& a_sName, bool a_bDefaultZero)
{
    int nUserData = a_bDefaultZero ? 0 : -1;
    ECString sName;
    a_sName.LowerCase(sName);
    if (m_RIMCriticalSection.Lock(INFINITE) == true)
    {
        RIMMap::Position position = m_RIMs.Find(sName);
        if (position.m_bValid == true)
        {
            nUserData = m_RIMs.GetValue(position).m_nUserData;
        }
        m_RIMCriticalSection.Unlock();
    }
    return nUserData;
}

// PC 0x004C6180
void ResourceManager::SetRIMStatus(const ECString& a_sName, int a_eStatus)
{
    ECString sName;
    a_sName.LowerCase(sName);
    if (m_RIMCriticalSection.Lock(INFINITE) == true)
    {
        RIMMap::Position position = m_RIMs.Find(sName);
        if (position.m_bValid == true)
        {
            RIMEntry& entry = m_RIMs.GetValue(position);
            entry.m_eStatus = a_eStatus;
            if (a_eStatus != RIM_STATUS_LOADED)
            {
                entry.m_bLoaded = false;
            }
        }
        m_RIMCriticalSection.Unlock();
    }
}

// PC 0x004C6270
bool ResourceManager::IsRIMRegistered(const ECString& a_sName)
{
    bool bRegistered = false;
    ECString sName;
    a_sName.LowerCase(sName);
    if (m_RIMCriticalSection.Lock(INFINITE) == true)
    {
        RIMMap::Position position = m_RIMs.Find(sName);
        if (position.m_bValid == true)
        {
            bRegistered = true;
        }
        m_RIMCriticalSection.Unlock();
    }
    return bRegistered;
}

// PC 0x004C6330
void ResourceManager::RemoveSourceFromBuckets(ResourceSource* a_pSource)
{
    if (a_pSource != NULL && a_pSource->m_bInitialized)
    {
        unsigned int nCount = a_pSource->m_aResourceTypes.GetSize();
        for (unsigned int i = 0; i < nCount; i++)
        {
            BucketMap::Position bucket = m_Buckets.Find(a_pSource->m_aResourceTypes[i]);
            if (bucket.m_bValid)
            {
                m_Buckets.GetValue(bucket)->Remove(a_pSource);
            }
        }
    }
}

// PC 0x004C6490
bool ResourceManager::Update(bool a_bSpread)
{
    if (m_nPauseCount > 0)
    {
        return true;
    }
    if (m_nPauseCount < 0)
    {
        m_nPauseCount = 0;
    }
    bool bResult = true;
    if (Lock(true))
    {
        bool bFull = false;
        if (!a_bSpread || s_nUpdateCount == 0)
        {
            bFull = true;
        }
        s_nUpdateCount = (s_nUpdateCount + 1) % FULL_UPDATE_INTERVAL;
        SourceList::Position position;
        ResourceSource* pSource = m_lSources.First(position);
        if (position.m_bValid == true)
        {
            while (pSource->Update(a_bSpread, bFull))
            {
                if (pSource->m_bRemoved && pSource->m_Resources.size() == 0)
                {
                    RemoveSourceFromBuckets(pSource);
                    delete pSource;
                    position = m_lSources.RemoveAt(position);
                    if (position.m_bValid)
                    {
                        pSource = *position.m_It;
                    }
                }
                else
                {
                    pSource = m_lSources.Next(position);
                }
                if (position.m_bValid != true)
                {
                    Unlock();
                    return true;
                }
            }
            bResult = false;
        }
        Unlock();
    }
    return bResult;
}

// PC 0x004C65F0
void ResourceManager::DiscardRIMs(ResourceSource* a_pOwner)
{
    if (m_RIMCriticalSection.Lock(INFINITE) == true)
    {
        if (m_RIMs.size() != 0)
        {
            RIMMap::iterator it = m_RIMs.begin();
            bool bContinue = true;
            do
            {
                RIMMap::Position position;
                position.m_It = it;
                position.m_bValid = bContinue;
                ++it;
                if (it == m_RIMs.end())
                {
                    bContinue = false;
                }
                RIMEntry& entry = m_RIMs.GetValue(position);
                if (a_pOwner == entry.m_pOwner && entry.m_eStatus != RIM_STATUS_LOADED && entry.m_eStatus != RIM_STATUS_LOADING)
                {
                    m_RIMs.Remove(position);
                }
            }
            while (bContinue == true);
        }
        m_RIMCriticalSection.Unlock();
    }
}

// PC 0x004C6880
bool ResourceManager::RegisterSourceType(SourceType a_eType, SourceCreator a_pCreator)
{
    bool bResult = false;
    if (Lock(false) == true)
    {
        if (m_SourceCreators[a_eType] == NULL)
        {
            m_SourceCreators.Add(a_eType, a_pCreator);
            bResult = true;
        }
        Unlock();
    }
    return bResult;
}

// PC 0x004C6920
ECDynArray<ECString>* ResourceManager::RefreshResources(const ECDynArray<ECString>& a_aSources)
{
    ECDynArray<ECString>* pRefreshed = NULL;
    if (m_RefreshCriticalSection.Lock(INFINITE) == true)
    {
        if (m_pRefreshedSources == NULL)
        {
            m_pRefreshedSources = new ECDynArray<ECString>(0);
            SourceList::Position position;
            for (ResourceSource* pSource = m_lSources.First(position); position.m_bValid; pSource = m_lSources.Next(position))
            {
                if (pSource->m_bInitialized && !pSource->m_bRemoved &&
                    (pSource->GetSourceType() == SOURCE_TYPE_DIRECTORY || pSource->GetSourceType() == SOURCE_TYPE_DIRECTORY_TREE) &&
                    a_aSources.Contains(pSource->m_sName) == true)
                {
                    ((DirectorySource*)pSource)->RebuildTable();
                }
            }
            pRefreshed = m_pRefreshedSources;
            m_pRefreshedSources = NULL;
        }
        m_RefreshCriticalSection.Unlock();
    }
    return pRefreshed;
}

// PC 0x004C7880
ResourceManager::ResourceManager()
    : m_nPauseCount(0)
    , m_lSources(NULL)
    , m_Buckets(NULL)
    , m_CriticalSection(true, 0)
    , m_RIMCriticalSection(true, 0)
    , m_pRefreshedSources(NULL)
    , m_RefreshCriticalSection(true, 0)
    , m_aListeners(0)
{
}

// PC 0x004C7990
ResourceManager* ResourceManager::GetInstance()
{
    if (s_pResourceManager == NULL)
    {
        s_pResourceManager = new ResourceManager();
    }
    return s_pResourceManager;
}

// PC 0x004C7A10
bool ResourceManager::RemoveResourceSource(ResourceSource* a_pSource)
{
    bool bResult = false;
    if (Lock(false) == true)
    {
        if (a_pSource->GetSourceType() != SOURCE_TYPE_RIM)
        {
            GetInstance()->NotifyListeners(SOURCE_EVENT_ADDED, a_pSource);
        }
        a_pSource->RemoveReference();
        if (a_pSource->GetReferenceCount() == 0)
        {
            a_pSource->Unload();
            if (a_pSource->m_Resources.size() == 0)
            {
                m_lSources.Remove(a_pSource);
                RemoveSourceFromBuckets(a_pSource);
                DeleteSourceTask* pTask = new DeleteSourceTask(a_pSource);
                if (pTask != NULL)
                {
                    Multithreading::ThreadManager::GetInstance()->QueueTask(pTask, 0);
                }
            }
        }
        bResult = true;
    }
    Unlock();
    return bResult;
}

// PC 0x004C7B00
bool ResourceManager::RegisterRIM(ResourceSource* a_pOwner, const ECString& a_sName, int a_nPriority, int a_nUserData)
{
    bool bResult = false;
    ECString sName;
    a_sName.LowerCase(sName);
    if (m_RIMCriticalSection.Lock(INFINITE))
    {
        RIMMap::Position position = m_RIMs.Find(sName);
        if (position.m_bValid == true)
        {
            RIMEntry& entry = m_RIMs.GetValue(position);
            if (!(*a_pOwner < *entry.m_pOwner) && entry.m_eStatus != RIM_STATUS_LOADED && entry.m_eStatus != RIM_STATUS_LOADING)
            {
                m_RIMs[sName] = RIMEntry(a_pOwner, a_nPriority, a_nUserData);
                bResult = true;
            }
        }
        else
        {
            m_RIMs[sName] = RIMEntry(a_pOwner, a_nPriority, a_nUserData);
            bResult = true;
        }
        m_RIMCriticalSection.Unlock();
    }
    return bResult;
}

// PC 0x004C7C50
void ResourceManager::AddSourceToBuckets(ResourceSource* a_pSource)
{
    if (a_pSource != NULL && a_pSource->m_bInitialized)
    {
        unsigned int nCount = a_pSource->m_aResourceTypes.GetSize();
        for (unsigned int i = 0; i < nCount; i++)
        {
            SourceList* pBucket = NULL;
            BucketMap::Position bucket = m_Buckets.Find(a_pSource->m_aResourceTypes[i]);
            if (bucket.m_bValid)
            {
                pBucket = m_Buckets.GetValue(bucket);
                SourceList::Position insertPosition;
                SourceList::Position position;
                bool bDuplicate = false;
                for (ResourceSource* pSource = pBucket->First(position); position.m_bValid; pSource = pBucket->Next(position))
                {
                    if (!pSource->m_bRemoved)
                    {
                        if (pSource->m_sName == a_pSource->m_sName)
                        {
                            bDuplicate = true;
                            break;
                        }
                        if (*pSource < *a_pSource)
                        {
                            insertPosition = position;
                            break;
                        }
                    }
                }
                if (!bDuplicate)
                {
                    if (insertPosition.m_bValid)
                    {
                        pBucket->InsertBefore(a_pSource, insertPosition);
                    }
                    else
                    {
                        pBucket->AddTail(a_pSource);
                    }
                }
            }
            else
            {
                pBucket = new SourceList(NULL);
                pBucket->AddTail(a_pSource);
                m_Buckets[a_pSource->m_aResourceTypes[i]] = pBucket;
            }
        }
    }
}

// PC 0x004C7EA0
bool ResourceManager::AddResourceSource(const ECString& a_sName, SourceType a_eType, int a_nPriority, const ECDynArray<ECString>* a_pExclusionList, ResourceSource** a_ppSource, bool a_bDetectChanges, bool a_bOverride)
{
    if (a_sName.length() == 0)
    {
        return false;
    }
    SourceCreator pCreator = m_SourceCreators[a_eType];
    if (pCreator == NULL)
    {
        return false;
    }
    bool bResult = false;
    bool bCreate = true;
    SourceList::Position position;
    ResourceSource* pNewSource = NULL;
    if (a_ppSource == NULL || (pNewSource = *a_ppSource) == NULL || pNewSource->m_bInitialized != true)
    {
        if (Lock(false) == true)
        {
            for (ResourceSource* pSource = m_lSources.First(position); position.m_bValid; pSource = m_lSources.Next(position))
            {
                if (!pSource->m_bRemoved && pSource->m_sName == a_sName)
                {
                    pSource->AddReference();
                    bCreate = false;
                    bResult = true;
                    if (a_ppSource != NULL)
                    {
                        *a_ppSource = pSource;
                    }
                    break;
                }
            }
            Unlock();
        }
        if (bCreate == true)
        {
            pNewSource = pCreator(a_sName, a_nPriority, a_pExclusionList, a_bDetectChanges, a_bOverride);
        }
    }
    if (pNewSource == NULL)
    {
        return bResult;
    }
    if (pNewSource->m_bInitialized != true)
    {
        delete pNewSource;
        return bResult;
    }
    if (Lock(false) != true)
    {
        return bResult;
    }
    SourceList::Position insertPosition;
    bool bDuplicate = false;
    for (ResourceSource* pSource = m_lSources.First(position); position.m_bValid; pSource = m_lSources.Next(position))
    {
        if (!pSource->m_bRemoved)
        {
            if (pSource->m_sName == a_sName)
            {
                pSource->AddReference();
                delete pNewSource;
                pNewSource = NULL;
                bDuplicate = true;
                break;
            }
            if (*pSource < *pNewSource)
            {
                insertPosition = position;
                break;
            }
        }
    }
    if (!bDuplicate)
    {
        if (insertPosition.m_bValid)
        {
            m_lSources.InsertBefore(pNewSource, insertPosition);
        }
        else
        {
            m_lSources.AddTail(pNewSource);
        }
        bResult = true;
        AddSourceToBuckets(pNewSource);
        if (a_ppSource != NULL)
        {
            *a_ppSource = pNewSource;
        }
    }
    Unlock();
    NotifyListeners(SOURCE_EVENT_ADDED, pNewSource);
    return bResult;
}

// PC 0x004C80F0
bool ResourceManager::RemoveResourceSource(const ECString& a_sName)
{
    bool bResult = false;
    SourceList::Position position;
    if (Lock(false) == true)
    {
        for (ResourceSource* pSource = m_lSources.First(position); position.m_bValid; pSource = m_lSources.Next(position))
        {
            if (pSource->m_sName == a_sName && !pSource->m_bRemoved)
            {
                RemoveResourceSource(pSource);
                bResult = true;
                break;
            }
        }
        Unlock();
    }
    return bResult;
}

// PC 0x004C8190
bool ResourceManager::CompleteRIMLoad(RIMSource* a_pSource, Multithreading::Task* a_pTask, ReadRequest* a_pRequest)
{
    bool bLoaded = false;
    if (a_pSource->Lock(false))
    {
        if (!a_pSource->Initialize())
        {
            return false;
        }
        if (a_pSource->GetResourceCount() > 0)
        {
            a_pSource->SetRIMStatus(RIM_STATUS_LOADING);
            if (a_pSource->ReadTableOfContents(false, a_pTask, a_pRequest))
            {
                a_pSource->FinishLoad();
                bLoaded = true;
            }
        }
        a_pSource->Unlock();
        if (bLoaded)
        {
            ResourceSource* pSource = a_pSource;
            AddResourceSource(a_pSource->m_sName, (SourceType)a_pSource->GetSourceType(), a_pSource->ResourceSource::m_nPriority, NULL, &pSource, false, false);
            ECString sName;
            a_pSource->GetRIMName().LowerCase(sName);
            m_RIMCriticalSection.Lock(INFINITE);
            RIMMap::Position position = m_RIMs.Find(sName);
            if (position.m_bValid == true)
            {
                m_RIMs.GetValue(position).m_bLoaded = true;
            }
            m_RIMCriticalSection.Unlock();
        }
    }
    return bLoaded;
}

// PC 0x004C8330
bool ResourceManager::UnloadRIM(const ECString& a_sName)
{
    bool bResult = false;
    ECString sName;
    a_sName.LowerCase(sName);
    ECString sPath;
    if (m_RIMCriticalSection.Lock(INFINITE) == true)
    {
        RIMMap::Position position = m_RIMs.Find(sName);
        if (position.m_bValid == true)
        {
            sPath = m_RIMs.GetValue(position).m_pOwner->m_sName + a_sName;
        }
        else if (!RIMSource::IsGPURIM(a_sName))
        {
            ECString sGPUName(a_sName);
            RIMSource::GetGPURIMName(sGPUName);
            if (sGPUName.length() != 0)
            {
                m_RIMCriticalSection.Unlock();
                return UnloadRIM(sGPUName);
            }
        }
        m_RIMCriticalSection.Unlock();
    }
    if (sPath.length() != 0)
    {
        bResult = RemoveResourceSource(sPath);
    }
    return bResult;
}

// PC 0x004C8520
int RIMLoadTask::Execute(float a_fTimeSlice)
{
    ResourceManager* pManager = ResourceManager::GetInstance();
    pManager->CompleteRIMLoad(m_pSource, m_pTask, m_pTaskRequest);
    delete this;
    return TASK_RESULT_COMPLETE;
}

// PC 0x004C8550
bool ResourceManager::LoadRIM(const ECString& a_sName, bool a_bAsync, Multithreading::Task* a_pTask, ReadRequest* a_pRequest, int a_nSourcePriority, unsigned int a_nMemoryPool, unsigned int a_nGPUMemoryPool)
{
    ECString sName;
    a_sName.LowerCase(sName);
    bool bGPURIM = RIMSource::IsGPURIM(a_sName);
    bool bFound = false;
    ECString sPath;
    int nPriority = 0;
    int eStatus = RIM_STATUS_UNLOADED;
    if (m_RIMCriticalSection.Lock(INFINITE) == true)
    {
        RIMMap::Position position = m_RIMs.Find(sName);
        if (position.m_bValid == true)
        {
            bFound = true;
            RIMEntry& entry = m_RIMs.GetValue(position);
            sPath = entry.m_pOwner->m_sName + a_sName;
            nPriority = entry.m_nPriority;
            eStatus = entry.m_eStatus;
        }
        m_RIMCriticalSection.Unlock();
        if (bFound)
        {
            if (a_nSourcePriority != -1)
            {
                nPriority = a_nSourcePriority;
            }
            ResourceSource* pSource = NULL;
            if (eStatus == RIM_STATUS_UNLOADED)
            {
                pSource = CreateResourceSource(sPath, SOURCE_TYPE_RIM, nPriority, false, false);
            }
            else
            {
                if (Lock(false) != true)
                {
                    return false;
                }
                SourceList::Position sourcePosition;
                for (ResourceSource* pCurrent = m_lSources.First(sourcePosition); sourcePosition.m_bValid; pCurrent = m_lSources.Next(sourcePosition))
                {
                    if (!pCurrent->m_bRemoved && pCurrent->m_sName == sPath)
                    {
                        pSource = pCurrent;
                        break;
                    }
                }
                Unlock();
            }
            if (pSource == NULL || !pSource->m_bInitialized || eStatus == RIM_STATUS_LOADED || pSource->GetReferenceCount() != 1)
            {
                return false;
            }
            RIMSource* pRIMSource = (RIMSource*)pSource;
            pRIMSource->m_nMemoryPool = a_nMemoryPool;
            pRIMSource->m_nGPUMemoryPool = a_nGPUMemoryPool;
            if (a_bAsync && s_nMainThreadId != 0xFFFFFFFF && GetCurrentThreadId() != s_nMainThreadId)
            {
                RIMLoadTask* pTask = new RIMLoadTask(pRIMSource, a_pTask, a_pRequest);
                if (pTask != NULL)
                {
                    SetRIMStatus(a_sName, RIM_STATUS_LOADING);
                    Multithreading::ThreadManager::GetInstance()->QueueTask(pTask, 0);
                    return true;
                }
            }
            bool bLoaded = CompleteRIMLoad(pRIMSource, a_pTask, a_pRequest);
            if (bLoaded && !a_bAsync)
            {
                while (GetRIMStatus(a_sName) == RIM_STATUS_LOADING)
                {
                    ECBase::SwitchToThread();
                }
                if (!bGPURIM)
                {
                    ECString sGPUName(a_sName);
                    RIMSource::GetGPURIMName(sGPUName);
                    while (GetRIMStatus(sGPUName) == RIM_STATUS_LOADING)
                    {
                        ECBase::SwitchToThread();
                    }
                }
            }
            return bLoaded;
        }
    }
    if (!bGPURIM)
    {
        ECString sGPUName(a_sName);
        RIMSource::GetGPURIMName(sGPUName);
        if (sGPUName.length() != 0)
        {
            return LoadRIM(sGPUName, a_bAsync, a_pTask, a_pRequest, a_nSourcePriority, a_nMemoryPool, a_nGPUMemoryPool);
        }
    }
    return false;
}

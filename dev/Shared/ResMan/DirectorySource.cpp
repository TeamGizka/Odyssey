#include "DirectorySource.h"
#include "Resource.h"
#include "ResourceManager.h"
#include "FileAccessThread.h"
#include "../Synchronization/ThreadManager.h"
#include "../BaseClasses/FileAccess.h"
#include "../BaseClasses/FileNameAliasing.h"
#include "../Utilities.h"
#include "../Logging.h"

using namespace ECBase;
using namespace ECFileAccess;

namespace ECResMan
{

// PC 0x004CEC00
bool DirectorySource::ReadResource(Resource* a_pResource, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking)
{
    bool bResult = false;
    if (Lock(false))
    {
        if (a_pResource != NULL)
        {
            ECString sFileName = m_sResolvedAliasCache + a_pResource->m_sName;
            if (!m_bRemoved && m_bInitialized)
            {
                ReadRequestTask* pTask = ReadRequestTask::Create(sFileName, a_nPriority, AccessPattern_Sequential, a_pCompletionTask);
                ReadRequest* pRequest = a_pResource->GetReadRequest();
                if (a_bBlocking)
                {
                    pTask->m_pRequest = pRequest;
                    pTask->Execute(0.0f);
                }
                else
                {
                    Multithreading::ThreadManager::GetInstance()->QueueTask(pTask, pRequest);
                }
                bResult = true;
            }
        }
        else
        {
            EC_LOG(EC::LogType_FW_ResMan, L"Requested resource is null in DirectorySource::ReadResource");
        }
        Unlock();
    }
    return bResult;
}

// PC 0x004CED00
bool DirectorySource::EnumerateResources(ECLinkedList<ECString>* a_pList, const ECString& a_sType, unsigned char a_nFlags, bool a_bSingleSource)
{
    bool bResult = true;
    if (a_bSingleSource == true && m_bRecursive == true)
    {
        unsigned int nCount = m_aSubSources.GetSize();
        for (unsigned int nIndex = 0; bResult == true && nIndex < nCount; nIndex++)
        {
            bResult &= ResourceManager::GetInstance()->EnumerateResources(a_pList, m_aSubSources[nIndex], a_sType, a_nFlags);
        }
    }
    if (bResult == true)
    {
        return ResourceSource::EnumerateResources(a_pList, a_sType, a_nFlags, false);
    }
    return bResult;
}

// PC 0x004CEDF0
void DirectorySource::RemoveSubSources()
{
    unsigned int nCount = m_aSubSources.GetSize();
    for (unsigned int nIndex = 0; nIndex < nCount; nIndex++)
    {
        ResourceManager::GetInstance()->RemoveResourceSource(m_aSubSources[nIndex]);
    }
    ResourceManager::GetInstance()->DiscardRIMs(this);
}

// PC 0x004CF010
Resource* DirectorySource::FindResource(const ECString& a_sName)
{
    ECString sName;
    a_sName.LowerCase(sName);
    Resource* pResource = m_Resources.Get(&sName);
    if (pResource != NULL && pResource->m_bUnavailable)
    {
        pResource = NULL;
    }
    return pResource;
}

// PC 0x004CF0C0
bool DirectorySource::RemoveResource(const ECString& a_sName)
{
    bool bResult = false;
    Resource* pResource = FindResource(a_sName);
    if (pResource != NULL)
    {
        pResource->m_bUnavailable = true;
        if (pResource->m_nReferences == 0)
        {
            m_Resources.Delete(&a_sName);
        }
        bResult = true;
    }
    return bResult;
}

// PC 0x004CF110
DirectorySource::~DirectorySource()
{
    RemoveSubSources();
    if (m_pDirectoryMonitor != NULL)
    {
        delete m_pDirectoryMonitor;
        m_pDirectoryMonitor = NULL;
    }
}

// PC 0x004CF1B0
int DirectorySource::GetSourceType()
{
    return m_bRecursive ? SOURCE_TYPE_DIRECTORY_TREE : SOURCE_TYPE_DIRECTORY;
}

// PC 0x004CF690
bool DirectorySource::AddDirectoryContents(const ECDynArray<ECString>* a_pExclusionList)
{
    bool bResult = false;
    ResourceManager* pManager = ResourceManager::GetInstance();
    ECLinkedList<DirectoryEntry> lEntries((DirectoryEntry()));
    ECLinkedList<DirectoryEntry>::Position position;
    DirectoryEntry entry;
    unsigned int nExclusions = 0;
    if (a_pExclusionList != NULL)
    {
        nExclusions = a_pExclusionList->GetSize();
    }
    if (Lock(false))
    {
        if (FileAccess::GetDirectoryListing(m_sResolvedAliasCache, lEntries.m_List, false))
        {
            m_bInitialized = true;
            for (entry = lEntries.First(position); position.m_bValid == true; entry = lEntries.Next(position))
            {
                bool bExcluded = false;
                if (nExclusions > 0)
                {
                    int nExtension = entry.m_sName.ReverseFind(L'.');
                    for (unsigned int nIndex = 0; nIndex < nExclusions && !bExcluded; nIndex++)
                    {
                        bExcluded = entry.m_sName.ComparePrefixNoCase((*a_pExclusionList)[nIndex], nExtension);
                    }
                }
                if (bExcluded)
                {
                    continue;
                }
                if (entry.m_bDirectory == true)
                {
                    if (m_bRecursive == true)
                    {
                        ECString sSubDirectory = m_sName + entry.m_sName + L"\\";
                        if (pManager->AddResourceSource(sSubDirectory, SOURCE_TYPE_DIRECTORY_TREE, m_nPriority, NULL, NULL, m_bAllowDynamicReload, false))
                        {
                            bResult = true;
                            m_aSubSources.Add(sSubDirectory);
                        }
                    }
                }
                else if (entry.m_sName.ComparePostfixNoCase(L".erf", 4) == true)
                {
                    if (m_bRecursive == true)
                    {
                        ECString sFileName = m_sName + entry.m_sName;
                        if (pManager->AddResourceSource(sFileName, SOURCE_TYPE_ERF, m_nPriority, NULL, NULL, false, false))
                        {
                            bResult = true;
                            m_aSubSources.Add(sFileName);
                        }
                    }
                }
                else if (entry.m_sName.ComparePostfixNoCase(L".rim", 4) == true)
                {
                    if (m_bRecursive == true)
                    {
                        pManager->RegisterRIM(this, entry.m_sName, m_nPriority, entry.m_nSize);
                        bResult = true;
                    }
                }
                else
                {
                    if (AddResource(entry.m_sName, entry.m_nSize))
                    {
                        bResult = true;
                    }
                    pManager->RegisterResource(&entry.m_sName);
                }
            }
            if (m_bAllowDynamicReload)
            {
                m_pDirectoryMonitor = new FileAccess(m_sResolvedAliasCache, FileAccess::ACCESS_POLL_DIRECTORY, FileAccess::CREATION_OPEN_EXISTING, AccessPattern_Default);
                if (m_pDirectoryMonitor == NULL || !m_pDirectoryMonitor->IsOpen())
                {
                    EC_LOG(EC::LogType_FW_ResMan, L"Unable to open handle for monitoring directory changes: %ls", m_sResolvedAliasCache.c_str());
                    if (m_pDirectoryMonitor != NULL)
                    {
                        delete m_pDirectoryMonitor;
                        m_pDirectoryMonitor = NULL;
                    }
                    m_bInitialized = false;
                }
                else
                {
                    bResult = true;
                    m_pDirectoryMonitor->PollDirectoryChanges(0x1000);
                }
            }
        }
        Unlock();
    }
    return bResult;
}

// PC 0x004CFB80
void DirectorySource::RebuildTable()
{
    RemoveSubSources();
    ResourceMap::Position position;
    m_Resources.GetHeadPosition(position);
    while (position.m_bValid)
    {
        ResourceMap::Position current;
        current = position;
        m_Resources.GetNext(position);
        const ECString* pName = m_Resources.GetKey(current);
        ResourceManager::GetInstance()->UnregisterResource(pName);
        RemoveResource(*pName);
    }
    AddDirectoryContents(NULL);
}

// PC 0x004CFC40
DirectorySource::DirectorySource(const ECString& a_sName, bool a_bRecursive, int a_nPriority, const ECDynArray<ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride)
    : ResourceSource(a_sName, a_nPriority, a_bOverride)
{
    m_pDirectoryChanges = NULL;
    m_pDirectoryMonitor = NULL;
    m_bRecursive = a_bRecursive;
    m_bAllowDynamicReload = a_bDetectChanges;
    m_bInitialized = false;
    m_nPriority = a_nPriority;
    m_bRemoved = false;
    if (!m_sName.empty())
    {
        m_sResolvedAliasCache = Utilities::GetFileNameAliasing()->ResolveAlias(a_sName);
        if (m_sResolvedAliasCache.ComparePostfix(L"\\", 1) != true)
        {
            m_sResolvedAliasCache += L"\\";
        }
        m_bInitialized = AddDirectoryContents(a_pExclusionList);
    }
    else
    {
        EC_LOG(EC::LogType_FW_ResMan, L"No source name supplied to DirectorySource constructor");
    }
}

// PC 0x004CFD90
void DirectorySource::UpdateResources(unsigned int a_nSize)
{
    if (m_pDirectoryChanges != NULL)
    {
        ResourceManager::GetInstance()->RemoveSourceFromBuckets(this);
        RebuildTable();
        ResourceManager::GetInstance()->AddSourceToBuckets(this);
    }
    m_pDirectoryChanges = NULL;
}

// PC 0x004CFDD0
bool DirectorySource::Update(bool a_bForce, bool a_bFull)
{
    bool bResult = true;
    if (!IsValid())
    {
        EC_LOG(EC::LogType_FW_ResMan, L"Attempt made to update DirectorySource that's invalid");
        bResult = false;
    }
    else if (a_bFull == true && m_bAllowDynamicReload == true)
    {
        if (Lock(true))
        {
            unsigned int nSize = 0;
            if (m_pDirectoryMonitor != NULL)
            {
                m_pDirectoryChanges = m_pDirectoryMonitor->GetDirectoryChanges(nSize);
                if (m_pDirectoryChanges != NULL)
                {
                    UpdateResources(nSize);
                }
            }
            if (a_bForce == false)
            {
                m_pDirectoryChanges = m_pDirectoryMonitor->GetDirectoryChanges(nSize);
                if (m_pDirectoryChanges != NULL)
                {
                    UpdateResources(nSize);
                }
                if (m_bRecursive == true)
                {
                    ECLinkedList<DirectoryEntry> lEntries((DirectoryEntry()));
                    if (FileAccess::GetDirectoryListing(m_sResolvedAliasCache, lEntries.m_List, false) == true)
                    {
                        ECLinkedList<DirectoryEntry>::Position position;
                        for (lEntries.First(position); position.m_bValid; lEntries.Next(position))
                        {
                            if (lEntries.GetAt(position).m_bDirectory == true)
                            {
                                ECString sSubDirectory = m_sName + lEntries.GetAt(position).m_sName;
                                sSubDirectory += L"\\";
                                if (m_aSubSources.Contains(sSubDirectory) == false)
                                {
                                    ResourceManager::GetInstance()->AddResourceSource(sSubDirectory, SOURCE_TYPE_DIRECTORY_TREE, m_nPriority, NULL, NULL, false, false);
                                    m_aSubSources.Add(sSubDirectory);
                                }
                            }
                        }
                    }
                }
            }
            if (m_bRemoved)
            {
                Unload();
            }
            Unlock();
        }
    }
    return bResult;
}

// PC 0x004D00C0
ResourceSource* __stdcall DirectorySource::Create(const ECString& a_sName, int a_nPriority, const ECDynArray<ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride)
{
    return new DirectorySource(a_sName, false, a_nPriority, NULL, a_bDetectChanges, a_bOverride);
}

// PC 0x004D0150
ResourceSource* __stdcall DirectorySource::CreateTree(const ECString& a_sName, int a_nPriority, const ECDynArray<ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride)
{
    return new DirectorySource(a_sName, true, a_nPriority, a_pExclusionList, a_bDetectChanges, a_bOverride);
}

// PC 0x004D01E0
bool DirectorySource::AddResource(const ECString& a_sName, unsigned int a_nSize)
{
    if (!ResourceManager::IsValidResourceName(a_sName, false))
    {
        return false;
    }
    unsigned int nSize = a_nSize;
    bool bResult = false;
    if (!m_bRemoved && m_bInitialized)
    {
        if (nSize == 0)
        {
            FileAccess file(m_sResolvedAliasCache + a_sName, FileAccess::ACCESS_READ, FileAccess::CREATION_OPEN_EXISTING, AccessPattern_Default);
            if (file.IsOpen())
            {
                nSize = file.GetSize();
            }
        }
        Resource* pResource = FindResource(a_sName);
        if (pResource != NULL)
        {
            SetResourceData(pResource, nSize, nSize, NULL);
            bResult = true;
        }
        else
        {
            Resource* pNewResource = new Resource();
            if (pNewResource != NULL)
            {
                pNewResource->SetName(a_sName);
                pNewResource->m_nOffset = 0;
                pNewResource->m_nStoredSize = nSize;
                pNewResource->m_nSize = nSize;
                pNewResource->m_pSource = this;
                m_Resources.Insert(&pNewResource->m_sName, pNewResource);
                bResult = true;
                m_aResourceTypes.AddUnique(a_sName.Right(3).LowerCase());
            }
        }
    }
    return bResult;
}

}

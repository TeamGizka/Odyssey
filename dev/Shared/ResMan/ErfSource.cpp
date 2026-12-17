#include "ErfSource.h"
#include "Resource.h"
#include "ResourceManager.h"
#include "FileAccessThread.h"
#include "../Synchronization/ThreadManager.h"
#include "../BaseClasses/FileAccess.h"
#include "../BaseClasses/FileNameAliasing.h"
#include "../BaseClasses/ECEncrypt.h"
#include "../BaseClasses/CBWCXor.h"
#include "../BaseClasses/CBWCBlowFish.h"
#include "../Utilities.h"
#include "../Logging.h"
#include "../WorldDatabase/WorldDatabase.h"
#include "../../OnlineFeatures/OnlineFeatures.h"

using namespace ECBase;
using namespace ECFileAccess;

namespace ECResMan
{

// PC 0x004D03D0
bool ErfSource::ReadHeader(unsigned int* a_pnResourceCount, unsigned int* a_pnCompression, unsigned short* a_pnFlags)
{
    *a_pnResourceCount = 0;
    *a_pnCompression = 0;
    *a_pnFlags = 0;
    bool bResult = false;
    if (Lock(false))
    {
        wchar_t szFileType[8];
        if (m_pFile != NULL && m_pFile->Read(szFileType, sizeof(szFileType), 1) == sizeof(szFileType))
        {
            if (wcsncmp(szFileType, L"ERF V2.0", 8) == 0)
            {
                ErfHeader header;
                if (m_pFile->Read(&header.m_nResourceCount, sizeof(header) - sizeof(header.m_szFileType), 1) == sizeof(header) - sizeof(header.m_szFileType))
                {
                    *a_pnResourceCount = header.m_nResourceCount;
                    int nEnd = m_sName.FindLastOf(L".");
                    if (nEnd > 0)
                    {
                        int nStart = m_sName.FindLastOf(L".", nEnd - 1);
                        if (nStart > 0)
                        {
                            if (m_sName.SubString(nStart, nEnd - nStart).LowerCase() == L".gpu")
                            {
                                *a_pnFlags |= ERF_FLAG_GPU;
                            }
                        }
                    }
                    bResult = true;
                }
            }
            else if (wcsncmp(szFileType, L"ERF V2.2", 8) == 0)
            {
                ErfHeaderV22 header;
                if (m_pFile->Read(&header.m_nResourceCount, sizeof(header) - sizeof(header.m_szFileType), 1) == sizeof(header) - sizeof(header.m_szFileType))
                {
                    *a_pnResourceCount = header.m_nResourceCount;
                    int nEnd = m_sName.FindLastOf(L".");
                    if (nEnd > 0)
                    {
                        int nStart = m_sName.FindLastOf(L".", nEnd - 1);
                        if (nStart > 0)
                        {
                            if (m_sName.SubString(nStart, nEnd - nStart).LowerCase() == L".gpu")
                            {
                                *a_pnFlags |= ERF_FLAG_GPU;
                            }
                        }
                    }
                    m_nFlags = header.m_nFlags;
                    m_nModuleId = header.m_nModuleId;
                    m_nVersion = ERF_VERSION_V22;
                    for (int nIndex = 0; nIndex < 16; nIndex++)
                    {
                        m_aPasswordDigest[nIndex] = header.m_aPasswordDigest[nIndex];
                    }
                    if (m_pCipher != NULL)
                    {
                        delete m_pCipher;
                        m_pCipher = NULL;
                    }
                    switch (m_nFlags & ERF_ENCRYPTION_MASK)
                    {
                    case ERF_ENCRYPTION_NONE:
                        bResult = true;
                        break;
                    case ERF_ENCRYPTION_XOR:
                        m_pCipher = new CBWCXor();
                        bResult = true;
                        break;
                    case ERF_ENCRYPTION_BLOWFISH:
                        m_pCipher = new CBWCBlowFish();
                        bResult = true;
                        break;
                    }
                }
            }
        }
        Unlock();
        if (!bResult)
        {
            EC_LOG(EC::LogType_FW_ResMan, L"Failed to read header for %ls", m_sName.c_str());
        }
    }
    return bResult;
}

// PC 0x004D0790
bool ErfSource::DecryptResource(void* a_pData, unsigned int a_nSize)
{
    bool bResult = true;
    if (m_pCipher != NULL)
    {
        unsigned char nError;
        if (m_pCipher->SetKey((unsigned char*)&m_nKey, sizeof(m_nKey), nError) == 0)
        {
            return false;
        }
        unsigned int nOutputLength = 0;
        m_pCipher->Decrypt((unsigned char*)a_pData, a_nSize, nOutputLength, nError);
        if (nOutputLength != a_nSize)
        {
            return false;
        }
    }
    return bResult;
}

// PC 0x004D0800
bool ErfSource::Initialize()
{
    m_bModified = false;
    if (m_sName.empty())
    {
        EC_LOG(EC::LogType_Error, L"No name supplied to ErfSource constructor");
    }
    else
    {
        ECString sFileName = Utilities::GetFileNameAliasing()->ResolveAlias(m_sName);
        AccessPattern ePattern = AccessPattern_Random;
        if (m_sName.ComparePostfixNoCase(L".rim", 4))
        {
            ePattern = AccessPattern_Sequential;
        }
        m_pFile = new FileAccess(sFileName, FileAccess::ACCESS_READ, FileAccess::CREATION_OPEN_EXISTING, ePattern);
    }
    FileAccess* pFile = m_pFile;
    return pFile != NULL && pFile->IsOpen();
}

// PC 0x004D0930
bool ErfSource::ReadResource(Resource* a_pResource, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking)
{
    bool bResult = false;
    if (Lock(false))
    {
        if (a_pResource != NULL && !m_bRemoved && m_bInitialized && m_pFile != NULL)
        {
            ReadRequestTask* pTask = ReadRequestTask::Create(m_pFile, a_nPriority, AccessPattern_Random, a_pCompletionTask);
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
        Unlock();
    }
    return bResult;
}

// PC 0x004D09D0
bool ErfSource::SetPassword(const ECString& a_sPassword)
{
    ECEncrypt encrypt;
    unsigned char aDigest[16];
    memset(aDigest, 0, sizeof(aDigest));
    if (!a_sPassword.empty())
    {
        encrypt.EncryptString(a_sPassword, aDigest);
    }
    bool bResult = true;
    for (int nIndex = 0; nIndex < 16; nIndex++)
    {
        if (aDigest[nIndex] != m_aPasswordDigest[nIndex])
        {
            bResult = false;
            break;
        }
    }
    if (bResult && m_pCipher != NULL)
    {
        m_nKey = a_sPassword.AsUINT64();
        bResult = m_nKey != 0;
    }
    return bResult;
}

// PC 0x004D0BB0
ErfSource::~ErfSource()
{
    if (m_pFile != NULL)
    {
        delete m_pFile;
        m_pFile = NULL;
    }
    if (m_pCipher != NULL)
    {
        delete m_pCipher;
        m_pCipher = NULL;
    }
}

// PC 0x004D0D70
bool ErfSource::Update(bool a_bForce, bool a_bFull)
{
    bool bReleased = true;
    if (Lock(true))
    {
        if (m_bRemoved && m_bInitialized)
        {
            ResourceMap::Position position;
            ResourceMap::Position removePosition;
            m_Resources.GetHeadPosition(position);
            while (position.m_bValid)
            {
                Resource* pResource = m_Resources.GetValue(position);
                removePosition = position;
                m_Resources.GetNext(position);
                if (pResource != NULL)
                {
                    if (pResource->m_nReferences > 0 && pResource->GetStatus() != Resource::RESOURCE_STATUS_LOADING)
                    {
                        bReleased = false;
                    }
                    else
                    {
                        m_Resources.Remove(removePosition);
                        pResource->SetData(0, 0, NULL);
                    }
                }
                else
                {
                    m_Resources.Remove(removePosition);
                }
            }
            if (bReleased)
            {
                m_aResources.DeleteAll(false);
            }
        }
        Unlock();
    }
    return true;
}

// PC 0x004D0EC0
void ErfSource::Unload()
{
    m_bRemoved = true;
    bool bReleased = true;
    ResourceMap::Position position;
    ResourceMap::Position removePosition;
    m_Resources.GetTailPosition(position);
    while (position.m_bValid)
    {
        Resource* pResource = m_Resources.GetValue(position);
        if (pResource != NULL)
        {
            if (pResource->m_nReferences > 0 && pResource->GetStatus() != Resource::RESOURCE_STATUS_LOADING)
            {
                m_Resources.GetPrev(position);
                bReleased = false;
            }
            else
            {
                removePosition = position;
                m_Resources.GetPrev(position);
                m_Resources.Remove(removePosition);
                pResource->SetData(0, 0, NULL);
            }
        }
    }
    if (bReleased)
    {
        m_aResources.DeleteAll(false);
    }
}

// PC 0x004D1040
bool ErfSource::ReadIndex(unsigned int a_nResourceCount, ECString* a_pNames)
{
    bool bResult = false;
    ResourceManager* pManager = ResourceManager::GetInstance();
    switch (m_nVersion)
    {
    case ERF_VERSION_V20:
        {
            ErfEntry* pEntries = new ErfEntry[a_nResourceCount];
            if (pEntries != NULL)
            {
                if (m_pFile->Read(pEntries, a_nResourceCount * sizeof(ErfEntry), 1) == a_nResourceCount * sizeof(ErfEntry))
                {
                    bResult = true;
                    m_aResources.SetSize(a_nResourceCount);
                    ECString* pName = a_pNames;
                    for (unsigned int nIndex = 0; nIndex < a_nResourceCount; nIndex++)
                    {
                        ECString sName = ECString(pEntries[nIndex].m_szName, 32).LowerCase();
                        m_aResources[nIndex].SetName(sName);
                        m_aResources[nIndex].m_nOffset = pEntries[nIndex].m_nOffset;
                        m_aResources[nIndex].m_nSize = pEntries[nIndex].m_nSize;
                        m_aResources[nIndex].m_nStoredSize = pEntries[nIndex].m_nSize;
                        m_aResources[nIndex].m_pSource = this;
                        if (m_Resources.insert(ResourceMap::value_type(&m_aResources[nIndex].m_sName, &m_aResources[nIndex])).second == true)
                        {
                            if (a_pNames != NULL)
                            {
                                *pName++ = m_aResources.GetAt(nIndex).m_sName;
                            }
                            pManager->RegisterResource(&m_aResources[nIndex].m_sName);
                            m_aResourceTypes.AddUnique(sName.Right(3).LowerCase());
                        }
                        else
                        {
                            EC_LOG(EC::LogType_FW_ResMan, L"Ignoring duplicate resource in ERF");
                        }
                    }
                }
                delete[] pEntries;
            }
        }
        break;
    case ERF_VERSION_V22:
        {
            ErfEntryV22* pEntries = new ErfEntryV22[a_nResourceCount];
            if (pEntries != NULL)
            {
                if (m_pFile->Read(pEntries, a_nResourceCount * sizeof(ErfEntryV22), 1) == a_nResourceCount * sizeof(ErfEntryV22))
                {
                    bResult = true;
                    m_aResources.SetSize(a_nResourceCount);
                    ECString* pName = a_pNames;
                    for (unsigned int nIndex = 0; nIndex < a_nResourceCount; nIndex++)
                    {
                        ECString sName = ECString(pEntries[nIndex].m_szName, 32).LowerCase();
                        m_aResources[nIndex].SetName(sName);
                        m_aResources[nIndex].m_nOffset = pEntries[nIndex].m_nOffset;
                        m_aResources[nIndex].m_nSize = pEntries[nIndex].m_nSize;
                        m_aResources[nIndex].m_nStoredSize = pEntries[nIndex].m_nStoredSize;
                        m_aResources[nIndex].m_pSource = this;
                        if (m_Resources.insert(ResourceMap::value_type(&m_aResources[nIndex].m_sName, &m_aResources[nIndex])).second == true)
                        {
                            if (a_pNames != NULL)
                            {
                                *pName++ = m_aResources.GetAt(nIndex).m_sName;
                            }
                            pManager->RegisterResource(&m_aResources[nIndex].m_sName);
                            m_aResourceTypes.AddUnique(sName.Right(3).LowerCase());
                        }
                        else
                        {
                            EC_LOG(EC::LogType_FW_ResMan, L"Ignoring duplicate resource in ERF");
                        }
                    }
                }
                delete[] pEntries;
            }
        }
        break;
    }
    return bResult;
}

// PC 0x004D16B0
bool ErfSource::ReloadIndex()
{
    bool bResult = false;
    if (m_aResources.IsEmpty())
    {
        unsigned int nResourceCount = 0;
        unsigned int nCompression = 0;
        unsigned short nFlags = 0;
        ResourceManager* pManager = ResourceManager::GetInstance();
        if (pManager->Lock(false))
        {
            if (m_pFile != NULL && m_pFile->SetOffset(FileAccess::MOVE_BEGIN, 0) == 0 && ReadHeader(&nResourceCount, &nCompression, &nFlags) == true)
            {
                bResult = ReadIndex(nResourceCount, NULL);
            }
            pManager->RemoveSourceFromBuckets(this);
            pManager->AddSourceToBuckets(this);
            pManager->NotifyListeners(0, this);
            pManager->Unlock();
        }
    }
    return bResult;
}

// PC 0x004D1780
bool ErfSource::AddResource(const ECString& a_sName, unsigned int a_nSize)
{
    bool bResult = false;
    if (!Lock(false))
    {
        return false;
    }
    if (m_bRemoved == false)
    {
        Resource* pOverride = ResourceManager::GetInstance()->FindOverride(a_sName, m_sName, WorldDatabase::s_nImmediatePriority, 0);
        if (pOverride != NULL)
        {
            bResult = true;
            ECString sName = a_sName.LowerCase();
            Resource* pResource = m_Resources.Get(&sName);
            if (pResource == NULL)
            {
                unsigned int nIndex = m_aResources.GetSize();
                m_aResources.SetSize(nIndex + 1);
                m_aResources.GetAt(nIndex).SetName(sName);
                m_aResources.GetAt(nIndex).m_nOffset = 0xFFFFFFFF;
                m_aResources.GetAt(nIndex).m_nSize = pOverride->GetSize();
                m_aResources.GetAt(nIndex).m_nStoredSize = pOverride->GetStoredSize();
                m_aResources.GetAt(nIndex).m_pSource = this;
                m_Resources.Insert(&m_aResources.GetAt(nIndex).m_sName, &m_aResources.GetAt(nIndex));
                m_bModified = true;
                m_aResourceTypes.AddUnique(sName.Right(3).LowerCase());
            }
            else
            {
                SetResourceData(pResource, pOverride->m_nSize, pOverride->m_nStoredSize, NULL);
                pResource->SetName(sName);
                pResource->m_nOffset = 0xFFFFFFFF;
                pResource->m_nSize = pOverride->GetSize();
                pResource->m_nStoredSize = pOverride->GetStoredSize();
                pResource->m_pSource = this;
            }
            ResourceManager::GetInstance()->ReleaseResource(pOverride);
        }
        else
        {
            EC_LOG(EC::LogType_FW_ResMan, L"Unable to locate resource %ls: resource will not be added to the ERF", a_sName.c_str());
        }
    }
    Unlock();
    return bResult;
}

// PC 0x004D19D0
ErfSource::ErfSource(const ECString& a_sName, int a_nPriority, bool a_bOverride)
    : ResourceSource(a_sName, a_nPriority, a_bOverride)
    , m_nVersion(ERF_VERSION_V20)
    , m_nFlags(0)
    , m_nModuleId(0)
    , m_pCipher(NULL)
    , m_nKey(0)
    , m_aResources(0)
{
    if (Initialize() == true)
    {
        unsigned int nResourceCount = 0;
        unsigned int nCompression = 0;
        unsigned short nFlags = 0;
        if (ReadHeader(&nResourceCount, &nCompression, &nFlags) == true)
        {
            if (nCompression != 0)
            {
                EC_LOG(EC::LogType_Error, L"Attempting to load a compressed RIM as an ERF, aborting");
            }
            else if (m_nFlags != 0)
            {
                if (OnlineFeatures::GetInstance() == NULL)
                {
                    EC_LOG(EC::LogType_Error, L"Attempting to load an ERF before game instance is available, aborting");
                }
                else if (!OnlineFeatures::GetInstance()->GetContentManager()->CanOpenERF(this))
                {
                    EC_LOG(EC::LogType_OnlineFeatures, L"Protected ERF, not allowed to open yet: %ls.", a_sName.c_str());
                    m_bInitialized = true;
                }
                else if (ReadIndex(nResourceCount, NULL) == true)
                {
                    m_bInitialized = true;
                }
            }
            else if (ReadIndex(nResourceCount, NULL) == true)
            {
                m_bInitialized = true;
            }
        }
        if (m_bInitialized)
        {
            return;
        }
        EC_LOG(EC::LogType_FW_ResMan, L"Located but failed to load ERF %ls", a_sName.c_str());
    }
    else
    {
        EC_LOG(EC::LogType_FW_ResMan, L"Unable to locate ERF %ls", a_sName.c_str());
    }
    if (m_pFile != NULL)
    {
        delete m_pFile;
        m_pFile = NULL;
    }
}

// PC 0x004D1B00
ResourceSource* __stdcall ErfSource::Create(const ECString& a_sName, int a_nPriority, const ECDynArray<ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride)
{
    return new ErfSource(a_sName, a_nPriority, a_bOverride);
}

}

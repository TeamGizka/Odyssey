#include "ResourceProxy.h"
#include "../ResMan/Resource.h"
#include "../ResMan/ResourceSource.h"
#include "../ResMan/ResourceManager.h"
#include "../Logging.h"

using namespace ECBase;

ResourceProxy::ResourceProxy()
{
    m_pResource = NULL;
}

ResourceProxy::ResourceProxy(Resource* a_pResource)
{
    m_pResource = a_pResource;
}

// PC 0x004D5530
int ResourceProxy::GetStatus() const
{
    int nStatus = Resource::RESOURCE_STATUS_UNLOADED;
    if (m_pResource != NULL)
    {
        nStatus = m_pResource->GetStatus();
    }
    return nStatus;
}

// PC 0x004D5540
bool ResourceProxy::Lock() const
{
    return m_pResource != NULL && m_pResource->m_pSource != NULL && m_pResource->m_pSource->Lock(false);
}

// PC 0x004D5570
bool ResourceProxy::Unlock() const
{
    return m_pResource != NULL && m_pResource->m_pSource != NULL && m_pResource->m_pSource->Unlock();
}

// PC 0x004D55A0
ECString ResourceProxy::GetSourceName() const
{
    ECString sName;
    if (m_pResource != NULL && m_pResource->m_pSource != NULL)
    {
        sName = m_pResource->m_pSource->m_sName;
    }
    return sName;
}

// PC 0x004D5630
bool ResourceProxy::IsFromRIM() const
{
    if (m_pResource != NULL)
    {
        ECResMan::ResourceSource* pSource = m_pResource->m_pSource;
        if (pSource != NULL)
        {
            return pSource->m_sName.ComparePostfixNoCase(L".rim", 4);
        }
    }
    return false;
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
// PC 0x004D56D0
void* ResourceProxy::GetData()
{
    void* pData = NULL;
    if (Lock())
    {
        pData = m_pResource->GetData();
        Unlock();
    }
    if (pData == NULL)
    {
        ECString sStatus;
        switch (m_pResource->GetStatus())
        {
        case Resource::RESOURCE_STATUS_UNLOADED:
            sStatus = L"Not Loaded";
            break;
        case Resource::RESOURCE_STATUS_LOADING:
            sStatus = L"Loading";
            break;
        case Resource::RESOURCE_STATUS_LOADED:
            sStatus = L"Loaded";
            break;
        case Resource::RESOURCE_STATUS_FAILED:
            sStatus = L"Error On Load";
            break;
        default:
            break;
        }
        EC_LOG(EC::LogType_Error, L"Error, attempting to get NULL data from a resource.\nResource Name= %ls\nSource Name= %ls\nStatus= %ls", GetName().c_str(), GetSourceName().c_str(), sStatus.c_str());
    }
    return pData;
}

// PC 0x004D57B0
unsigned int ResourceProxy::GetSize()
{
    unsigned int nSize = 0;
    if (Lock())
    {
        nSize = m_pResource->m_nSize;
        Unlock();
    }
    return nSize;
}

// PC 0x004D57D0
ECString ResourceProxy::GetName()
{
    ECString sName;
    if (Lock())
    {
        sName = m_pResource->m_sName;
        Unlock();
    }
    return sName;
}

// PC 0x004D5860
void ResourceProxy::Release()
{
    if (m_pResource != NULL && Lock())
    {
        ResourceManager::GetInstance()->ReleaseResource(m_pResource);
        Unlock();
        m_pResource = NULL;
    }
}

// PC 0x004D5890
ResourceProxy::~ResourceProxy()
{
    Release();
}

// PC 0x004D58A0
void ResourceProxy::Assign(const ResourceProxy& a_Proxy)
{
    if (a_Proxy.m_pResource != m_pResource)
    {
        if (m_pResource != NULL)
        {
            Release();
        }
        m_pResource = a_Proxy.m_pResource;
        if (Lock())
        {
            m_pResource->AddReference();
            Unlock();
        }
    }
}

// PC 0x004D58E0
ResourceProxy::ResourceProxy(const ResourceProxy& a_Proxy)
{
    m_pResource = NULL;
    Assign(a_Proxy);
}

// PC 0x004D5900
ResourceProxy& ResourceProxy::operator=(const ResourceProxy& a_Proxy)
{
    Assign(a_Proxy);
    return *this;
}

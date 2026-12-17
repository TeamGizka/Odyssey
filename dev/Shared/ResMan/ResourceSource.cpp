#include "ResourceSource.h"
#include "Resource.h"
#include "ResourceManager.h"
#include "../Logging.h"
#include "../BaseClasses/ECMap.h"

using namespace ECBase;

namespace ECResMan
{

typedef ECMap<ECString, ResourceCodec*> ResourceCodecMap;

static ResourceCodecMap s_ResourceCodecs;

// PC 0x004E6550
bool ResourceSource::SetResourceData(Resource* a_pResource, unsigned int a_nSize, unsigned int a_nStoredSize, void* a_pData)
{
    if (a_pResource != NULL)
    {
        return a_pResource->SetData(a_nSize, a_nStoredSize, a_pData);
    }
    return false;
}

// PC 0x004E6580
bool ResourceSource::Lock(bool a_bTry)
{
    return m_CriticalSection.Lock(a_bTry ? 0 : INFINITE) != false;
}

// PC 0x004E65A0
bool ResourceSource::Unlock()
{
    return m_CriticalSection.Unlock() != false;
}

// PC 0x004E65B0
void ResourceSource::AddReference()
{
    if (Lock(false))
    {
        m_nReferences++;
        Unlock();
    }
}

// PC 0x004E65D0
void ResourceSource::RemoveReference()
{
    if (Lock(false))
    {
        if (m_nReferences > 0)
        {
            m_nReferences--;
        }
        Unlock();
    }
}

// PC 0x004E6600
int ResourceSource::GetReferenceCount()
{
    int nReferences = 0;
    if (Lock(false))
    {
        nReferences = m_nReferences;
        Unlock();
    }
    return nReferences;
}

// PC 0x004E6660
BOOL ResourceSource::operator<(const ResourceSource& a_Source) const
{
    if (a_Source.m_nPriority < m_nPriority ||
        (m_nPriority == a_Source.m_nPriority &&
         const_cast<ResourceSource*>(this)->GetSourceType() > const_cast<ResourceSource&>(a_Source).GetSourceType()))
    {
        return TRUE;
    }
    if (m_nPriority == a_Source.m_nPriority &&
        const_cast<ResourceSource*>(this)->GetSourceType() == const_cast<ResourceSource&>(a_Source).GetSourceType() &&
        m_sName < a_Source.m_sName)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x004E6740
void ResourceSource::Unload()
{
    m_bRemoved = true;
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
                EC_LOG(EC::LogType_FW_ResMan, L"Resource [%ls] still referenced in removed source [%ls]", pResource->m_sName.c_str(), m_sName.c_str());
                m_Resources.GetPrev(position);
            }
            else
            {
                removePosition = position;
                m_Resources.GetPrev(position);
                m_Resources.Remove(removePosition);
                delete pResource;
            }
        }
    }
}

// PC 0x004E6880
Resource* ResourceSource::FindResource(const ECString& a_sName)
{
    Resource* pResource = NULL;
    if (!m_bRemoved && m_bInitialized && m_Resources.size() != 0)
    {
        pResource = m_Resources.Get(&a_sName);
        if (pResource != NULL && pResource->m_nSize == 0)
        {
            return NULL;
        }
    }
    return pResource;
}

// PC 0x004E6A90
bool ResourceSource::EnumerateResources(ECLinkedList<ECString>* a_pList, const ECString& a_sType, unsigned char a_nFlags, bool a_bSingleSource)
{
    ECLinkedList<ECString> lResources((ECString()));
    ECString sType;
    unsigned int nLength = a_sType.length();
    if (nLength > 0)
    {
        a_sType.LowerCase(sType);
        if (sType.c_str()[0] != L'.')
        {
            sType.Insert(L".", 0);
            nLength++;
        }
    }
    ResourceMap::Position position;
    m_Resources.GetHeadPosition(position);
    for (; position.m_bValid; m_Resources.GetNext(position))
    {
        Resource* pResource = m_Resources.GetValue(position);
        const ECString* pName = m_Resources.GetKey(position);
        if (pResource != NULL && !pResource->m_bUnavailable &&
            (a_nFlags == 0 || (a_nFlags == 1 && pResource->GetStatus() == Resource::RESOURCE_STATUS_LOADED)) &&
            (nLength == 0 || pResource->m_sName.ComparePostfix(sType, nLength) == true) &&
            !a_pList->Contains(*pName))
        {
            lResources.AddTail(*pName);
        }
    }
    a_pList->Append(lResources);
    return true;
}

// PC 0x004E6C50
ResourceSource::ResourceSource(const ECString& a_sName, int a_nPriority, bool a_bOverride)
    : m_sName(a_sName)
    , m_aResourceTypes(0)
    , m_nPriority(a_nPriority)
    , m_nReferences(1)
    , m_bRemoved(false)
    , m_bInitialized(false)
    , m_bOverride(a_bOverride)
    , m_CriticalSection(true, 0)
{
    m_CriticalSection.SetProfileCategory(11);
}

// PC 0x004E6D10
ResourceSource::~ResourceSource()
{
    ResourceManager* pManager = ResourceManager::GetInstance();
    ResourceMap::Position position;
    m_Resources.GetHeadPosition(position);
    while (position.m_bValid)
    {
        pManager->UnregisterResource(m_Resources.GetKey(position));
        delete m_Resources.GetValue(position);
        m_Resources.GetNext(position);
    }
    m_Resources.clear();
}

// PC 0x004E6EE0
ECString GetResourceExtension(const ECString& a_sName)
{
    int nPosition = a_sName.ReverseFind(L'.');
    if (nPosition != -1)
    {
        return a_sName.SubString(nPosition + 1, ECString::npos);
    }
    return ECString::s_sEmptyString;
}

// PC 0x004E6F30
ResourceCodec* GetResourceCodec(const ECString& a_sExtension)
{
    const ResourceCodecMap& codecs = s_ResourceCodecs;
    return codecs[a_sExtension];
}

// PC 0x004E6FC0
void RegisterResourceCodec(const ECString& a_sExtension, ResourceCodec* a_pCodec)
{
    if (s_ResourceCodecs.find(a_sExtension) != s_ResourceCodecs.end())
    {
        s_ResourceCodecs.Delete(a_sExtension);
    }
    if (a_pCodec != NULL)
    {
        s_ResourceCodecs.Insert(a_sExtension, a_pCodec);
    }
}

}

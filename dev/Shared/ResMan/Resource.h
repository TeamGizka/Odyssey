#ifndef RESOURCE_H
#define RESOURCE_H

#include "../BaseClasses/ECString.h"
#include "../Synchronization/CriticalSection.h"
#include "../Synchronization/Task.h"

class Resource;

namespace ECResMan
{
class ResourceSource;

class ResourceCodec
{
public:
    virtual ~ResourceCodec();
    virtual bool Decode(void* a_pData, unsigned int a_nSize, Resource* a_pResource, void** a_ppResult, unsigned int* a_pnResultSize) = 0;
    virtual void Release(void* a_pData, unsigned int a_nSize, Resource* a_pResource) = 0;
    virtual bool IsInPlace() = 0;
};

ECBase::ECString GetResourceExtension(const ECBase::ECString& a_sName);
ResourceCodec* GetResourceCodec(const ECBase::ECString& a_sExtension);
void RegisterResourceCodec(const ECBase::ECString& a_sExtension, ResourceCodec* a_pCodec);
}

class Resource
{
public:
    enum ResourceStatus
    {
        RESOURCE_STATUS_UNLOADED = 0,
        RESOURCE_STATUS_LOADING = 1,
        RESOURCE_STATUS_LOADED = 2,
        RESOURCE_STATUS_FAILED = 3
    };

    Resource();
    ~Resource();

    void AddReference();
    ECResMan::ReadRequest* GetReadRequest();
    void Decode();
    void DeleteReadRequest();
    int GetStatus();
    void Load(int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking);
    bool Unload();
    bool SetData(unsigned int a_nSize, unsigned int a_nStoredSize, void* a_pData);
    void RemoveReference();
    void SetExternalData(void* a_pData, unsigned int a_nSize);
    void* GetData();

    void SetName(const ECBase::ECString& a_sName)
    {
        m_sName = a_sName.LowerCase();
    }

    unsigned int GetSize() const
    {
        return m_nSize;
    }

    unsigned int GetStoredSize() const
    {
        return m_nStoredSize;
    }

    ECBase::ECString          m_sName;
    ECResMan::ResourceSource* m_pSource;
    void*                     m_pData;
    ECResMan::ReadRequest*    m_pReadRequest;
    unsigned int              m_nOffset;
    unsigned int              m_nStoredSize;
    unsigned int              m_nSize;
    int                       m_eStatus;
    unsigned short            m_nReferences;
    bool                      m_bUnavailable;
    bool                      m_bDataValid;
    bool                      m_bExternalData;
    bool                      m_bDecoded;
};

#endif // RESOURCE_H

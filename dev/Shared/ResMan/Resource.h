#ifndef RESOURCE_H
#define RESOURCE_H

#include "../BaseClasses/ECString.h"
#include "../Synchronization/CriticalSection.h"

class Resource;

namespace ECResMan
{
class ResourceSource;

class ReadRequest
{
public:
    enum ReadState
    {
        READ_STATE_IDLE = 0,
        READ_STATE_QUEUED = 1,
        READ_STATE_READING = 2,
        READ_STATE_COMPLETE = 3,
        READ_STATE_CANCELLED = 4,
        READ_STATE_FAILED = 5
    };

    ReadRequest(Resource* a_pResource);

    bool Unlock()
    {
        return m_CriticalSection.Unlock();
    }

    Resource*                       m_pResource;
    int                             m_eState;
    Multithreading::CriticalSection m_CriticalSection;
};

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
    void Load(int a_nPriority, int a_nFlags, bool a_bBlocking);
    bool Unload();
    bool SetData(unsigned int a_nSize, unsigned int a_nStoredSize, void* a_pData);
    void RemoveReference();
    void SetExternalData(void* a_pData, unsigned int a_nSize);
    void* GetData();
    void SetName(const ECBase::ECString& a_sName);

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

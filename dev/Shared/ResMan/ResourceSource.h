#ifndef RESOURCESOURCE_H
#define RESOURCESOURCE_H

#include "../BaseClasses/ECString.h"
#include "../BaseClasses/ECDynArray.h"
#include "../BaseClasses/ECLinkedList.h"
#include "../BaseClasses/ECHashMap.h"
#include "../Synchronization/CriticalSection.h"

namespace Multithreading
{
class Task;
}

#ifdef FindResource
#undef FindResource
#endif

class Resource;

namespace ECResMan
{

enum SourceType
{
    SOURCE_TYPE_DIRECTORY = 0,
    SOURCE_TYPE_DIRECTORY_TREE = 1,
    SOURCE_TYPE_RIM = 2,
    SOURCE_TYPE_ERF = 3
};

class ResourceSource
{
public:
    typedef ECBase::ECHashMap<const ECBase::ECString*, Resource*> ResourceMap;

    ResourceSource(const ECBase::ECString& a_sName, int a_nPriority, bool a_bOverride);
    virtual ~ResourceSource();

    virtual bool ReadResource(Resource* a_pResource, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking) = 0;
    virtual Resource* FindResource(const ECBase::ECString& a_sName);
    virtual bool Update(bool a_bForce, bool a_bFull) = 0;
    virtual bool AddResource(const ECBase::ECString& a_sName, unsigned int a_nSize) = 0;
    virtual bool EnumerateResources(ECBase::ECLinkedList<ECBase::ECString>* a_pList, const ECBase::ECString& a_sType, unsigned char a_nFlags, bool a_bSingleSource);
    virtual bool DecryptResource(void* a_pData, unsigned int a_nSize);
    virtual void Unload();
    virtual int GetSourceType() = 0;

    bool SetResourceData(Resource* a_pResource, unsigned int a_nSize, unsigned int a_nStoredSize, void* a_pData);
    bool Lock(bool a_bTry);
    bool Unlock();
    void AddReference();
    void RemoveReference();
    int GetReferenceCount();
    bool IsValid() const { return m_bInitialized; }
    BOOL operator<(const ResourceSource& a_Source) const;

    ECBase::ECString                                  m_sName;
    ResourceMap                                       m_Resources;
    ECBase::ECDynArray<ECBase::ECString>              m_aResourceTypes;
    unsigned int                                      m_nPriority;
    int                                               m_nReferences;
    bool                                              m_bRemoved;
    bool                                              m_bInitialized;
    bool                                              m_bOverride;
    Multithreading::CriticalSection                   m_CriticalSection;
};

}

#endif // RESOURCESOURCE_H

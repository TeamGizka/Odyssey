#ifndef RESOURCESOURCE_H
#define RESOURCESOURCE_H

#include "../BaseClasses/ECString.h"
#include "../BaseClasses/ECDynArray.h"
#include "../BaseClasses/ECLinkedList.h"
#include "../BaseClasses/ECHashMap.h"
#include "../Synchronization/CriticalSection.h"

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
    ResourceSource(const ECBase::ECString& a_sName, int a_nPriority, bool a_bOverride);
    virtual ~ResourceSource();

    virtual bool ReadResource(Resource* a_pResource) = 0;
    virtual Resource* FindResource(const ECBase::ECString& a_sName);
    virtual bool Update(bool a_bForce, bool a_bFull) = 0;
    virtual bool LoadResource(Resource* a_pResource, int a_nPriority) = 0;
    virtual bool EnumerateResources(ECBase::ECLinkedList<ECBase::ECString>* a_pList, const ECBase::ECString& a_sType, int a_nFlags, bool a_bSingleSource);
    virtual bool CanReadResource(Resource* a_pResource, int a_nPriority);
    virtual void Unload();
    virtual int GetSourceType() = 0;

    bool Lock(bool a_bTry);
    bool Unlock();
    void AddReference();
    void RemoveReference();
    int GetReferenceCount();
    bool operator<(const ResourceSource& a_Source) const;

    ECBase::ECString                                  m_sName;
    ECBase::ECHashMap<unsigned int, Resource*>        m_Resources;
    ECBase::ECDynArray<ECBase::ECString>              m_aResourceTypes;
    int                                               m_nPriority;
    int                                               m_nReferences;
    bool                                              m_bRemoved;
    bool                                              m_bInitialized;
    bool                                              m_bOverride;
    Multithreading::CriticalSection                   m_CriticalSection;
};

}

#endif // RESOURCESOURCE_H

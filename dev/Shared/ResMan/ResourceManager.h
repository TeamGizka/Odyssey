#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "../BaseClasses/ECString.h"
#include "../BaseClasses/ECDynArray.h"
#include "../BaseClasses/ECLinkedList.h"
#include "../BaseClasses/ECHashMap.h"
#include "../BaseClasses/ECMap.h"
#include "../Synchronization/CriticalSection.h"
#include "../Synchronization/Task.h"
#include "RIMSource.h"

extern "C" DWORD WINAPI GetCurrentThreadId(void);

class Resource;

namespace ECResMan
{
class ResourceSource;
class RIMSource;

typedef ResourceSource* (__stdcall *SourceCreator)(const ECBase::ECString& a_sName, int a_nPriority, const ECBase::ECDynArray<ECBase::ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride);
typedef void (__stdcall *SourceListener)(int a_nEvent, ResourceSource* a_pSource);

enum
{
    TASK_TYPE_RIM_LOAD = 5,
    TASK_TYPE_DELETE_SOURCE = 7
};

class RIMLoadTask : public Multithreading::Task
{
public:
    RIMLoadTask(RIMSource* a_pSource, Multithreading::Task* a_pTask, ReadRequest* a_pRequest);

    virtual int Execute(float a_fTimeSlice);

    RIMSource*            m_pSource;
    Multithreading::Task* m_pTask;
    ReadRequest*          m_pTaskRequest;
};

class DeleteSourceTask : public Multithreading::Task
{
public:
    DeleteSourceTask(ResourceSource* a_pSource);

    virtual int Execute(float a_fTimeSlice)
    {
        delete m_pSource;
        delete this;
        return TASK_RESULT_COMPLETE;
    }

    ResourceSource* m_pSource;
};

}

class ResourceManager
{
public:
    enum RIMStatus
    {
        RIM_STATUS_UNLOADED = 0,
        RIM_STATUS_LOADING = 1,
        RIM_STATUS_LOADED = 2,
        RIM_STATUS_REMOVED = 3
    };

    struct RIMEntry
    {
        RIMEntry()
            : m_bLoaded(false)
        {
        }

        RIMEntry(ECResMan::ResourceSource* a_pOwner, int a_nPriority, int a_nUserData)
            : m_pOwner(a_pOwner)
            , m_nPriority(a_nPriority)
            , m_eStatus(RIM_STATUS_UNLOADED)
            , m_nUserData(a_nUserData)
            , m_bLoaded(false)
        {
        }

        ECResMan::ResourceSource* m_pOwner;
        int                       m_nPriority;
        int                       m_eStatus;
        int                       m_nUserData;
        bool                      m_bLoaded;
    };

    typedef ECBase::ECLinkedList<ECResMan::ResourceSource*> SourceList;
    typedef ECBase::ECHashMap<ECBase::ECString, SourceList*> BucketMap;
    typedef ECBase::ECHashMap<ECBase::ECString, RIMEntry> RIMMap;

    ResourceManager();

    static ResourceManager* GetInstance();
    void ReleaseResource(Resource* a_pResource);
    void UnregisterResource(const ECBase::ECString* a_pName);
    void RegisterResource(const ECBase::ECString* a_pName);
    Resource* FindOverride(const ECBase::ECString& a_sName, const ECBase::ECString& a_sSourceName, int a_nPriority, int a_nFlags);
    static bool IsValidResourceName(const ECBase::ECString& a_sName, bool a_bSingleExtension);

    bool Lock(bool a_bTry);
    bool Unlock();

    bool EnumerateResources(ECBase::ECLinkedList<ECBase::ECString>* a_pList, const ECBase::ECString& a_sSource, const ECBase::ECString& a_sType, unsigned char a_nFlags = 0, const ECBase::ECString& a_sExclude = ECBase::ECString::s_sEmptyString);
    void NotifyListeners(int a_nEvent, ECResMan::ResourceSource* a_pSource);
    bool GetFullPath(ECBase::ECString& a_sName);
    void ReloadRIMs();
    ECResMan::ResourceSource* CreateResourceSource(const ECBase::ECString& a_sName, ECResMan::SourceType a_eType, int a_nPriority, bool a_bDetectChanges, bool a_bOverride);
    Resource* GetResource(const ECBase::ECString& a_sName, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking);
    bool ResourceExists(const ECBase::ECString& a_sName);
    int GetRIMStatus(const ECBase::ECString& a_sName);
    int GetRIMUserData(const ECBase::ECString& a_sName, bool a_bDefaultZero);
    void SetRIMStatus(const ECBase::ECString& a_sName, int a_eStatus);
    bool IsRIMRegistered(const ECBase::ECString& a_sName);
    void RemoveSourceFromBuckets(ECResMan::ResourceSource* a_pSource);
    bool Update(bool a_bSpread);
    void DiscardRIMs(ECResMan::ResourceSource* a_pOwner);
    bool RegisterSourceType(ECResMan::SourceType a_eType, ECResMan::SourceCreator a_pCreator);
    ECBase::ECDynArray<ECBase::ECString>* RefreshResources(const ECBase::ECDynArray<ECBase::ECString>& a_aSources);
    bool RemoveResourceSource(ECResMan::ResourceSource* a_pSource);
    bool RegisterRIM(ECResMan::ResourceSource* a_pOwner, const ECBase::ECString& a_sName, int a_nPriority, int a_nUserData);
    void AddSourceToBuckets(ECResMan::ResourceSource* a_pSource);
    bool AddResourceSource(const ECBase::ECString& a_sName, ECResMan::SourceType a_eType, int a_nPriority, const ECBase::ECDynArray<ECBase::ECString>* a_pExclusionList, ECResMan::ResourceSource** a_ppSource, bool a_bDetectChanges, bool a_bOverride);
    bool RemoveResourceSource(const ECBase::ECString& a_sName);
    bool CompleteRIMLoad(ECResMan::RIMSource* a_pSource, Multithreading::Task* a_pTask, ECResMan::ReadRequest* a_pRequest);
    bool UnloadRIM(const ECBase::ECString& a_sName);
    bool LoadRIM(const ECBase::ECString& a_sName, bool a_bAsync, Multithreading::Task* a_pTask, ECResMan::ReadRequest* a_pRequest, int a_nSourcePriority, unsigned int a_nMemoryPool, unsigned int a_nGPUMemoryPool);

    static unsigned long s_nMainThreadId;

    int                                                         m_nPauseCount;
    SourceList                                                  m_lSources;
    BucketMap                                                   m_Buckets;
    Multithreading::CriticalSection                             m_CriticalSection;
    ECBase::ECMap<ECResMan::SourceType, ECResMan::SourceCreator> m_SourceCreators;
    RIMMap                                                      m_RIMs;
    Multithreading::CriticalSection                             m_RIMCriticalSection;
    ECBase::ECDynArray<ECBase::ECString>*                       m_pRefreshedSources;
    Multithreading::CriticalSection                             m_RefreshCriticalSection;
    ECBase::ECDynArray<ECResMan::SourceListener>                m_aListeners;
};

#endif // RESOURCEMANAGER_H

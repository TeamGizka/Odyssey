#ifndef DIRECTORYSOURCE_H
#define DIRECTORYSOURCE_H

#include "ResourceSource.h"

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{

class DirectorySource : public ResourceSource
{
public:
    DirectorySource(const ECBase::ECString& a_sName, bool a_bRecursive, int a_nPriority, const ECBase::ECDynArray<ECBase::ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride);
    virtual ~DirectorySource();

    virtual bool ReadResource(Resource* a_pResource, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking);
    virtual Resource* FindResource(const ECBase::ECString& a_sName);
    virtual bool Update(bool a_bForce, bool a_bFull);
    virtual bool AddResource(const ECBase::ECString& a_sName, unsigned int a_nSize);
    virtual bool EnumerateResources(ECBase::ECLinkedList<ECBase::ECString>* a_pList, const ECBase::ECString& a_sType, unsigned char a_nFlags, bool a_bSingleSource);
    virtual int GetSourceType();
    virtual bool RemoveResource(const ECBase::ECString& a_sName);

    static ResourceSource* __stdcall Create(const ECBase::ECString& a_sName, int a_nPriority, const ECBase::ECDynArray<ECBase::ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride);
    static ResourceSource* __stdcall CreateTree(const ECBase::ECString& a_sName, int a_nPriority, const ECBase::ECDynArray<ECBase::ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride);

    void RemoveSubSources();
    bool AddDirectoryContents(const ECBase::ECDynArray<ECBase::ECString>* a_pExclusionList);
    void RebuildTable();
    void UpdateResources(unsigned int a_nSize);

    void*                                m_pDirectoryChanges;
    ECFileAccess::FileAccess*            m_pDirectoryMonitor;
    ECBase::ECDynArray<ECBase::ECString> m_aSubSources;
    ECBase::ECString                     m_sResolvedAliasCache;
    bool                                 m_bRecursive;
    bool                                 m_bAllowDynamicReload;
};

}

#endif // DIRECTORYSOURCE_H

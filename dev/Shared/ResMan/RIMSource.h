#ifndef RIMSOURCE_H
#define RIMSOURCE_H

#include "ResourceSource.h"
#include "../Synchronization/Task.h"

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{

class RIMSource;

class ErfSource : public ResourceSource
{
public:
    bool Initialize();

    ECFileAccess::FileAccess*             m_pFile;
    void*                             m_pKeyTable;
    unsigned int                      m_nKeyCount;
    unsigned int                      m_nVersion;
    unsigned int                      m_nBuildYear;
    unsigned int                      m_nBuildDay;
    unsigned int                      m_nDescription;
    void*                             m_pResourceTable;
    unsigned int                      m_nResourceCount;
    void*                             m_pFileData;
    unsigned int                      m_nFileSize;
    ECBase::ECDynArray<unsigned int>  m_aPendingReads;
    unsigned int                      m_nDataOffset;
    unsigned int                      m_nDataSize;
};

typedef void (__stdcall *RIMLoadCallback)(void* a_pUserData, RIMSource* a_pSource);

class RIMSource : public ErfSource, public Multithreading::Task
{
public:
    static bool IsGPURIM(const ECBase::ECString& a_sName);
    static void GetGPURIMName(ECBase::ECString& a_sName);

    unsigned int GetResourceCount();
    ECBase::ECString GetRIMName();
    void SetLoading(bool a_bLoading);
    bool ReadTableOfContents(bool a_bAsync, int a_nPriority, int a_nFlags);
    void FinishLoad();
    void Reload();

    ECBase::ECString  m_sRIMName;
    unsigned int      m_nRIMOffset;
    unsigned int      m_nRIMSize;
    bool              m_bLoading;
    void*             m_pReadBuffer;
    RIMLoadCallback   m_pfnLoadCallback;
    void*             m_pLoadCallbackData;
};

class DirectorySource : public ResourceSource
{
public:
    void Refresh();
};

}

#endif // RIMSOURCE_H

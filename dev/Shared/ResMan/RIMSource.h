#ifndef RIMSOURCE_H
#define RIMSOURCE_H

#include "ErfSource.h"
#include "../Synchronization/Task.h"

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{

class RIMSource;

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

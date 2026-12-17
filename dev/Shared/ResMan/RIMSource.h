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

class ReadRequest;

class RIMSource : public ErfSource, public Multithreading::Task
{
public:
    enum LoadPhase
    {
        LOAD_PHASE_READ = 0,
        LOAD_PHASE_PROCESS = 1,
        LOAD_PHASE_COMPLETE = 2,
        LOAD_PHASE_FAILED = 3
    };

    RIMSource(const ECBase::ECString& a_sName, int a_nPriority, bool a_bOverride);
    virtual ~RIMSource();

    virtual bool ReadResource(Resource* a_pResource, int a_nPriority, int a_nFlags, bool a_bBlocking);
    virtual bool AddResource(const ECBase::ECString& a_sName, unsigned int a_nSize)
    {
        return false;
    }
    virtual bool DecryptResource(void* a_pData, unsigned int a_nSize)
    {
        return true;
    }
    virtual void Unload();
    virtual int GetSourceType()
    {
        return SOURCE_TYPE_RIM;
    }
    virtual bool IsDynamic()
    {
        return false;
    }
    virtual bool ContainsResource(Resource* a_pResource)
    {
        return false;
    }

    virtual int Execute(float a_fTimeSlice);

    static bool IsGPURIM(const ECBase::ECString& a_sName);
    static void GetGPURIMName(ECBase::ECString& a_sName);
    static ResourceSource* __stdcall Create(const ECBase::ECString& a_sName, int a_nPriority, bool a_bOverride, bool a_bParam1, bool a_bParam2);

    unsigned int GetResourceCount();
    ECBase::ECString GetRIMName();
    bool DecompressData();
    bool ReadTableOfContents(bool a_bBackground, Multithreading::Task* a_pTask, ReadRequest* a_pRequest);
    void SetLoadPhase(int a_eLoadPhase);
    int GetLoadPhase();
    void SetRIMStatus(int a_eStatus);
    void FinishLoad();
    void EndLoad();
    bool BeginRead(int* a_peStatus);
    bool CompleteLoad();
    bool ReadData();
    void Reload();
    bool LinkResources();

    void*                   m_pData;
    void*                   m_pCompressedData;
    ECBase::ECString*       m_pResourceNames;
    Multithreading::Task*   m_pTask;
    ReadRequest*            m_pTaskRequest;
    int                     m_eLoadPhase;
    unsigned int            m_nDataOffset;
    unsigned int            m_nCompressedSize;
    unsigned int            m_nUncompressedSize;
    unsigned short          m_nRIMFlags;
    bool                    m_bAsync;
    bool                    m_bReading;
    bool                    m_bOwnsRequest;
    bool                    m_bReportStatus;
    unsigned int            m_nMemoryPool;
    unsigned int            m_nGPUMemoryPool;
};

class DirectorySource : public ResourceSource
{
public:
    void Refresh();
};

}

#endif // RIMSOURCE_H

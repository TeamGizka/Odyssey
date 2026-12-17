#ifndef FILEACCESSTHREAD_H
#define FILEACCESSTHREAD_H

#include "../Synchronization/Task.h"
#include "../BaseClasses/ECString.h"
#include "../BaseClasses/FileAccess.h"

namespace ECResMan
{

bool DecompressBuffer(const void* a_pSource, unsigned int a_nSourceSize, void* a_pDestination, unsigned int* a_pnDestinationSize);

class ReadRequestTask : public Multithreading::Task
{
public:
    ReadRequestTask();
    virtual ~ReadRequestTask();

    virtual int Execute(float a_fTimeSlice);

    void Initialize(ECFileAccess::FileAccess* a_pFile, int a_nPriority, ECFileAccess::AccessPattern a_eAccessPattern, Multithreading::Task* a_pCompletionTask, unsigned int a_nMemoryPool, unsigned int a_nAffinity);
    void Initialize(const ECBase::ECString& a_sFileName, int a_nPriority, ECFileAccess::AccessPattern a_eAccessPattern, Multithreading::Task* a_pCompletionTask, unsigned int a_nMemoryPool, unsigned int a_nAffinity);

    static ReadRequestTask* Create(ECFileAccess::FileAccess* a_pFile, int a_nPriority, ECFileAccess::AccessPattern a_eAccessPattern, Multithreading::Task* a_pCompletionTask);
    static ReadRequestTask* Create(const ECBase::ECString& a_sFileName, int a_nPriority, ECFileAccess::AccessPattern a_eAccessPattern, Multithreading::Task* a_pCompletionTask);

    ECFileAccess::FileAccess*   m_pFile;
    ECBase::ECString            m_sFileName;
    Multithreading::Task*       m_pCompletionTask;
    unsigned int                m_nRequestMemoryPool;
    unsigned int                m_nRequestAffinity;
    ECFileAccess::AccessPattern m_eAccessPattern;
};

}

#endif // FILEACCESSTHREAD_H

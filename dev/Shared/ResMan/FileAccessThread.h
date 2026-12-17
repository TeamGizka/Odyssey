#ifndef FILEACCESSTHREAD_H
#define FILEACCESSTHREAD_H

#include "../Synchronization/Task.h"
#include "../BaseClasses/ECString.h"

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{

bool DecompressBuffer(const void* a_pSource, unsigned int a_nSourceSize, void* a_pDestination, unsigned int* a_pnDestinationSize);

class ReadRequestTask : public Multithreading::Task
{
public:
    static ReadRequestTask* Create(ECFileAccess::FileAccess* a_pFile, int a_nPriority, int a_nRequestType, int a_nFlags);
    static ReadRequestTask* Create(const ECBase::ECString& a_sFileName, int a_nPriority, int a_nRequestType, int a_nFlags);

    virtual ~ReadRequestTask();
    virtual int Execute(float a_fTimeSlice);
};

}

#endif // FILEACCESSTHREAD_H

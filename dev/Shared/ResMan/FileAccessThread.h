#ifndef FILEACCESSTHREAD_H
#define FILEACCESSTHREAD_H

#include "../Synchronization/Task.h"

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{

class ReadRequestTask : public Multithreading::Task
{
public:
    static ReadRequestTask* Create(ECFileAccess::FileAccess* a_pFile, int a_nPriority, int a_nRequestType, int a_nFlags);

    virtual ~ReadRequestTask();
    virtual int Execute(float a_fTimeSlice);
};

}

#endif // FILEACCESSTHREAD_H

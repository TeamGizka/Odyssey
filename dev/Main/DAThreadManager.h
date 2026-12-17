#ifndef DATHREADMANAGER_H
#define DATHREADMANAGER_H

#include "../Shared/Synchronization/ThreadManager.h"

namespace Eclipse
{

class DAThreadManager : public Multithreading::ThreadManager
{
public:
    DAThreadManager();
    virtual ~DAThreadManager();
    virtual void CreateThreads(bool a_bSingleThreaded);
    virtual bool IsMultithreaded()
    {
        return m_bMultithreaded;
    }

    static void CreateInstance();

protected:
    bool m_bMultithreaded;
};

}

#endif // DATHREADMANAGER_H

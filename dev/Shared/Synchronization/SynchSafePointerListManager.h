#ifndef SYNCHSAFEPOINTERLISTMANAGER_H
#define SYNCHSAFEPOINTERLISTMANAGER_H

#include <vector>
#include "CriticalSection.h"

namespace Multithreading
{

class SynchSafePointerListBase
{
public:
    virtual ~SynchSafePointerListBase();
    virtual bool CanDestroy();
};

class SynchSafePointerListManager
{
public:
    SynchSafePointerListManager();
    ~SynchSafePointerListManager();

    static SynchSafePointerListManager& GetInstance();

    void Flush(bool a_bBlock);
    void RequestDestroy(SynchSafePointerListBase* a_pList);
    void CancelDestroy(SynchSafePointerListBase* a_pList);

private:
    std::vector<SynchSafePointerListBase*> m_aPendingDestroy;
    CriticalSection                        m_FlushCriticalSection;
    CriticalSection                        m_PendingCriticalSection;
    bool                                   m_bShutdown;
};

}

#endif // SYNCHSAFEPOINTERLISTMANAGER_H

#include <algorithm>
#include "SynchSafePointerListManager.h"
#include "SingleLock.h"
#include "../Utilities.h"

namespace Multithreading
{

// PC 0x004CAA00
bool IsStillReferenced(SynchSafePointerListBase* a_pList)
{
    if (a_pList != NULL && !a_pList->CanDestroy())
    {
        return true;
    }
    return false;
}

// PC 0x004CAAE0
void SynchSafePointerListManager::CancelDestroy(SynchSafePointerListBase* a_pList)
{
    if (m_bShutdown != true)
    {
        SingleLock lock(&m_PendingCriticalSection, false);
        lock.Lock(INFINITE);
        unsigned int i;
        for (i = 0; i < m_aPendingDestroy.size(); i++)
        {
            if (m_aPendingDestroy[i] == a_pList)
            {
                break;
            }
        }
        if (i < m_aPendingDestroy.size())
        {
            m_aPendingDestroy.erase(m_aPendingDestroy.begin() + i, m_aPendingDestroy.begin() + i + 1);
        }
        lock.Unlock();
    }
}

// PC 0x004CAC60
SynchSafePointerListManager::~SynchSafePointerListManager()
{
    while (!m_aPendingDestroy.empty())
    {
        delete m_aPendingDestroy.back();
        m_aPendingDestroy.pop_back();
    }
}

// PC 0x004CADD0
void SynchSafePointerListManager::Flush(bool a_bBlock)
{
    SingleLock lock(&m_FlushCriticalSection, false);
    if (a_bBlock)
    {
        lock.Lock(INFINITE);
    }
    else if (!lock.Lock(0))
    {
        return;
    }
    unsigned __int64 nStartTime = Utilities::GetTimeStamp();
    m_aPendingDestroy.erase(std::remove_if(m_aPendingDestroy.begin(), m_aPendingDestroy.end(), IsStillReferenced), m_aPendingDestroy.end());
    while (!m_aPendingDestroy.empty())
    {
        SynchSafePointerListBase* pList = m_aPendingDestroy.back();
        m_aPendingDestroy.pop_back();
        if (pList != NULL && pList->CanDestroy())
        {
            delete pList;
        }
        if (!a_bBlock && Utilities::GetTimeStamp() - nStartTime > 1000)
        {
            break;
        }
    }
}

// PC 0x004CAF60
SynchSafePointerListManager::SynchSafePointerListManager()
    : m_FlushCriticalSection(true, 3)
    , m_PendingCriticalSection(true, 3)
{
    m_bShutdown = false;
}

// PC 0x004CAFD0
SynchSafePointerListManager& SynchSafePointerListManager::GetInstance()
{
    static SynchSafePointerListManager s_Instance;
    return s_Instance;
}

// PC 0x004CB040
void SynchSafePointerListManager::RequestDestroy(SynchSafePointerListBase* a_pList)
{
    if (m_bShutdown == true)
    {
        if (a_pList != NULL)
        {
            delete a_pList;
        }
    }
    else
    {
        unsigned int i = 0;
        SingleLock lock(&m_PendingCriticalSection, false);
        lock.Lock(INFINITE);
        unsigned int nCount = m_aPendingDestroy.size();
        bool bFound = false;
        while (!bFound && i < nCount)
        {
            if (m_aPendingDestroy[i++] == a_pList)
            {
                bFound = true;
            }
        }
        if (!bFound)
        {
            m_aPendingDestroy.push_back(a_pList);
        }
        lock.Unlock();
    }
}

}

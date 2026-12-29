///////////////////////////////////////////////////////////////////////////////
//  cstatuslist.cpp
//
//  The statuses of an object, and the statuses that run out after a time.
///////////////////////////////////////////////////////////////////////////////

#include "../Math3D/math3d.h"
#include "cstatuslist.h"
#include "cappbase.h"
#include "worldtimer.h"
#include "cfloatymanager.h"

CStatus::CStatus(CStatus& cStatus)
{
    m_nStatus = cStatus.m_nStatus;
    m_nFloatyElement = cStatus.m_nFloatyElement;
    m_nFlag = cStatus.m_nFlag;
}

// PC 0x0058B910
BOOL CStatusList::HasStatus(unsigned short nStatus)
{
    return FindStatus(nStatus) != -1;
}

// PC 0x0058B5C0
int CStatusList::FindStatus(unsigned short nStatus)
{
    int nIndex = -1;
    for (int i = 0; i < m_lStatuses.num; i++)
    {
        if (m_lStatuses[i]->m_nStatus == nStatus)
        {
            nIndex = i;
            break;
        }
    }
    return nIndex;
}

// PC 0x0058B930
BOOL CStatusList::HasStatus(unsigned short nStatus, unsigned long nFlag)
{
    return FindStatus(nStatus, nFlag) != -1;
}

// PC 0x0058B630
int CStatusList::FindStatus(unsigned short nStatus, unsigned long nFlag)
{
    int nIndex = -1;
    for (int i = 0; i < m_lStatuses.num; i++)
    {
        if (m_lStatuses[i]->m_nStatus == nStatus && m_lStatuses[i]->m_nFlag == nFlag)
        {
            nIndex = i;
            break;
        }
    }
    return nIndex;
}

// PC 0x0058B6D0
CStatus* CStatusList::GetStatus(unsigned short nStatus)
{
    CStatus* pStatus = NULL;
    int nIndex = FindStatus(nStatus);
    if (nIndex != -1)
    {
        pStatus = m_lStatuses[nIndex];
    }
    return pStatus;
}

CStatus* CStatusList::GetStatusByIndex(int nIndex)
{
    CStatus* pStatus = NULL;
    if (nIndex < m_lStatuses.num)
    {
        pStatus = m_lStatuses[nIndex];
    }
    return pStatus;
}

// PC 0x0058B950
void CStatusList::AddStatus(unsigned short nStatus, unsigned long nFloatyElement, unsigned long nFlag, BOOL bUnique)
{
    AddStatus(new CStatus(nStatus, nFloatyElement, nFlag), bUnique);
}

// PC 0x0058B9D0
void CStatusList::RemoveStatus(unsigned short nStatus, BOOL bNotify, BOOL bAll)
{
    int nIndex = FindStatus(nStatus);
    if (bAll)
    {
        while (nIndex != -1)
        {
            ClearStatus(nIndex, FALSE);
            nIndex = FindStatus(nStatus);
        }
    }
    else if (nIndex != -1)
    {
        ClearStatus(nIndex, bNotify);
    }
}

// PC 0x0058BA60
void CStatusList::RemoveStatus(unsigned short nStatus, unsigned long nFlag, BOOL bNotify, BOOL bAll)
{
    int nIndex = FindStatus(nStatus, nFlag);
    if (bAll)
    {
        while (nIndex != -1)
        {
            ClearStatus(nIndex, FALSE);
            nIndex = FindStatus(nStatus, nFlag);
        }
    }
    else if (nIndex != -1)
    {
        ClearStatus(nIndex, bNotify);
    }
}

// PC 0x0058B720
void CStatusList::ClearStatus(int nIndex, BOOL bNotify)
{
    if (nIndex < m_lStatuses.num)
    {
        if (bNotify)
        {
            NotifyFloatyManager(m_lStatuses[nIndex]);
        }
        delete m_lStatuses[nIndex];
        m_lStatuses.DelIndex(nIndex);
    }
}

// PC 0x0058B7A0
void CStatusList::ClearAllStatuses(BOOL bNotify)
{
    for (int i = m_lStatuses.num - 1; i >= 0; i--)
    {
        ClearStatus(i, bNotify);
    }
}

CDurationStatus::CDurationStatus(unsigned short nStatus, float fDuration, unsigned long nFloatyElement, unsigned long nFlag)
{
    m_nStatus = nStatus;
    m_fDuration = fDuration;
    m_nFloatyElement = nFloatyElement;
    m_nFlag = nFlag;
    ResolveExpiry();
}

// PC 0x0058B4C0
void CStatusList::NotifyFloatyManager(CStatus* pStatus)
{
    CFloatyManager cFloatyManager;
    cFloatyManager.KillElementManaged(pStatus->m_nFloatyElement, CObjectId::INVALID_OID);
}

// PC 0x0058B520
void CDurationStatus::ResolveExpiry()
{
    CWorldTimer* pTimer = g_pAppBase->GetGameTimer();
    if (pTimer != NULL)
    {
        unsigned long nCalendarDay = 0;
        unsigned long nTimeOfDay = 0;
        pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        unsigned long nDurationDay;
        {
            float fDuration = m_fDuration;
            nDurationDay = pTimer->GetCalendarDayFromSeconds(fDuration);
        }
        unsigned long nDurationTime;
        {
            float fDuration = m_fDuration;
            nDurationTime = pTimer->GetTimeOfDayFromSeconds(fDuration);
        }
        unsigned long nExpiryDay = 0;
        unsigned long nExpiryTime = 0;
        pTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nDurationDay, nDurationTime, &nExpiryDay, &nExpiryTime);
        m_nExpiryCalendarDay = nExpiryDay;
        m_nExpiryTimeOfDay = nExpiryTime;
    }
}

// PC 0x0058BAF0
void CDurationStatusList::AddStatus(unsigned short nStatus, float fDuration, unsigned long nFloatyElement, unsigned long nFlag, BOOL bUnique)
{
    AddStatus(new CDurationStatus(nStatus, fDuration, nFloatyElement, nFlag), bUnique);
}

// PC 0x0058B7D0
void CDurationStatusList::Update()
{
    CWorldTimer* pTimer = g_pAppBase->GetGameTimer();
    if (pTimer != NULL)
    {
        unsigned long nCalendarDay = 0;
        unsigned long nTimeOfDay = 0;
        pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        for (int i = 0; i < m_lStatuses.num; i++)
        {
            CDurationStatus* pStatus = (CDurationStatus*)GetStatusByIndex(i);
            unsigned long nExpiryCalendarDay = pStatus->m_nExpiryCalendarDay;
            unsigned long nExpiryTimeOfDay = pStatus->m_nExpiryTimeOfDay;
            if (pTimer->CompareWorldTimes(nCalendarDay, nTimeOfDay, nExpiryCalendarDay, nExpiryTimeOfDay) == 1)
            {
                ClearStatus(i, FALSE);
            }
        }
    }
}

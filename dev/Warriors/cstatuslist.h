#ifndef _CSTATUSLIST_H_
#define _CSTATUSLIST_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CStatus
//
//  One status of an object: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

#define STATUS_KNOCKED_DOWN     8
#define STATUS_STUNNED          9
#define STATUS_DRUNK            36
#define STATUS_NO_SLAM_EFFECT   89

class CStatus
{
public:
    unsigned short m_nStatus;               // +0
    unsigned long m_nReason;                // +4
    int m_nFlag;                            // +8
};

///////////////////////////////////////////////////////////////////////////////
//  CStatusList
//
//  The statuses of an object (12 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStatusList
{
public:
    CStatus* FindStatus(unsigned short nStatus);
    CStatus* FindStatus(unsigned short nStatus, unsigned long nReason);
    CStatus* GetStatus(unsigned short nStatus);
    CStatus* GetStatusByIndex(int nIndex);
    void ClearStatus(int nIndex, int bNotify);
    void ClearAllStatuses(int bNotify);
    int AddStatus(CStatus* pStatus, int bNotify);
    int AddStatus(unsigned short nStatus, unsigned long nReason, unsigned long nFlag, int bNotify);
    BOOL HasStatus(unsigned short nStatus);
    BOOL HasStatus(unsigned short nStatus, unsigned long nReason);
    int RemoveStatus(unsigned short nStatus, int bAll, int bNotify);
    int RemoveStatus(unsigned short nStatus, unsigned long nReason, int bAll, int bNotify);
    void NotifyFloatyManager(CStatus* pStatus);

    CExoArrayList<CStatus*> m_lStatuses;    // +0
};

#endif

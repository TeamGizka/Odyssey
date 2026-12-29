#ifndef _CSTATUSLIST_H_
#define _CSTATUSLIST_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CStatus
//
//  One status of an object: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

#define STATUS_HEALING          5
#define TLK_STRREF_HEALING      21010
#define STATUS_DAMAGE_REACTION  6
#define STATUS_DAMAGE_REACTION_LARGE 7
#define STATUS_KNOCKED_DOWN     8
#define STATUS_STUNNED          9
#define STATUS_BLOCKING         17
#define STATUS_FOCUS_MODE       18
#define STATUS_CHARGING         22
#define STATUS_CHI_MODE         23
#define STATUS_NO_PAIN_SOUND    39
#define STATUS_CHI_LOCKED       46
#define STATUS_STAY_TRANSFORMED 49
#define STATUS_HENCHMAN_SUPPORT     53
#define STATUS_STYLE_LOCKED     54
#define STATUS_NO_COLLISION     55
#define STATUS_KNOCKED_BACK     24
#define STATUS_NO_PLAYER_MOVE   40
#define STATUS_NO_POSITION_CHECK 41
#define STATUS_SILENT           56
#define STATUS_SCRIPTED_MOVE_HOLD 44
#define STATUS_NO_COMBAT_WALK   45
#define STATUS_REFLEXIVE_MOVE   51
#define STATUS_ALIGNMENT_CHANGED 80
#define STATUS_ALIGNMENT_LOWERED 82
#define STATUS_ALIGNMENT_RAISED 83
#define STATUS_TEMPORARY_STYLE_EXPIRED 87
#define STATUS_DRUNK            36
#define STATUS_DO_NOT_ENTER_COMBAT_AREAS 88
#define STATUS_NO_SLAM_EFFECT   89
#define STATUS_HARMONIC_COMBO   90
#define STATUS_DAMAGE_BONUS     91
#define STATUS_NO_EVADE         92
#define STATUS_TRANSFORMED      72
#define STATUS_TRANSFORMATION_PENDING 74
#define STATUS_TIME_STOPPED     73
#define STATUS_COMBAT_HOLD      97
#define STATUS_FORWARD_RUN      93
#define STATUS_DEATH_EFFECT     95
#define STATUS_NO_REACTION_ANIMATIONS 94
#define STATUS_TRANSFORMING     42
#define STATUS_NO_TRANSFORMATION 29
#define STATUS_STUNT_MODEL_LOADED 16
#define STATUS_HELPLESS         1
#define STATUS_EFFECT_OVER_TIME 26
#define STATUS_DAMAGE_ARMOR     35
#define STATUS_VIRAL            43
#define STATUS_UNBLOCKABLE      61
#define STATUS_NO_WEAPON_DRAIN  76
#define STATUS_TRANSFORMATION_DONE 84
#define STATUS_STAT_BATTERY     32
#define STATUS_STAT_BATTERY_PROJECTILE 65
#define STATUS_ATTACK_OPENING   75
#define STATUS_EVADING          47
#define STATUS_EVASION          27
#define STATUS_POISON_HEALTH    11
#define STATUS_POISON_CHI       12
#define STATUS_POISON_FOCUS     13
#define STATUS_POISONED         25
#define STATUS_POISON_HELPLESS  58
#define STATUS_TRANSFORM_START  31
#define STATUS_TRANSFORMATION   67
#define STATUS_STAT_SHIELD      69
#define STATUS_STEALTHED        68
#define STATUS_TRANSFORMATION_DEPLETED 96

// Why a transformation ran out (the flag of STATUS_TRANSFORMATION_DEPLETED)
#define TRANSFORMATION_DEPLETED_CHI     1
#define TRANSFORMATION_DEPLETED_FOCUS   2

class CStatus
{
public:
    CStatus() {}
    CStatus(unsigned short nStatus, unsigned long nFloatyElement, unsigned long nFlag)
    {
        m_nStatus = nStatus;
        m_nFloatyElement = nFloatyElement;
        m_nFlag = nFlag;
    }
    CStatus(CStatus& cStatus);

    unsigned short m_nStatus;               // +0
    unsigned long m_nFloatyElement;         // +4
    unsigned long m_nFlag;                  // +8
};

class CDurationStatus : public CStatus
{
public:
    CDurationStatus(unsigned short nStatus, float fDuration, unsigned long nFloatyElement, unsigned long nFlag)
    {
        m_nStatus = nStatus;
        m_fDuration = fDuration;
        m_nFloatyElement = nFloatyElement;
        m_nFlag = nFlag;
        ResolveExpiry();
    }

    void ResolveExpiry();

    float m_fDuration;                      // +12, seconds
    unsigned long m_nExpiryCalendarDay;     // +16
    unsigned long m_nExpiryTimeOfDay;       // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CStatusList
//  The statuses of an object (12 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStatusList
{
public:
    int FindStatus(unsigned short nStatus);
    int FindStatus(unsigned short nStatus, unsigned long nFlag);
    CStatus* GetStatus(unsigned short nStatus);
    CStatus* GetStatusByIndex(int nIndex)
    {
        CStatus* pStatus = NULL;
        if (nIndex < m_lStatuses.num)
        {
            pStatus = m_lStatuses[nIndex];
        }
        return pStatus;
    }
    void ClearStatus(int nIndex, BOOL bNotify);
    void ClearAllStatuses(BOOL bNotify);
    void AddStatus(CStatus* pStatus, BOOL bUnique)
    {
        unsigned short nStatus = pStatus->m_nStatus;
        if (!bUnique || (bUnique & (FindStatus(nStatus) == -1)))
        {
            m_lStatuses.Add(pStatus);
        }
        else
        {
            delete pStatus;
        }
    }
    void AddStatus(unsigned short nStatus, unsigned long nFloatyElement, unsigned long nFlag, BOOL bUnique);
    BOOL HasStatus(unsigned short nStatus);
    BOOL HasStatus(unsigned short nStatus, unsigned long nFlag);
    void RemoveStatus(unsigned short nStatus, BOOL bNotify, BOOL bAll);
    void RemoveStatus(unsigned short nStatus, unsigned long nFlag, BOOL bNotify, BOOL bAll);
    void NotifyFloatyManager(CStatus* pStatus);

    CExoArrayList<CStatus*> m_lStatuses;    // +0
};

class CDurationStatusList : public CStatusList
{
public:
    void Update();
    void AddStatus(CDurationStatus* pStatus, BOOL bUnique)
    {
        unsigned short nStatus = pStatus->m_nStatus;
        if (!bUnique || (bUnique & (FindStatus(nStatus) == -1)))
        {
            m_lStatuses.Add(pStatus);
        }
    }
    void AddStatus(unsigned short nStatus, float fDuration, unsigned long nFloatyElement, unsigned long nFlag, BOOL bUnique);
};

#endif

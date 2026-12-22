#ifndef MAPLOCATION_H
#define MAPLOCATION_H

#include "cgameobject.h"
#include "../SmartData/SmartObject.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/TlkString.h"

enum MapLocationState
{
    MAP_LOCATION_STATE_ACTIVE = 2
};

class MapLocation : public CGameObject, public SmartData::SmartObject
{
public:
    virtual ~MapLocation();
    virtual MapLocation* AsMapLocation() { return this; }
    virtual void SaveDataToGFF(MutableGFFStructInstance& gff);

    void SetName(const TlkString& sName)
    {
        m_attrName.Get() = sName;
        m_attrName.Notify();
    }

    void SetState(int nState, bool bSuppressActiveFlash)
    {
        if (!m_bActivated && m_attrState.GetValue() != MAP_LOCATION_STATE_ACTIVE && nState == MAP_LOCATION_STATE_ACTIVE)
        {
            m_bActivated = true;
            if (!bSuppressActiveFlash)
            {
                m_attrRecentlyActivated = true;
            }
        }
        if (nState != m_attrState.GetValue())
        {
            m_attrLastState = m_attrState;
            m_attrState = nState;
        }
    }

    unsigned char m_aLocationState[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrType;
    int m_nTerrainType;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrState;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrLastState;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrX;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrY;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrName;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrTooltip;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrTag;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrAreaTag;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrWaypointOverride;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRecentlyActivated;
    bool m_bActivated;
    unsigned char m_aLocationTail[7];
};

#endif // MAPLOCATION_H

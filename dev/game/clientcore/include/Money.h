#ifndef MONEY_H
#define MONEY_H

#include "../SmartData/SmartObject.h"
#include "DirtyFlaggable.h"

class MutableGFFStructInstance;

class Money : public SmartData::SmartObject, public DirtyFlaggable
{
public:
    virtual ~Money();
    virtual void SaveDataToGFF(MutableGFFStructInstance& a_GFF);
    virtual void SaveEmptyDataToGFF(MutableGFFStructInstance& a_GFF);
    virtual void LoadDataFromGFF(MutableGFFStructInstance& a_GFF);

    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrGold;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrSilver;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCopper;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrTotal;
    unsigned char m_aMoneyData[4];
};

#endif // MONEY_H

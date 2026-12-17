#ifndef STORE_H
#define STORE_H

#include "cobject.h"
#include "Inventory.h"

class Store : public CCObject, public ItemPossessor
{
public:
    SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrInventory;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMarkUp;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMarkDown;
    int           m_nStoreGold;
    int           m_nMaxBuyPrice;
    unsigned char m_aStoreState[36];
};

#endif // STORE_H

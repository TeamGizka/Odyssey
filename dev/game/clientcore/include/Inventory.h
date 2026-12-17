#ifndef INVENTORY_H
#define INVENTORY_H

#include "../SmartData/Attribute.h"
#include "../Shared/BaseClasses/ECDynArray.h"

class CCItem;
class MutableGFFStructInstance;

class ItemPossessor
{
public:
    ItemPossessor();
    virtual ~ItemPossessor();
    virtual unsigned int GetPossessorId() const = 0;
    virtual bool CanAddItem(CCItem* a_pItem) const;
    virtual bool CanRemoveItem(CCItem* a_pItem) const;
    virtual void OnItemAddFailed(const bool& a_bFull) {}
    virtual bool IsPossessorValid() const = 0;
    virtual void OnInventoryChanged() = 0;
    virtual void OnItemAdded(CCItem* a_pItem);
    virtual void OnItemRemoved(CCItem* a_pItem);
    void NotifyItemAdded(CCItem* a_pItem);
    void NotifyItemRemoved(CCItem* a_pItem);
};

enum
{
    INVENTORY_FLAG_NO_PLAYER_NOTIFY = 0x02,
    INVENTORY_FLAG_NO_ALERT = 0x04,
    INVENTORY_FLAG_NOT_NEW = 0x40
};

extern unsigned int g_nInventoryFlags;

class Backpack
{
public:
    unsigned int GetItemCount() const;
    unsigned int GetUsedSlotCount() const;

    unsigned char m_aBackpackHeader[24];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrSize;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMaxSize;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrOwner;
};

class Inventory
{
public:
    Inventory(unsigned int a_nOwnerId, int a_nBackpackSize, int a_nEquipSlots);
    virtual ~Inventory();
    virtual void LoadFromGFF(MutableGFFStructInstance& a_GFF);

    void SaveToGFF(MutableGFFStructInstance& a_GFF);
    void SetOwnerId(unsigned int a_nOwnerId);

    unsigned char m_aInventoryHeader[4];
    SmartData::Attribute<Backpack*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrBackpack;
};

#endif // INVENTORY_H

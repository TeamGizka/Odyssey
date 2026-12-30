#ifndef INVENTORY_H
#define INVENTORY_H

#include "../SmartData/Attribute.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Math/Vector.h"
#include "cgameobject.h"
#include "DirtyFlaggable.h"
#include "Money.h"

class CCItem;
class Inventory;
class ItemLocationResult;
class MutableGFFStructInstance;
class GFFStructDefinitionEntry;
class MutableGFF;


class ItemPossessor
{
public:
    ItemPossessor();
    virtual ~ItemPossessor();
    virtual CCItem* FindItemWithTag(const ECBase::ECString& a_sTag) = 0;
    virtual ItemLocationResult RemoveItemsByTag(const ECBase::ECString& a_sTag, int a_nCount);
    virtual unsigned int CountItemsByTag(const ECBase::ECString& a_sTag);
    virtual void OnItemAddFailed(const bool& a_bFull) {}
    virtual unsigned int GetPossessorId() const = 0;
    virtual Inventory* GetInventory() = 0;
    virtual void OnItemAdded(CCItem* a_pItem);
    virtual void OnItemRemoved(CCItem* a_pItem);
    void NotifyItemAdded(CCItem* a_pItem);
    void NotifyItemRemoved(CCItem* a_pItem);
};

enum
{
    INVENTORY_FLAG_NO_PLAYER_NOTIFY = 0x02,
    INVENTORY_FLAG_NO_ALERT = 0x04,
    INVENTORY_FLAG_NOT_NEW = 0x40,
    INVENTORY_FLAG_PARTY_STORAGE = 0x100
};

extern unsigned int g_nInventoryFlags;

enum
{
    INVENTORY_SLOT_MAIN = 0,
    INVENTORY_SLOT_OFFHAND = 1,
    INVENTORY_SLOT_RANGEDAMMO = 2,
    INVENTORY_SLOT_CHEST = 4,
    INVENTORY_SLOT_BITE = 13,
    NUM_EQUIPMENT_SLOTS = 20
};

class ScopedInventoryFlags
{
public:
    ScopedInventoryFlags(unsigned int a_nFlags)
        : m_nSavedFlags(g_nInventoryFlags)
    {
        g_nInventoryFlags |= a_nFlags;
    }
    ~ScopedInventoryFlags()
    {
        g_nInventoryFlags = m_nSavedFlags;
    }

    unsigned int m_nSavedFlags;
};


struct ItemPosition
{
    ItemPosition()
        : m_nX(0)
        , m_nY(0)
        , m_nSlot(255)
        , m_nSlotSet(-1)
        , m_nLocationId(-1)
        , m_nPossessorId(-1)
    {
    }

    int m_nX;
    int m_nY;
    int m_nSlot;
    int m_nSlotSet;
    int m_nLocationId;
    int m_nPossessorId;
};

class ItemLocationResult
{
public:
    ItemLocationResult();
    ~ItemLocationResult();

    bool                             m_bSuccess;
    ItemPosition                     m_Position;
    unsigned int                     m_nItemId;
    ECBase::ECDynArray<unsigned int> m_aChangedItems;
    bool                             m_bStacked;
    int                              m_nStackSize;
    ECBase::ECString                 m_sMessage;
};

class ItemIteratorImpl
{
public:
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual ItemPosition GetPosition() const = 0;
    virtual bool IsValid() const = 0;
    virtual CCItem* GetItem() const = 0;
    virtual unsigned int GetItemId() const = 0;
};

class ItemLocation;

class ItemIterator
{
public:
    ItemIterator(const ItemLocation* a_pLocation);
    ~ItemIterator();

    bool IsValid() const
    {
        return m_pImpl != 0 && m_pImpl->IsValid();
    }
    void Next()
    {
        if (m_pImpl != 0)
        {
            m_pImpl->Next();
        }
    }
    CCItem* GetItem() const
    {
        return m_pImpl != 0 ? m_pImpl->GetItem() : 0;
    }
    unsigned int GetItemId() const
    {
        return m_pImpl != 0 ? m_pImpl->GetItemId() : INVALID_OBJECT_ID;
    }
    ItemPosition GetPosition() const;

    ItemIteratorImpl* m_pImpl;
};

class ItemLocation
{
public:
    virtual ~ItemLocation();
    virtual ItemLocationResult AddItem(CCItem* a_pItem, const ItemPosition& a_Position);
    virtual ItemLocationResult RemoveItem(CCItem* a_pItem, int a_nCount);
    virtual ItemLocationResult RemoveItemsByTag(const ECBase::ECString& a_sTag, int a_nCount);
    virtual void SaveItems(MutableGFFStructInstance& a_GFF, int a_nVersion);
    virtual void SaveEmptyItems(MutableGFFStructInstance& a_GFF, int a_nVersion);
    virtual void LoadItems(MutableGFFStructInstance& a_GFF, int a_nVersion);
    virtual bool IsSlotBased() const = 0;
    virtual bool IsSamePosition(const ItemPosition& a_First, const ItemPosition& a_Second) const = 0;
    virtual CCItem* GetItemAt(unsigned int a_nIndex) const = 0;
    virtual void RefreshItem(CCItem* a_pItem) {}
    virtual unsigned int GetOwnerId() const { return 0; }
    virtual bool CanAddItem(CCItem* a_pItem, const ItemPosition& a_Position) const;
    virtual bool CanRemoveItem(CCItem* a_pItem) const;
    virtual void InsertItem(CCItem* a_pItem, const ItemPosition& a_Position) = 0;
    virtual void EraseItem(CCItem* a_pItem) = 0;
    virtual unsigned int CountItems() const = 0;
    virtual bool ContainsItem(CCItem* a_pItem) const = 0;
    virtual CCItem* GetItemAtPosition(const ItemPosition& a_Position) const = 0;
    virtual ItemPosition GetItemPosition(CCItem* a_pItem) const = 0;
    virtual ItemPosition GetAddPosition(CCItem* a_pItem) const = 0;
    virtual void OnItemAdded(CCItem* a_pItem) {}
    virtual void OnItemRemoved(CCItem* a_pItem) {}
    virtual ItemIteratorImpl* CreateIterator() const = 0;
    virtual ItemPosition GetPositionFromPoint(const Math::Vector3f& a_vPoint) const;
    virtual Math::Vector3f GetPointFromPosition(const ItemPosition& a_Position) const;

    ItemLocationResult AddItem(CCItem* a_pItem);
    unsigned int GetItemCount() const;
    unsigned int GetSize() const;
    SmartData::IAttribute* operator[](unsigned int a_nIndex) const;
    CCItem* FindItemWithTag(const ECBase::ECString& a_sTag) const;

    // PC 0x0069FA00
    template <class Predicate>
    int CountItemsIf(Predicate a_Predicate) const
    {
        int nCount = 0;
        for (ItemIterator it(this); it.IsValid(); it.Next())
        {
            CCItem* pItem = it.GetItem();
            if (pItem != NULL && a_Predicate(pItem))
            {
                nCount++;
            }
        }
        return nCount;
    }

    static ItemLocationResult MoveItem(CCItem* a_pItem, ItemLocation* a_pTarget);
    static ItemLocationResult MoveItem(CCItem* a_pItem, ItemLocation* a_pTarget, const ItemPosition& a_Position);
    static ItemLocationResult MoveAllItems(ItemLocation* a_pSource, ItemLocation* a_pTarget);

    unsigned int m_nOwnerId;
};

class ListItemLocation : public ItemLocation
{
public:
    unsigned int GetItemCount() const;
    ECBase::ECDynArray<CCItem*> m_aItems;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrSize;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMaxSize;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrOwner;
};

class SlotItemLocation : public ItemLocation
{
public:
    SlotItemLocation(unsigned int a_nOwnerId, int a_nSlotCount);
    virtual ~SlotItemLocation();
    virtual bool IsSlotBased() const;
    virtual bool IsSamePosition(const ItemPosition& a_First, const ItemPosition& a_Second) const;
    virtual CCItem* GetItemAt(unsigned int a_nIndex) const;
    virtual void InsertItem(CCItem* a_pItem, const ItemPosition& a_Position);
    virtual void EraseItem(CCItem* a_pItem);
    virtual unsigned int CountItems() const;
    virtual bool ContainsItem(CCItem* a_pItem) const;
    virtual CCItem* GetItemAtPosition(const ItemPosition& a_Position) const;
    virtual ItemPosition GetItemPosition(CCItem* a_pItem) const;
    virtual ItemPosition GetAddPosition(CCItem* a_pItem) const;
    virtual ItemIteratorImpl* CreateIterator() const;

    CCItem* GetItemInSlot(int a_nSlot) const;
    unsigned int GetItemIdInSlot(int a_nSlot) const;

    unsigned char m_aSlotItems[20];
    int           m_nSlotCount;
};

class Backpack : public ListItemLocation, public DirtyFlaggable
{
public:
    unsigned int GetUsedSlotCount() const;
};

class ItemRepository : public ListItemLocation, public DirtyFlaggable
{
};

class Equipment : public ItemLocation, public DirtyFlaggable
{
public:
    unsigned int GetActiveWeaponSet() const;
    unsigned int GetWeaponSetCount() const;
    void SetActiveWeaponSet(unsigned int a_nWeaponSet);
    CCItem* GetItemInSlot(int a_nSlot) const { return m_Slots.GetItemInSlot(a_nSlot); }
    unsigned int GetItemIdInSlot(int a_nSlot) const { return m_Slots.GetItemIdInSlot(a_nSlot); }

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrActiveWeaponSet;
    unsigned char m_aEquipmentState[4];
    SlotItemLocation m_Slots;
    unsigned char m_aWeaponSets[20];
};

class Inventory : public ItemLocation
{
public:
    static void DeclareGFFFields(GFFStructDefinitionEntry& a_Definition, MutableGFF& a_GFF);
    Inventory(unsigned int a_nOwnerId, int a_nBackpackSize, int a_nEquipSlots);
    virtual ~Inventory();
    virtual ItemLocationResult AddItem(CCItem* a_pItem, const ItemPosition& a_Position);
    virtual ItemLocationResult RemoveItem(CCItem* a_pItem, int a_nCount);
    virtual ItemLocationResult RemoveItemsByTag(const ECBase::ECString& a_sTag, int a_nCount);
    virtual bool IsSlotBased() const { return false; }
    virtual bool IsSamePosition(const ItemPosition& a_First, const ItemPosition& a_Second) const;
    virtual CCItem* GetItemAt(unsigned int a_nIndex) const;
    virtual bool CanAddItem(CCItem* a_pItem, const ItemPosition& a_Position) const;
    virtual bool CanRemoveItem(CCItem* a_pItem) const;
    virtual void InsertItem(CCItem* a_pItem, const ItemPosition& a_Position) {}
    virtual void EraseItem(CCItem* a_pItem) {}
    virtual unsigned int CountItems() const;
    virtual bool ContainsItem(CCItem* a_pItem) const;
    virtual CCItem* GetItemAtPosition(const ItemPosition& a_Position) const;
    virtual ItemPosition GetItemPosition(CCItem* a_pItem) const;
    virtual ItemPosition GetAddPosition(CCItem* a_pItem) const;
    virtual ItemIteratorImpl* CreateIterator() const;
    virtual void SaveDataToGFF(MutableGFFStructInstance& a_GFF);
    virtual void SaveEmptyDataToGFF(MutableGFFStructInstance& a_GFF);
    virtual void LoadDataFromGFF(MutableGFFStructInstance& a_GFF);

    void SetOwnerId(unsigned int a_nOwnerId);

    SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrBackpack;
    SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrPlotItems;
    SmartData::Attribute<Money*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMoney;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrRecipes;
};

#endif // INVENTORY_H

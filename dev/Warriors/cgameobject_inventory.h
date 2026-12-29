#ifndef _CGAMEOBJECT_INVENTORY_H_
#define _CGAMEOBJECT_INVENTORY_H_

#include "exobase.h"

class CGameObject;
class CResGFF;
class CResStruct;

#define ITEM_TYPE_UNKNOWN       0
#define ITEM_TYPE_GEM           1
#define ITEM_TYPE_JADE          2
#define ITEM_TYPE_SPIRIT        3
#define ITEM_TYPE_POWERUP       4
#define ITEM_TYPE_WEAPON        5
#define ITEM_TYPE_PLOT_ITEM     6
#define ITEM_TYPE_MGWEAPON      7
#define ITEM_TYPE_IMPROVE       8

///////////////////////////////////////////////////////////////////////////////
//  CInventorySlot
///////////////////////////////////////////////////////////////////////////////

class CInventorySlot
{
public:
    unsigned short m_nItemId;
    unsigned char m_nType;
    unsigned char m_nCount;
    int m_nCondVariable;

    CInventorySlot()
    {
        m_nType = ITEM_TYPE_UNKNOWN;
        m_nCount = 0;
        m_nItemId = 0;
        m_nCondVariable = -1;
    }

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    unsigned short GetItemId() const { return m_nItemId; }
    unsigned short GetCount() const { return m_nCount; }
    int GetNameStrRef() const;
    int GetDescStrRef() const;
    int GetCost(int* pCurrency) const;
    unsigned char GetType();
    void GetCountAndLabelString(CExoString* pString) const;
    void GetLabel(CExoString* pString) const;
};

///////////////////////////////////////////////////////////////////////////////
//  CGameObject_Inventory
//  The inventory part of a game object.
///////////////////////////////////////////////////////////////////////////////

class CGameObject_Inventory
{
public:
    static const unsigned char ITEM_NOT_FOUND;

    CGameObject* m_pParent;
    CExoArrayList<CInventorySlot> m_lSlots;
    int m_nIterator;

    CGameObject_Inventory();
    ~CGameObject_Inventory();

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    CInventorySlot* GetFirst();
    CInventorySlot* GetNext();
    void RemoveAll();
    void RemoveItem(unsigned short nItemId, unsigned char nCount);
    BOOL FindItem(unsigned short nItemId, int* pIndex);
    // PC 0x0049C8F0
    const CInventorySlot* GetSlot(int nIndex) const
    {
        if (nIndex >= GetNumSlots() || nIndex < 0) return NULL;
        return &m_lSlots[nIndex];
    }
    static unsigned short GetItemId(const CExoString& sTag);
    BOOL GetItemActive(int nIndex) const;
    void Add(CInventorySlot& cSlot);
    void AddItem(CInventorySlot& cSlot);
    void AddItem(unsigned short nItemId, unsigned char nCount, BOOL bSilent);
    void MoveAllTo(CGameObject_Inventory* pInventory, BOOL bPlotItems);
    void MoveItemTo(CGameObject_Inventory* pInventory, unsigned short nItemId, unsigned char nCount);
    void CopyAllTo(CGameObject_Inventory* pInventory, BOOL bPlotItems);
    void DisplayInventory();
    int GetNumOfType(unsigned char nType);
    int GetNumSlots() const { return m_lSlots.num; }
};

#endif

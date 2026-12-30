///////////////////////////////////////////////////////////////////////////////
//  cgameobject_inventory.cpp
//
//  The inventory part of a game object: its item slots, sorted by item type.
///////////////////////////////////////////////////////////////////////////////

#include "resgff.h"
#include "cgameobject_inventory.h"
#include "cgameobject.h"
#include "cplayercreature.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "crules.h"
#include "cvartable.h"

// The columns of items.2da
#define ITEMS_COLUMN_TAG            0
#define ITEMS_COLUMN_TYPE           1
#define ITEMS_COLUMN_COST           3
#define ITEMS_COLUMN_NAME           6
#define ITEMS_COLUMN_DESCRIPTION    7

// An item id that no row of items.2da has
const unsigned char CGameObject_Inventory::ITEM_NOT_FOUND = 255;

// The most items one slot holds
#define INVENTORYSLOT_MAX_COUNT     255

// An item count that stands for all of them
#define ITEM_COUNT_ALL              0xFF

// The global booleans of the campaign: 32 of them in each global integer
#define SCRIPTVAR_GLOBAL_OBJECT     0x80000000
#define SCRIPTVAR_BOOLEANS_PER_INT  32

CInventorySlot::CInventorySlot()
{
    m_nType = ITEM_TYPE_UNKNOWN;
    m_nCount = 0;
    m_nItemId = 0;
    m_nCondVariable = -1;
}

// PC 0x004E1590
BOOL CInventorySlot::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    m_nItemId = pRes->ReadFieldWORD(pStruct, "ItemId", bSuccess, 0);
    m_nCount = pRes->ReadFieldBYTE(pStruct, "Count", bSuccess, 0);
    m_nType = pRes->ReadFieldBYTE(pStruct, "Type", bSuccess, 0);
    m_nCondVariable = pRes->ReadFieldINT(pStruct, "CondVariable", bSuccess, -1);
    return TRUE;
}

// PC 0x004E1610
BOOL CInventorySlot::Save(CResGFF* pRes, CResStruct* pStruct)
{
    unsigned char nCount = m_nCount;
    if (nCount != 0)
    {
        pRes->WriteFieldBYTE(pStruct, nCount, "Count");
    }
    unsigned short nItemId = m_nItemId;
    if (nItemId != 0)
    {
        pRes->WriteFieldWORD(pStruct, nItemId, "ItemId");
    }
    unsigned char nType = m_nType;
    if (nType != ITEM_TYPE_UNKNOWN)
    {
        pRes->WriteFieldBYTE(pStruct, nType, "Type");
    }
    if (m_nCondVariable == -1)
    {
        return TRUE;
    }
    return pRes->WriteFieldINT(pStruct, m_nCondVariable, "CondVariable");
}

void CInventorySlot::GetLabel(CExoString* pString) const
{
    g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(m_nItemId, ITEMS_COLUMN_TAG, pString);
}

// PC 0x004E1840
STRREF CInventorySlot::GetNameStrRef() const
{

    return g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(m_nItemId, ITEMS_COLUMN_NAME);
}

// PC 0x004E1890
STRREF CInventorySlot::GetDescStrRef() const
{

    return g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(m_nItemId, ITEMS_COLUMN_DESCRIPTION);
}

// PC 0x004E18E0
int CInventorySlot::GetCost(int* pCost) const
{
    return g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(m_nItemId, ITEMS_COLUMN_COST, pCost);
}

// PC 0x004E1930
unsigned char CInventorySlot::GetType()
{
    CExoString sType;
    if (m_nType == ITEM_TYPE_UNKNOWN)
    {
        g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(m_nItemId, ITEMS_COLUMN_TYPE, &sType);
        if (sType == "gems")
        {
            m_nType = ITEM_TYPE_GEM;
        }
        else if (sType == "weapons")
        {
            m_nType = ITEM_TYPE_WEAPON;
        }
        else if (sType == "jades")
        {
            m_nType = ITEM_TYPE_JADE;
        }
        else if (sType == "powerups")
        {
            m_nType = ITEM_TYPE_POWERUP;
        }
        else if (sType == "spirits")
        {
            m_nType = ITEM_TYPE_SPIRIT;
        }
        else if (sType == "plot_items")
        {
            m_nType = ITEM_TYPE_PLOT_ITEM;
        }
        else if (sType == "mgweapons")
        {
            m_nType = ITEM_TYPE_MGWEAPON;
        }
        else if (sType == "improve")
        {
            m_nType = ITEM_TYPE_IMPROVE;
        }
    }
    return m_nType;
}

void CInventorySlot::GetCountAndLabelString(CExoString* pString) const
{
    CExoString sLabel;
    char szLine[255];
    GetLabel(&sLabel);
    sprintf(szLine, "%-30s%3.3d", sLabel.CStr(), m_nCount);
    pString->Format("%s", szLine);
}

// PC 0x004E2030
CGameObject_Inventory::CGameObject_Inventory()
{
    m_pParent = NULL;
    m_nIterator = 0;
}

// PC 0x004E1AA0
CGameObject_Inventory::~CGameObject_Inventory()
{
    for (int i = 0; i < m_lSlots.GetSize(); i++)
    {
        m_lSlots.DelIndex(i);
    }
}

// PC 0x004E2050
void CGameObject_Inventory::Add(CInventorySlot& cSlot)
{
    int nItemId = cSlot.GetItemId();
    unsigned char nType = cSlot.GetType();
    int nNumSlots = m_lSlots.num;
    int i;
    for (i = 0; i < nNumSlots; i++)
    {
        if (nType == m_lSlots[i].GetType() && nItemId == m_lSlots[i].GetItemId())
        {
            unsigned char nOldCount = m_lSlots[i].m_nCount;
            unsigned char nAddCount = cSlot.m_nCount;
            m_lSlots[i].m_nCount = nOldCount + nAddCount;
            return;
        }
        if (nType < m_lSlots[i].GetType())
        {
            break;
        }
    }

    if (i >= 0)
    {
        m_lSlots.Insert(cSlot, i);
    }
}

// PC 0x004E21B0
BOOL CGameObject_Inventory::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cItemList;
    CResStruct cItem;

    if (pRes->GetList(&cItemList, pStruct, "ItemList"))
    {
        for (unsigned int i = 0; i < pRes->GetListCount(&cItemList); i++)
        {
            if (pRes->GetListElement(&cItem, &cItemList, i))
            {
                CInventorySlot cSlot;
                cSlot.Load(pRes, &cItem);
                if (m_pParent == NULL || m_pParent->AsCPlayerCreature() == NULL ||
                    g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_JADEMASTER || cSlot.GetType() != ITEM_TYPE_PLOT_ITEM)
                {
                    Add(cSlot);
                }
            }
        }
    }
    return TRUE;
}

// PC 0x004E1B10
BOOL CGameObject_Inventory::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cItemList;
    CResStruct cItem;

    BOOL bSuccess = pRes->AddList(&cItemList, pStruct, "ItemList");
    for (int i = 0; i < m_lSlots.num; i++)
    {
        pRes->AddListElement(&cItem, &cItemList, 0);
        bSuccess = m_lSlots[i].Save(pRes, &cItem);
    }
    return bSuccess;
}

// PC 0x004E1BA0
CInventorySlot* CGameObject_Inventory::GetFirst()
{
    m_nIterator = 0;
    if (m_lSlots.num > 0)
    {
        m_nIterator = 1;
        return &m_lSlots[0];
    }
    return NULL;
}

// PC 0x004E1BE0
CInventorySlot* CGameObject_Inventory::GetNext()
{
    if (m_nIterator >= m_lSlots.num)
    {
        return NULL;
    }
    return &m_lSlots[m_nIterator++];
}

// PC 0x004E24F0
void CGameObject_Inventory::MoveAllTo(CGameObject_Inventory* pInventory, BOOL bPlotItems)
{
    for (int i = 0; i < m_lSlots.num; i++)
    {
        pInventory->AddItem(m_lSlots[i]);
    }
    m_lSlots.num = 0;
}

void CGameObject_Inventory::DisplayInventory()
{
}

void CGameObject_Inventory::CopyAllTo(CGameObject_Inventory* pInventory, BOOL bPlotItems)
{
    for (int i = 0; i < m_lSlots.num; i++)
    {
        pInventory->AddItem(m_lSlots[i]);
    }
}

// PC 0x004E1C30
void CGameObject_Inventory::RemoveAll()
{
    m_lSlots.RemoveAll(FALSE);
}

// PC 0x004E2550
void CGameObject_Inventory::MoveItemTo(CGameObject_Inventory* pInventory, unsigned short nItemId, unsigned char nCount)
{
    int nIndex = 0;
    if (FindItem(nItemId, &nIndex))
    {
        pInventory->AddItem(m_lSlots[nIndex]);
        if (m_lSlots[nIndex].m_nCount > 0)
        {
            unsigned char nOldCount = m_lSlots[nIndex].m_nCount;
            m_lSlots[nIndex].m_nCount = nOldCount - 1;
        }
        if (m_lSlots[nIndex].m_nCount == 0)
        {
            m_lSlots.DelIndex(nIndex);
        }
    }
}

// PC 0x004E22B0
void CGameObject_Inventory::AddItem(CInventorySlot& cSlot)
{
    for (int i = 0; i < m_lSlots.num; i++)
    {
        if (m_lSlots[i].GetItemId() == cSlot.GetItemId())
        {
            unsigned char nOldCount = m_lSlots[i].m_nCount;
            unsigned char nAddCount = cSlot.m_nCount;
            m_lSlots[i].m_nCount = nOldCount + nAddCount;
            return;
        }
    }
    Add(cSlot);
}

// PC 0x004E2370
void CGameObject_Inventory::AddItem(unsigned short nItemId, unsigned char nCount, BOOL bSilent)
{
    BOOL bFound = FALSE;
    for (int i = 0; i < m_lSlots.num; i++)
    {
        if (m_lSlots[i].GetItemId() == nItemId)
        {
            if (m_lSlots[i].m_nCount > INVENTORYSLOT_MAX_COUNT - nCount)
            {
                m_lSlots[i].m_nCount = INVENTORYSLOT_MAX_COUNT;
            }
            else
            {
                unsigned char nOldCount = m_lSlots[i].m_nCount;
                m_lSlots[i].m_nCount = nOldCount + nCount;
            }
            bFound = TRUE;
            break;
        }
    }

    if (!bFound)
    {
        CInventorySlot cSlot;
        cSlot.m_nItemId = nItemId;
        cSlot.m_nCount = nCount;
        cSlot.GetType();
        Add(cSlot);
    }

    if (!bSilent && m_pParent && m_pParent->AsCPlayerCreature())
    {
        m_pParent->AsCPlayerCreature()->AddAcquiredItem(nItemId);
    }
}

// PC 0x004E1C40
void CGameObject_Inventory::RemoveItem(unsigned short nItemId, unsigned char nCount)
{
    for (int i = 0; i < m_lSlots.num; i++)
    {
        if (m_lSlots[i].GetItemId() == nItemId)
        {
            if (nCount != ITEM_COUNT_ALL)
            {
                if (m_lSlots[i].m_nCount - nCount <= 0)
                {
                    m_lSlots.DelIndex(i);
                }
                else
                {
                    unsigned char nOldCount = m_lSlots[i].m_nCount;
                    m_lSlots[i].m_nCount = nOldCount - nCount;
                }
            }

            if (m_pParent->AsCPlayerCreature())
            {
                m_pParent->AsCPlayerCreature()->FeedbackLostItem(nItemId, nCount);
            }
            return;
        }
    }
}

// PC 0x004E1D70
BOOL CGameObject_Inventory::FindItem(unsigned short nItemId, int* pIndex)
{
    for (int i = 0; i < m_lSlots.num; i++)
    {
        if (m_lSlots[i].GetItemId() == nItemId)
        {
            if (pIndex)
            {
                *pIndex = i;
            }
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x004E1DE0
unsigned short CGameObject_Inventory::GetItemId(const CExoString& sTag)
{
    CExoString sItemTag;
    for (unsigned short nItemId = 0; nItemId < g_pRules->Get2DArrays()->GetItemsTable()->GetNumRows(); nItemId++)
    {
        g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(nItemId, ITEMS_COLUMN_TAG, &sItemTag);
        if (sItemTag == sTag)
        {
            return nItemId;
        }
    }
    return ITEM_NOT_FOUND;
}

int CGameObject_Inventory::GetNumOfType(unsigned char nType)
{
    int nCount = 0;
    for (int i = 0; i < m_lSlots.num; i++)
    {
        if (m_lSlots[i].GetType() == nType)
        {
            nCount++;
        }
    }
    return nCount;
}

// PC 0x004E1EF0
BOOL CGameObject_Inventory::GetItemActive(int nIndex) const
{
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    const CInventorySlot* pSlot = GetSlot(nIndex);
    if (pVarTable == NULL || pSlot == NULL)
    {
        return FALSE;
    }

    int nCondVariable = pSlot->m_nCondVariable;
    BOOL bActive;
    if (nCondVariable < 0)
    {
        bActive = TRUE;
    }
    else
    {
        bActive = (pVarTable->GetInt((nCondVariable / SCRIPTVAR_BOOLEANS_PER_INT) | SCRIPTVAR_GLOBAL_OBJECT, 0) & (1 << (nCondVariable % SCRIPTVAR_BOOLEANS_PER_INT))) != 0;
    }
    return bActive;
}

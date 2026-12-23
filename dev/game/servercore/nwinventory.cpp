#include "appmanager.h"
#include "serverexoapp.h"
#include "nwitem.h"
#include "nwrules.h"
#include "gameobjectarray.h"
#include "nwsitem.h"
// PC 0x005A4930  Xbox 0x001F4430
CSWInventory::CSWInventory()
{
    for (int i = 0; i < TOTAL_SLOT_COUNT; i++)
    {
        m_oidSlot[i] = 0;
    }
}
// Dead code: not in the PC executable
CSWInventory::~CSWInventory()
{
}

// Dead code: not in the PC executable
unsigned long CSWInventory::FindSlot(unsigned long nBaseItem)
{
    unsigned long nSlots = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->m_nEquipableSlots;
    if (nSlots & INVENTORY_SLOT_HEAD)
    {
        return INVENTORY_SLOT_HEAD;
    }
    if (nSlots & INVENTORY_SLOT_ARMOUR)
    {
        return INVENTORY_SLOT_ARMOUR;
    }
    if (nSlots & INVENTORY_SLOT_BOOTS)
    {
        return INVENTORY_SLOT_BOOTS;
    }
    if (nSlots & INVENTORY_SLOT_HANDS)
    {
        return INVENTORY_SLOT_HANDS;
    }
    if (nSlots & INVENTORY_SLOT_RIGHTHAND)
    {
        return INVENTORY_SLOT_RIGHTHAND;
    }
    if (nSlots & INVENTORY_SLOT_LEFTHAND)
    {
        return INVENTORY_SLOT_LEFTHAND;
    }
    if (nSlots & INVENTORY_SLOT_LEFTRING)
    {
        return INVENTORY_SLOT_LEFTRING;
    }
    if (nSlots & INVENTORY_SLOT_RIGHTRING)
    {
        return INVENTORY_SLOT_RIGHTRING;
    }
    if (nSlots & INVENTORY_SLOT_NECK)
    {
        return INVENTORY_SLOT_NECK;
    }
    if (nSlots & INVENTORY_SLOT_BELT)
    {
        return INVENTORY_SLOT_BELT;
    }
    if (nSlots & INVENTORY_SLOT_ARMS)
    {
        return INVENTORY_SLOT_ARMS;
    }
    if (nSlots & INVENTORY_SLOT_CREATUREWEAPON1)
    {
        return INVENTORY_SLOT_CREATUREWEAPON1;
    }
    if (nSlots & INVENTORY_SLOT_CREATUREWEAPON2)
    {
        return INVENTORY_SLOT_CREATUREWEAPON2;
    }
    if (nSlots & INVENTORY_SLOT_CREATUREWEAPON3)
    {
        return INVENTORY_SLOT_CREATUREWEAPON3;
    }
    return nSlots & INVENTORY_SLOT_CREATUREARMOUR;
}
// PC 0x005A4950  Xbox 0x001F4480
BOOL CSWInventory::GetItemInInventory(CSWSItem* pItem)
{
    OBJECT_ID oidItem = OBJECT_INVALID;

    if (pItem != NULL)
    {
        oidItem = pItem->m_nId;
    }

    for (int i = 0; i < 18; i++)
    {
        if (m_oidSlot[i] == oidItem)
        {
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x005A4980  Xbox 0x001F44B0
unsigned long CSWInventory::GetSlotFromItem(CSWSItem* pItem)
{
    OBJECT_ID oidItem = OBJECT_INVALID;

    if (pItem != NULL)
    {
        oidItem = pItem->m_nId;
    }

    for (int i = 0; i < 18; i++)
    {
        if (m_oidSlot[i] == oidItem)
        {
            return 1 << i;
        }
    }

    return 0;
}
// PC 0x005A4C20  Xbox 0x001F4750
CSWSItem* CSWInventory::GetItemInSlot(unsigned long nSlot)
{
    OBJECT_ID* pSlot = GetSlotPointer(nSlot);

    if (pSlot != NULL)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
        return pServerExoApp->GetItemByGameObjectID(*pSlot);
    }

    return NULL;
}
// PC 0x005A49C0  Xbox 0x001F44F0
OBJECT_ID* CSWInventory::GetSlotPointer(unsigned long nSlot)
{
    switch (nSlot)
    {
    case INVENTORY_SLOT_HEAD: return &m_oidSlot[0];
    case INVENTORY_SLOT_ARMOUR: return &m_oidSlot[1];
    case INVENTORY_SLOT_BOOTS: return &m_oidSlot[2];
    case INVENTORY_SLOT_HANDS: return &m_oidSlot[3];
    case INVENTORY_SLOT_RIGHTHAND: return &m_oidSlot[4];
    case INVENTORY_SLOT_LEFTHAND: return &m_oidSlot[5];
    case INVENTORY_SLOT_LEFTRING: return &m_oidSlot[6];
    case INVENTORY_SLOT_RIGHTRING: return &m_oidSlot[7];
    case INVENTORY_SLOT_NECK: return &m_oidSlot[8];
    case INVENTORY_SLOT_BELT: return &m_oidSlot[9];
    case INVENTORY_SLOT_ARMS: return &m_oidSlot[10];
    case INVENTORY_SLOT_ARROWS: return NULL;
    case INVENTORY_SLOT_BULLETS: return NULL;
    case INVENTORY_SLOT_BOLTS: return NULL;
    case INVENTORY_SLOT_CREATUREWEAPON1: return &m_oidSlot[11];
    case INVENTORY_SLOT_CREATUREWEAPON2: return &m_oidSlot[12];
    case INVENTORY_SLOT_CREATUREWEAPON3: return &m_oidSlot[13];
    case INVENTORY_SLOT_CREATUREARMOUR: return &m_oidSlot[14];
    default: return NULL;
    }
}
// PC 0x005A4BA0  Xbox 0x001F46D0
BOOL CSWInventory::RemoveItem(CSWSItem* pItem)
{
    OBJECT_ID oidItem = OBJECT_INVALID;

    if (pItem != NULL)
    {
        oidItem = pItem->m_nId;
    }

    for (int i = 0; i < 18; i++)
    {
        if (m_oidSlot[i] == oidItem)
        {
            m_oidSlot[i] = OBJECT_INVALID;
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x005A4BE0  Xbox 0x001F4710
void CSWInventory::PutItemInSlot(unsigned long nSlot, CSWSItem* pItem)
{
    OBJECT_ID* pSlot = GetSlotPointer(nSlot);
    if (pSlot != NULL)
    {
        *pSlot = pItem->m_nId;
    }
}

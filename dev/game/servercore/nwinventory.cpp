#include "appmanager.h"
#include "serverexoapp.h"
#include "nwitem.h"
#include "nwrules.h"
#include "gameobjectarray.h"
#include "nwsitem.h"
// PC 0x005ECEC0 GOG 0x005ECEA0 Xbox 0x0020DFF0
CSWInventory::CSWInventory()
{
    for (int i = 0; i < TOTAL_SLOT_COUNT; ++i)
    {
        m_oidSlot[i] = 0;
    }
}

// Dead code: not in the PC executable
CSWInventory::~CSWInventory()
{
}
// PC 0x005ECEE0 GOG 0x005ECEC0 Xbox 0x0020E040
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
    if (nSlots & INVENTORY_SLOT_CREATUREARMOUR)
    {
        return INVENTORY_SLOT_CREATUREARMOUR;
    }
    if (nSlots & INVENTORY_SLOT_RIGHTHAND2)
    {
        return INVENTORY_SLOT_RIGHTHAND2;
    }
    return nSlots & INVENTORY_SLOT_LEFTHAND2;
}
// PC 0x005ECFD0 GOG 0x005ECFB0 Xbox 0x0020E130
BOOL CSWInventory::GetItemInInventory(CSWSItem* pItem)
{
    unsigned long oidItem = OBJECT_INVALID;

    if (pItem != NULL)
    {
        oidItem = pItem->m_nId;
    }

    for (int i = 0; i < TOTAL_SLOT_COUNT; i++)
    {
        if (m_oidSlot[i] == oidItem)
        {
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x005ED000 GOG 0x005ECFE0 Xbox 0x0020E160
unsigned long CSWInventory::GetSlotFromItem(CSWSItem* pItem)
{
    unsigned long oidItem = OBJECT_INVALID;

    if (pItem != NULL)
    {
        oidItem = pItem->m_nId;
    }

    for (int i = 0; i < TOTAL_SLOT_COUNT; i++)
    {
        if (m_oidSlot[i] == oidItem)
        {
            return (i < 11) ? (1 << i) : (1 << (i + 3));
        }
    }

    return 0;
}
// PC 0x005ED1D0 GOG 0x005ED1B0 Xbox 0x0020E330
CSWSItem* CSWInventory::GetItemInSlot(unsigned long nSlot)
{
    unsigned long* pSlot = GetSlotPointer(nSlot);

    if (pSlot != NULL)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
        return pServerExoApp->GetItemByGameObjectID(*pSlot);
    }

    return NULL;
}
// PC 0x005ED040 GOG 0x005ED020 Xbox 0x0020E1A0
unsigned long* CSWInventory::GetSlotPointer(unsigned long nSlot)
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
    case INVENTORY_SLOT_RIGHTHAND2: return &m_oidSlot[15];
    case INVENTORY_SLOT_LEFTHAND2: return &m_oidSlot[16];
    default: return NULL;
    }
}
// PC 0x005ED150 GOG 0x005ED130 Xbox 0x0020E2B0
int CSWInventory::RemoveItem(CSWSItem* pItem)
{
    unsigned long oidItem = OBJECT_INVALID;

    if (pItem != NULL)
    {
        oidItem = pItem->m_nId;
    }

    for (int i = 0; i < TOTAL_SLOT_COUNT; i++)
    {
        if (m_oidSlot[i] == oidItem)
        {
            m_oidSlot[i] = OBJECT_INVALID;
            return 1;
        }
    }

    return 0;
}
// PC 0x005ED190 GOG 0x005ED170 Xbox 0x0020E2F0
void CSWInventory::PutItemInSlot(unsigned long nSlot, CSWSItem* pItem)
{
    unsigned long* pSlot = GetSlotPointer(nSlot);
    if (pSlot != NULL)
    {
        *pSlot = pItem->m_nId;
    }
}

#include "nwsitem.h"
#include <stdio.h>
#include "nwcobject.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "gameobjectarray.h"
#include "nwitem.h"
#include "nwrules.h"
#include "nwsarea.h"
#include "nwsmodule.h"
#include "nwsplaceable.h"
#include "nwsplayer.h"
#include "nwmessage.h"
#include "nwsscriptevent.h"
#include "resgff.h"
#include "serveraimaster.h"
#include "serverexoapp.h"
#include "gameobjectarray.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "worldtimer.h"
#include "guiingame.h"
#include "nwsstore.h"
#include "nwfeat.h"
#include "clientoptions.h"
#include "nwcitem.h"
#include "partytables.h"
#include "exotlktable.h"
#include "nwtlktable.h"

#define INVENTORY_DISTURB_TYPE_ADDED 0
#define INVENTORY_DISTURB_TYPE_REMOVED 1

#define NWSITEM_DEBUG 0
#define NPC_BAO_DUR 1

enum UpgradeItemType
{
    UPGRADE_ITEM_LIGHTSABER = 0,
    UPGRADE_ITEM_MELEE_1 = 1,
    UPGRADE_ITEM_MELEE_2 = 2,
    UPGRADE_ITEM_MELEE_3 = 3,
    UPGRADE_ITEM_BLASTER_1 = 4,
    UPGRADE_ITEM_BLASTER_2 = 5,
    UPGRADE_ITEM_BLASTER_3 = 6,
    UPGRADE_ITEM_BLASTER_4 = 7,
    UPGRADE_ITEM_ARMOR_1 = 8,
    UPGRADE_ITEM_ARMOR_2 = 9
};

inline void CSWSItem::SetStolen(BOOL bStolen) { m_bStolen = bStolen; }
inline void CSWSItem::SetPickpocketable(BOOL bPickpocketable) { m_bPickpocketable = bPickpocketable; }
inline void CSWSItem::SetNonEquippable(BOOL bNonEquippable) { m_bNonEquippable = bNonEquippable; }
inline void CSWSItem::SetNewItem(BOOL bNewItem) { m_bNewItem = bNewItem; }
inline int CSWSItem::GetUpgrades() { return m_nUpgrades; }
inline char CSWSItem::GetModelVariation() { return m_nModelVariation; }

// PC 0x0055B6F0 GOG 0x0055B810 Xbox 0x001EC070
CSWSItem::CSWSItem(OBJECT_ID oidItem)
    : CSWSObject(CGameObject::OBJECT_TYPE_ITEM, oidItem, FALSE)
{
    m_pItemRepository = NULL;
    m_bInventoryOpen = 0;
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddObject(
        this, CServerAIMaster::AI_LEVEL_ITEM);

    m_nAnimation = ANIMATION_COMBAT_READY;
    m_oidPossessor = CGameObjectArray::INVALIDOBJID;
    m_nActiveProperties = 0;
    m_nPassiveProperties = 0;
    m_pActiveProperties = NULL;
    m_pPassiveProperties = NULL;
    m_nCharges = DEFAULT_CHARGES;
    m_nAddCost = 0;
    m_nUsableActivePropertyMask = 0;
    for (unsigned char i = 0; i < 8; i++)
    {
        m_aActivePropertyUsesLeft[i] = 0;
    }
    m_nBaseAC = 0;
    m_nStackSize = 1;
    m_nModelVariation = 1;
    m_bIdentified = 0;
    m_bInfinite = 0;
    m_bDropable = 1;
    m_bPickpocketable = 1;
    m_bStolen = 0;
    m_bNonEquippable = 0;
    m_bNewItem = 0;
    m_bDeleting = 0;
    m_nUpgrades = 0;
    m_nBodyVariation = 0;
    m_nTextureVar = 0;
    m_bDoorCutting = FALSE;
    m_bDoorSabering = FALSE;
    m_nUpgradeLevel = 0;
    m_bSniperBonus = FALSE;
    m_bRapidShotBonus = FALSE;
    m_nMaxDexBonus = 0;
    memset(m_anUpgradeSlot, 0, sizeof(m_anUpgradeSlot));
}
// PC 0x0055B890 GOG 0x0055B9B0 Xbox 0x001EC1F0
void CSWSItem::SetPossessor(OBJECT_ID oidPossessor, BOOL bRunScripts,
                          BOOL bDisplayFeedback, OBJECT_ID oidOldPossessor)
{
    OBJECT_ID oidNewCreature = CGameObjectArray::INVALIDOBJID;
    OBJECT_ID oidOldCreature = CGameObjectArray::INVALIDOBJID;
    OBJECT_ID oidNewPlaceable = CGameObjectArray::INVALIDOBJID;
    OBJECT_ID oidOldPlaceable = CGameObjectArray::INVALIDOBJID;
    OBJECT_ID oidModule = g_pAppManager->GetServerExoApp()->GetModule()->GetId();

    if (m_oidPossessor == oidPossessor)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_ACQUIRE_ITEM;
        pEvent->SetObjectID(0, GetId());
        pEvent->SetObjectID(1, oidPossessor);
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, GetId(), oidModule, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        return;
    }

    BOOL bDifferentOldPossessor = FALSE;
    if (oidOldPossessor != CGameObjectArray::INVALIDOBJID)
    {
        if (m_oidPossessor != oidOldPossessor)
            bDifferentOldPossessor = TRUE;
        m_oidPossessor = oidOldPossessor;
    }

    if (m_oidPossessor != CGameObjectArray::INVALIDOBJID)
    {
        CGameObject* pObject;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                m_oidPossessor, &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
        {
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                oidOldCreature = m_oidPossessor;
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
            {
                CSWSItem* pItem = pObject->AsSWSItem();
                OBJECT_ID oidContainerPossessor = pItem->m_oidPossessor;
                if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                        oidContainerPossessor, &pObject) == CGameObjectArray::SUCCESS &&
                    pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                    oidOldCreature = pItem->m_oidPossessor;
            }
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                oidOldPlaceable = m_oidPossessor;
        }
    }
    if (oidPossessor != CGameObjectArray::INVALIDOBJID)
    {
        CGameObject* pObject;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidPossessor, &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
        {
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                oidNewCreature = oidPossessor;
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
            {
                CSWSItem* pItem = pObject->AsSWSItem();
                OBJECT_ID oidContainerPossessor = pItem->m_oidPossessor;
                if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                        oidContainerPossessor, &pObject) == CGameObjectArray::SUCCESS &&
                    pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                    oidNewCreature = pItem->m_oidPossessor;
            }
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                oidNewPlaceable = oidPossessor;
        }
    }

    if (!bDifferentOldPossessor && oidOldCreature != oidNewCreature)
    {
        if (oidOldCreature != CGameObjectArray::INVALIDOBJID)
        {
            if (bRunScripts == TRUE)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_LOSE_ITEM;
                pEvent->SetObjectID(0, GetId());
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidModule, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
            CSWSCreature* pCreature =
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidOldCreature);
            if (pCreature != NULL && bDisplayFeedback == TRUE)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, GetId());
                pData->SetInteger(0, 1);
                pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_ITEM_LOST, pData);
            }
        }
        if (oidNewCreature != CGameObjectArray::INVALIDOBJID)
        {
            CGameObject* pNewObject;
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    oidNewCreature, &pNewObject) == CGameObjectArray::SUCCESS &&
#ifdef _XBOX
                pNewObject != NULL && pNewObject->AsSWSCreature()->m_pStats->m_bIsPC)
#else
                pNewObject != NULL && pNewObject->AsSWSCreature()->m_pStats->GetIsPC())
#endif
            {
                SetDropable(TRUE);
                m_bPickpocketable = 1;
            }
            if (bDisplayFeedback == TRUE)
            {
                CSWSCreature* pCreature =
                    g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidNewCreature);
                if (pCreature != NULL)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData;
                    pData->SetObjectID(0, GetId());
                    pData->SetInteger(0, 1);
                    pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_ITEM_RECEIVED, pData);
                }
            }
        }
    }
    if (oidNewCreature != CGameObjectArray::INVALIDOBJID && bRunScripts == TRUE)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_ACQUIRE_ITEM;
        pEvent->SetObjectID(0, GetId());
        pEvent->SetObjectID(1, oidNewCreature);
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, GetId(), oidModule, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    if (oidOldPlaceable != CGameObjectArray::INVALIDOBJID)
    {
        CSWSPlaceable* pPlaceable =
            g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidOldPlaceable);
        if (pPlaceable != NULL && !pPlaceable->m_bDieWhenEmpty)
        {
            OBJECT_ID oidDisturber = CGameObjectArray::INVALIDOBJID;
            if (oidNewCreature != CGameObjectArray::INVALIDOBJID)
                oidDisturber = oidNewCreature;
            else if (oidNewPlaceable != CGameObjectArray::INVALIDOBJID)
                oidDisturber = oidNewPlaceable;
            if (oidDisturber != CGameObjectArray::INVALIDOBJID && bRunScripts == TRUE)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_INVENTORY_DISTURBED;
                pEvent->SetInteger(0, INVENTORY_DISTURB_TYPE_REMOVED);
                pEvent->SetObjectID(0, GetId());
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, oidDisturber, oidOldPlaceable, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }
    if (oidNewPlaceable != CGameObjectArray::INVALIDOBJID)
    {
        CSWSPlaceable* pPlaceable =
            g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidNewPlaceable);
        if (pPlaceable != NULL && !pPlaceable->m_bDieWhenEmpty)
        {
            OBJECT_ID oidDisturber = CGameObjectArray::INVALIDOBJID;
            if (oidOldCreature != CGameObjectArray::INVALIDOBJID)
                oidDisturber = oidOldCreature;
            else if (oidOldPlaceable != CGameObjectArray::INVALIDOBJID)
                oidDisturber = oidOldPlaceable;
            if (oidDisturber != CGameObjectArray::INVALIDOBJID && bRunScripts == TRUE)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_INVENTORY_DISTURBED;
                pEvent->SetInteger(0, INVENTORY_DISTURB_TYPE_ADDED);
                pEvent->SetObjectID(0, GetId());
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, oidDisturber, oidNewPlaceable, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }
    m_oidPossessor = oidPossessor;
}
// PC 0x0055BF20 GOG 0x0055C040 Xbox 0x001EC7B0
void CSWSItem::RemoveFromArea()
{
    if (GetArea() != NULL)
    {
        GetArea()->RemoveObjectFromArea(m_nId);
    }

    SetArea(NULL);
    SetPosition(Vector(), TRUE, TRUE, FALSE);
}

// Dead code: not in the PC executable
void CSWSItem::SetNumActiveProperties(int nNumProperties)
{
    m_nActiveProperties = nNumProperties;
    if (m_pActiveProperties != NULL)
        delete[] m_pActiveProperties;
    if (nNumProperties != 0)
        m_pActiveProperties = new CSWItemProperty[m_nActiveProperties];
    else
        m_pActiveProperties = NULL;
}
// PC 0x0055BF80 GOG 0x0055C0A0 Xbox 0x001EC810
BOOL CSWSItem::ActiveProperty(unsigned short nPropertyType)
{
    switch (nPropertyType)
    {
    case CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM:
    case CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE:
    case CSWItemProperty::ITEM_PROPERTY_TRAP:
    case CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE:
        return TRUE;
    }

    return FALSE;
}
// PC 0x0055BFE0 GOG 0x0055C100 Xbox 0x001EC870
void CSWSItem::SetNumPassiveProperties(int nNumProperties)
{
    m_nPassiveProperties = nNumProperties;
    if (m_pPassiveProperties != NULL)
        delete[] m_pPassiveProperties;
    if (nNumProperties != 0)
        m_pPassiveProperties = new CSWItemProperty[m_nPassiveProperties];
    else
        m_pPassiveProperties = NULL;
}
// PC 0x0055C040 GOG 0x0055C160 Xbox 0x001EC8D0
CSWItemProperty* CSWSItem::GetActiveProperty(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_nActiveProperties)
    {
        return NULL;
    }

    return &m_pActiveProperties[nIndex];
}
// PC 0x0055C070 GOG 0x0055C190 Xbox 0x001EC900
CSWItemProperty* CSWSItem::GetPassiveProperty(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_nPassiveProperties)
    {
        return NULL;
    }

    return &m_pPassiveProperties[nIndex];
}
// PC 0x0055C0A0 GOG 0x0055C1C0 Xbox 0x001EC930
BOOL CSWSItem::GetPropertyByType(CSWItemProperty** ppProperty,
                                 unsigned short nPropertyType,
                                 unsigned short nSubtype)
{
    int nActiveProperties;
    int nProperty;
    CSWItemProperty* pItemProperty;
    int nPassiveProperties;

    nActiveProperties = m_nActiveProperties;
    for (nProperty = 0; nProperty < nActiveProperties; nProperty++)
    {
        pItemProperty = GetActiveProperty(nProperty);
        if ((pItemProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((1 << pItemProperty->m_nUpgradeType) & m_nUpgrades)) &&
            GetActiveProperty(nProperty)->m_nPropertyName == nPropertyType)
        {
            if (nSubtype != 0)
            {
                if (GetActiveProperty(nProperty)->m_nSubtype == nSubtype)
                {
                    *ppProperty = GetActiveProperty(nProperty);
                    return TRUE;
                }
            }
            else
            {
                *ppProperty = GetActiveProperty(nProperty);
                return TRUE;
            }
        }
        nActiveProperties = m_nActiveProperties;
    }

    nPassiveProperties = m_nPassiveProperties;
    for (nProperty = 0; nProperty < nPassiveProperties; nProperty++)
    {
        pItemProperty = GetPassiveProperty(nProperty);
        if ((pItemProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((1 << pItemProperty->m_nUpgradeType) & m_nUpgrades)) &&
            GetPassiveProperty(nProperty)->m_nPropertyName == nPropertyType)
        {
            if (nSubtype != 0)
            {
                if (GetPassiveProperty(nProperty)->m_nSubtype == nSubtype)
                {
                    *ppProperty = GetPassiveProperty(nProperty);
                    return TRUE;
                }
            }
            else
            {
                *ppProperty = GetPassiveProperty(nProperty);
                return TRUE;
            }
        }
        nPassiveProperties = m_nPassiveProperties;
    }

    return FALSE;
}
// PC 0x0055C290 GOG 0x0055C3B0 Xbox 0x001ECB20
void CSWSItem::ApplyItemProperties(CSWSCreature* pCreature,
                                   unsigned long nSlot, BOOL bLoading)
{
    int nPassiveProperties;
    CSWItemProperty* pItemProperty;
    unsigned char nUpgradeType;

    CServerAIMaster* pServerAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    if (pServerAIMaster != NULL)
    {
        nPassiveProperties = m_nPassiveProperties;
        for (int nProperty = 0; nProperty < nPassiveProperties; nProperty++)
        {
            pItemProperty = GetPassiveProperty(nProperty);
            nUpgradeType = pItemProperty->m_nUpgradeType;
            if (nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                ((1 << nUpgradeType) & m_nUpgrades))
            {
                pServerAIMaster->OnItemPropertyApplied(
                    this, pItemProperty, pCreature, nSlot, bLoading);
            }
            nPassiveProperties = m_nPassiveProperties;
        }
    }
}
// PC 0x0055C310 GOG 0x0055C430 Xbox 0x001ECBA0
void CSWSItem::RemoveItemProperties(CSWSCreature* pCreature,
                                    unsigned long nSlot)
{
    int nPassiveProperties;
    CSWItemProperty* pItemProperty;
    unsigned char nUpgradeType;

    CServerAIMaster* pServerAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    if (pServerAIMaster != NULL)
    {
        nPassiveProperties = m_nPassiveProperties;
        for (int nProperty = 0; nProperty < nPassiveProperties; nProperty++)
        {
            pItemProperty = GetPassiveProperty(nProperty);
            nUpgradeType = pItemProperty->m_nUpgradeType;
            if (nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                ((1 << nUpgradeType) & m_nUpgrades))
            {
                pServerAIMaster->OnItemPropertyRemoved(
                    this, pItemProperty, pCreature, nSlot);
            }
            nPassiveProperties = m_nPassiveProperties;
        }
    }
    pCreature->RemoveEffectByCreator(m_nId);
}
// PC 0x0055C3A0 GOG 0x0055C4C0 Xbox 0x001ECC30
int CSWSItem::ComputeArmorClass()
{
    if (GetBaseItem()->m_nModelType != BASEITEM_MODEL_TYPE_BODY_VARIATION)
    {
        return 0;
    }

    return GetBaseItem()->m_nBaseAC;
}
// PC 0x0055C3D0 GOG 0x0055C4F0 Xbox 0x001ECC60
BOOL CSWSItem::CompareItem(CSWSItem* pItem)
{
    int nActiveProperty;
    int nPassiveProperty;
    int nSecondPassiveProperty;
    CSWItemProperty* pThisProperty;
    CSWItemProperty* pOtherProperty;

    if (m_nUpgrades != pItem->m_nUpgrades ||
        m_nActiveProperties != pItem->m_nActiveProperties ||
        m_nPassiveProperties != pItem->m_nPassiveProperties ||
        m_bPlotObject != pItem->m_bPlotObject ||
        m_nCharges != pItem->m_nCharges || m_nBaseItem != pItem->GetBaseItemType() ||
        m_bStolen != pItem->m_bStolen ||
        m_nModelVariation != pItem->m_nModelVariation ||
        m_nBodyVariation != pItem->m_nBodyVariation ||
        m_nTextureVar != pItem->m_nTextureVar || m_sTag != pItem->m_sTag ||
        m_sLocalizedName != pItem->m_sLocalizedName)
    {
        return FALSE;
    }

    for (nActiveProperty = 0; nActiveProperty < m_nActiveProperties;
         nActiveProperty++)
    {
        pThisProperty = GetActiveProperty(nActiveProperty);
        pOtherProperty = pItem->GetActiveProperty(nActiveProperty);
        if (pThisProperty->m_nPropertyName != pOtherProperty->m_nPropertyName ||
            pThisProperty->m_nSubtype != pOtherProperty->m_nSubtype ||
            pThisProperty->m_nCostTable != pOtherProperty->m_nCostTable ||
            pThisProperty->m_nCostValue != pOtherProperty->m_nCostValue ||
            pThisProperty->m_nParam1 != pOtherProperty->m_nParam1 ||
            pThisProperty->m_nParam1Value != pOtherProperty->m_nParam1Value ||
            pThisProperty->m_nUsesPerDay != pOtherProperty->m_nUsesPerDay ||
            pThisProperty->m_nUpgradeType != pOtherProperty->m_nUpgradeType)
        {
            return FALSE;
        }
    }

    for (nPassiveProperty = 0; nPassiveProperty < m_nPassiveProperties;
         nPassiveProperty++)
    {
        pThisProperty = GetPassiveProperty(nPassiveProperty);
        pOtherProperty = pItem->GetPassiveProperty(nPassiveProperty);
        if (pThisProperty->m_nPropertyName != pOtherProperty->m_nPropertyName ||
            pThisProperty->m_nSubtype != pOtherProperty->m_nSubtype ||
            pThisProperty->m_nCostTable != pOtherProperty->m_nCostTable ||
            pThisProperty->m_nCostValue != pOtherProperty->m_nCostValue ||
            pThisProperty->m_nParam1 != pOtherProperty->m_nParam1 ||
            pThisProperty->m_nParam1Value != pOtherProperty->m_nParam1Value ||
            pThisProperty->m_nUsesPerDay != pOtherProperty->m_nUsesPerDay ||
            pThisProperty->m_nUpgradeType != pOtherProperty->m_nUpgradeType)
        {
            return FALSE;
        }
    }

    for (nSecondPassiveProperty = 0;
         nSecondPassiveProperty < m_nPassiveProperties;
         nSecondPassiveProperty++)
    {
        pThisProperty = GetPassiveProperty(nSecondPassiveProperty);
        pOtherProperty = pItem->GetPassiveProperty(nSecondPassiveProperty);
        if (pThisProperty->m_nPropertyName != pOtherProperty->m_nPropertyName ||
            pThisProperty->m_nSubtype != pOtherProperty->m_nSubtype ||
            pThisProperty->m_nCostTable != pOtherProperty->m_nCostTable ||
            pThisProperty->m_nCostValue != pOtherProperty->m_nCostValue ||
            pThisProperty->m_nParam1 != pOtherProperty->m_nParam1 ||
            pThisProperty->m_nParam1Value != pOtherProperty->m_nParam1Value ||
            pThisProperty->m_nUsesPerDay != pOtherProperty->m_nUsesPerDay ||
            pThisProperty->m_nUpgradeType != pOtherProperty->m_nUpgradeType)
        {
            return FALSE;
        }
    }

    return TRUE;
}
// PC 0x0055C670 GOG 0x0055C790 Xbox 0x001ECF00
BOOL CSWSItem::MergeItem(CSWSItem* pItem)
{
    if (CompareItem(pItem))
    {
        CSWBaseItem* pBaseItem =
            g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType());
        if (m_nStackSize + pItem->GetStackSize() > pBaseItem->GetMaxStackSize())
        {
            int nOldStackSize = m_nStackSize;
            m_nStackSize = pBaseItem->GetMaxStackSize();
            pItem->m_nStackSize += nOldStackSize - pBaseItem->GetMaxStackSize();
            return FALSE;
        }

        m_nStackSize += pItem->GetStackSize();
        return TRUE;
    }

    return FALSE;
}
// PC 0x0055C6E0 GOG 0x0055C800 Xbox 0x001ECF80
int CSWSItem::GetCost()
{
    if (m_bPlotObject == TRUE)
    {
        return 0;
    }

#ifdef _XBOX
    if ((unsigned int)(m_nAddCost * GetBaseItem()->m_fCostMultiplier) > 1) return (unsigned int)(m_nAddCost * GetBaseItem()->m_fCostMultiplier);
#else
    if ((unsigned int)(GetBaseItem()->m_fCostMultiplier * (double)m_nAddCost) > 1) { return (int)(GetBaseItem()->m_fCostMultiplier * (double)m_nAddCost); }
#endif

    return 1;
}
// PC 0x0055C730 GOG 0x0055C850 Xbox 0x001ECFD0
unsigned long CSWSItem::GetDamageFlags()
{
    unsigned long nDamageFlags;
    int nBaseItem;
    CSWBaseItem* pBaseItem;

    nBaseItem = m_nBaseItem;
    pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem);
    if (pBaseItem == NULL)
    {
        return DAMAGE_TYPE_BLUDGEONING;
    }

    nDamageFlags = pBaseItem->m_nDamageFlags;
    if (nDamageFlags == 0)
    {
        return DAMAGE_TYPE_BLUDGEONING;
    }

    return nDamageFlags;
}
// PC 0x0055C760 GOG 0x0055C880 Xbox 0x001ED000
unsigned char CSWSItem::GetMinEquipLevel()
{
    CTwoDimArrays* pTables = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(pTables->m_pItemValues);
    C2DA* pItemValues = pTables->m_pItemValues;
    int nLevel;
    int nMaxSingleItemValue;

    for (nLevel = 0; nLevel < pItemValues->m_nNumRows; nLevel++)
    {
        pItemValues->GetINTEntry(nLevel, "MAXSINGLEITEMVALUE",
                                &nMaxSingleItemValue);
        if ((unsigned long)GetCost() <= (unsigned long)nMaxSingleItemValue)
        {
            break;
        }
    }

    unsigned char nRequiredLevel = nLevel;
    nRequiredLevel++;
    return nRequiredLevel;
}
// PC 0x0055C850 GOG 0x0055C970 Xbox 0x001ED0D0
void CSWSItem::SetIdentified(BOOL bIdentified)
{
    m_bIdentified = bIdentified;
}
// PC 0x0055C870 GOG 0x0055C990 Xbox 0x001ED0F0
CSWCItem* CSWSItem::GetClientItem()
{
    if (GetClientObject() != NULL)
    {
        return GetClientObject()->AsSWCItem();
    }

    return NULL;
}
// PC 0x0055C8A0 GOG 0x0055C9C0 Xbox 0x001ED120
unsigned char CSWSItem::GetUpgradableType(C2DA* pTable)
{
    EXOXBOXASSERT(pTable);
    unsigned char nType = UPGRADABLE_TYPE_NONE;
    if (m_nUpgradeLevel > 0)
    {
        unsigned char nItemType = GetBaseItem()->m_nItemType;
        if (nItemType == 0 || nItemType == 1 || nItemType == 2)
        {
            nType = UPGRADABLE_TYPE_MELEE;
        }
        else if (nItemType == 39 || nItemType == 40 || nItemType == 41)
        {
            nType = UPGRADABLE_TYPE_LIGHTSABER;
        }
        else if (nItemType == 3 || nItemType == 4 || nItemType == 5)
        {
            nType = UPGRADABLE_TYPE_BLASTER;
        }
        else if (nItemType >= 31 && nItemType <= 38)
        {
            nType = UPGRADABLE_TYPE_ARMOR;
        }
    }
    return nType;
}
// PC 0x0055C910 GOG 0x0055CA30 Xbox 0x001ED1A0
void CSWSItem::AddCNPCRequirements(CExoString& sString)
{
    CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
    if (pPartyTable != NULL && pPartyTable->GetInfluence(NPC_BAO_DUR) != -1)
    {
        int nBaseItem = m_nBaseItem;
        if (nBaseItem == BASE_ITEM_JEDI_ROBE || nBaseItem == BASE_ITEM_JEDI_KNIGHT_ROBE || nBaseItem == BASE_ITEM_JEDI_MASTER_ROBE ||
            nBaseItem == BASE_ITEM_SONIC_GRENADE_TYPE2 || nBaseItem == BASE_ITEM_ARMOR_ARMD_FLIGHT_SUIT || nBaseItem == BASE_ITEM_RESTRICTIVE_JEDI_ROBE ||
            nBaseItem == BASE_ITEM_ARMOR_ZEISON_SHA)
        {
            sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_CNPC_REQUIRED) + ":\n";
            sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_CNPC_REQUIREMENT) + "\n";
            sString = sString + "\n";
        }
    }
}
// PC 0x0055CB30 GOG 0x0055CC50 Xbox 0x001ED320
void CSWSItem::AddRangeProperties(CExoString& sString)
{
    CExoString sRange;
    BOOL bRanged = GetBaseItem()->m_nRangedWeapon > 0;
    if (bRanged > 0)
    {
#ifdef _XBOX
        float fRange = GetBaseItem()->m_fMaxAttackRange;
        sRange.Format("%s: %dm\n", g_pAppManager->GetClientExoApp()->GetGUIString(
            GUI_STRREF_ITEM_RANGE).CStr(), (int)fRange);
#else
        int nRange = (int)GetBaseItem()->m_fMaxAttackRange;
        sRange.Format("%s: %dm\n", g_pAppManager->GetClientExoApp()->GetGUIString(
            GUI_STRREF_ITEM_RANGE).CStr(), nRange);
#endif
        sString = sString + sRange + "\n";
    }
}
// PC 0x0055CC70 GOG 0x0055CD90 Xbox 0x001ED400
void CSWSItem::AddWeaponSizeProperties(CExoString& sString)
{
    char nWeaponSize = GetBaseItem()->m_nWeaponSize;
    if (nWeaponSize == 2)
    {
        CExoString sNewLine("\n\n");
        CClientExoApp* pClientExoApp;
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(0xA4A1) + sNewLine;
    }
}
// PC 0x0055CD50 GOG 0x0055CE70 Xbox 0x001ED490
void CSWSItem::GetDamageTypeString(unsigned long nDamageFlags,
                                   CExoString& sString)
{
    CClientExoApp* pClientExoApp;
    int nDamageTypes;

    nDamageTypes = 0;
    if (nDamageFlags & DAMAGE_TYPE_PHYSICAL_MASK)
    {
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_PHYSICAL);
        nDamageTypes = 1;
    }

    if (nDamageFlags & DAMAGE_TYPE_UNIVERSAL)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_UNIVERSAL);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_ACID)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_ACID);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_COLD)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_COLD);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_LIGHT_SIDE)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_LIGHT_SIDE);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_ELECTRICAL)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_ELECTRICAL);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_FIRE)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_FIRE);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_DARK_SIDE)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_DARK_SIDE);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_SONIC)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_SONIC);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_ION)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_ION);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_BLASTER)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_BLASTER);
        nDamageTypes++;
    }

    if (nDamageFlags & DAMAGE_TYPE_POISON)
    {
        if (nDamageTypes > 0)
        {
            sString = sString + ", ";
        }
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = sString + pClientExoApp->GetGUIString(GUI_STRREF_DAMAGE_POISON);
    }
}
// PC 0x0055D580 GOG 0x0055D6A0 Xbox 0x001EDA70
void CSWSItem::GetPropertyStrings(unsigned short nPropertyType,
                                 unsigned short nSubtype,
                                 unsigned short nCostValue,
                                 unsigned char nParam1Value,
                                 CExoString& sProperty, CExoString& sSubtype,
                                 CExoString& sCost, CExoString& sParam1,
                                 BOOL bPropertiesOnly)
{
    int nName = -1;
    bool bFailed;
    {
        CExoString sColumn("Name");
        C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
        bFailed = pTable->GetINTEntry(nPropertyType, sColumn, &nName) == FALSE;
    }
    if (bFailed)
        return;

    if (bPropertiesOnly)
    {
        switch (nName)
        {
        case GUI_STRREF_ITEM_PROPERTY_ATTRIBUTE_BONUS:
        case GUI_STRREF_ITEM_PROPERTY_DAMAGE_RESISTANCE:
        case GUI_STRREF_ITEM_PROPERTY_ATTRIBUTE_PENALTY:
        case GUI_STRREF_ITEM_PROPERTY_ALIGNMENT_LIMITATION:
        case GUI_STRREF_ITEM_PROPERTY_PC_RESTRICTION:
            nName = -1;
            break;
        case GUI_STRREF_ITEM_PROPERTY_DEFENSE_BONUS_VS_DAMAGE_TYPE:
            nName = GUI_STRREF_ITEM_PROPERTY_DEFENSE_VS_DAMAGE_SHORT;
            break;
        case GUI_STRREF_ITEM_PROPERTY_DAMAGE_BONUS:
            nName = GUI_STRREF_ITEM_PROPERTY_DAMAGE_SHORT;
            break;
        case GUI_STRREF_ITEM_PROPERTY_DAMAGE_BONUS_VS_ALIGNMENT:
            nName = GUI_STRREF_ITEM_PROPERTY_DAMAGE_VS_ALIGNMENT_SHORT;
            break;
        case GUI_STRREF_ITEM_PROPERTY_DAMAGE_IMMUNITY:
            nName = GUI_STRREF_ITEM_PROPERTY_IMMUNITY;
            break;
        case GUI_STRREF_ITEM_PROPERTY_ATTACK_BONUS:
            nName = GUI_STRREF_ITEM_PROPERTY_ATTACK_SHORT;
            break;
        }
    }
    if (nName != -1)
    {
        sProperty = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
    }

    CExoString sSubTypeResRef;
    CExoString sCostTableResRef;
    int nTable;

    bool bSuccess;
    {
        CExoString sColumn("SubTypeResRef");
        C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
        bSuccess = pTable->GetCExoStringEntry(
            nPropertyType, sColumn, &sSubTypeResRef) == TRUE;
    }
    if (bSuccess)
    {
        C2DA* pSubtypeTable = new C2DA(sSubTypeResRef, FALSE);
        if (!pSubtypeTable->Load2DArray())
            return;
        pSubtypeTable->GetINTEntry(nSubtype, "Name", &nName);
        if (bPropertiesOnly)
        {
            switch (nName)
            {
            case 0:
                nName = -1;
                break;
            case GUI_STRREF_ITEM_SUBTYPE_LIGHT_SIDE:
                nName = -1;
                break;
            case GUI_STRREF_ITEM_SUBTYPE_DARK_SIDE:
                nName = -1;
                break;
            case GUI_STRREF_ITEM_SUBTYPE_BLUDGEONING:
            case GUI_STRREF_ITEM_SUBTYPE_COMBAT_BLUDGEONING:
                nName = -1;
                sProperty = "";
                return;
            case GUI_STRREF_ITEM_SUBTYPE_PIERCING:
            case GUI_STRREF_ITEM_SUBTYPE_COMBAT_PIERCING:
                nName = -1;
                sProperty = "";
                return;
            case GUI_STRREF_ITEM_SUBTYPE_SLASHING:
            case GUI_STRREF_ITEM_SUBTYPE_COMBAT_SLASHING:
                nName = GUI_STRREF_DAMAGE_PHYSICAL;
                break;
            }
        }
        sSubtype = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
        delete pSubtypeTable;
    }

    if (nCostValue != CSWItemProperty::COST_VALUE_NONE)
    {
        {
            CExoString sColumn("CostTableResRef");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
            bSuccess = pTable->GetINTEntry(nPropertyType, sColumn, &nTable) == TRUE;
        }
        if (bSuccess)
        {
            C2DA* pCostTable = g_pRules->Get2DArrays()->GetIPRPCostTable(nTable);
            pCostTable->GetINTEntry(nCostValue, "Name", &nName);
            if (nName > 0)
            {
                sCost = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
            }
        }
    }

    if (nParam1Value != CSWItemProperty::PARAM1_VALUE_NONE)
    {
        {
            CExoString sColumn("Param1ResRef");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
            bSuccess = pTable->GetINTEntry(nPropertyType, sColumn, &nTable) == TRUE;
        }
        if (bSuccess)
        {
            {
                CExoString sColumn("Name");
                g_pRules->Get2DArrays()->GetIPRPParamTable(nTable)->GetINTEntry(
                    nParam1Value, sColumn, &nName);
            }
            sParam1 = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
        }
        else
        {
            {
                CExoString sColumn("SubTypeResRef");
                C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
                bSuccess = pTable->GetCExoStringEntry(
                    nPropertyType, sColumn, &sSubTypeResRef) == TRUE;
            }
            if (!bSuccess)
                return;
            C2DA* pSubtypeTable = new C2DA(sSubTypeResRef, FALSE);
            if (!pSubtypeTable->Load2DArray())
            {
                delete pSubtypeTable;
                return;
            }
            {
                if (pSubtypeTable->GetINTEntry(nSubtype, "Param1ResRef", &nTable) == TRUE)
                {
                    g_pRules->Get2DArrays()->GetIPRPParamTable(nTable)->GetINTEntry(
                        nParam1Value, "Name", &nName);
                    sParam1 = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
                }
            }
            delete pSubtypeTable;
        }
    }
}
// PC 0x0055DC70 GOG 0x0055DD90 Xbox 0x001EE040
void CSWSItem::GetPropertyDamageRange(unsigned short nCostValue,
                                     int& nMinDamage, int& nMaxDamage)
{
    int nNumDice = 0;
    int nDie = 0;
    bool bSuccess;
    CTwoDimArrays* pTables;
    C2DA* pTable;

    {
        CExoString sColumn("NumDice");
        pTables = g_pRules->m_p2DArrays;
        pTable = pTables->m_pIPRPDamage;
        bSuccess = pTable->GetINTEntry(nCostValue, sColumn, &nNumDice) == TRUE;
    }
    if (bSuccess)
    {
        if (nNumDice == 0)
        {
            nMinDamage = 1;
            nMaxDamage = nCostValue;
        }
        else
        {
            {
                CExoString sColumn("Die");
                pTables = g_pRules->m_p2DArrays;
                pTable = pTables->m_pIPRPDamage;
                pTable->GetINTEntry(nCostValue, sColumn, &nDie);
            }
            nMinDamage = nNumDice;
            nMaxDamage = nNumDice * nDie;
        }
    }
    else
    {
        nMinDamage = nCostValue;
        nMaxDamage = nCostValue;
    }
}
void CSWSItem::GetPropertyChanceDurationDC(unsigned short nCostValue,  // PC 0x0055DDC0 GOG 0x0055DEE0 Xbox 0x001EE130
                                         unsigned char nParam1Value,
                                         int& nEffectChance,
                                         int& nDurationRounds, int& nDC)
{
    int nValue;
    CTwoDimArrays* pTables;
    C2DA* pTable;

    {
        CExoString sColumn("EffectChance");
        pTables = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pTables->m_pOnHitDuration);
        pTable = pTables->m_pOnHitDuration;
        pTable->GetINTEntry(nParam1Value, sColumn, &nValue);
    }
    nEffectChance = nValue;

    {
        CExoString sColumn("DurationRounds");
        pTables = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pTables->m_pOnHitDuration);
        pTable = pTables->m_pOnHitDuration;
        pTable->GetINTEntry(nParam1Value, sColumn, &nValue);
    }
    nDurationRounds = nValue;

    {
        CExoString sColumn("Value");
        pTables = g_pRules->m_p2DArrays;
        pTables->GetIPRPCostTable(CTwoDimArrays::IPRP_COST_TABLE_DC)->GetINTEntry(
            nCostValue, sColumn, &nValue);
    }
    nDC = nValue;
}

// PC 0x0055DF00 GOG 0x0055E020 Xbox 0x001EE230
void CSWSItem::PowerItem(BOOL bPower, BOOL bAnimate, BOOL bSilent)
{
    CSWCItem* pClientItem = GetClientItem();
    if (pClientItem != NULL)
    {
        pClientItem->PowerItem(bPower, FALSE, TRUE, FALSE);
    }
}
// PC 0x0055DF40 GOG 0x0055E060 Xbox 0x001EE270
BOOL CSWSItem::GetExistsHigherValuedProperty(unsigned short nPropertyType,
                                             unsigned short nSubtype,
                                             unsigned short nCostValue)
{
    int nPassiveProperties;
    int nProperty;
    CSWItemProperty* pItemProperty;

    nPassiveProperties = m_nPassiveProperties;
    for (nProperty = 0; nProperty < nPassiveProperties; nProperty++)
    {
        pItemProperty = GetPassiveProperty(nProperty);
        if (pItemProperty != NULL &&
            (pItemProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((1 << pItemProperty->m_nUpgradeType) & m_nUpgrades)) &&
            pItemProperty->m_nPropertyName == nPropertyType &&
            pItemProperty->m_nSubtype == nSubtype &&
            pItemProperty->m_nCostValue > nCostValue)
        {
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x0055DFC0 GOG 0x0055E0E0 Xbox 0x001EE2F0
BOOL CSWSItem::IsLightsaber()
{
    int nBaseItem;
    BOOL bResult;

    nBaseItem = m_nBaseItem;
    bResult = FALSE;
    if (nBaseItem == BASE_ITEM_LIGHTSABER ||
        nBaseItem == BASE_ITEM_DOUBLE_BLADED_LIGHTSABER ||
        nBaseItem == BASE_ITEM_SHORT_LIGHTSABER)
    {
        bResult = TRUE;
    }

    return bResult;
}
// PC 0x0055DFE0 GOG 0x0055E100 Xbox 0x001EE310
CResRef CSWSItem::GetIcon()
{
    CSWBaseItem* pBaseItem = GetBaseItem();

    if (pBaseItem == NULL)
    {
        return CResRef("");
    }

    if (pBaseItem->m_nModelType != 0)
    {
        return pBaseItem->GetIconResRef((unsigned char)m_nTextureVar, 'm');
    }

    return pBaseItem->GetIconResRef((unsigned char)m_nModelVariation, 'm');
}
// PC 0x0055E040 GOG 0x0055E160 Xbox 0x001EE370
void CSWSItem::AddUpgrade(CSWSItem* pUpgrade, unsigned long nSlot)
{
    if (pUpgrade != NULL)
    {
        int nUpgradeProperties = pUpgrade->m_nPassiveProperties;
        int nOldProperties = m_nPassiveProperties;
        int nNewProperties = nOldProperties + nUpgradeProperties;
        CSWItemProperty* pOldProperties = new CSWItemProperty[nNewProperties];
        memcpy(pOldProperties, m_pPassiveProperties,
               nOldProperties * sizeof(CSWItemProperty));
        SetNumPassiveProperties(nNewProperties);
        memcpy(m_pPassiveProperties, pOldProperties,
               nOldProperties * sizeof(CSWItemProperty));
        delete[] pOldProperties;
        memcpy(&m_pPassiveProperties[nNewProperties - nUpgradeProperties],
               pUpgrade->m_pPassiveProperties,
               nUpgradeProperties * sizeof(CSWItemProperty));
        for (int nProperty = nOldProperties; nProperty < nNewProperties;
             nProperty++)
        {
            GetPassiveProperty(nProperty)->m_nPropUpgrade = (unsigned short)(nSlot + 1);
        }
    }
}
// PC 0x0055E140 GOG 0x0055E260 Xbox 0x001EE470
void CSWSItem::RemoveUpgrade(CSWSItem* pUpgrade, unsigned long nSlot)
{
    int nUpgradeProperties = pUpgrade->m_nPassiveProperties;
    int nOldProperties = m_nPassiveProperties;
    int nNewProperties = nOldProperties - nUpgradeProperties;
    CSWItemProperty* pNewProperties = new CSWItemProperty[nNewProperties];
    int nNextProperty = 0;
    for (int nProperty = 0; nProperty < nOldProperties; nProperty++)
    {
        BOOL bUpgrade = FALSE;
        CSWItemProperty* pProperty = &m_pPassiveProperties[nProperty];
        for (int nUpgrade = 0; nUpgrade < nUpgradeProperties; nUpgrade++)
        {
            if (pProperty->m_nPropUpgrade == nSlot + 1)
            {
                bUpgrade = TRUE;
            }
        }
        if (!bUpgrade)
        {
            memcpy(&pNewProperties[nNextProperty], pProperty, sizeof(CSWItemProperty));
            nNextProperty++;
        }
    }
    SetNumPassiveProperties(nNewProperties);
    if (m_pPassiveProperties != NULL)
    {
        memcpy(m_pPassiveProperties, pNewProperties,
               nNewProperties * sizeof(CSWItemProperty));
    }
    delete[] pNewProperties;
}
// PC 0x0055E270 GOG 0x0055E390 Xbox 0x001EE5A0
CExoString CSWSItem::GetPropertiesOnlyDescription()
{
    CExoString sDescription;
    int nLines = 0;
    for (int nProperty = 0; nProperty < m_nPassiveProperties && nLines < 5;
         nProperty++)
    {
        CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
        if (pProperty != NULL)
        {
            CExoString sProperty;
            CExoString sSubtype;
            CExoString sCost;
            CExoString sParam1;
            CExoString sParam1Value;
            unsigned short nCostValue = pProperty->m_nCostValue;
            unsigned short nSubtype = pProperty->m_nSubtype;
            unsigned short nPropertyType = pProperty->m_nPropertyName;
            GetPropertyStrings(nPropertyType, nSubtype, nCostValue,
                               CSWItemProperty::PARAM1_VALUE_NONE, sProperty,
                               sSubtype, sCost, sParam1, TRUE);
            if (sProperty.m_sString != NULL && sProperty.m_sString[0] != 0)
            {
                sDescription = sDescription + sProperty;
            }
            if (sCost.m_sString != NULL)
            {
                if (sCost.m_sString[0] != 0 && sProperty.m_sString != NULL &&
                    sProperty.m_sString[0] != 0)
                {
                    if (sProperty[strlen(sProperty.m_sString) - 1] == '+')
                    {
                        sDescription = sDescription + sCost;
                    }
                    else
                    {
                        sDescription = sDescription + ": " + sCost;
                    }
                }
                if (sCost.m_sString != NULL && sCost.m_sString[0] != 0 &&
                    (sProperty.m_sString == NULL || sProperty.m_sString[0] == 0))
                {
                    sDescription = sDescription + sCost;
                }
            }
            if (sProperty.m_sString != NULL && sProperty.m_sString[0] != 0 &&
                sCost.m_sString != NULL && sCost.m_sString[0] != 0 &&
                sSubtype.m_sString != NULL && sSubtype.m_sString[0] != 0)
            {
                sDescription = sDescription + ", " + sSubtype;
            }
            if (sProperty.m_sString != NULL && sProperty.m_sString[0] != 0 &&
                (sCost.m_sString == NULL || sCost.m_sString[0] == 0) &&
                sSubtype.m_sString != NULL && sSubtype.m_sString[0] != 0)
            {
                sDescription = sDescription + ": " + sSubtype;
            }
            if ((sProperty.m_sString == NULL || sProperty.m_sString[0] == 0) &&
                sCost.m_sString != NULL && sCost.m_sString[0] != 0 &&
                sSubtype.m_sString != NULL && sSubtype.m_sString[0] != 0)
            {
                sDescription = sDescription + " " + sSubtype;
            }
            if ((sProperty.m_sString == NULL || sProperty.m_sString[0] == 0) &&
                (sCost.m_sString == NULL || sCost.m_sString[0] == 0) &&
                sSubtype.m_sString != NULL && sSubtype.m_sString[0] != 0)
            {
                sDescription = sDescription + sSubtype;
            }
            if ((sProperty.m_sString != NULL && sProperty.m_sString[0] != 0) ||
                (sCost.m_sString != NULL && sCost.m_sString[0] != 0) ||
                (sSubtype.m_sString != NULL && sSubtype.m_sString[0] != 0))
            {
                sDescription = sDescription + "\n";
                nLines++;
            }
        }
    }
    return sDescription;
}
// PC 0x0055E950 GOG 0x0055EAC0 Xbox 0x001EEAA0
int CSWSItem::AddToArea(CSWSArea* pArea, float fX, float fY, float fZ,
                        BOOL bRunScripts)
{
    if (NWSITEM_DEBUG)
    {
        EXOLOG("CSWSItem::AddToArea() passive %d\n", GetPassiveProperties());
    }
    Vector vPosition(fX, fY, fZ);
    int result;

    RemoveFromArea();
    result = (int)pArea;
    if (pArea != NULL)
    {
        SetArea(pArea);
        SetPosition(vPosition, FALSE, TRUE, FALSE);
        result = GetArea()->AddObjectToArea(m_nId, bRunScripts);
    }

    return result;
}
// PC 0x0055E9C0 GOG 0x0055EB30 Xbox 0x001EEB20
BOOL CSWSItem::SaveItemProperties(CResGFF* pRes, CResStruct* pStruct)
{
    CResList list;
    CResStruct propertyStruct;
    CSWItemProperty* pItemProperty;
    int nProperty;

    pRes->AddList(&list, pStruct, "PropertiesList");
    for (nProperty = 0; nProperty < m_nActiveProperties; nProperty++)
    {
        pRes->AddListElement(&propertyStruct, &list, nProperty);
        pItemProperty = GetActiveProperty(nProperty);
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->GetPropertyType(),
                             "PropertyName");
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->m_nSubtype,
                             "Subtype");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nCostTable,
                             "CostTable");
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->m_nCostValue,
                             "CostValue");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nParam1,
                             "Param1");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nParam1Value,
                             "Param1Value");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nChanceAppear,
                             "ChanceAppear");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nUsesPerDay,
                             "UsesPerDay");
        pRes->WriteFieldBYTE(&propertyStruct,
                             pItemProperty->m_bUseable,
                             "Useable");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nUpgradeType,
                             "UpgradeType");
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->m_nPropUpgrade,
                             "PropUpgrade");
    }

    for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
    {
        pRes->AddListElement(&propertyStruct, &list,
                             nProperty + m_nActiveProperties);
        pItemProperty = GetPassiveProperty(nProperty);
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->GetPropertyType(),
                             "PropertyName");
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->m_nSubtype,
                             "Subtype");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nCostTable,
                             "CostTable");
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->m_nCostValue,
                             "CostValue");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nParam1,
                             "Param1");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nParam1Value,
                             "Param1Value");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nChanceAppear,
                             "ChanceAppear");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nUsesPerDay,
                             "UsesPerDay");
        pRes->WriteFieldBYTE(&propertyStruct,
                             pItemProperty->m_bUseable,
                             "Useable");
        pRes->WriteFieldBYTE(&propertyStruct, pItemProperty->m_nUpgradeType,
                             "UpgradeType");
        pRes->WriteFieldWORD(&propertyStruct, pItemProperty->m_nPropUpgrade,
                             "PropUpgrade");
    }

    return TRUE;
}
// PC 0x0055ECC0 GOG 0x0055EE30 Xbox 0x001EEE20
unsigned short CSWSItem::GetUsedActivePropertyUsesLeft(unsigned char nPropertyIndex)
{
    unsigned short nUsesLeft = 0;
    CSWItemProperty* pItemProperty = GetActiveProperty(nPropertyIndex);
    if (pItemProperty != NULL &&
        pItemProperty->GetPropertyType() == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
    {
        switch (pItemProperty->m_nCostValue)
        {
        case CSWItemProperty::ACTIVATE_ITEM_SINGLE_USE:
            if ((unsigned char)pItemProperty->m_bUseable)
                nUsesLeft = (unsigned char)m_nStackSize;
            break;
        case CSWItemProperty::ACTIVATE_ITEM_5_CHARGES:
            if ((unsigned char)pItemProperty->m_bUseable && m_nCharges > 0)
                nUsesLeft = m_nCharges / 5;
            break;
        case CSWItemProperty::ACTIVATE_ITEM_4_CHARGES:
            if ((unsigned char)pItemProperty->m_bUseable && m_nCharges > 0)
                nUsesLeft = m_nCharges / 4;
            break;
        case CSWItemProperty::ACTIVATE_ITEM_3_CHARGES:
            if ((unsigned char)pItemProperty->m_bUseable && m_nCharges > 0)
                nUsesLeft = m_nCharges / 3;
            break;
        case CSWItemProperty::ACTIVATE_ITEM_2_CHARGES:
            if ((unsigned char)pItemProperty->m_bUseable && m_nCharges > 0)
                nUsesLeft = m_nCharges / 2;
            break;
        case CSWItemProperty::ACTIVATE_ITEM_1_CHARGE:
            if ((unsigned char)pItemProperty->m_bUseable)
            {
                int nCharges = m_nCharges;
                if (nCharges > 0)
                    nUsesLeft = nCharges;
            }
            break;
        case CSWItemProperty::ACTIVATE_ITEM_1_USE_PER_DAY:
        case CSWItemProperty::ACTIVATE_ITEM_2_USES_PER_DAY:
        case CSWItemProperty::ACTIVATE_ITEM_3_USES_PER_DAY:
        case CSWItemProperty::ACTIVATE_ITEM_4_USES_PER_DAY:
        case CSWItemProperty::ACTIVATE_ITEM_5_USES_PER_DAY:
            if ((unsigned char)pItemProperty->m_bUseable && pItemProperty->m_nUsesPerDay > 0)
                nUsesLeft = pItemProperty->m_nUsesPerDay;
            break;
        case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_1_MINUTE:
        case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_2_MINUTES:
        case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_3_MINUTES:
        case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_4_MINUTES:
        case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_5_MINUTES:
            if ((unsigned char)pItemProperty->m_bUseable)
                nUsesLeft = 1;
            break;
        }
    }
    return nUsesLeft;
}
// PC 0x0055EE50 GOG 0x0055EFC0 Xbox 0x001EEFA0
int CSWSItem::RestoreUsedActiveProperties(BOOL bRestoreAll)
{
    int nActiveProperties;
    int nProperty;
    CSWItemProperty* pItemProperty;

    nActiveProperties = m_nActiveProperties;
    for (nProperty = 0; nProperty < nActiveProperties; nProperty++)
    {
        pItemProperty = GetActiveProperty(nProperty);
        if (pItemProperty != NULL && pItemProperty->GetPropertyType() == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM &&
            (!bRestoreAll || pItemProperty->m_nUsesPerDay == 0xFF))
        {
            switch (pItemProperty->m_nCostValue)
            {
            case CSWItemProperty::ACTIVATE_ITEM_1_USE_PER_DAY:
                pItemProperty->m_nUsesPerDay = 1;
                break;
            case CSWItemProperty::ACTIVATE_ITEM_2_USES_PER_DAY:
                pItemProperty->m_nUsesPerDay = 2;
                break;
            case CSWItemProperty::ACTIVATE_ITEM_3_USES_PER_DAY:
                pItemProperty->m_nUsesPerDay = 3;
                break;
            case CSWItemProperty::ACTIVATE_ITEM_4_USES_PER_DAY:
                pItemProperty->m_nUsesPerDay = 4;
                break;
            case CSWItemProperty::ACTIVATE_ITEM_5_USES_PER_DAY:
                pItemProperty->m_nUsesPerDay = 5;
                break;
            }
            pItemProperty->m_bUseable = TRUE;
        }
        nActiveProperties = m_nActiveProperties;
    }

    return nActiveProperties;
}
// PC 0x0055EEF0 GOG 0x0055F060 Xbox 0x001EF040
BOOL CSWSItem::GetPropertyByTypeExists(unsigned short nPropertyType,
                                       unsigned short nSubtype)
{
    int nActiveProperties;
    int nProperty;
    CSWItemProperty* pItemProperty;
    int nPassiveProperties;

    nActiveProperties = m_nActiveProperties;
    for (nProperty = 0; nProperty < nActiveProperties; nProperty++)
    {
        pItemProperty = GetActiveProperty(nProperty);
        if ((pItemProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((1 << pItemProperty->m_nUpgradeType) & m_nUpgrades)) &&
            GetActiveProperty(nProperty)->GetPropertyType() == nPropertyType &&
            (nSubtype == 0 ||
             GetActiveProperty(nProperty)->GetSubtype() == nSubtype))
        {
            return TRUE;
        }
        nActiveProperties = m_nActiveProperties;
    }

    nPassiveProperties = m_nPassiveProperties;
    for (nProperty = 0; nProperty < nPassiveProperties; nProperty++)
    {
        pItemProperty = GetPassiveProperty(nProperty);
        if ((pItemProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((1 << pItemProperty->m_nUpgradeType) & m_nUpgrades)) &&
            GetPassiveProperty(nProperty)->GetPropertyType() == nPropertyType &&
            (nSubtype == 0 ||
             GetPassiveProperty(nProperty)->GetSubtype() == nSubtype))
        {
            return TRUE;
        }
        nPassiveProperties = m_nPassiveProperties;
    }

    return FALSE;
}
// PC 0x0055F040 GOG 0x0055F1B0 Xbox 0x001EF190
CItemRepository::~CItemRepository()
{
}
// PC 0x0055F060 GOG 0x0055F1D0 Xbox 0x001EF1B0
int CItemRepository::FindItemWithBaseItemType(unsigned char nItemType, int nIndex)
{
    int nItem;
    int nMatches = 0;
    OBJECT_ID oidItem;
    CSWSItem* pItem;
    CSWBaseItem* pBaseItem;
    CItemRepository* pRepository;
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidFound;

    for (nItem = 0; nItem < m_lstItems.num; nItem++)
    {
        oidItem = m_lstItems[nItem];
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            pRepository = pItem->m_pItemRepository;
            if (pRepository != NULL)
            {
                oidFound = pRepository->FindItemWithBaseItemType(nItemType, nIndex);
                if (oidFound != OBJECT_INVALID)
                {
                    return oidFound;
                }
            }

            pBaseItem = pItem->GetBaseItem();
            if (pBaseItem->m_nItemType == nItemType && nMatches == nIndex)
            {
                return oidItem;
            }
            pBaseItem = pItem->GetBaseItem();
            if (pBaseItem->m_nItemType == nItemType && nMatches != nIndex)
            {
                nMatches++;
            }
        }
    }

    return OBJECT_INVALID;
}
// PC 0x0055F130 GOG 0x0055F2A0 Xbox 0x001EF280
OBJECT_ID CItemRepository::FindItemWithTag(const CExoString& sTag)
{
    int nItem;
    CItemRepository* pRepository;
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidItem;

    for (nItem = 0; nItem < m_lstItems.num; nItem++)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServerExoApp->GetItemByGameObjectID(m_lstItems[nItem]);
        if (pItem != NULL)
        {
            if (pItem->m_sTag == sTag)
            {
                return pItem->m_nId;
            }

            pRepository = pItem->m_pItemRepository;
            if (pRepository != NULL)
            {
                oidItem = pRepository->FindItemWithTag(sTag);
                if (oidItem != OBJECT_INVALID)
                {
                    return oidItem;
                }
            }
        }
    }

    return OBJECT_INVALID;
}
// PC 0x0055F1A0 GOG 0x0055F310 Xbox 0x001EF2F0
BOOL CItemRepository::GetItemInRepository(CSWSItem* pItem, BOOL bCheckContainers)
{
    CServerExoApp* pServerExoApp;
    CSWSItem* pRepositoryItem;
    CItemRepository* pSubRepository;

    for (int i = 0; i < m_lstItems.num; i++)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pRepositoryItem =
            pServerExoApp->GetItemByGameObjectID(m_lstItems[i]);
        if (pItem == pRepositoryItem)
        {
            return TRUE;
        }

        if (bCheckContainers && pRepositoryItem != NULL)
        {
            int nBaseItem = pRepositoryItem->GetBaseItemType();
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem);
            if (pBaseItem != NULL && pBaseItem->m_bContainer)
            {
                pSubRepository = pRepositoryItem->m_pItemRepository;
                if (pSubRepository != NULL &&
                    pSubRepository->GetItemInRepository(pItem, bCheckContainers))
                {
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}
// PC 0x0055F230 GOG 0x0055F3A0 Xbox 0x001EF380
BOOL CItemRepository::RemoveItem(CSWSItem* pItem)
{
    if (pItem != NULL)
    {
        for (int nItem = 0; nItem < m_lstItems.num; nItem++)
        {
            if (pItem->m_nId == m_lstItems.element[nItem])
            {
                m_lstItems.DelIndex(nItem);
                if (pItem->m_bNewItem)
                {
                    m_nNewItems--;
                    pItem->m_bNewItem = 0;
                }

                return TRUE;
            }
        }
    }

    return FALSE;
}
// PC 0x0055F2B0 GOG 0x0055F420 Xbox 0x001EF400
void CItemRepository::ClearNewItems(CExoArrayList<OBJECT_ID>& lstNewItems)
{
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    for (int i = lstNewItems.num - 1; i >= 0; i--)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pItem = pServerExoApp->GetItemByGameObjectID(lstNewItems.element[i]);
        if (pItem != NULL)
        {
            pItem->m_bNewItem = 0;
            m_nNewItems--;
            lstNewItems.DelIndex(i);
        }
    }
}
// PC 0x0055F310 GOG 0x0055F480 Xbox 0x001EF460
int CItemRepository::GetMatchingItemCount(CSWSItem* pItem)
{
    int nIndex = 0;
    CSWSItem* pMatch = NULL;
    BOOL bFound = FALSE;
    for (nIndex = 0; nIndex < m_lstItems.num; nIndex++)
    {
        OBJECT_ID oidItem = m_lstItems[nIndex];
        pMatch = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
        if (pMatch != NULL && pMatch->GetBaseItemType() == pItem->GetBaseItemType() &&
            pMatch->m_nModelVariation == pItem->m_nModelVariation &&
            pItem->CompareItem(pMatch))
        {
            bFound = TRUE;
            break;
        }
    }
    int nCount = 0;
    if (bFound)
    {
        if (pMatch->m_bInfinite != 0)
        {
            nCount = -1;
        }
        else
        {
            nCount = pMatch->m_nStackSize;
        }
    }
    return nCount;
}
// PC 0x0055F3B0 GOG 0x0055F520 Xbox 0x001EF500
CSWSItem* CItemRepository::ItemListGetItem(int nIndex)
{
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    if (nIndex < 0 || nIndex >= m_lstItems.num)
    {
        return NULL;
    }

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(m_lstItems[nIndex]);
    return pItem;
}
// PC 0x0055F3E0 GOG 0x0055F550 Xbox 0x001EF530
OBJECT_ID CItemRepository::ItemListGetItemObjectID(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_lstItems.num)
    {
        return OBJECT_INVALID;
    }

    return m_lstItems[nIndex];
}
// PC 0x0055F400 GOG 0x0055F570 Xbox 0x001EF550
int CItemRepository::CalculateContentsWeight()
{
    int nItems = m_lstItems.num;
    int nWeight = 0;

    for (int i = 0; i < nItems; i++)
    {
        CSWSItem* pItem = ItemListGetItem(i);
        if (pItem != NULL)
        {
            nWeight += pItem->GetWeight();
        }

        nItems = m_lstItems.num;
    }

    return nWeight;
}
// PC 0x0055F450 GOG 0x0055F5C0 Xbox 0x001EF5A0
int CItemRepository::SetParentId(OBJECT_ID oidParent)
{
    int nItems;
    int i;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    m_oidOwner = oidParent;
    nItems = m_lstItems.num;
    for (i = 0; i < nItems; i++)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pItem = pServerExoApp->GetItemByGameObjectID(m_lstItems[i]);
        if (pItem != NULL)
        {
            pItem->SetPossessor(m_oidOwner, FALSE, FALSE, OBJECT_INVALID);
        }

        nItems = m_lstItems.num;
    }

    return nItems;
}
// PC 0x0055F4A0 GOG 0x0055F610 Xbox 0x001EF5F0
void CSWSItem::OpenInventory(OBJECT_ID oidOpener)
{
    if (NWSITEM_DEBUG)
    {
        EXOLOG("CSWSItem::OpenInventory() passive %d\n", GetPassiveProperties());
    }
    if (m_bInventoryOpen != 0)
        return;

    BOOL bIsContainer = g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_bContainer;
    if (bIsContainer)
    {
        CSWSPlayer* pPlayer =
            g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidOpener);
        if (pPlayer != NULL)
        {
            unsigned int nItemCount = m_pItemRepository->m_lstItems.num;
            BOOL bHasItems = nItemCount > 0;
            OBJECT_ID oidObject = GetId();
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerToPlayerGuiContainerObject_Open(
                    pPlayer, oidObject, bHasItems);
        }

        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OPEN;
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidOpener, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        m_bInventoryOpen = 1;
    }
}
// PC 0x0055F5A0 GOG 0x0055F710 Xbox 0x001EF6C0
int CSWSItem::GetWeight()
{
    CItemRepository* pRepository = m_pItemRepository;
    int nWeight;
    int nStackSize;

    if (pRepository != NULL)
    {
        return m_nWeight + pRepository->CalculateContentsWeight();
    }

    nStackSize = m_nStackSize;
    nWeight = m_nWeight;
    if (nStackSize > 1)
    {
        nWeight *= nStackSize;
    }

    return nWeight;
}
// PC 0x0055F5D0 GOG 0x0055F740 Xbox 0x001EF6F0
void CSWSItem::GetSortedPropertyStrings(CExoArrayList<CExoString>& aStrings,
                                        CExoString& sString)
{
    if (aStrings.num != 0)
    {
        CExoString sColon(":\n");
        CClientExoApp* pClientExoApp;
        pClientExoApp = g_pAppManager->GetClientExoApp();
        sString = pClientExoApp->GetGUIString(
            CClientExoApp::GUI_STRREF_ITEM_PROPERTY_HEADING) + sColon;
    }

    while (aStrings.num != 0)
    {
        int nLowest = 0;
        for (int i = 1; i < aStrings.num; i++)
        {
            if (aStrings.element[i] < aStrings.element[nLowest])
            {
                nLowest = i;
            }
        }

        sString = sString + aStrings.element[nLowest] + "\n";
        aStrings.DelIndex(nLowest);
    }
}

inline int CSWBaseItem::GetRequiredFeatCount()
{
    return m_nRequiredFeatCount;
}
// PC 0x0055F790 GOG 0x0055F900 Xbox 0x001EF850
void CSWSItem::AddFeatRequirements(CExoString& sString)
{
    BOOL bHeadingAdded = FALSE;
    CExoString sFeat;
    CExoString sFeatType;
    CExoString sFeatName;
    int nArmourFeat = CSWFeat::FEAT_ARMOUR_PROF_LIGHT;
    int nFeat;
    int nName;
    int nColon;
    CSWItemProperty* pProperty;

    for (int i = 0; i < GetBaseItem()->GetRequiredFeatCount(); i++)
    {
        if (GetBaseItem()->GetRequiredFeat(i) == CSWFeat::FEAT_ARMOUR_PROF_MEDIUM &&
            nArmourFeat == CSWFeat::FEAT_ARMOUR_PROF_LIGHT)
            nArmourFeat = CSWFeat::FEAT_ARMOUR_PROF_MEDIUM;
        if (GetBaseItem()->GetRequiredFeat(i) == CSWFeat::FEAT_ARMOUR_PROF_HEAVY &&
            (nArmourFeat == CSWFeat::FEAT_ARMOUR_PROF_LIGHT ||
             nArmourFeat == CSWFeat::FEAT_ARMOUR_PROF_MEDIUM))
            nArmourFeat = CSWFeat::FEAT_ARMOUR_PROF_HEAVY;
    }

    for (i = 0; i < GetBaseItem()->GetRequiredFeatCount(); i++)
    {
        nFeat = GetBaseItem()->GetRequiredFeat(i);
        if (nFeat > 0 &&
            ((nFeat != CSWFeat::FEAT_ARMOUR_PROF_LIGHT &&
              nFeat != CSWFeat::FEAT_ARMOUR_PROF_MEDIUM &&
              nFeat != CSWFeat::FEAT_ARMOUR_PROF_HEAVY) || nFeat == nArmourFeat))
        {
            if (!bHeadingAdded)
            {
                sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                    CClientExoApp::GUI_STRREF_FEATS_REQUIRED) + ":\n";
                bHeadingAdded = TRUE;
            }
            {
                CExoString sColumn("NAME");
#ifdef _XBOX
                CTwoDimArrays* pArraysForFeat = g_pRules->Get2DArrays();
                EXOXBOXASSERT(pArraysForFeat->m_pFeat);
                C2DA* pFeatTable = pArraysForFeat->m_pFeat;
#else
                C2DA* pFeatTable = g_pRules->Get2DArrays()->m_pFeat;
#endif
                pFeatTable->GetINTEntry(nFeat, sColumn, &nName);
            }
            sFeat = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
            nColon = sFeat.Find(':');
            if (nColon != -1)
            {
                sFeatType = sFeat.Left(nColon);
                sFeatName = sFeat.Right(sFeat.GetLength() - nColon - 1);
                sFeat = CExoString(sFeatType) + " - " + CExoString(sFeatName);
            }
            sString = sString + sFeat + "\n";
        }
    }

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_FEAT))
    {
        for (i = 0; i < m_nPassiveProperties; i++)
        {
            pProperty = GetPassiveProperty(i);
            if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((CSWSItem::UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_FEAT)
            {
                nFeat = pProperty->GetSubtype();
                if (nFeat > 0)
                {
                    if (!bHeadingAdded)
                    {
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                            CClientExoApp::GUI_STRREF_FEATS_REQUIRED) + ":\n";
                        bHeadingAdded = TRUE;
                    }
                    {
                        CExoString sColumn("NAME");
#ifdef _XBOX
                        CTwoDimArrays* pArraysForFeat = g_pRules->Get2DArrays();
                        EXOXBOXASSERT(pArraysForFeat->m_pFeat);
                        C2DA* pFeatTable = pArraysForFeat->m_pFeat;
#else
                        C2DA* pFeatTable = g_pRules->Get2DArrays()->m_pFeat;
#endif
                        pFeatTable->GetINTEntry(nFeat, sColumn, &nName);
                    }
                    sFeat = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
                    nColon = sFeat.Find(':');
                    if (nColon != -1)
                    {
                        sFeatType = sFeat.Left(nColon);
                        sFeatName = sFeat.Right(sFeat.GetLength() - nColon - 1);
                        sFeat = CExoString(sFeatType) + " - " + CExoString(sFeatName);
                    }
                    sString = sString + sFeat + "\n";
                }
            }
        }
    }
    if (bHeadingAdded)
        sString = sString + "\n";
}

inline int CSWSItem::GetPassiveProperties() { return m_nPassiveProperties; }
// PC 0x005600F0 GOG 0x00560260 Xbox 0x001EFF70
void CSWSItem::AddGenderRequirements(CExoString& sString)
{
    CExoString sGender;
    CExoString sGenderType;
    CExoString sGenderName;
    BOOL bHeadingAdded = FALSE;
    int nGender;
    int nName;
    int nProperty;
    CSWItemProperty* pProperty;

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_GENDER))
    {
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            pProperty = GetPassiveProperty(nProperty);
            if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((CSWSItem::UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_GENDER)
            {
                nGender = pProperty->m_nSubtype;
                if (!bHeadingAdded)
                {
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_GENDER_REQUIRED) + ":\n";
                    bHeadingAdded = TRUE;
                }
                {
                    CExoString sColumn("NAME");
                    C2DA* pGenderTable = g_pRules->Get2DArrays()->m_pGender;
                    pGenderTable->GetINTEntry(nGender, sColumn, &nName);
                }
                sGender = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
                sString = sString + sGender + "\n";
            }
        }
        if (bHeadingAdded)
        {
            sString = sString + "\n";
        }
    }
}

// PC 0x0056A6F0 GOG 0x0056A820 Xbox 0x001F7B90
void CSWSItem::LoadDataFromGff(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    m_nBaseItem = pRes->ReadFieldINT(pStruct, "BaseItem", bSuccess, GetBaseItemType());
    InitRepository(GetId());
    SetTag(pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess, m_sTag));
    SetIdentified(pRes->ReadFieldBYTE(pStruct, "Identified", bSuccess, 1));
    m_sDescription = pRes->ReadFieldCExoLocString(pStruct, "Description", bSuccess, m_sDescIdentified);
    m_sDescIdentified = pRes->ReadFieldCExoLocString(pStruct, "DescIdentified", bSuccess, m_sDescription);
    m_sLocalizedName = pRes->ReadFieldCExoLocString(pStruct, "LocalizedName", bSuccess, m_sLocalizedName);
    m_nStackSize = pRes->ReadFieldWORD(pStruct, "StackSize", bSuccess, GetStackSize());
    SetStolen(pRes->ReadFieldBYTE(pStruct, "Stolen", bSuccess, m_bStolen));
    m_nUpgrades = pRes->ReadFieldDWORD(pStruct, "Upgrades", bSuccess, GetUpgrades());
    m_nUpgradeLevel = pRes->ReadFieldBYTE(pStruct, "UpgradeLevel", bSuccess, GetUpgrades());
    m_anUpgradeSlot[0] = pRes->ReadFieldINT(pStruct, "UpgradeSlot0", bSuccess, -1);
    m_anUpgradeSlot[1] = pRes->ReadFieldINT(pStruct, "UpgradeSlot1", bSuccess, -1);
    m_anUpgradeSlot[2] = pRes->ReadFieldINT(pStruct, "UpgradeSlot2", bSuccess, -1);
    m_anUpgradeSlot[3] = pRes->ReadFieldINT(pStruct, "UpgradeSlot3", bSuccess, -1);
    m_anUpgradeSlot[4] = pRes->ReadFieldINT(pStruct, "UpgradeSlot4", bSuccess, -1);
    m_anUpgradeSlot[5] = pRes->ReadFieldINT(pStruct, "UpgradeSlot5", bSuccess, -1);
    SetDropable(pRes->ReadFieldBYTE(pStruct, "Dropable", bSuccess));
    SetPickpocketable(pRes->ReadFieldBYTE(pStruct, "Pickpocketable", bSuccess));
    SetNonEquippable(pRes->ReadFieldBYTE(pStruct, "NonEquippable", bSuccess, m_bNonEquippable));
    unsigned char nModelVariation = m_nModelVariation;
    nModelVariation = pRes->ReadFieldBYTE(pStruct, "ModelVariation", bSuccess, nModelVariation);
    if (!bSuccess)
    {
        nModelVariation = pRes->ReadFieldBYTE(pStruct, "ModelPart1", bSuccess, nModelVariation);
        if (nModelVariation == 0)
            nModelVariation = 1;
    }
    m_nModelVariation = nModelVariation;
    switch (g_pRules->GetBaseItemArray()->GetBaseItem(GetBaseItemType())->m_nModelType)
    {
    case BASEITEM_MODEL_TYPE_BODY_VARIATION:
        m_nBodyVariation = g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nBodyVar;
        m_nTextureVar = pRes->ReadFieldBYTE(pStruct, "TextureVar", bSuccess, 1);
        break;
    }
    int nCharges = pRes->ReadFieldBYTE(pStruct, "Charges", bSuccess, DEFAULT_CHARGES);
    m_nCharges = nCharges;
    m_nMaxCharges = pRes->ReadFieldBYTE(pStruct, "MaxCharges", bSuccess, nCharges);
    SetNewItem(pRes->ReadFieldBYTE(pStruct, "NewItem", bSuccess, m_bNewItem));
    BOOL bDeleting = pRes->ReadFieldBYTE(pStruct, "DELETING", bSuccess, m_bDeleting);
    m_bDeleting = bDeleting;
    m_nAddCost = pRes->ReadFieldDWORD(pStruct, "AddCost", bSuccess, m_nAddCost);
    if (g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_bContainer)
        ReadContainerItemsFromGff(pRes, pStruct);
    m_bPlotObject = pRes->ReadFieldBYTE(pStruct, "Plot", bSuccess, GetPlotObject());

    CResList lstProperties;
    CResStruct propertyStruct;
    if (pRes->GetList(&lstProperties, pStruct, "PropertiesList") == TRUE &&
        pRes->GetListCount(&lstProperties) > 0)
    {
        int nNumProperties = pRes->GetListCount(&lstProperties);
        int nProperty;
        int nActiveProperties;
        for (nProperty = 0, nActiveProperties = 0; nProperty < nNumProperties; nProperty++)
        {
            pRes->GetListElement(&propertyStruct, &lstProperties, nProperty);
            if (pRes->GetFieldCount(&propertyStruct) != 0)
            {
                unsigned short nPropertyType = pRes->ReadFieldWORD(&propertyStruct, "PropertyName", bSuccess);
                if (bSuccess && ActiveProperty(nPropertyType))
                    nActiveProperties++;
            }
        }
        SetNumActiveProperties(nActiveProperties);

        int nActiveProperty = 0;
        for (nProperty = 0; nProperty < nNumProperties; nProperty++)
        {
            pRes->GetListElement(&propertyStruct, &lstProperties, nProperty);
            if (pRes->GetFieldCount(&propertyStruct) != 0)
            {
                unsigned short nPropertyType = pRes->ReadFieldWORD(&propertyStruct, "PropertyName", bSuccess);
                switch (nPropertyType)
                {
                case CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM:
                case CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE:
                case CSWItemProperty::ITEM_PROPERTY_TRAP:
                case CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE:
                    if (bSuccess)
                        GetActiveProperty(nActiveProperty)->m_nPropertyName = nPropertyType;
                    unsigned short nSubtype = pRes->ReadFieldWORD(&propertyStruct, "Subtype", bSuccess);
                    if (bSuccess)
                        GetActiveProperty(nActiveProperty)->m_nSubtype = nSubtype;
                    unsigned char nCostTable = pRes->ReadFieldBYTE(&propertyStruct, "CostTable", bSuccess);
                    if (bSuccess)
                        GetActiveProperty(nActiveProperty)->m_nCostTable = nCostTable;
                    unsigned short nCostValue = pRes->ReadFieldWORD(&propertyStruct, "CostValue", bSuccess);
                    if (bSuccess)
                        GetActiveProperty(nActiveProperty)->m_nCostValue = nCostValue;
                    unsigned char nParam1 = pRes->ReadFieldBYTE(&propertyStruct, "Param1", bSuccess);
                    if (bSuccess)
                        GetActiveProperty(nActiveProperty)->m_nParam1 = nParam1;
                    unsigned char nParam1Value = pRes->ReadFieldBYTE(&propertyStruct, "Param1Value", bSuccess);
                    if (bSuccess)
                        GetActiveProperty(nActiveProperty)->m_nParam1Value = nParam1Value;
                    unsigned char nChanceAppear = pRes->ReadFieldBYTE(&propertyStruct, "ChanceAppear", bSuccess);
                    if (bSuccess)
                        GetActiveProperty(nActiveProperty)->m_nChanceAppear = nChanceAppear;
                    unsigned char bUseable = pRes->ReadFieldBYTE(&propertyStruct, "Useable", bSuccess, 1);
                    GetActiveProperty(nActiveProperty)->m_bUseable = bUseable;
                    unsigned char nUsesPerDay = pRes->ReadFieldBYTE(&propertyStruct, "UsesPerDay", bSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
                    GetActiveProperty(nActiveProperty)->m_nUsesPerDay = nUsesPerDay;
                    unsigned char nUpgradeType = pRes->ReadFieldBYTE(&propertyStruct, "UpgradeType", bSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
                    GetActiveProperty(nActiveProperty)->m_nUpgradeType = nUpgradeType;
                    unsigned short nPropUpgrade = pRes->ReadFieldWORD(&propertyStruct, "PropUpgrade", bSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
                    GetActiveProperty(nActiveProperty)->m_nPropUpgrade = nPropUpgrade;
                    nActiveProperty++;
                    break;
                }
            }
        }
        SetNumPassiveProperties(nNumProperties - m_nActiveProperties);

        int nPassiveProperty = 0;
        for (nProperty = 0; nProperty < nNumProperties; nProperty++)
        {
            pRes->GetListElement(&propertyStruct, &lstProperties, nProperty);
            if (pRes->GetFieldCount(&propertyStruct) != 0)
            {
                unsigned short nPropertyType = pRes->ReadFieldWORD(&propertyStruct, "PropertyName", bSuccess);
                switch (nPropertyType)
                {
                case CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM:
                case CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE:
                case CSWItemProperty::ITEM_PROPERTY_TRAP:
                case CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE:
                    break;
                default:
                    if (bSuccess)
                        GetPassiveProperty(nPassiveProperty)->m_nPropertyName = nPropertyType;
                    unsigned short nSubtype = pRes->ReadFieldWORD(&propertyStruct, "Subtype", bSuccess);
                    if (bSuccess)
                        GetPassiveProperty(nPassiveProperty)->m_nSubtype = nSubtype;
                    unsigned char nCostTable = pRes->ReadFieldBYTE(&propertyStruct, "CostTable", bSuccess);
                    if (bSuccess)
                        GetPassiveProperty(nPassiveProperty)->m_nCostTable = nCostTable;
                    unsigned short nCostValue = pRes->ReadFieldWORD(&propertyStruct, "CostValue", bSuccess);
                    if (bSuccess)
                        GetPassiveProperty(nPassiveProperty)->m_nCostValue = nCostValue;
                    unsigned char nParam1 = pRes->ReadFieldBYTE(&propertyStruct, "Param1", bSuccess);
                    if (bSuccess)
                        GetPassiveProperty(nPassiveProperty)->m_nParam1 = nParam1;
                    unsigned char nParam1Value = pRes->ReadFieldBYTE(&propertyStruct, "Param1Value", bSuccess);
                    if (bSuccess)
                        GetPassiveProperty(nPassiveProperty)->m_nParam1Value = nParam1Value;
                    unsigned char nChanceAppear = pRes->ReadFieldBYTE(&propertyStruct, "ChanceAppear", bSuccess);
                    if (bSuccess)
                        GetPassiveProperty(nPassiveProperty)->m_nChanceAppear = nChanceAppear;
                    unsigned char bUseable = pRes->ReadFieldBYTE(&propertyStruct, "Useable", bSuccess);
                    GetPassiveProperty(nPassiveProperty)->m_bUseable = bUseable;
                    unsigned char nUsesPerDay = pRes->ReadFieldBYTE(&propertyStruct, "UsesPerDay", bSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
                    GetPassiveProperty(nPassiveProperty)->m_nUsesPerDay = nUsesPerDay;
                    unsigned char nUpgradeType = pRes->ReadFieldBYTE(&propertyStruct, "UpgradeType", bSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
                    GetPassiveProperty(nPassiveProperty)->m_nUpgradeType = nUpgradeType;
                    unsigned short nPropUpgrade = pRes->ReadFieldWORD(&propertyStruct, "PropUpgrade", bSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
                    GetPassiveProperty(nPassiveProperty)->m_nPropUpgrade = nPropUpgrade;
                    nPassiveProperty++;
                    break;
                }
            }
        }
    }
    RestoreUsedActiveProperties(TRUE);
    UpdateUsedActiveProperties();
    if (m_nActiveProperties == 0 && m_nPassiveProperties == 0)
        m_bIdentified = 1;
    m_nBaseAC = ComputeArmorClass();
    g_pAppManager->GetServerExoApp()->GetModule()->AddObjectToLookupTable(m_sTag, GetId());
    float fWeight = (float)(GetBaseItem()->m_nTenthLBS * 1.0f);
    m_nWeight = (int)fWeight;
}
// PC 0x00560460 GOG 0x005605D0 Xbox 0x001F01D0
void CSWSItem::AddSubraceRequirements(CExoString& sString)
{
    CExoString sSubrace;
    CExoString sSubraceType;
    CExoString sSubraceName;
    BOOL bHeadingAdded = FALSE;
    int nSubrace;
    int nName;
    int nProperty;
    CSWItemProperty* pProperty;

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_SUBRACE))
    {
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            pProperty = GetPassiveProperty(nProperty);
            if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((CSWSItem::UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_SUBRACE)
            {
                nSubrace = pProperty->m_nSubtype;
                if (!bHeadingAdded)
                {
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_SUBRACE_REQUIRED) + ":\n";
                    bHeadingAdded = TRUE;
                }
                {
                    CExoString sColumn("NAME");
                    C2DA* pSubraceTable = g_pRules->Get2DArrays()->m_pSubrace;
                    pSubraceTable->GetINTEntry(nSubrace, sColumn, &nName);
                }
                sSubrace = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
                sString = sString + sSubrace + "\n";
            }
        }
        if (bHeadingAdded)
        {
            sString = sString + "\n";
        }
    }
}
// PC 0x005607D0 GOG 0x00560940 Xbox 0x001F0430
void CSWSItem::AddPCRequirements(CExoString& sString)
{
    CExoString sPC;
    CExoString sPCType;
    CExoString sPCName;
    BOOL bHeadingAdded = FALSE;
    int nPC;
    int nName;
    int nProperty;
    CSWItemProperty* pProperty;

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_PC))
    {
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            pProperty = GetPassiveProperty(nProperty);
            if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((CSWSItem::UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_PC)
            {
                nPC = pProperty->GetSubtype();
                if (!bHeadingAdded)
                {
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_PC_REQUIRED) + ":\n";
                    bHeadingAdded = TRUE;
                }
                if (nPC == 0)
                {
                    CSWPartyTable* pPartyTable =
                        g_pAppManager->GetServerExoApp()->GetPartyTable();
                    if (pPartyTable != NULL)
                    {
                        sPC = pPartyTable->GetPCName();
                    }
                }
                else
                {
                    {
                        CExoString sColumn("NAME");
                        C2DA* pPCTable = g_pRules->Get2DArrays()->m_pIPRPPC;
                        pPCTable->GetINTEntry(nPC, sColumn, &nName);
                    }
                    sPC = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
                }
                sString = sString + sPC + "\n";
            }
        }
        if (bHeadingAdded)
        {
            sString = sString + "\n";
        }
    }
}
// PC 0x00560B80 GOG 0x00560CF0 Xbox 0x001F06D0
void CSWSItem::AddAttributeRequirements(CExoString& sString)
{
    CExoString sValue;
    BOOL bHeadingAdded = FALSE;
    int nAttribute;
    int nValue;
    int nProperty;
    CSWItemProperty* pProperty;

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_ATTRIBUTE))
    {
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            pProperty = GetPassiveProperty(nProperty);
            if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((CSWSItem::UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_ATTRIBUTE)
            {
                if (!bHeadingAdded)
                {
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_ATTRIBUTE_REQUIRED) + ":\n";
                }
                nAttribute = pProperty->m_nSubtype;
                {
                    CExoString sColumn("Value");
                    unsigned short nCostValue = pProperty->m_nCostValue;
                    g_pRules->Get2DArrays()->GetIPRPCostTable(ATTRIBUTE_REQUIREMENT_COST_TABLE)->GetINTEntry(
                        nCostValue, sColumn, &nValue);
                }
                switch (nAttribute)
                {
                case ABILITY_STRENGTH:
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_STRENGTH) + ": ";
                    break;
                case ABILITY_DEXTERITY:
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_DEXTERITY) + ": ";
                    break;
                case ABILITY_CONSTITUTION:
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_CONSTITUTION) + ": ";
                    break;
                case ABILITY_INTELLIGENCE:
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_INTELLIGENCE) + ": ";
                    break;
                case ABILITY_WISDOM:
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_WISDOM) + ": ";
                    break;
                case ABILITY_CHARISMA:
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_CHARISMA) + ": ";
                    break;
                }
                bHeadingAdded = TRUE;
                sValue.Format("%d", nValue);
                sString = sString + sValue + "\n";
            }
        }
        if (bHeadingAdded)
        {
            sString = sString + "\n";
        }
    }
}
// PC 0x00561330 GOG 0x005614A0 Xbox 0x001F0C60
void CSWSItem::AddDamageProperties(CExoString& sString)
{
    CExoString sDamage;
    int nMinDamage, nMaxDamage;
    int i;
    CSWItemProperty* pProperty;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_NO_DAMAGE))
    {
        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
            CClientExoApp::GUI_STRREF_DAMAGE) + ": ";
        sString = sString + "1\n";
    }
    else
    {
        int nNumDice = g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nNumDice;
        int nDieToRoll = g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nDieToRoll;
        int nMinimum = nNumDice;
        int nMaximum = nNumDice * nDieToRoll;
        CExoString sDamageType;
        unsigned long nDamageFlags = GetDamageFlags();
        GetDamageTypeString(nDamageFlags, sDamageType);
        if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DECREASED_DAMAGE) ||
            GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS) ||
            GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS))
        {
            for (i = 0; i < m_nPassiveProperties; i++)
            {
                pProperty = GetPassiveProperty(i);
                if (!pProperty ||
                    (pProperty->m_nUpgradeType != CSWItemProperty::UPGRADE_TYPE_NONE &&
                     !((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
                    continue;
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS)
                {
                    nMinimum += pProperty->GetCostValue();
                    nMaximum += pProperty->GetCostValue();
                }
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_DECREASED_DAMAGE)
                {
                    nMinimum -= pProperty->GetCostValue();
                    nMaximum -= pProperty->GetCostValue();
                }
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS)
                {
                    nDamageFlags = GetDamageFlags();
                    unsigned short nSubtype = pProperty->m_nSubtype;
                    unsigned char nTypeBits = (unsigned char)(nDamageFlags >> nSubtype);
                    if (nTypeBits & 1)
                    {
                        GetPropertyDamageRange(pProperty->GetCostValue(), nMinDamage, nMaxDamage);
                        nMinimum += nMinDamage;
                        nMaximum += nMaxDamage;
                    }
                }
            }
        }
        if (nMinimum <= 0)
            nMinimum = 1;
        if (nMaximum != 0)
        {
            sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                CClientExoApp::GUI_STRREF_DAMAGE) + ": ";
            if (GetBaseItemType() == 45)
            {
                if (sDamageType != "")
                    sString = sString + sDamageType + " ";
                sString = sString + "+" + CExoString(nMaximum) + "\n\n";
            }
            else
            {
                if (sDamageType != "")
                    sString = sString + sDamageType + ", ";
                sDamage.Format("%d-%d\n\n", nMinimum, nMaximum);
                sString = sString + sDamage.CStr();
            }
        }
    }

    CExoString sBonus;
    BOOL bFound = FALSE;
    int nMinimum = 0;
    int nMaximum = 0;
    int nLastProperty = -1;
    CExoString sName;
    CExoString sSubtype;
    CExoString sCost;
    CExoString sParam1;
    CExoString sProperty;
    char sType[32];
    int nBonus;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS_VS_ALIGNMENT_GROUP))
    {
        for (i = 0; i < GetPassiveProperties(); i++)
        {
            pProperty = GetPassiveProperty(i);
            if (pProperty &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS_VS_ALIGNMENT_GROUP)
                {
                    nLastProperty = i;
                    int nCostValue = pProperty->m_nCostValue;
                    GetPropertyDamageRange(nCostValue, nMinDamage, nMaxDamage);
                    nMinimum += nMinDamage;
                    nMaximum += nMaxDamage;
                }
                bFound = TRUE;
            }
        }
        if (bFound)
        {
            pProperty = GetPassiveProperty(nLastProperty);
            unsigned char nParam1Value = pProperty->m_nParam1Value;
            unsigned short nSubtype = pProperty->m_nSubtype;
            unsigned short nType = pProperty->m_nPropertyName;
            GetPropertyStrings(nType, nSubtype,
                CSWItemProperty::COST_VALUE_NONE, nParam1Value,
                sName, sSubtype, sCost, sParam1);
            if (nMinimum == nMaximum) sCost.Format("+%d", nMinimum);
            else sCost.Format("+%d-%d", nMinimum, nMaximum);
            sString = sString + sParam1 + ": " + sCost + " " +
                g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_VERSUS) +
                " " + sSubtype + "\n";
        }
    }
    {
        bFound = FALSE;
        nMaximum = 0;
        int nMinimum = 0;
        if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS_VS_RACIAL_GROUP))
        {
            for (i = 0; i < m_nPassiveProperties; i++)
            {
                pProperty = GetPassiveProperty(i);
                if (pProperty &&
                    (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                     ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
                {
                    if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS_VS_RACIAL_GROUP)
                    {
                        nLastProperty = i;
                        int nCostValue = pProperty->m_nCostValue;
                        GetPropertyDamageRange(nCostValue, nMinDamage, nMaxDamage);
                        nMinimum += nMinDamage;
                        nMaximum += nMaxDamage;
                    }
                    bFound = TRUE;
                }
            }
            if (bFound)
            {
                pProperty = GetPassiveProperty(nLastProperty);
                unsigned short nSubtype = pProperty->m_nSubtype;
                unsigned char nParam1Value = pProperty->m_nParam1Value;
                unsigned short nType = pProperty->m_nPropertyName;
                GetPropertyStrings(nType, nSubtype,
                    CSWItemProperty::COST_VALUE_NONE, nParam1Value,
                    sName, sSubtype, sCost, sParam1);
                if (nMinimum == nMaximum) sCost.Format("+%d", nMinimum);
                else sCost.Format("+%d-%d", nMinimum, nMaximum);
                sString = sString + sParam1 + ": " + sCost + " " +
                    g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_VERSUS) +
                    " " + sSubtype + "\n\n";
            }
        }
    }
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DAMAGE_REDUCTION))
    {
        for (i = 0; i < m_nPassiveProperties; i++)
        {
            pProperty = GetPassiveProperty(i);
            if (pProperty &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                CExoString sName, sSubtype, sCost, sParam1, sProperty;
                switch (pProperty->m_nPropertyName)
                {
                case CSWItemProperty::ITEM_PROPERTY_DAMAGE_REDUCTION:
                    if (!GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                            pProperty->m_nSubtype, pProperty->m_nCostValue))
                    {
                        GetPropertyStrings(pProperty->m_nPropertyName, pProperty->m_nSubtype,
                            pProperty->m_nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                            sName, sSubtype, sCost, sParam1);
                        sscanf(sSubtype.CStr(), "%s +%d", sType, &nBonus);
                        sBonus.Format("%d", nBonus);
                        sString = sString + sName + ": +" + sBonus;
                        sBonus.Format("%s", sCost);
                        sString = sString + " (" + sCost + ")\n\n";
                    }
                    break;
                }
            }
        }
    }
    {
    BOOL bHeadingAdded = FALSE;
    int nMinimum = 0;
    int nMaximum = 0;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS))
    {
        for (i = 0; i < m_nPassiveProperties; i++)
        {
            pProperty = GetPassiveProperty(i);
            if (!pProperty ||
                (pProperty->m_nUpgradeType != CSWItemProperty::UPGRADE_TYPE_NONE &&
                 !((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
                continue;
            CExoString sName, sSubtype, sCost, sParam1, sProperty;
            if (pProperty->m_nPropertyName != CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS)
                continue;
            unsigned long nDamageFlags = GetDamageFlags();
            if ((nDamageFlags >> pProperty->m_nSubtype) & 1) continue;
            unsigned short nCostValue = pProperty->m_nCostValue;
            unsigned short nSubtype = pProperty->m_nSubtype;
            unsigned short nType = pProperty->m_nPropertyName;
            GetPropertyStrings(nType, nSubtype,
                nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                sName, sSubtype, sCost, sParam1);
            if (!bHeadingAdded) sString = sString + sName + ": ";
            for (int j = 0; j < m_nPassiveProperties; j++)
            {
                CSWItemProperty* pOther = GetPassiveProperty(j);
                int nPropertySubtype = pProperty->m_nSubtype;
                int nOtherSubtype = pOther->m_nSubtype;
                if ((pOther->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                     ((UPGRADE_PROPERTY_MASK << pOther->m_nUpgradeType) & m_nUpgrades)) &&
                    pOther->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS &&
                    (pProperty->m_nSubtype == pOther->m_nSubtype ||
                     ((nPropertySubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_BLUDGEONING ||
                       nPropertySubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_PIERCING ||
                       nPropertySubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_SLASHING) &&
                      (nOtherSubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_BLUDGEONING ||
                       nOtherSubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_PIERCING ||
                       nOtherSubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_SLASHING))))
                {
                    if (j < i) goto NextDamageProperty;
                    unsigned short nOtherCost = pOther->m_nCostValue;
                    GetPropertyDamageRange(nOtherCost, nMinDamage, nMaxDamage);
                    if (nMinDamage == nMaxDamage)
                    {
                        nMinimum += nMinDamage;
                        nMaximum += nMinDamage;
                    }
                    else
                    {
                        nMinimum += nMinDamage;
                        nMaximum += nMaxDamage;
                    }
                }
            }
            if (nMinimum == nMaximum) sBonus.Format("+%d", nMinimum);
            else sBonus.Format("+%d-%d", nMinimum, nMaximum);
            if (pProperty->m_nSubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_BLUDGEONING ||
                pProperty->m_nSubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_PIERCING ||
                pProperty->m_nSubtype == CSWItemProperty::DAMAGE_BONUS_SUBTYPE_SLASHING)
                sSubtype = g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_DAMAGE_PHYSICAL);
            if (!bHeadingAdded)
            {
                sString = sString + sBonus + " " + sSubtype;
                bHeadingAdded = TRUE;
            }
            else sString = sString + ", " + sBonus + " " + sSubtype;
            nMinimum = 0;
            nMaximum = 0;
NextDamageProperty:
            ;
        }
        if (bHeadingAdded) sString = sString + "\n\n";
    }
    }
}

inline unsigned short CSWItemProperty::GetPropertyType()
{
    return m_nPropertyName;
}

inline unsigned short CSWItemProperty::GetSubtype()
{
    return m_nSubtype;
}
// PC 0x00562C80 GOG 0x00562DF0 Xbox 0x001F1F10
void CSWSItem::AddAttackBonusStrings(int nPropertyType, CExoString& sString)
{
    int nAttackBonus = 0;
    CExoString sName;
    CExoString sSubtype;
    CExoString sCost;
    CExoString sParam1;
    CExoString sProperty;

    if (GetPropertyByTypeExists(nPropertyType))
    {
        for (int nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                unsigned short nType = pProperty->GetPropertyType();
                if (nType == nPropertyType)
                {
                    for (int nOtherProperty = 0; nOtherProperty < m_nPassiveProperties;
                         nOtherProperty++)
                    {
                        CSWItemProperty* pOtherProperty = GetPassiveProperty(nOtherProperty);
                        if (pOtherProperty != NULL &&
                            (pOtherProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                             ((UPGRADE_PROPERTY_MASK << pOtherProperty->m_nUpgradeType) & m_nUpgrades)) &&
                            pOtherProperty->GetPropertyType() == nPropertyType &&
                            pProperty->GetSubtype() == pOtherProperty->GetSubtype())
                        {
                            if (nOtherProperty < nProperty)
                                goto NextProperty;
                            nAttackBonus += pOtherProperty->GetCostValue();
                        }
                    }

                    unsigned short nCostValue = pProperty->GetCostValue();
                    unsigned short nSubtype = pProperty->GetSubtype();
                    GetPropertyStrings(nType, nSubtype,
                        nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                        sName, sSubtype, sCost, sParam1);
                    sString = sString + "+" + CExoString(nAttackBonus) + " " +
                        g_pAppManager->GetClientExoApp()->GetGUIString(
                            GUI_STRREF_VERSUS) + " " + sSubtype + "\n";
                }
            }
NextProperty:
            ;
        }
    }
}

inline unsigned char CSWBaseItem::GetCritThreat()
{
    return m_nCritThreat;
}

inline unsigned char CSWBaseItem::GetCritHitMult()
{
    return m_nCritHitMult;
}
// PC 0x00563110 GOG 0x00563280 Xbox 0x001F2240
void CSWSItem::AddCriticalThreatProperties(CExoString& sString)
{
    CExoString sRange;
    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
        CClientExoApp::GUI_STRREF_ITEM_CRITICAL_THREAT) + ":\n";
    int nThreat = GetBaseItem()->GetCritThreat();
    int nMultiplier = GetBaseItem()->GetCritHitMult();
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_KEEN))
        nThreat *= 2;
    int nMinimum = 0;
    int nMaximum = 0;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_MASSIVE_CRITICALS))
    {
        for (int i = 0; i < m_nPassiveProperties; i++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(i);
            if (pProperty &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                switch (pProperty->GetPropertyType())
                {
                case CSWItemProperty::ITEM_PROPERTY_MASSIVE_CRITICALS:
                    {
                        int nMinDamage;
                        int nMaxDamage;
                        GetPropertyDamageRange(pProperty->GetCostValue(), nMinDamage, nMaxDamage);
                        nMinimum += nMinDamage;
                        nMaximum += nMaxDamage;
                    }
                    break;
                }
            }
        }
    }
    if (nMinimum != 0 || nMaximum != 0)
        sRange.Format("%d-20,x%d +%d-%d\n", 21 - nThreat, nMultiplier, nMinimum, nMaximum);
    else
        sRange.Format("%d-20,x%d\n", 21 - nThreat, nMultiplier);
    sString = sString + sRange + "\n";
}
// PC 0x005633A0 GOG 0x00563510 Xbox 0x001F2450
void CSWSItem::AddOnHitProperties(CExoString& sString)
{
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ON_HIT_PROPERTIES))
    {
        CExoString sProperty;
        CExoString sSubtype;
        CExoString sCost;
        CExoString sParam1;
        CExoString sDescription;
        CExoString sDetails;
        int nEffectChance;
        int nDurationRounds;
        int nDcSave;

        for (int nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                unsigned short nPropertyType = pProperty->m_nPropertyName;
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ON_HIT_PROPERTIES)
                {
                    unsigned short nSubtype = pProperty->m_nSubtype;
                    GetPropertyStrings(nPropertyType, nSubtype,
                        CSWItemProperty::COST_VALUE_NONE, CSWItemProperty::PARAM1_VALUE_NONE,
                        sProperty, sSubtype, sCost, sParam1);
                    switch (pProperty->m_nSubtype)
                    {
                    case CSWItemProperty::ON_HIT_SLEEP:
                    case CSWItemProperty::ON_HIT_STUN:
                    case CSWItemProperty::ON_HIT_HOLD:
                    case CSWItemProperty::ON_HIT_CONFUSION:
                    case CSWItemProperty::ON_HIT_FEAR:
                    case CSWItemProperty::ON_HIT_SLOW:
                    {
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_ON_HIT) + ": " + sSubtype + " ";
                        unsigned char nParam1Value = pProperty->m_nParam1Value;
                        unsigned short nCostValue = pProperty->m_nCostValue;
                        GetPropertyChanceDurationDC(nCostValue,
                            nParam1Value, nEffectChance, nDurationRounds, nDcSave);
                        nDurationRounds *= 3;
                        sDetails.Format("%d%% %s, %d %s, %s %d\n", nEffectChance,
                            g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_CHANCE).CStr(),
                            nDurationRounds,
                            g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_SECONDS).CStr(),
                            g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_DC).CStr(), nDcSave);
                        sString = sString + sDetails + "\n";
                        break;
                    }
                    case CSWItemProperty::ON_HIT_ABILITY_DAMAGE:
                    case CSWItemProperty::ON_HIT_SLAY_RACIAL_GROUP:
                    case CSWItemProperty::ON_HIT_SLAY_ALIGNMENT_GROUP:
                    {
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_ON_HIT) + ": " + sSubtype + " ";
                        unsigned char nParam1Value = pProperty->m_nParam1Value;
                        unsigned short nCostValue = pProperty->m_nCostValue;
                        unsigned short nSubtype = pProperty->m_nSubtype;
                        unsigned short nPropertyType = pProperty->m_nPropertyName;
                        GetPropertyStrings(nPropertyType, nSubtype,
                            nCostValue, nParam1Value,
                            sProperty, sSubtype, sCost, sParam1);
                        sString = sString + sParam1 + " " + sCost + "\n\n";
                        break;
                    }
                    case CSWItemProperty::ON_HIT_POISON:
                    {
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_ON_HIT) + ": ";
                        unsigned char nParam1Value = pProperty->m_nParam1Value;
                        unsigned short nCostValue = pProperty->m_nCostValue;
                        unsigned short nSubtype = pProperty->m_nSubtype;
                        unsigned short nPropertyType = pProperty->m_nPropertyName;
                        GetPropertyStrings(nPropertyType, nSubtype,
                            nCostValue, nParam1Value,
                            sProperty, sSubtype, sCost, sParam1);
                        {
                            CExoString sColumn("DC_SAVE");
                            unsigned char nPoison = pProperty->m_nParam1Value;
                            C2DA* pPoisonTable = g_pRules->Get2DArrays()->m_pPoison;
                            pPoisonTable->GetINTEntry(nPoison, sColumn, &nDcSave);
                        }
                        sString = sString + sParam1 + " " +
                            g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_DC) + " " +
                            CExoString(nDcSave) + "\n\n";
                        break;
                    }
                    case CSWItemProperty::ON_HIT_INSTANT_DEATH:
                    {
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_ON_HIT) + ": " + sSubtype + " ";
                        unsigned char nParam1Value = pProperty->m_nParam1Value;
                        unsigned short nCostValue = pProperty->m_nCostValue;
                        unsigned short nSubtype = pProperty->m_nSubtype;
                        unsigned short nPropertyType = pProperty->m_nPropertyName;
                        GetPropertyStrings(nPropertyType, nSubtype,
                            nCostValue, nParam1Value,
                            sProperty, sSubtype, sCost, sParam1);
                        sString = sString + ", " + sCost + "\n\n";
                        break;
                    }
                    case CSWItemProperty::ON_HIT_KNOCKDOWN:
                    {
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_ON_HIT) + ": " + sSubtype + " ";
                        unsigned char nParam1Value = pProperty->m_nParam1Value;
                        unsigned short nCostValue = pProperty->m_nCostValue;
                        GetPropertyChanceDurationDC(nCostValue,
                            nParam1Value, nEffectChance, nDurationRounds, nDcSave);
                        nDurationRounds *= 3;
                        sDetails.Format("%s %d\n",
                            g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_DC).CStr(),
                            nDcSave);
                        sString = sString + sDetails + "\n";
                        break;
                    }
                    }
                }
            }
        }
    }
}
// PC 0x005643E0 GOG 0x00564550 Xbox 0x001F2FB0
void CSWSItem::AddDefenceProperties(CExoString& sString)
{
    CExoString sBonus;
    int nDefenceBonus = GetBaseItem()->m_nBaseAC;
    CSWItemProperty* pProperty;

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_AC_BONUS))
    {
        for (int nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((1 << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_AC_BONUS &&
                (GetBaseItem()->m_nACEnchantType == 0 ||
                 !GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                    pProperty->m_nSubtype, pProperty->m_nCostValue)))
            {
                nDefenceBonus += pProperty->m_nCostValue;
            }
        }
    }

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DECREASED_AC))
    {
        GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_DECREASED_AC);
        if (pProperty != NULL &&
            (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((1 << pProperty->m_nUpgradeType) & m_nUpgrades)))
        {
            unsigned short nCostValue = pProperty->m_nCostValue;
            unsigned short nSubtype = pProperty->m_nSubtype;
            unsigned short nPropertyType = pProperty->m_nPropertyName;
            if (!GetExistsHigherValuedProperty(nPropertyType, nSubtype, nCostValue))
                nDefenceBonus -= nCostValue;
        }
    }

    if (nDefenceBonus != 0)
    {
        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
            GUI_STRREF_ITEM_DEFENCE_BONUS) + ": ";
        sBonus.Format("%d\n", nDefenceBonus);
        sString = sString + sBonus + "\n";
    }

    unsigned char nItemType = GetBaseItem()->m_nItemType;
    if (nItemType != CSWBaseItem::ITEM_TYPE_NO_DEX_LIMIT_DISPLAY)
    {
        unsigned char nDexBonus = GetBaseItem()->m_nDexBonus;
        int nDexIncrease = 0;
        if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_MAX_DEXTERITY_BONUS))
        {
            for (int nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
            {
                pProperty = GetPassiveProperty(nProperty);
                if (pProperty != NULL &&
                    (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                     ((1 << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                    pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_MAX_DEXTERITY_BONUS)
                {
                    nDexIncrease += pProperty->m_nCostValue;
                }
            }
        }
        if (nDexBonus == CSWBaseItem::DEX_BONUS_UNLIMITED && nDexIncrease != 0)
            nDexBonus = nDexIncrease;
        else
            nDexBonus += nDexIncrease;
        if (nDexBonus != CSWBaseItem::DEX_BONUS_UNLIMITED)
        {
            CExoString sNewLine("\n\n");
            sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_ITEM_MAX_DEXTERITY_BONUS) + ": +" +
                CExoString(nDexBonus) + sNewLine;
        }
    }

    CExoString sProperty;
    CExoString sSubtype;
    CExoString sCost;
    CExoString sParam1;
    CExoString sDefence;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_AC_BONUS_VS_ALIGNMENT_GROUP) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_AC_BONUS_VS_DAMAGE_TYPE) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_AC_BONUS_VS_RACIAL_GROUP) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_IMMUNITY_DAMAGE_TYPE) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DAMAGE_RESISTANCE))
    {
        for (int nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((1 << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                if ((pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_AC_BONUS_VS_ALIGNMENT_GROUP ||
                     pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_AC_BONUS_VS_DAMAGE_TYPE ||
                     pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_AC_BONUS_VS_RACIAL_GROUP) &&
                    !GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                        pProperty->m_nSubtype, pProperty->m_nCostValue))
                {
                    GetPropertyStrings(pProperty->m_nPropertyName,
                        pProperty->m_nSubtype, pProperty->m_nCostValue,
                        CSWItemProperty::PARAM1_VALUE_NONE,
                        sProperty, sSubtype, sCost, sParam1);
                    sString = sString + "+" + sCost + " " +
                        g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_VERSUS) +
                        " " + sSubtype + "\n\n";
                }
                if ((pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_IMMUNITY_DAMAGE_TYPE ||
                     pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_DAMAGE_RESISTANCE) &&
                    !GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                        pProperty->m_nSubtype, pProperty->m_nCostValue))
                {
                    GetPropertyStrings(pProperty->m_nPropertyName,
                        pProperty->m_nSubtype, pProperty->m_nCostValue,
                        CSWItemProperty::PARAM1_VALUE_NONE,
                        sProperty, sSubtype, sCost, sParam1);
                    sString = sString + sProperty + ": " + sCost + " " +
                        g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_VERSUS) +
                        " " + sSubtype + "\n\n";
                }
            }
        }
    }
}
// PC 0x00564FC0 GOG 0x00565130 Xbox 0x001F3870
void CSWSItem::AddMiscellaneousProperties(CExoString& sString)
{
    CExoString sProperty;
    CExoString sSubtype;
    CExoString sCost;
    CExoString sParam1;
    CExoString sDescription;
    CExoString sDetails;
    char szCost[32];
    int nCost;
    int nMaxUses = 0;
    int nProperty;
    unsigned short nSubtype;
    unsigned short nCostValue;

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM))
    {
        for (nProperty = 0; nProperty < m_nActiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetActiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
            {
                int nCostValue = pProperty->m_nCostValue;
                if (nCostValue == CSWItemProperty::ACTIVATE_ITEM_SINGLE_USE)
                {
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_SINGLE_USE) + "\n\n";
                }
                else
                {
                    switch (nCostValue)
                    {
                    case CSWItemProperty::ACTIVATE_ITEM_UNLIMITED:
                        nMaxUses = 0;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_UNLIMITED_ALT:
                        nMaxUses = 0;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_SINGLE_USE:
                        nMaxUses = 1;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_1_USE_PER_DAY:
                        nMaxUses = 1;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_1_MINUTE:
                        nMaxUses = 1;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_2_MINUTES:
                        nMaxUses = 1;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_3_MINUTES:
                        nMaxUses = 1;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_4_MINUTES:
                        nMaxUses = 1;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_5_MINUTES:
                        nMaxUses = 1;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_2_USES_PER_DAY:
                        nMaxUses = 2;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_3_USES_PER_DAY:
                        nMaxUses = 3;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_4_USES_PER_DAY:
                        nMaxUses = 4;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_5_USES_PER_DAY:
                        nMaxUses = 5;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_5_CHARGES:
                        nMaxUses = m_nMaxCharges / 5;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_4_CHARGES:
                        nMaxUses = m_nMaxCharges / 4;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_3_CHARGES:
                        nMaxUses = m_nMaxCharges / 3;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_2_CHARGES:
                        nMaxUses = m_nMaxCharges;
                        break;
                    case CSWItemProperty::ACTIVATE_ITEM_1_CHARGE:
                        nMaxUses = m_nMaxCharges;
                        break;
                    }
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_USES) + ": ";
                    if (nMaxUses == 0)
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_UNLIMITED) + "\n\n";
                    else
                    {
                        int nUsesLeft = GetUsedActivePropertyUsesLeft(nProperty);
                        sDetails.Format("%d/%d\n", nUsesLeft, nMaxUses);
                        sString = sString + sDetails + "\n";
                    }
                }
            }
        }
    }

    int nCount = 0;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_IMMUNITY))
    {
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                unsigned short nPropertyType = pProperty->m_nPropertyName;
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_IMMUNITY)
                {
                    nSubtype = pProperty->m_nSubtype;
                    GetPropertyStrings(nPropertyType, nSubtype,
                        CSWItemProperty::COST_VALUE_NONE, CSWItemProperty::PARAM1_VALUE_NONE,
                        sProperty, sSubtype, sCost, sParam1);
                    if (nCount == 0)
                        sString = sString + sProperty + ": ";
                    else if (nCount > 0)
                        sString = sString + ", ";
                    sString = sString + sSubtype;
                    nCount++;
                }
            }
        }
        sString = sString + "\n\n";
    }

    nCount = 0;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_IMPROVED_SAVING_THROW) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DECREASED_SAVING_THROWS) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_IMPROVED_SAVING_THROW_SPECIFIC) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DECREASED_SAVING_THROWS_SPECIFIC))
    {
        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_SAVES) + ": ";
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                !GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                    pProperty->m_nSubtype, pProperty->m_nCostValue))
            {
                GetPropertyStrings(pProperty->m_nPropertyName, pProperty->m_nSubtype,
                    pProperty->m_nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                    sProperty, sSubtype, sCost, sParam1);
                switch (pProperty->m_nPropertyName)
                {
                case CSWItemProperty::ITEM_PROPERTY_IMPROVED_SAVING_THROW:
                case CSWItemProperty::ITEM_PROPERTY_IMPROVED_SAVING_THROW_SPECIFIC:
                    if (nCount > 0)
                        sString = sString + ", ";
                    sString = sString + sSubtype + " +" + sCost;
                    nCount++;
                    break;
                case CSWItemProperty::ITEM_PROPERTY_DECREASED_SAVING_THROWS:
                case CSWItemProperty::ITEM_PROPERTY_DECREASED_SAVING_THROWS_SPECIFIC:
                    if (nCount > 0)
                        sString = sString + ", ";
                    sscanf(sCost.CStr(), "%s -%d", szCost, &nCost);
                    sDetails.Format("%d", nCost);
                    sString = sString + sSubtype + " -" + sDetails;
                    nCount++;
                    break;
                }
            }
        }
        sString = sString + "\n\n";
    }

    nCount = 0;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_SKILL_BONUS) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DECREASED_SKILL_MODIFIER))
    {
        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_SKILLS) + ": ";
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                !GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                    pProperty->m_nSubtype, pProperty->m_nCostValue))
            {
                GetPropertyStrings(pProperty->m_nPropertyName, pProperty->m_nSubtype,
                    pProperty->m_nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                    sProperty, sSubtype, sCost, sParam1);
                switch (pProperty->m_nPropertyName)
                {
                case CSWItemProperty::ITEM_PROPERTY_SKILL_BONUS:
                    nCostValue = pProperty->m_nCostValue;
                    nSubtype = pProperty->m_nSubtype;
                    if (!GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                        nSubtype, nCostValue))
                    {
                        if (nCount > 0)
                            sString = sString + ", ";
                        nCostValue = pProperty->m_nCostValue;
                        nSubtype = pProperty->m_nSubtype;
                        unsigned short nPropertyType = pProperty->m_nPropertyName;
                        GetPropertyStrings(nPropertyType, nSubtype,
                            nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                            sProperty, sSubtype, sCost, sParam1);
                        sString = sString + sSubtype + " " + sCost;
                        nCount++;
                    }
                    break;
                case CSWItemProperty::ITEM_PROPERTY_DECREASED_SKILL_MODIFIER:
                    nCostValue = pProperty->m_nCostValue;
                    nSubtype = pProperty->m_nSubtype;
                    if (!GetExistsHigherValuedProperty(pProperty->m_nPropertyName,
                        nSubtype, nCostValue))
                    {
                        if (nCount > 0)
                            sString = sString + ", ";
                        nCostValue = pProperty->m_nCostValue;
                        nSubtype = pProperty->m_nSubtype;
                        unsigned short nPropertyType = pProperty->m_nPropertyName;
                        GetPropertyStrings(nPropertyType, nSubtype,
                            nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                            sProperty, sSubtype, sCost, sParam1);
                        sString = sString + sSubtype + " " + sCost;
                        nCount++;
                    }
                    break;
                }
            }
        }
        sString = sString + "\n\n";
    }

    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_BLASTER_BOLT_DEFLECT_INCREASE) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_BLASTER_BOLT_DEFLECT_DECREASE))
    {
        BOOL bHeadingAdded = FALSE;
        int nDeflection = 0;
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
            if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)) &&
                (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_BLASTER_BOLT_DEFLECT_INCREASE ||
                 pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_BLASTER_BOLT_DEFLECT_DECREASE))
            {
                nCostValue = pProperty->m_nCostValue;
                nSubtype = pProperty->m_nSubtype;
                GetPropertyStrings(pProperty->m_nPropertyName, nSubtype,
                    nCostValue, CSWItemProperty::PARAM1_VALUE_NONE,
                    sProperty, sSubtype, sCost, sParam1);
                if (!bHeadingAdded)
                {
                    bHeadingAdded = TRUE;
                    CExoString sLeft;
                    CExoString sRight;
                    int nColon = sProperty.Find(':');
                    if (nColon != -1)
                    {
                        sLeft = sProperty.Left(nColon);
                        sProperty = CExoString(sLeft) + ": ";
                        sString = sString + sProperty + " ";
                    }
                }
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_BLASTER_BOLT_DEFLECT_INCREASE)
                    nDeflection += pProperty->m_nCostValue;
                else
                    nDeflection -= pProperty->m_nCostValue;
            }
        }
        if (nDeflection > 0)
            sString = sString + "+";
        sString = sString + CExoString(nDeflection) + "\n\n";
    }

    for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
    {
        CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
        if (pProperty != NULL &&
            (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             ((UPGRADE_PROPERTY_MASK << pProperty->m_nUpgradeType) & m_nUpgrades)))
        {
            unsigned short nPropertyType = pProperty->m_nPropertyName;
            switch (pProperty->m_nPropertyName)
            {
            case CSWItemProperty::ITEM_PROPERTY_BONUS_FEAT:
                nSubtype = pProperty->m_nSubtype;
                GetPropertyStrings(nPropertyType, nSubtype,
                    CSWItemProperty::COST_VALUE_NONE, CSWItemProperty::PARAM1_VALUE_NONE,
                    sProperty, sSubtype, sCost, sParam1);
                sString = sString + sProperty + ": " + sSubtype + "\n\n";
                break;
            case CSWItemProperty::ITEM_PROPERTY_ABILITY_BONUS:
                {
                    nCostValue = pProperty->m_nCostValue;
                    nSubtype = pProperty->m_nSubtype;
                    if (!GetExistsHigherValuedProperty(nPropertyType, nSubtype, nCostValue))
                    {
                        GetPropertyStrings(nPropertyType, nSubtype, nCostValue,
                            CSWItemProperty::PARAM1_VALUE_NONE, sProperty, sSubtype, sCost, sParam1);
                        sString = sString + sSubtype + ": " + sCost + "\n\n";
                    }
                }
                break;
            case CSWItemProperty::ITEM_PROPERTY_REGENERATION:
            case CSWItemProperty::ITEM_PROPERTY_REGENERATION_FORCE_POINTS:
                {
                    nCostValue = pProperty->m_nCostValue;
                    nSubtype = pProperty->m_nSubtype;
                    if (!GetExistsHigherValuedProperty(nPropertyType, nSubtype, nCostValue))
                    {
                        GetPropertyStrings(nPropertyType, nSubtype, nCostValue,
                            CSWItemProperty::PARAM1_VALUE_NONE, sProperty, sSubtype, sCost, sParam1);
                        sString = sString + sProperty + ": " + sCost + "\n\n";
                    }
                }
                break;
            case CSWItemProperty::ITEM_PROPERTY_IMPROVED_FORCE_RESISTANCE:
                {
                    nCostValue = pProperty->m_nCostValue;
                    nSubtype = pProperty->m_nSubtype;
                    if (!GetExistsHigherValuedProperty(nPropertyType, nSubtype, nCostValue))
                    {
                        GetPropertyStrings(nPropertyType, nSubtype, nCostValue,
                            CSWItemProperty::PARAM1_VALUE_NONE, sProperty, sSubtype, sCost, sParam1);
                        sscanf(sCost.CStr(), "%s %d", szCost, &nCost);
                        sDetails.Format("%d", nCost);
                        sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_FORCE_RESIST) + ": +" + sDetails + "\n\n";
                    }
                }
                break;
            case CSWItemProperty::ITEM_PROPERTY_DECREASED_ABILITY_SCORE:
                {
                    nCostValue = pProperty->m_nCostValue;
                    nSubtype = pProperty->m_nSubtype;
                    if (!GetExistsHigherValuedProperty(nPropertyType, nSubtype, nCostValue))
                    {
                        GetPropertyStrings(nPropertyType, nSubtype, nCostValue,
                            CSWItemProperty::PARAM1_VALUE_NONE, sProperty, sSubtype, sCost, sParam1);
                        sString = sString + sSubtype + ": " + sCost + "\n\n";
                    }
                }
                break;
            case CSWItemProperty::ITEM_PROPERTY_LIGHT:
            case CSWItemProperty::ITEM_PROPERTY_TRUE_SEEING:
            case CSWItemProperty::ITEM_PROPERTY_FREEDOM_OF_MOVEMENT:
                GetPropertyStrings(nPropertyType, CSWItemProperty::SUBTYPE_NONE,
                    CSWItemProperty::COST_VALUE_NONE, CSWItemProperty::PARAM1_VALUE_NONE,
                    sProperty, sSubtype, sCost, sParam1);
                sString = sString + sProperty + "\n\n";
                break;
            case CSWItemProperty::ITEM_PROPERTY_DAMAGE_VULNERABILITY:
                nCostValue = pProperty->m_nCostValue;
                nSubtype = pProperty->m_nSubtype;
                if (!GetExistsHigherValuedProperty(nPropertyType, nSubtype, nCostValue))
                {
                    GetPropertyStrings(nPropertyType, pProperty->m_nSubtype,
                        CSWItemProperty::COST_VALUE_NONE, CSWItemProperty::PARAM1_VALUE_NONE,
                        sProperty, sSubtype, sCost, sParam1);
                    int nEffectChance;
                    int nDurationRounds;
                    int nDC;
                    unsigned char nParam1Value = pProperty->m_nParam1Value;
                    nCostValue = pProperty->m_nCostValue;
                    GetPropertyChanceDurationDC(nCostValue, nParam1Value,
                        nEffectChance, nDurationRounds, nDC);
                    nDurationRounds *= 3;
                    sDetails.Format("%d%% %s, %d%s ", nEffectChance,
                        g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_CHANCE).CStr(),
                        nDurationRounds,
                        g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_SECONDS).CStr());
                    sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_VULNERABILITY) + ": " +
                        sDetails + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_VERSUS) + " " + sSubtype + "\n\n";
                }
                break;
            case CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_ALIGNMENT_GROUP:
            case CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_CLASS:
                nSubtype = pProperty->m_nSubtype;
                GetPropertyStrings(nPropertyType, nSubtype,
                    CSWItemProperty::COST_VALUE_NONE, CSWItemProperty::PARAM1_VALUE_NONE,
                    sProperty, sSubtype, sCost, sParam1);
                sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRREF_ITEM_RESTRICTED_TO) + ": " + sSubtype + "\n\n";
                break;
            }
        }
    }
}
// PC 0x00567300 Xbox 0x001E6B30
template <> inline void CExoArrayList<CSWSItem*>::Add(CSWSItem* value)
{
    if (num == array_size)
    {
        Allocate(array_size != 0 ? array_size * 2 : EXOARRAYLIST_INITIAL_ALLOCATION);
    }
    element[num++] = value;
}
// PC 0x00567340 GOG 0x00567470 Xbox 0x001F5350
void CSWSItem::AIUpdate()
{
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM))
    {
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        unsigned long nElapsedDay;
        unsigned long nElapsedTime;

        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            pServer->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        }
        for (int nProperty = 0; nProperty < m_nActiveProperties; nProperty++)
        {
            CSWItemProperty* pItemProperty = GetActiveProperty(nProperty);
            if (pItemProperty != NULL &&
                pItemProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
            {
                int nCostValue = pItemProperty->m_nCostValue;
                if ((nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_1_MINUTE ||
                     nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_2_MINUTES ||
                     nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_3_MINUTES ||
                     nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_4_MINUTES ||
                     nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_5_MINUTES) &&
                    (unsigned char)pItemProperty->m_bUseable == FALSE)
                {
                    unsigned long nLastUseTime = pItemProperty->m_nLastUseTime;
                    unsigned long nLastUseDay = pItemProperty->m_nLastUseDay;
                    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                    pServer->GetWorldTimer()->SubtractWorldTimes(
                        nCalendarDay, nTimeOfDay, nLastUseDay,
                        nLastUseTime, &nElapsedDay, &nElapsedTime);
                    if ((nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_1_MINUTE &&
                         nElapsedTime >= ACTIVATE_ITEM_RECHARGE_INTERVAL) ||
                        (nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_2_MINUTES &&
                         nElapsedTime >= 2 * ACTIVATE_ITEM_RECHARGE_INTERVAL) ||
                        (nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_3_MINUTES &&
                         nElapsedTime >= 3 * ACTIVATE_ITEM_RECHARGE_INTERVAL) ||
                        (nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_4_MINUTES &&
                         nElapsedTime >= 4 * ACTIVATE_ITEM_RECHARGE_INTERVAL) ||
                        (nCostValue == CSWItemProperty::ACTIVATE_ITEM_RECHARGE_5_MINUTES &&
                         nElapsedTime >= 5 * ACTIVATE_ITEM_RECHARGE_INTERVAL))
                    {
                        pItemProperty->m_bUseable = TRUE;
                    }
                }
            }
        }
    }
}
// PC 0x005674B0 GOG 0x005675E0 Xbox 0x001F54C0
BOOL CSWSItem::SaveItem(CResGFF* pRes, CResStruct* pStruct)
{
    if (NWSITEM_DEBUG)
    {
        EXOLOG("CSWSItem::SaveItem() weight %d\n", GetWeight());
    }
    pRes->WriteFieldINT(pStruct, GetBaseItemType(), "BaseItem");
    pRes->WriteFieldCExoString(pStruct, m_sTag, "Tag");
    pRes->WriteFieldBYTE(pStruct, 1, "Identified");
    pRes->WriteFieldCExoLocString(pStruct, m_sDescription, "Description");
    pRes->WriteFieldCExoLocString(pStruct, m_sDescIdentified, "DescIdentified");
    pRes->WriteFieldCExoLocString(pStruct, m_sLocalizedName, "LocalizedName");
    pRes->WriteFieldWORD(pStruct, m_nStackSize, "StackSize");
    pRes->WriteFieldBYTE(pStruct, m_bStolen, "Stolen");
    pRes->WriteFieldDWORD(pStruct, m_nUpgrades, "Upgrades");
    pRes->WriteFieldBYTE(pStruct, (unsigned char)m_nUpgradeLevel, "UpgradeLevel");
    if (m_anUpgradeSlot[0] != 0)
    {
        pRes->WriteFieldINT(pStruct, m_anUpgradeSlot[0], "UpgradeSlot0");
    }
    if (m_anUpgradeSlot[1] != 0)
    {
        pRes->WriteFieldINT(pStruct, m_anUpgradeSlot[1], "UpgradeSlot1");
    }
    if (m_anUpgradeSlot[2] != 0)
    {
        pRes->WriteFieldINT(pStruct, m_anUpgradeSlot[2], "UpgradeSlot2");
    }
    if (m_anUpgradeSlot[3] != 0)
    {
        pRes->WriteFieldINT(pStruct, m_anUpgradeSlot[3], "UpgradeSlot3");
    }
    if (m_anUpgradeSlot[4] != 0)
    {
        pRes->WriteFieldINT(pStruct, m_anUpgradeSlot[4], "UpgradeSlot4");
    }
    if (m_anUpgradeSlot[5] != 0)
    {
        pRes->WriteFieldINT(pStruct, m_anUpgradeSlot[5], "UpgradeSlot5");
    }
    pRes->WriteFieldBYTE(pStruct, m_bDropable, "Dropable");
    pRes->WriteFieldBYTE(pStruct, m_bPickpocketable, "Pickpocketable");
    pRes->WriteFieldBYTE(pStruct, m_nModelVariation, "ModelVariation");
    switch (g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nModelType)
    {
    case BASEITEM_MODEL_TYPE_BODY_VARIATION:
        pRes->WriteFieldBYTE(pStruct, m_nBodyVariation, "BodyVariation");
        pRes->WriteFieldBYTE(pStruct, m_nTextureVar, "TextureVar");
        break;
    }
    pRes->WriteFieldBYTE(pStruct, m_nCharges, "Charges");
    pRes->WriteFieldBYTE(pStruct, m_nMaxCharges, "MaxCharges");
    pRes->WriteFieldDWORD(pStruct, GetCost(), "Cost");
    pRes->WriteFieldDWORD(pStruct, m_nAddCost, "AddCost");
    pRes->WriteFieldBYTE(pStruct, m_bPlotObject, "Plot");
    if (g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_bContainer)
    {
        SaveContainerItems(pRes, pStruct);
    }
    SaveItemProperties(pRes, pStruct);
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fX, "XPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fY, "YPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fZ, "ZPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fX, "XOrientation");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fY, "YOrientation");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fZ, "ZOrientation");
    pRes->WriteFieldBYTE(pStruct, m_bNonEquippable, "NonEquippable");
    pRes->WriteFieldBYTE(pStruct, m_bNewItem, "NewItem");
    pRes->WriteFieldBYTE(pStruct, m_bDeleting, "DELETING");
    return TRUE;
}
// PC 0x00567820 GOG 0x00567950 Xbox 0x001F5830
BOOL CSWSItem::SaveContainerItems(CResGFF* pRes, CResStruct* pStruct)
{
    CResList list;
    CResStruct itemStruct;

    pRes->AddList(&list, pStruct, "ItemList");
    for (int i = 0; (unsigned int)i < m_pItemRepository->m_lstItems.num; i++)
    {
        pRes->AddListElement(&itemStruct, &list, i);
        m_pItemRepository->ItemListGetItem(i)->SaveItem(pRes, &itemStruct);
    }

    return TRUE;
}
// PC 0x00567B10 GOG 0x00567C40 Xbox 0x001F5B20
CItemRepository::CItemRepository(OBJECT_ID oidOwner, BOOL bPartyInventory)
    : m_lstItems(0)
{
    m_oidOwner = oidOwner;
    m_nNewItems = 0;
    m_bPartyInventory = bPartyInventory;
}
// PC 0x00567B40 GOG 0x00567C70 Xbox 0x001F5B50
void CItemRepository::InsertItem(CSWSItem* pItem, int nIndex)
{
    if (m_bPartyInventory)
    {
        return;
    }

    if (nIndex < 0 || nIndex >= m_lstItems.num)
    {
        m_lstItems.Add(pItem->m_nId);
    }
    else
    {
        m_lstItems.Insert(pItem->m_nId, nIndex);
    }
}
// PC 0x00567BB0 GOG 0x00567CE0 Xbox 0x001F5BC0
BOOL CItemRepository::AddItem(CSWSItem** ppItem, BOOL bMergeItem,
                              BOOL bUpdatePossessor, BOOL bNewItem)
{
    CSWSItem* pContainer;
    OBJECT_ID oidPossessor;
    CSWSCreature* pCreature;
    CSWSItem* pItem;
    CSWSPlayer* pPlayer;
    BOOL bFoundPosition;
    int nPosition;
    int nLanguage;
    int nItem;

    CGameObject* pOwner = g_pAppManager->GetServerExoApp()->GetGameObject(m_oidOwner);
    if (pOwner != NULL)
    {
        if (pOwner->AsSWSCreature() != NULL)
        {
            if ((*ppItem)->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_CREDITS)
            {
                int nGold = (*ppItem)->m_nStackSize;
                pOwner->AsSWSCreature()->AddGold(nGold);
                delete *ppItem;
                *ppItem = NULL;
                return TRUE;
            }
            else if ((*ppItem)->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_CHEMICALS)
            {
                int nChemicals = (*ppItem)->m_nStackSize;
                pOwner->AsSWSCreature()->AddChemical(nChemicals, TRUE);
                delete *ppItem;
                *ppItem = NULL;
                return TRUE;
            }
            else if ((*ppItem)->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_COMPONENTS)
            {
                int nComponents = (*ppItem)->m_nStackSize;
                pOwner->AsSWSCreature()->AddComponent(nComponents, TRUE);
                delete *ppItem;
                *ppItem = NULL;
                return TRUE;
            }
            else if ((*ppItem)->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_PAZAAK_CARD)
            {
                pOwner->AsSWSCreature()->AddPazaakCard(*ppItem);
                delete *ppItem;
                *ppItem = NULL;
                return TRUE;
            }
        }
        else if (pOwner->AsSWSItem() != NULL)
        {
            pContainer = pOwner->AsSWSItem();
            if (g_pRules->GetBaseItemArray()->GetBaseItem(pContainer->GetBaseItemType())
                    ->m_bContainer == TRUE)
            {
                oidPossessor = pContainer->m_oidPossessor;
                if (oidPossessor != OBJECT_INVALID)
                {
                    pCreature = g_pAppManager->GetServerExoApp()
                                    ->GetCreatureByGameObjectID(oidPossessor);
                    if (pCreature != NULL)
                    {
                        if ((*ppItem)->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_CREDITS)
                        {
                            pCreature->AddGold((*ppItem)->m_nStackSize);
                            delete *ppItem;
                            *ppItem = NULL;
                            return TRUE;
                        }
                        else if ((*ppItem)->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_PAZAAK_CARD)
                        {
                            pCreature->AddPazaakCard(*ppItem);
                            delete *ppItem;
                            *ppItem = NULL;
                            return TRUE;
                        }
                    }
                }
            }
        }
    }

    nPosition = 0;
    bFoundPosition = FALSE;
    nLanguage = g_pAppManager->GetClientExoApp()->GetClientLanguage();
    CExoString sName;
    CExoString sItemName;
    if (m_bPartyInventory)
    {
        (*ppItem)->m_sLocalizedName.GetString(nLanguage, &sName, 0);
    }

    if (bMergeItem == TRUE)
    {
        for (nItem = 0; nItem < m_lstItems.num; nItem++)
        {
            OBJECT_ID oidItem = m_lstItems[nItem];
            pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
            {
                if (m_bPartyInventory && !bFoundPosition)
                {
                    pItem->m_sLocalizedName.GetString(nLanguage, &sItemName, 0);
                    if ((unsigned long)(*ppItem)->m_nBaseItem <
                            (unsigned long)pItem->m_nBaseItem ||
                        ((*ppItem)->m_nBaseItem == pItem->m_nBaseItem &&
                         sName < sItemName))
                    {
                        nPosition = nItem;
                        bFoundPosition = TRUE;
                    }
                }

#ifdef _XBOX

                if (pItem->GetBaseItemType() == (*ppItem)->GetBaseItemType() &&
                    pItem->GetModelVariation() == (*ppItem)->GetModelVariation() &&
                    (pItem->m_nId != (*ppItem)->m_nId || (ExoXboxRestart(), 1)) &&
                    pItem->MergeItem(*ppItem) == TRUE)
#else
                if (pItem->GetBaseItemType() == (*ppItem)->GetBaseItemType() &&
                    pItem->GetModelVariation() == (*ppItem)->GetModelVariation() &&
                    pItem->MergeItem(*ppItem) == TRUE)
#endif
                {
                    if (pOwner != NULL)
                    {
                        pPlayer = NULL;
                        if (pOwner->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                        {
                            pPlayer = g_pAppManager->GetServerExoApp()
                                          ->GetClientObjectByObjectId(m_oidOwner);
                        }
                        else if (pOwner->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
                        {
                            pContainer = pOwner->AsSWSItem();
                            pPlayer = g_pAppManager->GetServerExoApp()
                                          ->GetClientObjectByObjectId(pContainer->GetPossessor());
                        }
                        if (pPlayer != NULL)
                        {
                            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                                ->SendServerPlayerItemUpdate_DestroyItem(
                                    pPlayer, (*ppItem)->GetId());
                        }
                    }

                    delete *ppItem;
                    *ppItem = pItem;
                    oidPossessor = pItem->m_oidPossessor;
                    pItem->SetPossessor(oidPossessor, bUpdatePossessor,
                                        bUpdatePossessor, OBJECT_INVALID);
                    if (bNewItem)
                    {
                        m_nNewItems++;
                    }
                    return TRUE;
                }
            }
        }
    }
    else if (m_bPartyInventory)
    {
        nItem = 0;
        while (nItem < m_lstItems.num)
        {
            OBJECT_ID oidItem = m_lstItems[nItem];
            pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL && m_bPartyInventory)
            {
                pItem->m_sLocalizedName.GetString(nLanguage, &sItemName, 0);
                if (sName < sItemName)
                {
                    nPosition = nItem;
                    bFoundPosition = TRUE;
                    break;
                }
            }
            nItem++;
        }
    }

    CExoArrayList<CSWSItem*> lstAddedItems;
    lstAddedItems.Add(*ppItem);
    if (m_bPartyInventory)
    {
        pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByPlayerId(0, 1);
        if (pPlayer != NULL)
        {
            oidPossessor = pPlayer->m_oidPCObject;
            (*ppItem)->SetPossessor(oidPossessor, bUpdatePossessor,
                                    bUpdatePossessor, OBJECT_INVALID);
        }
        if (bFoundPosition)
        {
            m_lstItems.Insert((*ppItem)->GetId(), nPosition);
        }
        else
        {
            m_lstItems.Add((*ppItem)->GetId());
        }
    }
    else
    {
        m_lstItems.Insert((*ppItem)->GetId(), 0);
    }

    if (bNewItem)
    {
        (*ppItem)->m_bNewItem = 1;
    }
    if ((*ppItem)->m_bNewItem)
    {
        m_nNewItems++;
    }
    return TRUE;
}
// PC 0x005680F0 GOG 0x00568220 Xbox 0x001F60E0
void CSWSItem::CloseInventory(OBJECT_ID oidCloser, BOOL bUpdatePlayer)
{
    if (m_bInventoryOpen)
    {
        if (bUpdatePlayer)
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidCloser);
            if (pPlayer != NULL)
            {
                CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
                while (m_pItemRepository->m_lstItems.num > 0u)
                {
                    unsigned int nItemCount = m_pItemRepository->m_lstItems.num;
                    CSWSItem* pItem = m_pItemRepository->ItemListGetItem(nItemCount - 1);
                    m_pItemRepository->RemoveItem(pItem);
                    pCreature->GetItemRepository(TRUE)->AddItem(&pItem, TRUE, FALSE, TRUE);
                }
            }
        }

        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLOSE;
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidCloser, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        m_bInventoryOpen = 0;
    }
}
// PC 0x00568240 GOG 0x00568370 Xbox 0x001F61F0
BOOL CSWSItem::CopyItem(CSWSItem* pItem)
{
    if (pItem == NULL)
    {
        return FALSE;
    }
    if (pItem->m_pItemRepository != NULL &&
        (unsigned int)pItem->m_pItemRepository->GetNumItems() > 0)
    {
        return FALSE;
    }

    m_sDescIdentified = pItem->m_sDescIdentified;
    m_sDescription = pItem->m_sDescription;
    m_sLocalizedName = pItem->m_sLocalizedName;
    m_sTag = pItem->m_sTag;
    m_oidPossessor = pItem->GetPossessor();
    if (pItem->m_pItemRepository != NULL)
    {
        m_pItemRepository = new CItemRepository(GetId(), FALSE);
    }
    int nProperty;
    m_nModelVariation = pItem->m_nModelVariation;
    m_nActiveProperties = pItem->m_nActiveProperties;
    if (m_nActiveProperties > 0)
    {
        m_pActiveProperties = new CSWItemProperty[m_nActiveProperties];
        for (nProperty = 0; nProperty < m_nActiveProperties; nProperty++)
        {
            m_pActiveProperties[nProperty] = pItem->m_pActiveProperties[nProperty];
        }
    }
    m_nPassiveProperties = pItem->m_nPassiveProperties;
    if (m_nPassiveProperties > 0)
    {
        m_pPassiveProperties = new CSWItemProperty[m_nPassiveProperties];
        for (nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            m_pPassiveProperties[nProperty] = pItem->m_pPassiveProperties[nProperty];
        }
    }
    m_nAddCost = pItem->m_nAddCost;
    m_nCharges = pItem->m_nCharges;
    m_nMaxCharges = pItem->m_nMaxCharges;
    m_nBaseAC = pItem->m_nBaseAC;
    m_bInfinite = pItem->m_bInfinite;
    m_nStackSize = pItem->m_nStackSize;
    m_nWeight = pItem->m_nWeight;
    m_bIdentified = pItem->m_bIdentified;
    m_nUpgrades = pItem->m_nUpgrades;
    m_nUpgradeLevel = pItem->m_nUpgradeLevel;
    memcpy(m_anUpgradeSlot, pItem->m_anUpgradeSlot, sizeof(m_anUpgradeSlot));
    m_nBodyVariation = pItem->m_nBodyVariation;
    m_nTextureVar = pItem->m_nTextureVar;
    m_bNonEquippable = pItem->m_bNonEquippable;
    m_nBaseItem = pItem->GetBaseItemType();
    for (int i = 0; i < 6; i++)
    {
        m_anArmorModelPart[i] = pItem->m_anArmorModelPart[i];
    }
    g_pAppManager->GetServerExoApp()->GetModule()->AddObjectToLookupTable(
        m_sTag, GetId());
    return TRUE;
}
// PC 0x00568520 GOG 0x00568650 Xbox 0x001F64C0
void CSWSItem::CloseItemForAllPlayers()
{
    CExoLinkedList<CSWSClient>* pPlayerList;
    CExoLinkedListNode* pPosition;
    int nBaseItem;

    nBaseItem = m_nBaseItem;
    CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem);
    if (pBaseItem != NULL && pBaseItem->m_bContainer)
    {
        pPlayerList = g_pAppManager->GetServerExoApp()->GetPlayerList();
        for (pPosition = pPlayerList->GetHeadPos(); pPosition != NULL;
             pPlayerList->GetNext(pPosition))
        {
            CSWSPlayer* pPlayer =
                (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
            if (pPlayer != NULL)
            {
                CSWSObject* pPlayerObject = pPlayer->GetGameObject();
                if (pPlayerObject != NULL &&
                    pPlayer->m_pContainerGUI->m_oidContainer == m_nId)
                {
                    CloseInventory(pPlayerObject->m_nId);
                }
            }
        }
    }
}
// PC 0x005685B0 GOG 0x005686E0 Xbox 0x001F6550
BOOL CSWSItem::AcquireItem(CSWSItem** ppItem, OBJECT_ID oidPossessor,
                           BOOL bDisplayFeedback)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CSWSItem* pContainer = NULL;
    BOOL bResult;

    if ((*ppItem)->GetPossessor() != oidPossessor)
    {
        pContainer = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
            (*ppItem)->GetPossessor());
        if (pContainer == NULL || pContainer->GetPossessor() != oidPossessor)
        {
            return FALSE;
        }
        oidPossessor = (*ppItem)->GetPossessor();
    }

    CItemRepository* pRepository = m_pItemRepository;
    CGameObject* pPossessor = g_pAppManager->GetServerExoApp()->GetGameObject(oidPossessor);
    if (pPossessor != NULL)
    {
        if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            pPossessor->AsSWSCreature()->RemoveItem(*ppItem, TRUE,
                                                    bDisplayFeedback, NULL);
        }
        else if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
        {
            pPossessor->AsSWSPlaceable()->RemoveItem(*ppItem);
        }
        else if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_ITEM &&
                 pPossessor->AsSWSItem()->m_pItemRepository != NULL)
        {
            CSWSItem* pItem = pPossessor->AsSWSItem();
            pItem->m_pItemRepository->RemoveItem(*ppItem);
        }
    }
    else if (pContainer != NULL &&
             g_pRules->m_pBaseItemArray->GetBaseItem((*ppItem)->GetBaseItemType())
                 ->m_bContainer &&
             g_pRules->m_pBaseItemArray->GetBaseItem(pContainer->GetBaseItemType())
                 ->m_bContainer)
    {
        return FALSE;
    }

    bResult = pRepository->AddItem(ppItem, TRUE, FALSE, TRUE);
    if (bResult == TRUE)
    {
        if (pPossessor == NULL && *ppItem != NULL)
        {
            (*ppItem)->RemoveFromArea();
        }
        if (*ppItem != NULL)
        {
            (*ppItem)->SetPossessor(m_nId, TRUE, bDisplayFeedback, OBJECT_INVALID);
        }
    }
    return bResult;
}
// PC 0x00568730 GOG 0x00568860 Xbox 0x001F66D0
void CSWSItem::DecrementUses(int nPropertyIndex, OBJECT_ID oidUser)
{

    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDebugFlags != 0)
    {
        return;
    }

    CSWItemProperty* pProperty = GetActiveProperty(nPropertyIndex);
    BOOL bChargeBased = FALSE;
    BOOL bDestroy = FALSE;
    BOOL bRecharges = FALSE;
    int nCharges;
    int nProperty;
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;

    switch (pProperty->m_nCostValue)
    {
    case CSWItemProperty::ACTIVATE_ITEM_SINGLE_USE:
        if (m_nStackSize > 1)
        {
            m_nStackSize--;
        }
        else
        {
            pProperty->m_bUseable = FALSE;
            bDestroy = TRUE;
        }
        break;
    case CSWItemProperty::ACTIVATE_ITEM_5_CHARGES:
        bChargeBased = TRUE;
        nCharges = 5;
        break;
    case CSWItemProperty::ACTIVATE_ITEM_4_CHARGES:
        bChargeBased = TRUE;
        nCharges = 4;
        break;
    case CSWItemProperty::ACTIVATE_ITEM_3_CHARGES:
        bChargeBased = TRUE;
        nCharges = 3;
        break;
    case CSWItemProperty::ACTIVATE_ITEM_2_CHARGES:
        bChargeBased = TRUE;
        nCharges = 2;
        break;
    case CSWItemProperty::ACTIVATE_ITEM_1_CHARGE:
        bChargeBased = TRUE;
        nCharges = 1;
        break;
    case CSWItemProperty::ACTIVATE_ITEM_1_USE_PER_DAY:
    case CSWItemProperty::ACTIVATE_ITEM_2_USES_PER_DAY:
    case CSWItemProperty::ACTIVATE_ITEM_3_USES_PER_DAY:
    case CSWItemProperty::ACTIVATE_ITEM_4_USES_PER_DAY:
    case CSWItemProperty::ACTIVATE_ITEM_5_USES_PER_DAY:
        bRecharges = TRUE;
        if (pProperty->m_nUsesPerDay > 0)
        {
            pProperty->m_nUsesPerDay--;
        }
        if (pProperty->m_nUsesPerDay < 1)
        {
            pProperty->m_bUseable = FALSE;
        }
        break;
    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_1_MINUTE:
    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_2_MINUTES:
    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_3_MINUTES:
    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_4_MINUTES:
    case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_5_MINUTES:
        bRecharges = TRUE;
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
            &nCalendarDay, &nTimeOfDay);
        pProperty->m_nLastUseDay = nCalendarDay;
        pProperty->m_nLastUseTime = nTimeOfDay;
        pProperty->m_bUseable = FALSE;
        break;
    }

    if (bChargeBased)
    {
        if (m_nCharges >= nCharges)
        {
            m_nCharges -= nCharges;
        }
        for (nProperty = 0; nProperty < m_nActiveProperties; nProperty++)
        {
            pProperty = GetActiveProperty(nProperty);
            if (pProperty != NULL &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
            {
                int nCostValue = pProperty->m_nCostValue;
                if ((nCostValue == CSWItemProperty::ACTIVATE_ITEM_5_CHARGES &&
                     m_nCharges < 5) ||
                    (nCostValue == CSWItemProperty::ACTIVATE_ITEM_4_CHARGES &&
                     m_nCharges < 4) ||
                    (nCostValue == CSWItemProperty::ACTIVATE_ITEM_3_CHARGES &&
                     m_nCharges < 3) ||
                    (nCostValue == CSWItemProperty::ACTIVATE_ITEM_2_CHARGES &&
                     m_nCharges < 2) ||
                    (nCostValue == CSWItemProperty::ACTIVATE_ITEM_1_CHARGE &&
                     m_nCharges < 1))
                {
                    pProperty->m_bUseable = FALSE;
                }
            }
        }
    }

    if ((unsigned char)pProperty->m_bUseable == FALSE)
    {
        if (GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_STIMULANT ||
            GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
            GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC)
        {
            bDestroy = TRUE;
        }
        else if (bChargeBased)
        {
            int nProperties = m_nActiveProperties;
            for (nProperty = 0; nProperty < m_nActiveProperties; nProperty++)
            {
                CSWItemProperty* pChargeProperty = GetActiveProperty(nProperty);
                if (pChargeProperty != NULL &&
                    pChargeProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
                {
                    int nCostValue = pChargeProperty->m_nCostValue;
                    if ((nCostValue == CSWItemProperty::ACTIVATE_ITEM_5_CHARGES ||
                         nCostValue == CSWItemProperty::ACTIVATE_ITEM_4_CHARGES ||
                         nCostValue == CSWItemProperty::ACTIVATE_ITEM_3_CHARGES ||
                         nCostValue == CSWItemProperty::ACTIVATE_ITEM_2_CHARGES ||
                         nCostValue == CSWItemProperty::ACTIVATE_ITEM_1_CHARGE) &&
                        (unsigned char)pChargeProperty->m_bUseable != FALSE)
                    {
                        break;
                    }
                }
            }
            if (nProperty == nProperties)
            {
                bDestroy = TRUE;
            }
        }
    }

    if (bDestroy && !bRecharges)
    {
        CSWSPlayer* pPlayer =
            g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidUser);
        if (pPlayer != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerPlayerItemUpdate_DestroyItem(pPlayer, GetId());
        }
        m_bDeleting = 1;
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidUser, GetId(), CServerAIMaster::EVENT_DESTROY_OBJECT);
    }
    else
    {
        UpdateUsedActiveProperties();
    }
}
// PC 0x00568A90 GOG 0x00568BC0 Xbox 0x001F7560
void CSWSItem::AddProperty(unsigned short nPropertyType, unsigned short nSubtype,
                          unsigned short nCostValue, unsigned char nParam1Value,
                          CExoArrayList<CExoString>& aStrings)
{
    CExoString sProperty;
    CExoString sSubTypeResRef;
    int nCostTableResRef = 0;
    int nParam1ResRef = -1;
    BOOL bHasSubtype;
    BOOL bHasParam1;
    {
        int nName = -1;

        bool bFailed;
        {
            CExoString sColumn("Name");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
            bFailed = pTable->GetINTEntry(nPropertyType, sColumn, &nName) == FALSE;
        }
        if (bFailed)
            return;

        {
            CExoString sColumn("SubTypeResRef");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
            bHasSubtype = pTable->GetCExoStringEntry(
                nPropertyType, sColumn, &sSubTypeResRef);
        }
        {
            CExoString sColumn("CostTableResRef");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
            pTable->GetINTEntry(nPropertyType, sColumn, &nCostTableResRef);
        }
        {
            CExoString sColumn("Param1ResRef");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pItemPropDef;
            bHasParam1 = pTable->GetINTEntry(nPropertyType, sColumn, &nParam1ResRef);
        }

        sProperty = g_pAppManager->GetClientExoApp()->GetGUIString(nName);
    }
    if (bHasSubtype || bHasParam1 || nCostTableResRef)
    {
        sProperty = sProperty + ":";
        if (bHasSubtype)
        {
            C2DA* pSubtypeTable = new C2DA(sSubTypeResRef, FALSE);
            if (!pSubtypeTable->Load2DArray())
                return;

            int nTableRef;
            int nSubtypeName = -1;
            pSubtypeTable->GetINTEntry(nSubtype, "Name", &nSubtypeName);
            bool bHasCost;
            {
                CExoString sColumn("CostTableResRef");
                bHasCost = pSubtypeTable->GetINTEntry(nSubtype, sColumn, &nTableRef)
                    && nTableRef != 0;
            }
            if (bHasCost)
                nCostTableResRef = nTableRef;
            if (pSubtypeTable->GetINTEntry(nSubtype, "Param1ResRef", &nTableRef))
            {
                bHasParam1 = TRUE;
                nParam1ResRef = nTableRef;
            }
            delete pSubtypeTable;

            if (nPropertyType == CSWItemProperty::ITEM_PROPERTY_DAMAGE_BONUS &&
                (nSubtype == CSWItemProperty::DAMAGE_SUBTYPE_BLUDGEONING ||
                 nSubtype == CSWItemProperty::DAMAGE_SUBTYPE_PIERCING ||
                 nSubtype == CSWItemProperty::DAMAGE_SUBTYPE_SLASHING))
            {
                sProperty = sProperty + " " +
                    g_pAppManager->GetClientExoApp()->GetGUIString(
                        GUI_STRREF_DAMAGE_PHYSICAL);
            }
            else
            {
                sProperty = sProperty + " " +
                    g_pAppManager->GetClientExoApp()->GetGUIString(nSubtypeName);
            }

            if (bHasParam1 || nCostTableResRef)
                sProperty = sProperty + ",";
        }

        if (nCostTableResRef)
        {
            C2DA* pCostTable = g_pRules->Get2DArrays()->GetIPRPCostTable(nCostTableResRef);
            int nCostName = -1;
            pCostTable->GetINTEntry(nCostValue, "Name", &nCostName);
            sProperty = sProperty + " " +
                g_pAppManager->GetClientExoApp()->GetGUIString(nCostName);
            if (bHasParam1)
                sProperty = sProperty + ",";
        }
        if (bHasParam1)
        {
            C2DA* pParamTable = g_pRules->Get2DArrays()->GetIPRPParamTable(nParam1ResRef);
            int nParamName = -1;
            pParamTable->GetINTEntry(nParam1Value, "Name", &nParamName);
            sProperty = sProperty + " " +
                g_pAppManager->GetClientExoApp()->GetGUIString(nParamName);
        }
    }
    aStrings.Add(sProperty);
}

// PC 0x005678C0 GOG 0x005679F0 Xbox 0x001F58D0
void CSWSItem::UpdateUsedActiveProperties()
{
    if (NWSITEM_DEBUG)
    {
        EXOLOG("CSWSItem::UpdateUsedActiveProperties() weight %d\n", GetWeight());
    }
    unsigned char aUsesLeft[MAX_TRACKED_ACTIVE_PROPERTIES];
    int nProperty;
    unsigned char nUsableMask = 0;
    for (nProperty = 0; nProperty < MAX_TRACKED_ACTIVE_PROPERTIES; nProperty++)
        aUsesLeft[nProperty] = 0;

    for (nProperty = 0; nProperty < m_nActiveProperties; nProperty++)
    {
        CSWItemProperty* pItemProperty = GetActiveProperty(nProperty);
        if (pItemProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
        {
            switch (pItemProperty->m_nCostValue)
            {
            case CSWItemProperty::ACTIVATE_ITEM_SINGLE_USE:
                if ((unsigned char)pItemProperty->m_bUseable != FALSE)
                {
                    if (nProperty < MAX_TRACKED_ACTIVE_PROPERTIES)
                        aUsesLeft[nProperty] = GetUsedActivePropertyUsesLeft(nProperty);
                    nUsableMask |= ACTIVE_PROPERTY_MASK << nProperty;
                }
                break;
            case CSWItemProperty::ACTIVATE_ITEM_5_CHARGES:
            case CSWItemProperty::ACTIVATE_ITEM_4_CHARGES:
            case CSWItemProperty::ACTIVATE_ITEM_3_CHARGES:
            case CSWItemProperty::ACTIVATE_ITEM_2_CHARGES:
            case CSWItemProperty::ACTIVATE_ITEM_1_CHARGE:
                if (m_nCharges > 0)
                {
                    if (nProperty < MAX_TRACKED_ACTIVE_PROPERTIES)
                        aUsesLeft[nProperty] = GetUsedActivePropertyUsesLeft(nProperty);
                    nUsableMask |= ACTIVE_PROPERTY_MASK << nProperty;
                }
                break;
            case CSWItemProperty::ACTIVATE_ITEM_1_USE_PER_DAY:
            case CSWItemProperty::ACTIVATE_ITEM_2_USES_PER_DAY:
            case CSWItemProperty::ACTIVATE_ITEM_3_USES_PER_DAY:
            case CSWItemProperty::ACTIVATE_ITEM_4_USES_PER_DAY:
            case CSWItemProperty::ACTIVATE_ITEM_5_USES_PER_DAY:
                if (pItemProperty->m_nUsesPerDay > 0)
                {
                    if (nProperty < MAX_TRACKED_ACTIVE_PROPERTIES)
                        aUsesLeft[nProperty] = GetUsedActivePropertyUsesLeft(nProperty);
                    nUsableMask |= ACTIVE_PROPERTY_MASK << nProperty;
                }
                break;
            case CSWItemProperty::ACTIVATE_ITEM_UNLIMITED:
            case CSWItemProperty::ACTIVATE_ITEM_UNLIMITED_ALT:
            case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_1_MINUTE:
            case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_2_MINUTES:
            case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_3_MINUTES:
            case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_4_MINUTES:
            case CSWItemProperty::ACTIVATE_ITEM_RECHARGE_5_MINUTES:
                nUsableMask |= ACTIVE_PROPERTY_MASK << nProperty;
                break;
            }
        }
    }

    unsigned char nChangedMask = 0;
    for (nProperty = 0; nProperty < MAX_TRACKED_ACTIVE_PROPERTIES; nProperty++)
    {
        if (aUsesLeft[nProperty] != m_aActivePropertyUsesLeft[nProperty])
            nChangedMask |= ACTIVE_PROPERTY_MASK << nProperty;
    }

    if (nUsableMask != m_nUsableActivePropertyMask || nChangedMask != 0)
    {
        m_nUsableActivePropertyMask = nUsableMask;
        for (nProperty = 0; nProperty < MAX_TRACKED_ACTIVE_PROPERTIES; nProperty++)
            m_aActivePropertyUsesLeft[nProperty] = aUsesLeft[nProperty];

        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        CSWSPlayer* pPlayer = g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_oidPossessor);
        if (pPlayer != NULL)
            pMessage->SendServerToPlayerUpdateActiveItemProperties(
                pPlayer, GetId(), m_nUsableActivePropertyMask,
                nChangedMask, m_aActivePropertyUsesLeft);
    }
}
// PC 0x00569240 GOG 0x00569370 Xbox 0x001F6A30
void CSWSItem::AddAttackModifierProperties(CExoString& sString)
{
    if (NWSITEM_DEBUG)
    {
        CloseItemForAllPlayers();
    }
    int nAttackModifier = 0;
    CExoString sAttackModifier;
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ATTACK_BONUS) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ATTACK_PENALTY) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_DECREASED_ATTACK_MODIFIER) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS))
    {
        for (int nProperty = 0; nProperty < m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((1 << pProperty->m_nUpgradeType) & m_nUpgrades)))
            {
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS ||
                    pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ATTACK_BONUS)
                    nAttackModifier += pProperty->m_nCostValue;
                if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ATTACK_PENALTY ||
                    pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_DECREASED_ATTACK_MODIFIER)
                    nAttackModifier -= pProperty->m_nCostValue;
            }
        }
    }
    CExoString sSuffix = g_pSWTlkTable->GetSimpleString(TLK_STRREF_ATTACK_MODIFIER_SUFFIX);
    if (nAttackModifier < 0)
    {
        if (GetBaseItemType() == 45)
        {
            sAttackModifier.Format("%s: %d%s\n", g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_ITEM_ATTACK_MODIFIER).CStr(), nAttackModifier, sSuffix);
        }
        else
        {
            sAttackModifier.Format("%s: %d\n", g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_ITEM_ATTACK_MODIFIER).CStr(), nAttackModifier);
        }
        sString = sString + sAttackModifier;
    }
    else if (nAttackModifier > 0)
    {
        if (GetBaseItemType() == 45)
        {
            sAttackModifier.Format("%s: +%d%s\n", g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_ITEM_ATTACK_MODIFIER).CStr(), nAttackModifier, sSuffix);
        }
        else
        {
            sAttackModifier.Format("%s: +%d\n", g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_ITEM_ATTACK_MODIFIER).CStr(), nAttackModifier);
        }
        sString = sString + sAttackModifier;
    }
    if (GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS_VS_ALIGNMENT_GROUP) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS_VS_RACIAL_GROUP) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ATTACK_BONUS_VS_ALIGNMENT_GROUP) ||
        GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_ATTACK_BONUS_VS_RACIAL_GROUP))
    {
        if (nAttackModifier == 0)
            sString = sString + g_pAppManager->GetClientExoApp()->GetGUIString(
                GUI_STRREF_ITEM_ATTACK_MODIFIER) + ": ";
        AddAttackBonusStrings(CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS_VS_ALIGNMENT_GROUP, sString);
        AddAttackBonusStrings(CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS_VS_RACIAL_GROUP, sString);
        AddAttackBonusStrings(CSWItemProperty::ITEM_PROPERTY_ATTACK_BONUS_VS_ALIGNMENT_GROUP, sString);
        AddAttackBonusStrings(CSWItemProperty::ITEM_PROPERTY_ATTACK_BONUS_VS_RACIAL_GROUP, sString);
    }
    sString = sString + "\n";
}
// PC 0x00569620 GOG 0x00569750 Xbox 0x001F6D70
CSWSItem::~CSWSItem()
{
    OBJECT_ID oidClient =
        g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId());
    CSWCItem* pClientItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidClient);
    if (pClientItem != NULL)
    {
        CGameObject* pObject;
        if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->Delete(
                oidClient, &pObject) == CGameObjectArray::SUCCESS &&
            pObject != NULL)
            delete pClientItem;
    }

    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL)
        pModule->RemoveObjectFromLookupTable(m_sTag, GetId());

    if (m_pItemRepository != NULL)
    {
        delete m_pItemRepository;
        m_pItemRepository = NULL;
    }
    if (m_pActiveProperties != NULL)
    {
        delete[] m_pActiveProperties;
        m_pActiveProperties = NULL;
    }
    if (m_pPassiveProperties != NULL)
    {
        delete[] m_pPassiveProperties;
        m_pPassiveProperties = NULL;
    }
    if (GetArea() != NULL)
        RemoveFromArea();
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->RemoveObject(this);
}
// PC 0x005697C0 GOG 0x005698F0 Xbox 0x001F6EC0
void CSWSItem::EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                           void* pEventData, unsigned long nCalendarDay,
                           unsigned long nTimeOfDay)
{
    if (nEventId == CServerAIMaster::EVENT_TIMED_EVENT)
    {
        if (pEventData != NULL)
            g_pVirtualMachine->RunScriptSituation(pEventData, GetId());
    }
    else if (nEventId == CServerAIMaster::EVENT_DECREMENT_STACKSIZE)
    {
        OBJECT_ID oidPossessor = m_oidPossessor;
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidPossessor);
        if (m_nStackSize > 1)
            m_nStackSize--;
        else
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), GetId(), CServerAIMaster::EVENT_DESTROY_OBJECT);

        if (pCreature != NULL && pCreature->m_pInventory->GetItemInInventory(this))
            pCreature->m_nEquippedWeight -=
                g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_nTenthLBS;
    }
    else if (nEventId == CServerAIMaster::EVENT_DESTROY_OBJECT)
    {
        if (m_bDestroyable)
        {
            CloseItemForAllPlayers();
            OBJECT_ID oidPossessor = m_oidPossessor;
            CGameObject* pPossessor =
                g_pAppManager->GetServerExoApp()->GetGameObject(oidPossessor);
            if (pPossessor != NULL)
            {
                if (pPossessor->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                {
                    CSWSCreature* pCreature = pPossessor->AsSWSCreature();
                    pCreature->RemoveItem(this, FALSE, TRUE, NULL);
                    if (pCreature->m_bInParty && pEventData == (void*)1)
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(
                            GUI_STATUS_ITEM_LOST, 0);
                }
                else if (pPossessor->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
                {
                    CSWSItem* pItem = pPossessor->AsSWSItem();
                    if (pItem->m_pItemRepository->GetItemInRepository(this) == TRUE)
                        pItem->m_pItemRepository->RemoveItem(this);
                    SetPossessor(OBJECT_INVALID, TRUE, TRUE, OBJECT_INVALID);
                }
                else if (pPossessor->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                {
                    CSWSPlaceable* pPlaceable = pPossessor->AsSWSPlaceable();
                    if (pPlaceable->m_bHasInventory == TRUE &&
                        pPlaceable->m_pcItemRepository->GetItemInRepository(this) == TRUE)
                        pPlaceable->m_pcItemRepository->RemoveItem(this);
                    SetPossessor(OBJECT_INVALID, TRUE, TRUE, OBJECT_INVALID);
                }
                else if (pPossessor->m_nObjectType == CGameObject::OBJECT_TYPE_STORE)
                {
                    CSWSStore* pStore = pPossessor->AsSWSStore();
                    if (pStore->GetItemInInventory(GetId()) == TRUE)
                        pStore->RemoveItem(this);
                    SetPossessor(OBJECT_INVALID, TRUE, TRUE, OBJECT_INVALID);
                }
            }
            RemoveFromArea();
            delete this;
        }
    }
}
// PC 0x00569A00 GOG 0x00569B30 Xbox 0x001F7100
void CSWSItem::InitRepository(OBJECT_ID oidOwner)
{
    if (m_pItemRepository != NULL)
    {
        delete m_pItemRepository;
        m_pItemRepository = NULL;
    }
    EXOXBOXASSERT(g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType()));
    if (g_pRules->m_pBaseItemArray->GetBaseItem(GetBaseItemType())->m_bContainer)
    {
        m_pItemRepository = new CItemRepository(oidOwner, FALSE);
    }
}
// PC 0x00569AA0 GOG 0x00569BD0 Xbox 0x001F71B0
void CSWSItem::ReadContainerItemsFromGff(CResGFF* pRes, CResStruct* pStruct)
{
    CResList list;
    CResStruct itemStruct;
    BOOL bObjectIdSuccess;
    BOOL bFieldSuccess;
#ifndef _XBOX
    CSWSItem* pNewItem;
#endif

    if (m_pItemRepository == NULL)
    {
        return;
    }

    if (pRes->GetList(&list, pStruct, "ItemList") != TRUE)
    {
        return;
    }

    for (unsigned long i = 0; i < pRes->GetListCount(&list); i++)
    {
        pRes->GetListElement(&itemStruct, &list, i);
        OBJECT_ID oidItem = pRes->ReadFieldDWORD(&itemStruct, "ObjectId", bObjectIdSuccess,
                                       OBJECT_INVALID);
#ifdef _XBOX
        {
            CSWSItem* pItem = new CSWSItem(oidItem);
            if (pItem == NULL)
            {
                continue;
            }

            if (!pItem->LoadItem(pRes, &itemStruct))
            {
                delete pItem;
                continue;
            }
#else
        pNewItem = new CSWSItem(oidItem);
        {
            CSWSItem* pItem = pNewItem;
            if (pNewItem == NULL)
            {
                continue;
            }

            if (!pNewItem->LoadItem(pRes, &itemStruct))
            {
                delete pNewItem;
                continue;
            }
#endif

            pRes->ReadFieldBYTE(&itemStruct, "Repos_PosX", bFieldSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
            pRes->ReadFieldBYTE(&itemStruct, "Repos_Posy", bFieldSuccess, CSWItemProperty::UPGRADE_TYPE_NONE);
            if (m_pItemRepository->AddItem(&pItem, TRUE, FALSE, TRUE) && pItem != NULL)
            {
                pItem->SetPossessor(m_nId, TRUE, FALSE, OBJECT_INVALID);
            }
        }
    }
}
// PC 0x00569C30 GOG 0x00569D60 Xbox 0x001F7300
CSWSItem* CSWSItem::SplitItem(int nCount)
{
    CSWSItem* pNewItem;

    if (nCount <= 0 || nCount >= m_nStackSize)
    {
        return NULL;
    }

    pNewItem = new CSWSItem(OBJECT_INVALID);
    pNewItem->CopyItem(this);
    if (pNewItem != NULL)
    {
        m_nStackSize -= nCount;
        pNewItem->m_nStackSize = nCount;
    }

    return pNewItem;
}
// PC 0x00569CE0 GOG 0x00569E10 Xbox 0x001F7360
int CItemRepository::ClearItems()
{
    m_lstItems.RemoveAll(FALSE);
    m_nNewItems = 0;
    return 0;
}
// PC 0x00569CF0 GOG 0x00569E20 Xbox 0x001F7370
CExoString CSWSItem::GetPropertyDescription()
{
    CExoArrayList<CExoString> aStrings;
    CExoString sString;

    if (GetBaseItem()->GetItemType() != CSWBaseItem::ITEM_TYPE_NO_PROPERTY_DESCRIPTION &&
        GetBaseItem()->GetItemType() != CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE &&
        GetBaseItem()->GetItemType() != CSWBaseItem::ITEM_TYPE_NO_PROPERTY_DESCRIPTION_49)
    {
        AddAttributeRequirements(sString);
        AddFeatRequirements(sString);
        AddGenderRequirements(sString);
        AddSubraceRequirements(sString);
        AddPCRequirements(sString);
        AddCNPCRequirements(sString);
        if (GetBaseItem()->GetWeaponType() != 0 || GetBaseItemType() == 45)
        {
            AddDamageProperties(sString);
            AddRangeProperties(sString);
            if (GetBaseItemType() != 45)
            {
                AddCriticalThreatProperties(sString);
            }
            AddOnHitProperties(sString);
            AddWeaponSizeProperties(sString);
        }
        AddAttackModifierProperties(sString);
        AddDefenceProperties(sString);
        AddMiscellaneousProperties(sString);
    }

    CExoString sDescription;
    CExoLocString* pDescription = &m_sDescIdentified;
    pDescription->GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sDescription, 0);
    if (sDescription == "")
    {
        sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_NO_DESCRIPTION);
    }
    sDescription = sString + sDescription;
    return sDescription;
}
// PC 0x00569F30 GOG 0x0056A060 Xbox 0x001F8850
CExoString CSWSItem::GetKeyedPropertyString(unsigned char nUpgradeIndex)
{
    CExoArrayList<CExoString> aStrings;
    int nProperty;
    CSWItemProperty* pProperty;
    int nActiveProperties;
    int nPassiveProperties;

    nActiveProperties = m_nActiveProperties;
    for (nProperty = 0; nProperty < nActiveProperties; nProperty++)
    {
        pProperty = GetActiveProperty(nProperty);
        if (pProperty != NULL && pProperty->m_nUpgradeType == nUpgradeIndex)
        {
            if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS)
            {
                CExoString sProperty;
                int nCostValue = pProperty->m_nCostValue;
                if (nCostValue > 0)
                {
                    sProperty = sProperty +
                        g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_ATTACK) +
                        " +" + CExoString(pProperty->m_nCostValue) + ", " +
                        g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_DAMAGE) +
                        " +" + CExoString(pProperty->m_nCostValue);
                }
                aStrings.Add(sProperty);
            }
            else
            {
                unsigned char nParam1Value = pProperty->m_nParam1Value;
                unsigned short nCostValue = pProperty->m_nCostValue;
                unsigned short nSubtype = pProperty->m_nSubtype;
                AddProperty(pProperty->m_nPropertyName, nSubtype,
                            nCostValue, nParam1Value, aStrings);
            }
        }
        nActiveProperties = m_nActiveProperties;
    }

    nPassiveProperties = m_nPassiveProperties;
    for (nProperty = 0; nProperty < nPassiveProperties; nProperty++)
    {
        pProperty = GetPassiveProperty(nProperty);
        if (pProperty != NULL && pProperty->m_nUpgradeType == nUpgradeIndex)
        {
            if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ENHANCEMENT_BONUS)
            {
                CExoString sProperty;
                int nCostValue = pProperty->m_nCostValue;
                if (nCostValue > 0)
                {
                    sProperty = sProperty +
                        g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_ATTACK) +
                        " +" + CExoString(pProperty->m_nCostValue) + ", " +
                        g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_DAMAGE) +
                        " +" + CExoString(pProperty->m_nCostValue);
                }
                aStrings.Add(sProperty);
            }
            else
            {
                unsigned char nParam1Value = pProperty->m_nParam1Value;
                unsigned short nCostValue = pProperty->m_nCostValue;
                unsigned short nSubtype = pProperty->m_nSubtype;
                AddProperty(pProperty->m_nPropertyName, nSubtype,
                            nCostValue, nParam1Value, aStrings);
            }
        }
        nPassiveProperties = m_nPassiveProperties;
    }

    CExoString sString;
    GetSortedPropertyStrings(aStrings, sString);
    return sString;
}
// PC 0x0056B400 GOG 0x0056B530 Xbox 0x001F8E10
BOOL CSWSItem::LoadFromTemplate(const CResRef& cResRef)
{
    CResStruct resStruct;

    CResGFF* pGFF = new CResGFF(RESTYPE_UTI, "UTI ", cResRef);
    if (!pGFF->m_bLoaded)
    {
        delete pGFF;
        return FALSE;
    }

    pGFF->GetTopLevelStruct(&resStruct);
    LoadDataFromGff(pGFF, &resStruct);
    delete pGFF;
    return TRUE;
}
// PC 0x0056B4C0 GOG 0x0056B5F0 Xbox 0x001F8E90
BOOL CSWSItem::LoadItem(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = FALSE;
    CResRef cEquippedRes = pRes->ReadFieldCResRef(pStruct, "EquippedRes", bSuccess);
    if (bSuccess)
    {
        bSuccess = LoadFromTemplate(cEquippedRes);
        BOOL bFieldSuccess;
        BOOL bDropable = pRes->ReadFieldBYTE(pStruct, "Dropable", bFieldSuccess);
        if (bFieldSuccess)
            m_bDropable = bDropable;
        BOOL bPickpocketable = pRes->ReadFieldBYTE(pStruct, "Pickpocketable", bFieldSuccess);
        if (bFieldSuccess)
            m_bPickpocketable = bPickpocketable;
        return bSuccess;
    }
    else
    {
        bSuccess = FALSE;
        CResRef cInventoryRes = pRes->ReadFieldCResRef(pStruct, "InventoryRes", bSuccess);
        if (bSuccess)
        {
            bSuccess = LoadFromTemplate(cInventoryRes);
            BOOL bFieldSuccess;
            BOOL bDropable = pRes->ReadFieldBYTE(pStruct, "Dropable", bFieldSuccess);
            if (bFieldSuccess)
                m_bDropable = bDropable;
            BOOL bPickpocketable = pRes->ReadFieldBYTE(pStruct, "Pickpocketable", bFieldSuccess);
            if (bFieldSuccess)
                m_bPickpocketable = bPickpocketable;
        }
        else
        {
            LoadDataFromGff(pRes, pStruct);
            return TRUE;
        }
    }
    return bSuccess;
}

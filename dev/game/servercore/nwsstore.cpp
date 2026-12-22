#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "serveraimaster.h"
#include "nwsarea.h"
#include "nwsitem.h"
#include "nwsmodule.h"
#include "nwsobject.h"
#include "nwsplayer.h"
#include "nwsscriptevent.h"
#include "nwscript.h"
#include "gameobjectarray.h"
#include "nwsstore.h"

#define NWSSTORE_DEBUG 0

// PC 0x00570AE0 GOG 0x00570C10 Xbox 0x0025DC60
CSWSStore::CSWSStore(OBJECT_ID oidStore)
    : CSWSObject(CGameObject::OBJECT_TYPE_STORE, oidStore, 0)
{
    m_nInventoryIndex = 0;
    m_pItemRepository = new CItemRepository(m_nId, FALSE);
    m_nBonusMarkDown = 0;
    m_nBonusMarkUp = 0;
    m_nBuySellFlag = 3;
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddObject(this, 0);
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CSWSStore::AIUpdate()
{
}

// Dead code: not in the PC executable
int CSWSStore::CalculateItemBuyPrice(CSWSItem* pItem,
                                               OBJECT_ID oidCreature)
{
    if (pItem->m_bPlotObject)
    {
        return 0;
    }
    int nCost = pItem->GetCost();
    if (nCost == 0)
    {
        return 0;
    }
    if (nCost <= 1)
    {
        return 1;
    }
    return nCost;
}

// Dead code: not in the PC executable
int CSWSStore::CalculateItemSellPrice(CSWSItem* pItem,
                                                OBJECT_ID oidCreature)
{
    if (pItem->m_bPlotObject)
    {
        return 0;
    }
    int nCost = pItem->GetCost();
    if (nCost <= 1)
    {
        return 1;
    }
    return nCost;
}
// PC 0x00570BD0 GOG 0x00570D00 Xbox 0x0025DC10
int CSWSStore::RemoveItem(CSWSItem* pItem)
{
    return m_pItemRepository->RemoveItem(pItem);
}
// PC 0x00570BE0 GOG 0x00570D10 Xbox 0x0025DC20
BOOL CSWSStore::GetItemInInventory(OBJECT_ID oidItem)
{
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);

    return pItem != NULL &&
           m_pItemRepository->GetItemInRepository(pItem, FALSE) != 0;
}
// PC 0x00570C20 GOG 0x00570D50 Xbox 0x0025DD10
CSWSStore::~CSWSStore()
{
    delete m_pItemRepository;
    m_oidCustomer = OBJECT_INVALID;
    GetArea();
    g_pAppManager->m_pServerExoApp->GetServerAIMaster()->RemoveObject(this);

    CSWSModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        OBJECT_ID oidObject = m_nId;
        pModule->RemoveObjectFromLookupTable(m_sTag, oidObject);
    }
}
// PC 0x00570D00 GOG 0x00570E30 Xbox 0x0025DDA0
BOOL CSWSStore::SaveStore(CResGFF* pRes, CResStruct* pStruct)
{
    if (NWSSTORE_DEBUG)
    {
        EXOLOG("CSWSStore::SaveStore() item in repository %d\n", m_pItemRepository->m_lstItems.Contains(OBJECT_INVALID));
    }
    pRes->WriteFieldCExoString(pStruct, m_sTag, "Tag");
    pRes->WriteFieldCExoLocString(pStruct, m_lsName, "LocName");
    pRes->WriteFieldINT(pStruct, m_nMarkDown, "MarkDown");
    pRes->WriteFieldINT(pStruct, m_nMarkUp, "MarkUp");

    CResRef cScript(m_sOnOpenStore[0]);
    pRes->WriteFieldCResRef(pStruct, cScript, "OnOpenStore");
    pRes->WriteFieldBYTE(pStruct, m_nBuySellFlag, "BuySellFlag");

    CResList cItemList;
    pRes->AddList(&cItemList, pStruct, "ItemList");
    CItemRepository* pRepository = m_pItemRepository;
    unsigned long nIndex = 0;
    if (nIndex < (unsigned long)pRepository->m_lstItems.num)
    {
        do
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(nIndex);
            CResStruct cItemStruct;
            pRes->AddListElement(&cItemStruct, &cItemList, nIndex);
            pRes->WriteFieldDWORD(&cItemStruct, pItem->GetId(), "ObjectId");
            pRes->WriteFieldBYTE(&cItemStruct, pItem->m_bInfinite != 0,
                                 "Infinite");
            pItem->SaveItem(pRes, &cItemStruct);
            pRepository = m_pItemRepository;
            nIndex++;
        } while (nIndex < (unsigned long)pRepository->m_lstItems.num);
    }

    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fX, "XPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fY, "YPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fZ, "ZPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fX, "XOrientation");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fY, "YOrientation");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fZ, "ZOrientation");
    return TRUE;
}
// PC 0x00570EB0 GOG 0x00570FE0 Xbox 0x0025DF50
int CSWSStore::AddToArea(CSWSArea* pArea, float fX, float fY, float fZ,
                         BOOL bLoadingGame)
{
    if (NWSSTORE_DEBUG)
    {
        EXOLOG("CSWSStore::AddToArea() item in repository %d\n", m_pItemRepository->m_lstItems.Contains(OBJECT_INVALID));
    }
    int result = (int)pArea;

    if (pArea != NULL)
    {
        SetArea(pArea);
        Vector vPosition(fX, fY, fZ);
        SetPosition(vPosition, FALSE, TRUE, FALSE);
        result = GetArea()->AddObjectToArea(m_nId, bLoadingGame);
    }

    return result;
}

// Dead code: not in the PC executable
void CSWSStore::RemoveFromArea()
{
}
// PC 0x00570F10 GOG 0x00571040 Xbox 0x0025DFC0
void CSWSStore::EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                             void* pEventData, unsigned long nCalendarDay,
                             unsigned long nTimeOfDay)
{
    if (nEventId == CServerAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pEvent = (CScriptEvent*)pEventData;
        if (pEvent->m_nType == CSWSSCRIPTEVENT_EVENTTYPE_ON_OPEN)
        {
            m_oidEventCaller = oidCaller;
            g_pVirtualMachine->RunScript(&m_sOnOpenStore[0], m_nId, 1);
        }
        delete pEvent;
    }
    else if (nEventId == CServerAIMaster::EVENT_TIMED_EVENT)
    {
        if (pEventData != NULL)
        {
            g_pVirtualMachine->RunScriptSituation(pEventData, m_nId, TRUE);
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_DESTROY_OBJECT)
    {
        delete this;
    }
}
// PC 0x00570FA0 GOG 0x005710D0 Xbox 0x0025E050
BOOL CSWSStore::SellItem(CSWSItem* pItem, CSWSCreature* pCreature)
{
    if (NWSSTORE_DEBUG)
    {
        EXOLOG("CSWSStore::SellItem() item in repository %d\n", m_pItemRepository->m_lstItems.Contains(pItem->GetId()));
    }
    if (pItem->m_bInfinite)
    {
        CSWSItem* pNewItem = new CSWSItem(OBJECT_INVALID);
        pNewItem->CopyItem(pItem);
        pNewItem->m_bInfinite = 0;
        pNewItem->m_nStackSize = 1;
        OBJECT_ID oidCaller = m_nId;
        return pCreature->AcquireItem(&pNewItem, oidCaller, OBJECT_INVALID, TRUE);
    }
    else if (pItem->m_nStackSize > 1)
    {
        CSWSItem* pSplitItem = pItem->SplitItem(1);
        OBJECT_ID oidCaller = m_nId;
        return pCreature->AcquireItem(&pSplitItem, oidCaller, OBJECT_INVALID, TRUE);
    }
    else if (m_pItemRepository->RemoveItem(pItem))
    {
        OBJECT_ID oidCaller = m_nId;
        return pCreature->AcquireItem(&pItem, oidCaller, OBJECT_INVALID, TRUE);
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWSStore::RemoveItemFromInventory(CSWSItem* pItem)  // Xbox 0x0025DC10
{
    return m_pItemRepository->RemoveItem(pItem);
}

// Dead code: not in the PC executable
void CSWSStore::AddCustomer(CSWSPlayer* pPlayer)
{
    m_oidCustomer = pPlayer->GetGameObject()->GetId();
}

// Dead code: not in the PC executable
void CSWSStore::RemoveCustomer(CSWSPlayer* pPlayer)
{
    m_oidCustomer = OBJECT_INVALID;
}
// PC 0x005711E0 GOG 0x00571310 Xbox 0x0025E230
BOOL CSWSStore::LoadStore(CResGFF* pRes, CResStruct* pStruct, BOOL bFromTemplate)
{
    CResStruct cItemStruct;
    BOOL bSuccess;
    SetTag(pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess, ""));
    m_lsName = pRes->ReadFieldCExoLocString(pStruct, "LocName", bSuccess,
                                          CExoLocString());
    m_nMarkDown = pRes->ReadFieldINT(pStruct, "MarkDown", bSuccess, 0);
    m_nMarkUp = pRes->ReadFieldINT(pStruct, "MarkUp", bSuccess, 0);

    CExoString sScript;
    pRes->ReadFieldCResRef(pStruct, "OnOpenStore", bSuccess,
                          "").CopyToString(sScript);
    m_sOnOpenStore[0] = sScript;
    unsigned char nBuySellFlag = m_nBuySellFlag;
    m_nBuySellFlag = pRes->ReadFieldBYTE(pStruct, "BuySellFlag", bSuccess,
                                        nBuySellFlag);

    CExoArrayList<CSWSItem*> lstItems;
    CResList cItemList;
    CSWSItem* pItem;
    BOOL bHasList = pRes->GetList(&cItemList, pStruct, "ItemList");
    if (bHasList)
    {
        for (unsigned long nIndex = 0; nIndex < pRes->GetListCount(&cItemList);
             nIndex++)
        {
            pItem = NULL;
            pRes->GetListElement(&cItemStruct, &cItemList, nIndex);
            OBJECT_ID oidItem = pRes->ReadFieldDWORD(
                &cItemStruct, "ObjectId", bSuccess, OBJECT_INVALID);
            if (g_pAppManager->GetServerExoApp()->GetGameObject(oidItem) == NULL)
            {
                pItem = new CSWSItem(oidItem);
                if (pItem != NULL)
                {
                    if (bFromTemplate)
                    {
                        CResRef cInventoryRes = pRes->ReadFieldCResRef(
                            &cItemStruct, "InventoryRes", bSuccess, "");
                        if (!bSuccess || !pItem->LoadFromTemplate(cInventoryRes))
                        {
                            delete pItem;
                            pItem = NULL;
                        }
                    }
                    else if (!pItem->LoadItem(pRes, &cItemStruct))
                    {
                        delete pItem;
                        pItem = NULL;
                    }
                    if (pItem != NULL)
                    {
                        BOOL bInfinite = pRes->ReadFieldBYTE(
                            &cItemStruct, "Infinite", bSuccess, 0);
                        pItem->m_bInfinite = bInfinite;
                        unsigned long nCost = pItem->GetCost();
                        int nInsert = -1;
                        for (int i = 0; i < lstItems.num && nInsert == -1; i++)
                        {
                            if (lstItems[i]->GetCost() < nCost)
                                nInsert = i;
                        }
                        if (nInsert != -1)
                            lstItems.Insert(pItem, nInsert);
                        else
                            lstItems.Add(pItem);
                    }
                }
            }
        }
    }
    for (int i = lstItems.num - 1; i >= 0; i--)
    {
        if (AddItemToInventory(&lstItems[i]) && pItem != NULL)
        {
            OBJECT_ID oidStore = m_nId;
            lstItems[i]->SetPossessor(oidStore, TRUE, TRUE, OBJECT_INVALID);
        }
    }
    OBJECT_ID oidStore = m_nId;
    g_pAppManager->GetServerExoApp()->GetModule()->AddObjectToLookupTable(
        m_sTag, oidStore);
    return TRUE;
}
// PC 0x00571670 GOG 0x005717A0 Xbox 0x0025E630
BOOL CSWSStore::AcquireItem(CSWSItem* pItem, BOOL bAppend)
{
    if (pItem == NULL || pItem->m_bPlotObject)
        return FALSE;

    pItem->SetIdentified(TRUE);
    OBJECT_ID oidPossessor = pItem->m_oidPossessor;
    CGameObject* pPossessor = g_pAppManager->GetServerExoApp()->GetGameObject(
        oidPossessor);
    if (pPossessor != NULL)
    {
        if (pPossessor->AsSWSCreature() != NULL)
        {
            pPossessor->AsSWSCreature()->RemoveItem(pItem, TRUE, TRUE, NULL);
        }
        else if (pPossessor->AsSWSItem() != NULL)
        {
            CSWSCreature* pCreature =
                g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                    pPossessor->AsSWSItem()->m_oidPossessor);
            if (pCreature != NULL)
                pCreature->RemoveItem(pItem, TRUE, TRUE, NULL);
        }
    }

    CSWSItem* pInventoryItem =
        g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(
            m_pItemRepository->FindItemWithTag(pItem->m_sTag));
    if (pInventoryItem != NULL && pInventoryItem->CompareItem(pItem))
    {
        if (pInventoryItem->m_bInfinite)
        {
            delete pItem;
            return TRUE;
        }
        else
        {
            pInventoryItem->m_nStackSize++;
            delete pItem;
            return TRUE;
        }
    }
    else
    {
        pItem->SetPossessor(m_nId, TRUE, TRUE, OBJECT_INVALID);
        return AddItemToInventory(&pItem, bAppend);
    }
}
// PC 0x005710F0 GOG 0x00571220 Xbox 0x0025E140
BOOL CSWSStore::AddItemToInventory(CSWSItem** ppItem, BOOL bAppend)
{
    if (NWSSTORE_DEBUG)
    {
        m_pItemRepository->m_lstItems.Add((*ppItem)->GetId());
    }
    if (bAppend)
    {
        m_pItemRepository->AddItem(ppItem, TRUE, FALSE, TRUE);
        return TRUE;
    }

    unsigned long nCost = (*ppItem)->GetCost();
    CSWSItem* pItem = m_pItemRepository->ItemListGetItem(0);

    BOOL bAddToEnd = (pItem == NULL || pItem->GetCost() <= nCost);
    if (bAddToEnd)
    {
        m_pItemRepository->AddItem(ppItem, TRUE, FALSE, TRUE);
        return TRUE;
    }
    else
    {
        for (int nIndex = m_pItemRepository->m_lstItems.num - 1; ; nIndex--)
        {
            pItem = m_pItemRepository->ItemListGetItem(nIndex);
            if (pItem != NULL)
            {
                if (pItem->GetId() == (*ppItem)->GetId())
                    break;
                if (pItem->GetCost() > nCost)
                {
                    m_pItemRepository->InsertItem(*ppItem, nIndex);
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
// PC 0x005717C0 GOG 0x005718F0 Xbox 0x0025E780
BOOL CSWSStore::LoadFromTemplate(const CResRef& cResRef, BOOL bFromTemplate)
{
    CResStruct stTop;
    CResGFF* pRes = new CResGFF(RESTYPE_UTM, "UTM ", cResRef);

    if (!pRes->m_bLoaded)
    {
        delete pRes;
        CExoString sMessage;
        CExoString sResRef;
        cResRef.CopyToString(sResRef);
        sMessage.Format("Store template %s doesn't exist.\n", sResRef.CStr());
        return FALSE;
    }
    else
    {
        pRes->GetTopLevelStruct(&stTop);
        LoadStore(pRes, &stTop, bFromTemplate);
        delete pRes;
        return TRUE;
    }
}

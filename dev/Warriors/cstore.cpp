///////////////////////////////////////////////////////////////////////////////
//  cstore.cpp
//
//  A merchant's store: its prices, its template, and the store panel.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cstore.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "aimaster.h"
#include "scriptevent.h"
#include "cguimanager.h"
#include "cpanelstore.h"
#include "cfloatymanager.h"
#include "cresstore.h"
#include "resgff.h"
#include "../script/script.h"

//
// Why the in-game panels and floaty texts are hidden while a store is open.
#define STORE_HIDE_REASON           4

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004FA500
CStore::CStore()
{
    SetParents();
    m_fMarkUp = 1.0f;
    m_fMarkDown = 1.0f;
}

// PC 0x004F9FA0
CStore::~CStore()
{
}

// PC 0x004F9B80
BOOL CStore::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = FALSE;
    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }

    m_fMarkUp = pRes->ReadFieldFLOAT(pStruct, "BuyMultiplier", bSuccess, 1.0f);
    m_fMarkDown = pRes->ReadFieldFLOAT(pStruct, "SellMultiplier", bSuccess, 1.0f);
    return TRUE;
}

// PC 0x004F9BF0
BOOL CStore::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (!CGameObject::Save(pRes, pStruct))
    {
        return FALSE;
    }

    pRes->WriteFieldFLOAT(pStruct, m_fMarkUp, "BuyMultiplier", 1.0f);
    pRes->WriteFieldFLOAT(pStruct, m_fMarkDown, "SellMultiplier", 1.0f);
    return TRUE;
}

// PC 0x004FA5B0
void CStore::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_STO);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResStore();
        strncpy(((CResStore*)m_pStaticCResObject)->m_szFileType, "STO ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_STO, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004F9C70
void CStore::OpenStore()
{
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))
    {
        return;
    }

    g_pAppBase->GetGuiManager()->ShowAllInGameGUIs(FALSE, STORE_HIDE_REASON);
    CFloatyManager().ShowAllElements(FALSE, STORE_HIDE_REASON);
    //

    g_pAppBase->GetGuiManager()->NewPanel(PANEL_STORE, 0);
    ((CPanelStore*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))->SetStore(this);
    ((CPanelStore*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))->SetPlayerInventoryItems();
    ((CPanelStore*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))->SetStoreItems();
    g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE)->SetVisible(TRUE);

    CScriptEvent* pScriptEvent = new CScriptEvent;
    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_OPENSTORE;
    pScriptEvent->SetObjectID(0, m_oidSelf.GetId());
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
}

// PC 0x004F9DF0
void CStore::CloseStore()
{
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))
    {
        return;
    }

    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STORE);
    g_pAppBase->GetGuiManager()->ShowAllInGameGUIs(TRUE, STORE_HIDE_REASON);
    CFloatyManager().ShowAllElements(TRUE, STORE_HIDE_REASON);
    //

    CScriptEvent* pScriptEvent = new CScriptEvent;
    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_CLOSESTORE;
    pScriptEvent->SetObjectID(0, m_oidSelf.GetId());
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
}

// PC 0x004FA150
void CStore::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    CExoString sScript;
    if (nEventId == CAIMaster::EVENT_DESTROY_OBJECT)
    {
        Deactivate(FALSE);
        g_pAppBase->GetCampaign()->DeleteGameObject(m_oidSelf);
    }
    else if (nEventId == CAIMaster::EVENT_SIGNAL_EVENT)
    {
        {
            CScriptEvent* pScriptEvent = cData.ReleaseAsCScriptEvent();
            EXOASSERTMSG(pScriptEvent, "CStore::EventHandler processing an event without a CScriptEvent when one was expected.");

            CResRef* pScript;
            switch (pScriptEvent->GetType())
            {
            case SCRIPTEVENT_TYPE_OPENSTORE:
                pScript = GetScript(SCRIPT_ONOPEN);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, GetId().GetId(), TRUE);
                }
                break;
            case SCRIPTEVENT_TYPE_CLOSESTORE:
                pScript = GetScript(SCRIPT_ONCLOSE);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, GetId().GetId(), TRUE);
                }
                break;
            case SCRIPTEVENT_TYPE_CLICKED:
                pScript = GetScript(SCRIPT_ONCLICK);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, GetId().GetId(), TRUE);
                }
                break;
            }
            delete pScriptEvent;
        }
    }

    cData.Free();
}

// PC 0x004FA2A0
int CStore::GetBuyCost(int nIndex, int* pnCost)
{
    int nResult;
    const CInventorySlot* pSlot = m_cInventory.GetSlot(nIndex);
    if (pSlot)
    {
        nResult = pSlot->GetCost(pnCost);
        if (nResult)
        {
            *pnCost = (int)(*pnCost * m_fMarkUp);
        }

        for (int nOverride = 0; nOverride < m_lBuyPriceOverrides.num; nOverride++)
        {
            if (m_lBuyPriceOverrides[nOverride].m_nItemId == pSlot->GetItemId())
            {
                *pnCost = m_lBuyPriceOverrides[nOverride].m_nCost;
            }
        }
    }
    else
    {
        nResult = 0;
        *pnCost = 0;
    }
    return nResult;
}

// PC 0x004FA3C0
int CStore::GetSellCost(int nIndex, int* pnCost)
{
    int nResult = m_cInventory.GetSlot(nIndex)->GetCost(pnCost);
    if (nResult)
    {
        *pnCost = (int)(*pnCost * m_fMarkDown);
    }

    for (int nOverride = 0; nOverride < m_lSellPriceOverrides.num; nOverride++)
    {
        if (m_lSellPriceOverrides[nOverride].m_nItemId == m_cInventory.GetSlot(nIndex)->GetItemId())
        {
            *pnCost = m_lSellPriceOverrides[nOverride].m_nCost;
        }
    }
    return nResult;
}

void CStore::GetLabelCountCostString(int nItem, CExoString* psText)
{
    CExoString sLabel;
    int nCost = 0;
    char szText[255];
    m_cInventory.GetSlot(nItem)->GetLabel(&sLabel);
    GetBuyCost(nItem, &nCost);
    sprintf(szText, "%-26s%3d%3d", sLabel.CStr(), m_cInventory.GetSlot(nItem)->GetCount(), nCost);
    psText->Format("%s", szText);
}

STRREF CStore::GetItemStrRef(int nItem)
{
    return m_cInventory.GetSlot(nItem)->GetNameStrRef();
}

void CStore::SetItemBuyCost(int nItem, int nCost)
{
    CPriceOverride cOverride;
    cOverride.m_nItemId = m_cInventory.GetSlot(nItem)->GetItemId();
    cOverride.m_nCost = nCost;
    m_lBuyPriceOverrides.Add(cOverride);
}

void CStore::SetItemSellCost(int nItem, int nCost)
{
    CPriceOverride cOverride;
    cOverride.m_nItemId = m_cInventory.GetSlot(nItem)->GetItemId();
    cOverride.m_nCost = nCost;
    m_lSellPriceOverrides.Add(cOverride);
}

// PC 0x004FA800
void CStore::CopyStore(CStore* pStore)
{
    m_fMarkUp = pStore->GetMarkUp();
    m_fMarkDown = pStore->GetMarkDown();
    m_cPositional.SetPositionWithHeightCheck(pStore->m_cPositional.GetPosition(), GetArea());
    m_cPositional.SetOrientation(pStore->m_cPositional.GetOrientation());
    pStore->GetCGameObject_Inventory()->MoveAllTo(&m_cInventory, FALSE);
    m_lBuyPriceOverrides = pStore->GetBuyPriceOverrides();
    m_lSellPriceOverrides = pStore->GetSellPriceOverrides();
}

#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "swguistore.h"

#include "guiingame.h"
#include "nwitem.h"
#include "nwtlktable.h"
#include "nwsitem.h"
#include "nwsobject.h"
#include "nwsstore.h"
#include "swguicustompanel.h"
#include "swguiingameequip.h"

static inline void TraceItemEntries();
static inline void TraceStorePanel();
// PC 0x006C0610  Xbox 0x000F0ED0
void CSWGuiStore::PopulateStore()
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;
    int nGold;

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(m_nCreatureId);
    if (pCreature != NULL)
    {
        nGold = pCreature->GetGold();
        m_nGold = nGold;
        m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(nGold));
    }
}
// PC 0x006C0690  Xbox 0x000F0F50
void CSWGuiStore::SetDescription(CExoString const& sDescription)
{
    CSWGuiListBox* pListBox;
    int nHeight;
    CSWGuiControl* pLabel;

    m_lblDescription.m_cText.m_cParams.SetText(sDescription);
    pListBox = &m_lbxDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sDescription.GetLength() > 0)
    {
        nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    cExtent.m_nHeight = nHeight;
    m_lblDescription.SetExtent(cExtent);
    pLabel = &m_lblDescription;
    pListBox->AddControls(&pLabel, 1, FALSE, FALSE, FALSE);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    m_lblRanalog.SetVisible(pListBox->m_nContentHeight + pListBox->m_nPadding >
            pListBox->m_cItemExtent.m_nHeight &&
        pListBox->m_lItems.num > 0 && !pListBox->m_bHideScrollIcon);
}
// PC 0x006C0AA0  Xbox 0x000F1360
void CSWGuiStore::OnControlEntered(CSWGuiControl* pControl)
{
    CServerExoApp* pServer;
    OBJECT_ID oidItem;
    CSWSItem* pItem;

    if (pControl->m_bSelected)
    {
        oidItem = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        pServer = g_pAppManager->GetServerExoApp();
        pItem = pServer->GetItemByGameObjectID(pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
        {
            if (m_lbxShopItems.m_bVisible)
                m_lblCostValue.m_cText.m_cParams.SetText(CExoString(GetItemBuyValue(pItem)));
            else
                m_lblCostValue.m_cText.m_cParams.SetText(CExoString(GetItemSellValue(pItem)));
            if (pItem->m_bInfinite)
            {
                m_lblStockValue.m_cText.m_cParams.SetStrRef(STRREF_INFINITE);
            }
            else
            {
                int nStackSize = pItem->m_nStackSize;
                m_lblStockValue.m_cText.m_cParams.SetText(CExoString(nStackSize));
            }
            SetDescription(pItem->GetPropertyDescription());
        }
    }
}
// PC 0x006C0EE0  Xbox 0x000F1780
void CSWGuiStore::SellItemCallback(CSWGuiControl* pControl)
{
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();

    if (pInGame->m_pMessageBox->m_bAccepted)
    {
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
            SellItem(pItem);
    }
}
// PC 0x006C0F40  Xbox 0x000F1E00
void CSWGuiStore::OnControlInvAButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
#ifndef _XBOX
        if (pControl == &m_btnAccept)
        {
            pControl = m_lbxInventoryItems.GetSelectedControl();
            if (pControl == NULL)
                return;
        }
#endif
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
        {
            CServerExoApp* pCreatureServer = g_pAppManager->GetServerExoApp();
            CSWSCreature* pCreature = pCreatureServer->GetPlayerCreature();
            unsigned int nConfirmationValue;
            if (pCreature != NULL &&
                pCreature->m_pStats->GetLevel() * SELL_CONFIRM_VALUE_PER_LEVEL <=
                    SELL_CONFIRM_VALUE_MAX)
            {
                CSWSCreatureStats* pStats = pCreature->GetStats();
                nConfirmationValue =
                    pStats->GetLevel() * SELL_CONFIRM_VALUE_PER_LEVEL;
            }
            else
                nConfirmationValue = SELL_CONFIRM_VALUE_MAX;
            if ((unsigned int)GetItemSellValue(pItem) > nConfirmationValue)
            {
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                CExoString sMessage;
                g_pTlkTable->SetCustomToken(SELL_CONFIRM_VALUE_TOKEN,
                                            CExoString(nConfirmationValue));
                sMessage = g_pSWTlkTable->Fetch(STRREF_CONFIRM_SELL, NULL, 0, 0);
                pMessageBox->SetAllowCancel(TRUE);
                pMessageBox->SetMessage(sMessage);
                pMessageBox->SetCallback(this,
                    (CSWGuiHandler)&CSWGuiStore::SellItemCallback, pControl);
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                    pMessageBox, 1, TRUE);
            }
            else
                SellItem(pItem);
        }
    }
}
// PC 0x006C1130  Xbox 0x000F1FF0
void CSWGuiStore::OnControlStoreAButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent != GUIEVENT_MOUSE_ENTER)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
#ifndef _XBOX
        if (pControl == &m_btnAccept)
        {
            pControl = m_lbxShopItems.GetSelectedControl();
            if (pControl == NULL)
                return;
        }
#endif
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
        {
            if ((unsigned int)m_nGold >= (unsigned int)GetItemBuyValue(pItem))
            {
                CServerExoApp* pCreatureServer = g_pAppManager->GetServerExoApp();
                CSWSCreature* pCreature = pCreatureServer->GetPlayerCreature();
                unsigned int nConfirmationValue;
                if (pCreature != NULL)
                {
                    CSWSCreatureStats* pStats = pCreature->m_pStats;
                    nConfirmationValue =
                        pStats->GetLevel() * BUY_CONFIRM_VALUE_PER_LEVEL;
                }
                else
                    nConfirmationValue = BUY_CONFIRM_VALUE_DEFAULT;
                if ((unsigned int)GetItemBuyValue(pItem) > nConfirmationValue)
                {
                    CSWGuiMessageBox* pMessageBox =
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                    CExoString sMessage;
                    g_pTlkTable->SetCustomToken(BUY_CONFIRM_VALUE_TOKEN,
                                                CExoString(nConfirmationValue));
                    sMessage = g_pSWTlkTable->Fetch(STRREF_CONFIRM_BUY, NULL, 0, 0);
                    pMessageBox->SetAllowCancel(TRUE);
                    pMessageBox->SetMessage(sMessage);
                    pMessageBox->SetCallback(this,
                        (CSWGuiHandler)&CSWGuiStore::BuyItemCallback, pControl);
                    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                        pMessageBox, 1, TRUE);
                }
                else
                    BuyItem(pItem);
            }
            else
                g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowExamineBox(
                    STRREF_INSUFFICIENT_CREDITS, 1);
        }
    }
}
// PC 0x006C0BE0  Xbox 0x000F14A0
void CSWGuiStore::BuyItem(CSWSItem* pItem)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServer->GetPlayerCreature();
    CServerExoApp* pStoreServer = g_pAppManager->GetServerExoApp();
    CSWSStore* pStore = pStoreServer->GetStoreByGameObjectID(m_nStoreId);

    if (pCreature != NULL && pStore != NULL &&
        pCreature->GetItemRepository(TRUE) != NULL && pItem != NULL)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_ADD);
        m_nGold -= GetItemBuyValue(pItem);
        pCreature->SetGold(m_nGold);
        pStore->SellItem(pItem, pCreature);
        int nSelectedItem = m_lbxShopItems.m_nSelectedItem;
#ifndef _XBOX
        int nTopVisibleItem = m_lbxShopItems.m_nTopVisibleItem;
#endif
        PopulateStoreItemListBox();
        if (nSelectedItem >= m_lbxShopItems.m_lItems.num)
            nSelectedItem = m_lbxShopItems.m_lItems.num - 1;
#ifndef _XBOX
        m_lbxShopItems.SetTopVisible(nTopVisibleItem);
#endif
        m_lbxShopItems.SetSelectedControl(nSelectedItem, FALSE);
        m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nGold));
    }
}
// PC 0x006C0790  Xbox 0x000F1050
int CSWGuiStore::GetItemBuyValue(CSWSItem* pItem)
{
    CSWSStore* pStore;
    CServerExoApp* pServer;
    int nMarkup;

    pServer = g_pAppManager->GetServerExoApp();
    pStore = pServer->GetStoreByGameObjectID(m_nStoreId);
    if (pStore == NULL || pItem == NULL)
        return 0;
    nMarkup = pStore->m_nMarkUp + pStore->m_nBonusMarkUp;
    return nMarkup * pItem->GetCost() / 100u;
}
// PC 0x006C07F0  Xbox 0x000F10B0
int CSWGuiStore::GetItemSellValue(CSWSItem* pItem)
{
    CSWSStore* pStore;
    CServerExoApp* pServer;
    int nMarkup;

    pServer = g_pAppManager->GetServerExoApp();
    pStore = pServer->GetStoreByGameObjectID(m_nStoreId);
    if (pStore == NULL || pItem == NULL)
        return 0;
    nMarkup = pStore->m_nMarkDown + pStore->m_nBonusMarkDown;
    return nMarkup * pItem->GetCost() / 100u;
}
// PC 0x006C0D20  Xbox 0x000F15D0
void CSWGuiStore::BuyItemCallback(CSWGuiControl* pControl)
{
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();

    if (pInGame->m_pMessageBox->m_bAccepted)
    {
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
            BuyItem(pItem);
    }
}
// PC 0x006C0D80  Xbox 0x000F1630
void CSWGuiStore::SellItem(CSWSItem* pItem)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServer->GetPlayerCreature();
    CServerExoApp* pStoreServer = g_pAppManager->GetServerExoApp();
    CSWSStore* pStore = pStoreServer->GetStoreByGameObjectID(m_nStoreId);

    if (pItem != NULL && pCreature != NULL && pStore != NULL)
    {
        CItemRepository* pInventory = pCreature->GetItemRepository(TRUE);
        if (pInventory != NULL)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_DROP);
            m_nGold += GetItemSellValue(pItem);
            pCreature->SetGold(m_nGold);
            if (pItem->m_nStackSize > 1)
                pStore->AcquireItem(pItem->SplitItem(1));
            else
            {
                pInventory->RemoveItem(pItem);
                pStore->AcquireItem(pItem);
            }
            int nSelectedItem = m_lbxInventoryItems.m_nSelectedItem;
#ifndef _XBOX
            int nTopVisibleItem = m_lbxInventoryItems.m_nTopVisibleItem;
#endif
            PopulateInventoryItemListBox();
            if (nSelectedItem >= m_lbxInventoryItems.m_lItems.num)
                nSelectedItem = m_lbxInventoryItems.m_lItems.num - 1;
#ifndef _XBOX
            m_lbxInventoryItems.SetTopVisible(nTopVisibleItem);
#endif
            m_lbxInventoryItems.SetSelectedControl(nSelectedItem, FALSE);
            m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nGold));
        }
    }
}
// PC 0x006C0850  Xbox 0x000F1110
void CSWGuiStore::PopulateInventoryItemListBox()
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;
    CItemRepository* pRepository;
    int nEntryIndex;
    int nItemClass;
    BOOL bCreateItem;
    unsigned long nItemCount;
    unsigned long nEntries;
    int nNextItemClass;
    unsigned long i;
    unsigned long j;

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(m_nCreatureId);
    if (pCreature != NULL)
        pRepository = pCreature->GetItemRepository(TRUE);

    CExoArrayList<CSWGuiControl*> lControls;
    nEntryIndex = 0;
    bCreateItem = FALSE;
    nItemCount = 0;
    for (i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->GetPlotObject())
            nItemCount++;
    }

    nEntries = 0;
    nItemClass = 0;
    nNextItemClass = 0;
    while (nEntries < nItemCount)
    {
        for (j = 0; j < pRepository->GetNumItems(); j++)
        {
            CSWSItem* pItem;
            int nCurrentItemClass;

            if (bCreateItem)
                break;
            pItem = pRepository->ItemListGetItem(j);
            if (pItem != NULL && !pItem->GetPlotObject())
            {
                nCurrentItemClass =
                    pItem->GetBaseItem()->GetStorePanelSort();
                if (nCurrentItemClass == nItemClass)
                {
                    bCreateItem = CreateItemEntry(nEntryIndex, lControls,
                                                  pItem->GetId(), TRUE);
                    nEntries++;
                }
                else if (nCurrentItemClass > nItemClass &&
                         (nNextItemClass == nItemClass ||
                          nCurrentItemClass < nNextItemClass))
                {
                    nNextItemClass = nCurrentItemClass;
                }
            }
        }
        nItemClass = nNextItemClass;
    }
    m_lbxInventoryItems.AddControls(lControls, FALSE, TRUE, FALSE);
    if (m_lbxInventoryItems.m_bVisible != 0)
    {
        if (lControls.num > 0)
        {
            m_lbxInventoryItems.SetSelectedControl(0, FALSE);
        }
        else
        {
            m_lbxInventoryItems.SetSelectedControl(-1, FALSE);
            m_lblCostValue.m_cText.m_cParams.SetText("");
            m_lblStockValue.m_cText.m_cParams.SetText("");
            m_lblDescription.m_cText.m_cParams.SetText("");
        }
    }
    m_nSelectedEntry = 0;
}
// PC 0x006C1330  Xbox 0x000F2200
void CSWGuiStore::DeleteItemEntries()
{
    TraceItemEntries();
    CExoArrayList<CSWGuiStoreItemEntry*>& lStoreEntries = m_lStoreEntries;
    CExoArrayList<CSWGuiStoreItemEntry*>& lInventoryEntries = m_lInventoryEntries;
    m_lbxInventoryItems.ClearItems();
    m_lbxShopItems.ClearItems();
    for (int i = 0; i < lStoreEntries.num; i++)
    {
        delete lStoreEntries[i];
        lStoreEntries[i] = NULL;
    }
    lStoreEntries.num = 0;
    for (int i = 0; i < lInventoryEntries.num; i++)
    {
        delete lInventoryEntries[i];
        lInventoryEntries[i] = NULL;
    }
    lInventoryEntries.num = 0;
}
// PC 0x006C13C0
void CSWGuiStore::ShowSellGUI()
{
    CSWGuiListBox* pActiveList;

    pActiveList = &m_lbxInventoryItems;
    pActiveList->SetVisible(TRUE);
    m_lbxShopItems.SetVisible(FALSE);
    m_lblAccept.m_cText.m_cParams.SetStrRef(32130);
#ifndef _XBOX
    m_btnAccept.m_cText.m_cParams.SetStrRef(32130);
#endif
#ifndef _XBOX
    m_btnAccept.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiStore::OnControlInvAButton);
#endif
    m_lblBuySell.m_cText.m_cParams.SetStrRef(32130);
    m_lblExamine.m_cText.m_cParams.SetStrRef(41937);
#ifndef _XBOX
    m_btnExamine.m_cText.m_cParams.SetStrRef(41937);
#endif
    m_lblCost.m_cText.m_cParams.SetStrRef(41945);
    SetActiveControl(pActiveList, FALSE);
    PopulateInventoryItemListBox();
}
// PC 0x006C1C00  Xbox 0x000F1850
CSWGuiStore::CSWGuiStore(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_nPreviousGold = 0;

    StartLoadFromLayout("store");
    InitControl(m_lblBuySell, "LBL_BUYSELL", TRUE);
    InitControl(m_lbxShopItems, "LB_SHOPITEMS", TRUE);
    InitControl(m_lbxInventoryItems, "LB_INVITEMS", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblAccept, "LBL_Accept", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblCancel, "LBL_Cancel", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblExamine, "LBL_Examine", TRUE);
#endif
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblCost, "LBL_COST", TRUE);
    InitControl(m_lblCostValue, "LBL_COST_VALUE", TRUE);
    InitControl(m_lblStock, "LBL_STOCK", TRUE);
    InitControl(m_lblStockValue, "LBL_STOCK_VALUE", TRUE);
#ifdef _XBOX
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
#else
    InitControl(m_btnCancel, "BTN_Cancel", TRUE);
    InitControl(m_btnExamine, "BTN_Examine", TRUE);
    InitControl(m_btnAccept, "BTN_Accept", TRUE);
#endif
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);

    CSWGuiListBox* pStoreItems = &m_lbxShopItems;
    pStoreItems->m_bShowScrollBar = 1;
    CSWGuiListBox* pInventoryItems = &m_lbxInventoryItems;
    pInventoryItems->m_bShowScrollBar = 1;
    SetActiveControl(pStoreItems, FALSE);
    pInventoryItems->SetVisible(FALSE);

    m_nPendingAction = 0;
    m_nSelectedEntry = 0;
    m_nGold = 0;

#ifndef _XBOX
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->m_bFocusable = 0;
    pCancel->AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pExamine = &m_btnExamine;
    pExamine->m_bFocusable = 0;
    pExamine->AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiStore::OnControlXButton);
    m_btnAccept.m_bFocusable = 0;

    pInventoryItems->SetSelectOnLeftClick(TRUE);
    pStoreItems->SetSelectOnLeftClick(TRUE);
#endif
#ifndef _XBOX
    m_nBackground = 1;
#endif
}
// PC 0x006C2170  Xbox 0x000F2990
void CSWGuiStore::OnPanelAdded()
{
    InitializeStoreType();
    PopulateStore();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    ShowBuyGUI();
}
// PC 0x006C2190  Xbox 0x000F29B0
void CSWGuiStore::HandleInputEvent(int nEvent, int nState)
{
    CSWGuiPanel::HandleInputEvent(nEvent, nState);

    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->HideStoreGui();
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_X_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
#ifdef _XBOX
            OnControlXButton();
#else
            OnControlXButton(NULL);
#endif
            break;
        }
    }
}
// PC 0x006C1470  Xbox 0x000F2290
CSWGuiStore::~CSWGuiStore()
{
    DeleteItemEntries();
}
// PC 0x006C1650  Xbox 0x000F2440
void CSWGuiStore::OnPanelRemoved()
{
    DeleteItemEntries();
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x006C1840  Xbox 0x000F2630
void CSWGuiStore::PopulateStoreItemListBox()
{
    CItemRepository* pRepository;

    pRepository =
        g_pAppManager->GetServerExoApp()->GetStoreByGameObjectID(m_nStoreId)
            ->m_pItemRepository;
    CExoArrayList<CSWGuiControl*> lControls;
    {
        int nEntryIndex;
        int nItemClass;
        BOOL bCreateItem;
        unsigned long nEntries;
        int nNextItemClass;
        unsigned long i;
        nItemClass = 0;
        nEntryIndex = 0;
        bCreateItem = FALSE;
        nEntries = 0;
        nNextItemClass = 0;

        while (nEntries < pRepository->GetNumItems())
        {
            for (i = 0; i < pRepository->GetNumItems(); i++)
            {
                CSWSItem* pItem;
                int nCurrentItemClass;

                if (bCreateItem)
                    break;
                pItem = pRepository->ItemListGetItem(i);
                if (pItem != NULL && !pItem->m_bPlotObject)
                {
                    nCurrentItemClass = pItem->GetBaseItem()->GetStorePanelSort();
                    if (nCurrentItemClass == nItemClass)
                    {
                        bCreateItem =
                            CreateItemEntry(nEntryIndex, lControls, pItem->GetId(), FALSE);
                        nEntries++;
                    }
                    else if (nCurrentItemClass > nItemClass &&
                             (nNextItemClass == nItemClass ||
                              nCurrentItemClass < nNextItemClass))
                    {
                        nNextItemClass = nCurrentItemClass;
                    }
                }
            }
            nItemClass = nNextItemClass;
        }

    }

    m_lbxShopItems.AddControls(lControls, FALSE, TRUE, FALSE);
    if (m_lbxShopItems.m_bVisible != 0)
    {
        if (lControls.num > 0)
        {
            m_lbxShopItems.SetSelectedControl(0, FALSE);
        }
        else
        {
            m_lbxShopItems.SetSelectedControl(-1, FALSE);
            m_lblCostValue.m_cText.m_cParams.SetText("");
            m_lblStockValue.m_cText.m_cParams.SetText("");
            m_lblDescription.m_cText.m_cParams.SetText("");
        }
    }
    m_nSelectedEntry = 0;
}
// PC 0x006C1660  Xbox 0x000F2450
int CSWGuiStore::CreateItemEntry(int& nEntries,
                                 CExoArrayList<CSWGuiControl*>& lControls,
                                 OBJECT_ID oidItem, BOOL bInventory)
{
    CExoArrayList<CSWGuiStoreItemEntry*>* pEntries =
        bInventory ? &m_lInventoryEntries : &m_lStoreEntries;
    CSWGuiStoreItemEntry* pEntry;
    if (nEntries < pEntries->num)
    {
        pEntry = (*pEntries)[nEntries];
    }
    else
    {
        CSWGuiStoreItemEntry* pNewEntry = new CSWGuiStoreItemEntry;
        pEntry = pNewEntry;
        pEntries->Add(pNewEntry);
        pNewEntry->m_nClickSound = CSWGuiControl::GUISOUND_NONE;
        if (bInventory)
        {
            CSWGuiButton* pProto = m_lbxInventoryItems.m_pProtoItem->AsButton();
            pNewEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite,
                               m_lbxInventoryItems.m_cItemExtent.m_nWidth -
                                   2 * m_lbxInventoryItems.m_nPadding);
            pNewEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiStore::OnControlInvAButton);
            pNewEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiStore::OnControlInvAButton);
        }
        else
        {
            CSWGuiButton* pProto = m_lbxShopItems.m_pProtoItem->AsButton();
            pNewEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite,
                               m_lbxShopItems.m_cItemExtent.m_nWidth -
                                   2 * m_lbxShopItems.m_nPadding);
            pNewEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiStore::OnControlStoreAButton);
            pNewEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiStore::OnControlStoreAButton);
        }
        pNewEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiStore::OnControlEntered);
    }
    pEntry->SetItem(oidItem, FALSE);
    pEntry->SetActive(FALSE);
    lControls.Add(pEntry);
    nEntries++;
    return 0;
}
// PC 0x006C1A50  Xbox 0x000F2840
void CSWGuiStore::ShowBuyGUI()
{
    CSWGuiListBox* pActiveList;

#ifdef _XBOX
    m_lbxInventoryItems.SetVisible(FALSE);
    pActiveList = &m_lbxShopItems;
    pActiveList->SetVisible(TRUE);
#else
    pActiveList = &m_lbxShopItems;
    m_lbxInventoryItems.SetVisible(FALSE);
    pActiveList->SetVisible(TRUE);
#endif
    m_lblAccept.m_cText.m_cParams.SetStrRef(32132);
#ifndef _XBOX
    m_btnAccept.m_cText.m_cParams.SetStrRef(32132);
#endif
#ifndef _XBOX
    m_btnAccept.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiStore::OnControlStoreAButton);
#endif
    m_lblBuySell.m_cText.m_cParams.SetStrRef(32132);
    m_lblExamine.m_cText.m_cParams.SetStrRef(41938);
#ifndef _XBOX
    m_btnExamine.m_cText.m_cParams.SetStrRef(41938);
#endif
    m_lblCost.m_cText.m_cParams.SetStrRef(41943);
    SetActiveControl(pActiveList, FALSE);
    PopulateStoreItemListBox();
}

#ifdef _XBOX
void CSWGuiStore::OnControlXButton()  // Xbox 0x000F28C0
{
    CServerExoApp* pServer;
    CSWSStore* pStore;

    pServer = g_pAppManager->GetServerExoApp();
    pStore = pServer->GetStoreByGameObjectID(m_nStoreId);
    if (pStore != NULL && pStore->m_nBuySellFlag == CSWSStore::BuySellFlagBoth)
    {
        if (m_lbxShopItems.m_bVisible)
            ShowSellGUI();
        else
            ShowBuyGUI();
    }
}
#else
void CSWGuiStore::OnControlXButton(CSWGuiControl* pControl)  // PC 0x006C1B00
{
    CServerExoApp* pServer;
    CSWSStore* pStore;

    if (pControl == NULL || pControl->m_bSelected)
    {
        pServer = g_pAppManager->GetServerExoApp();
        pStore = pServer->GetStoreByGameObjectID(m_nStoreId);
        if (pStore != NULL && pStore->m_nBuySellFlag == CSWSStore::BuySellFlagBoth)
        {
            if (m_lbxShopItems.m_bVisible)
                ShowSellGUI();
            else
                ShowBuyGUI();
        }
    }
}
#endif
// PC 0x006C1B50  Xbox 0x000F2900
void CSWGuiStore::InitializeStoreType()
{
    CServerExoApp* pServer;
    CSWSStore* pStore;

    pServer = g_pAppManager->GetServerExoApp();
    pStore = pServer->GetStoreByGameObjectID(m_nStoreId);
    if (pStore != NULL)
    {
        switch (pStore->m_nBuySellFlag)
        {
        case CSWSStore::BuySellFlagBuy:
            m_lblX.SetVisible(FALSE);
            m_lblExamine.SetVisible(FALSE);
#ifndef _XBOX
            m_btnExamine.SetVisible(FALSE);
#endif
            ShowBuyGUI();
            return;
        case CSWSStore::BuySellFlagSell:
            m_lblX.SetVisible(FALSE);
            m_lblExamine.SetVisible(FALSE);
#ifndef _XBOX
            m_btnExamine.SetVisible(FALSE);
#endif
            ShowSellGUI();
            return;
        case CSWSStore::BuySellFlagBoth:
            m_lblX.SetVisible(TRUE);
            m_lblExamine.SetVisible(TRUE);
#ifndef _XBOX
            m_btnExamine.SetVisible(TRUE);
#endif
            ShowBuyGUI();
            return;
        }
    }
}

static inline void TraceItemEntries()
{
    TraceStorePanel();
}

static inline void TraceStorePanel()
{
}

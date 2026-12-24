#define SWGUISTORE_SOURCE
#include "stdafx.h"
#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "swguistore.h"

#include "guiingame.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "nwccreature.h"
#include "nwcitem.h"
#include "nwitem.h"
#include "nwtlktable.h"
#include "nwsitem.h"
#include "nwsobject.h"
#include "nwsstore.h"
#include "swguicustompanel.h"
#include "swguiingameequip.h"
#include "swparty.h"

// PC 0x00720E90 GOG 0x00720BA0 Xbox 0x00103E40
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
// PC 0x00721670 GOG 0x00721380 Xbox 0x001049B0
void CSWGuiStore::OnControlInvAButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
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
            if (static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nCharacter != -1)
            {
                CSWCCreature* pCharacter =
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(
                        static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nCharacter);
                if (pCharacter != NULL)
                {
#ifdef _XBOX
                    unsigned short nAppearance = pCharacter->GetAppearance()->m_nAppearance;
#else
                    int nAppearance = pCharacter->GetAppearance()->m_nAppearance;
#endif
                    int nSlotsLocked = 0;
                    {
                        CExoString sColumn("EquipSlotsLocked");
                        g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
                            nAppearance, sColumn, &nSlotsLocked);
                    }
                    if (nSlotsLocked != 0 &&
                        (nSlotsLocked &
                         pCharacter->GetServerCreature()->GetInventory()->GetSlotFromItem(pItem)))
                    {
                        CSWGuiMessageBox* pMessageBox =
                            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                        pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                                      CGuiInGame::COLOR_NEW_HIGHLIGHT);
                        pMessageBox->SetAllowCancel(FALSE);
                        pMessageBox->SetMessage(STRREF_CANNOT_SELL_EQUIPMENT);
                        pMessageBox->SetCallback(NULL, 0, NULL);
                        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                            pMessageBox, 1, TRUE);
                        return;
                    }
                }
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                CExoString sMessage =
                    g_pSWTlkTable->Fetch(STRREF_CONFIRM_SELL_EQUIPPED, NULL, 0, 0);
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pMessageBox->SetAllowCancel(TRUE);
                pMessageBox->SetMessage(sMessage);
                pMessageBox->SetCallback(this,
                    (CSWGuiHandler)&CSWGuiStore::SellItemCallback, pControl);
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                    pMessageBox, 1, TRUE);
                return;
            }
            if ((unsigned int)GetItemSellValue(pItem) > nConfirmationValue)
            {
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                CExoString sMessage;
                g_pTlkTable->SetCustomToken(SELL_CONFIRM_VALUE_TOKEN,
                                            CExoString(nConfirmationValue));
                sMessage = g_pSWTlkTable->Fetch(STRREF_CONFIRM_SELL, NULL, 0, 0);
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pMessageBox->SetAllowCancel(TRUE);
                pMessageBox->SetMessage(sMessage);
                pMessageBox->SetCallback(this,
                    (CSWGuiHandler)&CSWGuiStore::SellItemCallback, pControl);
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                    pMessageBox, 1, TRUE);
            }
            else
            {
                int nCharacter = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nCharacter;
                if (nCharacter != -1)
                {
                    CSWCCreature* pCharacter =
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nCharacter);
                    if (pCharacter != NULL)
                    {
#ifdef _XBOX
                        int nSlot = 0;
                        while (nSlot < NUM_INVENTORY_SLOTS)
#else
                        for (int nSlot = 0; nSlot < NUM_INVENTORY_SLOTS; nSlot++)
#endif
                        {
                            unsigned long nSlotMask = 1 << nSlot;
                            if (nSlotMask == INVENTORY_SLOT_CREATUREWEAPON1 ||
                                nSlotMask == INVENTORY_SLOT_CREATUREWEAPON2 ||
                                nSlotMask == INVENTORY_SLOT_CREATUREWEAPON3 ||
                                nSlotMask == INVENTORY_SLOT_CREATUREARMOUR)
                            {
#ifdef _XBOX
                                nSlot++;
#endif
                                continue;
                            }
                            if (pCharacter->GetEquippedItemID(nSlotMask) ==
                                pItem->GetClientItem()->GetId())
                            {
                                pCharacter->SetEquippedItemID(nSlotMask, OBJECT_INVALID);
                            }
#ifdef _XBOX
                            nSlot++;
#endif
                        }
                        CSWSCreature* pServerCreature = pCharacter->GetServerCreature();
                        if (pServerCreature != NULL)
                        {
                            pServerCreature->RunUnequip(pItem->GetId(), OBJECT_INVALID,
                                                        FALSE, NULL, TRUE, TRUE);
                        }
                    }
                }
                SellItem(pItem);
            }
        }
    }
}
// PC 0x00721B80 GOG 0x00721890 Xbox 0x001043F0
void CSWGuiStore::OnControlEntered(CSWGuiControl* pControl)
{
    CItemRepository* pStoreRepository = NULL;
    CSWSStore* pStore =
        g_pAppManager->GetServerExoApp()->GetStoreByGameObjectID(m_nStoreId);
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(m_nCreatureId);
    if (pStore != NULL)
        pStoreRepository = pStore->m_pItemRepository;
    if (pCreature == NULL)
        return;
    CItemRepository* pRepository = pCreature->GetItemRepository(TRUE);
    if (pStore == NULL)
        return;
#ifdef _XBOX
    BOOL bSelling = m_bBuying == FALSE;
#else
    BOOL bSelling = m_lbxInventoryItems.m_bVisible;
#endif
    if (pControl->m_bSelected)
    {
        OBJECT_ID oidItem = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
        {
            if (!bSelling)
                m_lblCostValue.m_cText.m_cParams.SetText(CExoString(GetItemBuyValue(pItem)));
            else
                m_lblCostValue.m_cText.m_cParams.SetText(CExoString(GetItemSellValue(pItem)));
            if (!bSelling)
            {
                if (pItem->m_bInfinite)
                    m_lblStockValue.m_cText.m_cParams.SetStrRef(STRREF_INFINITE);
                else
                {
                    int nStackSize = pItem->m_nStackSize;
                    m_lblStockValue.m_cText.m_cParams.SetText(CExoString(nStackSize));
                }
            }
            else
            {
                int nStock = pStoreRepository->GetMatchingItemCount(pItem);
                if (nStock == -1)
                    m_lblStockValue.m_cText.m_cParams.SetStrRef(STRREF_INFINITE);
                else
                    m_lblStockValue.m_cText.m_cParams.SetText(CExoString(nStock));
            }
            if (!bSelling)
            {
                int nOnHand = pRepository->GetMatchingItemCount(pItem);
                int nEquipped = 0;
                for (int i = 0; i < 3; i++)
                {
                    CSWCCreature* pCharacter =
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(i);
                    if (pCharacter != NULL)
                        nEquipped += pCharacter->GetMatchingEquippedItemCount(pItem);
                }
                if (nOnHand == -1)
                    m_lblOnHandValue.m_cText.m_cParams.SetStrRef(STRREF_INFINITE);
                else
                    m_lblOnHandValue.m_cText.m_cParams.SetText(CExoString(nOnHand + nEquipped));
            }
            else
            {
                if (pItem->m_bInfinite)
                {
                    m_lblOnHandValue.m_cText.m_cParams.SetStrRef(STRREF_INFINITE);
                }
                else
                {
                    int nOnHand = 0;
                    for (int i = 0; i < 3; i++)
                    {
                        CSWCCreature* pCharacter =
                            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(i);
                        if (pCharacter != NULL)
                            nOnHand += pCharacter->GetMatchingEquippedItemCount(pItem);
                    }
                    if (static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nCharacter != -1)
                        nOnHand += pRepository->GetMatchingItemCount(pItem) - 1;
#ifdef _XBOX
                    int nTotal = pItem->m_nStackSize + nOnHand;
                    m_lblOnHandValue.m_cText.m_cParams.SetText(CExoString(nTotal));
#else
                    nOnHand += pItem->m_nStackSize;
                    m_lblOnHandValue.m_cText.m_cParams.SetText(CExoString(nOnHand));
#endif
                }
            }
            CExoString sDescription = pItem->GetPropertyDescription();
            if (sDescription.Find('<') != -1 || sDescription.Find('{') != -1)
            {
                g_pSWTlkTable->ParseStr(
                    sDescription,
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                    0, 1);
            }
            SetDescription(sDescription);
        }
    }
}
// PC 0x00721F10 GOG 0x00721C20 Xbox 0x001046E0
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
#ifdef _XBOX
        PopulateStoreItemListBox();
#else
        int nTopVisibleItem = m_lbxShopItems.m_nTopVisibleItem;
        PopulateStoreItemListBox();
        m_lbxShopItems.SetTopVisible(nTopVisibleItem);
#endif
        m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nGold));
    }
}
// PC 0x00720F10 GOG 0x00720C20 Xbox 0x00104190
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
// PC 0x00720F70 GOG 0x00720C80 Xbox 0x001041F0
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
// PC 0x00720FD0 GOG 0x00720CE0 Xbox 0x00104250
BOOL CSWGuiStore::CheckFilter(CSWSItem* pItem)
{
    if (pItem == NULL)
    {
        return FALSE;
    }
    BOOL bResult = FALSE;
    switch (m_nFilter)
    {
    case STORE_FILTER_ALL:
        bResult = TRUE;
        break;
    case STORE_FILTER_WEAPONS:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_RIGHTHAND | INVENTORY_SLOT_LEFTHAND)) != 0;
        }
        break;
    case STORE_FILTER_ARMOR:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_HEAD | INVENTORY_SLOT_ARMOUR | INVENTORY_SLOT_HANDS |
                        INVENTORY_SLOT_RIGHTRING | INVENTORY_SLOT_NECK | INVENTORY_SLOT_BELT |
                        INVENTORY_SLOT_ARMS)) != 0;
        }
        break;
    case STORE_FILTER_MISC:
        bResult = TRUE;
        if (pItem->GetBaseItem() != NULL && pItem->GetBaseItem()->m_nEquipableSlots != 0)
        {
            bResult = FALSE;
        }
        break;
    }
    return bResult;
}
// PC 0x00722030 GOG 0x00721D40 Xbox 0x001047A0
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
// PC 0x00722090 GOG 0x00721DA0 Xbox 0x00104E50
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
                    pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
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
            {
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pMessageBox->SetAllowCancel(FALSE);
                pMessageBox->SetMessage(
                    g_pSWTlkTable->Fetch(STRREF_INSUFFICIENT_CREDITS, NULL, 0, 0));
                pMessageBox->SetCallback(NULL, 0, NULL);
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                    pMessageBox, 1, TRUE);
            }
        }
    }
}
// PC 0x00721090 GOG 0x00720DA0
inline void CSWGuiListBox::SetTopVisible(short nTopItem)
{
    m_nTopVisibleItem = min((int)nTopItem, max(0, GetNumItems() - m_nVisibleItems));
}
// PC 0x007210E0 GOG 0x00720DF0 Xbox 0x00104800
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
            {
                CSWSItem* pSplitItem = pItem->SplitItem(1);
                pStore->AcquireItem(pSplitItem);
            }
            else
            {
                pInventory->RemoveItem(pItem);
                pStore->AcquireItem(pItem);
            }
#ifdef _XBOX
            if (!m_bInventoryDirty)
            {
                PopulateInventoryItemListBox();
            }
#else
            int nSelectedItem = m_lbxInventoryItems.m_nSelectedItem;
            int nTopVisibleItem = m_lbxInventoryItems.m_nTopVisibleItem;
            if (!m_bInventoryDirty)
            {
                PopulateInventoryItemListBox();
            }
            if (nSelectedItem >= m_lbxInventoryItems.m_lItems.num)
                nSelectedItem = m_lbxInventoryItems.m_lItems.num - 1;
            m_lbxInventoryItems.SetTopVisible(nTopVisibleItem);
            m_lbxInventoryItems.SetSelectedControl(nSelectedItem, FALSE);
#endif
            m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nGold));
        }
    }
}
// PC 0x00721250 GOG 0x00720F60 Xbox 0x00104900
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
        {
            int nCharacter = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nCharacter;
            if (nCharacter != -1)
            {
                CSWCCreature* pCharacter =
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nCharacter);
                if (pCharacter != NULL)
                {
                    CSWSCreature* pServerCreature = pCharacter->GetServerCreature();
                    if (pServerCreature != NULL)
                    {
                        pServerCreature->RunUnequip(pItem->GetId(), OBJECT_INVALID, FALSE, NULL, TRUE, TRUE);
                    }
                    m_bInventoryDirty = 1;
                }
            }
            SellItem(pItem);
        }
    }
}
// PC 0x00721300 GOG 0x00721010 Xbox 0x00104080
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
// PC 0x00722C40 GOG 0x00722950 Xbox 0x00106710
void CSWGuiStore::ShowSellGUI()
{
#ifdef _XBOX
    m_lblAccept.m_cText.m_cParams.SetStrRef(125553);
    m_lblBuySell.m_cText.m_cParams.SetStrRef(32130);
    m_lblExamine.m_cText.m_cParams.SetStrRef(41937);
    m_lblCost.m_cText.m_cParams.SetStrRef(41945);
    m_nTopItem = 0;
    m_nSelectedItem = 0;
    m_bBuying = FALSE;
    PopulateInventoryItemListBox();
#else
    CSWGuiListBox* pActiveList;

    pActiveList = &m_lbxInventoryItems;
    pActiveList->SetVisible(TRUE);
    m_lbxShopItems.SetVisible(FALSE);
    m_lblAccept.m_cText.m_cParams.SetStrRef(125553);
#ifndef _XBOX
    m_btnAccept.m_cText.m_cParams.SetStrRef(125553);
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
#endif
}
// PC 0x00722CF0 GOG 0x00722A00 Xbox 0x001067E0
void CSWGuiStore::UpdateFilters()
{
#ifdef _XBOX
    for (int i = 0; i < STORE_FILTER_COUNT; i++)
    {
        if (i == m_nFilter)
        {
            m_alblFilter[i].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_alblFilter[i].m_cText.m_cParams.m_bPulsing = 1;
        }
        else
        {
            m_alblFilter[i].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_DARK_GOLD);
            m_alblFilter[i].m_cText.m_cParams.m_bPulsing = 0;
        }
    }
#else
    for (int i = 0; i < STORE_FILTER_COUNT; i++)
    {
        m_abtnFilter[i].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_LIGHT_GOLD);
    }
    m_abtnFilter[m_nFilter].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
#endif
    PopulateInventoryItemListBox();
    PopulateStoreItemListBox();
}
// PC 0x00722D50 GOG 0x00722A60 Xbox 0x00106840
void CSWGuiStore::Draw(float fElapsed)
{
    if (m_bInventoryDirty)
    {
        PopulateInventoryItemListBox();
        m_bInventoryDirty = 0;
    }
    CSWGuiPanel::Draw(fElapsed);
}
// PC 0x00722EA0 GOG 0x00722BB0 Xbox 0x00105130
CSWGuiStore::CSWGuiStore(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_nPreviousGold = 0;

#ifdef _XBOX
    StartLoadFromLayout("store_x");
    InitControl(m_lblBuySell, "LBL_BUYSELL", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblCost, "LBL_COST", TRUE);
    InitControl(m_lblCostValue, "LBL_COST_VALUE", TRUE);
    InitControl(m_lblStock, "LBL_STOCK", TRUE);
    InitControl(m_lblStockValue, "LBL_STOCK_VALUE", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblAccept, "LBL_Accept", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblCancel, "LBL_Cancel", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblExamine, "LBL_Examine", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_lblFilter, "LBL_FILTER", TRUE);
    InitControl(m_lblFilterY, "LBL_Y", TRUE);
    InitControl(m_lblOnHand, "LBL_ONHAND", TRUE);
    InitControl(m_lblOnHandValue, "LBL_ONHAND_VALUE", TRUE);
    InitControl(m_alblFilter[0], "LBL_ALL", TRUE);
    InitControl(m_alblFilter[1], "LBL_WEAPONS", TRUE);
    InitControl(m_alblFilter[2], "LBL_ARMOR", TRUE);
    InitControl(m_alblFilter[3], "LBL_MISC", TRUE);
    for (int i = 0; i < NUM_ITEM_ROWS; i++)
    {
        InitControl(m_aItemRows[i], CExoString("BTN_ITEM") + CExoString(i + 1), TRUE, FALSE);
        m_aItemRows[i].AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                (CSWGuiHandler)&CSWGuiStore::OnControlEntered);
        m_aItemRows[i].SetColors(CGuiInGame::COLOR_DARK_GOLD, CGuiInGame::COLOR_LIGHT_GOLD,
                                 CGuiInGame::COLOR_NEW_HIGHLIGHT,
                                 CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);

    m_nPendingAction = 0;
    m_nSelectedEntry = 0;
    m_nGold = 0;
    m_nFilter = 0;
    m_bInventoryDirty = 0;
    m_nTopItem = 0;
    m_nSelectedItem = 0;
    m_bBuying = TRUE;
#else
    StartLoadFromLayout("store_p");
    InitControl(m_lblBuySell, "LBL_BUYSELL", TRUE);
    InitControl(m_lbxShopItems, "LB_SHOPITEMS", TRUE);
    InitControl(m_lbxInventoryItems, "LB_INVITEMS", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblCost, "LBL_COST", TRUE);
    InitControl(m_lblCostValue, "LBL_COST_VALUE", TRUE);
    InitControl(m_lblStock, "LBL_STOCK", TRUE);
    InitControl(m_lblStockValue, "LBL_STOCK_VALUE", TRUE);
    InitControl(m_btnCancel, "BTN_Cancel", TRUE);
    InitControl(m_btnExamine, "BTN_Examine", TRUE);
    InitControl(m_btnAccept, "BTN_Accept", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_lblFilter, "LBL_FILTER", TRUE);
    InitControl(m_lblOnHand, "LBL_ONHAND", TRUE);
    InitControl(m_lblOnHandValue, "LBL_ONHAND_VALUE", TRUE);
    InitControl(m_abtnFilter[0], "BTN_ALL", TRUE);
    InitControl(m_abtnFilter[1], "BTN_WEAPONS", TRUE);
    InitControl(m_abtnFilter[2], "BTN_ARMOR", TRUE);
    InitControl(m_abtnFilter[3], "BTN_MISC", TRUE);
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

    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->SetFocusable(FALSE);
    pCancel->AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pExamine = &m_btnExamine;
    pExamine->SetFocusable(FALSE);
    pExamine->AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiStore::OnControlXButton);
    m_btnAccept.SetFocusable(FALSE);

    pInventoryItems->SetSelectOnLeftClick(TRUE);
    pStoreItems->SetSelectOnLeftClick(TRUE);

    for (int i = 0; i < STORE_FILTER_COUNT; i++)
    {
        m_abtnFilter[i].SetFocusable(FALSE);
        m_abtnFilter[i].m_nIndex = i;
        m_abtnFilter[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                 (CSWGuiHandler)&CSWGuiStore::OnFilterPressed);
    }
    m_nBackground = 1;
    m_nFilter = 0;
    m_bInventoryDirty = 0;
#endif
}
// PC 0x007228E0 GOG 0x007225F0 Xbox 0x001061A0
void CSWGuiStore::PopulateInventoryItemListBox()
{
#ifdef _XBOX
    m_lInventoryItems.RemoveAll();
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(m_nCreatureId);
    if (pCreature == NULL)
    {
        return;
    }
    CItemRepository* pRepository = pCreature->GetItemRepository(TRUE);
    CExoArrayList<CSWGuiControl*> lControls;

    for (int nCharacter = 0; nCharacter < 3; nCharacter++)
    {
        CSWCCreature* pCharacter =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nCharacter);
        if (pCharacter != NULL)
        {
            for (int nSlot = 0; nSlot < NUM_INVENTORY_SLOTS; nSlot++)
            {
                unsigned long nSlotMask = 1 << nSlot;
                if (nSlotMask == INVENTORY_SLOT_CREATUREWEAPON1 ||
                    nSlotMask == INVENTORY_SLOT_CREATUREWEAPON2 ||
                    nSlotMask == INVENTORY_SLOT_CREATUREWEAPON3 ||
                    nSlotMask == INVENTORY_SLOT_CREATUREARMOUR)
                {
                    continue;
                }
                CSWCItem* pClientItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                    pCharacter->GetEquippedItemID(nSlotMask));
                if (pClientItem != NULL)
                {
                    CSWSItem* pItem = pClientItem->GetServerItem();
                    if (pItem != NULL && !pItem->m_bPlotObject && CheckFilter(pItem))
                    {
                        ItemListEntry cEntry;
                        cEntry.m_oidItem = pItem->GetId();
                        cEntry.m_pHandler = (CSWGuiHandler)&CSWGuiStore::OnControlInvAButton;
                        cEntry.m_nCharacter = (char)nCharacter;
                        m_lInventoryItems.Add(cEntry);
                    }
                }
            }
        }
    }

    unsigned long nItemCount = 0;
    unsigned long i;
    for (i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->m_bPlotObject)
        {
            nItemCount++;
        }
    }

    unsigned long nEntries = 0;
    int nItemClass = 0;
    int nNextItemClass = 0;
    while (nEntries < nItemCount)
    {
        for (i = 0; i < pRepository->GetNumItems(); i++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(i);
            if (pItem != NULL && !pItem->m_bPlotObject)
            {
                int nCurrentItemClass = pItem->GetBaseItem()->GetStorePanelSort();
                if (nCurrentItemClass == nItemClass)
                {
                    if (CheckFilter(pItem))
                    {
                        ItemListEntry cEntry;
                        cEntry.m_oidItem = pItem->GetId();
                        cEntry.m_nCharacter = -1;
                        cEntry.m_pHandler = (CSWGuiHandler)&CSWGuiStore::OnControlInvAButton;
                        m_lInventoryItems.Add(cEntry);
                    }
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
    if (!m_bBuying)
    {
        SetItemRows(m_nTopItem, m_nSelectedItem);
        if (m_lInventoryItems.num <= 0)
        {
            m_lblCostValue.m_cText.m_cParams.SetText("");
            m_lblStockValue.m_cText.m_cParams.SetText("");
            m_lblDescription.m_cText.m_cParams.SetText("");
            m_lblOnHandValue.m_cText.m_cParams.SetText("");
        }
    }
    m_nSelectedEntry = 0;
#else
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(m_nCreatureId);
    if (pCreature == NULL)
    {
        return;
    }
    CItemRepository* pRepository = pCreature->GetItemRepository(TRUE);
    m_lbxInventoryItems.ClearItems();
    CExoArrayList<CSWGuiControl*> lControls;
    int nEntryIndex = 0;
    BOOL bCreateItem = FALSE;

    CSWCCreature* pCharacter =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    if (pCharacter != NULL)
    {
        for (int nSlot = 0; nSlot < NUM_INVENTORY_SLOTS; nSlot++)
        {
            unsigned long nSlotMask = 1 << nSlot;
            if (nSlotMask == INVENTORY_SLOT_CREATUREWEAPON1 ||
                nSlotMask == INVENTORY_SLOT_CREATUREWEAPON2 ||
                nSlotMask == INVENTORY_SLOT_CREATUREWEAPON3 ||
                nSlotMask == INVENTORY_SLOT_CREATUREARMOUR)
            {
                continue;
            }
            CSWCItem* pClientItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                pCharacter->GetEquippedItemID(nSlotMask));
            if (pClientItem != NULL)
            {
                CSWSItem* pItem = pClientItem->GetServerItem();
                if (pItem != NULL && !pItem->m_bPlotObject && CheckFilter(pItem))
                {
                    CreateItemEntry(nEntryIndex, lControls, pItem->GetId(), TRUE, 0);
                }
            }
        }
    }

    unsigned long nItemCount = 0;
    unsigned long i;
    for (i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->m_bPlotObject)
        {
            nItemCount++;
        }
    }

    unsigned long nEntries = 0;
    int nItemClass = 0;
    int nNextItemClass = 0;
    while (nEntries < nItemCount)
    {
        for (i = 0; i < pRepository->GetNumItems(); i++)
        {
            if (bCreateItem)
            {
                break;
            }
            CSWSItem* pItem = pRepository->ItemListGetItem(i);
            if (pItem != NULL && !pItem->m_bPlotObject)
            {
                int nCurrentItemClass = pItem->GetBaseItem()->GetStorePanelSort();
                if (nCurrentItemClass == nItemClass)
                {
                    if (CheckFilter(pItem))
                    {
                        bCreateItem = CreateItemEntry(nEntryIndex, lControls,
                                                      pItem->GetId(), TRUE, -1);
                    }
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
            m_lblOnHandValue.m_cText.m_cParams.SetText("");
        }
    }
    m_nSelectedEntry = 0;
#endif
}
// PC 0x00723780 GOG 0x00723490 Xbox 0x00106990
void CSWGuiStore::OnPanelAdded()
{
    InitializeStoreType();
    m_nFilter = 0;
#ifdef _XBOX
    m_nTopItem = 0;
    m_nSelectedItem = 0;
#endif
    UpdateFilters();
    PopulateStore();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    ShowBuyGUI();
    m_bInventoryDirty = 0;
}
// PC 0x007237C0 GOG 0x007234D0 Xbox 0x001069C0
void CSWGuiStore::HandleInputEvent(int nEvent, int nState)
{
    CSWGuiPanel::HandleInputEvent(nEvent, nState);

    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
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
#ifdef _XBOX
        case GUIEVENT_Y_BUTTON:
            OnNextFilter();
            break;
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_LEFT_STICK_UP:
            SelectPreviousItem();
            break;
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_DOWN:
            SelectNextItem();
            break;
#endif
        }
    }
}
// PC 0x007224B0 GOG 0x007221C0 Xbox 0x00105C40
CSWGuiStore::~CSWGuiStore()
{
    DeleteItemEntries();
}
// PC 0x00722700 GOG 0x00722410 Xbox 0x00106190
void CSWGuiStore::OnPanelRemoved()
{
    DeleteItemEntries();
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x00722370 GOG 0x00722080 Xbox 0x001050D0
void CSWGuiStore::DeleteItemEntries()
{
#ifdef _XBOX
    m_lStoreItems.RemoveAll();
    m_lInventoryItems.RemoveAll();
#else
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
#endif
}
// PC 0x00721410 GOG 0x00721120 Xbox 0x001064F0
void CSWGuiStore::PopulateStoreItemListBox()
{
#ifdef _XBOX
    m_lStoreItems.RemoveAll(FALSE);
    CItemRepository* pRepository =
        g_pAppManager->GetServerExoApp()->GetStoreByGameObjectID(m_nStoreId)->m_pItemRepository;
    CExoArrayList<CSWGuiControl*> lControls;
    unsigned long i;
    unsigned long nEntries = 0;
    int nItemClass = 0;
    int nNextItemClass = 0;
    while (nEntries < pRepository->GetNumItems())
    {
        for (i = 0; i < pRepository->GetNumItems(); i++)
        {
            CSWSItem* pItem;
            int nCurrentItemClass;

            pItem = pRepository->ItemListGetItem(i);
            if (pItem != NULL && !pItem->m_bPlotObject)
            {
                CSWBaseItem* pBaseItem = pItem->GetBaseItem();
                nCurrentItemClass = pBaseItem->m_nStorePanelSort;
                if (nCurrentItemClass == nItemClass)
                {
                    if (CheckFilter(pItem))
                    {
                        ItemListEntry cEntry;
                        cEntry.m_oidItem = pItem->GetId();
                        cEntry.m_nCharacter = -1;
                        cEntry.m_pHandler = (CSWGuiHandler)&CSWGuiStore::OnControlStoreAButton;
                        m_lStoreItems.Add(cEntry);
                    }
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
    if (m_bBuying)
    {
        SetItemRows(m_nTopItem, m_nSelectedItem);
        if (m_lStoreItems.num <= 0)
        {
            m_lblCostValue.m_cText.m_cParams.SetText("");
            m_lblStockValue.m_cText.m_cParams.SetText("");
            m_lblDescription.m_cText.m_cParams.SetText("");
            m_lblOnHandValue.m_cText.m_cParams.SetText("");
        }
    }
    m_nSelectedEntry = 0;
#else
    CItemRepository* pRepository =
        g_pAppManager->GetServerExoApp()->GetStoreByGameObjectID(m_nStoreId)->m_pItemRepository;
    CExoArrayList<CSWGuiControl*> lControls;
    m_lbxShopItems.ClearItems();
    int nEntryIndex = 0;
    BOOL bCreateItem = FALSE;
    unsigned long i;
    unsigned long nEntries = 0;
    int nItemClass = 0;
    int nNextItemClass = 0;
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
                nCurrentItemClass = pItem->GetBaseItem()->m_nStorePanelSort;
                if (nCurrentItemClass == nItemClass)
                {
                    if (CheckFilter(pItem))
                    {
                        bCreateItem = CreateItemEntry(nEntryIndex, lControls,
                                                      pItem->GetId(), FALSE, -1);
                    }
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
            m_lblOnHandValue.m_cText.m_cParams.SetText("");
        }
    }
    m_nSelectedEntry = 0;
#endif
}
#ifndef _XBOX
// PC 0x00722710 GOG 0x00722420
int CSWGuiStore::CreateItemEntry(int& nEntries,
                                 CExoArrayList<CSWGuiControl*>& lControls,
                                 OBJECT_ID oidItem, BOOL bInventory,
                                 int nCharacter)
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
#ifdef _XBOX
            pNewEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiStore::OnControlInvAButton);
#endif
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
#ifdef _XBOX
            pNewEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiStore::OnControlStoreAButton);
#endif
        }
        pNewEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiStore::OnControlEntered);
    }
    pEntry->SetItem(oidItem, FALSE, nCharacter);
    pEntry->SetActive(FALSE);
    lControls.Add(pEntry);
    nEntries++;
    return 0;
}
#endif
// PC 0x00722400 GOG 0x00722110 Xbox 0x00106770
void CSWGuiStore::ShowBuyGUI()
{
    CSWGuiListBox* pActiveList;

#ifdef _XBOX
    m_lblAccept.m_cText.m_cParams.SetStrRef(125552);
    m_lblBuySell.m_cText.m_cParams.SetStrRef(32132);
    m_lblExamine.m_cText.m_cParams.SetStrRef(41938);
    m_lblCost.m_cText.m_cParams.SetStrRef(41943);
    m_bBuying = TRUE;
    m_nTopItem = 0;
    m_nSelectedItem = 0;
    PopulateStoreItemListBox();
#else
    pActiveList = &m_lbxShopItems;
    m_lbxInventoryItems.SetVisible(FALSE);
    pActiveList->SetVisible(TRUE);
    m_lblAccept.m_cText.m_cParams.SetStrRef(125552);
#ifndef _XBOX
    m_btnAccept.m_cText.m_cParams.SetStrRef(125552);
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
#endif
}

#ifdef _XBOX
void CSWGuiStore::OnControlXButton()  // Xbox 0x00106890
{
    CServerExoApp* pServer;
    CSWSStore* pStore;

    pServer = g_pAppManager->GetServerExoApp();
    pStore = pServer->GetStoreByGameObjectID(m_nStoreId);
    if (pStore != NULL && pStore->m_nBuySellFlag == CSWSStore::BuySellFlagBoth)
    {
        if (m_bBuying)
            ShowSellGUI();
        else
            ShowBuyGUI();
    }
}
#else
void CSWGuiStore::OnControlXButton(CSWGuiControl* pControl)  // PC 0x00722D80 GOG 0x00722A90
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
// PC 0x00722DD0 GOG 0x00722AE0 Xbox 0x001068D0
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
#ifndef _XBOX
// PC 0x00722E80 GOG 0x00722B90
void CSWGuiStore::OnFilterPressed(CSWGuiControl* pControl)
{
    m_nFilter = (unsigned char)pControl->m_nIndex;
    UpdateFilters();
}
#endif
#ifdef _XBOX
// Xbox 0x00106960
void CSWGuiStore::OnNextFilter()
{
    int nFilter = m_nFilter + 1;
    if (nFilter >= STORE_FILTER_COUNT)
        nFilter = STORE_FILTER_ALL;
    m_nTopItem = 0;
    m_nSelectedItem = 0;
    m_nFilter = (unsigned char)nFilter;
    UpdateFilters();
}
// Xbox 0x00103E90
void CSWGuiStore::SetItemRows(int nTopItem, int nSelectedItem)
{
    int nRows;
    if (m_bBuying)
    {
        if (nSelectedItem >= m_lStoreItems.num)
        {
            nSelectedItem = m_lStoreItems.num - 1;
            nTopItem = m_nSelectedItem - NUM_ITEM_ROWS < 0 ? 0 : m_nSelectedItem - NUM_ITEM_ROWS;
        }
        if (nTopItem + (NUM_ITEM_ROWS - 1) >= m_lStoreItems.num)
        {
            nTopItem = m_lStoreItems.num - NUM_ITEM_ROWS < 0 ? 0 : m_lStoreItems.num - NUM_ITEM_ROWS;
        }
    }
    else
    {
        if (nSelectedItem >= m_lInventoryItems.num)
        {
            nSelectedItem = m_lInventoryItems.num - 1;
            nTopItem = m_nSelectedItem - NUM_ITEM_ROWS < 0 ? 0 : m_nSelectedItem - NUM_ITEM_ROWS;
        }
        if (nTopItem + (NUM_ITEM_ROWS - 1) >= m_lInventoryItems.num)
        {
            nTopItem = m_lInventoryItems.num - NUM_ITEM_ROWS < 0 ? 0 : m_lInventoryItems.num - NUM_ITEM_ROWS;
        }
    }
    if (m_bBuying)
        nRows = m_lStoreItems.num > NUM_ITEM_ROWS ? NUM_ITEM_ROWS : m_lStoreItems.num;
    else
        nRows = m_lInventoryItems.num > NUM_ITEM_ROWS ? NUM_ITEM_ROWS : m_lInventoryItems.num;
    m_nTopItem = nTopItem;
    m_nPreviousSelectedItem = m_nSelectedItem;
    m_nSelectedItem = nSelectedItem;
    SetActiveControl(NULL, FALSE);
    int nRow;
    for (nRow = 0; nRow < nRows; nRow++)
    {
        ItemListEntry& cEntry = GetItemEntries()[nTopItem + nRow];
        m_aItemRows[nRow].SetItem(cEntry.m_oidItem, 0, cEntry.m_nCharacter);
        m_aItemRows[nRow].AddEvent(GUIEVENT_A_BUTTON, this, cEntry.m_pHandler);
        m_aItemRows[nRow].SetVisible(TRUE);
    }
    for (nRow = nRows; nRow < NUM_ITEM_ROWS; nRow++)
    {
        m_aItemRows[nRow].SetVisible(FALSE);
    }
    if (GetNumItemEntries() > 0)
    {
        SetActiveControl(&m_aItemRows[nSelectedItem - nTopItem], TRUE);
    }
}
// Xbox 0x00104380
void CSWGuiStore::SelectNextItem()
{
    int nSelected = m_nSelectedItem + 1;
    int nTop = m_nTopItem;
    if (m_bBuying)
    {
        if (nSelected >= m_lStoreItems.num)
        {
            nTop = 0;
            nSelected = 0;
            g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
        }
        else if (nSelected - nTop > NUM_ITEM_ROWS - 1)
        {
            nTop = nSelected - (NUM_ITEM_ROWS - 1);
        }
    }
    else
    {
        if (nSelected >= m_lInventoryItems.num)
        {
            nTop = 0;
            nSelected = 0;
            g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
        }
        else if (nSelected - nTop > NUM_ITEM_ROWS - 1)
        {
            nTop = nSelected - (NUM_ITEM_ROWS - 1);
        }
    }
    SetItemRows(nTop, nSelected);
}
// Xbox 0x00104310
void CSWGuiStore::SelectPreviousItem()
{
    int nSelected = m_nSelectedItem - 1;
    int nTop = m_nTopItem;
    if (nSelected < 0)
    {
        nSelected = GetNumItemEntries();
        nSelected -= 1;
        nTop = nSelected - (NUM_ITEM_ROWS - 1) < 0 ? 0 : nSelected - (NUM_ITEM_ROWS - 1);
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected < nTop)
    {
        nTop = nSelected;
    }
    SetItemRows(nTop, nSelected);
}
#endif

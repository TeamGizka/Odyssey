#include "exobase.h"

#include "exoresman.h"
#include "exotlktable.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "swguiingame.h"

#include "swguiingame.h"
#include "swguiabilitieschargen.h"
#include "guiingame.h"
#include "nwitem.h"
#include "partytables.h"
#include "swparty.h"
#include "nwtlktable.h"
#include "nwccreaturestats.h"
#include "nwcitem.h"
#include "swguiingamecharacter.h"
#include "swguiingameequip.h"
#include "nwccreature.h"
#include "clientexoappinternal.h"

#ifndef _XBOX
const int CSWGuiInGameInventory::m_nFilterName[FILTER_MISC + 1] =
#else
const int CSWGuiInGameInventory::m_nFilterName[6] =
#endif
{
    41822, 42165, 41818, 41821, 41819, 41820
};
#ifndef _XBOX
// PC 0x00738C20 GOG 0x00738980
void CSWGuiInGameInventory::OnControlExited(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CSWGuiInGameItemEntry* pEntry = static_cast<CSWGuiInGameItemEntry*>(pControl);
        CSWSItem* pItem =
            g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(pEntry->m_oidItem);
        if (pItem != NULL && pItem->m_bNewItem)
        {
            pItem->m_bNewItem = 0;
            pEntry->m_bUnavailable = 0;
            pEntry->UpdateItem();
        }
    }
}
void CSWGuiInGameInventory::OnControlSelected(CSWGuiControl* pControl)  // PC 0x00738C80 GOG 0x007389E0
{
    if (pControl->m_bSelected)
    {
        CSWGuiControl* pSelected = m_lbxItems.GetSelectedControl();
        if (pSelected != NULL)
        {
            OBJECT_ID oidItem =
                static_cast<CSWGuiInGameItemEntry*>(pSelected)->m_oidItem;
            if (oidItem != OBJECT_INVALID)
            {
                CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
                CSWSCreature* pCreature = pServer->GetPlayerCreature();
                if (pCreature->m_bCombatState &&
                    pCreature->m_nItemUseState == 1 &&
                    pCreature->m_nUseItemTimer != 0)
                {
                    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                    CGuiInGame* pGui = pClient->GetInGameGui();
                    CSWGuiMessageBox* pMessageBox = pGui->m_pMessageBox;
                    pMessageBox->SetAllowCancel(FALSE);
                    pMessageBox->SetMessage(STRREF_ITEM_USED_THIS_ROUND);
                    pMessageBox->SetCallback(NULL, 0, NULL);
                    m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
                }
                else
                {
                    pCreature->SetSpellTarget(pCreature->m_nId);
                    pCreature->m_bLastSpellCast = FALSE;
                    pCreature->InstantUseItem(oidItem);
                    m_bUpdateItems = 1;
                    m_bRestoreSelection = 1;
                    m_oidSelectedItem = oidItem;
                    m_nSavedTopItem = m_lbxItems.m_nTopVisibleItem;
                    m_nSavedSelected = m_lbxItems.m_nSelectedItem;
                }
            }
        }
    }
}
#endif
// PC 0x00738D90 GOG 0x00738AF0 Xbox 0x000F9000
void CSWGuiInGameInventory::CantEquip(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(42485);
        pMessageBox->SetCallback(NULL, 0, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}
// PC 0x00738DF0 GOG 0x00738B50 Xbox 0x000F9060
void CSWGuiInGameInventory::NotUseable(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(42486);
        pMessageBox->SetCallback(NULL, 0, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}
#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiInGameInventory::NotUseableOnHawk(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(49145);
        pMessageBox->SetCallback(NULL, 0, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}
#endif
// PC 0x00738E50 GOG 0x00738BB0 Xbox 0x000F90C0
void CSWGuiInGameInventory::FullHealth(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(42499);
        pMessageBox->SetCallback(NULL, 0, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}
#ifndef _XBOX
// PC 0x00738EB0 GOG 0x00738C10
void CSWGuiInGameInventory::SquadFullHealth(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(48731);
        pMessageBox->SetCallback(NULL, 0, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}



// PC 0x00738F10 GOG 0x00738C70
void CSWGuiInGameInventory::SetNextFilter(CSWGuiControl* pControl)
{
    int nFilter = pControl->m_nIndex;
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter = nFilter;
    m_btnAll.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnDatapads.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnWeapons.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnArmor.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnUseable.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnQuests.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnMisc.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    CSWGuiButton* pButton = pControl->AsButton();
    pButton->m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    m_bUpdateItems = 1;
}

// Dead code: not in the PC executable
void CSWGuiInGameInventory::OnChangeCharacter(CSWGuiControl* pControl)
{
}
// PC 0x00738FD0 GOG 0x00738D30
BOOL CSWGuiInGameInventory::CheckFilter(CSWSItem* pItem, CSWSCreature* pCreature,
                                        int nSlot)
{
    BOOL bResult = FALSE;
    if (pItem == NULL)
    {
        return FALSE;
    }
    switch (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter)
    {
    case 0:
        bResult = TRUE;
        break;
    case 1:
        bResult = pItem->m_bNewItem;
        break;
    case 2:
        bResult = pItem->m_bPlotObject;
        break;
    case 3:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = pItem->GetBaseItem()->m_nEquipableSlots != 0;
        }
        break;
    case 4:
        if (pItem->GetBaseItem() != NULL)
        {
            if (!pItem->m_bPlotObject &&
                pItem->GetBaseItem()->m_nEquipableSlots == 0)
            {
                bResult = TRUE;
            }
            else
            {
                bResult = FALSE;
            }
        }
        break;
    case 5:
        if (pCreature->GetClientCreature() != NULL)
        {
            if (pCreature->GetClientCreature()->IsLeaderUsableItem(pItem, nSlot,
                                                                   0xFF) &&
                pCreature->CanUseItem(pItem, FALSE))
            {
                bResult = TRUE;
            }
            else
            {
                bResult = FALSE;
            }
        }
        break;
    case FILTER_DATAPADS:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_DATAPAD;
        }
        break;
    case FILTER_WEAPONS:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_RIGHTHAND | INVENTORY_SLOT_LEFTHAND)) != 0;
            if (!bResult &&
                (pItem->GetBaseItem()->m_nEquipableSlots &
                 (INVENTORY_SLOT_RIGHTRING | INVENTORY_SLOT_NECK)) &&
                pItem->GetBaseItem()->m_nDroidOrHuman == CSWBaseItem::DROID_OR_HUMAN_DROID)
            {
                bResult = TRUE;
            }
        }
        break;
    case FILTER_ARMOR:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_HEAD | INVENTORY_SLOT_ARMOUR | INVENTORY_SLOT_HANDS |
                        INVENTORY_SLOT_RIGHTRING | INVENTORY_SLOT_NECK | INVENTORY_SLOT_BELT |
                        INVENTORY_SLOT_ARMS)) != 0;
            if (bResult &&
                (pItem->GetBaseItem()->m_nEquipableSlots &
                 (INVENTORY_SLOT_RIGHTRING | INVENTORY_SLOT_NECK)) &&
                pItem->GetBaseItem()->m_nDroidOrHuman == CSWBaseItem::DROID_OR_HUMAN_DROID)
            {
                bResult = FALSE;
            }
        }
        break;
    case FILTER_USEABLE:
        if (pCreature->GetClientCreature() != NULL)
        {
            if (pItem->m_nBaseItem >= BASE_ITEM_ADRENALINE &&
                pItem->m_nBaseItem <= BASE_ITEM_DROID_REPAIR_EQUIPMENT)
            {
                bResult = TRUE;
            }
            else
            {
                bResult = FALSE;
            }
        }
        break;
    case FILTER_MISC:
        bResult = TRUE;
        if (pItem->GetBaseItem() != NULL)
        {
            if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_DATAPAD)
            {
                bResult = FALSE;
            }
            if (pItem->GetBaseItem()->m_nEquipableSlots != 0)
            {
                bResult = FALSE;
            }
        }
        if (pCreature->GetClientCreature() != NULL)
        {
            if (pItem->m_nBaseItem >= BASE_ITEM_ADRENALINE &&
                pItem->m_nBaseItem <= BASE_ITEM_DROID_REPAIR_EQUIPMENT)
            {
                bResult = FALSE;
            }
        }
        break;
    case FILTER_QUESTS:
        bResult = pItem->m_bPlotObject;
        break;
    }
    return bResult;
}




// PC 0x0073A700 GOG 0x0073A460
void CSWGuiInGameInventory::PopulateItemListBox()
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    CItemRepository* pRepository = pServerCreature->GetItemRepository(TRUE);
    m_lblCreditsValue.m_cText.m_cParams.SetText(
        CExoString(pServerCreature->GetGold()));

    CExoArrayList<CSWGuiControl*> lControls;
    int nItem = 0;
    int nSelectedItem = -1;
    for (unsigned long nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
    {
        unsigned long nInventorySlot = 1 << nSlot;
        if (nInventorySlot == INVENTORY_SLOT_CREATUREWEAPON1 ||
            nInventorySlot == INVENTORY_SLOT_CREATUREWEAPON2 ||
            nInventorySlot == INVENTORY_SLOT_CREATUREWEAPON3 ||
            nInventorySlot == INVENTORY_SLOT_CREATUREARMOUR)
        {
            continue;
        }
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        CSWCItem* pClientItem = pClient->GetItemByGameObjectID(
            pCreature->GetEquippedItemID(nInventorySlot));
        if (pClientItem != NULL)
        {
            CSWSItem* pItem = pClientItem->GetServerItem();
            BOOL bSquadItem = nInventorySlot == INVENTORY_SLOT_RIGHTRING ||
                nInventorySlot == INVENTORY_SLOT_NECK ||
                nInventorySlot == INVENTORY_SLOT_ARMS;
            if (pItem != NULL && !pItem->m_bDeleting &&
                CheckFilter(pItem, pServerCreature, bSquadItem))
            {
                if (m_oidSelectedItem == pItem->GetId())
                {
                    nSelectedItem = nItem;
                    m_oidSelectedItem = OBJECT_INVALID;
                }
                CreateItemEntry(pCreature, nItem, lControls, pItem, bSquadItem, TRUE);
            }
        }
    }
    for (unsigned long i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->m_bDeleting &&
            CheckFilter(pItem, pServerCreature, 0))
        {
            if (m_oidSelectedItem == pItem->GetId())
            {
                nSelectedItem = nItem;
                m_oidSelectedItem = OBJECT_INVALID;
            }
            CreateItemEntry(pCreature, nItem, lControls, pItem, FALSE, FALSE);
        }
    }

    m_lbxItems.AddControls(lControls, FALSE, TRUE, FALSE);
    if (lControls.num > 0)
    {
        if (m_bRestoreSelection)
        {
            m_lbxItems.SetTopVisible(m_nSavedTopItem);
            m_lbxItems.SetSelectedControl(min((int)m_nSavedSelected, lControls.num - 1), FALSE);
            m_bRestoreSelection = 0;
        }
        else
        {
            m_lbxItems.SetSelectedControl(nSelectedItem == -1 ? 0 : nSelectedItem, FALSE);
        }
    }
    else
    {
        m_btnUseItem.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        m_btnUseItem.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_ICON_COLOR;
        m_lbxItems.SetSelectedControl(-1, FALSE);
        CExoString sEmpty("");
        m_lblDescription.m_cText.m_cParams.SetText(sEmpty);
    }
    m_bUpdateItems = 0;
}
// PC 0x00739440 GOG 0x007391A0
CSWGuiInGameInventory::CSWGuiInGameInventory(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    CSWGuiButton btnItem;
    m_bUpdateItems = 0;
    m_bRestoreSelection = 0;
    m_oidSelectedItem = OBJECT_INVALID;
    StartLoadFromLayout("inventory_p");
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    InitControl(m_lbxItems, "LB_ITEMS", TRUE);
    InitControl(m_lblInv, "LBL_INV", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
    InitControl(m_btnUseItem, "BTN_USEITEM", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
    InitControl(m_lblFilter, "LBL_FILTER", TRUE);
    InitControl(m_btnAll, "BTN_ALL", TRUE);
    InitControl(m_btnDatapads, "BTN_DATAPADS", TRUE);
    InitControl(m_btnWeapons, "BTN_WEAPONS", TRUE);
    InitControl(m_btnArmor, "BTN_ARMOR", TRUE);
    InitControl(m_btnUseable, "BTN_USEABLE", TRUE);
    InitControl(m_btnMisc, "BTN_MISC", TRUE);
    InitControl(m_btnQuests, "BTN_QUESTS", TRUE);
    StopLoadFromLayout();

    int nFilter = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter;
    m_btnAll.SetFocusable(FALSE);
    m_btnAll.m_nIndex = FILTER_ALL;
    m_btnAll.AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiInGameInventory::SetNextFilter);
    if (nFilter == FILTER_ALL)
    {
        m_btnAll.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_btnAll.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    m_btnDatapads.SetFocusable(FALSE);
    m_btnDatapads.m_nIndex = FILTER_DATAPADS;
    m_btnDatapads.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameInventory::SetNextFilter);
    if (nFilter == FILTER_DATAPADS)
    {
        m_btnDatapads.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_btnDatapads.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    m_btnWeapons.SetFocusable(FALSE);
    m_btnWeapons.m_nIndex = FILTER_WEAPONS;
    m_btnWeapons.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiInGameInventory::SetNextFilter);
    if (nFilter == FILTER_WEAPONS)
    {
        m_btnWeapons.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_btnWeapons.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    m_btnArmor.SetFocusable(FALSE);
    m_btnArmor.m_nIndex = FILTER_ARMOR;
    m_btnArmor.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiInGameInventory::SetNextFilter);
    if (nFilter == FILTER_ARMOR)
    {
        m_btnArmor.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_btnArmor.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    m_btnUseable.SetFocusable(FALSE);
    m_btnUseable.m_nIndex = FILTER_USEABLE;
    m_btnUseable.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiInGameInventory::SetNextFilter);
    if (nFilter == FILTER_USEABLE)
    {
        m_btnUseable.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_btnUseable.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    m_btnQuests.SetFocusable(FALSE);
    m_btnQuests.m_nIndex = FILTER_QUESTS;
    m_btnQuests.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiInGameInventory::SetNextFilter);
    if (nFilter == FILTER_QUESTS)
    {
        m_btnQuests.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_btnQuests.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    m_btnMisc.SetFocusable(FALSE);
    m_btnMisc.m_nIndex = FILTER_MISC;
    m_btnMisc.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiInGameInventory::SetNextFilter);
    if (nFilter == FILTER_MISC)
    {
        m_btnMisc.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_btnMisc.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }

    m_lblDescription.Initialize(m_lbxDescription.m_pProtoItem->m_cExtent,
                              (CSWGuiLabel*)m_lbxDescription.m_pProtoItem,
                              1.0f);
    CSWGuiListBox* pItems = &m_lbxItems;
    pItems->m_bShowScrollBar = 1;
    SetActiveControl(pItems, FALSE);

    int nNextFilter =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter + 1;
    if (nNextFilter >= 6)
    {
        nNextFilter = 0;
    }

    CExoString sText;
    m_lblInv.m_cText.m_cParams.SetStrRef(STRREF_INVENTORY);

    m_btnExit.SetFocusable(FALSE);
    m_btnExit.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    m_btnUseItem.SetFocusable(FALSE);
    m_btnUseItem.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
}
// PC 0x00739E30 GOG 0x00739B90
void CSWGuiInGameInventory::OnControlEntered(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        OBJECT_ID oidItem = static_cast<CSWGuiInGameItemEntry*>(pControl)->m_oidItem;
        if (oidItem != OBJECT_INVALID)
        {
            CSWSItem* pItem = g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(oidItem);
            CExoString sDescription = pItem->GetPropertyDescription();
            int nTokenStart = sDescription.Find('<');
            int nCustomStart = sDescription.Find('{');
            if (nTokenStart != -1 || nCustomStart != -1)
            {
                g_pSWTlkTable->ParseStr(
                    sDescription,
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                    0, 1);
            }
            m_lblDescription.m_cText.m_cParams.SetText(sDescription);
            m_bUpdateUseItem = pControl->m_nIndex;
            if (pItem->m_bNewItem)
                m_aNewItems.AddUnique(oidItem);
        }
        else
        {
            m_bUpdateUseItem = 0;
            CExoString sDescription("Error: Invalid item");
            m_lblDescription.m_cText.m_cParams.SetText(sDescription);
        }
        m_lbxDescription.ClearItems();
        CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
        if (m_lblDescription.m_cText.m_cParams.m_sText.GetLength() > 0)
            cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
        else
            cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
        m_lblDescription.SetExtent(cExtent);
        CSWGuiControl* pDescription = &m_lblDescription;
        m_lbxDescription.AddControls(&pDescription, 1, FALSE, FALSE, FALSE);
        m_lbxDescription.SetSelectedControl(&m_lblDescription, FALSE);
    }
}
// PC 0x00739280 GOG 0x00738FE0
void CSWGuiInGameInventory::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_NEXT_CHARACTER:
            g_pAppManager->GetClientExoApp()
                ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, 1);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            m_bUpdateItems = 1;
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        case GUIEVENT_EXIT:
            if ((g_pAppManager->GetClientExoApp()->GetInGameGui())
                    ->HideSWInGameGui(FALSE))
            {
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0073A040 GOG 0x00739DA0
CSWGuiInGameInventory::~CSWGuiInGameInventory()
{
    m_lbxDescription.ClearItems();
    m_lbxItems.ClearItems();
    for (int i = 0; i < m_aItemEntries.num; i++)
    {
        if (m_aItemEntries[i] != 0)
        {
            delete m_aItemEntries[i];
        }
        m_aItemEntries[i] = 0;
    }
    m_aItemEntries.RemoveAll(0);
}
// PC 0x0073A310 GOG 0x0073A070
void CSWGuiInGameInventory::OnPanelRemoved()
{
    m_lbxItems.ClearItems();
    for (int i = 0; i < m_aItemEntries.num; i++)
    {
        if (m_aItemEntries[i] != NULL)
        {
            delete m_aItemEntries[i];
        }
        m_aItemEntries[i] = NULL;
    }
    m_aItemEntries.RemoveAll();
    g_pAppManager->m_pServerExoApp->GetPartyTable()
        ->GetPartyItems()
        ->ClearNewItems(m_aNewItems);
}
// PC 0x0073A3B0 GOG 0x0073A110
void CSWGuiInGameInventory::CreateItemEntry(
    CSWCCreature* pCreature, int& nItem,
    CExoArrayList<CSWGuiControl*>& lControls, CSWSItem* pItem, BOOL bSquadItem,
    BOOL bEquipped)
{
    CSWGuiInGameItemEntry* pItemEntry;
    if (nItem == m_aItemEntries.num)
    {
        pItemEntry = new CSWGuiInGameItemEntry;
        m_aItemEntries.Add(pItemEntry);
        CSWGuiButton* pProto = m_lbxItems.m_pProtoItem->AsButton();
        pItemEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite,
                               m_lbxItems.m_cItemExtent.m_nWidth -
                                   2 * m_lbxItems.m_nPadding,
                               TRUE);
        pItemEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                            (CSWGuiHandler)&CSWGuiInGameInventory::OnControlEntered);
        pItemEntry->AddEvent(GUIEVENT_MOUSE_EXIT, this,
                            (CSWGuiHandler)&CSWGuiInGameInventory::OnControlExited);
    }
    else
    {
        pItemEntry = (CSWGuiInGameItemEntry*)m_aItemEntries[nItem];
    }

    if (pCreature->IsLeaderUsableItem(pItem, bSquadItem, 0xFF))
    {
        CSWBaseItem* pBaseItem = pItem->GetBaseItem();
        int nItemType = pBaseItem->m_nItemType;
        if ((nItemType == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
             nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC) &&
            pCreature->m_pStats->GetCurrentHitPoints() >=
                pCreature->m_pStats->GetMaxHitPoints())
        {
            CSWSCreature* pServerCreature = pCreature->GetServerCreature();
            if (pServerCreature == NULL || pServerCreature->m_nPoisonState == 0)
            {
                pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                    (CSWGuiHandler)&CSWGuiInGameInventory::FullHealth);
                pItemEntry->m_nIndex = 0;
            }
        }
        else if (nItemType == CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC &&
                 pCreature->m_pStats->m_nRace != CSWRace::CRACE_DROID)
        {
            BOOL bNeedsHealing = FALSE;
            if (pCreature->m_pStats->GetCurrentHitPoints() <
                pCreature->m_pStats->GetMaxHitPoints())
                bNeedsHealing = TRUE;
            CSWCCreature* pPartyCreature =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(1);
            if (pPartyCreature != NULL && pPartyCreature->GetServerCreature() != NULL)
            {
                if (pPartyCreature->m_pStats->GetCurrentHitPoints() <
                    pPartyCreature->m_pStats->GetMaxHitPoints())
                    bNeedsHealing |= TRUE;
            }
            pPartyCreature =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(2);
            if (pPartyCreature != NULL && pPartyCreature->GetServerCreature() != NULL)
            {
                if (pPartyCreature->m_pStats->GetCurrentHitPoints() <
                    pPartyCreature->m_pStats->GetMaxHitPoints())
                    bNeedsHealing |= TRUE;
            }
            CSWSCreature* pServerCreature = pCreature->GetServerCreature();
            if (!bNeedsHealing || pServerCreature == NULL)
            {
                pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                    (CSWGuiHandler)&CSWGuiInGameInventory::SquadFullHealth);
                pItemEntry->m_nIndex = 0;
            }
        }
        else if (nItemType == CSWBaseItem::ITEM_TYPE_REPAIR_KIT &&
                 pCreature->m_pStats->m_nRace == CSWRace::CRACE_DROID)
        {
            pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                (CSWGuiHandler)&CSWGuiInGameInventory::NotUseable);
            pItemEntry->m_nIndex = 0;
        }
        else if (nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC &&
                 pCreature->m_pStats->m_nRace != CSWRace::CRACE_DROID)
        {
            pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                (CSWGuiHandler)&CSWGuiInGameInventory::NotUseable);
            pItemEntry->m_nIndex = 0;
        }
        else
        {
            pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                (CSWGuiHandler)&CSWGuiInGameInventory::OnControlSelected);
            pItemEntry->m_nIndex = 1;
        }
    }
    else
    {
        if (pItem->GetBaseItem()->GetEquipableSlots() != 0)
        {
            pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                (CSWGuiHandler)&CSWGuiInGameInventory::CantEquip);
            pItemEntry->m_nIndex = 0;
        }
        else
        {
            pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                (CSWGuiHandler)&CSWGuiInGameInventory::NotUseable);
            pItemEntry->m_nIndex = 0;
        }
    }
    pItemEntry->SetItem(pItem->GetId(), bEquipped, pItem->m_bNewItem);
    pItemEntry->SetActive(FALSE);
    lControls.Add(pItemEntry);
    nItem++;
}
// PC 0x0073AA70 GOG 0x0073A7D0
void CSWGuiInGameInventory::Draw(float fElapsed)
{
    if (m_bUpdateItems)
    {
        PopulateItemListBox();
    }
    if (m_bUpdateUseItem)
    {
        CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
        CSWSCreature* pCreature =
            pServer->GetPlayerCreature();
        if (pCreature->m_nUseItemTimer == 0)
        {
            if (m_btnUseItem.m_bActive)
            {
                m_btnUseItem.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
                m_btnUseItem.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
            }
            else
            {
                m_btnUseItem.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                m_btnUseItem.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
            }
        }
        else
        {
            m_btnUseItem.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
            m_btnUseItem.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
        }
    }
    else
    {
        m_btnUseItem.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
        m_btnUseItem.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
    }
    return CSWGuiPanel::Draw(fElapsed);
}
// PC 0x0073ABB0 GOG 0x0073A910
void CSWGuiInGameInventory::OnPanelAdded()
{
    PopulateItemListBox();
    m_btnExit.HandleMouseOver(FALSE);
    CSWGuiPanel::OnPanelAdded();
    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_ENTER_INVENTORY_SCREEN, OBJECT_INVALID,
                                                       OBJECT_INVALID, 0);
}

// Dead code: not in the PC executable
void CSWGuiInGameInventory::UpdatePortraits()
{
}

#endif

#ifdef _XBOX
#include "nwccreature.h"
#include "exoinput.h"

CSWGuiInGameInventory::CSWGuiInGameInventory(CSWGuiManager* pManager)  // Xbox 0x000F9B30
    : CSWGuiPanel(pManager)
{
    CSWGuiButton btnItem;
    m_bUpdateItems = 0;
    m_oidSelectedItem = OBJECT_INVALID;
    StartLoadFromLayout("inventory_x");
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblSideways, "LBL_SIDEWAYS", TRUE);
    InitControl(m_lblUseItem, "LBL_USEITEM", TRUE);
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblExit, "LBL_EXIT", TRUE);
    InitControl(m_lblBlack, "LBL_BLACK", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_btnFilter, "BTN_FILTER", TRUE);
    InitControl(m_btnAll, "BTN_FILTER_ALL", TRUE);
    InitControl(m_btnDatapads, "BTN_FILTER_DATAPADS", TRUE);
    InitControl(m_btnWeapons, "BTN_FILTER_WEAPONS", TRUE);
    InitControl(m_btnArmor, "BTN_FILTER_ARMOR", TRUE);
    InitControl(m_btnUseable, "BTN_FILTER_USEABLE", TRUE);
    InitControl(m_btnQuests, "BTN_FILTER_QUESTS", TRUE);
    InitControl(m_btnMisc, "BTN_FILTER_MISC", TRUE);
    m_apFilterButtons[FILTER_ALL] = &m_btnAll;
    m_apFilterButtons[FILTER_ALL + 1] = NULL;
    m_apFilterButtons[FILTER_ALL + 2] = NULL;
    m_apFilterButtons[FILTER_ALL + 3] = NULL;
    m_apFilterButtons[FILTER_ALL + 4] = NULL;
    m_apFilterButtons[FILTER_ALL + 5] = NULL;
    m_apFilterButtons[FILTER_DATAPADS] = &m_btnDatapads;
    m_apFilterButtons[FILTER_WEAPONS] = &m_btnWeapons;
    m_apFilterButtons[FILTER_ARMOR] = &m_btnArmor;
    m_apFilterButtons[FILTER_USEABLE] = &m_btnUseable;
    m_apFilterButtons[FILTER_MISC] = &m_btnMisc;
    m_vFilterTextColor = m_apFilterButtons[FILTER_ALL]->m_cText.m_cParams.m_vColor;
    for (int nRow = 0; nRow < NUM_ITEM_ROWS; nRow++)
    {
        InitControl(btnItem, CExoString("BTN_ITEM") + CExoString(nRow + 1), FALSE);
        if (nRow == 0)
        {
            m_vItemTextColor = btnItem.m_cText.m_cParams.m_vColor;
            m_vItemBorderColor = btnItem.m_cBorder.m_cParams.m_vColor;
            m_vItemHilightColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        }
        m_aItemRows[nRow].Initialize(btnItem.m_cText, btnItem.m_cBorder,
                                     btnItem.m_cHilite,
                                     btnItem.m_cExtent.m_nWidth, TRUE,
                                     CGuiInGame::COLOR_BLUE, CGuiInGame::COLOR_YELLOW);
        m_aItemRows[nRow].SetExtent(btnItem.m_cExtent);
        m_aItemRows[nRow].AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameInventory::OnControlEntered);
        m_aItemRows[nRow].AddEvent(GUIEVENT_MOUSE_EXIT, this,
            (CSWGuiHandler)&CSWGuiInGameInventory::OnControlExited);
        AddControl(&m_aItemRows[nRow]);
    }
    StopLoadFromLayout();
    for (int nItemRow = 0; nItemRow < NUM_ITEM_ROWS; nItemRow++)
    {
        for (int nDirection = 0; nDirection < NUM_ROW_DIRECTIONS; nDirection++)
        {
            m_aItemRows[nItemRow].SetMoveToControl(nDirection, NULL);
        }
    }
    m_nSelectedItem = 0;
    m_nPreviousSelectedItem = -1;
    m_lblDescription.Initialize(m_lbxDescription.m_pProtoItem->m_cExtent,
                              (CSWGuiLabel*)m_lbxDescription.m_pProtoItem, 1.0f);

    int nCurrentFilter =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter;
    for (int nButton = 0; nButton < NUM_FILTERS; nButton++)
    {
        CSWGuiButton* pButton = m_apFilterButtons[nButton];
        if (pButton != NULL)
        {
            if (nButton == nCurrentFilter)
            {
                CSWGuiTextParams& cParams = pButton->m_cText.m_cParams;
                cParams.SetColor(m_vItemHilightColor);
                cParams.m_bPulsing = 1;
            }
            else
            {
                pButton->m_cText.m_cParams.SetColor(m_vFilterTextColor);
            }
        }
    }
}

CSWGuiInGameInventory::~CSWGuiInGameInventory()
{
    m_lbxDescription.ClearItems();
    m_lItems.RemoveAll();
}

void CSWGuiInGameInventory::Draw(float fElapsed)  // Xbox 0x000FB200
{
    if (m_bUpdateItems)
    {
        PopulateItemListBox();
    }
    CSWGuiPanel::Draw(fElapsed);
}

void CSWGuiInGameInventory::OnPanelAdded()  // Xbox 0x000FB230
{
    m_lblBlack.SetShown(g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1);
    m_lblRanalog.SetShown(FALSE);
    PopulateItemListBox();
    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_ENTER_INVENTORY_SCREEN, OBJECT_INVALID,
                                                       OBJECT_INVALID, 0);
}

void CSWGuiInGameInventory::OnPanelRemoved()  // Xbox 0x000FADB0
{
    m_lItems.RemoveAll();
    g_pAppManager->m_pServerExoApp->GetPartyTable()
        ->GetPartyItems()
        ->ClearNewItems(m_aNewItems);
}

void CSWGuiInGameInventory::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_BLACK_BUTTON:
            g_pAppManager->GetClientExoApp()
                ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, 1);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            m_bUpdateItems = 1;
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui(FALSE))
            {
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
            }
            break;
        case GUIEVENT_Y_BUTTON:
            SetNextFilter(0);
            m_lblRanalog.SetShown(FALSE);
            m_bUpdateItems = 1;
            break;
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_DOWN:
            if (m_pActiveControl != NULL)
            {
                SelectNextItem();
            }
            break;
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_LEFT_STICK_UP:
            if (m_pActiveControl != NULL)
            {
                SelectPreviousItem();
            }
            break;
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

void CSWGuiInGameInventory::SetItemRows(int nTopItem, int nSelectedItem)  // Xbox 0x000F8BD0
{
    int nRows = m_lItems.num > NUM_ITEM_ROWS ? NUM_ITEM_ROWS : m_lItems.num;
    m_nTopItem = nTopItem;
    m_nPreviousSelectedItem = m_nSelectedItem;
    m_nSelectedItem = nSelectedItem;
    SetActiveControl(NULL, FALSE);
    int nRow;
    for (nRow = 0; nRow < nRows; nRow++)
    {
        m_aItemRows[nRow].SetItem(m_lItems[nTopItem + nRow].m_oidItem,
                                  m_lItems[nTopItem + nRow].m_bEquipped,
                                  m_lItems[nTopItem + nRow].m_bNewItem,
                                  m_vItemTextColor, m_vItemBorderColor, m_vItemHilightColor);
        m_aItemRows[nRow].AddEvent(GUIEVENT_A_BUTTON, this,
                                   m_lItems[nTopItem + nRow].m_pfnSelect);
        m_aItemRows[nRow].m_nIndex = m_lItems[nTopItem + nRow].m_bUsable;
        m_aItemRows[nRow].SetShown(TRUE);
    }
    for (nRow = nRows; nRow < NUM_ITEM_ROWS; nRow++)
    {
        m_aItemRows[nRow].SetShown(FALSE);
    }
    if (m_lItems.num != 0)
    {
        SetActiveControl(&m_aItemRows[nSelectedItem - nTopItem], TRUE);
    }
}

void CSWGuiInGameInventory::SelectNextItem()  // Xbox 0x000F8D20
{
    int nSelected = m_nSelectedItem + 1;
    int nTop = m_nTopItem;
    if (nSelected >= m_lItems.num)
    {
        nSelected = 0;
        nTop = 0;
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected - nTop > NUM_ITEM_ROWS - 1)
    {
        nTop = nSelected - (NUM_ITEM_ROWS - 1);
    }
    SetItemRows(nTop, nSelected);
}

void CSWGuiInGameInventory::SelectPreviousItem()  // Xbox 0x000F8D80
{
    int nSelected = m_nSelectedItem - 1;
    int nTop = m_nTopItem;
    if (nSelected < 0)
    {
        nSelected = m_lItems.num - 1;
        nTop = nSelected - (NUM_ITEM_ROWS - 1) < 0 ? 0 : nSelected - (NUM_ITEM_ROWS - 1);
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected < nTop)
    {
        nTop = nSelected;
    }
    SetItemRows(nTop, nSelected);
}

void CSWGuiInGameInventory::CreateItemEntry(CSWCCreature* pCreature, CSWSItem* pItem,
                                            ItemListEntry* pEntry, BOOL bSquadItem,
                                            BOOL bEquipped)
{
    pEntry->m_oidItem = pItem->GetId();
    pEntry->m_bNewItem = pItem->m_bNewItem;
    pEntry->m_bEquipped = bEquipped;
    if (pCreature->IsLeaderUsableItem(pItem, bSquadItem,
            CSWCCreature::USABLE_ITEM_ACTION_MASK_MEDICAL |
            CSWCCreature::USABLE_ITEM_ACTION_MASK_OTHER))
    {
        CSWBaseItem* pBaseItem = pItem->GetBaseItem();
        int nItemType = pBaseItem->m_nItemType;
        if ((nItemType == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
             nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC ||
             nItemType == CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC) &&
            pCreature->m_pStats->GetCurrentHitPoints() >=
                pCreature->m_pStats->GetMaxHitPoints())
        {
            CSWSCreature* pServerCreature = pCreature->GetServerCreature();
            if (pServerCreature == NULL || pServerCreature->m_nPoisonState == 0)
            {
                pEntry->m_pfnSelect = (CSWGuiHandler)&CSWGuiInGameInventory::FullHealth;
                pEntry->m_bUsable = 0;
            }
            if (nItemType != CSWBaseItem::ITEM_TYPE_MEDPAC &&
                pCreature->m_pStats->m_nRace == CSWRace::CRACE_DROID)
            {
                pEntry->m_pfnSelect = (CSWGuiHandler)&CSWGuiInGameInventory::NotUseable;
                pEntry->m_bUsable = 0;
            }
        }
        else
        {
            pEntry->m_pfnSelect = (CSWGuiHandler)&CSWGuiInGameInventory::OnControlSelected;
            pEntry->m_bUsable = 1;
        }
    }
    else if (pItem->GetBaseItem()->GetEquipableSlots() != 0)
    {
        pEntry->m_pfnSelect = (CSWGuiHandler)&CSWGuiInGameInventory::CantEquip;
        pEntry->m_bUsable = 0;
    }
    else
    {
        pEntry->m_pfnSelect = (CSWGuiHandler)&CSWGuiInGameInventory::NotUseable;
        pEntry->m_bUsable = 0;
    }
}

static inline int GetNextInventoryFilter(int nFilter)
{
    nFilter++;
    if (nFilter >= CSWGuiInGameInventory::NUM_FILTERS)
    {
        nFilter = CSWGuiInGameInventory::FILTER_ALL;
    }
    else if (nFilter == 1 || nFilter == 2 || nFilter == 3 || nFilter == 4 || nFilter == 5)
    {
        nFilter = CSWGuiInGameInventory::FILTER_DATAPADS;
    }
    return nFilter;
}

static inline int GetPreviousInventoryFilter(int nFilter)
{
    nFilter--;
    if (nFilter < 0)
    {
        nFilter = CSWGuiInGameInventory::NUM_FILTERS - 1;
    }
    else if (nFilter == 1 || nFilter == 2 || nFilter == 3 || nFilter == 4 || nFilter == 5)
    {
        nFilter = CSWGuiInGameInventory::FILTER_ALL;
    }
    return nFilter;
}

// Xbox 0x000F9120
void CSWGuiInGameInventory::SetNextFilter(BOOL bPrevious)
{
    int nFilter = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter;
    if (!bPrevious)
    {
        nFilter = GetNextInventoryFilter(nFilter);
    }
    else
    {
        nFilter = GetPreviousInventoryFilter(nFilter);
    }
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter = nFilter;
    for (int nButton = 0; nButton < NUM_FILTERS; nButton++)
    {
        CSWGuiButton* pButton = m_apFilterButtons[nButton];
        if (pButton != NULL)
        {
            if (nButton == nFilter)
            {
                CSWGuiTextParams& cParams = pButton->m_cText.m_cParams;
                cParams.SetColor(m_vItemHilightColor);
                cParams.m_bPulsing = 1;
            }
            else
            {
                CSWGuiTextParams& cParams = pButton->m_cText.m_cParams;
                cParams.SetColor(m_vFilterTextColor);
                cParams.m_bPulsing = 0;
            }
        }
    }
}

// Xbox 0x000F9210
BOOL CSWGuiInGameInventory::CheckFilter(CSWSItem* pItem, CSWSCreature* pCreature,
                                        int nSlot)
{
    BOOL bResult = FALSE;
    if (pItem == NULL)
    {
        return FALSE;
    }
    switch (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nInventoryFilter)
    {
    case 0:
        bResult = TRUE;
        goto FilterDone;
    case 1:
        bResult = pItem->m_bNewItem;
        break;
    case 2:
        bResult = pItem->m_bPlotObject;
        break;
    case 3:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = pItem->GetBaseItem()->m_nEquipableSlots != 0;
        }
        break;
    case 4:
        if (pItem->GetBaseItem() != NULL)
        {
            if (!pItem->m_bPlotObject &&
                pItem->GetBaseItem()->m_nEquipableSlots == 0)
            {
                bResult = TRUE;
            }
            else
            {
                bResult = FALSE;
            }
        }
        break;
    case 5:
        if (pCreature->GetClientCreature() != NULL)
        {
            if (pCreature->GetClientCreature()->IsLeaderUsableItem(pItem, nSlot,
                    CSWCCreature::USABLE_ITEM_ACTION_MASK_MEDICAL |
                    CSWCCreature::USABLE_ITEM_ACTION_MASK_OTHER) &&
                pCreature->CanUseItem(pItem, FALSE))
            {
                bResult = TRUE;
            }
            else
            {
                bResult = FALSE;
            }
        }
        break;
    case FILTER_DATAPADS:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_DATAPAD;
        }
        break;
    case FILTER_WEAPONS:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_RIGHTHAND | INVENTORY_SLOT_LEFTHAND)) != 0;
            if (bResult == FALSE &&
                (pItem->GetBaseItem()->m_nEquipableSlots &
                 (INVENTORY_SLOT_RIGHTRING | INVENTORY_SLOT_NECK)) &&
                pItem->GetBaseItem()->m_nDroidOrHuman == CSWBaseItem::DROID_OR_HUMAN_DROID)
            {
                bResult = TRUE;
            }
        }
        break;
    case FILTER_ARMOR:
        if (pItem->GetBaseItem() != NULL)
        {
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_HEAD | INVENTORY_SLOT_ARMOUR | INVENTORY_SLOT_HANDS |
                        INVENTORY_SLOT_RIGHTRING | INVENTORY_SLOT_NECK | INVENTORY_SLOT_BELT |
                        INVENTORY_SLOT_ARMS)) != 0;
            if (bResult != FALSE &&
                (pItem->GetBaseItem()->m_nEquipableSlots &
                 (INVENTORY_SLOT_RIGHTRING | INVENTORY_SLOT_NECK)) &&
                pItem->GetBaseItem()->m_nDroidOrHuman == CSWBaseItem::DROID_OR_HUMAN_DROID)
            {
                bResult = FALSE;
            }
        }
        break;
    case FILTER_USEABLE:
        if (pCreature->GetClientCreature() != NULL)
        {
            if (pItem->GetBaseItemType() >= BASE_ITEM_ADRENALINE &&
                pItem->GetBaseItemType() <= BASE_ITEM_DROID_REPAIR_EQUIPMENT)
            {
                bResult = TRUE;
            }
            else
            {
                bResult = FALSE;
            }
        }
    FilterDone:
        break;
    case FILTER_MISC:
        bResult = TRUE;
        if (pItem->GetBaseItem() != NULL)
        {
            if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_DATAPAD)
            {
                bResult = FALSE;
            }
            if (pItem->GetBaseItem()->m_nEquipableSlots != 0)
            {
                bResult = FALSE;
            }
        }
        if (pCreature->GetClientCreature() != NULL)
        {
            if (pItem->GetBaseItemType() >= BASE_ITEM_ADRENALINE &&
                pItem->GetBaseItemType() <= BASE_ITEM_DROID_REPAIR_EQUIPMENT)
            {
                bResult = FALSE;
            }
        }
        break;
    }
    return bResult;
}


// Xbox 0x000F9730
void CSWGuiInGameInventory::OnControlEntered(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        OBJECT_ID oidItem = static_cast<CSWGuiInGameItemEntry*>(pControl)->m_oidItem;
        if (oidItem != OBJECT_INVALID)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
            CExoString sDescription = pItem->GetPropertyDescription();
            int nTokenStart = sDescription.Find('<');
            int nBraceStart = sDescription.Find('{');
            if (nTokenStart != -1 || nBraceStart != -1)
            {
                g_pSWTlkTable->ParseStr(sDescription,
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                    0, 1);
            }
            m_lblDescription.m_cText.m_cParams.SetText(sDescription);
            m_bSelectedUsable = pControl->m_nIndex;
            if (pItem->m_bNewItem)
                m_aNewItems.AddUnique(oidItem);
        }
        else
        {
            m_bSelectedUsable = 0;
            m_lblDescription.m_cText.m_cParams.SetText("Error: Invalid item");
        }
        m_lbxDescription.ClearItems();
        CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
        if (m_lblDescription.m_cText.m_cParams.m_sText.GetLength() > 0)
            cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
        else
            cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
        m_lblDescription.SetExtent(cExtent);
        if (m_bSelectedUsable)
        {
            if (g_pAppManager->m_pServerExoApp->GetPlayerCreature()->m_nUseItemTimer == 0)
                m_lblUseItem.m_cText.m_cParams.SetColor(m_vItemTextColor);
            else
                m_lblUseItem.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        }
        else
        {
            m_lblUseItem.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        }
        CSWGuiControl* pDescription = &m_lblDescription;
        m_lbxDescription.AddControls(&pDescription, 1, 0, 0, 0);
        m_lbxDescription.SetSelectedControl(&m_lblDescription, FALSE);
        m_lblRanalog.SetShown(m_lbxDescription.IsOversized());
    }
}

// Xbox 0x000F8DE0
void CSWGuiInGameInventory::OnControlExited(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CSWGuiInGameItemEntry* pEntry = static_cast<CSWGuiInGameItemEntry*>(pControl);
        CSWSItem* pItem =
            g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(pEntry->m_oidItem);
        if (pItem != NULL && pItem->m_bNewItem)
        {
            pItem->m_bNewItem = 0;
            pEntry->m_bUnavailable = 0;
            if (m_nPreviousSelectedItem >= 0 && m_nPreviousSelectedItem < m_lItems.num)
            {
                m_lItems[m_nPreviousSelectedItem].m_bNewItem = 0;
            }
            pEntry->UpdateItem();
        }
    }
}

void CSWGuiInGameInventory::OnControlSelected(CSWGuiControl* pControl)  // Xbox 0x000F8E60
{
    if (pControl->m_bSelected != 0)
    {
        OBJECT_ID oidItem =
            static_cast<CSWGuiInGameItemEntry*>(pControl)->m_oidItem;
        if (oidItem != OBJECT_INVALID)
        {
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CSWSCreature* pCreature = pServer->GetPlayerCreature();
            if (pCreature->m_bCombatState &&
                pCreature->GetItemUseState() == 1 &&
                pCreature->m_nUseItemTimer != 0)
            {
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                CGuiInGame* pGui = pClient->GetInGameGui();
                CSWGuiMessageBox* pMessageBox = pGui->m_pMessageBox;
                pMessageBox->SetAllowCancel(FALSE);
                pMessageBox->SetMessage(STRREF_ITEM_USED_THIS_ROUND);
                pMessageBox->SetCallback(NULL, 0, NULL);
                m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            }
            else
            {
                pCreature->SetSpellTarget(pCreature->GetId());
                pCreature->m_bLastSpellCast = FALSE;
                pCreature->InstantUseItem(oidItem);
                CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
                if (pItem != NULL && !pItem->m_bDeleting)
                {
                    static_cast<CSWGuiInGameItemEntry*>(pControl)->UpdateItem();
                }
                else
                {
                    m_lItems.DelIndex(m_nSelectedItem);
                    int nSelected = m_nSelectedItem;
                    int nTop = m_nTopItem;
                    if (m_nSelectedItem == m_lItems.num)
                    {
                        nSelected = m_nSelectedItem - 1 < 0 ? 0 : m_nSelectedItem - 1;
                        nTop = nSelected - (NUM_ITEM_ROWS - 1) < 0 ? 0 : nSelected - (NUM_ITEM_ROWS - 1);
                    }
                    SetItemRows(nTop, nSelected);
                    if (m_lItems.num == 0)
                    {
                        m_lblUseItem.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
                        SetActiveControl(NULL, FALSE);
                        m_lblDescription.m_cText.m_cParams.SetText("");
                    }
                }
            }
        }
    }
}

void CSWGuiInGameInventory::PopulateItemListBox()
{
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    CItemRepository* pRepository = pServerCreature->GetItemRepository(TRUE);
    m_lblCreditsValue.m_cText.m_cParams.SetText(
        CExoString(pServerCreature->GetGold()));

    CExoString sName;
    CExoArrayList<CExoString> lNames;
    ItemListEntry cEntry;
    m_lItems.num = 0;
    for (unsigned long nSlot = 0; nSlot < 20; nSlot++)
    {
        unsigned long nInventorySlot = 1 << nSlot;
        if (nInventorySlot == INVENTORY_SLOT_CREATUREWEAPON1 ||
            nInventorySlot == INVENTORY_SLOT_CREATUREWEAPON2 ||
            nInventorySlot == INVENTORY_SLOT_CREATUREWEAPON3 ||
            nInventorySlot == INVENTORY_SLOT_CREATUREARMOUR)
        {
            continue;
        }
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        CSWCItem* pClientItem = pClient->GetItemByGameObjectID(
            pCreature->GetEquippedItemID(nInventorySlot));
        if (pClientItem != NULL)
        {
            CSWSItem* pItem = pClientItem->GetServerItem();
            BOOL bSquadItem = nInventorySlot == INVENTORY_SLOT_RIGHTRING ||
                nInventorySlot == INVENTORY_SLOT_NECK ||
                nInventorySlot == INVENTORY_SLOT_ARMS;
            if (pItem != NULL && !pItem->m_bDeleting &&
                CheckFilter(pItem, pServerCreature, bSquadItem))
            {
                CreateItemEntry(pCreature, pItem, &cEntry, bSquadItem, TRUE);
                pItem->m_sLocalizedName.GetString(
                    g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sName, 0);
                if (sName.Find('<') != -1 || sName.Find('{') != -1)
                {
                    g_pSWTlkTable->ParseStr(sName, pCreature, 1, 1);
                }
                int nIndex;
                for (nIndex = 0; nIndex < m_lItems.num; nIndex++)
                {
                    if (sName < lNames[nIndex])
                    {
                        m_lItems.Insert(cEntry, nIndex);
                        lNames.Insert(sName, nIndex);
                        break;
                    }
                }
                if (nIndex == m_lItems.num)
                {
                    m_lItems.Add(cEntry);
                    lNames.Add(sName);
                }
            }
        }
    }
    for (unsigned long i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->m_bDeleting &&
            CheckFilter(pItem, pServerCreature, 0))
        {
            CreateItemEntry(pCreature, pItem, &cEntry, FALSE, FALSE);
            m_lItems.Add(cEntry);
        }
    }

    SetItemRows(0, 0);
    if (m_lItems.num == 0)
    {
        m_lblUseItem.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        SetActiveControl(NULL, FALSE);
        CExoString sEmpty("");
        m_lblDescription.m_cText.m_cParams.SetText(sEmpty);
    }
    m_bUpdateItems = 0;
}
#endif

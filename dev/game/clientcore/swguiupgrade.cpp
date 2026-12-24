#include "exobase.h"
#include "aurcamera.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "nwsitem.h"
#include "swguiupgrade.h"

#include "nwitem.h"
#include "nwsobject.h"
#include "nwsplayer.h"
#include "guiingame.h"
#include "gameobjectarray.h"
#include "twodimarray.h"
#include "partytables.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "exoresman.h"
#include "aurmodel.h"
#include "aurscene.h"
#include "nwscript.h"
#include "swmain.h"
#include "nwsstore.h"
#include "swguiingameequip.h"
#include "nwccreature.h"
#include "nwtlktable.h"
#include "nwskill.h"
#include "swparty.h"

#define SWGUIUPGRADE_DEBUG 0

#ifndef _XBOX
template <> int CExoArrayList<CSWSItem*>::IndexOf(CSWSItem* value) const  // PC 0x004DD4A0 GOG 0x004DCB80
{
    for (int i = 0; i < num; i++)
    {
        if (element[i] == value)
        {
            return i;
        }
    }
    return -1;
}
#endif

// Dead code: not in the PC executable
void CSWGuiUpgradeSelection::AutoUpgradeDone()
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->HideUpgradeScreen();
}

// PC 0x00723C20 GOG 0x00723930
void CSWGuiCreateItem::SetCreateTable(CExoString sTable)
{
    m_sCreateTable = sTable;
}
// PC 0x00723C70 GOG 0x00723980 Xbox 0x0010CD10
inline BOOL CSWGuiUpgradeItemSelect::GetUpgradeItemEquipped()
{
    if (m_pUpgradeItem != NULL)
    {
        return m_pUpgradeItem->m_bShowItemSuffix;
    }
    return FALSE;
}
// PC 0x007327B0 GOG 0x007324C0
#ifdef _XBOX
// Xbox 0x0011BC40
void CSWGuiCreateMedicalItem::OnControlXButton()
#else
void CSWGuiCreateMedicalItem::OnControlXButton(CSWGuiControl* pControl)
#endif
{
    m_bAlternateList = !m_bAlternateList;
    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    if (m_lbxShopItems.m_bVisible)
        ShowSellGUI();
    else
        ShowBuyGUI();
}
// PC 0x00728E70 GOG 0x00728B80 Xbox 0x0010F510
void CSWGuiSwoopUpgrade::CancelPanel()
{
    CSWSItem* pItem;
    CItemRepository* pPartyItems;
    int i;

    pPartyItems = g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems();
    for (i = 0; i < m_aItemsAdded.num; i++)
    {
        pItem = m_aItemsAdded[i];
        for (int j = 0; j < NUM_SWOOP_SLOTS; j++)
        {
            if (pItem == m_apItemEntries[j])
            {
                m_apItemEntries[j] = NULL;
                break;
            }
        }
        pPartyItems->AddItem(&pItem, TRUE, FALSE, FALSE);
    }
    for (i = 0; i < m_aItemsTaken.num; i++)
    {
        pItem = m_aItemsTaken[i];
        if (pItem->m_nStackSize > 1)
        {
            pItem->m_nStackSize--;
        }
        else
        {
            pPartyItems->RemoveItem(pItem);
            delete pItem;
        }
    }
}
// PC 0x00733EB0 GOG 0x00733BC0 Xbox 0x0011BD10
CSWGuiUpgradeSelection::CSWGuiUpgradeSelection(CSWGuiManager* pManager, OBJECT_ID oidCharacter)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("upgradesel_x");
#else
    StartLoadFromLayout("upgradesel_p");
#endif
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblTitle2, "LBL_TITLE2", TRUE);
    InitControl(m_aTypeButtons[0], "BTN_ALL", TRUE);
    InitControl(m_aTypeButtons[1], "BTN_LIGHTSABER", TRUE);
    InitControl(m_aTypeButtons[2], "BTN_RANGED", TRUE);
    InitControl(m_aTypeButtons[3], "BTN_MELEE", TRUE);
    InitControl(m_aTypeButtons[4], "BTN_ARMOR", TRUE);
    InitControl(m_lbUpgradelist, "LB_UPGRADELIST", TRUE);
    InitControl(m_lbDescription, "LB_DESCRIPTION", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblUpgradeItems, "LBL_UPGRADEITEMS", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblCreateItem, "LBL_CREATE_ITEM", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    StopLoadFromLayout();
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent,
                                (CSWGuiLabel*)m_lbDescription.m_pProtoItem);
#else
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnUpgradeitems, "BTN_UPGRADEITEMS", TRUE);
    InitControl(m_btnCreateitems, "BTN_CREATEITEMS", TRUE);
    StopLoadFromLayout();
    m_lbUpgradelist.SetSelectOnLeftClick(TRUE);
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent,
                                (CSWGuiLabel*)m_lbDescription.m_pProtoItem, 1.0f);
#endif

    m_oidCharacter = oidCharacter;
    m_oidItem = OBJECT_INVALID;
    m_pItemSelect = new CSWGuiUpgradeItemSelect(pManager);
    m_pItemSelect->m_pSelectionPanel = this;
    m_pCreateItems = new CSWGuiCreateItem(pManager, oidCharacter);
    m_pCreateItems->m_pUpgradeSelection = this;
    for (int i = 0; i < 5; i++)
    {
        m_aTypeButtons[i].m_nIndex = i;
#ifndef _XBOX
        m_aTypeButtons[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                   (CSWGuiHandler)&CSWGuiUpgradeSelection::OnFilterPicked);
        m_aTypeButtons[i].SetFocusable(FALSE);
#endif
    }
#ifndef _XBOX
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    m_btnUpgradeitems.SetFocusable(FALSE);
    m_btnUpgradeitems.AddEvent(GUIEVENT_A_BUTTON, this,
                               (CSWGuiHandler)&CSWGuiUpgradeSelection::OnItemSelected);
    m_btnCreateitems.SetFocusable(FALSE);
    m_btnCreateitems.AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiUpgradeSelection::OnCreateItem);
    m_pSelectedType = NULL;
#endif
    m_nFilter = 0;
    UpdateFilterButtons();
    m_bDisableItemCreation = FALSE;
    m_bDisableUpgrade = FALSE;
}
// PC 0x00723C90 GOG 0x007239A0 Xbox 0x0010CD30
OBJECT_ID CSWGuiUpgradeItemSelect::GetUpgradeItemId()
{
    if (m_pUpgradeItem != NULL)
    {
        return m_pUpgradeItem->m_nItemId;
    }
    return OBJECT_INVALID;
}
// PC 0x007327F0 GOG 0x00732500 Xbox 0x0011BC80
void CSWGuiCreateMedicalItem::InitializeStoreType()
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
            ShowBuyGUI();
            return;
        case CSWSStore::BuySellFlagSell:
            m_lblX.SetVisible(FALSE);
            m_lblExamine.SetVisible(FALSE);
            ShowSellGUI();
            return;
        case CSWSStore::BuySellFlagBoth:
            m_lblX.SetVisible(TRUE);
            m_lblExamine.SetVisible(TRUE);
            ShowBuyGUI();
            return;
        }
    }
}
// PC 0x00723CB0 GOG 0x007239C0 Xbox 0x0010CD50
unsigned long CSWGuiUpgradeItemSelect::GetUpgradeItemProperty()
{
    if (m_pUpgradeItem != NULL)
    {
        return m_pUpgradeItem->m_nItemProperty;
    }
    return 0;
}
// PC 0x00723CD0 GOG 0x007239E0 Xbox 0x0010CD70
void CSWSItem::ClearUpgradeActive(unsigned char nUpgradeType)
{
    m_nUpgrades &= ~(UPGRADE_PROPERTY_MASK << nUpgradeType);
}
// PC 0x00723CF0 GOG 0x00723A00
void CSWGuiUpgradeSelection::HandleInputEvent(int nEvent, int nState)
{
    CGuiInGame* pInGame;

#ifdef _XBOX
    if (nState != 0)
    {
        if (nEvent == GUIEVENT_B_BUTTON || nEvent == GUIEVENT_BACK_BUTTON)
        {
            if (!m_bDisableUpgrade)
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
            pInGame->HideUpgradeScreen();
        }
        else if (nEvent == GUIEVENT_X_BUTTON)
        {
            if (!m_bDisableItemCreation)
                OnCreateItem();
        }
        else if (nEvent == GUIEVENT_Y_BUTTON)
        {
            NextFilter();
        }
        else if (nEvent == GUIEVENT_A_BUTTON)
        {
            if (m_lbUpgradelist.m_lItems.num > 0 && m_lbUpgradelist.GetSelectedControl() != NULL)
                OnItemSelected(m_lbUpgradelist.GetSelectedControl());
        }
        else if (nEvent == GUIEVENT_RIGHT_STICK_UP)
        {
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
        }
        else if (nEvent == GUIEVENT_RIGHT_STICK_DOWN)
        {
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
        }
    }
#else
    if (nState != 0 && (nEvent == GUIEVENT_B_BUTTON || nEvent == GUIEVENT_BACK_BUTTON))
    {
        if (!m_bDisableUpgrade)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
        pInGame->HideUpgradeScreen();
    }
#endif
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x00731BF0 GOG 0x00731900 Xbox 0x0011ADB0
void CSWGuiCreateMedicalItem::ShowBuyGUI()
{
    CSWGuiListBox* pActiveList;

    m_bBuyMode = TRUE;
    pActiveList = &m_lbxShopItems;
    m_lbxInventoryItems.SetVisible(FALSE);
    pActiveList->SetVisible(TRUE);
    m_lblRelatedSkill.SetVisible(TRUE);
    m_lblCost.m_cText.m_cParams.SetStrRef(48434);
    m_lblTitle.m_cText.m_cParams.SetStrRef(111574);
    m_lbxDescription.SetVisible(TRUE);
    m_lbxDescriptionInv.SetVisible(FALSE);
#ifdef _XBOX
    for (int i = 0; i < 4; i++)
        m_alblCreateFilters[i].SetVisible(TRUE);
    m_alblBars[4].SetVisible(TRUE);
    m_alblBars[5].SetVisible(TRUE);
    m_lblY.SetVisible(TRUE);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48379);
    m_lblExamine.m_cText.m_cParams.SetStrRef(48373);
#else
    m_btnAccept.m_cText.m_cParams.SetStrRef(48379);
    m_btnExamine.m_cText.m_cParams.SetStrRef(48373);
    for (int i = 0; i < 4; i++)
        m_abtnCreateFilters[i].SetVisible(TRUE);
    m_alblBars[1].SetVisible(TRUE);
    m_alblBars[2].SetVisible(TRUE);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48379);
    m_btnExamine.m_cText.m_cParams.SetStrRef(48373);
#endif
    m_lblCost.m_cText.m_cParams.SetStrRef(48434);
    SetActiveControl(pActiveList, FALSE);
    PopulateStoreItemListBox();
}
// PC 0x00728F70 GOG 0x00728C80 Xbox 0x00115710
void CSWGuiUpgradeSelection::GetPlayerItems(CSWSCreature* pCreature,
                                            CExoArrayList<CSWGuiControl*>& aItems,
                                            C2DA* pTable)
{
    int nWidth = m_lbUpgradelist.m_cItemExtent.m_nWidth -
                 2 * m_lbUpgradelist.m_nPadding;
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbUpgradelist.m_pProtoItem;

    for (int i = 0; i < CSWInventory::TOTAL_SLOT_COUNT; i++)
    {
        unsigned long nSlot = 1 << i;
        if (nSlot == 0x4000 || nSlot == 0x8000 || nSlot == 0x10000 || nSlot == 0x20000)
        {
            continue;
        }
        CSWSItem* pItem = pCreature->m_pInventory->GetItemInSlot(nSlot);
        if (pItem != NULL)
        {
            int nType = pItem->GetUpgradableType(pTable);
            if (nType > 0 && (m_nFilter == 0 || nType == m_nFilter))
            {
                CSWUpgradeItemEntry* pEntry = new CSWUpgradeItemEntry;
                pEntry->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, nWidth, FALSE);
                pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                 (CSWGuiHandler)&CSWGuiUpgradeSelection::OnItemEntered);
                pEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                 (CSWGuiHandler)&CSWGuiUpgradeSelection::OnItemSelected);
                pEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                                 (CSWGuiHandler)&CSWGuiUpgradeSelection::OnItemSelected);
                pEntry->SetItem(pItem->GetId(), TRUE, pCreature->m_nId, nSlot);
                aItems.Add(pEntry);
            }
        }
    }
}
// PC 0x00723D50 GOG 0x00723A60 Xbox 0x0010CDB0
#ifdef _XBOX
void CSWGuiUpgradeSelection::OnCreateItem()
#else
void CSWGuiUpgradeSelection::OnCreateItem(CSWGuiControl* pControl)
#endif
{
    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    m_pManager->AddPanel(m_pCreateItems, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
}
// PC 0x00731CF0 GOG 0x00731A00 Xbox 0x0011AFF0
CSWGuiUpgradeItemSelect::CSWGuiUpgradeItemSelect(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{

#ifdef _XBOX
    StartLoadFromLayout("upgradeitems_x");
#else
    {
        CResRef cLayout("upgradeitems_p");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
    InitControl(m_lbDescription, "LB_DESCRIPTION", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblUpgradeitem, "LBL_UPGRADEITEM", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblCreateItem, "LBL_CREATE_ITEM", TRUE);
#else
    InitControl(m_btnUpgradeitem, "BTN_UPGRADEITEM", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
#endif
    StopLoadFromLayout();
#ifndef _XBOX
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDescription.m_pProtoItem, 1.0f);
#else
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDescription.m_pProtoItem);
#endif
    m_pUpgradePanel = new CSWGuiUpgrade(pManager);
    m_pUpgradePanel->m_pItemSelect = this;
#ifndef _XBOX
    m_btnUpgradeitem.SetFocusable(FALSE);
    m_btnUpgradeitem.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnUpgradableSelected);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    m_lbItems.SetSelectOnLeftClick(TRUE);
#endif
    m_nUpgradeType = 0;
    m_pPresetItem = NULL;
    m_bExitAfterUpgrade = FALSE;
#ifndef _XBOX
    SetActiveControl(&m_lbItems, FALSE);
#endif
    m_bDualWield = 0;
    m_bSecondWeaponSet = 0;
    m_oidOtherWeapon = OBJECT_INVALID;
}
// PC 0x00723D80 GOG 0x00723A90
void CSWGuiUpgradeSelection::UpdateFilterButtons()
{
    for (int i = 0; i < 5; i++)
    {
#ifdef _XBOX
        if (i == m_nFilter)
        {
            m_aTypeButtons[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_aTypeButtons[i].m_cText.m_cParams.m_bPulsing = 1;
        }
        else
        {
            m_aTypeButtons[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_UPGRADE_TEXT);
            m_aTypeButtons[i].m_cText.m_cParams.m_bPulsing = 0;
        }
#else
        if (i == m_nFilter)
        {
            m_aTypeButtons[i].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        }
        else
        {
            m_aTypeButtons[i].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_UPGRADE_TEXT);
        }
#endif
    }
}
// PC 0x00723DC0 GOG 0x00723AD0 Xbox 0x0010F910
void CSWGuiUpgradeSelection::SetDescription(CExoString sDescription)
{
    CSWGuiListBox* pListBox;
    int nHeight;
    CSWGuiControl* pControl;

    m_lblDescription.m_cText.m_cParams.SetText(sDescription);
    pListBox = &m_lbDescription;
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
    pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, FALSE, TRUE, FALSE);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x00729120 GOG 0x00728E30 Xbox 0x00112480
void CSWGuiUpgradeItemSelect::BuildItemList(CSWSCreature* pCreature,
                                           CExoArrayList<CSWGuiControl*>& aItems,
                                           C2DA* pTable)
{
    int nWidth = m_lbItems.m_cItemExtent.m_nWidth -
                 2 * m_lbItems.m_nPadding;
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;

    for (int i = 0; i < CSWInventory::TOTAL_SLOT_COUNT; i++)
    {
        unsigned long nSlot = 1 << i;
        CSWSItem* pItem = pCreature->m_pInventory->GetItemInSlot(nSlot);
        if (pItem != NULL && pItem->GetUpgradableType(pTable) == m_nUpgradeType)
        {
            CSWUpgradeItemEntry* pEntry = new CSWUpgradeItemEntry;
            pEntry->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, nWidth, FALSE);
            pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnControlEntered);
            pEntry->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnUpgradableSelected);
            pEntry->AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnUpgradableSelected);
            pEntry->SetItem(pItem->GetId(), TRUE, pCreature->m_nId, nSlot);
            aItems.Add(pEntry);
        }
    }
}
// PC 0x00723EC0 GOG 0x00723BD0 Xbox 0x0010CE30
void CSWGuiUpgradeSelection::OnItemSelected(CSWGuiControl* pControl)
{
#ifndef _XBOX
    if (pControl == &m_btnUpgradeitems)
    {
        pControl = m_lbUpgradelist.GetSelectedControl();
    }
#endif
    if (pControl != NULL)
    {
        C2DA* pTable = new C2DA("upgrade", FALSE);
        pTable->Load2DArray();
        CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)pControl;
        if (pEntry->m_oidItem != OBJECT_INVALID)
        {
#ifdef _XBOX
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEntry->m_oidItem);
#else
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEntry->m_oidItem);
#endif
            if (pItem != NULL)
            {
                int nType = pItem->GetUpgradableType(pTable);
                m_pItemSelect->m_nUpgradeType = nType;
                m_pItemSelect->m_pPresetItem = pItem;
                m_pItemSelect->m_bExitAfterUpgrade = FALSE;
                m_pManager->AddPanel(m_pItemSelect, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            }
        }
    }
}
#ifdef _XBOX
static inline CAurScene* GetAurScene(CSWGuiScene* pGuiScene)
{
    return pGuiScene->m_pScene;
}
#else
#define GetAurScene(pGuiScene) ((pGuiScene)->m_pScene)
#endif
CSWGuiUpgrade::CSWGuiUpgrade(CSWGuiManager* pManager)  // PC 0x00730C60 GOG 0x00730970 Xbox 0x00119B00
    : CSWGuiPanel(pManager)
{

    CExoString sControl;
    m_pUpgradeTable = new C2DA("upgrade", FALSE);
    m_pCrystalTable = new C2DA("upcrystals", FALSE);
    m_pUpgradeTable->Load2DArray();
    m_pCrystalTable->Load2DArray();
#ifdef _XBOX
    StartLoadFromLayout("upgrade_x");
#else
    {
        CResRef cLayout("upgrade_p");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_cTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblTitle2, "LBL_TITLE2", TRUE);
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
    InitControl(m_lbDesc, "LB_DESC", TRUE);
    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;

    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
#ifndef _XBOX
    InitControl(m_cDescriptionBackground, "LBL_DESCBG", TRUE);
    InitControl(m_cLightsaberDescriptionBackground, "LBL_DESCBG_LS", TRUE);
#endif
    InitControl(m_3dModel, "3D_MODEL", TRUE);
    InitControl(m_3dModelLs, "3D_MODEL_LS", TRUE);
    InitControl(m_cSlotName, "LBL_SLOTNAME", TRUE);
    InitControl(m_cProperty, "LBL_PROPERTY", TRUE);
#ifndef _XBOX
    InitControl(m_cAssemble, "BTN_ASSEMBLE", TRUE);
#endif
    InitControl(m_btnOk, "BTN_OK", TRUE);
#ifndef _XBOX
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    m_cAssemble.m_nClickSound = CSWGuiManager::GUISOUND_UPGRADE;
    m_cAssemble.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnAssemble);
    m_cAssemble.AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnAssemble);
    m_cAssemble.SetFocusable(FALSE);
    m_btnOk.SetFocusable(FALSE);
    m_btnOk.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnUpgradeSelected);
#else
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblAAction, "LBL_A_ACTION", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_lblXAssemble, "LBL_X_ASSEMBLE", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
#endif
    int i;
    for (i = 0; i < 3; i++)
    {
        sControl.Format("LBL_UPGRADE3%d", i + 1);
        InitControl(m_aUpgradeLabels3[i], sControl, TRUE);
        sControl.Format("BTN_UPGRADE3%d", i + 1);
        InitControl(m_aUpgradeButtons3[i], sControl, TRUE);
        m_aUpgradeButtons3[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                      (CSWGuiHandler)&CSWGuiUpgrade::OnSlotSelected);
        m_aUpgradeButtons3[i].AddEvent(GUIEVENT_START_BUTTON, this,
                                      (CSWGuiHandler)&CSWGuiUpgrade::OnSlotSelected);
        m_aUpgradeButtons3[i].AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                      (CSWGuiHandler)&CSWGuiUpgrade::OnEnterSlot);
        m_aUpgradeButtons3[i].m_nIndex = i;
        m_aUpgradeButtons3[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    for (i = 0; i < 6; i++)
    {
        sControl.Format("LBL_UPGRADE3%d_LS", i + 1);
        InitControl(m_aUpgradeLabels3Ls[i], sControl, TRUE);
        sControl.Format("BTN_UPGRADE3%d_LS", i + 1);
        InitControl(m_aUpgradeButtons3Ls[i], sControl, TRUE);
        m_aUpgradeButtons3Ls[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                        (CSWGuiHandler)&CSWGuiUpgrade::OnSlotSelected);
        m_aUpgradeButtons3Ls[i].AddEvent(GUIEVENT_START_BUTTON, this,
                                        (CSWGuiHandler)&CSWGuiUpgrade::OnSlotSelected);
        m_aUpgradeButtons3Ls[i].AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                        (CSWGuiHandler)&CSWGuiUpgrade::OnEnterSlot);
        m_aUpgradeButtons3Ls[i].m_nIndex = i;
        m_aUpgradeButtons3Ls[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    StopLoadFromLayout();
#ifndef _XBOX
    m_lbItems.SetSelectOnLeftClick(TRUE);
#endif
    m_cSlotName.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_UPGRADE_BORDER;
    m_cProperty.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_UPGRADE_BORDER;
    m_lbItems.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_UPGRADE_BORDER;
#ifndef _XBOX
    m_cDescription.Initialize(m_lbDesc.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDesc.m_pProtoItem, 1.0f);
#else
    m_cDescription.Initialize(m_lbDesc.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDesc.m_pProtoItem);
#endif
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;
    pProto->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    pProto->m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    m_nItemListMode = 0;
    m_pSelectedItem = NULL;
    m_pSelectedItemCopy = NULL;
    m_bItemListShown = 0;
    for (int j = 0; j < NUM_UPGRADE_SLOTS; j++)
        m_apItemEntries[j] = 0;
    if (g_bDo3DGUIs)
    {
        CSWGuiScene* pScene = &m_3dModel.m_cScene;
        GetAurScene(pScene)->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        pScene->AddModel("upgitem_light", -1);
        pScene = &m_3dModelLs.m_cScene;
        GetAurScene(pScene)->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        pScene->AddModel("upgitem_light", -1);
    }
#ifndef _XBOX
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
#endif
}
// PC 0x007292B0 GOG 0x00728FC0 Xbox 0x00112E70
void CSWGuiUpgrade::OnUpgradeSelected(CSWGuiControl* pControl)
{
    if (!pControl->m_bSelected)
        return;
    if (pControl->GetEvent() == GUIEVENT_START_BUTTON)
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    CSWUpgradeItemEntry* pEntry;
    if (pControl == &m_btnOk)
        pEntry = (CSWUpgradeItemEntry*)m_lbItems.GetSelectedControl();
    else
        pEntry = (CSWUpgradeItemEntry*)pControl;
    if (pEntry == NULL)
        return;
    if (pEntry->m_bDisabled)
        return;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CItemRepository* pRepository = pServer->GetPartyTable()->GetPartyItems();
    int nSlot = m_pItemListControl->m_nIndex;
    if (nSlot == UPGRADE_SLOT_COLOR_CRYSTAL && m_nItemListMode == ITEMLIST_LIGHTSABER)
    {
        int nUpgradeIndex = pEntry->m_nUpgradeIndex;
        if (nUpgradeIndex == -1)
            goto Exit;
        CExoString sTemplate;
        CExoString sColumn;
        switch (m_pSelectedItem->GetBaseItem()->m_nItemType)
        {
        case CSWBaseItem::ITEM_TYPE_POWERED_HAND_39:
            sColumn = "DoubleMdlVar";
            break;
        case CSWBaseItem::ITEM_TYPE_POWERED_HAND_40:
            sColumn = "ShortMdlVar";
            break;
        case CSWBaseItem::ITEM_TYPE_POWERED_HAND_41:
            sColumn = "LongMdlVar";
            break;
        }
        int nCrystalRow = pEntry->m_nUpgradeIndex;
        m_pCrystalTable->GetCExoStringEntry(nCrystalRow, sColumn, &sTemplate);
        CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
#ifndef _XBOX
        {
            CResRef resTemplate(sTemplate);
            pItem->LoadFromTemplate(resTemplate);
        }
#else
        pItem->LoadFromTemplate(sTemplate);
#endif
        pItem->SetPossessor(pServer->GetPlayerCreatureId(), FALSE, FALSE, OBJECT_INVALID);
        pItem->SetIdentified(TRUE);
        int nUpgrades = m_pSelectedItem->m_nUpgrades;
        pItem->m_nUpgrades = nUpgrades;
        for (int i = 0; i < NUM_UPGRADE_SLOTS; i++)
        {
            if (i != UPGRADE_SLOT_COLOR_CRYSTAL)
            {
                pItem->AddUpgrade(m_apItemEntries[i], i);
                pItem->m_anUpgradeSlot[i] = m_pSelectedItem->m_anUpgradeSlot[i];
            }
        }
        BOOL bStolen = m_pSelectedItem->m_bStolen;
        pItem->m_bStolen = bStolen;
        delete m_pSelectedItem;
        m_pSelectedItem = pItem;
        Update3DView();
    }
    else
    {
        int nUpgradeIndex = pEntry->m_nUpgradeIndex;
        if (nUpgradeIndex == -1 &&
            pEntry->m_oidItem != OBJECT_INVALID)
            goto Exit;
    }

    CSWSItem*& pOldItem = m_apItemEntries[nSlot];
    if (pOldItem != NULL)
    {
        pOldItem->SetPossessor(pServer->GetPlayerCreatureId(),
                                            FALSE, FALSE, OBJECT_INVALID);
        int nIndex = m_aItemsAdded.IndexOf(pOldItem);
        if (nIndex != -1)
        {
            m_aItemsAdded.DelIndex(nIndex);
            pRepository->AddItem(&pOldItem, TRUE, FALSE, FALSE);
        }
        else
        {
            pRepository->AddItem(&pOldItem, TRUE, FALSE, FALSE);
            m_aItemsTaken.Add(pOldItem);
        }
        if (nSlot != UPGRADE_SLOT_COLOR_CRYSTAL || m_nItemListMode != ITEMLIST_LIGHTSABER)
        {
            m_pSelectedItem->RemoveUpgrade(pOldItem, nSlot);
            CSWSItem* pSelected = m_pSelectedItem;
            pSelected->m_anUpgradeSlot[nSlot] = -1;
            CSWSItem* pOld = pOldItem;
            pOld->m_anUpgradeSlot[nSlot] = -1;
        }
        pOldItem = NULL;
    }
    OBJECT_ID oidItem = pEntry->m_oidItem;
    CSWSItem* pItem = pServer->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        int nIndex = m_aItemsTaken.IndexOf(pItem);
        if (nIndex != -1)
        {
            m_aItemsTaken.DelIndex(nIndex);
            if (pItem->m_nStackSize > 1)
                pItem = pItem->SplitItem(1);
            else
                pRepository->RemoveItem(pItem);
        }
        else
        {
            if (pItem->m_nStackSize > 1)
                pItem = pItem->SplitItem(1);
            else
                pRepository->RemoveItem(pItem);
            m_aItemsAdded.Add(pItem);
        }
        int nRows = m_pUpgradeTable->GetNumRows();
        int nUpgradeRow = 0;
        for (int nRow = 0; nRow < nRows; nRow++)
        {
            CExoString sTemplate;
            m_pUpgradeTable->GetCExoStringEntry(nRow, "Template", &sTemplate);
            if (strcmpi(pItem->m_sTag.CStr(), sTemplate.CStr()) == 0)
            {
                nUpgradeRow = nRow;
                break;
            }
        }
        m_apItemEntries[nSlot] = pItem;
        if (nSlot != UPGRADE_SLOT_COLOR_CRYSTAL || m_nItemListMode != ITEMLIST_LIGHTSABER)
        {
            m_anUpgradeProperties[nSlot] = pEntry->m_nUpgradeIndex;
            m_pSelectedItem->AddUpgrade(pItem, nSlot);
            m_pSelectedItem->m_anUpgradeSlot[nSlot] = nUpgradeRow;
        }
    }
Exit:
    CloseItems();
}

// PC 0x00723FD0 GOG 0x00723CE0 Xbox 0x0010FC50
void CSWGuiUpgradeItemSelect::SetDescription(const CExoString& sDescription)
{
    CSWGuiListBox* pListBox;
    CSWGuiControl* pControl;

    m_lblDescription.m_cText.m_cParams.SetText(sDescription);
    pListBox = &m_lbDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sDescription.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
#ifdef _XBOX
    m_lblRanalog.SetVisible(pListBox->IsOversized());
#endif
}
// PC 0x00724090 GOG 0x00723DA0 Xbox 0x0010CEF0
void CSWGuiUpgradeItemSelect::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            SetToBeRemoved(FALSE);
            m_pManager->PopModalPanel();
            break;

        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x007297E0 GOG 0x007294F0 Xbox 0x00113340
CSWUpgradeItemEntry* CSWGuiUpgrade::CreateItemEntry(OBJECT_ID oidItem, int nUpgradeIndex,
                                                    BOOL bDisabled)
{
    int nWidth = m_lbItems.m_cItemExtent.m_nWidth -
                 2 * m_lbItems.m_nPadding;
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;
    CSWUpgradeItemEntry* pEntry = new CSWUpgradeItemEntry;

    pEntry->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, nWidth, bDisabled);
    pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiUpgrade::OnControlEntered);
    pEntry->m_bDisabled = bDisabled;
    if (!bDisabled)
    {
        pEntry->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnUpgradeSelected);
        pEntry->AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnUpgradeSelected);
    }
    else
    {
        pEntry->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_DARK_TAN;
        pEntry->m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_DARK_TAN);
#ifndef _XBOX
        pEntry->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnDisabledSelected);
        pEntry->AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnDisabledSelected);
#endif
    }
    pEntry->SetItem(oidItem, FALSE, OBJECT_INVALID, 0);
    pEntry->m_nUpgradeIndex = nUpgradeIndex;
    return pEntry;
}
// PC 0x00729930 GOG 0x00729640 Xbox 0x00110590
void CSWGuiUpgrade::InsertUpgrade(CSWSItem* pItem, int nSlot)
{
    if (pItem != NULL)
    {
        int nIndex = m_aItemsTaken.IndexOf(pItem);
        if (nIndex != -1)
        {
            m_aItemsTaken.DelIndex(nIndex);
            if (pItem->m_nStackSize > 1)
            {
                pItem = pItem->SplitItem(1);
            }
            else
            {
                g_pAppManager->GetServerExoApp()->GetPartyTable()
                    ->GetPartyItems()->RemoveItem(pItem);
            }
        }
        else
        {
            if (pItem->m_nStackSize > 1)
            {
                pItem = pItem->SplitItem(1);
            }
            else
            {
                g_pAppManager->GetServerExoApp()->GetPartyTable()
                    ->GetPartyItems()->RemoveItem(pItem);
            }
            m_aItemsAdded.Add(pItem);
        }
        m_apItemEntries[nSlot] = pItem;
    }
}
inline CSWUpgradeItemEntry* CopyItemEntry(CSWUpgradeItemEntry* pEntry)
{
    return new CSWUpgradeItemEntry(*pEntry);
}
// PC 0x00724150 GOG 0x00723E60 Xbox 0x0010CFB0
void CSWGuiUpgradeItemSelect::OnUpgradableSelected(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        }
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
#ifndef _XBOX
        if (pControl == &m_btnUpgradeitem)
        {
            m_pUpgradeItem = (CSWUpgradeItemEntry*)m_lbItems.GetSelectedControl();
            if (m_pUpgradeItem == NULL)
            {
                return;
            }
        }
        else
#endif
        {
            m_pUpgradeItem = (CSWUpgradeItemEntry*)pControl;
        }
        OBJECT_ID oidItem = m_pUpgradeItem->m_oidItem;
        CSWSItem* pItem = pServer->GetItemByGameObjectID(oidItem);
        m_bDualWield = 0;
        if (m_pUpgradeItem->m_bShowItemSuffix)
        {
            OBJECT_ID oidCreature = m_pUpgradeItem->m_nItemId;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
            if (m_pUpgradeItem->m_nItemProperty == INVENTORY_SLOT_RIGHTHAND ||
                m_pUpgradeItem->m_nItemProperty == INVENTORY_SLOT_LEFTHAND)
            {
                CSWSItem* pRightHand = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                CSWSItem* pLeftHand = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
                if (pLeftHand != NULL)
                {
                    if (pRightHand == pItem)
                    {
                        m_bDualWield = 1;
                        m_bLeftHandItem = 0;
                        m_oidOtherWeapon = pLeftHand->GetId();
                        pCreature->UnequipItem(pLeftHand);
                        pCreature->UnequipItem(pItem);
                    }
                    else if (pLeftHand == pItem)
                    {
                        m_bDualWield = 1;
                        m_bLeftHandItem = 1;
                        m_oidOtherWeapon = pRightHand->GetId();
                        pCreature->UnequipItem(pItem);
                        pCreature->UnequipItem(pRightHand);
                    }
                }
                else
                {
                    pCreature->UnequipItem(pItem);
                }
            }
            else
            {
                pCreature->UnequipItem(pItem);
            }
        }
        else if (pItem->m_nStackSize > 1)
        {
            pItem = pItem->SplitItem(1);
        }
        else
        {
            pServer->GetPartyTable()->GetPartyItems()->RemoveItem(pItem);
        }
        m_pUpgradePanel->m_nItemListMode = m_nUpgradeType;
        m_pUpgradePanel->m_pSelectedItem = pItem;
        m_pManager->AddPanel(m_pUpgradePanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
void CSWGuiUpgrade::ShowItems(BOOL bShow)  // PC 0x007242E0 GOG 0x00723FF0 Xbox 0x0010D120
{

    if (bShow)
    {
        m_3dModel.SetShown(FALSE);
        m_3dModelLs.SetShown(FALSE);
        m_cSlotName.SetShown(FALSE);
        m_cProperty.SetShown(FALSE);
#ifndef _XBOX
        m_cAssemble.SetShown(FALSE);
#endif
        m_btnOk.SetShown(TRUE);
        for (int i = 0; i < 3; i++)
        {
            m_aUpgradeButtons3[i].SetShown(FALSE);
            m_aUpgradeLabels3[i].SetShown(FALSE);
        }
        for (int i = 0; i < 6; i++)
        {
            m_aUpgradeButtons3Ls[i].SetShown(FALSE);
            m_aUpgradeLabels3Ls[i].SetShown(FALSE);
        }
        m_lbItems.SetShown(TRUE);
        return;
    }

    if (m_nItemListMode == ITEMLIST_LIGHTSABER)
    {
        m_3dModel.SetShown(FALSE);
        m_cSlotName.SetShown(TRUE);
        m_cProperty.SetShown(TRUE);
#ifndef _XBOX
        m_cDescriptionBackground.SetShown(FALSE);
#endif
        m_3dModelLs.SetShown(TRUE);
#ifndef _XBOX
        m_cAssemble.SetShown(TRUE);
#endif
        m_btnOk.SetShown(FALSE);
#ifndef _XBOX
        m_cLightsaberDescriptionBackground.SetShown(TRUE);
#endif
        for (int i = 0; i < 6; i++)
        {
            m_aUpgradeButtons3Ls[i].SetShown(TRUE);
            m_aUpgradeLabels3Ls[i].SetShown(TRUE);
        }
        for (int i = 0; i < 3; i++)
        {
            m_aUpgradeButtons3[i].SetShown(FALSE);
            m_aUpgradeLabels3[i].SetShown(FALSE);
        }
#ifdef _XBOX
        SetActiveControl(&m_aUpgradeButtons3Ls[0], FALSE);
#endif
    }
    else
    {
        BOOL bShowThreeSlots = FALSE;
        m_3dModel.SetShown(TRUE);
        m_cSlotName.SetShown(TRUE);
        m_cProperty.SetShown(TRUE);
#ifndef _XBOX
        m_cAssemble.SetShown(TRUE);
#endif
        m_btnOk.SetShown(FALSE);
#ifndef _XBOX
        m_cDescriptionBackground.SetShown(TRUE);
#endif
        m_lbDesc.SetShown(TRUE);
        m_3dModelLs.SetShown(FALSE);
#ifndef _XBOX
        m_cLightsaberDescriptionBackground.SetShown(FALSE);
#endif
        if (m_nItemListMode >= ITEMLIST_BLASTER && m_nItemListMode <= ITEMLIST_ARMOR)
            bShowThreeSlots = TRUE;
        for (int i = 0; i < 3; i++)
        {
            m_aUpgradeButtons3[i].SetShown(bShowThreeSlots);
            m_aUpgradeLabels3[i].SetShown(bShowThreeSlots);
        }
        for (int i = 0; i < 6; i++)
        {
            m_aUpgradeButtons3Ls[i].SetShown(FALSE);
            m_aUpgradeLabels3Ls[i].SetShown(FALSE);
        }
#ifdef _XBOX
        SetActiveControl(&m_aUpgradeButtons3[0], FALSE);
#endif
    }
    if (m_nItemListMode == ITEMLIST_ARMOR)
    {
        m_aUpgradeLabels3[2].SetShown(FALSE);
        m_aUpgradeButtons3[2].SetShown(FALSE);
        m_aUpgradeButtons3[0].SetMoveToControl(3, &m_aUpgradeButtons3[1]);
        m_aUpgradeButtons3[1].SetMoveToControl(1, &m_aUpgradeButtons3[0]);
    }
    else
    {
        m_aUpgradeButtons3[1].SetMoveToControl(1, &m_aUpgradeButtons3[2]);
        m_aUpgradeButtons3[0].SetMoveToControl(3, &m_aUpgradeButtons3[2]);
    }
    m_lbItems.SetShown(FALSE);
}
// PC 0x00729AE0 GOG 0x007297F0
void CSWGuiCreateItem::PopulateInventoryItemListBox()
{
    CItemRepository* pRepository;
    C2DA* pTable;

#ifdef _XBOX
    m_lItemSlots.RemoveAll();
#endif
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(m_nCreatureId);
    if (m_sCreateTable.IsEmpty())
    {
        pTable = g_pRules->Get2DArrays()->m_pChemicalCreate;
    }
    else
    {
        pTable = new C2DA("tutchemcreate", FALSE);
        pTable->Load2DArray();
    }
    if (pTable == NULL)
        return;

    if (pCreature != NULL)
        pRepository = pCreature->GetItemRepository(TRUE);
    CExoArrayList<CSWGuiControl*> lControls;
    int nEntryIndex = 0;
    CExoString sLabel;
    for (unsigned long i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        BOOL bComponent = FALSE;
        for (int nRow = 0; nRow < pTable->GetNumRows(); nRow++)
        {
            pTable->GetCExoStringEntry(nRow, "label", &sLabel);
            CExoString sTag;
            sTag = pItem->m_sTag.CStr();
            if (sTag == sLabel)
                bComponent = TRUE;
        }
        if (pItem != NULL && !pItem->m_bPlotObject && !bComponent &&
            CheckBreakdownFilter(pItem, pCreature, 0))
        {
#ifdef _XBOX
            CItemSlotData cSlot;
            cSlot.m_oidItem = pItem->GetId();
            cSlot.m_pfnHandler = (CSWGuiHandler)&CSWGuiCreateItem::OnControlInvAButton;
            m_lItemSlots.Add(cSlot);
#else
            CreateItemEntry(nEntryIndex, lControls, pItem->GetId(), TRUE, "");
#endif
        }
    }

#ifdef _XBOX
    if (!m_bBuyMode)
    {
        UpdateItemSlots(m_nTopItem, m_nSelectedItem);
        if (m_lItemSlots.num <= 0)
        {
            m_lblCostValue.m_cText.m_cParams.SetText("");
            m_lblStockValue.m_cText.m_cParams.SetText("");
            m_lblDescription.m_cText.m_cParams.SetText("");
        }
    }
#else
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
#endif
    if (!m_sCreateTable.IsEmpty())
    {
        pTable->Unload2DArray();
        delete pTable;
    }
    m_nSelectedEntry = 0;
}
#ifdef _XBOX

// Xbox 0x0010EA40
void CSWGuiCreateItem::UpdateItemSlots(int nTopItem, int nSelectedItem)
{
    if (nSelectedItem >= m_lItemSlots.num)
    {
        nSelectedItem = m_lItemSlots.num - 1;
        nTopItem = m_nSelectedItem - CREATEITEM_NUM_ITEM_SLOTS;
        nTopItem = nTopItem < 0 ? 0 : nTopItem;
    }
    if (nTopItem + CREATEITEM_NUM_ITEM_SLOTS - 1 >= m_lItemSlots.num)
    {
        nTopItem = m_lItemSlots.num - CREATEITEM_NUM_ITEM_SLOTS;
        nTopItem = nTopItem < 0 ? 0 : nTopItem;
    }
    int nShown = m_lItemSlots.num > CREATEITEM_NUM_ITEM_SLOTS ? CREATEITEM_NUM_ITEM_SLOTS : m_lItemSlots.num;
    m_nTopItem = nTopItem;
    m_nPreviousSelectedItem = m_nSelectedItem;
    m_nSelectedItem = nSelectedItem;
    SetActiveControl(NULL, FALSE);
    for (int i = 0; i < nShown; i++)
    {
        CItemSlotData cSlot = m_lItemSlots[nTopItem + i];
        m_aItemButtons[i].SetItem(cSlot.m_oidItem, 0, -1);
        m_aItemButtons[i].AddEvent(GUIEVENT_A_BUTTON, this, cSlot.m_pfnHandler);
        m_aItemButtons[i].SetVisible(TRUE);
    }
    for (int j = nShown; j < CREATEITEM_NUM_ITEM_SLOTS; j++)
    {
        m_aItemButtons[j].SetVisible(FALSE);
    }
    if (!m_bBuyMode && m_lItemSlots.num > 0)
    {
        SetActiveControl(&m_aItemButtons[nSelectedItem - nTopItem], TRUE);
    }
}
#endif
// PC 0x00729E20 GOG 0x00729B30
#ifdef _XBOX
// Xbox 0x00113840
void CSWGuiCreateItem::OnBreakdownFilterPicked()
{
    if (!m_bBuyMode)
    {
        int nFilter = m_nBreakdownFilter + 1;
        if (nFilter >= 5)
            nFilter = 0;
        m_nTopItem = 0;
        m_nSelectedItem = 0;
        m_nBreakdownFilter = nFilter;
        UpdateBreakdownFilters();
        PopulateInventoryItemListBox();
    }
}
#else
void CSWGuiCreateItem::OnBreakdownFilterPicked(CSWGuiControl* pControl)
{
    if (!m_bBuyMode && pControl != NULL)
    {
        m_nBreakdownFilter = pControl->m_nIndex;
        UpdateBreakdownFilters();
        PopulateInventoryItemListBox();
    }
}
#endif
// PC 0x00724610 GOG 0x00724320 Xbox 0x0010D450
void CSWGuiUpgrade::OnPanelRemoved()
{
    CSWSItem* pItem;
    int i;
    m_nItemListMode = 0;
    m_pSelectedItem = NULL;
    pItem = m_pSelectedItemCopy;
    if (pItem != NULL)
    {
        delete pItem;
        m_pSelectedItemCopy = NULL;
    }
    for (i = 0; i < NUM_UPGRADE_SLOTS; i++)
    {
        if (m_apItemEntries[i] != NULL)
        {
            delete m_apItemEntries[i];
            m_apItemEntries[i] = NULL;
        }
    }
    m_aItemsTaken.num = 0; m_aItemsAdded.num = 0;
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x00729E50 GOG 0x00729B60 Xbox 0x00113880
void CSWGuiCreateItem::OnControlStoreAButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent != GUIEVENT_MOUSE_ENTER)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        if (!static_cast<CSWGuiStoreItemEntry*>(pControl)->m_bSkillRequirementMet)
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, 0, NULL);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            pMessageBox->SetMessage(STRREF_SKILL_TOO_LOW);
            g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                pMessageBox, 1, TRUE);
            return;
        }
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        OBJECT_ID oidServer = pServer->ClientToServerObjectId(oidItem);
        CSWSItem* pItem = pServer->GetItemByGameObjectID(oidServer);
        if (pItem != NULL)
        {
            if ((unsigned long)m_nComponents >= GetItemBuyValue(pItem))
            {
                CServerExoApp* pCreatureServer = g_pAppManager->GetServerExoApp();
                CSWSCreature* pCreature = pCreatureServer->GetPlayerCreature();
                unsigned int nConfirmationValue;
                if (pCreature != NULL)
                {
                    CSWSCreatureStats* pStats = pCreature->m_pStats;
                    nConfirmationValue = pStats->GetLevel() * CONFIRM_VALUE_PER_LEVEL;
                }
                else
                    nConfirmationValue = CONFIRM_VALUE_PER_LEVEL;
                if (GetItemBuyValue(pItem) > nConfirmationValue)
                {
                    CSWGuiMessageBox* pMessageBox =
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                    CExoString sMessage;
                    g_pTlkTable->SetCustomToken(0, CExoString(nConfirmationValue));
                    sMessage = g_pSWTlkTable->Fetch(STRREF_CONFIRM_CREATE_COST, NULL, 0, 0);
                    pMessageBox->SetAllowCancel(TRUE);
                    pMessageBox->SetMessage(sMessage);
                    pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
                    pMessageBox->SetCallback(this,
                        (CSWGuiHandler)&CSWGuiCreateItem::BuyItemCallback, pControl);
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
                CExoString sMessage;
                pMessageBox->SetAllowCancel(FALSE);
                pMessageBox->SetMessage(STRREF_NOT_ENOUGH_COMPONENTS);
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pMessageBox->SetCallback(NULL, 0, NULL);
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                    pMessageBox, 1, TRUE);
            }
        }
    }
}
// PC 0x00724670 GOG 0x00724380 Xbox 0x00110310
void CSWGuiUpgrade::SetDescription(const CExoString& sDescription)
{
    CSWGuiListBox* pListBox;
    CSWGuiControl* pControl;

    m_cDescription.m_cText.m_cParams.SetText(sDescription);
    pListBox = &m_lbDesc;
#ifdef _XBOX
    CSWGuiLabel* pRanalog = &m_lblRanalog;
#endif
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_cDescription.m_cExtent;
    if (sDescription.GetLength() > 0)
    {
        cExtent.m_nHeight = m_cDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_cDescription.m_cText.GetFontHeight();
    }
    m_cDescription.SetExtent(cExtent);
    pControl = &m_cDescription;
    pListBox->AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    pListBox->SetSelectedControl(&m_cDescription, FALSE);
#ifdef _XBOX
    pRanalog->SetVisible(pListBox->IsOversized());
#endif
}
// PC 0x0072A1B0 GOG 0x00729EC0 Xbox 0x00113C10
void CSWGuiCreateItem::OnControlEntered(CSWGuiControl* pControl)
{
    C2DA* pTable;
    if (m_sCreateTable.IsEmpty())
    {
        CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
        pTable = pArrays->m_pItemCreate;
    }
    else
    {
        pTable = new C2DA(m_sCreateTable, FALSE);
        pTable->Load2DArray();
    }

    CExoString sUnused;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CItemRepository* pRepository = NULL;
    CSWSCreature* pCreature = pServer->GetPlayerCreature();
    if (pCreature != NULL)
        pRepository = pCreature->GetItemRepository(TRUE);

    if (pControl->m_bSelected)
    {
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        pServer = g_pAppManager->GetServerExoApp();
        OBJECT_ID oidServer = pServer->ClientToServerObjectId(oidItem);
        CSWSItem* pItem = pServer->GetItemByGameObjectID(oidServer);
        if (pItem != NULL)
        {
            if (m_lbxShopItems.m_bVisible)
            {
                m_lblCostValue.m_cText.m_cParams.SetText(
                    CExoString(GetItemBuyValue(pItem)));
                int nRow = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nUpgradeRow;
                int nBaseSkill = -1;
                int nRank = -1;
                if (!pTable->GetINTEntry(nRow, "base_skill", &nBaseSkill))
                    return;
                CServerExoApp* pPlayerServer = g_pAppManager->GetServerExoApp();
                CSWSCreature* pPlayer = pPlayerServer->GetPlayerCreature();
                if (pPlayer != NULL)
                    nRank = pPlayer->GetStats()->GetSkillRank(nBaseSkill, NULL);
                CExoString sText;
                CExoString sSkillName =
                    g_pRules->m_lstSkills[(unsigned short)nBaseSkill].GetNameText();
                CExoString sRank;
                sRank.Format("%d", nRank);
                sText = sSkillName + " (" + sRank + ")";
                m_lblRelatedSkill.m_cText.m_cParams.SetText(sText);
                if (static_cast<CSWGuiStoreItemEntry*>(pControl)->m_bSkillRequirementMet)
                    m_lblRelatedSkill.m_cText.m_cParams.SetColor(
                        CGuiInGame::COLOR_UPGRADE_TEXT);
                else
                    m_lblRelatedSkill.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_RED);
            }
            else
            {
                float fRepairFactor = m_fRepairFactor;
                int nValue = (int)(GetItemBuyValue(pItem) * fRepairFactor);
                if (nValue <= 0)
                    nValue = 1;
                m_lblCostValue.m_cText.m_cParams.SetText(CExoString(nValue));
            }

            if (m_lbxShopItems.m_bVisible && pRepository != NULL)
            {
                int nCount = pRepository->GetMatchingItemCount(pItem);
                int nEquipped = 0;
                for (int i = 0; i < 3; i++)
                {
                    CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()
                                                   ->GetSWParty()
                                                   ->GetCharacter(i);
                    if (pCharacter != NULL)
                        nEquipped += pCharacter->GetMatchingEquippedItemCount(pItem);
                }
                if (nCount == -1)
                    m_lblStockValue.m_cText.m_cParams.SetText(STRREF_INFINITE);
                else
                    m_lblStockValue.m_cText.m_cParams.SetText(
                        CExoString(nCount + nEquipped));
            }
            else
            {
                if (pItem->m_bInfinite)
                {
                    m_lblStockValue.m_cText.m_cParams.SetStrRef(STRREF_INFINITE);
                }
                else
                {
                    m_lblStockValue.m_cText.m_cParams.SetText(
                        CExoString(pItem->GetStackSize()));
                }
            }

            CExoString sDescription = pItem->GetPropertyDescription();
            int nTag = sDescription.Find('<');
            int nToken = sDescription.Find('{');
            if (nTag != -1 || nToken != -2)
            {
                CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
                CSWCCreature* pPlayerCharacter =
                    pParty->GetPlayerCharacter();
                g_pSWTlkTable->ParseStr(sDescription, pPlayerCharacter, 0, 1);
            }

            if (m_lbxShopItems.m_bVisible)
            {
                int nRow = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nUpgradeRow;
                int nSkill = -1;
                int nBaseSkill = -1;
                if (!pTable->GetINTEntry(nRow, "base_skill", &nBaseSkill))
                    return;
                if (!pTable->GetINTEntry(nRow, "skill", &nSkill))
                    return;
                CExoString sRequired = g_pTlkTable->GetSimpleString(STRREF_SKILL_REQUIRED_TO_CREATE);
                CExoString sSkillText;
                CExoString sSkill(nSkill);
                sSkillText = g_pRules->m_lstSkills[(unsigned short)nBaseSkill].GetNameText() +
                             " (" + sSkill + ")";
                sDescription = sRequired + "\n" + sSkillText + "\n" + sDescription;
            }
            SetDescription(sDescription);
        }
    }

    if (!m_sCreateTable.IsEmpty())
    {
        pTable->Unload2DArray();
        delete pTable;
    }
}
// PC 0x0072AAE0 GOG 0x0072A7F0
void CSWGuiCreateItem::SellItem(CSWSItem* pItem)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetPlayerCreature();

    if (pItem != NULL && pCreature != NULL)
    {
        CItemRepository* pInventory = pCreature->GetItemRepository(TRUE);
        if (pInventory != NULL)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_DROP);
            m_nComponents +=
                max(1, (int)(GetItemBuyValue(pItem) * m_fRepairFactor));
            pCreature->SetComponent(m_nComponents);
            if (pItem->m_nStackSize > 1)
                pItem->SplitItem(1);
            else
                pInventory->RemoveItem(pItem);
#ifdef _XBOX
            PopulateInventoryItemListBox();
#else
            int nSelectedItem = m_lbxInventoryItems.m_nSelectedItem;
            PopulateInventoryItemListBox();
            if (nSelectedItem >= m_lbxInventoryItems.m_lItems.num)
                nSelectedItem = m_lbxInventoryItems.m_lItems.num - 1;
            m_lbxInventoryItems.SetSelectedControl(nSelectedItem, FALSE);
#endif
            m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nComponents));
        }
    }
}
// PC 0x00731FC0 GOG 0x00731CD0 Xbox 0x0011B550
void CSWGuiCreateItem::SetItemList()
{
    C2DA* pTable;
    int nGroup;
    int nSkill;
    int nLevelRequired;
    int nAlignmentRequired;
    int nBaseSkill;

    CItemRepository* pRepository = m_pStore->m_pItemRepository;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetPlayerCreature();
    if (m_sCreateTable.IsEmpty())
    {
        pTable = g_pRules->Get2DArrays()->m_pItemCreate;
    }
    else
    {
        pTable = new C2DA(m_sCreateTable, FALSE);
        pTable->Load2DArray();
        UpdateCreateFilters();
    }
    if (pTable == NULL)
        return;

    for (int i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL)
            delete pItem;
    }
    pRepository->ClearItems();

    CExoString sLabel;
    int nLevel = pCreature->m_pStats->GetLevel();
    int nAlignment = pCreature->m_pStats->GetSimpleAlignmentGoodEvil();
    for (int nRow = 0; nRow < pTable->GetNumRows(); nRow++)
    {
        if (!pTable->GetINTEntry(nRow, "group", &nGroup))
            return;
        if (!pTable->GetINTEntry(nRow, "skill", &nSkill))
            return;
        if (!pTable->GetINTEntry(nRow, "level", &nLevelRequired))
            return;
        if (!pTable->GetINTEntry(nRow, "align", &nAlignmentRequired))
            return;
        if (!pTable->GetINTEntry(nRow, "base_skill", &nBaseSkill))
            return;
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        char nRank = pStats->GetSkillRank(nBaseSkill, NULL);
        if (nSkill <= nRank + 8 &&
            nGroup == m_nCreateFilter &&
            (nLevelRequired == 0 || nLevel >= nLevelRequired) &&
            (nAlignmentRequired == 0 || nAlignment == nAlignmentRequired))
        {
            CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
            pTable->GetCExoStringEntry(nRow, "label", &sLabel);
            if (pItem->LoadFromTemplate(sLabel.CStr()))
                m_pStore->AcquireItem(pItem, TRUE);
        }
    }
    if (!m_sCreateTable.IsEmpty())
    {
        pTable->Unload2DArray();
        delete pTable;
    }
    PopulateStoreItemListBox();
}
// PC 0x0072AC50 GOG 0x0072A960
void CSWGuiCreateItem::SellItemCallback(CSWGuiControl* pControl)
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
// PC 0x0072ACB0 GOG 0x0072A9C0
void CSWGuiCreateItem::ShowSellGUI()
{
#ifdef _XBOX
    m_bBuyMode = FALSE;
    m_lbxShopItems.SetVisible(FALSE);
    m_lblRelatedSkill.SetVisible(FALSE);
    m_lblTitle.m_cText.m_cParams.SetStrRef(115425);
    m_lbxDescriptionInv.SetVisible(TRUE);
    m_lbxDescription.SetVisible(FALSE);
    for (int i = 0; i < 5; i++)
        m_alblCreateFilters[i].SetVisible(FALSE);
    for (int i = 0; i < 5; i++)
        m_alblBreakdownFilters[i].SetVisible(TRUE);
    m_alblBars[4].SetVisible(FALSE);
    m_alblBars[5].SetVisible(FALSE);
    for (int i = 0; i < CREATEITEM_NUM_ITEM_SLOTS; i++)
        m_aItemButtons[i].SetVisible(TRUE);
    m_lblCost.m_cText.m_cParams.SetStrRef(115427);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48380);
    m_lblExamine.m_cText.m_cParams.SetStrRef(48375);
    m_lblCost.m_cText.m_cParams.SetStrRef(115427);
    PopulateInventoryItemListBox();
#else
    CSWGuiListBox* pActiveList;

    m_bBuyMode = FALSE;
    pActiveList = &m_lbxInventoryItems;
    pActiveList->SetVisible(TRUE);
    m_lbxShopItems.SetVisible(FALSE);
    m_lblRelatedSkill.SetVisible(FALSE);
    m_lblTitle.m_cText.m_cParams.SetStrRef(115425);
    m_lbxDescriptionInv.SetVisible(TRUE);
    m_lbxDescription.SetVisible(FALSE);
    for (int i = 0; i < 5; i++)
        m_abtnCreateFilters[i].SetVisible(FALSE);
    for (int i = 0; i < 5; i++)
        m_abtnBreakdownFilters[i].SetVisible(TRUE);
    m_btnAccept.m_cText.m_cParams.SetStrRef(115426);
    m_btnExamine.m_cText.m_cParams.SetStrRef(48375);
    m_alblBars[1].SetVisible(FALSE);
    m_alblBars[2].SetVisible(FALSE);
    m_lblCost.m_cText.m_cParams.SetStrRef(115427);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48380);
    m_lblExamine.m_cText.m_cParams.SetStrRef(48375);
    m_lblCost.m_cText.m_cParams.SetStrRef(115427);
    SetActiveControl(pActiveList, FALSE);
    PopulateInventoryItemListBox();
#endif
}
// PC 0x00732880 GOG 0x00732590
CSWGuiCreateItem::CSWGuiCreateItem(CSWGuiManager* pManager,
                                   OBJECT_ID oidCreature)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    m_nItemCount = 0;
    m_nTopItem = 0;
    m_nSelectedItem = 0;
    m_nPreviousSelectedItem = 0;

    StartLoadFromLayout("component_x");
    InitControl(m_lbxShopItems, "LB_SHOPITEMS", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblAccept, "LBL_Accept", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblCancel, "LBL_Cancel", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblExamine, "LBL_Examine", TRUE);
    InitControl(m_alblBars[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBars[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBars[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBars[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBars[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBars[5], "LBL_BAR6", TRUE);
    InitControl(m_alblCreateFilters[0], "LBL_CREATE_ARMOR", TRUE);
    InitControl(m_alblCreateFilters[1], "LBL_CREATE_RANGED", TRUE);
    InitControl(m_alblCreateFilters[2], "LBL_CREATE_MELEE", TRUE);
    InitControl(m_alblCreateFilters[3], "LBL_CREATE_LIGHTSABER", TRUE);
    InitControl(m_alblCreateFilters[4], "LBL_CREATE_MISC", TRUE);
    InitControl(m_alblBreakdownFilters[0], "LBL_BREAK_ALL", TRUE);
    InitControl(m_alblBreakdownFilters[1], "LBL_BREAK_WEAPONS", TRUE);
    InitControl(m_alblBreakdownFilters[2], "LBL_BREAK_ARMOR", TRUE);
    InitControl(m_alblBreakdownFilters[3], "LBL_BREAK_USEABLE", TRUE);
    InitControl(m_alblBreakdownFilters[4], "LBL_BREAK_MISC", TRUE);
    for (int i = 0; i < CREATEITEM_NUM_ITEM_SLOTS; i++)
    {
        InitControl(m_aItemButtons[i], CExoString("BTN_ITEM") + CExoString(i + 1), TRUE, FALSE);
        m_aItemButtons[i].AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                   (CSWGuiHandler)&CSWGuiCreateItem::OnControlEntered);
        m_aItemButtons[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                   (CSWGuiHandler)&CSWGuiCreateItem::OnControlInvAButton);
        m_aItemButtons[i].SetColors(CGuiInGame::COLOR_UPGRADE_BORDER, CGuiInGame::COLOR_UPGRADE_TEXT,
                                    CGuiInGame::COLOR_NEW_HIGHLIGHT, CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_aItemButtons[i].m_cText.m_cParams.SetAlignment(CREATEITEM_SLOT_TEXT_ALIGNMENT);
    }
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblTitle2, "LBL_TITLE2", TRUE);
    InitControl(m_lblRelatedSkill, "LBL_RELATEDSKILL", TRUE);
    InitControl(m_lbxDescriptionInv, "LB_DESCRIPTIONINV", TRUE);
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblCost, "LBL_COST", TRUE);
    InitControl(m_lblCostValue, "LBL_COST_VALUE", TRUE);
    InitControl(m_lblStock, "LBL_STOCK", TRUE);
    InitControl(m_lblStockValue, "LBL_STOCK_VALUE", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel);
    CSWGuiListBox* pStoreItems = &m_lbxShopItems;
    pStoreItems->m_bShowScrollBar = 1;
    SetActiveControl(pStoreItems, FALSE);

    m_nPendingAction = 0;
    m_nSelectedEntry = 0;
    m_nPreviousComponents = 0;
    m_nComponents = 0;
    m_pStore = new CSWSStore(OBJECT_INVALID);
    m_nCreateFilter = 0;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature;
    if (oidCreature == OBJECT_INVALID)
    {
        OBJECT_ID oidPC =
            pServer->GetPlayerList()->GetHead()->AsSWSPlayer()->m_oidPCObject;
        pCreature = pServer->GetCreatureByGameObjectID(oidPC);
    }
    else
        pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
    m_nCreatureId = pCreature->GetId();
    float fFactor =
        pCreature->GetStats()->GetSkillRank(CSWRules::SKILL_REPAIR, NULL) * 0.05f;
    if (fFactor >= 1.0f)
        fFactor = 1.0f;
    m_fRepairFactor = fFactor;
    m_bAlternateList = FALSE;
    m_nBreakdownFilter = 0;
    UpdateCreateFilters();
    UpdateBreakdownFilters();
#else
    m_nItemCount = 0;

    StartLoadFromLayout("component_p");
    InitControl(m_lbxShopItems, "LB_SHOPITEMS", TRUE);
    InitControl(m_lbxInventoryItems, "LB_INVITEMS", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_btnAccept, "BTN_Accept", TRUE);
    InitControl(m_btnCancel, "BTN_Cancel", TRUE);
    InitControl(m_btnExamine, "BTN_Examine", TRUE);
    m_btnCancel.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiCreateItem::CloseCreateItem);
    m_btnExamine.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiCreateItem::OnControlXButton);
    InitControl(m_abtnCreateFilters[0], "BTN_CREATE_ARMOR", TRUE);
    InitControl(m_abtnCreateFilters[1], "BTN_CREATE_RANGED", TRUE);
    InitControl(m_abtnCreateFilters[2], "BTN_CREATE_MELEE", TRUE);
    InitControl(m_abtnCreateFilters[3], "BTN_CREATE_LIGHTSABER", TRUE);
    InitControl(m_abtnCreateFilters[4], "BTN_CREATE_MISC", TRUE);
    InitControl(m_abtnBreakdownFilters[0], "BTN_BREAK_ALL", TRUE);
    InitControl(m_abtnBreakdownFilters[1], "BTN_BREAK_WEAPONS", TRUE);
    InitControl(m_abtnBreakdownFilters[2], "BTN_BREAK_ARMOR", TRUE);
    InitControl(m_abtnBreakdownFilters[3], "BTN_BREAK_USEABLE", TRUE);
    InitControl(m_abtnBreakdownFilters[4], "BTN_BREAK_MISC", TRUE);
    InitControl(m_alblBars[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBars[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBars[2], "LBL_BAR3", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblTitle2, "LBL_TITLE2", TRUE);
    InitControl(m_lblRelatedSkill, "LBL_RELATEDSKILL", TRUE);
    InitControl(m_lbxDescriptionInv, "LB_DESCRIPTIONINV", TRUE);
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblCost, "LBL_COST", TRUE);
    InitControl(m_lblCostValue, "LBL_COST_VALUE", TRUE);
    InitControl(m_lblStock, "LBL_STOCK", TRUE);
    InitControl(m_lblStockValue, "LBL_STOCK_VALUE", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    StopLoadFromLayout();

    CSWGuiListBox* pStoreItems = &m_lbxShopItems;
    pStoreItems->SetSelectOnLeftClick(TRUE);
    CSWGuiListBox* pInventoryItems = &m_lbxInventoryItems;
    pInventoryItems->SetSelectOnLeftClick(TRUE);
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    pStoreItems->m_bShowScrollBar = 1;
    pInventoryItems->m_bShowScrollBar = 1;
    SetActiveControl(pStoreItems, FALSE);
    pInventoryItems->SetVisible(FALSE);

    m_nPendingAction = 0;
    m_nSelectedEntry = 0;
    m_nPreviousComponents = 0;
    m_nComponents = 0;
    m_pStore = new CSWSStore(OBJECT_INVALID);
    m_nCreateFilter = 0;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature;
    if (oidCreature == OBJECT_INVALID)
    {
        OBJECT_ID oidPC =
            pServer->GetPlayerList()->GetHead()->AsSWSPlayer()->m_oidPCObject;
        pCreature = pServer->GetCreatureByGameObjectID(oidPC);
    }
    else
        pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
    m_nCreatureId = pCreature->m_nId;
    float fFactor =
        pCreature->GetStats()->GetSkillRank(CSWRules::SKILL_REPAIR, NULL) * 0.05f;
    if (fFactor >= 1.0f)
        fFactor = 1.0f;
    m_fRepairFactor = fFactor;
    m_bAlternateList = FALSE;
#ifndef _XBOX
    m_nBackground = 1;
#endif

    for (int i = 0; i < 5; i++)
    {
        m_abtnCreateFilters[i].AddEvent(
            GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiCreateItem::OnCreateFilterPicked);
        m_abtnCreateFilters[i].AddEvent(
            GUIEVENT_START_BUTTON, this,
            (CSWGuiHandler)&CSWGuiCreateItem::OnCreateFilterPicked);
        m_abtnCreateFilters[i].SetFocusable(FALSE);
        m_abtnCreateFilters[i].m_nIndex = i;
    }
    UpdateCreateFilters();
    for (int i = 0; i < 5; i++)
    {
        m_abtnBreakdownFilters[i].AddEvent(
            GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiCreateItem::OnBreakdownFilterPicked);
        m_abtnBreakdownFilters[i].AddEvent(
            GUIEVENT_START_BUTTON, this,
            (CSWGuiHandler)&CSWGuiCreateItem::OnBreakdownFilterPicked);
        m_abtnBreakdownFilters[i].SetFocusable(FALSE);
        m_abtnBreakdownFilters[i].m_nIndex = i;
    }
    CSWGuiButton* pAccept = &m_btnAccept;
    pAccept->AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiCreateItem::OnAcceptPicked);
    pAccept->SetFocusable(FALSE);
    m_btnExamine.SetFocusable(FALSE);
    m_btnCancel.SetFocusable(FALSE);
    m_nBreakdownFilter = 0;
    UpdateBreakdownFilters();
#endif
}
// PC 0x00724730 GOG 0x00724440 Xbox 0x0010D4B0
void CSWGuiUpgrade::Draw(float fElapsed)
{
    if (g_bDo3DGUIs)
    {
        CAurObject* pModel;
        if (m_nItemListMode == ITEMLIST_LIGHTSABER)
        {
            pModel = m_3dModelLs.m_cScene.GetModel(1);
        }
        else
        {
            pModel = m_3dModel.m_cScene.GetModel(1);
        }
        if (pModel != NULL && pModel->GetBehavior(-1) == NULL)
        {
            pModel->SetOrientation(
                pModel->GetOrientation() *
                YawPitchRoll(fElapsed * -70.0f, 0.0f, 0.0f));
        }
    }
    CSWGuiPanel::Draw(fElapsed);
}
// PC 0x00724870 GOG 0x00724580 Xbox 0x0010D660
void CSWGuiUpgrade::GetArmorModelAndTextureResRef(
    int nAppearance, int nBodyVariation, int nTextureVar,
    CExoString& sModel, CExoString& sTexture)
{
    char sModelColumn[] = "ModelA";
    char sTextureColumn[] = "TEXA";
    int nBody = max(1, min(CCAppearanceInfo::BODY_VARIATION_N, nBodyVariation));
    int nTexture = max(1, nTextureVar);
    sModelColumn[5] = 'A' + nBody - 1;
    sTextureColumn[3] = 'A' + nBody - 1;

    bool bMissing;
    {
        CExoString sColumn(sModelColumn);
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        bMissing = !pAppearance2DA->GetCExoStringEntry(
            nAppearance, sColumn, &sModel);
    }
    if (bMissing)
    {
        sModel = "";
    }
    BOOL bFound;
    {
        CExoString sColumn(sTextureColumn);
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pAppearance2DA = p2DArrays->m_pAppearance;
        bFound = pAppearance2DA->GetCExoStringEntry(
            nAppearance, sColumn, &sTexture);
    }
    if (bFound)
    {
        sTexture.Format("%s%02d", sTexture.CStr(), nTexture);
        if (!g_pExoResMan->Exists(sTexture, RESTYPE_TGA) &&
#ifdef _XBOX
            !g_pExoResMan->Exists(sTexture, 3006))
#else
            !g_pExoResMan->Exists(sTexture, RESTYPE_TPC))
#endif
        {
            sTexture.Format("%s%02d", sModel.CStr(), 1);
        }
    }
    else
    {
        sTexture = "";
    }
}
// PC 0x0072ADE0 GOG 0x0072AAF0 Xbox 0x00110D80
void CSWGuiCreateMedicalItem::PopulateInventoryItemListBox()
{
    CItemRepository* pRepository;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(m_nCreatureId);
    CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = pArrays->m_pChemicalCreate;
    if (pTable == NULL)
        return;

    if (pCreature != NULL)
        pRepository = pCreature->GetItemRepository(TRUE);
    CExoArrayList<CSWGuiControl*> lControls;
    int nEntryIndex = 0;
    int nResult = 0;
    CExoString sLabel;
    unsigned long nItems = 0;
    for (unsigned long i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->m_bPlotObject)
            nItems++;
    }

    unsigned long nSorted = 0;
    int nPanelSort = 0;
    int nNextPanelSort = 0;
    for (; nSorted < nItems; nPanelSort = nNextPanelSort)
    {
        for (unsigned long i = 0; i < pRepository->GetNumItems() && nResult == 0; i++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(i);
            BOOL bChemical = FALSE;
            for (int nRow = 0; nRow < pTable->GetNumRows(); nRow++)
            {
                pTable->GetCExoStringEntry(nRow, "label", &sLabel);
                CExoString sTag;
                sTag = pItem->m_sTag.CStr();
                if (sTag == sLabel)
                {
                    bChemical = TRUE;
                    int nGroup = 0;
                    pTable->GetINTEntry(nRow, "group", &nGroup);
                    if (nGroup == 5)
                        bChemical = FALSE;
                    break;
                }
            }
            if (pItem != NULL && !pItem->m_bPlotObject)
            {
                int nItemPanelSort = pItem->GetBaseItem()->m_nStorePanelSort;
                if (nItemPanelSort == nPanelSort)
                {
                    if (bChemical && pItem->GetCost() > 0u)
                    {
                        if (SWGUIUPGRADE_DEBUG)
                        {
                            EXOLOG("CSWGuiCreateMedicalItem::PopulateInventoryItemListBox() buy value %d\n", GetItemBuyValue(pItem));
                        }
                        nResult = CreateItemEntry(nEntryIndex, lControls,
                                                  pItem->GetId(), TRUE, "");
                    }
                    nSorted++;
                }
                else if (nItemPanelSort > nPanelSort)
                {
                    if (nNextPanelSort == nPanelSort ||
                        nItemPanelSort < nNextPanelSort)
                        nNextPanelSort = nItemPanelSort;
                }
            }
        }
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
// PC 0x0072B1B0 GOG 0x0072AEC0 Xbox 0x00114630
void CSWGuiCreateMedicalItem::OnControlStoreAButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent != GUIEVENT_MOUSE_ENTER)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        if (!static_cast<CSWGuiStoreItemEntry*>(pControl)->m_bSkillRequirementMet)
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, 0, NULL);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            pMessageBox->SetMessage(STRREF_SKILL_TOO_LOW);
            g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                pMessageBox, 1, TRUE);
        }
        else
        {
            OBJECT_ID oidItem =
                static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            OBJECT_ID oidServer = pServer->ClientToServerObjectId(oidItem);
            CSWSItem* pItem = pServer->GetItemByGameObjectID(oidServer);
            if (pItem != NULL)
            {
                if ((unsigned long)m_nChemicals >= GetItemBuyValue(pItem))
                {
                    CServerExoApp* pCreatureServer = g_pAppManager->GetServerExoApp();
                    CSWSCreature* pCreature = pCreatureServer->GetPlayerCreature();
                    unsigned int nConfirmationValue;
                    if (pCreature != NULL)
                    {
                        CSWSCreatureStats* pStats = pCreature->m_pStats;
                        nConfirmationValue = pStats->GetLevel() * CONFIRM_VALUE_PER_LEVEL;
                    }
                    else
                        nConfirmationValue = CONFIRM_VALUE_PER_LEVEL;
                    if (GetItemBuyValue(pItem) > nConfirmationValue)
                    {
                        CSWGuiMessageBox* pMessageBox =
                            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                        CExoString sMessage;
                        g_pTlkTable->SetCustomToken(0, CExoString(nConfirmationValue));
                        sMessage = g_pSWTlkTable->Fetch(STRREF_CONFIRM_CREATE_COST, NULL, 0, 0);
                        pMessageBox->SetAllowCancel(TRUE);
                        pMessageBox->SetMessage(sMessage);
                        pMessageBox->SetCallback(this,
                            (CSWGuiHandler)&CSWGuiCreateMedicalItem::BuyItemCallback,
                            pControl);
                        pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                                      CGuiInGame::COLOR_NEW_HIGHLIGHT);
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
                    pMessageBox->SetAllowCancel(FALSE);
                    pMessageBox->SetCallback(NULL, 0, NULL);
                    pMessageBox->SetMessage(STRREF_NOT_ENOUGH_CHEMICALS);
                    pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
                    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                        pMessageBox, 1, TRUE);
                }
            }
        }
    }
}
// PC 0x0072B4F0 GOG 0x0072B200 Xbox 0x001149C0
void CSWGuiCreateMedicalItem::OnControlEntered(CSWGuiControl* pControl)
{
    CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = pArrays->m_pChemicalCreate;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CItemRepository* pRepository = NULL;
    CSWSCreature* pCreature = pServer->GetPlayerCreature();
    if (pCreature != NULL)
        pRepository = pCreature->GetItemRepository(TRUE);

    if (pControl->m_bSelected)
    {
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
        {
            if (m_lbxShopItems.m_bVisible)
            {
                m_lblCostValue.m_cText.m_cParams.SetText(
                    CExoString(GetItemBuyValue(pItem)));
                int nRow = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nUpgradeRow;
                int nBaseSkill = -1;
                int nRank = -1;
                if (!pTable->GetINTEntry(nRow, "base_skill", &nBaseSkill))
                    return;
                CServerExoApp* pPlayerServer = g_pAppManager->GetServerExoApp();
                CSWSCreature* pPlayer = pPlayerServer->GetPlayerCreature();
                if (pPlayer != NULL)
                    nRank = pPlayer->GetStats()->GetSkillRank(nBaseSkill, NULL);
                CExoString sText;
                CExoString sSkillName =
                    g_pRules->m_lstSkills[(unsigned short)nBaseSkill].GetNameText();
                CExoString sRank(nRank);
                sText = sSkillName + " (" + sRank + ")";
                m_lblRelatedSkill.m_cText.m_cParams.SetText(sText);
                if (static_cast<CSWGuiStoreItemEntry*>(pControl)->m_bSkillRequirementMet)
                    m_lblRelatedSkill.m_cText.m_cParams.SetColor(
                        CGuiInGame::COLOR_UPGRADE_TEXT);
                else
                    m_lblRelatedSkill.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_RED);
            }
            else
            {
                int nValue = (int)(GetItemBuyValue(pItem) * m_fRepairFactor);
                if (nValue <= 0)
                    nValue = 1;
                m_lblCostValue.m_cText.m_cParams.SetText(CExoString(nValue));
            }

            if (m_lbxShopItems.m_bVisible && pRepository != NULL)
            {
                int nCount = pRepository->GetMatchingItemCount(pItem);
                int nEquipped = 0;
                for (int i = 0; i < 3; i++)
                {
                    CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()
                                                   ->GetSWParty()
                                                   ->GetCharacter(i);
                    if (pCharacter != NULL)
                        nEquipped += pCharacter->GetMatchingEquippedItemCount(pItem);
                }
                if (nCount == -1)
                    m_lblStockValue.m_cText.m_cParams.SetText(STRREF_INFINITE);
                else
                    m_lblStockValue.m_cText.m_cParams.SetText(
                        CExoString(nCount + nEquipped));
            }
            else
            {
                if (pItem->m_bInfinite)
                {
                    m_lblStockValue.m_cText.m_cParams.SetStrRef(STRREF_INFINITE);
                }
                else
                {
                    m_lblStockValue.m_cText.m_cParams.SetText(
                        CExoString(pItem->GetStackSize()));
                }
            }

            CExoString sDescription = pItem->GetPropertyDescription();
            if (m_lbxShopItems.m_bVisible)
            {
                int nSkill = -1;
                int nBaseSkill = -1;
                int nRow = static_cast<CSWGuiStoreItemEntry*>(pControl)->m_nUpgradeRow;
                if (!pTable->GetINTEntry(nRow, "base_skill", &nBaseSkill))
                    return;
                if (!pTable->GetINTEntry(nRow, "skillLevel", &nSkill))
                    return;
                CExoString sRequired = g_pTlkTable->GetSimpleString(STRREF_SKILL_REQUIRED_TO_CREATE);
                CExoString sSkillText;
                CExoString sSkill(nSkill);
                sSkillText = g_pRules->m_lstSkills[(unsigned short)nBaseSkill].GetNameText() +
                             " (" + sSkill + ")";
                sDescription = sRequired + "\n" + sSkillText + "\n" + sDescription;
            }
            SetDescription(sDescription);
        }
    }
}
// PC 0x0072BD10 GOG 0x0072BA20 Xbox 0x00111240
void CSWGuiCreateMedicalItem::SellItem(CSWSItem* pItem)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetPlayerCreature();

    if (pItem != NULL && pCreature != NULL)
    {
        CItemRepository* pInventory = pCreature->GetItemRepository(TRUE);
        if (pInventory != NULL)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_DROP);
            m_nChemicals +=
                max(1, (int)(GetItemBuyValue(pItem) * m_fRepairFactor));
            pCreature->SetChemical(m_nChemicals);
            if (pItem->m_nStackSize > 1)
                pItem->SplitItem(1);
            else
                pInventory->RemoveItem(pItem);
            int nSelectedItem = m_lbxInventoryItems.m_nSelectedItem;
            PopulateInventoryItemListBox();
            if (nSelectedItem >= m_lbxInventoryItems.m_lItems.num)
                nSelectedItem = m_lbxInventoryItems.m_lItems.num - 1;
            m_lbxInventoryItems.SetSelectedControl(nSelectedItem, FALSE);
            m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nChemicals));
        }
    }
}
// PC 0x00724A40 GOG 0x00724750 Xbox 0x0010D820
void CSWGuiUpgrade::Update3DView()
{
    if (g_bDo3DGUIs)
    {
        CSWGui3DSceneView* pView = &m_3dModel;
        if (m_nItemListMode == ITEMLIST_LIGHTSABER)
            pView = &m_3dModelLs;
        CSWGuiScene* pScene = &pView->m_cScene;
        pScene->RemoveModel(1, TRUE);

        CExoString sModel;
        CExoString sTexture;
        CSWBaseItem* pBaseItem = m_pSelectedItem->GetBaseItem();
        if (m_nItemListMode == ITEMLIST_ARMOR)
        {
            unsigned char nTextureVar = m_pSelectedItem->m_nTextureVar;
            unsigned char nBodyVar = pBaseItem->m_nBodyVar;
            GetArmorModelAndTextureResRef(DISGUISE_TYPE_P_MAL_A_MED_01,
                nBodyVar, nTextureVar,
                sModel, sTexture);
        }
        else
        {
            unsigned char nModelVariation = m_pSelectedItem->m_nModelVariation;
            pBaseItem->GetModelResRef(nModelVariation, 'm').CopyToString(sModel);
        }
        CExoString sCameraHook;
        CExoString sRotateHook;
        sCameraHook.Format("camerahook%d", pBaseItem->m_nItemType);
        sRotateHook.Format("rotatehook%d", pBaseItem->m_nItemType);
        switch (pBaseItem->m_nItemType)
        {
        case CSWBaseItem::ITEM_TYPE_BLASTER_RIFLE:
            if (m_pSelectedItem->GetBaseItemType() == BASE_ITEM_BLASTER_CARBINE)
            {
                sCameraHook = sCameraHook + "a";
                sRotateHook = sRotateHook + "a";
            }
            break;
        case CSWBaseItem::ITEM_TYPE_STUN_BATON:
            if (m_pSelectedItem->GetBaseItemType() == BASE_ITEM_STUN_BATON)
            {
                sCameraHook = sCameraHook + "a";
                sRotateHook = sRotateHook + "a";
            }
            break;
        case ITEM_TYPE_ARMOR_HEAVY:
        case ITEM_TYPE_CLOTHING:
        case ITEM_TYPE_ROBE:
            sCameraHook = "camerahook31";
            sRotateHook = "rotatehook31";
            break;
        }

        CAurCamera* pCamera = pView->m_cScene.m_pCamera;
        CAurObject* pRoom = pScene->GetModel(0);
        if (pRoom->GetPart(sCameraHook.CStr()) == NULL)
            sCameraHook = "camerahook";
        pCamera->AttachToObject(pScene->GetModel(0), sCameraHook.CStr(), Gob::ATTACH_NORMAL);
        pCamera->SetViewAngle(22.726f);
        CAurObject* pModel = pScene->AddModel(sModel, -1);
        if (pModel != NULL)
        {
            if (!sTexture.IsEmpty())
                pModel->ReplaceTexture("", sTexture.CStr());
            if (pRoom->GetPart(sRotateHook.CStr()) != NULL)
            {
                pModel->AttachToObject(pRoom, sRotateHook.CStr(), Gob::ATTACH_NORMAL);
                pRoom->PlayAnimation("rotate", 1.0f, 0, 0);
            }
            if (m_pSelectedItem->GetBaseItem()->m_bPoweredItem)
                pModel->PlayAnimation("powered", 1.0f, 0, 0);
            if (m_nItemListMode == ITEMLIST_ARMOR)
                pModel->PlayAnimation("neutral", 1.0f, 0, 0);
        }
    }
}
// PC 0x00724F20 GOG 0x00724C30 Xbox 0x00110420
void CSWGuiUpgrade::UpdateItems()
{
    CResRef cIcon;
    CExoString sDescription;
    CSWGuiLabel* pLabels;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
        pLabels = m_aUpgradeLabels3Ls;
        break;
    case ITEMLIST_BLASTER:
        pLabels = m_aUpgradeLabels3;
        break;
    case ITEMLIST_MELEE:
        pLabels = m_aUpgradeLabels3;
        break;
    case ITEMLIST_ARMOR:
        pLabels = m_aUpgradeLabels3;
        break;
    }
    unsigned char nSlots = 0;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
        nSlots = 6;
        break;
    case ITEMLIST_BLASTER:
    case ITEMLIST_MELEE:
        nSlots = 3;
        break;
    case ITEMLIST_ARMOR:
        nSlots = 2;
        break;
    }
    int nEndSlot = nSlots;
    for (int i = 0; i < nEndSlot; i++)
    {
        if (m_apItemEntries[i] != NULL)
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                m_apItemEntries[i]->GetBaseItemType());
            cIcon = m_apItemEntries[i]->GetIcon();
            pLabels[i].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        }
        else
        {
            cIcon = SLOT_INFO[m_nItemListMode - 1][i].pszIcon;
        }
        pLabels[i].m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
    }
    SetDescription(m_pSelectedItem->GetPropertyDescription());
}
// PC 0x007250B0 GOG 0x00724DC0 Xbox 0x0010DC00
void CSWGuiUpgrade::OnDisabledSelected(CSWGuiControl* pControl)
{
    if (pControl != NULL && pControl->m_bSelected)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(STRREF_UPGRADE_INCOMPATIBLE);
        pMessageBox->SetCallback(NULL, 0, NULL);
        pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                      CGuiInGame::COLOR_NEW_HIGHLIGHT);
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}

// Dead code: not in the PC executable
void CSWGuiUpgrade::OnEnterAssemble(CSWGuiControl* pControl)
{
    m_cSlotName.m_cText.m_cParams.SetText("");
    m_cProperty.m_cText.m_cParams.SetText("");
}
// PC 0x00732400 GOG 0x00732110
#ifdef _XBOX
// Xbox 0x0011B8D0
void CSWGuiCreateItem::OnCreateFilterPicked()
{
    if (m_bBuyMode)
    {
        int nFilter = m_nCreateFilter + 1;
        if (nFilter >= 5)
            nFilter = 0;
        m_nCreateFilter = nFilter;
        UpdateCreateFilters();
        SetItemList();
    }
}
#else
void CSWGuiCreateItem::OnCreateFilterPicked(CSWGuiControl* pControl)
{
    if (m_bBuyMode && pControl != NULL)
    {
        m_nCreateFilter = pControl->m_nIndex;
        UpdateCreateFilters();
        SetItemList();
    }
}
#endif
// PC 0x0072BE80 GOG 0x0072BB90
void CSWGuiCreateMedicalItem::SellItemCallback(CSWGuiControl* pControl)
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
// PC 0x0072BEE0 GOG 0x0072BBF0 Xbox 0x00111500
void CSWGuiCreateMedicalItem::ShowSellGUI()
{
    CSWGuiListBox* pActiveList;

    m_bBuyMode = FALSE;
    pActiveList = &m_lbxInventoryItems;
    pActiveList->SetVisible(TRUE);
    m_lbxShopItems.SetVisible(FALSE);
    m_lblCost.m_cText.m_cParams.SetStrRef(115432);
    m_lblRelatedSkill.SetVisible(FALSE);
    m_lbxDescription.SetVisible(FALSE);
    m_lbxDescriptionInv.SetVisible(TRUE);
    m_lblTitle.m_cText.m_cParams.SetStrRef(115425);
#ifdef _XBOX
    for (int i = 0; i < 4; i++)
        m_alblCreateFilters[i].SetVisible(FALSE);
    m_alblBars[4].SetVisible(FALSE);
    m_alblBars[5].SetVisible(FALSE);
    m_lblY.SetVisible(FALSE);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48380);
    m_lblExamine.m_cText.m_cParams.SetStrRef(48375);
#else
    m_btnAccept.m_cText.m_cParams.SetStrRef(115426);
    m_btnExamine.m_cText.m_cParams.SetStrRef(48375);
    for (int i = 0; i < 4; i++)
        m_abtnCreateFilters[i].SetVisible(FALSE);
    m_alblBars[1].SetVisible(FALSE);
    m_alblBars[2].SetVisible(FALSE);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48380);
    m_btnExamine.m_cText.m_cParams.SetStrRef(48375);
#endif
    m_lblCost.m_cText.m_cParams.SetStrRef(115432);
    SetActiveControl(pActiveList, FALSE);
    PopulateInventoryItemListBox();
}
inline CSWGuiSwoopUpgrade* CopySwoopUpgrade(CSWGuiSwoopUpgrade* pPanel)
{
    return new CSWGuiSwoopUpgrade(*pPanel);
}
// PC 0x00725160 GOG 0x00724E70 Xbox 0x0010DCB0
void CSWGuiUpgrade::OnEnterSlot(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        int nSlot = pControl->m_nIndex;
        unsigned long nStrRef = SLOT_INFO[m_nItemListMode - 1][nSlot].nStrRef;
        if (m_nItemListMode == ITEMLIST_LIGHTSABER)
        {
            if (m_apItemEntries[nSlot] != NULL)
            {
                CExoString sName;
                CExoLocString sItemName = m_apItemEntries[nSlot]->m_sLocalizedName;
                sItemName.GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(),
                                    &sName, 0);
                int nTag = sName.Find('<');
                int nToken = sName.Find('{');
                if (nTag != -1 || nToken != -1)
                {
                    CSWCCreature* pPlayerCharacter =
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
                    g_pSWTlkTable->ParseStr(sName, pPlayerCharacter, 1, 1);
                }
                m_cSlotName.m_cText.m_cParams.SetText(sName);
                m_cProperty.m_cText.m_cParams.SetText(
                    m_apItemEntries[nSlot]->GetPropertiesOnlyDescription());
            }
            else
            {
                m_cSlotName.m_cText.m_cParams.SetStrRef(nStrRef);
                m_cProperty.m_cText.m_cParams.SetText("");
            }
        }
        else
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSItem* pItem = pServer->GetItemByGameObjectID(
                pServer->GetPartyTable()->GetPartyItems()->FindItemWithTag(
                    m_asUpgradeTemplates[nSlot]));
            if (m_apItemEntries[nSlot] != NULL)
            {
                CExoString sName;
                CExoLocString sItemName = m_apItemEntries[nSlot]->m_sLocalizedName;
                sItemName.GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(),
                                    &sName, 0);
                int nTag = sName.Find('<');
                int nToken = sName.Find('{');
                if (nTag != -1 || nToken != -1)
                {
                    CSWCCreature* pPlayerCharacter =
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
                    g_pSWTlkTable->ParseStr(sName, pPlayerCharacter, 1, 1);
                }
                m_cSlotName.m_cText.m_cParams.SetText(sName);
                m_cProperty.m_cText.m_cParams.SetText(
                    m_apItemEntries[nSlot]->GetPropertiesOnlyDescription());
            }
            else
            {
                CSWSItem* pSelectedItem = m_pSelectedItem;
                m_cProperty.m_cText.m_cParams.SetText(
                    pSelectedItem->GetKeyedPropertyString(m_anUpgradeProperties[nSlot]));
                m_cSlotName.m_cText.m_cParams.SetStrRef(nStrRef);
            }
        }
    }
}
// PC 0x00732430 GOG 0x00732140
#ifdef _XBOX
// Xbox 0x0011B910
void CSWGuiCreateItem::OnControlXButton()
#else
void CSWGuiCreateItem::OnControlXButton(CSWGuiControl* pControl)
#endif
{
    m_bAlternateList = !m_bAlternateList;
    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    if (m_lbxShopItems.m_bVisible)
        ShowSellGUI();
    else
        ShowBuyGUI();
}
// PC 0x007254C0 GOG 0x007251D0 Xbox 0x0010DF50
void CSWUpgradeItemEntry::SetExtent(const CSWGuiExtent& cExtent)
{

    if (cExtent.m_nWidth > ENTRY_HEIGHT)
    {
        m_cExtent = cExtent;
        CSWGuiExtent cIconExtent(m_cExtent.m_nLeft, m_cExtent.m_nTop,
                                ENTRY_HEIGHT, ENTRY_HEIGHT);
        m_cIconBorder.SetExtent(cIconExtent);
        m_cIconHilite.SetExtent(cIconExtent);
        m_cIcon.SetExtent(cIconExtent);

        CSWGuiExtent cCountExtent = cIconExtent;
        if (m_cCountText.m_cParams.m_sText.GetLength() > 2)
            cCountExtent.m_nWidth = 42;
        else
            cCountExtent.m_nWidth = 21;
        cCountExtent.m_nLeft += ENTRY_HEIGHT - cCountExtent.m_nWidth;
        cCountExtent.m_nTop += ENTRY_HEIGHT - COUNT_HEIGHT;
        cCountExtent.m_nHeight = COUNT_HEIGHT;
        m_cCountText.SetExtent(cCountExtent);

        cIconExtent.m_nLeft += ENTRY_HEIGHT;
        cIconExtent.m_nWidth = m_cExtent.m_nWidth - ENTRY_HEIGHT;
        m_cBorder.SetExtent(cIconExtent);
        m_cHilite.SetExtent(cIconExtent);
        m_cText.SetExtent(CSWGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                                   m_cHilite.GetInnerExtent()));
    }
}
// PC 0x00725640 GOG 0x00725350 Xbox 0x0010C7E0
void CSWUpgradeItemEntry::Draw(float fElapsed)
{
    if (m_bActive)
    {
        m_cHilite.Draw(fElapsed);
        m_cIconHilite.Draw(fElapsed);
    }
    else
    {
        m_cBorder.Draw(fElapsed);
        m_cIconBorder.Draw(fElapsed);
    }
    m_cIcon.Draw(fElapsed);
    m_cText.Draw(fElapsed);
    m_cCountText.Draw(fElapsed);
}
// PC 0x0072E230 GOG 0x0072DF40 Xbox 0x00119480
void CSWGuiUpgradeItemSelect::OnPanelAdded()
{
    if (m_nUpgradeType > 0 && m_nUpgradeType <= CSWGuiUpgrade::ITEMLIST_ARMOR)
    {
        if (m_pPresetItem != NULL)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            OBJECT_ID oidPossessor = m_pPresetItem->m_oidPossessor;
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidPossessor);
            int nSlot = pCreature->m_pInventory->GetSlotFromItem(m_pPresetItem);
            m_pUpgradeItem = new CSWUpgradeItemEntry;
            if (nSlot > 0)
            {
                m_pUpgradeItem->SetItem(m_pPresetItem->GetId(), TRUE, pCreature->m_nId, nSlot);
                unsigned long nEquipSlot = m_pUpgradeItem->m_nItemProperty;
                if (nEquipSlot != INVENTORY_SLOT_RIGHTHAND && nEquipSlot != INVENTORY_SLOT_LEFTHAND)
                {
                    if (nEquipSlot != INVENTORY_SLOT_RIGHTHAND2
                        && nEquipSlot != INVENTORY_SLOT_LEFTHAND2)
                    {
                        m_bDualWield = 0;
                        m_bLeftHandItem = 0;
                        m_bSecondWeaponSet = 0;
                        pCreature->UnequipItem(m_pPresetItem);
                    }
                    else
                    {
                        CSWSItem* pRight =
                            pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND2);
                        CSWSItem* pLeft =
                            pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND2);
                        if (pLeft == NULL)
                        {
                            m_bDualWield = 0;
                            m_bLeftHandItem = 0;
                            m_bSecondWeaponSet = 1;
                            m_oidOtherWeapon = OBJECT_INVALID;
                            pCreature->UnequipItem(pRight);
                        }
                        else if (pRight == m_pPresetItem)
                        {
                            m_bDualWield = 1;
                            m_bLeftHandItem = 0;
                            m_bSecondWeaponSet = 1;
                            m_oidOtherWeapon = pLeft->GetId();
                            pCreature->UnequipItem(pLeft);
                            pCreature->UnequipItem(pRight);
                        }
                        else if (pLeft == m_pPresetItem)
                        {
                            m_bDualWield = 1;
                            m_bLeftHandItem = 1;
                            m_bSecondWeaponSet = 1;
                            m_oidOtherWeapon = pRight->GetId();
                            pCreature->UnequipItem(pLeft);
                            pCreature->UnequipItem(pRight);
                        }
                    }
                }
                else
                {
                    CSWSItem* pRight =
                        pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                    CSWSItem* pLeft =
                        pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
                    if (pLeft == NULL)
                    {
                        m_bDualWield = 0;
                        m_bLeftHandItem = 0;
                        m_bSecondWeaponSet = 0;
                        m_oidOtherWeapon = OBJECT_INVALID;
                        pCreature->UnequipItem(pRight);
                    }
                    else if (pRight == m_pPresetItem)
                    {
                        m_bDualWield = 1;
                        m_bLeftHandItem = 0;
                        m_bSecondWeaponSet = 0;
                        m_oidOtherWeapon = pLeft->GetId();
                        pCreature->UnequipItem(pLeft);
                        pCreature->UnequipItem(pRight);
                    }
                    else if (pLeft == m_pPresetItem)
                    {
                        m_bDualWield = 1;
                        m_bLeftHandItem = 1;
                        m_bSecondWeaponSet = 0;
                        m_oidOtherWeapon = pRight->GetId();
                        pCreature->UnequipItem(pLeft);
                        pCreature->UnequipItem(pRight);
                    }
                }
            }
            else
            {
                if (m_pPresetItem->m_nStackSize > 1)
                {
                    m_pPresetItem = m_pPresetItem->SplitItem(1);
                }
                else
                {
                    pServer->GetPartyTable()->GetPartyItems()->RemoveItem(m_pPresetItem);
                }
            }
            m_pUpgradePanel->m_nItemListMode = m_nUpgradeType;
            m_pUpgradePanel->m_pSelectedItem = m_pPresetItem;
            m_pManager->AddPanel(m_pUpgradePanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
        }
        else
        {
            BuildUpgradeList();
            m_lbItems.SetSelectedControl(0, FALSE);
            SetActiveControl(&m_lbItems, FALSE);
#ifndef _XBOX
            CSWGuiPanel::OnPanelAdded();
#endif
        }
    }
    else
    {
        SetToBeRemoved(FALSE);
    }
}
// PC 0x007256B0 GOG 0x007253C0 Xbox 0x0010E0D0
void CSWUpgradeItemEntry::Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                                     CSWGuiBorder& cHilite, int nWidth, BOOL bSlotEntry)
{
    m_cText.m_cParams = cText.m_cParams;
    CSWGuiBorderParams* pParams = &m_cBorder.m_cParams;
    *pParams = cBorder.m_cParams;
    if (!bSlotEntry)
        pParams->m_vColor = CGuiInGame::COLOR_UPGRADE_BORDER;
    else
        pParams->m_vColor = CGuiInGame::COLOR_DARK_TAN;
    pParams = &m_cHilite.m_cParams;
    *pParams = cHilite.m_cParams;
    if (!bSlotEntry)
        pParams->m_vColor = CGuiInGame::COLOR_UPGRADE_TEXT;
    else
        pParams->m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    pParams->SetPulsingAlpha(TRUE, TRUE, FALSE);
    pParams = &m_cIconBorder.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("UIBIT_EQP_ITM1"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        if (!bSlotEntry)
            pParams->m_vColor = CGuiInGame::COLOR_UPGRADE_BORDER;
        else
            pParams->m_vColor = CGuiInGame::COLOR_DARK_TAN;
    }
    pParams = &m_cIconHilite.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("UIBIT_EQP_ITM1"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        if (!bSlotEntry)
            pParams->m_vColor = CGuiInGame::COLOR_UPGRADE_TEXT;
        else
            pParams->m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        pParams->SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    SetExtent(CSWGuiExtent(0, 0, nWidth, ENTRY_HEIGHT));
}
// PC 0x0072C000 GOG 0x0072BD10 Xbox 0x00111E10
void CSWGuiSwoopUpgrade::OnControlEntered(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)pControl;
        if (pEntry->m_oidItem != OBJECT_INVALID)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()
                ->GetItemByGameObjectID(pEntry->m_oidItem);
            CExoString sDescription;
            CExoLocString& sItemDescription = pItem->m_sDescIdentified;
            sItemDescription.GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(),
                                       &sDescription, 0);
            if (sDescription != "")
                SetDescription(sDescription);
            else
                SetDescription(g_pAppManager->GetClientExoApp()->GetGUIString(
                    CSWGuiUpgrade::STRREF_NO_DESCRIPTION));
        }
        else
            SetDescription("");
    }
}
// PC 0x00725940 GOG 0x00725650 Xbox 0x0010E360
void CSWUpgradeItemEntry::SetItem(OBJECT_ID oidItem, BOOL bShowItemSuffix,
                                  OBJECT_ID nItemId, unsigned long nItemProperty)
{

    CResRef cIcon;
    m_oidItem = oidItem;
    m_bShowItemSuffix = bShowItemSuffix;
    m_nItemId = nItemId;
    m_nItemProperty = nItemProperty;
    if (oidItem != OBJECT_INVALID)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            CExoString sName;
            pItem->m_sLocalizedName.GetString(pClient->GetClientLanguage(), &sName, 0);
            if (m_bShowItemSuffix)
                sName = sName + " (" +
                        g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_EQUIPPED) +
                        ")";
            int nTag = sName.Find('<');
            int nToken = sName.Find('{');
            if (nTag != -1 || nToken != -1)
            {
                CSWCCreature* pPlayerCharacter =
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
                g_pSWTlkTable->ParseStr(sName, pPlayerCharacter, 0, 1);
            }
            m_cText.m_cParams.SetText(sName);
            CExoString sCount;
            int nCount = pItem->m_nStackSize;
            if (nCount > 1)
            {
                if (nCount >= 100)
                {
                    m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM3", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM3", FALSE);
                }
                else
                {
                    m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM2", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM2", FALSE);
                }
                sCount.Format("%d", nCount);
            }
            else
            {
                m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
                m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
            }
            m_cCountText.m_cParams = CSWGuiTextParams(sCount, "fnt_d16x16",
                CGuiInGame::COLOR_UPGRADE_TEXT, CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
            m_cCountText.m_cParams.SetText(sCount);
            cIcon = pItem->GetIcon();
        }
        else
        {
            m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
            m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
            m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_NONE));
            m_cCountText.m_cParams = CSWGuiTextParams(CExoString(), "fnt_d16x16",
                CGuiInGame::COLOR_UPGRADE_TEXT, CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
            m_cCountText.m_cParams.SetText("");
            cIcon = "inone_blue";
        }
    }
    else
    {
        m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
        m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
        m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_NONE));
        m_cCountText.m_cParams = CSWGuiTextParams(CExoString(), "fnt_d16x16",
            CGuiInGame::COLOR_BLUE, CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
        cIcon = "inone_blue";
    }
    CSWGuiBorderParams* pParams = &m_cIcon.m_cParams;
    pParams->m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    pParams->SetFillImage(cIcon, FALSE);
}
// PC 0x0072E550 GOG 0x0072E260 Xbox 0x00115AF0
void CSWGuiUpgrade::OnSlotSelected(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->GetEvent() == GUIEVENT_START_BUTTON)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);

        int nSlot = (int)pControl->GetUserData();
        CItemRepository* pRepository = g_pAppManager->GetServerExoApp()
            ->GetPartyTable()->GetPartyItems();
        if (m_nItemListMode == ITEMLIST_LIGHTSABER)
        {
            CExoArrayList<CSWGuiControl*> aControls;
            int nSlotUpgradeType;
            if (nSlot == UPGRADE_SLOT_POWER_CRYSTAL_1 || nSlot == UPGRADE_SLOT_POWER_CRYSTAL_2)
                nSlotUpgradeType = UPGRADE_TABLE_TYPE_POWER_CRYSTAL;
            else
                nSlotUpgradeType = nSlot - UPGRADE_SLOT_LS_LENS + UPGRADE_TABLE_TYPE_LS_LENS;
            if (nSlot == UPGRADE_SLOT_COLOR_CRYSTAL)
            {
                CExoString sTemplate;
                aControls.Add(CreateItemEntry(m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->GetId(), -1, FALSE));
                for (int i = 0; i < m_pCrystalTable->GetNumRows(); i++)
                {
                    m_pCrystalTable->GetCExoStringEntry(i, "Template", &sTemplate);
                    sTemplate = sTemplate.LowerCase();
                    if (sTemplate != m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->m_sTag)
                    {
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate);
                        if (oidItem != OBJECT_INVALID)
                            aControls.Add(CreateItemEntry(oidItem, i, FALSE));
                    }
                }
            }
            else if (nSlot < UPGRADE_SLOT_LS_LENS)
            {
                CExoString sTemplate;
                int nOtherSlot = nSlot == UPGRADE_SLOT_POWER_CRYSTAL_1
                    ? UPGRADE_SLOT_POWER_CRYSTAL_2 : UPGRADE_SLOT_POWER_CRYSTAL_1;
                aControls.Add(CreateItemEntry(OBJECT_INVALID, -1, FALSE));
                if (m_apItemEntries[nSlot] != NULL)
                    aControls.Add(CreateItemEntry(m_apItemEntries[nSlot]->GetId(), -1, FALSE));
                for (int i = 0; i < m_pUpgradeTable->GetNumRows(); i++)
                {
                    int nUpgradeType;
                    m_pUpgradeTable->GetINTEntry(i, "UpgradeType", &nUpgradeType);
                    if (nUpgradeType == UPGRADE_TABLE_TYPE_POWER_CRYSTAL)
                    {
                        m_pUpgradeTable->GetCExoStringEntry(i, "Template", &sTemplate);
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate.LowerCase());
                        if (oidItem != OBJECT_INVALID &&
                            (m_apItemEntries[nOtherSlot] == NULL || i != m_anUpgradeProperties[nOtherSlot]) &&
                            (m_apItemEntries[nSlot] == NULL || i != m_anUpgradeProperties[nSlot]))
                            aControls.Add(CreateItemEntry(oidItem, i, FALSE));
                    }
                }
            }
            else
            {
                CExoString sTemplate;
                int nOtherSlot = nSlot == UPGRADE_SLOT_POWER_CRYSTAL_1
                    ? UPGRADE_SLOT_POWER_CRYSTAL_2 : UPGRADE_SLOT_POWER_CRYSTAL_1;
                aControls.Add(CreateItemEntry(OBJECT_INVALID, -1, FALSE));
                if (m_apItemEntries[nSlot] != NULL)
                    aControls.Add(CreateItemEntry(m_apItemEntries[nSlot]->GetId(), -1, FALSE));
                for (int i = 0; i < m_pUpgradeTable->GetNumRows(); i++)
                {
                    int nUpgradeType;
                    m_pUpgradeTable->GetINTEntry(i, "UpgradeType", &nUpgradeType);
                    if (nUpgradeType == nSlotUpgradeType)
                    {
                        m_pUpgradeTable->GetCExoStringEntry(i, "Template", &sTemplate);
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate.LowerCase());
                        if (oidItem != OBJECT_INVALID &&
                            (m_apItemEntries[nOtherSlot] == NULL || i != m_anUpgradeProperties[nOtherSlot]) &&
                            (m_apItemEntries[nSlot] == NULL || i != m_anUpgradeProperties[nSlot]))
                            aControls.Add(CreateItemEntry(oidItem, i, FALSE));
                    }
                }
            }
            m_lbItems.AddControls(aControls, TRUE, FALSE, FALSE);
            ShowItems(TRUE);
            SetActiveControl(&m_lbItems, FALSE);
            m_bItemListShown = 1;
            m_pItemListControl = pControl;
        }
        else if (m_nItemListMode == ITEMLIST_BLASTER || m_nItemListMode == ITEMLIST_MELEE ||
                 m_nItemListMode == ITEMLIST_ARMOR)
        {
            CExoArrayList<CSWGuiControl*> aControls;
            int nSlotUpgradeType = 0;
            if (m_nItemListMode == ITEMLIST_BLASTER)
                nSlotUpgradeType = nSlot + UPGRADE_TABLE_TYPE_TARGETING;
            else if (m_nItemListMode == ITEMLIST_MELEE)
                nSlotUpgradeType = nSlot + UPGRADE_TABLE_TYPE_MELEE_GRIP;
            else if (m_nItemListMode == ITEMLIST_ARMOR)
                nSlotUpgradeType = nSlot + UPGRADE_TABLE_TYPE_ARMOR_OVERLAY;
            {
                CExoString sTemplate;
                int nOtherSlot = nSlot == UPGRADE_SLOT_POWER_CRYSTAL_1
                    ? UPGRADE_SLOT_POWER_CRYSTAL_2 : UPGRADE_SLOT_POWER_CRYSTAL_1;
                aControls.Add(CreateItemEntry(OBJECT_INVALID, -1, FALSE));
                if (m_apItemEntries[nSlot] != NULL)
                    aControls.Add(CreateItemEntry(m_apItemEntries[nSlot]->GetId(), -1, FALSE));
                for (int i = 0; i < m_pUpgradeTable->GetNumRows(); i++)
                {
                    int nUpgradeType;
                    m_pUpgradeTable->GetINTEntry(i, "UpgradeType", &nUpgradeType);
                    if (nUpgradeType == nSlotUpgradeType)
                    {
                        m_pUpgradeTable->GetCExoStringEntry(i, "Template", &sTemplate);
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate.LowerCase());
                        if (oidItem != OBJECT_INVALID &&
                            (m_apItemEntries[nOtherSlot] == NULL || i != m_anUpgradeProperties[nOtherSlot]) &&
                            (m_apItemEntries[nSlot] == NULL || i != m_anUpgradeProperties[nSlot]))
                        {
                            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
                            int nUpgradeLevel = pItem->m_nUpgradeLevel;
                            if (nUpgradeLevel <= m_pSelectedItem->m_nUpgradeLevel)
                                aControls.Add(CreateItemEntry(oidItem, i, FALSE));
                            else
                                aControls.Add(CreateItemEntry(oidItem, i, TRUE));
                        }
                    }
                }
            }
            m_lbItems.AddControls(aControls, TRUE, FALSE, FALSE);
            ShowItems(TRUE);
            SetActiveControl(&m_lbItems, FALSE);
            m_pItemListControl = pControl;
            m_bItemListShown = 1;
        }
        else
        {
            CSWSItem*& pOldItem = m_apItemEntries[nSlot];
            if (pOldItem != NULL)
            {
                m_pSelectedItem->ClearUpgradeActive((unsigned char)m_anUpgradeProperties[nSlot]);
                int nIndex = m_aItemsAdded.IndexOf(pOldItem);
                if (nIndex != -1)
                {
                    m_aItemsAdded.DelIndex(nIndex);
                    pRepository->AddItem(&pOldItem, TRUE, FALSE, FALSE);
                }
                else
                {
                    pRepository->AddItem(&pOldItem, TRUE, FALSE, FALSE);
                    m_aItemsTaken.Add(pOldItem);
                }
                pOldItem = NULL;
            }
            else
            {
                OBJECT_ID oidItem = pRepository->FindItemWithTag(m_asUpgradeTemplates[nSlot]);
                CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
                const unsigned long& nUpgradeLevel = m_pSelectedItem->m_nUpgradeLevel;
                if (pItem == NULL || (unsigned long)pItem->m_nUpgradeLevel >= nUpgradeLevel)
                    return;
                CSWSCreature* pCreature = NULL;
                unsigned long nEquipSlot = 0;
                if (m_pItemSelect->GetUpgradeItemEquipped())
                {
                    nEquipSlot = m_pItemSelect->GetUpgradeItemProperty();
                    pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                        m_pItemSelect->GetUpgradeItemId());
                }
                m_pSelectedItem->AddUpgrade(pItem, 0);
                if (pCreature != NULL && !pCreature->CanEquipItem(m_pSelectedItem, &nEquipSlot, FALSE, FALSE, FALSE))
                {
                    CSWGuiMessageBox* pMessageBox = g_pAppManager->GetClientExoApp()
                        ->GetInGameGui()->GetMessageBox();
                    pMessageBox->SetAllowCancel(TRUE);
                    pMessageBox->SetCallback(this, (CSWGuiHandler)&CSWGuiUpgrade::VerifyUpgrade,
                                             (CSWGuiControl*)pItem);
                    pMessageBox->SetMessage(STRREF_UPGRADE_PREVENTS_REEQUIP);
                    m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
                    return;
                }
                InsertUpgrade(pItem, nSlot);
            }
            UpdateItems();
            OnEnterSlot(pControl);
        }
    }
}
// PC 0x007316A0 GOG 0x007313B0 Xbox 0x0011A950
void CSWGuiCreateItem::PopulateStoreItemListBox()
{
    CSWSStore* pStore = m_pStore;
    CItemRepository* pRepository = pStore->m_pItemRepository;
    CExoArrayList<CSWGuiControl*> lControls;
    int nEntryIndex = 0;

    for (int i = pRepository->GetNumItems() - 1; i != -1; i--)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->m_bPlotObject)
        {
            CExoString sTag(pItem->m_sTag.CStr());
            CreateItemEntry(nEntryIndex, lControls, pItem->GetId(), FALSE, sTag);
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
// PC 0x00725F90 GOG 0x00725CA0 Xbox 0x0010E890
void CSWGuiCreateItem::PopulateStore()
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;
    int nComponents;

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(m_nCreatureId);
    if (pCreature != NULL)
    {
        nComponents = pCreature->GetComponent();
        m_nComponents = nComponents;
        m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(nComponents));
    }
}
// PC 0x00726010 GOG 0x00725D20 Xbox 0x0010E8E0
BOOL CSWGuiCreateItem::CheckBreakdownFilter(CSWSItem* pItem,
                                            CSWSCreature* pCreature, int nSlot)
{
    BOOL bResult = FALSE;

    if (pItem == NULL || pCreature == NULL)
        return FALSE;

    switch (m_nBreakdownFilter)
    {
    case 0:
        bResult = TRUE;
        break;
    case 1:
        if (pItem->GetBaseItem() != NULL)
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_RIGHTHAND | INVENTORY_SLOT_LEFTHAND)) != 0;
        break;
    case 2:
        if (pItem->GetBaseItem() != NULL)
            bResult = (pItem->GetBaseItem()->m_nEquipableSlots &
                       (INVENTORY_SLOT_HEAD | INVENTORY_SLOT_ARMOUR |
                        INVENTORY_SLOT_HANDS | INVENTORY_SLOT_RIGHTRING |
                        INVENTORY_SLOT_NECK | INVENTORY_SLOT_BELT |
                        INVENTORY_SLOT_ARMS)) != 0;
        break;
    case 3:
        if (pCreature->GetClientCreature() != NULL)
        {
#ifdef _XBOX
            if (pCreature->GetClientCreature()->IsLeaderUsableItem(pItem, nSlot) &&
#else
            if (pCreature->GetClientCreature()->IsLeaderUsableItem(pItem, nSlot,
                                                                  0xFF) &&
#endif
                pCreature->CanUseItem(pItem, FALSE, TRUE))
                bResult = TRUE;
            else
                bResult = FALSE;
        }
        break;
    case 4:
        bResult = TRUE;
        if (pItem->GetBaseItem() != NULL)
        {
            if (pItem->GetBaseItem()->m_nItemType == 24)
                bResult = FALSE;
            if (pItem->GetBaseItem()->m_nEquipableSlots != 0)
                bResult = FALSE;
        }
        if (pCreature->GetClientCreature() != NULL)
        {
#ifdef _XBOX
            if (pCreature->GetClientCreature()->IsLeaderUsableItem(pItem, nSlot) &&
#else
            if (pCreature->GetClientCreature()->IsLeaderUsableItem(pItem, nSlot,
                                                                  0xFF) &&
#endif
                pCreature->CanUseItem(pItem, FALSE, TRUE))
                bResult = FALSE;
        }
        break;
    default:
        bResult = FALSE;
        break;
    }
    if (pItem->GetCost() == 0)
        bResult = FALSE;
    return bResult;
}
// PC 0x007333E0 GOG 0x007330F0 Xbox 0x0011C540
void CSWGuiCreateItem::OnPanelAdded()
{
    if (g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemComponent < 0)
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemComponent = 0;
    if (m_pUpgradeSelection != NULL && m_pUpgradeSelection->m_bDisableUpgrade)
#ifdef _XBOX
        m_lblCancel.m_cText.m_cParams.SetStrRef(1582);
    else
        m_lblCancel.m_cText.m_cParams.SetStrRef(219);
#else
        m_btnCancel.m_cText.m_cParams.SetStrRef(1582);
    else
        m_btnCancel.m_cText.m_cParams.SetStrRef(219);
#endif
    m_nCreateFilter = 4;
    UpdateCreateFilters();
    InitializeStoreType();
    SetItemList();
    PopulateStore();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    ShowBuyGUI();
}
// PC 0x0072C130 GOG 0x0072BE40 Xbox 0x00111F10
void CSWGuiSwoopUpgrade::OnUpgradeSelected(CSWGuiControl* pControl)
{
    if (!pControl->m_bSelected)
        return;
    if (pControl->GetEvent() == GUIEVENT_START_BUTTON)
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)pControl;
    if (pEntry == NULL)
        return;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CItemRepository* pRepository = pServer->GetPartyTable()->GetPartyItems();
    int nSlot = m_pItemListControl->m_nIndex;
    {
        int nUpgradeIndex = pEntry->m_nUpgradeIndex;
        if (nUpgradeIndex == -1 &&
            pEntry->m_oidItem != OBJECT_INVALID)
            goto Exit;
    }

    {
    CSWSItem*& pOldItem = m_apItemEntries[nSlot];
    if (pOldItem != NULL)
    {
        pOldItem->SetPossessor(pServer->GetPlayerCreatureId(),
                                            FALSE, FALSE, OBJECT_INVALID);
        int nIndex = m_aItemsAdded.IndexOf(pOldItem);
        if (nIndex != -1)
        {
            m_aItemsAdded.DelIndex(nIndex);
            pRepository->AddItem(&pOldItem, TRUE, FALSE, FALSE);
        }
        else
        {
            pRepository->AddItem(&pOldItem, TRUE, FALSE, FALSE);
            m_aItemsTaken.Add(pOldItem);
        }
        if (nSlot != CSWGuiUpgrade::UPGRADE_SLOT_COLOR_CRYSTAL ||
            m_nItemListMode != CSWGuiUpgrade::ITEMLIST_LIGHTSABER)
        {
            CSWSItem* pUpgradeItem = pOldItem;
            pUpgradeItem->m_anUpgradeSlot[nSlot] = -1;
        }
        pOldItem = NULL;
    }
    OBJECT_ID oidItem = pEntry->m_oidItem;
    CSWSItem* pItem = pServer->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        int nIndex = m_aItemsTaken.IndexOf(pItem);
        if (nIndex != -1)
        {
            m_aItemsTaken.DelIndex(nIndex);
            int nStackSize = pItem->m_nStackSize;
            if (nStackSize > 1)
                pItem = pItem->SplitItem(1);
            else
                pRepository->RemoveItem(pItem);
        }
        else
        {
            int nStackSize = pItem->m_nStackSize;
            if (nStackSize > 1)
                pItem = pItem->SplitItem(1);
            else
                pRepository->RemoveItem(pItem);
            m_aItemsAdded.Add(pItem);
        }
        int nRows = m_pUpgradeTable->GetNumRows();
        int nUpgradeRow = 0;
        for (int nRow = 0; nRow < nRows; nRow++)
        {
            CExoString sTemplate;
            m_pUpgradeTable->GetCExoStringEntry(nRow, "template", &sTemplate);
            if (stricmp(pItem->m_sTag.CStr(), sTemplate.CStr()) == 0)
            {
                nUpgradeRow = nRow;
                break;
            }
        }
        m_anUpgradeRows[nSlot] = nUpgradeRow;
        m_apItemEntries[nSlot] = pItem;
        m_anUpgradeProperties[nSlot] = pEntry->m_nUpgradeIndex;
    }
    }
Exit:
    ShowItems(FALSE);
    m_bItemListShown = 0;
    SetActiveControl(m_pItemListControl, FALSE);
    UpdateItems();
    OnEnterSlot(m_pActiveControl);
}
// PC 0x0072C410 GOG 0x0072C120 Xbox 0x001121B0
void CSWGuiSwoopUpgrade::CloseItems(CSWGuiControl* pControl)
{
    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    if (m_bItemListShown)
    {
        ShowItems(FALSE);
        m_bItemListShown = 0;
        SetActiveControl(m_pItemListControl, FALSE);
        UpdateItems();
        OnEnterSlot(m_pActiveControl);
    }
    else
    {
        CancelPanel();
        g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSwoopUpgradeScreen();
    }
}
// PC 0x0072C490 GOG 0x0072C1A0 Xbox 0x00112220
CSWUpgradeItemEntry* CSWGuiSwoopUpgrade::CreateItemEntry(OBJECT_ID oidItem, int nUpgradeIndex)
{
    int nWidth = m_lbItems.m_cItemExtent.m_nWidth -
                 2 * m_lbItems.m_nPadding;
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;
    CSWUpgradeItemEntry* pEntry = new CSWUpgradeItemEntry;

    pEntry->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, nWidth, FALSE);
    pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnControlEntered);
    pEntry->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnUpgradeSelected);
    pEntry->AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnUpgradeSelected);
    pEntry->SetItem(oidItem, FALSE, OBJECT_INVALID, 0);
    pEntry->m_nUpgradeIndex = nUpgradeIndex;
    return pEntry;
}
// PC 0x0072EE80 GOG 0x0072EB90 Xbox 0x0011B400
void CSWGuiUpgrade::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            if (m_bItemListShown)
            {
                CloseItems();
            }
            else
            {
                CancelPanel();
            }
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_X_BUTTON:
            OnAssemble(NULL);
            break;
#ifdef _XBOX
        case GUIEVENT_A_BUTTON:
            if (m_lbItems.m_bVisible)
            {
                CSWGuiControl* pSelected = m_lbItems.GetSelectedControl();
                if (pSelected != NULL && ((CSWUpgradeItemEntry*)pSelected)->m_bDisabled)
                {
                    OnDisabledSelected(m_lbItems.GetSelectedControl());
                }
            }
            break;
#endif
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x00732470 GOG 0x00732180 Xbox 0x0011B950
void CSWGuiCreateItem::InitializeStoreType()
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
            ShowBuyGUI();
            return;
        case CSWSStore::BuySellFlagSell:
            m_lblX.SetVisible(FALSE);
            m_lblExamine.SetVisible(FALSE);
            ShowSellGUI();
            return;
        case CSWSStore::BuySellFlagBoth:
            m_lblX.SetVisible(TRUE);
            m_lblExamine.SetVisible(TRUE);
            ShowBuyGUI();
            return;
        }
    }
}
#ifndef _XBOX
// PC 0x0072EF70 GOG 0x0072EC80
void CSWGuiCreateItem::OnAcceptPicked(CSWGuiControl* pControl)
{
    if (m_bBuyMode)
    {
        CSWGuiControl* pSelected = m_lbxShopItems.GetSelectedControl();
        if (pSelected != NULL)
            OnControlStoreAButton(pSelected);
    }
#ifndef _XBOX
    else
    {
        CSWGuiControl* pSelected = m_lbxInventoryItems.GetSelectedControl();
        if (pSelected != NULL)
            OnControlInvAButton(pSelected);
    }
#endif
}
#endif
// PC 0x00726180 GOG 0x00725E90 Xbox 0x0010EBB0
#ifdef _XBOX
void CSWGuiCreateItem::CloseCreateItem()
{
    if (m_pUpgradeSelection != NULL && m_pUpgradeSelection->m_bDisableUpgrade)
    {
        m_pUpgradeSelection->HandleInputEvent(GUIEVENT_B_BUTTON, 1);
    }
    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
#else
void CSWGuiCreateItem::CloseCreateItem(CSWGuiControl* pControl)
{
    if (m_pUpgradeSelection != NULL && m_pUpgradeSelection->m_bDisableUpgrade)
    {
        m_pUpgradeSelection->HandleInputEvent(GUIEVENT_B_BUTTON, 1);
    }
    else
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    }
#endif
    SetToBeRemoved(FALSE);
    m_pManager->PopModalPanel();
}
// PC 0x007261E0 GOG 0x00725EF0
void CSWGuiCreateItem::UpdateBreakdownFilters()
{
    for (int i = 0; i < 5; i++)
    {
#ifdef _XBOX
        if (i == m_nBreakdownFilter)
        {
            m_alblBreakdownFilters[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_alblBreakdownFilters[i].m_cText.m_cParams.m_bPulsing = 1;
        }
        else
        {
            m_alblBreakdownFilters[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_UPGRADE_TEXT);
            m_alblBreakdownFilters[i].m_cText.m_cParams.m_bPulsing = 0;
        }
#else
        if (m_abtnBreakdownFilters[i].m_nIndex == m_nBreakdownFilter)
            m_abtnBreakdownFilters[i].m_cText.m_cParams.SetDefaultColor(
                CGuiInGame::COLOR_NEW_HIGHLIGHT);
        else
            m_abtnBreakdownFilters[i].m_cText.m_cParams.SetDefaultColor(
                CGuiInGame::COLOR_UPGRADE_TEXT);
#endif
    }
}
// PC 0x00732500 GOG 0x00732210 Xbox 0x0011B9E0
void CSWGuiCreateMedicalItem::SetItemList()
{
    CItemRepository* pRepository = m_pStore->m_pItemRepository;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetPlayerCreature();
    C2DA* pTable = g_pRules->m_p2DArrays->m_pChemicalCreate;

    for (int i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL)
            delete pItem;
    }
    pRepository->ClearItems();
    if (pTable == NULL)
        return;

    CExoString sLabel;
    for (int nRow = 0; nRow < pTable->GetNumRows(); nRow++)
    {
        int nGroup;
        int nSkill;
        int nBaseSkill;

        if (!pTable->GetINTEntry(nRow, "group", &nGroup))
            return;
        if (!pTable->GetINTEntry(nRow, "skillLevel", &nSkill))
            return;
        if (!pTable->GetINTEntry(nRow, "base_skill", &nBaseSkill))
            return;
        if (nSkill <= pCreature->GetStats()->GetSkillRank(nBaseSkill, NULL) + 8 &&
            nGroup == m_nCreateFilter)
        {
            CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
            pTable->GetCExoStringEntry(nRow, "label", &sLabel);
            pItem->LoadFromTemplate(sLabel.CStr());
            m_pStore->AcquireItem(pItem, TRUE);
        }
    }
    PopulateStoreItemListBox();
}
// PC 0x00726220 GOG 0x00725F30 Xbox 0x0010EC60
void CSWGuiCreateItem::UpdateCreateFilters()
{
    for (int i = 0; i < 5; i++)
    {
#ifdef _XBOX
        if (i == m_nCreateFilter)
        {
            m_alblCreateFilters[i].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_alblCreateFilters[i].m_cText.m_cParams.m_bPulsing = 1;
        }
        else
        {
            m_alblCreateFilters[i].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_UPGRADE_TEXT);
            m_alblCreateFilters[i].m_cText.m_cParams.m_bPulsing = 0;
        }
#else
        if (m_abtnCreateFilters[i].m_nIndex == m_nCreateFilter)
            m_abtnCreateFilters[i].m_cText.m_cParams.SetDefaultColor(
                CGuiInGame::COLOR_NEW_HIGHLIGHT);
        else
            m_abtnCreateFilters[i].m_cText.m_cParams.SetDefaultColor(
                CGuiInGame::COLOR_UPGRADE_TEXT);
#endif
    }
}
// PC 0x00726260 GOG 0x00725F70 Xbox 0x0010C850
unsigned long CSWGuiCreateItem::GetItemBuyValue(CSWSItem* pItem)
{
    if (pItem == 0)
        return 0;
    return max(1u, pItem->GetCost() / COMPONENT_VALUE_DIVISOR);
}
// PC 0x0072C580 GOG 0x0072C290 Xbox 0x00119150
void CSWGuiUpgradeSelection::PopulateItemList()
{
    CExoArrayList<CSWGuiControl*> aItems;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWPartyTable* pParty = pServer->GetPartyTable();
    CItemRepository* pRepository = pParty->GetPartyItems();
#ifdef _XBOX
    CSWGuiListBox* pListBox = &m_lbUpgradelist;
    CSWGuiButton* pProto = (CSWGuiButton*)pListBox->m_pProtoItem;
    int nWidth = pListBox->m_cItemExtent.m_nWidth -
                 2 * pListBox->m_nPadding;
#else
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbUpgradelist.m_pProtoItem;
    int nWidth = m_lbUpgradelist.m_cItemExtent.m_nWidth -
                 2 * m_lbUpgradelist.m_nPadding;
#endif
    C2DA* pTable = new C2DA("upgrade", FALSE);
    pTable->Load2DArray();
    SetDescription("");
    CSWSPlayer* pPlayer = pServer->GetPlayerList()->GetHead()->AsSWSPlayer();
    OBJECT_ID oidPC = pPlayer->m_oidPCObject;
    CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidPC);
    if (pCreature->m_bPlayerCreated)
    {
        GetPlayerItems(pCreature, aItems, pTable);
        for (unsigned int i = 0; i < CSWPartyTable::MAX_NPCS; i++)
        {
            if (pParty->GetIsNPCAvailable(i))
            {
                pCreature = pServer->GetCreatureByGameObjectID(
                    pParty->GetNPCObject(i, FALSE, FALSE));
                if (pCreature != NULL)
                    GetPlayerItems(pCreature, aItems, pTable);
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            CSWCCreature* pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(i);
            if (pMember != NULL)
            {
                CSWSCreature* pServerMember = pMember->GetServerCreature();
                if (pServerMember != NULL)
                    GetPlayerItems(pServerMember, aItems, pTable);
            }
        }
    }
    for (unsigned int nItem = 0; nItem < (unsigned int)pRepository->m_lstItems.num; nItem++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
        if (pItem != NULL)
        {
            int nType = pItem->GetUpgradableType(pTable);
            if (nType > 0 && (m_nFilter == 0 || nType == m_nFilter))
            {
                CSWUpgradeItemEntry* pEntry = new CSWUpgradeItemEntry;
                pEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                                   pProto->m_cHilite, nWidth, FALSE);
                pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                 (CSWGuiHandler)&CSWGuiUpgradeSelection::OnItemEntered);
#ifndef _XBOX
                pEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                                 (CSWGuiHandler)&CSWGuiUpgradeSelection::OnItemSelected);
                pEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                                 (CSWGuiHandler)&CSWGuiUpgradeSelection::OnItemSelected);
#endif
                OBJECT_ID oidItem = pItem->GetId();
                pEntry->SetItem(oidItem, FALSE, OBJECT_INVALID, 0);
                aItems.Add(pEntry);
            }
        }
    }
    delete pTable;
#ifndef _XBOX
    CSWGuiListBox* pListBox = &m_lbUpgradelist;
#endif
    pListBox->AddControls(aItems, TRUE, TRUE, FALSE);
#ifdef _XBOX
    if (m_lbUpgradelist.m_lItems.num > 0)
    {
        pListBox->SetSelectedControl(pListBox->GetControl(0), FALSE);
        SetActiveControl(pListBox, FALSE);
        m_lblUpgradeItems.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    else
    {
        m_lblUpgradeItems.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_DARK_TAN);
    }
#else
    if (m_lbUpgradelist.m_lItems.num > 0)
    {
        pListBox->SetSelectedControl(pListBox->GetControl(0), FALSE);
        m_btnUpgradeitems.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_UPGRADE_BORDER;
        CSWGuiTextParams* pParams = &m_btnUpgradeitems.m_cText.m_cParams;
        pParams->SetColor(CGuiInGame::COLOR_UPGRADE_TEXT);
        pParams->SetDefaultColor(CGuiInGame::COLOR_UPGRADE_TEXT);
        m_btnUpgradeitems.SetEnabled(TRUE);
    }
    else
    {
        m_btnUpgradeitems.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_DARK_TAN;
        CSWGuiTextParams* pParams = &m_btnUpgradeitems.m_cText.m_cParams;
        pParams->SetColor(CGuiInGame::COLOR_DARK_TAN);
        pParams->SetDefaultColor(CGuiInGame::COLOR_DARK_TAN);
        m_btnUpgradeitems.SetEnabled(FALSE);
    }
#endif
}
// PC 0x0072C990 GOG 0x0072C6A0 Xbox 0x00115850
void CSWGuiUpgradeItemSelect::BuildUpgradeList()
{

    CExoArrayList<CSWGuiControl*> aItems;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWPartyTable* pParty = pServer->GetPartyTable();
    CItemRepository* pRepository = pParty->GetPartyItems();
    CSWGuiListBox* pListBox = &m_lbItems;
    CSWGuiButton* pProto = (CSWGuiButton*)pListBox->m_pProtoItem;
    int nWidth = pListBox->m_cItemExtent.m_nWidth -
                 2 * pListBox->m_nPadding;
    C2DA* pTable = new C2DA("upgrade", FALSE);
    pTable->Load2DArray();
    OBJECT_ID oidPC = pServer->GetPlayerList()->GetHead()->AsSWSPlayer()->m_oidPCObject;
    CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidPC);
    BuildItemList(pCreature, aItems, pTable);
    for (unsigned int i = 0; i < CSWPartyTable::MAX_NPCS; i++)
    {
        if (pParty->GetIsNPCAvailable(i) && pParty->GetNPCSelectability(i))
        {
            pCreature = pServer->GetCreatureByGameObjectID(
                pParty->GetNPCObject(i, FALSE, TRUE));
            if (pCreature != NULL)
                BuildItemList(pCreature, aItems, pTable);
        }
    }
    for (unsigned int i = 0; i < (unsigned int)pRepository->m_lstItems.num; i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && pItem->GetUpgradableType(pTable) == m_nUpgradeType)
        {
            CSWUpgradeItemEntry* pEntry = new CSWUpgradeItemEntry;
            pEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite, nWidth, FALSE);
            pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                             (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnControlEntered);
            pEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnUpgradableSelected);
            pEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnUpgradableSelected);
            OBJECT_ID oidItem = pItem->GetId();
            pEntry->SetItem(oidItem, FALSE, OBJECT_INVALID, 0);
            aItems.Add(pEntry);
        }
    }
    delete pTable;
    pListBox->AddControls(aItems, TRUE, FALSE, FALSE);
}
// PC 0x0072EFC0 GOG 0x0072ECD0
CSWGuiCreateItem::~CSWGuiCreateItem()
{
    delete m_pStore;
    DeleteItemEntries();
}
// PC 0x007262B0 GOG 0x00725FC0 Xbox 0x0010EE30
void CSWGuiCreateMedicalItem::PopulateStore()
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;
    int nChemicals;

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(m_nCreatureId);
    if (pCreature != NULL)
    {
        nChemicals = pCreature->GetChemical();
        m_nChemicals = nChemicals;
        m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(nChemicals));
    }
}
// PC 0x00726330 GOG 0x00726040 Xbox 0x0004B4A0
void CSWGuiCreateMedicalItem::CloseChemical(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->HideChemicalUpgradeScreen();
}
// PC 0x00726350 GOG 0x00726060
void CSWGuiCreateMedicalItem::UpdateCreateFilters()
{
    for (int i = 0; i < 4; i++)
    {
#ifdef _XBOX
        if (i == m_nCreateFilter)
        {
            m_alblCreateFilters[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_alblCreateFilters[i].m_cText.m_cParams.m_bPulsing = 1;
        }
        else
        {
            m_alblCreateFilters[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_UPGRADE_TEXT);
            m_alblCreateFilters[i].m_cText.m_cParams.m_bPulsing = 0;
        }
#else
        if (m_abtnCreateFilters[i].m_nIndex == m_nCreateFilter)
            m_abtnCreateFilters[i].m_cText.m_cParams.SetDefaultColor(
                CGuiInGame::COLOR_NEW_HIGHLIGHT);
        else
            m_abtnCreateFilters[i].m_cText.m_cParams.SetDefaultColor(
                CGuiInGame::COLOR_UPGRADE_TEXT);
#endif
    }
}
// PC 0x00726390 GOG 0x007260A0 Xbox 0x0010C8A0
unsigned long CSWGuiCreateMedicalItem::GetItemBuyValue(CSWSItem* pItem)
{
    if (pItem == 0)
        return 0;
    return max(1u, pItem->GetCost() / CHEMICAL_VALUE_DIVISOR);
}
// PC 0x0072CC90 GOG 0x0072C9A0 Xbox 0x00119740
void CSWGuiUpgradeItemSelect::FinishUpgrading()
{

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSItem* pItem = m_pUpgradePanel->m_pSelectedItem;
    if (m_pUpgradeItem->m_bShowItemSuffix)
    {
        unsigned long nSlot = m_pUpgradeItem->m_nItemProperty;
        OBJECT_ID oidCreature = m_pUpgradeItem->m_nItemId;
        CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
        pCreature->SetCombatState(TRUE, 2, FALSE);
        BOOL bCanEquip = TRUE;
        if (!pCreature->CanEquipItem(pItem, &nSlot, FALSE, FALSE, FALSE))
        {
            pServer->GetPartyTable()->GetPartyItems()->AddItem(&pItem, TRUE, FALSE, FALSE);
            m_pUpgradeItem->SetItem(pItem->GetId(), FALSE, OBJECT_INVALID, 0);
            bCanEquip = FALSE;
        }
        if (m_bDualWield)
        {
            if (m_bLeftHandItem && !m_bSecondWeaponSet)
            {
                pCreature->EquipItem(INVENTORY_SLOT_RIGHTHAND,
                    pServer->GetItemByGameObjectID(m_oidOtherWeapon), TRUE, FALSE, FALSE);
                if (bCanEquip)
                {
                    pCreature->EquipItem(INVENTORY_SLOT_LEFTHAND, pItem, TRUE, FALSE, FALSE);
                }
            }
            else if (!m_bLeftHandItem && !m_bSecondWeaponSet)
            {
                if (bCanEquip)
                {
                    pCreature->EquipItem(INVENTORY_SLOT_RIGHTHAND, pItem, TRUE, FALSE, FALSE);
                    pCreature->EquipItem(INVENTORY_SLOT_LEFTHAND,
                        pServer->GetItemByGameObjectID(m_oidOtherWeapon), TRUE, FALSE, FALSE);
                }
                else
                {
                    pCreature->EquipItem(INVENTORY_SLOT_RIGHTHAND,
                        pServer->GetItemByGameObjectID(m_oidOtherWeapon), TRUE, FALSE, FALSE);
                }
            }
            else if (m_bLeftHandItem && m_bSecondWeaponSet)
            {
                pCreature->EquipItem(INVENTORY_SLOT_RIGHTHAND2,
                    pServer->GetItemByGameObjectID(m_oidOtherWeapon), TRUE, FALSE, FALSE);
                if (bCanEquip)
                {
                    pCreature->EquipItem(INVENTORY_SLOT_LEFTHAND2, pItem, TRUE, FALSE, FALSE);
                }
            }
            else if (!m_bLeftHandItem && m_bSecondWeaponSet)
            {
                if (bCanEquip)
                {
                    pCreature->EquipItem(INVENTORY_SLOT_RIGHTHAND2, pItem, TRUE, FALSE, FALSE);
                    pCreature->EquipItem(INVENTORY_SLOT_LEFTHAND2,
                        pServer->GetItemByGameObjectID(m_oidOtherWeapon), TRUE, FALSE, FALSE);
                }
                else
                {
                    pCreature->EquipItem(INVENTORY_SLOT_RIGHTHAND2,
                        pServer->GetItemByGameObjectID(m_oidOtherWeapon), TRUE, FALSE, FALSE);
                }
            }
        }
        else if (bCanEquip)
        {
            pCreature->EquipItem(nSlot, pItem, TRUE, FALSE, FALSE);
        }
    }
    else
    {
        pServer->GetPartyTable()->GetPartyItems()->AddItem(&pItem, TRUE, FALSE, FALSE);
    }
    if (m_pPresetItem != 0 && m_bExitAfterUpgrade)
    {
        SetToBeRemoved(FALSE);
        m_pManager->PopModalPanel();
        g_pAppManager->GetClientExoApp()->GetInGameGui()->HideUpgradeScreen();
        m_pPresetItem = 0;
        delete m_pUpgradeItem;
    }
    else if (m_pPresetItem != 0)
    {
        SetToBeRemoved(FALSE);
        m_pManager->PopModalPanel();
        m_pPresetItem = 0;
        m_pSelectionPanel->PopulateItemList();
        delete m_pUpgradeItem;
    }
    else
    {
        if (m_pUpgradeItem->m_oidItem != pItem->GetId())
        {
            BuildUpgradeList();
        }

        for (int i = 0; m_lbItems.m_lItems.num; i++)
        {
            CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)m_lbItems.GetControl(i);
            if (pEntry->m_oidItem == pItem->GetId())
            {
                m_pUpgradeItem = pEntry;
                break;
            }
        }
        m_lbItems.SetSelectedControl(-1, FALSE);
        m_lbItems.SetSelectedControl(m_pUpgradeItem, FALSE);
    }
}
// PC 0x0072D060 GOG 0x0072CD70 Xbox 0x00113440
void CSWGuiUpgrade::VerifyUpgrade(CSWGuiControl* pControl)
{
    int nSlot = m_pActiveControl->m_nIndex;

    if (g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->m_pMessageBox->m_bAccepted != 0)
    {
        InsertUpgrade((CSWSItem*)pControl, nSlot);
        UpdateItems();
        OnEnterSlot(m_pActiveControl);
    }
    else
    {
        ((CSWSItem*)pControl)->m_nUpgrades &=
            ~(1 << (unsigned char)m_anUpgradeProperties[nSlot]);
    }
}
// PC 0x0072F250 GOG 0x0072EF60
void CSWGuiCreateItem::OnPanelRemoved()
{
    DeleteItemEntries();
    CItemRepository* pRepository = m_pStore->m_pItemRepository;
    for (int i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL)
            delete pItem;
    }
    if (m_pUpgradeSelection != NULL)
        m_pUpgradeSelection->PopulateItemList();
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}

// PC 0x007263D0 GOG 0x007260E0 Xbox 0x0010C8E0
void CSWGuiSwoopUpgrade::ShowItems(BOOL bShow)
{
    if (bShow)
    {
        m_3dModel.SetShown(FALSE);
        m_3dModelLs.SetShown(FALSE);
        m_cSlotName.SetShown(FALSE);
        m_cLightsaberSlotName.SetShown(FALSE);
        m_cUpgradeCount.SetShown(FALSE);
        m_cUpgrades.SetShown(FALSE);
        m_cProperty.SetShown(FALSE);
        m_cAssemble.SetShown(FALSE);
        for (int i = 0; i < NUM_SWOOP_SLOTS; i++)
        {
            m_aUpgradeButtons3[i].SetShown(FALSE);
            m_aUpgradeLabels3[i].SetShown(FALSE);
        }
        m_lbItems.SetShown(TRUE);
        return;
    }

    if (m_nItemListMode == CSWGuiUpgrade::ITEMLIST_LIGHTSABER)
    {
        m_3dModel.SetShown(FALSE);
        m_cSlotName.SetShown(FALSE);
        m_cUpgradeCount.SetShown(FALSE);
        m_cUpgrades.SetShown(FALSE);
        m_cProperty.SetShown(FALSE);
        m_cDescriptionBackground.SetShown(FALSE);
        m_lbDesc.SetShown(FALSE);
        m_lblRanalog.SetShown(FALSE);
        m_3dModelLs.SetShown(TRUE);
        m_cLightsaberSlotName.SetShown(TRUE);
        m_cAssemble.SetShown(TRUE);
        m_cLightsaberDescriptionBackground.SetShown(TRUE);
        m_lbDescLs.SetShown(TRUE);
        m_lblRanalogLs.SetShown(TRUE);
        m_cAssemble.SetMoveToControl(0, &m_aUpgradeButtons3[1]);
        m_cAssemble.SetMoveToControl(2, &m_aUpgradeButtons3[4]);
        for (int i = 0; i < NUM_SWOOP_SLOTS; i++)
        {
            m_aUpgradeButtons3[i].SetShown(TRUE);
            m_aUpgradeLabels3[i].SetShown(TRUE);
        }
    }
    else
    {
        m_3dModel.SetShown(TRUE);
        m_cSlotName.SetShown(TRUE);
        m_cUpgradeCount.SetShown(FALSE);
        m_cUpgrades.SetShown(FALSE);
        m_cProperty.SetShown(TRUE);
        m_cAssemble.SetShown(TRUE);
        m_cDescriptionBackground.SetShown(TRUE);
        m_lbDesc.SetShown(TRUE);
        m_lblRanalog.SetShown(TRUE);
        m_3dModelLs.SetShown(FALSE);
        m_cLightsaberSlotName.SetShown(FALSE);
        m_cLightsaberDescriptionBackground.SetShown(FALSE);
        m_lbDescLs.SetShown(FALSE);
        m_lblRanalogLs.SetShown(FALSE);
        m_cAssemble.SetMoveToControl(0, &m_aUpgradeButtons3[1]);
        m_cAssemble.SetMoveToControl(2, &m_aUpgradeButtons3[1]);
        for (int i = 0; i < NUM_SWOOP_SLOTS; i++)
        {
            m_aUpgradeButtons3[i].SetShown(i < 3);
            m_aUpgradeLabels3[i].SetShown(i < 3);
        }
    }
    m_lbItems.SetShown(FALSE);
}
// PC 0x0072D0D0 GOG 0x0072CDE0 Xbox 0x0011A750
void CSWGuiUpgrade::OnAssemble(CSWGuiControl* pControl)
{
#ifndef _XBOX
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
        {
            m_pManager->PlayGuiSound((char)pControl->m_nClickSound);
        }
#else
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_UPGRADE);
#endif
        m_pItemSelect->FinishUpgrading();
        m_bDeferredRemoval = 0;
        if (m_nExitState != EXITSTATE_DELETE)
        {
            m_nExitState = EXITSTATE_REMOVE;
        }
        m_pManager->PopModalPanel();
    }
}
// PC 0x00726660 GOG 0x00726370 Xbox 0x0010CB70
void CSWGuiSwoopUpgrade::OnPanelRemoved()
{
    CSWSItem* pItem;
    int i;
    m_nItemListMode = 0;
    m_pSelectedItem = 0;
    pItem = m_pSelectedItemCopy;
    if (pItem != NULL)
    {
        delete pItem;
        m_pSelectedItemCopy = 0;
    }
    for (i = 0; i < NUM_SWOOP_SLOTS; i++)
    {
        if (m_apItemEntries[i] != 0)
        {
            delete m_apItemEntries[i];
            m_apItemEntries[i] = 0;
        }
    }
    m_aItemsTaken.num = 0; m_aItemsAdded.num = 0;
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x007266C0 GOG 0x007263D0 Xbox 0x0010F000
void CSWGuiSwoopUpgrade::UpdateItems()
{
    CResRef cIcon;
    CExoString sDescription;
    for (int i = 0; i < NUM_SWOOP_UPGRADE_SLOTS; i++)
    {
        if (m_apItemEntries[i] != 0)
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                m_apItemEntries[i]->GetBaseItemType());
            cIcon = m_apItemEntries[i]->GetIcon();
        }
        else
        {
            cIcon = SWOOP_SLOT_INFO[i].pszIcon;
        }
        m_aUpgradeLabels3[i].m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
    }
}
// PC 0x007267A0 GOG 0x007264B0 Xbox 0x0010F0C0
void CSWGuiSwoopUpgrade::OnEnterSlot(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        int nSlot = pControl->m_nIndex;
        unsigned long nStrRef = SWOOP_SLOT_INFO[nSlot].nStrRef;
        int nCount = 0;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->GetPartyTable()->GetPartyItems()->FindItemWithTag(
                m_asUpgradeTemplates[nSlot]));
        if (pItem != NULL)
        {
            nCount = pItem->m_nStackSize;
        }
        if (m_apItemEntries[nSlot] != 0)
        {
            CExoString sName;
            CExoLocString sItemName = m_apItemEntries[nSlot]->m_sLocalizedName;
            sItemName.GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(),
                                &sName, 0);
            int nTag = sName.Find('<');
            int nToken = sName.Find('{');
            if (nTag != -1 || nToken != -1)
            {
                CSWCCreature* pPlayerCharacter =
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
                g_pSWTlkTable->ParseStr(sName, pPlayerCharacter, 1, 1);
            }
            m_cSlotName.m_cText.m_cParams.SetText(sName);
            m_cProperty.m_cText.m_cParams.SetText(sName);
            int nDescStrRef = 0;
            CExoString& sTag = m_apItemEntries[nSlot]->GetTag();
            CExoString sTemplate;
            for (int i = 0; i < m_pUpgradeTable->m_nNumRows; i++)
            {
                m_pUpgradeTable->GetCExoStringEntry(i, "template", &sTemplate);
                if (sTag.LowerCase() == sTemplate.LowerCase())
                {
                    int nLevel;
                    m_pUpgradeTable->GetINTEntry(i, "level", &nLevel);
                    m_pUpgradeTable->GetINTEntry(i, "desc_strref", &nDescStrRef);
                    CExoString sDescription = g_pTlkTable->GetSimpleString(nDescStrRef);
                    m_cProperty.m_cText.m_cParams.SetText(sDescription + " " + nLevel);
                }
            }
        }
        else
        {
            m_cProperty.m_cText.m_cParams.SetStrRef(nStrRef);
            m_cSlotName.m_cText.m_cParams.SetStrRef(nStrRef);
        }
        m_cUpgradeCount.m_cText.m_cParams.SetText(nCount);
        m_cUpgrades.m_cText.m_cParams.SetStrRef(CSWGuiUpgrade::STRREF_UPGRADES);
        if (nCount == 0 && m_apItemEntries[nSlot] == 0)
        {
            m_lblAAction.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
            m_lblAAction.m_cText.m_cParams.SetStrRef(CSWGuiUpgrade::STRREF_EQUIP);
        }
        else
        {
            m_lblAAction.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
            m_lblAAction.m_cText.m_cParams.SetStrRef(m_apItemEntries[nSlot] != 0 ? CSWGuiUpgrade::STRREF_UNEQUIP : CSWGuiUpgrade::STRREF_EQUIP);
        }
    }
}
// PC 0x00726C90 GOG 0x007269A0 Xbox 0x0010CBE0
void CSWGuiSwoopUpgrade::OnEnterAssemble(CSWGuiControl* pControl)
{
    m_lblAAction.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
    m_lblAAction.m_cText.m_cParams.SetStrRef(CSWGuiUpgrade::STRREF_ASSEMBLE);
    m_cSlotName.m_cText.m_cParams.SetText("");
    m_cLightsaberSlotName.m_cText.m_cParams.SetText("");
    m_cUpgradeCount.m_cText.m_cParams.SetText("");
    m_cProperty.m_cText.m_cParams.SetText("");
    m_cUpgrades.m_cText.m_cParams.SetText("");
}
// PC 0x0072D130 GOG 0x0072CE40 Xbox 0x0011A7A0
void CSWGuiUpgrade::CancelPanel()
{

    CSWSItem* pItem;
    CItemRepository* pPartyItems;
    int i;

    delete m_pSelectedItem;
    m_pSelectedItem = m_pSelectedItemCopy;
    m_pSelectedItemCopy = 0;
    pPartyItems = g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems();
    for (i = 0; i < m_aItemsAdded.num; i++)
    {
        pItem = m_aItemsAdded[i];
        for (int j = 0; j < NUM_UPGRADE_SLOTS; j++)
        {
            if (pItem == m_apItemEntries[j])
            {
                m_apItemEntries[j] = 0;
                break;
            }
        }
        pPartyItems->AddItem(&pItem, TRUE, FALSE, FALSE);
    }
    for (i = 0; i < m_aItemsTaken.num; i++)
    {
        pItem = m_aItemsTaken[i];
        if (pItem->m_nStackSize > 1)
        {
            pItem->m_nStackSize--;
        }
        else
        {
            pPartyItems->RemoveItem(pItem);
            delete pItem;
        }
    }
    m_pItemSelect->FinishUpgrading();
    m_bDeferredRemoval = 0;
    if (m_nExitState != EXITSTATE_DELETE)
    {
        m_nExitState = EXITSTATE_REMOVE;
    }
    m_pManager->PopModalPanel();
}
// PC 0x00726DF0 GOG 0x00726B00 Xbox 0x00115660
void CSWGuiSwoopUpgrade::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_RIGHT_STICK_DOWN:
            if (m_nItemListMode == CSWGuiUpgrade::ITEMLIST_LIGHTSABER)
            {
                m_lbDescLs.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            }
            else
            {
                m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            }
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            if (m_nItemListMode == CSWGuiUpgrade::ITEMLIST_LIGHTSABER)
            {
                m_lbDescLs.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            }
            else
            {
                m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            }
            break;
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x00726E60 GOG 0x00726B70
void CSWGuiSwoopUpgrade::OnAssemble(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
        {
            m_pManager->PlayGuiSound((char)pControl->m_nClickSound);
        }
        for (int i = 0; i < NUM_SWOOP_SLOTS; i++)
        {
            if (m_anUpgradeRows[i] != 0)
            {
                g_pAppManager->GetServerExoApp()->GetPartyTable()->SetSwoopUpgrade(i, m_anUpgradeRows[i]);
            }
        }
        g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSwoopUpgradeScreen();
    }
}
// PC 0x0072F2B0 GOG 0x0072EFC0 Xbox 0x00117670
int CSWGuiCreateItem::CreateItemEntry(int& nEntries,
                                      CExoArrayList<CSWGuiControl*>& lControls,
                                      OBJECT_ID oidItem, BOOL bInventory,
                                      CExoString sTemplate)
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
#ifdef _XBOX
        pEntry = new CSWGuiStoreItemEntry;
        pEntries->Add(pEntry);
        pEntry->m_nClickSound = CSWGuiControl::GUISOUND_NONE;
        if (!bInventory)
        {
            CSWGuiButton* pProto = m_lbxShopItems.m_pProtoItem->AsButton();
            int nWidth = m_lbxShopItems.m_cItemExtent.m_nWidth -
                         2 * m_lbxShopItems.m_nPadding;
            pEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite, nWidth);
            pEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiCreateItem::OnControlStoreAButton);
        }
        pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiCreateItem::OnControlEntered);
#else
        CSWGuiStoreItemEntry* pNewEntry = new CSWGuiStoreItemEntry;
        pEntry = pNewEntry;
        pEntries->Add(pNewEntry);
        pNewEntry->m_nClickSound = CSWGuiControl::GUISOUND_NONE;
        if (bInventory)
        {
            CSWGuiButton* pProto = m_lbxInventoryItems.m_pProtoItem->AsButton();
            int nWidth = m_lbxInventoryItems.m_cItemExtent.m_nWidth -
                         2 * m_lbxInventoryItems.m_nPadding;
            pNewEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite, nWidth);
            pNewEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiCreateItem::OnControlInvAButton);
        }
        else
        {
            CSWGuiButton* pProto = m_lbxShopItems.m_pProtoItem->AsButton();
            int nWidth = m_lbxShopItems.m_cItemExtent.m_nWidth -
                         2 * m_lbxShopItems.m_nPadding;
            pNewEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite, nWidth);
            pNewEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiCreateItem::OnControlStoreAButton);
        }
        pNewEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiCreateItem::OnControlEntered);
#endif
    }
    if (!bInventory)
    {
        C2DA* pTable;
        if (m_sCreateTable.IsEmpty())
        {
            pTable = g_pRules->Get2DArrays()->m_pItemCreate;
        }
        else
        {
            pTable = new C2DA(m_sCreateTable, FALSE);
            pTable->Load2DArray();
        }
        if (pTable == NULL)
            return 0;

        CExoString sTag;
        int nFoundRow = -1;
        for (int nRow = 0; nRow < pTable->GetNumRows(); nRow++)
        {
            if (!pTable->GetCExoStringEntry(nRow, "OverrideTag", &sTag))
                sTag = "";
            if (sTag.IsEmpty())
            {
                if (!pTable->GetCExoStringEntry(nRow, "label", &sTag))
                    return 0;
            }
            if (sTag.CompareNoCase(sTemplate))
            {
                nFoundRow = nRow;
                break;
            }
        }
        if (nFoundRow != -1)
        {
            pEntry->m_nUpgradeRow = nFoundRow;
            int nBaseSkill = -1;
            int nSkill = -1;
            if (!pTable->GetINTEntry(nFoundRow, "base_skill", &nBaseSkill))
                return 0;
            if (!pTable->GetINTEntry(nFoundRow, "skill", &nSkill))
                return 0;
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSCreature* pCreature = pServer->GetPlayerCreature();
            if (nSkill > pCreature->GetStats()->GetSkillRank(nBaseSkill, NULL))
            {
                pEntry->SetColors(CGuiInGame::DISABLED_TEXT, CGuiInGame::DISABLED_TEXT,
                                  CGuiInGame::COLOR_NEW_HIGHLIGHT,
                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pEntry->m_bSkillRequirementMet = FALSE;
            }
            else
            {
                pEntry->SetColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                  CGuiInGame::COLOR_UPGRADE_TEXT,
                                  CGuiInGame::COLOR_UPGRADE_TEXT,
                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pEntry->m_bSkillRequirementMet = TRUE;
            }
        }
        else
        {
            CExoString sError = "CreateItem::CreateItemEntry() -- Could not find a row for an item. Major error: ";
            sError = sError + sTemplate;
        }
        if (!m_sCreateTable.IsEmpty())
        {
            pTable->Unload2DArray();
            delete pTable;
        }
    }
    else
    {
        pEntry->SetColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                          CGuiInGame::COLOR_UPGRADE_TEXT,
                          CGuiInGame::COLOR_NEW_HIGHLIGHT,
                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    pEntry->SetItem(oidItem, FALSE, -1);
    pEntry->SetActive(FALSE);
    lControls.Add(pEntry);
    nEntries++;
    return 0;
}
// PC 0x00726EE0 GOG 0x00726BF0
CSWGuiUpgradeSelection::~CSWGuiUpgradeSelection()
{
    m_lbDescription.ClearItems();
    m_lbUpgradelist.ClearItems();
    if (m_pItemSelect != 0)
    {
        delete m_pItemSelect;
        m_pItemSelect = 0;
    }
}
// PC 0x00727010 GOG 0x00726D20 Xbox 0x001122F0
void CSWGuiUpgradeSelection::OnItemEntered(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)pControl;
        if (pEntry->m_oidItem != OBJECT_INVALID)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEntry->m_oidItem);
            CExoString sDescription;
            sDescription = pItem->GetPropertyDescription();
            if (sDescription != "")
            {
                SetDescription(sDescription);
            }
            else
            {
                SetDescription(g_pAppManager->GetClientExoApp()->GetGUIString(CSWGuiUpgrade::STRREF_NO_DESCRIPTION));
            }
        }
        else
        {
            SetDescription("");
        }
    }
}
// PC 0x00727130 GOG 0x00726E40 Xbox 0x0010FA30
CSWGuiUpgradeItemSelect::~CSWGuiUpgradeItemSelect()
{
    m_lbItems.ClearItems();
    m_lbDescription.ClearItems();
    if (m_pUpgradePanel != 0)
    {
        delete m_pUpgradePanel;
        m_pUpgradePanel = 0;
    }
}
// PC 0x0072D270 GOG 0x0072CF80
void CSWGuiCreateItem::OnControlInvAButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        OBJECT_ID oidItem =
            static_cast<CSWGuiStoreItemEntry*>(pControl)->m_oidItem;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
        {
            for (int i = 0; i < CSWGuiUpgrade::NUM_UPGRADE_SLOTS; i++)
            {
                int nUpgrade = pItem->m_anUpgradeSlot[i];
                if (nUpgrade >= 0)
                {
                    CSWGuiMessageBox* pMessageBox =
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                    pMessageBox->SetAllowCancel(FALSE);
                    pMessageBox->SetMessage(STRREF_REMOVE_UPGRADES_FIRST);
                    pMessageBox->SetCallback(NULL, 0, NULL);
                    pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
                    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                        pMessageBox, 1, TRUE);
                    return;
                }
            }
            CServerExoApp* pCreatureServer = g_pAppManager->GetServerExoApp();
            CSWSCreature* pCreature = pCreatureServer->GetPlayerCreature();
            unsigned int nConfirmationValue;
            if (pCreature != NULL && pCreature->m_pStats->GetLevel() * CONFIRM_VALUE_PER_LEVEL <= MAX_BREAKDOWN_CONFIRM_VALUE)
            {
                CSWSCreatureStats* pStats = pCreature->GetStats();
                nConfirmationValue = pStats->GetLevel() * CONFIRM_VALUE_PER_LEVEL;
            }
            else
                nConfirmationValue = MAX_BREAKDOWN_CONFIRM_VALUE;
            if (max(1u, pItem->GetCost() / COMPONENT_VALUE_DIVISOR) * m_fRepairFactor >
                nConfirmationValue)
            {
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                CExoString sMessage;
                g_pTlkTable->SetCustomToken(0, CExoString(nConfirmationValue));
                sMessage = g_pSWTlkTable->Fetch(STRREF_CONFIRM_BREAKDOWN_VALUE, NULL, 0, 0);
                pMessageBox->SetAllowCancel(TRUE);
                pMessageBox->SetMessage(sMessage);
                pMessageBox->SetCallback(this,
                    (CSWGuiHandler)&CSWGuiCreateItem::SellItemCallback, pControl);
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                    pMessageBox, 1, TRUE);
            }
            else
                SellItem(pItem);
        }
    }
}
// PC 0x00727210 GOG 0x00726F20 Xbox 0x00112400
void CSWGuiUpgradeItemSelect::OnControlEntered(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)pControl;
        if (pEntry->m_oidItem != OBJECT_INVALID)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()
                ->GetItemByGameObjectID(pEntry->m_oidItem);
            if (pItem != NULL)
            {
                SetDescription(pItem->GetPropertyDescription());
            }
            else
            {
                SetDescription("");
            }
        }
        else
        {
            SetDescription("");
        }
    }
}
// PC 0x007272F0 GOG 0x00727000 Xbox 0x0010FD60
CSWGuiUpgrade::~CSWGuiUpgrade()
{
    m_lbItems.ClearItems();
    m_lbDesc.ClearItems();
    if (m_pUpgradeTable != 0)
    {
        delete m_pUpgradeTable;
        m_pUpgradeTable = 0;
    }
    if (m_pCrystalTable != 0)
    {
        delete m_pCrystalTable;
        m_pCrystalTable = 0;
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
unsigned char CSWGuiUpgrade::GetNumUpgrades()
{
    unsigned char nSlots = 0;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
        nSlots = 6;
        break;
    case ITEMLIST_BLASTER:
    case ITEMLIST_MELEE:
        nSlots = 3;
        break;
    case ITEMLIST_ARMOR:
        nSlots = 2;
        break;
    }
    return nSlots;
}
#endif
// PC 0x00727560 GOG 0x00727270 Xbox 0x001125E0
void CSWGuiUpgrade::CloseItems()
{
    CSWGuiControl* pControl;

    ShowItems(FALSE);
    pControl = (CSWGuiControl*)m_pItemListControl;
    m_bItemListShown = 0;
    SetActiveControl(pControl, FALSE);
    UpdateItems();
    OnEnterSlot(m_pActiveControl);
}
// PC 0x00731870 GOG 0x00731580
void CSWGuiCreateItem::ShowBuyGUI()
{
#ifdef _XBOX
    CSWGuiListBox* pActiveList;

    m_bBuyMode = TRUE;
    pActiveList = &m_lbxShopItems;
    pActiveList->SetVisible(TRUE);
    m_lblRelatedSkill.SetVisible(TRUE);
    m_lblRelatedSkill.m_cText.m_cParams.SetText("");
    m_lblTitle.m_cText.m_cParams.SetStrRef(111574);
    m_lbxDescriptionInv.SetVisible(FALSE);
    m_lbxDescription.SetVisible(TRUE);
    for (int i = 0; i < 5; i++)
        m_alblCreateFilters[i].SetVisible(TRUE);
    for (int i = 0; i < 5; i++)
        m_alblBreakdownFilters[i].SetVisible(FALSE);
    m_alblBars[4].SetVisible(TRUE);
    m_alblBars[5].SetVisible(TRUE);
    for (int i = 0; i < CREATEITEM_NUM_ITEM_SLOTS; i++)
        m_aItemButtons[i].SetVisible(FALSE);
    m_lblCost.m_cText.m_cParams.SetStrRef(48376);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48379);
    m_lblExamine.m_cText.m_cParams.SetStrRef(48373);
    m_lblCost.m_cText.m_cParams.SetStrRef(48376);
    SetActiveControl(pActiveList, FALSE);
    PopulateStoreItemListBox();
#else
    CSWGuiListBox* pActiveList;

    m_bBuyMode = TRUE;
    pActiveList = &m_lbxShopItems;
    CSWGuiListBox* pInactiveList = &m_lbxInventoryItems;
    pInactiveList->SetVisible(FALSE);
    pActiveList->SetVisible(TRUE);
    m_lblRelatedSkill.SetVisible(TRUE);
    m_lblRelatedSkill.m_cText.m_cParams.SetText("");
    m_lblTitle.m_cText.m_cParams.SetStrRef(111574);
    m_lbxDescriptionInv.SetVisible(FALSE);
    m_lbxDescription.SetVisible(TRUE);
    for (int i = 0; i < 5; i++)
        m_abtnCreateFilters[i].SetVisible(TRUE);
    for (int i = 0; i < 5; i++)
        m_abtnBreakdownFilters[i].SetVisible(FALSE);
    m_btnAccept.m_cText.m_cParams.SetStrRef(48379);
    m_btnExamine.m_cText.m_cParams.SetStrRef(48373);
    m_alblBars[1].SetVisible(TRUE);
    m_alblBars[2].SetVisible(TRUE);
    m_lblCost.m_cText.m_cParams.SetStrRef(48376);
    m_lblAccept.m_cText.m_cParams.SetStrRef(48379);
    m_lblExamine.m_cText.m_cParams.SetStrRef(48373);
    m_lblCost.m_cText.m_cParams.SetStrRef(48376);
    SetActiveControl(pActiveList, FALSE);
    PopulateStoreItemListBox();
#endif
}
// PC 0x00733480 GOG 0x00733190 Xbox 0x0011C770
CSWGuiCreateMedicalItem::CSWGuiCreateMedicalItem(CSWGuiManager* pManager,
                                                 OBJECT_ID oidCreature)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    m_nItemCount = 0;

    StartLoadFromLayout("chemical_x");
    InitControl(m_lbxShopItems, "LB_SHOPITEMS", TRUE);
    InitControl(m_lbxInventoryItems, "LB_INVITEMS", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblTitle2, "LBL_TITLE2", TRUE);
    InitControl(m_lblRelatedSkill, "LBL_RELATEDSKILL", TRUE);
    InitControl(m_lbxDescriptionInv, "LB_DESCRIPTIONINV", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblAccept, "LBL_Accept", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblCancel, "LBL_Cancel", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblExamine, "LBL_Examine", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_alblBars[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBars[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBars[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBars[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBars[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBars[5], "LBL_BAR6", TRUE);
    InitControl(m_alblCreateFilters[0], "LBL_CREATE_HEALTH", TRUE);
    InitControl(m_alblCreateFilters[1], "LBL_CREATE_STIMS", TRUE);
    InitControl(m_alblCreateFilters[3], "LBL_CREATE_GRENADES", TRUE);
    InitControl(m_alblCreateFilters[2], "LBL_CREATE_MINES", TRUE);
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblCost, "LBL_COST", TRUE);
    InitControl(m_lblCostValue, "LBL_COST_VALUE", TRUE);
    InitControl(m_lblStock, "LBL_STOCK", TRUE);
    InitControl(m_lblStockValue, "LBL_STOCK_VALUE", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel);
    CSWGuiListBox* pStoreItems = &m_lbxShopItems;
    CSWGuiListBox* pInventoryItems = &m_lbxInventoryItems;
    pStoreItems->m_bShowScrollBar = 1;
    pInventoryItems->m_bShowScrollBar = 1;
    SetActiveControl(&m_lbxShopItems, FALSE);
    pInventoryItems->SetVisible(FALSE);

    m_nPendingAction = 0;
    m_nSelectedEntry = 0;
    m_nPreviousChemicals = 0;
    m_nChemicals = 0;
    m_pStore = new CSWSStore(OBJECT_INVALID);
    m_nCreateFilter = 0;
    SetItemList();
    m_oidCreature = oidCreature;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature;
    if (oidCreature == OBJECT_INVALID)
    {
        OBJECT_ID oidPC =
            pServer->GetPlayerList()->GetHead()->AsSWSPlayer()->m_oidPCObject;
        pCreature = pServer->GetCreatureByGameObjectID(oidPC);
    }
    else
        pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
    m_nCreatureId = pCreature->GetId();
    float fFactor =
        pCreature->GetStats()->GetSkillRank(CSWRules::SKILL_TREAT_INJURY, NULL) * 0.05f;
    if (fFactor >= 1.0f)
        fFactor = 1.0f;
    m_fRepairFactor = fFactor;
    m_bAlternateList = FALSE;
    m_nCreateFilter = 0;
    UpdateCreateFilters();
#else
    m_nItemCount = 0;

    StartLoadFromLayout("chemical_p");
    InitControl(m_lbxShopItems, "LB_SHOPITEMS", TRUE);
    InitControl(m_lbxInventoryItems, "LB_INVITEMS", TRUE);
    InitControl(m_lblCredits, "LBL_CREDITS", TRUE);
    InitControl(m_lblCreditsValue, "LBL_CREDITS_VALUE", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblTitle2, "LBL_TITLE2", TRUE);
    InitControl(m_lblRelatedSkill, "LBL_RELATEDSKILL", TRUE);
    InitControl(m_lbxDescriptionInv, "LB_DESCRIPTIONINV", TRUE);
    InitControl(m_btnAccept, "BTN_Accept", TRUE);
    InitControl(m_btnCancel, "BTN_Cancel", TRUE);
    InitControl(m_btnExamine, "BTN_Examine", TRUE);
    m_btnCancel.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiCreateMedicalItem::CloseChemical);
    m_btnExamine.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnControlXButton);
    InitControl(m_alblBars[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBars[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBars[2], "LBL_BAR3", TRUE);
    InitControl(m_lbxDescriptionInv, "LB_DESCRIPTIONINV", TRUE);
    InitControl(m_abtnCreateFilters[0], "BTN_CREATE_HEALTH", TRUE);
    InitControl(m_abtnCreateFilters[1], "BTN_CREATE_STIMS", TRUE);
    InitControl(m_abtnCreateFilters[3], "BTN_CREATE_GRENADES", TRUE);
    InitControl(m_abtnCreateFilters[2], "BTN_CREATE_MINES", TRUE);
    InitControl(m_lbxDescription, "LB_DESCRIPTION", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblCost, "LBL_COST", TRUE);
    InitControl(m_lblCostValue, "LBL_COST_VALUE", TRUE);
    InitControl(m_lblStock, "LBL_STOCK", TRUE);
    InitControl(m_lblStockValue, "LBL_STOCK_VALUE", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    CSWGuiListBox* pStoreItems = &m_lbxShopItems;
    CSWGuiListBox* pInventoryItems = &m_lbxInventoryItems;
    pStoreItems->m_bShowScrollBar = 1;
    pInventoryItems->m_bShowScrollBar = 1;
    pStoreItems->SetSelectOnLeftClick(TRUE);
    pInventoryItems->SetSelectOnLeftClick(TRUE);
    SetActiveControl(&m_lbxShopItems, FALSE);
    pInventoryItems->SetVisible(FALSE);

    m_nPendingAction = 0;
    m_nSelectedEntry = 0;
    m_nPreviousChemicals = 0;
    m_nChemicals = 0;
    m_pStore = new CSWSStore(OBJECT_INVALID);
    m_nCreateFilter = 0;
    SetItemList();
    m_oidCreature = oidCreature;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature;
    if (oidCreature == OBJECT_INVALID)
    {
        OBJECT_ID oidPC =
            pServer->GetPlayerList()->GetHead()->AsSWSPlayer()->m_oidPCObject;
        pCreature = pServer->GetCreatureByGameObjectID(oidPC);
    }
    else
        pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
    m_nCreatureId = pCreature->m_nId;
    float fFactor =
        pCreature->GetStats()->GetSkillRank(CSWRules::SKILL_TREAT_INJURY, NULL) * 0.05f;
    if (fFactor >= 1.0f)
        fFactor = 1.0f;
    m_fRepairFactor = fFactor;
    m_bAlternateList = FALSE;

    for (int i = 0; i < 4; i++)
    {
        m_abtnCreateFilters[i].AddEvent(
            GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnCreateFilterPicked);
        m_abtnCreateFilters[i].AddEvent(
            GUIEVENT_START_BUTTON, this,
            (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnCreateFilterPicked);
        m_abtnCreateFilters[i].SetFocusable(FALSE);
        m_abtnCreateFilters[i].m_nIndex = i;
    }
    m_nCreateFilter = 0;
    UpdateCreateFilters();
    CSWGuiButton* pAccept = &m_btnAccept;
    pAccept->AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnAcceptPicked);
    pAccept->SetFocusable(FALSE);
    m_btnExamine.SetFocusable(FALSE);
    m_btnCancel.SetFocusable(FALSE);
#ifndef _XBOX
    m_nBackground = 1;
#endif
#endif
}
#ifndef _XBOX
// PC 0x0072F8A0 GOG 0x0072F5B0
void CSWGuiCreateMedicalItem::OnAcceptPicked(CSWGuiControl* pControl)
{
    if (m_bBuyMode)
    {
        CSWGuiControl* pSelected = m_lbxShopItems.GetSelectedControl();
        if (pSelected != NULL)
            OnControlStoreAButton(pSelected);
    }
    else
    {
        CSWGuiControl* pSelected = m_lbxInventoryItems.GetSelectedControl();
        if (pSelected != NULL)
            OnControlInvAButton(pSelected);
    }
}
#endif
// PC 0x0072D5C0 GOG 0x0072D2D0
void CSWGuiCreateItem::DeleteItemEntries()
{
    CExoArrayList<CSWGuiStoreItemEntry*>& lStoreEntries = m_lStoreEntries;
    CExoArrayList<CSWGuiStoreItemEntry*>& lInventoryEntries = m_lInventoryEntries;
#ifdef _XBOX
    m_lItemSlots.RemoveAll();
#else
    m_lbxInventoryItems.ClearItems();
#endif
    m_lbxShopItems.ClearItems();
    for (int i = 0; i < lStoreEntries.num; i++)
    {
        delete lStoreEntries[i];
        lStoreEntries[i] = NULL;
    }
    lStoreEntries.num = 0;
#ifndef _XBOX
    for (int i = 0; i < lInventoryEntries.num; i++)
    {
        delete lInventoryEntries[i];
        lInventoryEntries[i] = NULL;
    }
    lInventoryEntries.num = 0;
#endif
}
// PC 0x007275A0 GOG 0x007272B0 Xbox 0x00112620
void CSWGuiUpgrade::OnPanelAdded()
{
    if (m_pSelectedItem == 0)
    {
        SetToBeRemoved(FALSE);
        return;
    }

    CExoString sName;
    CExoLocString& sLocName = m_pSelectedItem->m_sLocalizedName;
    sLocName.GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sName, 0);
    int nTag = sName.Find('<');
    int nToken = sName.Find('{');
    if (nTag != -1 || nToken != -1)
    {
        g_pSWTlkTable->ParseStr(
            sName,
            (CGameObject*)g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
            0, 1);
    }
    m_cTitle.m_cText.m_cParams.SetText(sName);
    {
        CExoString sEmpty("");
        m_cSlotName.m_cText.m_cParams.SetText(sEmpty);
    }
    {
        CExoString sEmpty("");
        m_cProperty.m_cText.m_cParams.SetText(sEmpty);
    }

    m_pSelectedItemCopy = new CSWSItem(OBJECT_INVALID);
    m_pSelectedItemCopy->CopyItem(m_pSelectedItem);

    CSWGuiLabel* pLabels;
    int nUpgradeType;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
    {
        CExoString sColumn;
        CExoString sModel;
        CExoString sTemplate;
        switch (m_pSelectedItem->GetBaseItem()->m_nItemType)
        {
        case CSWBaseItem::ITEM_TYPE_POWERED_HAND_39:
            sColumn = "DoubleMdlVar";
            break;
        case CSWBaseItem::ITEM_TYPE_POWERED_HAND_40:
            sColumn = "ShortMdlVar";
            break;
        case CSWBaseItem::ITEM_TYPE_POWERED_HAND_41:
            sColumn = "LongMdlVar";
            break;
        default:
            SetToBeRemoved(FALSE);
            return;
        }
        for (int i = 0; i < m_pCrystalTable->GetNumRows(); i++)
        {
#ifndef _XBOX
            if (m_pCrystalTable->GetCExoStringEntry(i, sColumn, &sModel)
                && sModel.CompareNoCase(m_pSelectedItem->m_sTag)
                && m_pCrystalTable->GetCExoStringEntry(i, "Template", &sTemplate))
            {
                m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL] = new CSWSItem(OBJECT_INVALID);
                CResRef cTemplate(sTemplate);
                m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->LoadFromTemplate(cTemplate);
                break;
            }
#else
            if (m_pCrystalTable->GetCExoStringEntry(i, sColumn, &sModel)
                && sModel.CompareNoCase(m_pSelectedItem->m_sTag))
            {
                if (m_pCrystalTable->GetCExoStringEntry(i, "Template", &sTemplate))
                {
                    m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL] = new CSWSItem(OBJECT_INVALID);
                    m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->LoadFromTemplate(sTemplate);
                    break;
                }
            }
#endif
        }
        pLabels = m_aUpgradeLabels3Ls;
        break;
    }
    case ITEMLIST_BLASTER:
    case ITEMLIST_MELEE:
    case ITEMLIST_ARMOR:
        pLabels = m_aUpgradeLabels3;
        break;
    default:
        SetToBeRemoved(FALSE);
        return;
    }
#ifndef _XBOX
    ShowItems(FALSE);
#endif

    unsigned char nSlotCount = 0;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
        nSlotCount = NUM_UPGRADE_SLOTS;
        break;
    case ITEMLIST_BLASTER:
    case ITEMLIST_MELEE:
        nSlotCount = 3;
        break;
    case ITEMLIST_ARMOR:
        nSlotCount = 2;
        break;
    }
    int nSlots = nSlotCount;
    CExoString sTemplate;
#ifdef _XBOX
    BOOL abAvailable[NUM_UPGRADE_SLOTS] = {0, 0, 0, 0, 0, 0};
#else
    BOOL abAvailable[NUM_UPGRADE_SLOTS];
    memset(abAvailable, 0, sizeof(abAvailable));
#endif
    int nSlot;
    for (nSlot = 0; nSlot < nSlots; nSlot++)
    {
        pLabels[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
    }
    for (int i = 0; i < m_pUpgradeTable->GetNumRows(); i++)
    {
        m_pUpgradeTable->GetINTEntry(i, "UpgradeType", &nUpgradeType);
        m_pUpgradeTable->GetCExoStringEntry(i, "Template", &sTemplate);
        for (nSlot = 0; nSlot < nSlots; nSlot++)
        {
            if (m_apItemEntries[nSlot] == 0
                && nUpgradeType == SLOT_INFO[m_nItemListMode - 1][nSlot].nProperty)
                break;
        }
        if (nSlot < nSlots)
        {
            m_asUpgradeTemplates[nSlot] = sTemplate.LowerCase();
            m_anUpgradeProperties[nSlot] = i;
            if (m_pSelectedItem->m_anUpgradeSlot[nSlot] == i)
            {
                m_apItemEntries[nSlot] = new CSWSItem(OBJECT_INVALID);
#ifndef _XBOX
                CResRef cTemplate(sTemplate);
                m_apItemEntries[nSlot]->LoadFromTemplate(cTemplate);
#else
                m_apItemEntries[nSlot]->LoadFromTemplate(sTemplate);
#endif
                CSWSItem* pUpgradeItem = m_apItemEntries[nSlot];
                pUpgradeItem->m_anUpgradeSlot[nSlot] = i;
            }
            else if (m_nItemListMode == ITEMLIST_LIGHTSABER &&
                     nSlot == UPGRADE_SLOT_POWER_CRYSTAL_1 &&
                     m_pSelectedItem->m_anUpgradeSlot[UPGRADE_SLOT_POWER_CRYSTAL_2] == i)
            {
                m_apItemEntries[UPGRADE_SLOT_POWER_CRYSTAL_2] = new CSWSItem(OBJECT_INVALID);
#ifndef _XBOX
                CResRef cTemplate(sTemplate);
                m_apItemEntries[UPGRADE_SLOT_POWER_CRYSTAL_2]->LoadFromTemplate(cTemplate);
#else
                m_apItemEntries[UPGRADE_SLOT_POWER_CRYSTAL_2]->LoadFromTemplate(sTemplate);
#endif
                CSWSItem* pUpgradeItem = m_apItemEntries[UPGRADE_SLOT_POWER_CRYSTAL_2];
                pUpgradeItem->m_anUpgradeSlot[UPGRADE_SLOT_POWER_CRYSTAL_2] = i;
            }
            else
            {
                OBJECT_ID oidItem = g_pAppManager->m_pServerExoApp->GetPartyTable()
                    ->GetPartyItems()->FindItemWithTag(m_asUpgradeTemplates[nSlot]);
                if (oidItem != OBJECT_INVALID)
                {
                    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidItem);
                    CSWSItem* pItem = pObject != NULL ? pObject->AsSWSItem() : 0;
                    EXOXBOXASSERT(pItem);
#ifdef _XBOX
                    if (pObject->AsSWSItem()->m_nUpgradeLevel <= m_pSelectedItem->m_nUpgradeLevel)
#else
                    int nUpgradeLevel = pObject->AsSWSItem()->m_nUpgradeLevel;
                    if (nUpgradeLevel <= m_pSelectedItem->m_nUpgradeLevel)
#endif
                    {
                        pLabels[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
                        abAvailable[nSlot] = TRUE;
                        if (m_nItemListMode == ITEMLIST_LIGHTSABER &&
                            nSlot == UPGRADE_SLOT_POWER_CRYSTAL_1)
                        {
                            pLabels[UPGRADE_SLOT_POWER_CRYSTAL_2].m_cBorder.m_cParams.m_fHilightAlpha =
                                1.0f;
                        }
                    }
                }
                else if (!abAvailable[nSlot])
                {
                    pLabels[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                }
            }
        }
    }
    for (nSlot = 0; nSlot < nSlots; nSlot++)
    {
        if (m_apItemEntries[nSlot] != 0)
        {
            pLabels[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        }
    }
    if (m_nItemListMode == ITEMLIST_LIGHTSABER)
    {
        pLabels[UPGRADE_SLOT_COLOR_CRYSTAL].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
    }
    Update3DView();
    UpdateItems();
#ifndef _XBOX
    SetActiveControl(pLabels, FALSE);
    CSWGuiPanel::OnPanelAdded();
#else
    SetActiveControl(&m_lblX, FALSE);
    ShowItems(0);
#endif
}
// PC 0x0072F8F0 GOG 0x0072F600
CSWGuiCreateMedicalItem::~CSWGuiCreateMedicalItem()
{
    delete m_pStore;
    DeleteItemEntries();
}
// PC 0x00727DA0 GOG 0x00727AB0 Xbox 0x00112D10
void CSWGuiUpgrade::OnControlEntered(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)pControl;
        if (pEntry->m_oidItem != OBJECT_INVALID)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()
                ->GetItemByGameObjectID(pEntry->m_oidItem);
            CExoString sDescription;
            sDescription = pItem->GetPropertyDescription();
            int nTag = sDescription.Find('<');
            int nToken = sDescription.Find('{');
            if (nTag != -1 || nToken != -1)
            {
                CSWCCreature* pPlayerCharacter =
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
                g_pSWTlkTable->ParseStr(sDescription, pPlayerCharacter, 0, 1);
            }
            if (sDescription != "")
                SetDescription(sDescription);
            else
                SetDescription(g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_NO_DESCRIPTION));
        }
        else
            SetDescription("");
    }
}
// PC 0x00727F30 GOG 0x00727C40 Xbox 0x001106A0
CSWUpgradeItemEntry::CSWUpgradeItemEntry()
{
    m_bShowItemSuffix = 0;
    m_oidItem = OBJECT_INVALID;
    m_nUpgradeIndex = -1;
}
#ifdef _XBOX
// Xbox 0x00110720
void CSWGuiCreateItem::SelectPreviousItem()
{
    int nSelected = m_nSelectedItem - 1;
    int nTop = m_nTopItem;
    if (nSelected < 0)
    {
        nSelected = m_lItemSlots.num - 1;
        nTop = nSelected - (CREATEITEM_NUM_ITEM_SLOTS - 1) < 0
                   ? 0
                   : nSelected - (CREATEITEM_NUM_ITEM_SLOTS - 1);
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected < nTop)
    {
        nTop = nSelected;
    }
    UpdateItemSlots(nTop, nSelected);
}
// Xbox 0x00110780
void CSWGuiCreateItem::SelectNextItem()
{
    int nSelected = m_nSelectedItem + 1;
    int nTop = m_nTopItem;
    if (nSelected >= m_lItemSlots.num)
    {
        nSelected = 0;
        nTop = 0;
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected - nTop > CREATEITEM_NUM_ITEM_SLOTS - 1)
    {
        nTop = nSelected - (CREATEITEM_NUM_ITEM_SLOTS - 1);
    }
    UpdateItemSlots(nTop, nSelected);
}
#endif
// PC 0x00727FD0 GOG 0x00727CE0
void CSWGuiCreateItem::HandleInputEvent(int nEvent, int nState)
{
#ifdef _XBOX
    if (m_bBuyMode ||
        (nEvent != GUIEVENT_LEFT_STICK_DOWN && nEvent != GUIEVENT_LEFT_STICK_UP &&
         nEvent != GUIEVENT_DPAD_DOWN && nEvent != GUIEVENT_DPAD_UP))
    {
        CSWGuiPanel::HandleInputEvent(nEvent, nState);
    }
#else
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
#endif

    if (nState != 0)
    {
        switch (nEvent)
        {
#ifdef _XBOX
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_LEFT_STICK_UP:
            if (!m_bBuyMode)
                SelectPreviousItem();
            break;
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_DOWN:
            if (!m_bBuyMode)
                SelectNextItem();
            break;
#endif
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
#ifdef _XBOX
            CloseCreateItem();
#else
            CloseCreateItem(NULL);
#endif
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            if (m_bBuyMode)
                m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            else
                m_lbxDescriptionInv.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            if (m_bBuyMode)
                m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            else
                m_lbxDescriptionInv.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
#ifdef _XBOX
        case GUIEVENT_Y_BUTTON:
            if (m_bBuyMode)
                OnCreateFilterPicked();
            else
                OnBreakdownFilterPicked();
            break;
        case GUIEVENT_X_BUTTON:
            OnControlXButton();
            break;
#endif
        }
    }
}
// PC 0x007280D0 GOG 0x00727DE0 Xbox 0x00110AF0
void CSWGuiCreateItem::BuyItem(CSWSItem* pItem)
{
    CSWSItem* pNewItem;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetPlayerCreature();

    if (pCreature != NULL && pCreature->GetItemRepository(TRUE) != NULL && pItem != 0)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_ADD);
        m_nComponents -= GetItemBuyValue(pItem);
        pCreature->SetComponent(m_nComponents);
        pNewItem = new CSWSItem(OBJECT_INVALID);
        pNewItem->CopyItem(pItem);
        pCreature->AcquireItem(&pNewItem, m_pStore->GetId(), OBJECT_INVALID, TRUE);
        int nSelectedItem = m_lbxShopItems.m_nSelectedItem;
        if (nSelectedItem >= m_lbxShopItems.m_lItems.num)
            nSelectedItem = m_lbxShopItems.m_lItems.num - 1;
        m_lbxShopItems.SetSelectedControl(nSelectedItem, FALSE);
        m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nComponents));
    }
}
// PC 0x00728220 GOG 0x00727F30
void CSWGuiCreateItem::BuyItemCallback(CSWGuiControl* pControl)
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
// PC 0x0072D650 GOG 0x0072D360 Xbox 0x00114410
void CSWGuiCreateMedicalItem::OnControlInvAButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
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
            if (pCreature != NULL && pCreature->m_pStats->GetLevel() * CONFIRM_VALUE_PER_LEVEL <= MAX_BREAKDOWN_CONFIRM_VALUE)
            {
                CSWSCreatureStats* pStats = pCreature->GetStats();
                nConfirmationValue = pStats->GetLevel() * CONFIRM_VALUE_PER_LEVEL;
            }
            else
                nConfirmationValue = MAX_BREAKDOWN_CONFIRM_VALUE;
            if (max(1u, pItem->GetCost() / CHEMICAL_VALUE_DIVISOR) * m_fRepairFactor >
                nConfirmationValue)
            {
                CGuiInGame* pInGameGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
                CSWGuiMessageBox* pMessageBox = pInGameGui->m_pMessageBox;
                CExoString sMessage;
                g_pTlkTable->SetCustomToken(0, CExoString(nConfirmationValue));
                sMessage = g_pSWTlkTable->Fetch(STRREF_CONFIRM_BREAKDOWN_VALUE, NULL, 0, 0);
                pMessageBox->SetAllowCancel(TRUE);
                pMessageBox->SetMessage(sMessage);
                pMessageBox->SetCallback(this,
                    (CSWGuiHandler)&CSWGuiCreateMedicalItem::SellItemCallback, pControl);
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
                    pMessageBox, 1, TRUE);
            }
            else
                SellItem(pItem);
        }
    }
}
// PC 0x00728280 GOG 0x00727F90 Xbox 0x00110C60
void CSWGuiCreateItem::SetDescription(const CExoString& sDescription)
{
    CSWGuiListBox* pListBox;
    int nHeight;
    CSWGuiControl* pLabel;

    if (m_bBuyMode)
        pListBox = &m_lbxDescription;
    else
        pListBox = &m_lbxDescriptionInv;
    m_lblDescription.m_cText.m_cParams.SetText(sDescription);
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
// PC 0x0072FB50 GOG 0x0072F860 Xbox 0x00118050
void CSWGuiCreateMedicalItem::OnPanelRemoved()
{
    DeleteItemEntries();
    CItemRepository* pRepository = m_pStore->m_pItemRepository;
    for (int i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL)
            delete pItem;
    }
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x007283A0 GOG 0x007280B0 Xbox 0x0011D250
void CSWGuiCreateMedicalItem::HandleInputEvent(int nEvent, int nState)
{
    CSWGuiPanel::HandleInputEvent(nEvent, nState);

    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            g_pAppManager->GetClientExoApp()->GetInGameGui()->HideChemicalUpgradeScreen();
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            if (m_bBuyMode)
                m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            else
                m_lbxDescriptionInv.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            if (m_bBuyMode)
                m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            else
                m_lbxDescriptionInv.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
#ifdef _XBOX
        case GUIEVENT_X_BUTTON:
            OnControlXButton();
            break;
        case GUIEVENT_Y_BUTTON:
            if (m_bBuyMode)
                OnCreateFilterPicked();
            break;
#endif
        }
    }
}
// PC 0x007284B0 GOG 0x007281C0 Xbox 0x001110D0
void CSWGuiCreateMedicalItem::BuyItem(CSWSItem* pItem)
{
    CSWSItem* pNewItem;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetPlayerCreature();

    if (pCreature != NULL && pCreature->GetItemRepository(TRUE) != NULL && pItem != 0)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_ADD);
        m_nChemicals -= GetItemBuyValue(pItem);
        pCreature->SetChemical(m_nChemicals);
        pNewItem = new CSWSItem(OBJECT_INVALID);
        pNewItem->CopyItem(pItem);
        pCreature->AcquireItem(&pNewItem, m_pStore->GetId(), OBJECT_INVALID, TRUE);
        int nSelectedItem = m_lbxShopItems.m_nSelectedItem;
        if (nSelectedItem >= m_lbxShopItems.m_lItems.num)
            nSelectedItem = m_lbxShopItems.m_lItems.num - 1;
        m_lbxShopItems.SetSelectedControl(nSelectedItem, FALSE);
        m_lblCreditsValue.m_cText.m_cParams.SetText(CExoString(m_nChemicals));
    }
}
// PC 0x00731A20 GOG 0x00731730 Xbox 0x0011AC40
void CSWGuiCreateMedicalItem::PopulateStoreItemListBox()
{
    CSWSStore* pStore = m_pStore;
    CItemRepository* pRepository = pStore->m_pItemRepository;
    CExoArrayList<CSWGuiControl*> lControls;
    int nEntryIndex = 0;

    for (int i = pRepository->GetNumItems() - 1; i != -1; i--)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && !pItem->m_bPlotObject)
        {
            CExoString sTag(pItem->m_sTag.CStr());
            CreateItemEntry(nEntryIndex, lControls, pItem->GetId(), FALSE, sTag);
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
// PC 0x00728600 GOG 0x00728310
void CSWGuiCreateMedicalItem::BuyItemCallback(CSWGuiControl* pControl)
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
// PC 0x0072D8C0 GOG 0x0072D5D0
void CSWGuiCreateMedicalItem::DeleteItemEntries()
{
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
// PC 0x00728660 GOG 0x00728370 Xbox 0x001113E0
void CSWGuiCreateMedicalItem::SetDescription(const CExoString& sDescription)
{
    CSWGuiListBox* pListBox;
    int nHeight;
    CSWGuiControl* pLabel;

    if (m_lbxShopItems.m_bVisible)
        pListBox = &m_lbxDescription;
    else
        pListBox = &m_lbxDescriptionInv;
    m_lblDescription.m_cText.m_cParams.SetText(sDescription);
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
    m_lblRanalog.SetVisible(m_lbxDescription.m_nContentHeight + m_lbxDescription.m_nPadding >
            m_lbxDescription.m_cItemExtent.m_nHeight &&
        m_lbxDescription.m_lItems.num > 0 && !m_lbxDescription.m_bHideScrollIcon);
}

// PC 0x0072FBA0 GOG 0x0072F8B0 Xbox 0x00118090
int CSWGuiCreateMedicalItem::CreateItemEntry(int& nEntries,
                                      CExoArrayList<CSWGuiControl*>& lControls,
                                      OBJECT_ID oidItem, BOOL bInventory,
                                      CExoString sTemplate)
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
            int nWidth = m_lbxInventoryItems.m_cItemExtent.m_nWidth -
                         2 * m_lbxInventoryItems.m_nPadding;
            pNewEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite, nWidth);
            pNewEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnControlInvAButton);
            pNewEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnControlInvAButton);
        }
        else
        {
            CSWGuiButton* pProto = m_lbxShopItems.m_pProtoItem->AsButton();
            int nWidth = m_lbxShopItems.m_cItemExtent.m_nWidth -
                         2 * m_lbxShopItems.m_nPadding;
            pNewEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite, nWidth);
            pNewEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnControlStoreAButton);
            pNewEntry->AddEvent(GUIEVENT_START_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnControlStoreAButton);
        }
        pNewEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiCreateMedicalItem::OnControlEntered);
    }
    if (!bInventory)
    {
        C2DA* pTable = g_pRules->Get2DArrays()->m_pChemicalCreate;


        CExoString sTag;
        int nFoundRow = -1;
        for (int nRow = 0; nRow < pTable->GetNumRows(); nRow++)
        {
            if (!pTable->GetCExoStringEntry(nRow, "label", &sTag))
                return 0;
            if (sTag.CompareNoCase(sTemplate))
            {
                nFoundRow = nRow;
                break;
            }
        }
        if (nFoundRow != -1)
        {
            pEntry->m_nUpgradeRow = nFoundRow;
            int nBaseSkill = -1;
            int nSkill = -1;
            if (!pTable->GetINTEntry(nFoundRow, "base_skill", &nBaseSkill))
                return 0;
            if (!pTable->GetINTEntry(nFoundRow, "skillLevel", &nSkill))
                return 0;
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSCreature* pCreature = pServer->GetPlayerCreature();
            if (nSkill > pCreature->GetStats()->GetSkillRank(nBaseSkill, NULL))
            {
                pEntry->SetColors(CGuiInGame::DISABLED_TEXT, CGuiInGame::DISABLED_TEXT,
                                  CGuiInGame::COLOR_NEW_HIGHLIGHT,
                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pEntry->m_bSkillRequirementMet = FALSE;
            }
            else
            {
                pEntry->SetColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                                  CGuiInGame::COLOR_UPGRADE_TEXT,
                                  CGuiInGame::COLOR_UPGRADE_TEXT,
                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
                pEntry->m_bSkillRequirementMet = TRUE;
            }
        }

    }
    else
    {
        pEntry->SetColors(CGuiInGame::COLOR_UPGRADE_BORDER,
                          CGuiInGame::COLOR_UPGRADE_TEXT,
                          CGuiInGame::COLOR_NEW_HIGHLIGHT,
                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    pEntry->SetItem(oidItem, FALSE, -1);
    pEntry->SetActive(FALSE);
    lControls.Add(pEntry);
    nEntries++;
    return 0;
}
// PC 0x00730070 GOG 0x0072FD80 Xbox 0x00118500
CSWGuiSwoopUpgrade::CSWGuiSwoopUpgrade(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    CExoString sControl;
    m_pUpgradeTable = new C2DA("swoopupgrade", FALSE);
    m_pUpgradeTable->Load2DArray();
#ifdef _XBOX
    StartLoadFromLayout("swoopup_x");
#else
    {
        CResRef cLayout("swoopup_p");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_cTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
    InitControl(m_lbDesc, "LB_DESC", TRUE);
    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lbDescLs, "LB_DESC", TRUE);
    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_cDescriptionBackground, "LBL_DESCBG", TRUE);
    InitControl(m_cLightsaberDescriptionBackground, "LBL_DESCBG_LS", TRUE);
    InitControl(m_3dModel, "3D_MODEL", TRUE);
    InitControl(m_3dModelLs, "3D_MODEL_LS", TRUE);
    InitControl(m_cSlotName, "LBL_SLOTNAME", TRUE);
    InitControl(m_cLightsaberSlotName, "LBL_SLOTNAME", TRUE);
    InitControl(m_cUpgrades, "LBL_UPGRADES", TRUE);
    InitControl(m_cUpgradeCount, "LBL_UPGRADE_COUNT", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblAAction, "LBL_A_ACTION", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_cProperty, "LBL_PROPERTY", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblRanalogLs, "LBL_RANALOG_LS", TRUE);
    InitControl(m_cAssemble, "BTN_ASSEMBLE", TRUE);
#ifndef _XBOX
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiSwoopUpgrade::CloseItems);
#endif
    m_cAssemble.m_nClickSound = CSWGuiManager::GUISOUND_UPGRADE;
    m_cAssemble.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnAssemble);
    m_cAssemble.AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnAssemble);
    m_cAssemble.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnEnterAssemble);
    m_cAssemble.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cAssemble.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
    m_cAssemble.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    for (int i = 0; i < NUM_SWOOP_SLOTS; i++)
    {
        sControl.Format("LBL_UPGRADE3%d", i + 1);
        InitControl(m_aUpgradeLabels3[i], sControl, TRUE);
        sControl.Format("BTN_UPGRADE3%d", i + 1);
        InitControl(m_aUpgradeButtons3[i], sControl, TRUE);
        m_aUpgradeButtons3[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                      (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnSlotSelected);
        m_aUpgradeButtons3[i].AddEvent(GUIEVENT_START_BUTTON, this,
                                      (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnSlotSelected);
        m_aUpgradeButtons3[i].AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                      (CSWGuiHandler)&CSWGuiSwoopUpgrade::OnEnterSlot);
        m_aUpgradeButtons3[i].m_nIndex = i;
        m_aUpgradeButtons3[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    StopLoadFromLayout();
    m_cSlotName.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cLightsaberSlotName.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cUpgradeCount.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cUpgrades.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cProperty.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_lbItems.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    if (m_lbDescLs.m_pProtoItem != NULL)
    {
        m_cDescription.Initialize(m_lbDescLs.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDescLs.m_pProtoItem, 1.0f);
    }
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;
    if (pProto != NULL)
    {
        pProto->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        pProto->m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    }
    m_bItemListShown = 0;
    m_nItemListMode = 0;
    m_pSelectedItem = 0;
    m_pSelectedItemCopy = 0;
    for (int j = 0; j < NUM_SWOOP_SLOTS; j++)
    {
        m_apItemEntries[j] = 0;
        m_anUpgradeRows[j] = 0;
    }
    if (g_bDo3DGUIs)
    {
        CSWGuiScene* pScene = &m_3dModel.m_cScene;
        GetAurScene(pScene)->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        pScene->AddModel("upgitem_light", -1);
        pScene = &m_3dModelLs.m_cScene;
        GetAurScene(pScene)->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        pScene->AddModel("upgitem_light", -1);
    }
}
// PC 0x00728780 GOG 0x00728490
CSWGuiSwoopUpgrade::~CSWGuiSwoopUpgrade()
{
    m_lbItems.ClearItems();
    m_lbDesc.ClearItems();
    if (m_pUpgradeTable != 0)
    {
        delete m_pUpgradeTable;
        m_pUpgradeTable = 0;
    }
}



const CSWGuiUpgrade::SlotInfo
    CSWGuiUpgrade::SLOT_INFO[NUM_ITEMLIST_MODES][NUM_UPGRADE_SLOTS] =
{
    { { 0, "i_powerc", 48473 }, { -1, "i_powerc", 48472 },
      { 0, "i_powerc", 48473 }, { 1, "i_lens", 48464 },
      { 2, "i_emitter", 48465 }, { 3, "i_lsenergy", 48466 } },
    { { 4, "i_scope", 48471 }, { 5, "i_energy", 48470 },
      { 6, "i_imp_eng", 48469 }, { -1, "", 0 },
      { -1, "", 0 }, { -1, "", 0 } },
    { { 7, "i_grip", 48467 }, { 8, "i_edge", 48468 },
      { 9, "i_vcell", 48466 }, { -1, "", 0 },
      { -1, "", 0 }, { -1, "", 0 } },
    { { 10, "i_armorrein", 48475 }, { 11, "i_armorrein", 48474 },
      { -1, "", 0 }, { -1, "", 0 },
      { -1, "", 0 }, { -1, "", 0 } }
};

const CSWGuiUpgrade::SlotInfo
    CSWGuiSwoopUpgrade::SWOOP_SLOT_INFO[NUM_SWOOP_SLOTS] =
{
    { 0, "i_powerc", 48553 }, { 1, "i_colorc", 48554 },
    { 2, "i_powerc", 48555 }, { -1, "i_powerc", 0 },
    { -1, "i_powerc", 0 }, { -1, "i_powerc", 0 }
};


// PC 0x0072D950 GOG 0x0072D660 Xbox 0x00114FA0
void CSWGuiSwoopUpgrade::OnSlotSelected(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->GetEvent() == GUIEVENT_START_BUTTON)
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);

        int nSlot = pControl->m_nIndex;
        CItemRepository* pRepository = g_pAppManager->GetServerExoApp()
            ->GetPartyTable()->GetPartyItems();
        if (m_nItemListMode == CSWGuiUpgrade::ITEMLIST_LIGHTSABER)
        {
            CExoArrayList<CSWGuiControl*> aControls;
            int nGroup = (nSlot == 0 || nSlot == 2) ? 0 : nSlot - 2;
            if (nSlot == 1)
            {
                CExoString sTemplate;
                aControls.Add(CreateItemEntry(m_apItemEntries[1]->GetId(), -1));
                for (int i = 0; i < m_pCrystalTable->GetNumRows(); i++)
                {
                    m_pCrystalTable->GetCExoStringEntry(i, "Template", &sTemplate);
                    sTemplate = sTemplate.LowerCase();
                    if (sTemplate != m_apItemEntries[1]->m_sTag)
                    {
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate);
                        if (oidItem != OBJECT_INVALID)
                            aControls.Add(CreateItemEntry(oidItem, i));
                    }
                }
            }
            else if (nSlot < 3)
            {
                CExoString sTemplate;
                int nOtherSlot = nSlot == 0 ? 2 : 0;
                aControls.Add(CreateItemEntry(OBJECT_INVALID, -1));
                if (m_apItemEntries[nSlot] != 0)
                    aControls.Add(CreateItemEntry(m_apItemEntries[nSlot]->GetId(), -1));
                for (int i = 0; i < m_pUpgradeTable->GetNumRows(); i++)
                {
                    int nUpgradeGroup;
                    m_pUpgradeTable->GetINTEntry(i, "group", &nUpgradeGroup);
                    if (nUpgradeGroup == nSlot)
                    {
                        m_pUpgradeTable->GetCExoStringEntry(i, "template", &sTemplate);
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate.LowerCase());
                        if (oidItem != OBJECT_INVALID &&
                            (m_apItemEntries[nOtherSlot] == 0 || i != m_anUpgradeProperties[nOtherSlot]) &&
                            (m_apItemEntries[nSlot] == 0 || i != m_anUpgradeProperties[nSlot]))
                            aControls.Add(CreateItemEntry(oidItem, i));
                    }
                }
            }
            else
            {
                CExoString sTemplate;
                int nOtherSlot = nSlot == 0 ? 2 : 0;
                aControls.Add(CreateItemEntry(OBJECT_INVALID, -1));
                if (m_apItemEntries[nSlot] != 0)
                    aControls.Add(CreateItemEntry(m_apItemEntries[nSlot]->GetId(), -1));
                for (int i = 0; i < m_pUpgradeTableEx->GetNumRows(); i++)
                {
                    int nUpgradeGroup;
                    m_pUpgradeTableEx->GetINTEntry(i, "group", &nUpgradeGroup);
                    if (nUpgradeGroup == nGroup)
                    {
                        m_pUpgradeTableEx->GetCExoStringEntry(i, "template", &sTemplate);
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate.LowerCase());
                        if (oidItem != OBJECT_INVALID &&
                            (m_apItemEntries[nOtherSlot] == 0 || i != m_anUpgradeProperties[nOtherSlot]) &&
                            (m_apItemEntries[nSlot] == 0 || i != m_anUpgradeProperties[nSlot]))
                            aControls.Add(CreateItemEntry(oidItem, i));
                    }
                }
            }
            m_lbItems.AddControls(aControls, TRUE, FALSE, FALSE);
            ShowItems(TRUE);
            SetActiveControl(&m_lbItems, FALSE);
            m_pItemListControl = pControl;
            m_bItemListShown = 1;
        }
        else
        {
            CExoArrayList<CSWGuiControl*> aControls;
            {
            CExoString sTemplate;
            int nOtherSlot = nSlot == 0 ? 2 : 0;
            aControls.Add(CreateItemEntry(OBJECT_INVALID, -1));
            if (m_apItemEntries[nSlot] != 0)
                aControls.Add(CreateItemEntry(m_apItemEntries[nSlot]->GetId(), -1));
            for (int i = 0; i < m_pUpgradeTable->GetNumRows(); i++)
            {
                int nUpgradeGroup;
                m_pUpgradeTable->GetINTEntry(i, "group", &nUpgradeGroup);
                if (nUpgradeGroup == nSlot)
                {
                    m_pUpgradeTable->GetCExoStringEntry(i, "template", &sTemplate);
                    OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate.LowerCase());
                    if (oidItem != OBJECT_INVALID &&
                        (m_apItemEntries[nOtherSlot] == 0 || i != m_anUpgradeProperties[nOtherSlot]) &&
                        (m_apItemEntries[nSlot] == 0 || i != m_anUpgradeProperties[nSlot]))
                    {
                        g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
                        aControls.Add(CreateItemEntry(oidItem, i));
                    }
                }
            }
            }
            m_lbItems.AddControls(aControls, TRUE, FALSE, FALSE);
            ShowItems(TRUE);
            SetActiveControl(&m_lbItems, FALSE);
            m_pItemListControl = pControl;
            m_bItemListShown = 1;
        }
    }
}
// PC 0x00728A40 GOG 0x00728750 Xbox 0x00111B70
void CSWGuiSwoopUpgrade::OnPanelAdded()
{
    m_pSelectedItemCopy = new CSWSItem(OBJECT_INVALID);
    m_pSelectedItemCopy->CopyItem(m_pSelectedItem);
    m_aUpgradeButtons3[0].SetMoveToControl(0, &m_aUpgradeButtons3[0]);
    m_aUpgradeButtons3[1].SetMoveToControl(0, &m_aUpgradeButtons3[1]);
    m_aUpgradeButtons3[2].SetMoveToControl(0, &m_aUpgradeButtons3[2]);
    ShowItems(FALSE);
    CExoString sTemplate;
    int nGroup;
    int nLevel;
    for (int nRow = 0; nRow < m_pUpgradeTable->m_nNumRows; nRow++)
    {
        m_pUpgradeTable->GetINTEntry(nRow, "group", &nGroup);
        m_pUpgradeTable->GetCExoStringEntry(nRow, "template", &sTemplate);
        m_pUpgradeTable->GetINTEntry(nRow, "level", &nLevel);
        int nSlot;
        for (nSlot = 0; nSlot < NUM_SWOOP_UPGRADE_SLOTS; nSlot++)
        {
            if (nLevel != 0 && m_apItemEntries[nSlot] == 0 &&
                nGroup == SWOOP_SLOT_INFO[nSlot].nProperty)
            {
                break;
            }
        }
        if (nSlot < NUM_SWOOP_UPGRADE_SLOTS)
        {
            m_asUpgradeTemplates[nSlot] = sTemplate.LowerCase();
            m_aUpgradeLabels3[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
            m_anUpgradeProperties[nSlot] = nRow;
            if (g_pAppManager->GetServerExoApp()->GetPartyTable()->GetSwoopUpgrade(nSlot) == nRow)
            {
                m_apItemEntries[nSlot] = new CSWSItem(OBJECT_INVALID);
                m_apItemEntries[nSlot]->LoadFromTemplate(sTemplate);
                CSWSItem* pUpgradeItem = m_apItemEntries[nSlot];
                pUpgradeItem->m_anUpgradeSlot[nSlot] = nRow;
                m_anUpgradeRows[nSlot] = nRow;
            }
            else if (g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems()->FindItemWithTag(
                         m_asUpgradeTemplates[nSlot]) == OBJECT_INVALID)
            {
                m_aUpgradeLabels3[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
            }
        }
    }
    UpdateItems();
    SetActiveControl(&m_cAssemble, FALSE);
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x0072E0B0 GOG 0x0072DDC0
void CSWGuiUpgradeSelection::OnPanelAdded()
{
    C2DA* pTable = new C2DA("upgrade", FALSE);
    pTable->Load2DArray();
    m_pCreateItems->SetCreateTable(m_sOverride2DA);
    if (m_bDisableUpgrade)
    {
        m_pManager->AddPanel(m_pCreateItems, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
    CSWSItem* pItem;
    if (m_oidItem != OBJECT_INVALID &&
#ifdef _XBOX
        (pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(m_oidItem)) != 0)
#else
        (pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(m_oidItem)) != 0)
#endif
    {
        int nType = pItem->GetUpgradableType(pTable);
        m_pItemSelect->m_nUpgradeType = nType;
        m_pItemSelect->m_pPresetItem = pItem;
        m_pItemSelect->m_bExitAfterUpgrade = TRUE;
        m_pManager->AddPanel(m_pItemSelect, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
    else
    {
        PopulateItemList();
    }
    delete pTable;
    if (m_bDisableItemCreation)
    {
#ifdef _XBOX
        m_lblX.SetVisible(FALSE);
        m_lblCreateItem.SetVisible(0);
#else
        m_btnCreateitems.SetVisible(FALSE);
#endif
    }
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
#ifndef _XBOX
// PC 0x0072E200 GOG 0x0072DF10
void CSWGuiUpgradeSelection::OnFilterPicked(CSWGuiControl* pControl)
{
    m_nFilter = pControl->AsButton()->m_nIndex;
    UpdateFilterButtons();
    PopulateItemList();
}
#endif
#ifdef _XBOX

// Xbox 0x0011AFC0
void CSWGuiUpgradeSelection::NextFilter()
{
    int nFilter = m_nFilter + 1;
    if (nFilter >= 5)
    {
        nFilter = 0;
    }
    m_nFilter = nFilter;
    UpdateFilterButtons();
    PopulateItemList();
}
#endif
// PC 0x00732780 GOG 0x00732490
#ifdef _XBOX
// Xbox 0x0011BC00
void CSWGuiCreateMedicalItem::OnCreateFilterPicked()
{
    if (m_bBuyMode)
    {
        int nFilter = m_nCreateFilter + 1;
        if (nFilter >= 4)
            nFilter = 0;
        m_nCreateFilter = nFilter;
        UpdateCreateFilters();
        SetItemList();
    }
}
#else
void CSWGuiCreateMedicalItem::OnCreateFilterPicked(CSWGuiControl* pControl)
{
    if (m_bBuyMode && pControl != 0)
    {
        m_nCreateFilter = pControl->m_nIndex;
        UpdateCreateFilters();
        SetItemList();
    }
}
#endif
// PC 0x00728D40 GOG 0x00728A50 Xbox 0x0010EED0
void CSWGuiSwoopUpgrade::SetDescription(const CExoString& sDescription)
{
    CSWGuiListBox* pListBox;
    CSWGuiLabel* pRanalog;
    int nHeight;
    CSWGuiControl* pControl;

    m_cDescription.m_cText.m_cParams.SetText(sDescription);
    pListBox = &m_lbDesc;
    pRanalog = &m_lblRanalog;
    if (m_nItemListMode == CSWGuiUpgrade::ITEMLIST_LIGHTSABER)
    {
        pListBox = &m_lbDescLs;
        pRanalog = &m_lblRanalogLs;
    }
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_cDescription.m_cExtent;
    if (sDescription.GetLength() > 0)
    {
        nHeight = m_cDescription.m_cText.GetIdealHeight();
    }
    else
    {
        nHeight = m_cDescription.m_cText.GetFontHeight();
    }
    cExtent.m_nHeight = nHeight;
    m_cDescription.SetExtent(cExtent);
    pControl = &m_cDescription;
    pListBox->AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    pListBox->SetSelectedControl(&m_cDescription, FALSE);
    pRanalog->SetVisible(pListBox->IsOversized());
}
// PC 0x006D39B0 GOG 0x007203F0 Xbox 0x0010CBD0
void CSWGuiSwoopUpgrade::Draw(float fElapsed)
{
    CSWGuiPanel::Draw(fElapsed);
}
// PC 0x00733E60 GOG 0x00733B70 Xbox 0x0011D200
void CSWGuiCreateMedicalItem::OnPanelAdded()
{
    if (g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemChemical < 0)
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemChemical = 0;
    InitializeStoreType();
    PopulateStore();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    ShowBuyGUI();
}

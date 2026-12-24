#include "exobase.h"
#include "aurcamera.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "swguiupgrade.h"

#include "nwitem.h"
#include "nwsitem.h"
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
#ifdef _XBOX
#include "exotlktable.h"
#endif
#include "swmain.h"
// PC 0x006C5510  Xbox 0x000FD4A0
void CSWGuiUpgrade::OnUpgradeSelected(CSWGuiControl* pControl)
{
    if (!pControl->m_bSelected)
        return;
    if (pControl->GetEvent() == GUIEVENT_START_BUTTON)
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    EXOXBOXASSERT(m_nItemListMode == ITEMLIST_LIGHTSABER);

    EXOXBOXASSERT(m_nItemListMode == ITEMLIST_LIGHTSABER);
    CSWUpgradeItemEntry* pEntry = (CSWUpgradeItemEntry*)pControl;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CItemRepository* pRepository = pServer->GetPartyTable()->GetPartyItems();
    int nSlot = m_pItemListControl->m_nIndex;
    if (nSlot == UPGRADE_SLOT_COLOR_CRYSTAL)
    {
        if (pEntry->m_nUpgradeIndex == -1)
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
        unsigned char nUpgradeIndex = pEntry->m_nUpgradeIndex;
        m_pCrystalTable->GetCExoStringEntry(nUpgradeIndex,
                                           sColumn, &sTemplate);
        CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
#ifdef _XBOX
        pItem->LoadFromTemplate(sTemplate);
#else
        CResRef resTemplate(sTemplate);
        pItem->LoadFromTemplate(resTemplate);
#endif
        pItem->SetPossessor(pServer->GetPlayerCreatureId(), FALSE, FALSE, OBJECT_INVALID);
        pItem->SetIdentified(TRUE);
        int nUpgrades = m_pSelectedItem->m_nUpgrades;
        pItem->m_nUpgrades = nUpgrades;
        BOOL bStolen = m_pSelectedItem->m_bStolen;
        pItem->m_bStolen = bStolen;
        delete m_pSelectedItem;
        m_pSelectedItem = pItem;
        Update3DView();
    }
    else
    {
        if (pEntry->m_nUpgradeIndex == -1 &&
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
        pOldItem = NULL;
        if (nSlot != UPGRADE_SLOT_COLOR_CRYSTAL)
            m_pSelectedItem->m_nUpgrades &= ~(CSWSItem::UPGRADE_PROPERTY_MASK << m_anUpgradeProperties[nSlot]);
    }
    CSWSItem* pItem = pServer->GetItemByGameObjectID(pEntry->m_oidItem);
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
        m_apItemEntries[nSlot] = pItem;
        if (nSlot != UPGRADE_SLOT_COLOR_CRYSTAL)
        {
            m_anUpgradeProperties[nSlot] = pEntry->m_nUpgradeIndex;
            int nUpgradeMask = CSWSItem::UPGRADE_PROPERTY_MASK << m_anUpgradeProperties[nSlot];
            m_pSelectedItem->m_nUpgrades |= nUpgradeMask;
        }
    }
Exit:
    CloseItems();
}
// PC 0x006C58C0  Xbox 0x000FDC00
CSWUpgradeItemEntry* CSWGuiUpgrade::CreateItemEntry(OBJECT_ID oidItem, int nUpgradeIndex)
{
    int nWidth = m_lbItems.m_cItemExtent.m_nWidth -
                 2 * m_lbItems.m_nPadding;
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;
    CSWUpgradeItemEntry* pEntry = new CSWUpgradeItemEntry;

    pEntry->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, nWidth);
    pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiUpgrade::OnControlEntered);
    pEntry->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnUpgradeSelected);
    pEntry->AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnUpgradeSelected);
    pEntry->SetItem(oidItem, FALSE, OBJECT_INVALID, 0);
    pEntry->m_nUpgradeIndex = nUpgradeIndex;
    return pEntry;
}
// PC 0x006C59A0  Xbox 0x000FD860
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

const CSWGuiUpgrade::SlotInfo
    CSWGuiUpgrade::SLOT_INFO[NUM_ITEMLIST_MODES][NUM_UPGRADE_SLOTS] =
{
    { { 0, "i_powerc", 36977 }, { -1, "i_colorc", 36978 },
      { 0, "i_powerc", 36977 }, { -1, "", 0 } },
    { { 4, "i_scope", 32487 }, { 5, "i_energy", 32488 },
      { 6, "i_beam", 32489 }, { 7, "i_hair", 32490 } },
    { { 1, "i_vcell", 32493 }, { 2, "i_durasteel", 32494 },
      { 3, "i_imp_eng", 32495 }, { -1, "", 0 } },
    { { -1, "", 0 }, { 8, "i_armorrein", 32491 },
      { 9, "i_armorrein", 32492 }, { -1, "", 0 } }
};
// PC 0x006C25F0  Xbox 0x000FADE0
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
// PC 0x006C2650  Xbox 0x000FBBB0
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
        cCountExtent.m_nWidth = m_cCountText.m_cParams.m_sText.GetLength() > 2 ? 42 : 21;
        cCountExtent.m_nHeight = ENTRY_HEIGHT;
        cCountExtent.m_nLeft += ENTRY_HEIGHT - cCountExtent.m_nWidth;
        m_cCountText.SetExtent(cCountExtent);

        cIconExtent.m_nLeft += ENTRY_HEIGHT;
        cIconExtent.m_nWidth = m_cExtent.m_nWidth - ENTRY_HEIGHT;
        m_cBorder.SetExtent(cIconExtent);
        m_cHilite.SetExtent(cIconExtent);
        m_cText.SetExtent(CSWGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                                   m_cHilite.GetInnerExtent()));
    }
}
// PC 0x006C27C0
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
// PC 0x006C2830  Xbox 0x000FBD20
void CSWUpgradeItemEntry::Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                                     CSWGuiBorder& cHilite, int nWidth)
{
    m_cText.m_cParams = cText.m_cParams;
    CSWGuiBorderParams* pParams = &m_cBorder.m_cParams;
    *pParams = cBorder.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_BLUE;
    pParams = &m_cHilite.m_cParams;
    *pParams = cHilite.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_YELLOW;
    pParams->SetPulsingAlpha(TRUE, TRUE, FALSE);
    pParams = &m_cIconBorder.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("lbl_hex_3"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "lbl_hex_3", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_BLUE;
    }
    pParams = &m_cIconHilite.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("lbl_hex_3"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "lbl_hex_3", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_YELLOW;
        pParams->SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    SetExtent(CSWGuiExtent(0, 0, nWidth, ENTRY_HEIGHT));
}

#ifndef _XBOX
template <> int CExoArrayList<CSWSItem*>::IndexOf(CSWSItem* value) const  // PC 0x006C2A40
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
// PC 0x006C2A70
OBJECT_ID CSWGuiUpgradeItemSelect::GetUpgradeItemId()
{
    if (m_pUpgradeItem != NULL)
    {
        return m_pUpgradeItem->m_nItemId;
    }
    return OBJECT_INVALID;
}
// PC 0x006C2A90
unsigned long CSWGuiUpgradeItemSelect::GetUpgradeItemProperty()
{
    if (m_pUpgradeItem != NULL)
    {
        return m_pUpgradeItem->m_nItemProperty;
    }
    return 0;
}
// PC 0x006C3E00  Xbox 0x000FD970
CSWUpgradeItemEntry::CSWUpgradeItemEntry()
{
    m_bShowItemSuffix = 0;
    m_oidItem = OBJECT_INVALID;
    m_nUpgradeIndex = -1;
}
// PC 0x006C78D0  Xbox 0x000FFC70
CSWGuiUpgradeSelection::CSWGuiUpgradeSelection(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{

#ifdef _XBOX
    StartLoadFromLayout("upgradesel");
#else
    {
        CResRef cLayout("upgradesel");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_aTypeButtons[0], "BTN_LIGHTSABER", TRUE);
    InitControl(m_aTypeButtons[1], "BTN_RANGED", TRUE);
    InitControl(m_aTypeButtons[2], "BTN_MELEE", TRUE);
    InitControl(m_aTypeButtons[3], "BTN_ARMOR", TRUE);
    InitControl(m_aTypeLabels[0], "LBL_LSABER", TRUE);
    InitControl(m_aTypeLabels[1], "LBL_RANGED", TRUE);
    InitControl(m_aTypeLabels[2], "LBL_MELEE", TRUE);
    InitControl(m_aTypeLabels[3], "LBL_ARMOR", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblUpgradeitems, "LBL_UPGRADEITEMS", TRUE);
#else
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnUpgradeitems, "BTN_UPGRADEITEMS", TRUE);
#endif
    StopLoadFromLayout();

    m_oidItem = OBJECT_INVALID;
    m_pItemSelect = new CSWGuiUpgradeItemSelect(pManager);
    m_pItemSelect->m_pSelectionPanel = this;
    for (int i = 0; i < 4; i++)
    {
        m_aTypeButtons[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                  (CSWGuiHandler)&CSWGuiUpgradeSelection::OnTypeSelected);
        m_aTypeButtons[i].AddEvent(GUIEVENT_START_BUTTON, this,
                                  (CSWGuiHandler)&CSWGuiUpgradeSelection::OnTypeSelected);
        m_aTypeButtons[i].AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                  (CSWGuiHandler)&CSWGuiUpgradeSelection::OnEnter);
        m_aTypeButtons[i].m_nIndex = i;
        m_aTypeButtons[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        m_aTypeButtons[i].m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_aTypeButtons[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
        m_aTypeLabels[i].SetVisible(FALSE);
    }
#ifndef _XBOX
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    m_btnUpgradeitems.SetFocusable(FALSE);
    m_btnUpgradeitems.AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiUpgradeSelection::OnTypeSelected);
    m_pSelectedType = NULL;
#endif
}
// PC 0x006C7630  Xbox 0x000FF960
CSWGuiUpgradeItemSelect::CSWGuiUpgradeItemSelect(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{

#ifdef _XBOX
    StartLoadFromLayout("upgradeitems");
#else
    {
        CResRef cLayout("upgradeitems");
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
#ifndef _XBOX
    SetActiveControl(&m_lbItems, FALSE);
#endif
}
// PC 0x006C5B90  Xbox 0x000FDDF0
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
                               pProto->m_cHilite, nWidth);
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
// PC 0x006C5E90  Xbox 0x000FE0E0
void CSWGuiUpgradeItemSelect::FinishUpgrading()
{

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSItem* pItem = m_pUpgradePanel->m_pSelectedItem;
    if (m_pUpgradeItem->m_bShowItemSuffix)
    {
        unsigned long nSlot = m_pUpgradeItem->m_nItemProperty;
        OBJECT_ID oidCreature = m_pUpgradeItem->m_nItemId;
        CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
        BOOL bCanEquip = TRUE;
        if (!pCreature->CanEquipItem(pItem, &nSlot, FALSE, FALSE, FALSE))
        {
            pServer->GetPartyTable()->GetPartyItems()->AddItem(&pItem, TRUE, FALSE, FALSE);
            m_pUpgradeItem->SetItem(pItem->GetId(), FALSE, OBJECT_INVALID, 0);
            bCanEquip = FALSE;
        }
        if (m_bDualWield)
        {
            if (m_bLeftHandItem)
            {
                pCreature->EquipItem(INVENTORY_SLOT_RIGHTHAND,
                    pServer->GetItemByGameObjectID(m_oidOtherWeapon), TRUE, FALSE, FALSE);
                if (bCanEquip)
                {
                    pCreature->EquipItem(INVENTORY_SLOT_LEFTHAND, pItem, TRUE, FALSE, FALSE);
                }
            }
            else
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
    if (m_pPresetItem != NULL)
    {
        SetModal(FALSE);
        m_pManager->PopModalPanel();
        m_pSelectionPanel->AutoUpgradeDone();
        m_pPresetItem = NULL;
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
// PC 0x006C3EA0  Xbox 0x000FBF30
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
            m_cText.m_cParams.SetText(sName);
            CExoString sCount;
            int nCount = pItem->m_nStackSize;
            if (nCount > 1)
            {
                if (nCount >= 100)
                {
                    m_cIconBorder.m_cParams.SetFillImage("lbl_hex_7", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("lbl_hex_7", FALSE);
                }
                else
                {
                    m_cIconBorder.m_cParams.SetFillImage("lbl_hex_6", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("lbl_hex_6", FALSE);
                }
                sCount.Format("%d", nCount);
            }
            else
            {
                m_cIconBorder.m_cParams.SetFillImage("lbl_hex_3", FALSE);
                m_cIconHilite.m_cParams.SetFillImage("lbl_hex_3", FALSE);
            }
            m_cCountText.m_cParams = CSWGuiTextParams(sCount, "fnt_d16x16",
                CGuiInGame::COLOR_BLUE, CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
            cIcon = pItem->GetIcon();
        }
        else
        {
            m_cIconBorder.m_cParams.SetFillImage("lbl_hex_3", FALSE);
            m_cIconHilite.m_cParams.SetFillImage("lbl_hex_3", FALSE);
            m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_NONE));
            m_cCountText.m_cParams = CSWGuiTextParams(CExoString(), "fnt_d16x16",
                CGuiInGame::COLOR_BLUE, CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
            cIcon = "inone";
        }
    }
    else
    {
        m_cIconBorder.m_cParams.SetFillImage("lbl_hex_3", FALSE);
        m_cIconHilite.m_cParams.SetFillImage("lbl_hex_3", FALSE);
        m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRREF_NONE));
        m_cCountText.m_cParams = CSWGuiTextParams(CExoString(), "fnt_d16x16",
            CGuiInGame::COLOR_BLUE, CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
        cIcon = "inone";
    }
    CSWGuiBorderParams* pParams = &m_cIcon.m_cParams;
    pParams->m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    pParams->SetFillImage(cIcon, FALSE);
}
// PC 0x006C4450  Xbox 0x000FC4F0
CSWGuiUpgradeSelection::~CSWGuiUpgradeSelection()
{
    if (m_pItemSelect != 0)
    {
        delete m_pItemSelect;
        m_pItemSelect = 0;
    }
}
// PC 0x006C4520  Xbox 0x000FC5E0
void CSWGuiUpgradeSelection::OnPanelAdded()
{

    C2DA* pTable = new C2DA("upgrade", FALSE);
    pTable->Load2DArray();
    if (m_oidItem != OBJECT_INVALID)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(m_oidItem);
        if (pItem != NULL)
        {
            int nType = pItem->GetUpgradableType(pTable);
            m_pItemSelect->m_nUpgradeType = nType;
            m_pItemSelect->m_pPresetItem = pItem;
            m_pManager->AddPanel(m_pItemSelect, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            goto Exit;
        }
    }
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWPartyTable* pParty = pServer->GetPartyTable();
        CItemRepository* pItems = pParty->GetPartyItems();
        for (int i = 0; i < 4; i++)
        {
            m_anUpgradable[i] = 0;
        }
#ifdef _XBOX
        OBJECT_ID oidPlayer = pServer->GetPlayerList()->GetHead()->AsSWSPlayer()->m_oidPCObject;
        CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidPlayer);
#else
        CSWSPlayer* pPlayer = pServer->GetPlayerList()->GetHead()->AsSWSPlayer();
        CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(pPlayer->m_oidPCObject);
#endif
        GetUpgradableItems(pCreature, m_anUpgradable, pTable);
        for (unsigned int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
        {
            if (pParty->GetIsNPCAvailable(nNPC) && pParty->GetNPCSelectability(nNPC))
            {
                pCreature = pServer->GetCreatureByGameObjectID(pParty->GetNPCObject(nNPC, FALSE, TRUE));
                if (pCreature != NULL)
                {
                    GetUpgradableItems(pCreature, m_anUpgradable, pTable);
                }
            }
        }
        for (unsigned int nItem = 0; nItem < pItems->GetNumItems(); nItem++)
        {
            CSWSItem* pItem = pItems->ItemListGetItem(nItem);
            if (pItem != NULL)
            {
                int nType = pItem->GetUpgradableType(pTable);
                if (nType > 0)
                {
                    m_anUpgradable[nType - 1] = 1;
                }
            }
        }
        for (int nType = 0; nType < 4; nType++)
        {
            m_aTypeLabels[nType].SetVisible(m_anUpgradable[nType]);
            if (m_anUpgradable[nType] != 0)
            {
                m_aTypeButtons[nType].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
#ifndef _XBOX
                m_aTypeButtons[nType].SetEnabled(TRUE);
#endif
            }
            else
            {
                m_aTypeButtons[nType].m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
#ifndef _XBOX
                m_aTypeButtons[nType].SetEnabled(FALSE);
#endif
            }
        }
        SetActiveControl(&m_aTypeButtons[0], FALSE);
    }
Exit:
    delete pTable;
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x006C2AB0  Xbox 0x000FA5A0
void CSWGuiUpgradeSelection::GetUpgradableItems(CSWSCreature* pCreature,
                                                int* pnUpgradable, C2DA* pTable)
{
    int i;
    CSWInventory* pInventory;
    CSWSItem* pItem;
    int nType;

    for (i = 0; i < 18; i++)
    {
        pInventory = pCreature->m_pInventory;
        pItem = pInventory->GetItemInSlot(1 << i);
        if (pItem != NULL)
        {
            nType = pItem->GetUpgradableType(pTable);
            if (nType > 0)
            {
                pnUpgradable[nType - 1] = 1;
            }
        }
    }
}
// Dead code: not in the PC executable
void CSWGuiUpgradeSelection::AutoUpgradeDone()
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->HideUpgradeScreen();
}
// PC 0x006C2B10  Xbox 0x000FA600
void CSWGuiUpgradeSelection::HandleInputEvent(int nEvent, int nState)
{
    CGuiInGame* pInGame;

    if (nState != 0 && (nEvent == GUIEVENT_B_BUTTON || nEvent == GUIEVENT_BACK_BUTTON))
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
        pInGame->HideUpgradeScreen();
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006C2B60  Xbox 0x000FA650
void CSWGuiUpgradeSelection::OnTypeSelected(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        }
#ifndef _XBOX
        if (pControl != &m_btnUpgradeitems ||
            (pControl = m_pSelectedType) != 0)
#endif
        {
            int nType = pControl->m_nIndex;
            if (m_anUpgradable[nType] != 0)
            {
                m_pItemSelect->m_nUpgradeType = nType + 1;
                m_pManager->AddPanel(m_pItemSelect, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            }
        }
    }
}
// PC 0x006C2BD0  Xbox 0x000FA6B0
void CSWGuiUpgradeSelection::OnEnter(CSWGuiControl* pControl)
{
    int nType = pControl->m_nIndex;
#ifdef _XBOX
    if (nType >= 0 && nType < 4)
    {
        if (m_anUpgradable[nType] != 0)
        {
            m_lblUpgradeitems.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
        }
        else
        {
            m_lblUpgradeitems.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        }
    }
#else
    if (pControl->m_bSelected)
    {
        CSWGuiRadioButton* pButton = pControl->AsRadioButton();
        if (pButton != NULL)
        {
            if (m_anUpgradable[nType] != 0)
            {
                m_btnUpgradeitems.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                m_btnUpgradeitems.m_cBorder.m_cParams.m_vColor = CGuiInGame::ENABLED_ICON_COLOR;
                m_pSelectedType = pButton;
            }
            else
            {
                m_btnUpgradeitems.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
                m_btnUpgradeitems.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_ICON_COLOR;
                m_pSelectedType = NULL;
            }
        }
    }
#endif
}
// PC 0x006C47A0  Xbox 0x000FC840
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
// PC 0x006C4880  Xbox 0x000FC950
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

#ifdef _XBOX
// PC 0x0041A290  Xbox 0x0004CEC0
inline BOOL CSWGuiListBox::IsOversized()
{
    return m_nContentHeight + m_nPadding > m_cItemExtent.m_nHeight &&
           m_lItems.num > 0 && !m_bHideScrollIcon;
}
#endif
// PC 0x006C2C80  Xbox 0x000FA6F0
void CSWGuiUpgradeItemSelect::SetDescription(const CExoString& sDescription)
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
    pListBox->AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
#ifdef _XBOX
    m_lblRanalog.SetVisible(pListBox->IsOversized());
#endif
}
// PC 0x006C2D30  Xbox 0x000FA7F0
void CSWGuiUpgradeItemSelect::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            SetModal(FALSE);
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
// PC 0x006C2DF0  Xbox 0x000FA8B0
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
// PC 0x006C4960  Xbox 0x000FDA70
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
            pEntry->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, nWidth);
            pEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnControlEntered);
            pEntry->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnUpgradableSelected);
            pEntry->AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgradeItemSelect::OnUpgradableSelected);
            pEntry->SetItem(pItem->GetId(), TRUE, pCreature->m_nId, nSlot);
            aItems.Add(pEntry);
        }
    }
}
#ifndef _XBOX
void CSWGuiUpgrade::ShowItems(BOOL bShow)  // PC 0x006C2F80  Xbox 0x000FAA20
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
        for (int i = 0; i < 4; i++)
        {
            m_aUpgradeButtons4[i].SetShown(FALSE);
            m_aUpgradeLabels4[i].SetShown(FALSE);
            if (i < 3)
            {
                m_aUpgradeButtons3[i].SetShown(FALSE);
                m_aUpgradeLabels3[i].SetShown(FALSE);
            }
        }
        m_lbItems.SetShown(TRUE);
        return;
    }

    if (m_nItemListMode == ITEMLIST_LIGHTSABER)
    {
        m_3dModel.SetShown(FALSE);
        m_cSlotName.SetShown(FALSE);
        m_cUpgradeCount.SetShown(FALSE);
        m_cUpgrades.SetShown(FALSE);
        m_cProperty.SetShown(FALSE);
        m_cDescriptionBackground.SetShown(FALSE);
        m_lbDesc.SetShown(FALSE);
        m_3dModelLs.SetShown(TRUE);
        m_cLightsaberSlotName.SetShown(TRUE);
        m_cAssemble.SetShown(TRUE);
        m_cLightsaberDescriptionBackground.SetShown(TRUE);
        m_lbDescLs.SetShown(TRUE);
        for (int i = 0; i < 4; i++)
        {
            m_aUpgradeButtons4[i].SetShown(FALSE);
            m_aUpgradeLabels4[i].SetShown(FALSE);
            if (i < 3)
            {
                m_aUpgradeButtons3[i].SetShown(TRUE);
                m_aUpgradeLabels3[i].SetShown(TRUE);
            }
        }
        SetActiveControl(&m_aUpgradeButtons3[0], FALSE);
    }
    else
    {
        BOOL bShowThreeSlots = FALSE;
        m_3dModel.SetShown(TRUE);
        m_cSlotName.SetShown(TRUE);
        m_cUpgradeCount.SetShown(TRUE);
        m_cUpgrades.SetShown(TRUE);
        m_cProperty.SetShown(TRUE);
        m_cAssemble.SetShown(TRUE);
        m_cDescriptionBackground.SetShown(TRUE);
        m_lbDesc.SetShown(TRUE);
        m_3dModelLs.SetShown(FALSE);
        m_cLightsaberSlotName.SetShown(FALSE);
        m_cLightsaberDescriptionBackground.SetShown(FALSE);
        m_lbDescLs.SetShown(FALSE);
        switch (m_nItemListMode)
        {
        case ITEMLIST_BLASTER:
            for (int i = 0; i < 4; i++)
            {
                m_aUpgradeButtons4[i].SetShown(TRUE);
                m_aUpgradeLabels4[i].SetShown(TRUE);
            }
            SetActiveControl(&m_aUpgradeButtons4[0], FALSE);
            break;
        case ITEMLIST_ARMOR:
            m_aUpgradeButtons4[0].SetShown(FALSE);
            m_aUpgradeLabels4[0].SetShown(FALSE);
            m_aUpgradeButtons4[1].SetShown(TRUE);
            m_aUpgradeLabels4[1].SetShown(TRUE);
            m_aUpgradeButtons4[2].SetShown(TRUE);
            m_aUpgradeLabels4[2].SetShown(TRUE);
            m_aUpgradeButtons4[3].SetShown(FALSE);
            m_aUpgradeLabels4[3].SetShown(FALSE);
            SetActiveControl(&m_aUpgradeButtons4[1], FALSE);
            break;
        case ITEMLIST_MELEE:
            for (int i = 0; i < 4; i++)
            {
                m_aUpgradeButtons4[i].SetShown(FALSE);
                m_aUpgradeLabels4[i].SetShown(FALSE);
            }
            SetActiveControl(&m_aUpgradeButtons4[0], FALSE);
            bShowThreeSlots = TRUE;
            break;
        }
        for (int i = 0; i < 3; i++)
        {
            m_aUpgradeButtons3[i].SetShown(bShowThreeSlots);
            m_aUpgradeLabels3[i].SetShown(bShowThreeSlots);
        }
    }
    m_lbItems.SetShown(FALSE);
}
#endif
CSWGuiUpgrade::CSWGuiUpgrade(CSWGuiManager* pManager)  // PC 0x006C6B60  Xbox 0x000FEC30
    : CSWGuiPanel(pManager)
{

    CExoString sControl;
    m_pUpgradeTable = new C2DA("upgrade", FALSE);
    m_pCrystalTable = new C2DA("upcrystals", FALSE);
    m_pUpgradeTable->Load2DArray();
    m_pCrystalTable->Load2DArray();
#ifdef _XBOX
    StartLoadFromLayout("upgrade");
#else
    {
        CResRef cLayout("upgrade");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_cTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
    InitControl(m_lbDesc, "LB_DESC", TRUE);
    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lbDescLs, "LB_DESC_LS", TRUE);

    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_cDescriptionBackground, "LBL_DESCBG", TRUE);
    InitControl(m_cLightsaberDescriptionBackground, "LBL_DESCBG_LS", TRUE);
    InitControl(m_3dModel, "3D_MODEL", TRUE);
    InitControl(m_3dModelLs, "3D_MODEL_LS", TRUE);
    InitControl(m_cSlotName, "LBL_SLOTNAME", TRUE);
    InitControl(m_cLightsaberSlotName, "LBL_LSSLOTNAME", TRUE);
    InitControl(m_cUpgrades, "LBL_UPGRADES", TRUE);
    InitControl(m_cUpgradeCount, "LBL_UPGRADE_COUNT", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblAAction, "LBL_A_ACTION", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
#endif
    InitControl(m_cProperty, "LBL_PROPERTY", TRUE);
#ifdef _XBOX
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblRanalogLs, "LBL_RANALOG_LS", TRUE);
#endif
    InitControl(m_cAssemble, "BTN_ASSEMBLE", TRUE);
#ifndef _XBOX
    InitControl(m_btnBack, "BTN_BACK", TRUE);
#endif
    m_cAssemble.m_nClickSound = CSWGuiManager::GUISOUND_UPGRADE;
    m_cAssemble.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnAssemble);
    m_cAssemble.AddEvent(GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiUpgrade::OnAssemble);
#ifdef _XBOX
    m_cAssemble.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiUpgrade::OnEnterAssemble);
    m_cAssemble.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cAssemble.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
    m_cAssemble.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
#else
    m_cAssemble.SetFocusable(FALSE);
#endif
    for (int i = 0; i < 4; i++)
    {
        if (i < 3)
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
        sControl.Format("LBL_UPGRADE4%d", i + 1);
        InitControl(m_aUpgradeLabels4[i], sControl, TRUE);
        sControl.Format("BTN_UPGRADE4%d", i + 1);
        InitControl(m_aUpgradeButtons4[i], sControl, TRUE);
        m_aUpgradeButtons4[i].AddEvent(GUIEVENT_A_BUTTON, this,
                                      (CSWGuiHandler)&CSWGuiUpgrade::OnSlotSelected);
        m_aUpgradeButtons4[i].AddEvent(GUIEVENT_START_BUTTON, this,
                                      (CSWGuiHandler)&CSWGuiUpgrade::OnSlotSelected);
        m_aUpgradeButtons4[i].AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                      (CSWGuiHandler)&CSWGuiUpgrade::OnEnterSlot);
        m_aUpgradeButtons4[i].m_nIndex = i;
        m_aUpgradeButtons4[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    StopLoadFromLayout();
    m_cSlotName.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cLightsaberSlotName.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cUpgradeCount.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cUpgrades.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cProperty.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_lbItems.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
#ifndef _XBOX
    m_cDescription.Initialize(m_lbDescLs.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDescLs.m_pProtoItem, 1.0f);
#else
    m_cDescription.Initialize(m_lbDescLs.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDescLs.m_pProtoItem);
#endif
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;
    pProto->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    pProto->m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    m_nItemListMode = 0;
    m_pSelectedItem = NULL;
    m_pSelectedItemCopy = NULL;
    m_bItemListShown = 0;
    for (i = 0; i < NUM_UPGRADE_SLOTS; i++)
        m_apItemEntries[i] = 0;
    if (g_bDo3DGUIs)
    {
        CSWGuiScene* pScene = &m_3dModel.m_cScene;
        pScene->m_pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        pScene->AddModel("upgitem_light", -1);
        pScene = &m_3dModelLs.m_cScene;
        pScene->m_pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        pScene->AddModel("upgitem_light", -1);
    }
#ifdef _XBOX
    m_pItemListControl = NULL;
#endif
#ifndef _XBOX
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
#endif
}
// PC 0x006C4AD0  Xbox 0x000FCA30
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
// PC 0x006C4D30  Xbox 0x000FCD10
void CSWGuiUpgrade::CloseItems()
{
    CSWGuiControl* pControl;

    ShowItems(FALSE);
    pControl = m_pItemListControl;
    m_bItemListShown = 0;
    SetActiveControl(pControl, FALSE);
    UpdateItems();
    OnEnterSlot(m_pActiveControl);
}
// PC 0x006C4D70  Xbox 0x000FCD50
void CSWGuiUpgrade::OnPanelAdded()
{
    if (m_pSelectedItem == NULL)
    {
        SetModal(FALSE);
        return;
    }

    m_pSelectedItemCopy = new CSWSItem(OBJECT_INVALID);
    m_pSelectedItemCopy->CopyItem(m_pSelectedItem);

    int nFirstSlot = 0;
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
            SetModal(FALSE);
            return;
        }
        for (int i = 0; i < m_pCrystalTable->GetNumRows(); i++)
        {
#ifdef _XBOX
            if (m_pCrystalTable->GetCExoStringEntry(i, sColumn, &sModel)
                && sModel.CompareNoCase(m_pSelectedItem->m_sTag))
            {
                BOOL bTemplate = m_pCrystalTable->GetCExoStringEntry(i, "Template", &sTemplate);
                if (bTemplate)
                {
                    m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL] = new CSWSItem(OBJECT_INVALID);
                    m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->LoadFromTemplate(sTemplate);
                    break;
                }
            }
#else
            if (m_pCrystalTable->GetCExoStringEntry(i, sColumn, &sModel)
                && sModel.CompareNoCase(m_pSelectedItem->m_sTag)
                && m_pCrystalTable->GetCExoStringEntry(i, "Template", &sTemplate))
            {
                m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL] = new CSWSItem(OBJECT_INVALID);
                m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->LoadFromTemplate(sTemplate);
                break;
            }
#endif
        }
        if (m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL] == NULL)
        {
            SetModal(FALSE);
            return;
        }
#ifdef _XBOX
        m_lblAAction.m_cText.m_cParams.SetStrRef(STRREF_SELECT_CRYSTAL);
#endif
        pLabels = m_aUpgradeLabels3;
        break;
    }
    case ITEMLIST_MELEE:
        pLabels = m_aUpgradeLabels3;
        break;
    case ITEMLIST_BLASTER:
        m_aUpgradeButtons4[1].SetMoveToControl(1, &m_aUpgradeButtons4[0]);
        m_aUpgradeButtons4[2].SetMoveToControl(3, &m_aUpgradeButtons4[3]);
        pLabels = m_aUpgradeLabels4;
        break;
    case ITEMLIST_ARMOR:
        m_aUpgradeButtons4[1].SetMoveToControl(1, &m_aUpgradeButtons4[2]);
        m_aUpgradeButtons4[2].SetMoveToControl(3, &m_aUpgradeButtons4[1]);
        nFirstSlot = 1;
        pLabels = m_aUpgradeLabels4;
        break;
    default:
        SetModal(FALSE);
        return;
    }
    ShowItems(FALSE);

    unsigned char nSlots = 0;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
    case ITEMLIST_MELEE:
        nSlots = 3;
        break;
    case ITEMLIST_BLASTER:
        nSlots = 4;
        break;
    case ITEMLIST_ARMOR:
        nSlots = 2;
        break;
    }
    int nEndSlot = nFirstSlot + nSlots;
    CExoString sTemplate;
    for (int i = 0; i < m_pUpgradeTable->GetNumRows(); i++)
    {
        m_pUpgradeTable->GetINTEntry(i, "UpgradeType", &nUpgradeType);
        m_pUpgradeTable->GetCExoStringEntry(i, "Template", &sTemplate);
        int nSlot;
        for (nSlot = nFirstSlot; nSlot < nEndSlot; nSlot++)
        {
            if (m_apItemEntries[nSlot] == NULL
                && nUpgradeType == SLOT_INFO[m_nItemListMode - 1][nSlot].nProperty)
                break;
        }
        if (nSlot < nEndSlot)
        {
            if (m_nItemListMode != ITEMLIST_LIGHTSABER)
            {
                m_asUpgradeTemplates[nSlot] = sTemplate.LowerCase();
                pLabels[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
            }
            m_anUpgradeProperties[nSlot] = i;
            if (m_pSelectedItem->GetIsUpgradeActive(i))
            {
                m_apItemEntries[nSlot] = new CSWSItem(OBJECT_INVALID);
                m_apItemEntries[nSlot]->LoadFromTemplate(sTemplate);
            }
            else if (m_nItemListMode != ITEMLIST_LIGHTSABER)
            {
                if (g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems()
                    ->FindItemWithTag(m_asUpgradeTemplates[nSlot]) == OBJECT_INVALID)
                    pLabels[nSlot].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
            }
        }
    }
    Update3DView();
    UpdateItems();
#ifdef _XBOX
    SetActiveControl(&m_cAssemble, FALSE);
#else
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x006C5370  Xbox 0x000FD370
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
            CExoLocString& sItemDescription = pItem->m_sDescIdentified;
            sItemDescription.GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(),
                                       &sDescription, 0);
#ifdef _XBOX
            CExoString sLive("LIVE1");
            if (m_nItemListMode == ITEMLIST_LIGHTSABER &&
                (int)m_pItemListControl->GetUserData() != UPGRADE_SLOT_COLOR_CRYSTAL &&
                g_pExoBase->m_pcExoAliasList->GetAliasPath(sLive).GetLength() != 0)
            {
                STRREF nStrRef = CTlkTable::STRREF_INVALID;
                switch ((unsigned char)pEntry->m_nUpgradeIndex)
                {
                case 0: nStrRef = 49249; break;
                case 1: nStrRef = 49250; break;
                case 2: nStrRef = 49251; break;
                case 3: nStrRef = 49252; break;
                case 4: nStrRef = 49253; break;
                case 5: nStrRef = 49254; break;
                case 6: nStrRef = 49255; break;
                case 7: nStrRef = 49256; break;
                case 8: nStrRef = 49257; break;
                case 9: nStrRef = 49258; break;
                case 10: nStrRef = 49259; break;
                case 11: nStrRef = 49260; break;
                case 12: nStrRef = 49261; break;
                case 22: nStrRef = 49262; break;
                case 23: nStrRef = 49264; break;
                case 24: nStrRef = 49263; break;
                }
                if (nStrRef != CTlkTable::STRREF_INVALID)
                {
                    STR_RES cString;
                    g_pTlkTable->Fetch(nStrRef, cString);
                    sDescription = cString.m_sString;
                }
            }
#endif
            if (sDescription == "")
                sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_NO_DESCRIPTION);
            int nSlot = (int)m_pItemListControl->GetUserData();
            if (m_nItemListMode == ITEMLIST_LIGHTSABER && nSlot != UPGRADE_SLOT_COLOR_CRYSTAL)
            {
                unsigned char nUpgradeIndex = pEntry->m_nUpgradeIndex;
                sDescription = m_pSelectedItem->GetKeyedPropertyString(nUpgradeIndex) + sDescription;
            }
            SetDescription(sDescription);
        }
        else
            SetDescription("");
    }
}
// PC 0x006C6120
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
            ~(1 << m_anUpgradeProperties[nSlot]);
    }
}
// PC 0x006C6190  Xbox 0x000FE8D0
void CSWGuiUpgrade::OnAssemble(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent == GUIEVENT_START_BUTTON)
        {
            m_pManager->PlayGuiSound(pControl->m_nClickSound);
        }
        m_pItemSelect->FinishUpgrading();
        m_bDeferredRemoval = 0;
        if (m_nExitState != EXITSTATE_DELETE)
        {
            m_nExitState = EXITSTATE_REMOVE;
        }
        m_pManager->PopModalPanel();
    }
}
// PC 0x006C61F0  Xbox 0x000FE930
void CSWGuiUpgrade::CancelPanel()
{

    CSWSItem* pItem;
    CItemRepository* pPartyItems;
    int i;

    delete m_pSelectedItem;
    m_pSelectedItem = m_pSelectedItemCopy;
    m_pSelectedItemCopy = NULL;
    pPartyItems = g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems();
    for (i = 0; i < m_aItemsAdded.num; i++)
    {
        pItem = m_aItemsAdded[i];
        for (int j = 0; j < NUM_UPGRADE_SLOTS; j++)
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
    m_pItemSelect->FinishUpgrading();
    m_bDeferredRemoval = 0;
    if (m_nExitState != EXITSTATE_DELETE)
    {
        m_nExitState = EXITSTATE_REMOVE;
    }
    m_pManager->PopModalPanel();
}
// PC 0x006C6330  Xbox 0x000FEA70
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
                pCreature->UnequipItem(m_pPresetItem);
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
        SetModal(FALSE);
    }
}
// PC 0x006C6500  Xbox 0x000FE360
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
            if (nSlot == UPGRADE_SLOT_COLOR_CRYSTAL)
            {
                CExoString sTemplate;
                aControls.Add(CreateItemEntry(m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->GetId(), -1));
                for (int i = 0; i < m_pCrystalTable->GetNumRows(); i++)
                {
                    m_pCrystalTable->GetCExoStringEntry(i, "Template", &sTemplate);
                    sTemplate = sTemplate.LowerCase();
                    if (sTemplate != m_apItemEntries[UPGRADE_SLOT_COLOR_CRYSTAL]->m_sTag)
                    {
                        OBJECT_ID oidItem = pRepository->FindItemWithTag(sTemplate);
                        if (oidItem != OBJECT_INVALID)
                            aControls.Add(CreateItemEntry(oidItem, i));
                    }
                }
            }
            else
            {
                CExoString sTemplate;
                int nOtherSlot = nSlot == UPGRADE_SLOT_POWER_CRYSTAL_1
                    ? UPGRADE_SLOT_POWER_CRYSTAL_2 : UPGRADE_SLOT_POWER_CRYSTAL_1;
                aControls.Add(CreateItemEntry(OBJECT_INVALID, -1));
                if (m_apItemEntries[nSlot] != NULL)
                    aControls.Add(CreateItemEntry(m_apItemEntries[nSlot]->GetId(), m_anUpgradeProperties[nSlot]));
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
                            aControls.Add(CreateItemEntry(oidItem, i));
                    }
                }
            }
            m_pItemListControl = pControl;
            m_lbItems.AddControls(aControls, TRUE, FALSE, FALSE);
            ShowItems(TRUE);
            SetActiveControl(&m_lbItems, FALSE);
            m_bItemListShown = 1;
        }
        else
        {
            CSWSItem*& pOldItem = m_apItemEntries[nSlot];
            if (pOldItem != NULL)
            {
                m_pSelectedItem->m_nUpgrades &=
                    ~(CSWSItem::UPGRADE_PROPERTY_MASK << m_anUpgradeProperties[nSlot]);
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
                if (pItem == NULL)
                    return;
                CSWSCreature* pCreature = NULL;
                unsigned long nEquipSlot = 0;
                if (m_pItemSelect->GetUpgradeItemEquipped())
                {
                    nEquipSlot = m_pItemSelect->GetUpgradeItemProperty();
                    pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                        m_pItemSelect->GetUpgradeItemId());
                }
                m_pSelectedItem->m_nUpgrades |=
                    CSWSItem::UPGRADE_PROPERTY_MASK << m_anUpgradeProperties[nSlot];
                if (pCreature != NULL && !pCreature->CanEquipItem(m_pSelectedItem, &nEquipSlot, FALSE, FALSE, FALSE))
                {
                    CSWGuiMessageBox* pMessageBox = g_pAppManager->GetClientExoApp()
                        ->GetInGameGui()->m_pMessageBox;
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
// PC 0x006C6A80  Xbox 0x000FF880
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
            if (m_nItemListMode == ITEMLIST_LIGHTSABER)
            {
                m_lbDescLs.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            }
            else
            {
                m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            }
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            if (m_nItemListMode == ITEMLIST_LIGHTSABER)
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
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006C32E0  Xbox 0x000FAE40
void CSWGuiUpgrade::SetDescription(const CExoString& sDescription)
{
    CSWGuiListBox* pListBox;
    int nHeight;
    CSWGuiControl* pControl;

    m_cDescription.m_cText.m_cParams.SetText(sDescription);
    pListBox = &m_lbDesc;
#ifdef _XBOX
    CSWGuiLabel* pRanalog = &m_lblRanalog;
#endif
    if (m_nItemListMode == ITEMLIST_LIGHTSABER)
    {
        pListBox = &m_lbDescLs;
#ifdef _XBOX
        pRanalog = &m_lblRanalogLs;
#endif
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
#ifdef _XBOX
    pRanalog->SetVisible(pListBox->IsOversized());
#endif
}
// PC 0x006C33A0  Xbox 0x000FAF50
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
// PC 0x006C3460  Xbox 0x000FB010
void CSWGuiUpgrade::GetArmorModelAndTextureResRef(
    int nAppearance, int nBodyVariation, int nTextureVar,
    CExoString& sModel, CExoString& sTexture)
{
    char sModelColumn[] = "ModelA";
    char sTextureColumn[] = "TEXA";
    int nBody = max(1, min(10, nBodyVariation));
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
// PC 0x006C3630  Xbox 0x000FB1F0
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
            if (m_pSelectedItem->m_nBaseItem == BASE_ITEM_BLASTER_CARBINE)
            {
                sCameraHook = sCameraHook + "a";
                sRotateHook = sRotateHook + "a";
            }
            break;
        case CSWBaseItem::ITEM_TYPE_STUN_BATON:
            if (m_pSelectedItem->m_nBaseItem == BASE_ITEM_STUN_BATON)
            {
                sCameraHook = sCameraHook + "a";
                sRotateHook = sRotateHook + "a";
            }
            break;
        }

        CAurCamera* pCamera = pView->m_cScene.m_pCamera;
        CAurObject* pRoom = pScene->GetModel(0);
        if (pRoom->GetPart((char*)sCameraHook.CStr()) == NULL)
            sCameraHook = "camerahook";
        pCamera->AttachToObject(pScene->GetModel(0), sCameraHook.CStr(), Gob::ATTACH_NORMAL);
        pCamera->SetViewAngle(22.726f);
        CAurObject* pModel = pScene->AddModel(sModel, -1);
        if (pModel != NULL)
        {
            if (!sTexture.IsEmpty())
                pModel->ReplaceTexture("", (char*)sTexture.CStr());
            if (pRoom->GetPart((char*)sRotateHook.CStr()) != NULL)
            {
                pModel->AttachToObject(pRoom, (char*)sRotateHook.CStr(), Gob::ATTACH_NORMAL);
                pRoom->PlayAnimation("rotate", 1.0f, 0, 0);
            }
            if (m_pSelectedItem->GetBaseItem()->m_bPoweredItem)
                pModel->PlayAnimation("powered", 1.0f, 0, 0);
            if (m_nItemListMode == ITEMLIST_ARMOR)
                pModel->PlayAnimation("neutral", 1.0f, 0, 0);
        }
    }
}
// PC 0x006C3AA0  Xbox 0x000FB660
void CSWGuiUpgrade::UpdateItems()
{
    CResRef cIcon;
    CExoString sDescription;
    int nFirstSlot = 0;
    CSWGuiLabel* pLabels;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
    case ITEMLIST_MELEE:
        pLabels = m_aUpgradeLabels3;
        break;
    case ITEMLIST_ARMOR:
        nFirstSlot = 1;
    case ITEMLIST_BLASTER:
        pLabels = m_aUpgradeLabels4;
        break;
    }
    unsigned char nSlots = 0;
    switch (m_nItemListMode)
    {
    case ITEMLIST_LIGHTSABER:
    case ITEMLIST_MELEE:
        nSlots = 3;
        break;
    case ITEMLIST_BLASTER:
        nSlots = 4;
        break;
    case ITEMLIST_ARMOR:
        nSlots = 2;
        break;
    }
    int nEndSlot = nFirstSlot + nSlots;
    for (int i = nFirstSlot; i < nEndSlot; i++)
    {
        if (m_apItemEntries[i] != NULL)
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                m_apItemEntries[i]->GetBaseItemType());
            cIcon = m_apItemEntries[i]->GetIcon();
        }
        else
        {
            cIcon = SLOT_INFO[m_nItemListMode - 1][i].pszIcon;
        }
        pLabels[i].m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
    }
    SetDescription(m_pSelectedItem->GetPropertyDescription());
}
// PC 0x006C3C30  Xbox 0x000FB800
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
                m_cLightsaberSlotName.m_cText.m_cParams.SetText(sName);
            }
            else
                m_cLightsaberSlotName.m_cText.m_cParams.SetStrRef(nStrRef);
#ifdef _XBOX
            m_lblAAction.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
            m_lblAAction.m_cText.m_cParams.SetStrRef(STRREF_SELECT_CRYSTAL);
#endif
        }
        else
        {
            int nCount = 0;
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSItem* pItem = pServer->GetItemByGameObjectID(
                pServer->GetPartyTable()->GetPartyItems()->FindItemWithTag(
                    m_asUpgradeTemplates[nSlot]));
            if (pItem != NULL)
                nCount = pItem->m_nStackSize;
            m_cSlotName.m_cText.m_cParams.SetStrRef(nStrRef);
            {
                CExoString sCount(nCount);
                m_cUpgradeCount.m_cText.m_cParams.SetText(sCount);
            }
            m_cUpgrades.m_cText.m_cParams.SetStrRef(STRREF_UPGRADES);
            CSWSItem* pSelectedItem = m_pSelectedItem;
            m_cProperty.m_cText.m_cParams.SetText(
                pSelectedItem->GetKeyedPropertyString(m_anUpgradeProperties[nSlot]));
#ifdef _XBOX
            if (nCount == 0 && m_apItemEntries[nSlot] == NULL)
            {
                m_lblAAction.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
                m_lblAAction.m_cText.m_cParams.SetStrRef(STRREF_EQUIP);
            }
            else
            {
                m_lblAAction.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                m_lblAAction.m_cText.m_cParams.SetStrRef(m_apItemEntries[nSlot] != NULL ? 36840 : 31387);
            }
#endif
        }
    }
}

// Dead code: not in the PC executable
void CSWGuiUpgrade::OnEnterAssemble(CSWGuiControl* pControl)  // Xbox 0x000FBA50
{
#ifdef _XBOX
    m_lblAAction.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
    m_lblAAction.m_cText.m_cParams.SetStrRef(STRREF_ASSEMBLE);
#endif
    m_cSlotName.m_cText.m_cParams.SetText("");
    m_cLightsaberSlotName.m_cText.m_cParams.SetText("");
    m_cUpgradeCount.m_cText.m_cParams.SetText("");
    m_cProperty.m_cText.m_cParams.SetText("");
    m_cUpgrades.m_cText.m_cParams.SetText("");
}

#ifdef _XBOX
// PC 0x006C2F80  Xbox 0x000FAA20
void CSWGuiUpgrade::ShowItems(BOOL bShow)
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
        for (int i = 0; i < 4; i++)
        {
            m_aUpgradeButtons4[i].SetShown(FALSE);
            m_aUpgradeLabels4[i].SetShown(FALSE);
            if (i < 3)
            {
                m_aUpgradeButtons3[i].SetShown(FALSE);
                m_aUpgradeLabels3[i].SetShown(FALSE);
            }
        }
        m_lbItems.SetShown(TRUE);
        return;
    }

    if (m_nItemListMode == ITEMLIST_LIGHTSABER)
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
        m_cAssemble.SetMoveToControl(2, &m_aUpgradeButtons3[1]);
        for (int i = 0; i < 4; i++)
        {
            m_aUpgradeButtons4[i].SetShown(FALSE);
            m_aUpgradeLabels4[i].SetShown(FALSE);
            if (i < 3)
            {
                m_aUpgradeButtons3[i].SetShown(TRUE);
                m_aUpgradeLabels3[i].SetShown(TRUE);
            }
        }
    }
    else
    {
        BOOL bShowThreeSlots = FALSE;
        m_3dModel.SetShown(TRUE);
        m_cSlotName.SetShown(TRUE);
        m_cUpgradeCount.SetShown(TRUE);
        m_cUpgrades.SetShown(TRUE);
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
        switch (m_nItemListMode)
        {
        case ITEMLIST_BLASTER:
            for (int i = 0; i < 4; i++)
            {
                m_aUpgradeButtons4[i].SetShown(TRUE);
                m_aUpgradeLabels4[i].SetShown(TRUE);
            }
            m_cAssemble.SetMoveToControl(0, &m_aUpgradeButtons4[1]);
            m_cAssemble.SetMoveToControl(2, &m_aUpgradeButtons4[1]);
            break;
        case ITEMLIST_ARMOR:
            m_aUpgradeButtons4[0].SetShown(FALSE);
            m_aUpgradeLabels4[0].SetShown(FALSE);
            m_aUpgradeButtons4[1].SetShown(TRUE);
            m_aUpgradeLabels4[1].SetShown(TRUE);
            m_aUpgradeButtons4[2].SetShown(TRUE);
            m_aUpgradeLabels4[2].SetShown(TRUE);
            m_aUpgradeButtons4[3].SetShown(FALSE);
            m_aUpgradeLabels4[3].SetShown(FALSE);
            m_cAssemble.SetMoveToControl(0, &m_aUpgradeButtons4[1]);
            m_cAssemble.SetMoveToControl(2, &m_aUpgradeButtons4[1]);
            break;
        case ITEMLIST_MELEE:
            for (int i = 0; i < 4; i++)
            {
                m_aUpgradeButtons4[i].SetShown(FALSE);
                m_aUpgradeLabels4[i].SetShown(FALSE);
            }
            m_cAssemble.SetMoveToControl(0, &m_aUpgradeButtons3[1]);
            m_cAssemble.SetMoveToControl(2, &m_aUpgradeButtons3[1]);
            bShowThreeSlots = TRUE;
            break;
        }
        for (int i = 0; i < 3; i++)
        {
            m_aUpgradeButtons3[i].SetShown(bShowThreeSlots);
            m_aUpgradeLabels3[i].SetShown(bShowThreeSlots);
        }
    }
    m_lbItems.SetShown(FALSE);
}
#endif

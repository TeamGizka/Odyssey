///////////////////////////////////////////////////////////////////////////////
//  cpanelinventory.cpp
//
//  The inventory of the player: plot items, techniques and flyer upgrades.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cguicollections.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cgameobject_inventory.h"
#include "crules.h"
#include "cwartlktable.h"

// The columns of items.2da the list reads.
#define ITEMS_COLUMN_CATEGORY       2
#define ITEMS_COLUMN_ICON           5
#define ITEMS_COLUMN_NAME           6
#define ITEMS_COLUMN_DESCRIPTION    7

// The room between two items of the list, and between the filter and the lists.
#define INVENTORY_ITEM_SPACING      7
#define INVENTORY_LIST_SPACING      4
#define INVENTORY_ICON_SIZE         25
#define INVENTORY_DEBUG             0

#define STRREF_HELP_INVENTORY       130072
#define STRREF_HELP_FILTER           71768
#define STRREF_FLYER                 77647
#define STRREF_TECHNIQUES            98207
#define STRREF_FILTER_FLYER_UPGRADES 118965
#define STRREF_FILTER_ALL_ITEMS      128066
#define STRREF_PLOT_ITEMS            128067
#define STRREF_FILTER_TECHNIQUES     128068
#define STRREF_HELP_BACK             130071

// PC 0x00555250
CPanelInventory::CPanelInventory(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_nFilter((eFilter)0)
{
    StartLoadFromLayout("lti_coll_plot");
    InitControl(m_btnFilter, "ButtonFilter", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    m_btnFilter.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelInventory::OnA);
    m_btnFilter.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelInventory::OnA);
    m_btnFilter.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelInventory::OnEnter);
    m_btnFilter.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelInventory::OnExit);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelInventory::OnB);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelInventory::OnB);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelInventory::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelInventory::OnExit);
    CGuiListBox* pList = &m_lbItems;
    pList->SetClickSelectItems(TRUE);
    pList->SetActivateSelection(TRUE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelInventory::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelInventory::OnListDown);
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    pWarriorsManager->GetPanel(PANEL_HELP_BAR)->SetVisible(TRUE);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelInventory::OnB);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelInventory::OnB);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelInventory::OnRStick);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelInventory::OnRStick);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelInventory::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelInventory::OnPageDown);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lbDesc, "LBDesc", TRUE);
    InitControl(m_lbItems, "ListBoxTitle", TRUE);
    InitControl(m_lblA, "LabelA", TRUE);
    InitControl(m_lblAText, "LabelAText", TRUE);
    InitControl(m_lblB, "LabelB", TRUE);
    InitControl(m_lblBText, "LabelBText", TRUE);
    InitControl(m_lblFilter, "LabelFilter", TRUE);
    InitControl(m_lblFilterBack, "Lfilterback", TRUE);
    StopLoadFromLayout();

    ApplyFilter(FALSE);
    SetActiveControl(&m_btnBack, FALSE);
    CheckFilterButton();
}

// PC 0x0055D6B0
void CPanelInventory::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

// PC 0x00554EA0
void CPanelInventory::BuildItemList()
{
    CExoString sName;
    CExoString sIcon;
    CExoArrayList<CInventorySlot*> lSlots;
    CExoArrayList<CGuiControl*> lControls;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CInventorySlot* pSlot = pPlayer->GetCGameObject_Inventory()->GetFirst();
    if (m_nFilter == FILTER_PLOT)
    {
        m_btnFilter.m_bEnabled = FALSE;
        CGuiExtent cExtent = m_btnBack.m_cExtent;
        cExtent.m_nLeft = (m_cExtent.m_nWidth - cExtent.m_nWidth) / 2;
        m_btnBack.SetExtent(cExtent);
    }
    while (pSlot != NULL)
    {
        BOOL bShow = FALSE;
        unsigned char nType = pSlot->GetType();
        switch (m_nFilter)
        {
            case FILTER_ALL:
                bShow = TRUE;
                break;
            case FILTER_PLOT:
                bShow = nType == ITEM_TYPE_PLOT_ITEM;
                break;
            case FILTER_TECHNIQUES:
                bShow = nType == ITEM_TYPE_IMPROVE;
                break;
            case FILTER_FLYER:
                bShow = nType == ITEM_TYPE_MGWEAPON;
                break;
        }
        if (bShow)
        {
            // [INFERRED] The exception map holds two string temporaries of a compiled-out block that filled both names.
            if (INVENTORY_DEBUG)
            {
                C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
                pItems->GetCExoStringEntry(pSlot->GetItemId(), "Name", &sName);
                pItems->GetCExoStringEntry(pSlot->GetItemId(), "Icon", &sIcon);
            }
            lControls.Add(CreateListControl(pSlot));
        }
        pSlot = pPlayer->GetCGameObject_Inventory()->GetNext();
    }
    m_lbDesc.ClearItems();
    m_lbItems.AddControls(lControls, TRUE, FALSE, TRUE, TRUE);
    SetActiveControl(&m_btnBack, FALSE);
    m_lbItems.SetSelectedControl(0, FALSE);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelInventory::OnRStick);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelInventory::OnRStick);
}

// PC 0x00554880
void CPanelInventory::OnListUp(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbItems)
    {
        m_lbItems.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

// PC 0x005548A0
void CPanelInventory::OnListDown(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbItems)
    {
        m_lbItems.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x005548C0
void CPanelInventory::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x005548E0
void CPanelInventory::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x005551D0
void CPanelInventory::OnA(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        ApplyFilter(TRUE);
    }
}

// PC 0x00554900
void CPanelInventory::OnB(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_INVENTORY);
    }
}

// PC 0x00554930
void CPanelInventory::OnRStick(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
    else if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x00554C20
void CPanelInventory::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnFilter)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_FILTER);
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else if (pControl->AsButton() != NULL)
    {
        int nItemId = pControl->GetUserData();
        int nDescStrRef;
        C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
        pItems->GetINTEntry(nItemId, ITEMS_COLUMN_DESCRIPTION, &nDescStrRef);
        SetDescription(nDescStrRef);
    }
}

void CPanelInventory::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_INVENTORY);
}

// PC 0x005551F0
void CPanelInventory::AddFilter(eFilter nFilter)
{
    if (m_lFilters.IndexOf(nFilter) < 0)
    {
        m_lFilters.Add(nFilter);
        if (m_lFilters.num == 1)
        {
            ApplyFilter(TRUE);
        }
        CheckFilterButton();
    }
}

void CPanelInventory::RemoveFilter(eFilter nFilter)
{
    if (m_lFilters.IndexOf(nFilter) < 0)
    {
        m_lFilters.Remove(nFilter);
        ApplyFilter(FALSE);
        CheckFilterButton();
    }
}

// PC 0x00554990
void CPanelInventory::SetTitle(unsigned long nStrRef)
{
    m_lblTitle.m_cText.m_cParams.SetStrRef(nStrRef);
}

// PC 0x005549A0
void CPanelInventory::SetDescription(unsigned long nStrRef)
{
    CGuiListBox* pList = &m_lbDesc;
    pList->ClearItems();
    if (nStrRef != STRREF_INVALID)
    {
        CGuiLabel* pProto = (CGuiLabel*)m_lbDesc.GetProtoItem();
        CGuiExtent cExtent = pProto->m_cExtent;
        CGuiLabel* pLabel = new CGuiLabel();
        pLabel->Initialize(cExtent, pProto);
        STR_RES strRes;
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(nStrRef, strRes, pPlayer->GetGender(), FALSE, TRUE);
        pLabel->m_cText.m_cParams.SetText(strRes.m_sString);
        cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
        pLabel->SetExtent(cExtent);
        pList->AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
        if (cExtent.m_nHeight > m_lbDesc.m_cExtent.m_nHeight)
        {
            pList->SetItemsOversized(TRUE);
        }
        else
        {
            pList->SetItemsOversized(FALSE);
        }
    }
}

// PC 0x00554B20
void CPanelInventory::CheckFilterButton()
{
    BOOL bShowFilter = m_lFilters.GetSize() > 1;
    m_lblA.SetEnabledFlag(bShowFilter);
    m_lblAText.SetEnabledFlag(bShowFilter);
    m_lblFilter.SetEnabledFlag(bShowFilter);
    m_lblFilterBack.SetEnabledFlag(bShowFilter);

    CGuiExtent cItems = m_lbItems.m_cExtent;
    CGuiExtent cDesc = m_lbDesc.m_cExtent;
    int nBottom = cItems.m_nTop + cItems.m_nHeight;
    int nTop;
    if (m_lblFilterBack.GetEnabled())
    {
        nTop = m_lblFilterBack.m_cExtent.m_nTop + m_lblFilterBack.m_cExtent.m_nHeight;
    }
    else
    {
        nTop = m_lblFilter.m_cExtent.m_nTop;
    }
    nTop += INVENTORY_LIST_SPACING;
    cItems.m_nTop = nTop;
    cDesc.m_nTop = nTop;
    cItems.m_nHeight = nBottom - nTop;
    cDesc.m_nHeight = cItems.m_nHeight;
    m_lbItems.SetExtent(cItems);
    m_lbDesc.SetExtent(cDesc);
}

// PC 0x00554CB0
CGuiControl* CPanelInventory::CreateListControl(CInventorySlot* pSlot)
{
    C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
    CExoString sIcon;
    int nCategory;
    pItems->GetINTEntry(pSlot->GetItemId(), ITEMS_COLUMN_CATEGORY, &nCategory);
    pItems->GetCExoStringEntry(pSlot->GetItemId(), ITEMS_COLUMN_ICON, &sIcon);
    int nNameStrRef;
    pItems->GetINTEntry(pSlot->GetItemId(), ITEMS_COLUMN_NAME, &nNameStrRef);
    CExoString sIconHilite(sIcon);
    CGuiButton* pProto = (CGuiButton*)m_lbItems.GetProtoItem();
    CGuiIconTextButton* pButton = new CGuiIconTextButton();
    pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, pProto->m_cExtent.m_nWidth, INVENTORY_ICON_SIZE, FALSE);
    pButton->m_bFixedIconSize = TRUE;
    pButton->m_cText.m_cParams.SetStrRef(nNameStrRef);
    CGuiExtent cExtent = pButton->m_cExtent;
    cExtent.m_nHeight = pButton->m_cText.GetIdealHeight(-1) + INVENTORY_ITEM_SPACING;
    pButton->SetExtent(cExtent);
    pButton->SetUserData(pSlot->GetItemId());
    pButton->InitializeIcon(sIcon, sIconHilite, FALSE);
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelInventory::OnEnter);
    return pButton;
}

// PC 0x005550E0
void CPanelInventory::ApplyFilter(BOOL bNext)
{
    eFilter nOldFilter = m_nFilter;
    if (m_lFilters.num == 0)
    {
        m_nFilter = FILTER_ALL;
    }
    else if (bNext)
    {
        int nIndex = (m_lFilters.IndexOf(m_nFilter) + 1) % m_lFilters.num;
        m_nFilter = nIndex < m_lFilters.num ? m_lFilters[nIndex] : FILTER_ALL;
    }
    if (nOldFilter != m_nFilter)
    {
        unsigned int nFilterStrRef = 0;
        unsigned int nButtonStrRef = 0;
        switch (m_nFilter)
        {
            case FILTER_ALL:
                nFilterStrRef = STRREF_FILTER_ALL_ITEMS;
                break;
            case FILTER_PLOT:
                nFilterStrRef = STRREF_PLOT_ITEMS;
                break;
            case FILTER_TECHNIQUES:
                nFilterStrRef = STRREF_FILTER_TECHNIQUES;
                nButtonStrRef = STRREF_FLYER;
                break;
            case FILTER_FLYER:
                nFilterStrRef = STRREF_FILTER_FLYER_UPGRADES;
                nButtonStrRef = STRREF_TECHNIQUES;
                break;
        }
        m_lblFilter.m_cText.m_cParams.SetStrRef(nFilterStrRef);
        if (nButtonStrRef != 0)
        {
            m_btnFilter.m_cText.m_cParams.SetStrRef(nButtonStrRef);
        }
        BuildItemList();
    }
}

///////////////////////////////////////////////////////////////////////////////
//  cpanelstore.cpp
//  The store: the player's goods against the merchant's.
///////////////////////////////////////////////////////////////////////////////
#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cpanelstore.h"
#include "cpanelmain.h"
#include "cguimessagebox.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cstyledescriptor.h"
#include "cstore.h"
#include "cgameobject_inventory.h"
#include "cgem.h"
#include "crules.h"
#include "cwartlktable.h"
#include "cpanelhelpbar.h"
// The columns of items.2da
#define ITEMS_COLUMN_CATEGORY       2
#define ITEMS_COLUMN_ICON           5
#define ITEMS_COLUMN_NAME           6
// An item count that stands for all of them
#define ITEM_COUNT_ALL              0xFF
// The table of the styles
#define TWODA_STYLES                43
#define STRREF_CONFIRM_BUY          3857
#define STRREF_CONFIRM_SELL         3993
#define STRREF_BACK                 43017
#define STRREF_BUY_PRICE            45192
#define STRREF_IN_INVENTORY         53450
#define STRREF_NOT_ENOUGH_SILVER    102339
#define STRREF_UNLIMITED            104766
#define STRREF_PURCHASE             105913
#define STRREF_SELL                 105914
#define STRREF_STORE_STOCK          108751
#define STRREF_SELL_PRICE           108759
#define STRREF_DEMON_SWORD          129700
#define STRREF_DEMON_STAFF          129720
#define STRREF_BUY                  130216
#define STRREF_HELP_SELL_ITEM       130261
#define STRREF_HELP_PURCHASE_ITEM   130262
#define STRREF_HELP_BACK_TO_SELL    130263
#define STRREF_HELP_EXIT            130264
#define STRREF_HELP_BUY             130265
#define STRREF_HELP_SELL            130266
#define STRREF_HELP_BACK            130267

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

// PC 0x00585E00
CPanelStore::CPanelStore(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_pStore = NULL;
    m_pPlayerInventory = NULL;
    m_pStoreInventory = NULL;
    StartLoadFromLayout("lti_store");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblPlayerInv, "LabelPlayerInv", TRUE);
    InitControl(m_lblStoreInv, "LabelStoreInv", TRUE);
    InitControl(m_lblYourGoldTitle, "YourGoldTitle", TRUE);
    InitControl(m_lblPlayerSilverIcon, "PlayerSilverIcon", TRUE);
    InitControl(m_lblPlayerSilver, "PlayerSilver", TRUE);
    m_lbStoreItems.SetClickSelectItems(TRUE);
    m_lbPlayerInventory.SetClickSelectItems(TRUE);
    InitControl(m_btnPurchase, "ButtonPurchase", TRUE);
    InitControl(m_btnD, "ButtonD", TRUE);
    InitControl(m_btnInv, "ButtonInv", TRUE);
    InitControl(m_btnExit, "ButtonExit", TRUE);
    m_btnPurchase.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnSelectStoreButton);
    m_btnPurchase.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnSelectStoreButton);
    m_btnPurchase.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnEnter);
    m_btnPurchase.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelStore::OnExit);
    m_btnD.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnB);
    m_btnD.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnB);
    m_btnD.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnEnter);
    m_btnD.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelStore::OnExit);
    m_btnInv.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnY);
    m_btnInv.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnY);
    m_btnInv.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnEnter);
    m_btnInv.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelStore::OnExit);
    m_btnExit.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnExitButton);
    m_btnExit.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnExitButton);
    m_btnExit.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnEnter);
    m_btnExit.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelStore::OnExit);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelStore::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelStore::OnListDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelStore::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelStore::OnPageDown);
    m_lbStoreItems.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnSelectStoreButton);
    m_lbPlayerInventory.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnSelectInvButton);
    if (pManager->AsWarriorsManager()->GetHelpBar() != NULL)
    {
        pManager->AsWarriorsManager()->GetHelpBar()->SetVisible(TRUE);
        m_bMadeHelpBar = FALSE;
    }
    else
    {
        pManager->AsWarriorsManager()->NewPanel(PANEL_HELP_BAR, 0);
        pManager->AsWarriorsManager()->GetHelpBar()->SetVisible(TRUE);
        pManager->AsWarriorsManager()->GetHelpBar()->SetAlpha(1.0f);
        m_bMadeHelpBar = TRUE;
    }
    m_pManager->AsWarriorsManager()->SetHelpBarText("");

    InitControl(m_lbPlayerInventory, "ListBoxPlayerInventory", TRUE);
    InitControl(m_lbStoreItems, "ListBoxStoreItems", TRUE);
    InitControl(m_lbDesc, "ListBoxDesc", TRUE);
    InitControl(m_lblLabelItemCost, "LabelItemCost", TRUE);
    InitControl(m_lblLabelItemAvail, "LabelItemAvail", TRUE);
    InitControl(m_lblLabelItemInInv, "LabelItemInInv", TRUE);
    InitControl(m_lblItemCost, "ItemCost", TRUE);
    InitControl(m_lblItemAvail, "ItemAvail", TRUE);
    InitControl(m_lblItemInInv, "ItemInInv", TRUE);
    m_lbDesc.SetAutoScroll(0.24f, 0.24f);

    SetActiveControl(&m_btnPurchase, FALSE);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelStore::OnB);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelStore::OnB);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelStore::OnRStick);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelStore::OnRStick);
    SetGold();
    StopLoadFromLayout();

    m_eMode = STORE_MODE_BUY;
    SetMode(STORE_MODE_BUY, 0.0f);
    m_pChapterPrices = new C2DA("chapterprice", FALSE);
    if (m_pChapterPrices != NULL && !m_pChapterPrices->Load2DArray())
    {
        delete m_pChapterPrices;
        m_pChapterPrices = NULL;
    }
    m_nSelectedItem = -1;
    m_nSellPrice = 0;
}

// PC 0x00583850
CPanelStore::~CPanelStore()
{
    delete m_pChapterPrices;
    if (m_pManager->AsWarriorsManager()->m_pCurrentSelectedObject != NULL)
    {
        ((CPanelCurrentSelectedObject*)m_pManager->AsWarriorsManager()->m_pCurrentSelectedObject)->Pulse();
    }
    if (m_bMadeHelpBar && g_pAppBase->GetGuiManager()->GetPanel(PANEL_HELP_BAR) != NULL)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_HELP_BAR);
    }
}

// PC 0x00583AB0
void CPanelStore::OnExitButton(CGuiControl* pControl, long nParam)
{
    OnBackButton(pControl, nParam);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
}

void CPanelStore::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        m_pStore->CloseStore();
    }
}

// PC 0x005831D0
void CPanelStore::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnPurchase)
    {
        if (m_eMode == STORE_MODE_SELL)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELL_ITEM);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_PURCHASE_ITEM);
        }
    }
    else if (pControl == &m_btnD)
    {
        if (m_eMode == STORE_MODE_SELL)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK_TO_SELL);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_EXIT);
        }
    }
    else if (pControl == &m_btnInv)
    {
        if (m_eMode == STORE_MODE_SELL)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BUY);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELL);
        }
    }
    else if (pControl == &m_btnExit)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText("");
    }
}

// PC 0x00583AE0
void CPanelStore::SetStore(CStore* pStore)
{
    BOOL bHasStyle1 = FALSE;
    BOOL bHasStyle2 = FALSE;
    C2DA* pStyles = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLES);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        int nNumStyles = pPlayer->m_lStyles.num;
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            CStyleDescriptor* pStyle = pPlayer->m_lStyles[nStyle];
            if (pStyle->IsValid())
            {
                if (pStyle->m_nStyle == STYLE_SINGLESWORD && pStyle->m_nNameStrRef == STRREF_DEMON_SWORD)
                {
                    bHasStyle1 = TRUE;
                }
                if (pStyle->m_nStyle == STYLE_STAFF && pStyle->m_nNameStrRef == STRREF_DEMON_STAFF)
                {
                    bHasStyle2 = TRUE;
                }
            }
        }
    }
    if (pStore != NULL)
    {
        m_pStore = pStore;
        m_pStoreInventory = pStore->GetCGameObject_Inventory();
        m_pPlayerInventory = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_Inventory();
        if (bHasStyle1)
        {
            m_pStoreInventory->RemoveItem(367, 1);
        }
        if (bHasStyle2)
        {
            m_pStoreInventory->RemoveItem(369, 1);
        }
    }
}
//
//
//

// PC 0x00583380
void CPanelStore::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText("");
}

// PC 0x005833F0
void CPanelStore::OnListUp(CGuiControl* pControl, long nParam)
{
    if (m_lbPlayerInventory.m_bVisible && m_pActiveControl != &m_lbPlayerInventory)
    {
        m_lbPlayerInventory.HandleInputEvent(GUIEVENT_UP, nParam);
    }
    else if (m_lbStoreItems.m_bVisible && m_pActiveControl != &m_lbStoreItems)
    {
        m_lbStoreItems.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}
// PC 0x00583440
void CPanelStore::OnListDown(CGuiControl* pControl, long nParam)
{
    if (m_lbPlayerInventory.m_bVisible && m_pActiveControl != &m_lbPlayerInventory)
    {
        m_lbPlayerInventory.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
    else if (m_lbStoreItems.m_bVisible && m_pActiveControl != &m_lbStoreItems)
    {
        m_lbStoreItems.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x00584C20
void CPanelStore::SetPlayerInventoryItems()
{
    CExoString sIcon;
    CExoString sName;
    CExoArrayList<CGuiControl*> lControls;
    ClearItemInfo();
    int nSelected = m_lbPlayerInventory.m_nSelectedItem;
    m_lbPlayerInventory.ClearItems();
    CGuiControl* pProto = m_lbPlayerInventory.m_pProtoItem;
    CInventorySlot* pSlot = m_pPlayerInventory->GetFirst();
    while (pSlot != NULL)
    {
        if (pSlot->GetType() != ITEM_TYPE_GEM)
        {
            pSlot = m_pPlayerInventory->GetNext();
        }
        else
        {
            CGuiIconTextButton* pButton = CreatePlayerInvListControl(pSlot);
            pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnInvItemSelect);
            pButton->m_nUserData = pSlot->GetItemId();
            CGuiExtent cExtent = pButton->m_cExtent;
            if (cExtent.m_nHeight < pProto->m_cExtent.m_nHeight)
            {
                cExtent.m_nHeight = pProto->m_cExtent.m_nHeight;
            }
            pButton->SetExtent(cExtent);
            lControls.Add(pButton);
            pSlot = m_pPlayerInventory->GetNext();
            if (m_lMarkedItems.IndexOf(pSlot->m_nItemId) >= 0)
            {
                pButton->m_cText.m_cParams.m_bPulsing = TRUE;
            }
        }
    }
    STR_RES strRes;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CExoArrayList<int> lGemShown;
    CGemRepository* pGemRepository = g_pAppBase->m_pGemRepository;
    lGemShown.SetSize(pGemRepository->m_lGems.GetSize());
    for (int nGemId = 0; nGemId < lGemShown.num; nGemId++)
    {
        lGemShown[nGemId] = 0;
    }
    for (int nGem = pPlayer->m_lGemRepository.GetSize() - 1; nGem >= 0; nGem--)
    {
        int nGemId = pPlayer->m_lGemRepository[nGem]->m_nGemId;
        EXOASSERT(nGemId >= 0 && nGemId < lGemShown.num);
        if (lGemShown[nGemId] == 0)
        {
            lGemShown[nGemId] = 1;
            int nCount = g_pAppBase->GetCampaign()->GetPlayerCreature()->CountGemsOfType(nGemId);
            int nItemId = pPlayer->m_lGemRepository[nGem]->m_nItemId;
            CGuiIconTextButton* pButton = CreatePlayerInvGemListControl(nItemId);
            pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnInvItemSelect);
            pButton->SetUserData(pPlayer->m_lGemRepository[nGem]->m_nItemId);
            CGuiExtent cExtent = pButton->m_cExtent;
            if (cExtent.m_nHeight < pProto->m_cExtent.m_nHeight)
            {
                cExtent.m_nHeight = pProto->m_cExtent.m_nHeight;
            }
            pButton->SetExtent(cExtent);
            lControls.Add(pButton);
            nItemId = pPlayer->m_lGemRepository[nGem]->m_nItemId;
            if (m_lMarkedItems.IndexOf(nItemId) >= 0)
            {
                pButton->m_cText.m_cParams.m_bPulsing = TRUE;
            }
        }
    }

    m_lbPlayerInventory.AddControls(lControls, TRUE, FALSE, TRUE, TRUE);
    if (nSelected == 0)
    {
        m_lbPlayerInventory.SetSelectedControl(nSelected, FALSE);
    }
    else if (nSelected >= lControls.num && lControls.num > 0)
    {
        m_lbPlayerInventory.SetSelectedControl(lControls.num - 1, FALSE);
    }
    else if (nSelected == -1)
    {
        m_lbPlayerInventory.SetSelectedControl(0, FALSE);
    }
    else
    {
        m_lbPlayerInventory.SetSelectedControl(nSelected, FALSE);
    }
}

// PC 0x00583490
void CPanelStore::SetGold()
{
    m_lblPlayerSilver.m_cText.m_cParams.SetText(CExoString((int)g_pAppBase->GetCampaign()->GetPlayerCreature()->GetMoney()));
}

// PC 0x00583510
void CPanelStore::SetItemDescription(STRREF nStrRef)
{
    CGuiListBox* pList = &m_lbDesc;
    pList->ClearItems();
    CGuiLabel* pProto = (CGuiLabel*)m_lbDesc.m_pProtoItem;
    CGuiExtent cExtent = pProto->m_cExtent;
    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->Initialize(cExtent, pProto);
    pLabel->m_cText.m_cParams.SetStrRef(nStrRef);
    if (nStrRef == -1)
    {
        pLabel->m_cText.m_cParams.SetText("");
    }
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    pList->AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
    if (cExtent.m_nHeight > m_lbDesc.m_cExtent.m_nHeight)
    {
        pList->m_bItemsOversized = TRUE;
    }
    else
    {
        pList->m_bItemsOversized = FALSE;
    }
}

// PC 0x00584440
CGuiIconTextButton* CPanelStore::CreateStoreListControl(CInventorySlot* pSlot)
{
    C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
    CExoString sIcon;
    int nCategory;
    pItems->GetINTEntry(pSlot->GetItemId(), ITEMS_COLUMN_CATEGORY, &nCategory);
    pItems->GetCExoStringEntry(pSlot->GetItemId(), ITEMS_COLUMN_ICON, &sIcon);
    int nNameStrRef;
    pItems->GetINTEntry(pSlot->GetItemId(), ITEMS_COLUMN_NAME, &nNameStrRef);
    CExoString sIconHilite(sIcon);
    CGuiLabelHilight* pProto = (CGuiLabelHilight*)m_lbStoreItems.m_pProtoItem;
    CGuiIconTextButton* pButton = new CGuiIconTextButton();
    pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, pProto->m_cExtent.m_nWidth, 25, FALSE);
    pButton->m_bFixedIconSize = TRUE;
    pButton->m_cText.m_cParams.SetStrRef(nNameStrRef);
    CGuiExtent cExtent = pButton->m_cExtent;
    cExtent.m_nHeight = pButton->m_cText.GetIdealHeight(-1);
    pButton->SetExtent(cExtent);
    pButton->m_nUserData = pSlot->GetItemId();
    pButton->InitializeIcon(sIcon, sIconHilite, FALSE);
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnStoreItemSelect);
    return pButton;
}

// PC 0x00584630
CGuiIconTextButton* CPanelStore::CreatePlayerInvListControl(CInventorySlot* pSlot)
{
    C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
    CExoString sIcon;
    int nCategory;
    pItems->GetINTEntry(pSlot->GetItemId(), ITEMS_COLUMN_CATEGORY, &nCategory);
    pItems->GetCExoStringEntry(pSlot->GetItemId(), ITEMS_COLUMN_ICON, &sIcon);
    int nNameStrRef;
    pItems->GetINTEntry(pSlot->GetItemId(), ITEMS_COLUMN_NAME, &nNameStrRef);
    CExoString sIconHilite(sIcon);
    CGuiLabelHilight* pProto = (CGuiLabelHilight*)m_lbPlayerInventory.m_pProtoItem;
    CGuiIconTextButton* pButton = new CGuiIconTextButton();
    pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, pProto->m_cExtent.m_nWidth, 25, FALSE);
    pButton->m_bFixedIconSize = TRUE;
    pButton->m_cText.m_cParams.SetStrRef(nNameStrRef);
    CGuiExtent cExtent = pButton->m_cExtent;
    cExtent.m_nHeight = pButton->m_cText.GetIdealHeight(-1);
    pButton->SetExtent(cExtent);
    pButton->m_nUserData = pSlot->GetItemId();
    pButton->InitializeIcon(sIcon, sIconHilite, FALSE);
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnInvItemSelect);
    return pButton;
}

// PC 0x00584820
CGuiIconTextButton* CPanelStore::CreatePlayerInvGemListControl(unsigned short nItemId)
{
    C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
    CExoString sIcon;
    int nCategory;
    pItems->GetINTEntry(nItemId, ITEMS_COLUMN_CATEGORY, &nCategory);
    pItems->GetCExoStringEntry(nItemId, ITEMS_COLUMN_ICON, &sIcon);
    int nNameStrRef;
    pItems->GetINTEntry(nItemId, ITEMS_COLUMN_NAME, &nNameStrRef);
    CExoString sIconHilite(sIcon);
    CGuiLabelHilight* pProto = (CGuiLabelHilight*)m_lbPlayerInventory.m_pProtoItem;
    CGuiIconTextButton* pButton = new CGuiIconTextButton();
    pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, pProto->m_cExtent.m_nWidth, 25, FALSE);
    pButton->m_bFixedIconSize = TRUE;
    pButton->m_cText.m_cParams.SetStrRef(nNameStrRef);
    CGuiExtent cExtent = pButton->m_cExtent;
    cExtent.m_nHeight = pButton->m_cText.GetIdealHeight(-1);
    pButton->SetExtent(cExtent);
    pButton->m_nUserData = nItemId;
    pButton->InitializeIcon(sIcon, sIconHilite, FALSE);
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnInvItemSelect);
    return pButton;
}

// PC 0x005849F0
void CPanelStore::SetStoreItems()
{
    CExoString sIcon;
    int nIndex = 0;
    CExoString sName;
    CExoArrayList<CGuiControl*> lControls;
    ClearItemInfo();
    int nSelected = m_lbStoreItems.m_nSelectedItem;
    m_lbStoreItems.ClearItems();
    CGuiControl* pProto = m_lbStoreItems.m_pProtoItem;

    CInventorySlot* pSlot = m_pStoreInventory->GetFirst();
    if (!m_pStoreInventory->GetItemActive(0))
    {
        pSlot = m_pStoreInventory->GetNext();
        nIndex = 1;
    }
    while (pSlot != NULL)
    {
        if (!m_pStoreInventory->GetItemActive(nIndex))
        {
            pSlot = m_pStoreInventory->GetNext();
        }
        else
        {
            CGuiIconTextButton* pButton = CreateStoreListControl(pSlot);
            pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStore::OnStoreItemSelect);
            pButton->m_nUserData = pSlot->m_nItemId;
            CGuiExtent cExtent = pButton->m_cExtent;
            if (cExtent.m_nHeight < pProto->m_cExtent.m_nHeight)
            {
                cExtent.m_nHeight = pProto->m_cExtent.m_nHeight;
            }
            pButton->SetExtent(cExtent);
            lControls.Add(pButton);
            pSlot = m_pStoreInventory->GetNext();
        }
        nIndex++;
    }

    m_lbStoreItems.AddControls(lControls, TRUE, FALSE, TRUE, TRUE);
    if (nSelected == 0)
    {
        m_lbStoreItems.SetSelectedControl(nSelected, FALSE);
    }
    else if (nSelected >= lControls.num && lControls.num > 0)
    {
        m_lbStoreItems.SetSelectedControl(lControls.num - 1, FALSE);
    }
    else if (nSelected == -1)
    {
        m_lbStoreItems.SetSelectedControl(0, FALSE);
    }
    else
    {
        m_lbStoreItems.SetSelectedControl(nSelected, FALSE);
    }
}

// PC 0x00583670
void CPanelStore::OnNoMoneyConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}

// PC 0x00583690
void CPanelStore::OnRStick(CGuiControl* pControl, long nParam)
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

// PC 0x00583C30
void CPanelStore::OnStoreItemSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CExoString sText;
        int nItemId = m_lbStoreItems.GetSelectedControl()->GetUserData();
        int nIndex = 0;
        m_pStoreInventory->FindItem(nItemId, &nIndex);
        SetItemDescription(m_pStoreInventory->GetSlot(nIndex)->GetDescStrRef());
        int nCost = 0;
        m_pStoreInventory->GetSlot(nIndex)->GetCost(&nCost);
        if (m_pStore != NULL)
        {
            nCost = (int)(nCost * m_pStore->GetMarkUp());
        }
        m_lblItemCost.m_cText.m_cParams.SetText(CExoString(nCost));

        const CInventorySlot* pSlot = m_pStoreInventory->GetSlot(nIndex);
        unsigned char nSlotCount = pSlot->m_nCount;
        if (nSlotCount == ITEM_COUNT_ALL)
        {
            char sInfinity[8];
            sInfinity[7] = 0;
            WCHAR wsInfinity[4];
            wsInfinity[0] = 0x221E;
            wsInfinity[1] = wsInfinity[2] = wsInfinity[3] = 0;
            sInfinity[WideCharToMultiByte(CP_UTF8, 0, wsInfinity, -1, sInfinity, 8, NULL, NULL)] = 0;
            CExoString sInfinityText(sInfinity);
            m_lblItemAvail.m_cText.m_cParams.SetText(sInfinityText);
        }
        else
        {
            m_lblItemAvail.m_cText.m_cParams.SetText(CExoString(m_pStoreInventory->GetSlot(nIndex)->m_nCount));
        }

        int nPlayerIndex = 0;
        int nSlotItemId = m_pStoreInventory->GetSlot(nIndex)->GetItemId();
        if (m_pPlayerInventory->FindItem(nSlotItemId, &nPlayerIndex))
        {
            m_lblItemInInv.m_cText.m_cParams.SetText(CExoString(m_pPlayerInventory->GetSlot(nPlayerIndex)->m_nCount));
        }
        else
        {
            CExoArrayList<CGem*> lGems = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_lGemRepository;
            int nCount = 0;
            for (int nGem = 0; nGem < lGems.num; nGem++)
            {
                if (lGems[nGem]->m_nItemId == nItemId)
                {
                    nCount++;
                }
            }
            CExoString sCount(nCount);
            m_lblItemInInv.m_cText.m_cParams.SetText(sCount);
        }
    }
}

// PC 0x00585410
void CPanelStore::OnSelectStoreButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        int nCost = 0;
        if (m_lbStoreItems.GetSelectedControl() != NULL)
        {
            int nItemId = m_lbStoreItems.GetSelectedControl()->m_nUserData;
            int nIndex = 0;
            m_pStoreInventory->FindItem(nItemId, &nIndex);
            BOOL bCost = m_pStore->GetBuyCost(nIndex, &nCost);
            int nMoney = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetMoney();
            if (bCost && nCost <= nMoney)
            {
                int nMaxPrice;
                if (m_pChapterPrices != NULL)
                {
                    m_pChapterPrices->GetINTEntry(g_pAppBase->GetCampaign()->GetChapter(), "MaxPrice", &nMaxPrice);
                }
                else
                {
                    nMaxPrice = 0;
                }
                m_nSelectedItem = nIndex;
                if (nCost > nMaxPrice)
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                    CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                    g_pAppBase->GetTlkTable()->SetCustomToken(0, g_pAppBase->GetTlkTable()->GetSimpleString(m_pStoreInventory->GetSlot(nIndex)->GetNameStrRef(), TRUE, 0));
                    pConfirm->SetTextLabel(STRREF_CONFIRM_BUY);
                    pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnPurchaseConfirmation);
                    pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnPurchaseConfirmation);
                }
                else
                {
                    PurchaseItem();
                }
            }
            else
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pConfirm->SetTextLabel(STRREF_NOT_ENOUGH_SILVER);
                pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnNoMoneyConfirmation);
                pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnNoMoneyConfirmation);
                pConfirm->HideCancelButton(TRUE);
            }
        }
    }
}

// PC 0x005836F0
void CPanelStore::ClearItemInfo()
{
    SetItemDescription(-1);
    m_lblItemCost.m_cText.m_cParams.SetText("");
    m_lblItemInInv.m_cText.m_cParams.SetText("");
    m_lblItemAvail.m_cText.m_cParams.SetText("");
}

// PC 0x00585160
void CPanelStore::PurchaseItem()
{
    if (m_nSelectedItem != -1)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        unsigned short nItemId = m_pStoreInventory->GetSlot(m_nSelectedItem)->m_nItemId;
        int nCost;
        m_pStore->GetBuyCost(m_nSelectedItem, &nCost);
        if (m_pStoreInventory->GetSlot(m_nSelectedItem)->m_nCount != ITEM_COUNT_ALL)
        {
            m_pStoreInventory->RemoveItem(nItemId, 1);
        }
        pPlayer->SetMoney(pPlayer->GetMoney() - nCost, TRUE);
        pPlayer->AcquireItem(nItemId, 1, TRUE);
        SetPlayerInventoryItems();
        SetStoreItems();
        SetGold();
        m_nSelectedItem = -1;
        m_lMarkedItems.Add(nItemId);
    }
}

// PC 0x00585690
void CPanelStore::OnSelectInvButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (m_lbPlayerInventory.GetSelectedControl() != NULL)
        {
            int nItemId = m_lbPlayerInventory.GetSelectedControl()->GetUserData();
            int nCost = 0;
            CExoString sName;
            int nIndex;
            int nNameStrRef = -1;
            if (m_pPlayerInventory->FindItem(nItemId, &nIndex))
            {
                m_pPlayerInventory->GetSlot(nIndex)->GetCost(&nCost);
                nNameStrRef = m_pPlayerInventory->GetSlot(nIndex)->GetNameStrRef();
            }
            else
            {
                int nGemId = pPlayer->GetGemIdFromItemId(nItemId);
                if (nGemId >= 0)
                {
                    CGem* pGem = pPlayer->GetGemFromRepository(nGemId);
                    nCost = pGem->m_nPrice;
                    nNameStrRef = pGem->m_nNameStrRef;
                }
            }
            nCost = (int)(nCost * m_pStore->GetMarkDown());
            m_nSellPrice = nCost;
            int nMaxPrice;
            if (m_pChapterPrices != NULL)
            {
                m_pChapterPrices->GetINTEntry(g_pAppBase->GetCampaign()->GetChapter(), "MaxPrice", &nMaxPrice);
            }
            else
            {
                nMaxPrice = 0;
            }
            m_nSelectedItem = nItemId;
            if (nCost > nMaxPrice)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                if (nNameStrRef != -1)
                {
                    g_pAppBase->GetTlkTable()->SetCustomToken(0, g_pAppBase->GetTlkTable()->GetSimpleString(nNameStrRef, TRUE, 0));
                }
                else
                {
                    g_pAppBase->GetTlkTable()->SetCustomToken(0, "");
                }
                pConfirm->SetTextLabel(STRREF_CONFIRM_SELL);
                pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnSellConfirmation);
                pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnSellConfirmation);
            }
            else
            {
                SellItem();
            }
        }
    }
}

// PC 0x005837D0
void CPanelStore::OnPageUp(CGuiControl* pControl, long nParam)
{
    if (pControl != &m_lbPlayerInventory && pControl != &m_lbStoreItems)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    }
}

// PC 0x00584000
void CPanelStore::OnInvItemSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CExoString sText;
        int nItemId = m_lbPlayerInventory.GetSelectedControl()->m_nUserData;
        int nCost = 0;
        int nIndex;
        if (m_pPlayerInventory->FindItem(nItemId, &nIndex))
        {
            SetItemDescription(m_pPlayerInventory->GetSlot(nIndex)->GetDescStrRef());
            m_pPlayerInventory->GetSlot(nIndex)->GetCost(&nCost);
        }
        else
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            int nGemId = pPlayer->GetGemIdFromItemId(nItemId);
            if (nGemId >= 0)
            {
                CGemRepository* pGemRepository = g_pAppBase->m_pGemRepository;
                CGem cGem;
                pGemRepository->GetGemByIndex(nGemId, &cGem);
                SetItemDescription(cGem.m_nDescStrRef);
                nCost = cGem.m_nPrice;
            }
        }
        nCost = (int)(nCost * m_pStore->GetMarkDown());
        m_lblItemCost.m_cText.m_cParams.SetText(CExoString(nCost));

        if (m_pPlayerInventory->FindItem(nItemId, &nIndex))
        {
            const CInventorySlot* pSlot = m_pPlayerInventory->GetSlot(nIndex);
            unsigned char nSlotCount = pSlot->m_nCount;
            if (nSlotCount == ITEM_COUNT_ALL)
            {
                char sInfinity[8];
                sInfinity[7] = 0;
                WCHAR wsInfinity[4];
                wsInfinity[0] = 0x221E;
                wsInfinity[1] = wsInfinity[2] = wsInfinity[3] = 0;
                sInfinity[WideCharToMultiByte(CP_UTF8, 0, wsInfinity, -1, sInfinity, 8, NULL, NULL)] = 0;
                CExoString sInfinityText(sInfinity);
                m_lblItemAvail.m_cText.m_cParams.SetText(sInfinityText);
            }
            else
            {
                m_lblItemAvail.m_cText.m_cParams.SetText(CExoString(m_pPlayerInventory->GetSlot(nIndex)->m_nCount));
            }
        }
        else
        {
            CExoArrayList<CGem*> lGems = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_lGemRepository;
            int nCount = 0;
            for (int nGem = 0; nGem < lGems.num; nGem++)
            {
                if (lGems[nGem]->m_nItemId == nItemId)
                {
                    nCount++;
                }
            }
            m_lblItemAvail.m_cText.m_cParams.SetText(nCount);
        }

        int nStoreIndex = 0;
        if (m_pStoreInventory->FindItem(nItemId, &nStoreIndex))
        {
            if (m_pStoreInventory->GetSlot(nStoreIndex)->m_nCount == ITEM_COUNT_ALL)
            {
                m_lblItemInInv.m_cText.m_cParams.SetStrRef(STRREF_UNLIMITED);
            }
            else
            {
                m_lblItemInInv.m_cText.m_cParams.SetText(CExoString(m_pStoreInventory->GetSlot(nStoreIndex)->m_nCount));
            }
        }
        else
        {
            m_lblItemInInv.m_cText.m_cParams.SetText(CExoString(0));
        }
    }
}

// PC 0x00583810
void CPanelStore::OnPageDown(CGuiControl* pControl, long nParam)
{
    if (pControl != &m_lbPlayerInventory && pControl != &m_lbStoreItems)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
    }
}

// PC 0x00585910
void CPanelStore::SetMode(eStoreMode eMode, float fDelay)
{
    float fInvAlpha = m_lbPlayerInventory.m_cBorder.m_cParams.m_fHilightAlpha;
    float fInvTarget = 0.0f;
    float fStoreAlpha = m_lbStoreItems.m_cBorder.m_cParams.m_fHilightAlpha;
    float fStoreTarget = 0.0f;
    switch (eMode)
    {
        case STORE_MODE_SELL:
        {
            fInvTarget = 1.0f;
            SetActiveControl(&m_btnPurchase, FALSE);
            m_btnInv.m_cText.m_cParams.SetStrRef(STRREF_BUY);
            m_btnPurchase.m_cText.m_cParams.SetStrRef(STRREF_SELL);
            m_btnPurchase.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnSelectInvButton);
            m_btnPurchase.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnSelectInvButton);
            m_lblLabelItemInInv.m_cText.m_cParams.SetStrRef(STRREF_STORE_STOCK);
            m_lblLabelItemCost.m_cText.m_cParams.SetStrRef(STRREF_SELL_PRICE);
            m_btnD.m_cText.m_cParams.SetStrRef(STRREF_BACK);
            m_lblItemCost.m_cText.m_cParams.SetText("");
            m_lblItemInInv.m_cText.m_cParams.SetText("");
            m_lblItemAvail.m_cText.m_cParams.SetText("");
            SetItemDescription(-1);
            m_lbPlayerInventory.SetSelectedControl(0, FALSE);
            CGuiControl* pSelected = m_lbPlayerInventory.GetSelectedControl();
            if (pSelected != NULL)
            {
                pSelected->HandleInputEvent(GUIEVENT_ACTIVE_ON, 1);
            }
            CResRef cBackground;
            cBackground = "ui_storebk";
            SetBackground(cBackground);
        }
        break;
        case STORE_MODE_BUY:
        {
            fStoreTarget = 1.0f;
            SetActiveControl(&m_btnPurchase, FALSE);
            m_btnInv.m_cText.m_cParams.SetStrRef(STRREF_SELL);
            m_btnPurchase.m_cText.m_cParams.SetStrRef(STRREF_PURCHASE);
            m_btnPurchase.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStore::OnSelectStoreButton);
            m_btnPurchase.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStore::OnSelectStoreButton);
            m_lblLabelItemInInv.m_cText.m_cParams.SetStrRef(STRREF_IN_INVENTORY);
            m_lblLabelItemCost.m_cText.m_cParams.SetStrRef(STRREF_BUY_PRICE);
            m_btnD.m_cText.m_cParams.SetStrRef(STRREF_BACK);
            m_lblItemCost.m_cText.m_cParams.SetText("");
            m_lblItemInInv.m_cText.m_cParams.SetText("");
            m_lblItemAvail.m_cText.m_cParams.SetText("");
            SetItemDescription(-1);
            m_lbStoreItems.SetSelectedControl(0, FALSE);
            CGuiControl* pSelected = m_lbStoreItems.GetSelectedControl();
            if (pSelected != NULL)
            {
                pSelected->HandleInputEvent(GUIEVENT_ACTIVE_ON, 1);
            }
            CResRef cBackground;
            cBackground = "ui_stobackpk";
            SetBackground(cBackground);
        }
        break;
    }
    m_lbPlayerInventory.AddEventFade(fInvAlpha, fInvTarget, 0.05f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblPlayerInv.AddEventFade(fInvAlpha, fInvTarget, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lbStoreItems.AddEventFade(fStoreAlpha, fStoreTarget, 0.05f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblStoreInv.AddEventFade(fStoreAlpha, fStoreTarget, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lbDesc.AddEventFade(m_lbDesc.m_cBorder.m_cParams.m_fHilightAlpha, 0.0f, 0.1f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    float fHalfDelay = fDelay * 0.5f;
    m_lbDesc.AddEventFade(0.0f, 1.0f, 0.1f, fHalfDelay + fHalfDelay, fDelay, GUI_EVENT_TYPE_APPEND);
}

// PC 0x005852A0
void CPanelStore::OnPurchaseConfirmation(CGuiControl* pControl, long nParam)
{
    PurchaseItem();
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
}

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

// PC 0x005852C0
void CPanelStore::SellItem()
{
    if (m_nSelectedItem != -1)
    {
        m_pStoreInventory->AddItem(m_nSelectedItem, 1, FALSE);
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        pPlayer->SetMoney(pPlayer->GetMoney() + m_nSellPrice, FALSE);
        int nIndex;
        if (m_pPlayerInventory->FindItem(m_nSelectedItem, &nIndex))
        {
            m_pPlayerInventory->RemoveItem(m_nSelectedItem, 1);
        }
        else
        {
            int nGemId = pPlayer->GetGemIdFromItemId(m_nSelectedItem);
            if (nGemId >= 0)
            {
                int nGem = pPlayer->GetIndexOfFirstGemFromRepository(nGemId);
                EXOASSERT(nGem >= 0);
                delete pPlayer->RemoveGemFromRepository(nGem);
            }
        }
        SetStoreItems();
        SetPlayerInventoryItems();
        SetGold();
        m_nSelectedItem = -1;
        m_nSellPrice = 0;
        int nMarked = m_lMarkedItems.IndexOf(m_nSelectedItem);
        if (nMarked >= 0)
        {
            m_lMarkedItems.DelIndex(nMarked);
        }
    }
}

// PC 0x00585D90
void CPanelStore::OnY(CGuiControl* pControl, long nParam)
{
    m_eMode = (eStoreMode)(m_eMode == STORE_MODE_SELL);
    SetMode(m_eMode, 0.25f);
}

// PC 0x00585DC0
void CPanelStore::OnB(CGuiControl* pControl, long nParam)
{
    if (m_eMode == STORE_MODE_SELL)
    {
        m_eMode = STORE_MODE_BUY;
        SetMode(STORE_MODE_BUY, 0.25f);
    }
    else if (nParam > 0)
    {
        m_pStore->CloseStore();
    }
}

// PC 0x005853F0
void CPanelStore::OnSellConfirmation(CGuiControl* pControl, long nParam)
{
    SellItem();
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
}

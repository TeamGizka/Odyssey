#include "exobase.h"

#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "nwsobject.h"
#include "nwsitem.h"
#include "swparty.h"
#include "nwccreature.h"
#include "swguiingame.h"
#include "swguiingameequip.h"

// Dead code: not in the PC executable
void CSWGuiQuestItem::Draw(float fElapsed)
{
    CSWGuiPanel::Draw(fElapsed);
}

// Dead code: not in the PC executable
void CSWGuiQuestItem::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            SetToBeRemoved(FALSE);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        }
    }

    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

// Dead code: not in the PC executable
void CSWGuiQuestItem::OnControlEntered(CSWGuiControl* pControl)
{
    if (pControl != NULL && pControl->m_bSelected)
    {
        m_pSelectedItemControl = pControl;

        CSWSItem* pItem = g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(
            static_cast<CSWGuiInGameItemEntry*>(pControl)->m_oidItem);
        if (pItem != NULL)
        {
            m_lblDescription.m_cText.m_cParams.SetText(pItem->GetPropertyDescription());
        }
        else
        {
            CExoString sDescription("Error: Invalid item");
            m_lblDescription.m_cText.m_cParams.SetText(sDescription);
        }
    }

    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (m_lblDescription.m_cText.m_cParams.m_sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);

    CSWGuiControl* pLabel = &m_lblDescription;
    m_lbxDescription.AddControls(&pLabel, 1, FALSE, FALSE, FALSE);
    m_lbxDescription.SetSelectedControl(&m_lblDescription, FALSE);
}

// Dead code: not in the PC executable
CSWGuiQuestItem::CSWGuiQuestItem(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_pSelectedItemControl = NULL;

#ifdef _XBOX
    StartLoadFromLayout("QuestItem");
#else
    {
        CResRef cLayout("QuestItem");
        StartLoadFromLayout(cLayout);
    }
#endif
    CSWGuiListBox* pItems = &m_lbxItems;
    InitControl(*pItems, "LB_ITEMS", TRUE);
#ifdef _XBOX
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lbxDescription, "LB_ITEM_DESCRIPTION", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
#else
    InitControl(m_lbxDescription, "LB_ITEM_DESCRIPTION", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    CSWGuiButton* pBack = &m_btnBack;
    InitControl(*pBack, "BTN_BACK", TRUE);
#endif

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);

    StopLoadFromLayout();
    pItems->m_bShowScrollBar = 1;
    m_lblDescription.m_cText.m_cParams.SetText("");

#ifndef _XBOX
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
#endif

    SetActiveControl(pItems, FALSE);
}

// Dead code: not in the PC executable
CSWGuiQuestItem::~CSWGuiQuestItem()
{
    m_lbxItems.ClearItems();
    m_lbxDescription.ClearItems();

    while (m_lstItemEntries.m_pcExoLinkedListInternal->m_pHead != 0)
    {
        delete m_lstItemEntries.RemoveHead();
    }
}

// Dead code: not in the PC executable
void CSWGuiQuestItem::OnPanelAdded()
{
    PopulateItemListBox();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}

// Dead code: not in the PC executable
void CSWGuiQuestItem::PopulateItemListBox()
{
    CSWParty* pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
    CSWCCreature* pPlayerCharacter = pParty->GetPlayerCharacter();
    CSWSCreature* pServerCreature = pPlayerCharacter->GetServerCreature();
    CItemRepository* pRepository = pServerCreature->GetItemRepository(TRUE);

    CExoArrayList<CSWGuiControl*> aControls;
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbxItems.m_pProtoItem;
    int nWidth = m_lbxItems.m_cItemExtent.m_nWidth - 2 * m_lbxItems.m_nPadding;

    unsigned long i;
    for (i = 0; i < (unsigned long)pRepository->m_lstItems.num; i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && pItem->m_bPlotObject)
        {
            CSWGuiInGameItemEntry* pItemEntry = new CSWGuiInGameItemEntry;
            if (pItemEntry != NULL)
            {
#ifndef _XBOX
                pItemEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                                       pProto->m_cHilite, nWidth, FALSE);
#else
                pItemEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                                       pProto->m_cHilite, nWidth, FALSE,
                                       CGuiInGame::COLOR_BLUE, CGuiInGame::COLOR_YELLOW);
#endif
                pItemEntry->AddEvent(
                    GUIEVENT_MOUSE_ENTER, this,
                    (PFNGUIEVENT)&CSWGuiQuestItem::OnControlEntered);
                pItemEntry->SetItem(pItem->GetId(), FALSE, FALSE);
                m_lstItemEntries.AddTail(pItemEntry);
                aControls.Add(pItemEntry);
            }
        }
    }

    m_lbxItems.AddControls(aControls, FALSE, TRUE, FALSE);
    if (m_pSelectedItemControl != NULL)
    {
        m_pSelectedItemControl->SetActive(FALSE);
    }

    if (aControls.num > 0)
    {
        m_lbxItems.SetSelectedControl(0, FALSE);
    }
    else
    {
        m_lbxItems.SetSelectedControl(-1, FALSE);
        m_lblDescription.m_cText.m_cParams.SetText("");
        OnControlEntered(NULL);
    }
}

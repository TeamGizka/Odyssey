#include "exobase.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "clientexoappinternal.h"
#include "swguiquickorcustompanel.h"
#include "swguimainchargen.h"
#ifdef _XBOX
#include "guiingame.h"
#endif

static inline void TraceQuickOrCustomInput();
static inline void TraceQuickOrCustomPanel();
#define SWGUIQUICKORCUSTOMPANEL_TRACE() TraceQuickOrCustomInput()
// PC 0x006F07D0  Xbox 0x001288F0
void CSWGuiQuickOrCustomPanel::HandleCancelButton()
{
    if (m_pMainCharGen != NULL)
    {
        m_pMainCharGen->RemoveSubPanels();
    }
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
}
// PC 0x006F0800  Xbox 0x00128920
void CSWGuiQuickOrCustomPanel::OnSelectQuickCharacterButton(
    CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_pMainCharGen != NULL)
        {
            m_pMainCharGen->SetVisiblePanel(2);
        }
    }
}
// PC 0x006F0830  Xbox 0x00128950
void CSWGuiQuickOrCustomPanel::OnSelectCustomCharacterButton(
    CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_pMainCharGen != NULL)
        {
            m_pMainCharGen->SetVisiblePanel(3);
        }
    }
}
// PC 0x006F0860  Xbox 0x00128980
void CSWGuiQuickOrCustomPanel::SetDescription(unsigned long nStrRef)
{
    STR_RES strRes;
    CSWGuiControl* pLabel;
    CSWGuiListBox* pList;
    int nLength;
    CSWGuiText* pText;

    g_pTlkTable->Fetch(nStrRef, strRes);
    m_cDescription.m_cText.m_cParams.SetText(strRes.m_sString);
    pList = &m_cDescriptionList;
    pList->ClearItems();
    CSWGuiExtent extent = m_cDescription.m_cExtent;
    nLength = strRes.m_sString.GetLength();
    pText = &m_cDescription.m_cText;
    if (nLength > 0)
    {
        extent.m_nHeight = pText->GetIdealHeight();
    }
    else
    {
        extent.m_nHeight = pText->GetFontHeight();
    }
    m_cDescription.SetExtent(extent);
    pLabel = &m_cDescription;
    pList->AddControls(&pLabel, 1, FALSE, FALSE, FALSE);
    pList->SetSelectedControl(&m_cDescription, FALSE);
    m_cRightAnalog.SetShown(pList->m_nContentHeight + pList->m_nPadding >
                                pList->m_cItemExtent.m_nHeight &&
                            pList->m_lItems.num > 0 &&
                            !pList->m_bHideScrollIcon);
}
// PC 0x006F09F0  Xbox 0x00128BF0
CSWGuiQuickOrCustomPanel::CSWGuiQuickOrCustomPanel(CSWGuiManager* pManager,
                                                   CSWCCreature* pCreature)
    : CSWGuiPanel(pManager)
{
    m_pCreature = pCreature;
    StartLoadFromLayout("QORCPNL");
    InitControl(m_cQuickButton, "QUICK_CHAR_BTN", TRUE);
    InitControl(m_cCustomButton, "CUST_CHAR_BTN", TRUE);
    InitControl(m_cDescriptionList, "LB_DESC", TRUE);
    m_cDescriptionList.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_cDecoration, "LBL_DECORATION", TRUE);
    InitControl(m_cRightAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_cBackground, "LBL_RBG", TRUE);
#ifndef _XBOX
    InitControl(m_cBackButton, "BTN_BACK", TRUE);
#endif
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_cDescriptionList.m_pProtoItem;
    m_cDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_cQuickButton.AddEvent(
        GUIEVENT_MOUSE_ENTER, this,
        (PFNGUIEVENT)&CSWGuiQuickOrCustomPanel::OnEnterQuickCharacterButton);
    m_cCustomButton.AddEvent(
        GUIEVENT_MOUSE_ENTER, this,
        (PFNGUIEVENT)&CSWGuiQuickOrCustomPanel::OnEnterCustomCharacterButton);
    m_cQuickButton.AddEvent(
        GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiQuickOrCustomPanel::OnSelectQuickCharacterButton);
    m_cCustomButton.AddEvent(
        GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiQuickOrCustomPanel::OnSelectCustomCharacterButton);
    m_cQuickButton.AddEvent(
        GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiQuickOrCustomPanel::OnSelectQuickCharacterButton);
    m_cCustomButton.AddEvent(
        GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiQuickOrCustomPanel::OnSelectCustomCharacterButton);
#ifdef _XBOX
    m_cQuickButton.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cQuickButton.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
#endif
    m_cQuickButton.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
#ifdef _XBOX
    m_cCustomButton.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cCustomButton.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
#endif
    m_cCustomButton.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
#ifndef _XBOX
    CSWGuiButton* pBack = &m_cBackButton;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this,
                    (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
#endif
    SetActiveControl(&m_cQuickButton, FALSE);
    m_bCenterHorizontal = 1;
    m_bCenterVertical = 1;
}
// PC 0x006F0E10  Xbox 0x00128B20
void CSWGuiQuickOrCustomPanel::HandleInputEvent(int nEvent, int nState)
{
    SWGUIQUICKORCUSTOMPANEL_TRACE();
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            HandleCancelButton();
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
        {
            CSWGuiControl* pList = &m_cDescriptionList;
            pList->HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
        }
        break;
        case GUIEVENT_RIGHT_STICK_UP:
        {
            CSWGuiControl* pList = &m_cDescriptionList;
            pList->HandleInputEvent(GUIEVENT_DPAD_UP, 1);
        }
        break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

static inline void TraceQuickOrCustomInput()
{
    TraceQuickOrCustomPanel();
}

static inline void TraceQuickOrCustomPanel()
{
}

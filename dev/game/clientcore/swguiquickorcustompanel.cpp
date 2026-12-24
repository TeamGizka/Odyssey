#include "exobase.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "clientexoappinternal.h"
#include "swguiquickorcustompanel.h"
#include "swguimainchargen.h"
#ifdef _XBOX
#include "guiingame.h"
#endif
#include "reswok.h"

// PC 0x00761970 GOG 0x00761790 Xbox 0x0013C1F0
void CSWGuiQuickOrCustomPanel::HandleCancelButton()
{
    if (m_pMainCharGen != NULL)
    {
        m_pMainCharGen->RemoveSubPanels();
    }
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
}
// PC 0x007619A0 GOG 0x007617C0 Xbox 0x0013C220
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
// PC 0x007619D0 GOG 0x007617F0 Xbox 0x0013C250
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
// PC 0x00761A00 GOG 0x00761D40 Xbox 0x0013C400
void CSWGuiQuickOrCustomPanel::HandleInputEvent(int nEvent, int nState)
{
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
// PC 0x00761AD0 GOG 0x00761820 Xbox 0x0013C280
void CSWGuiQuickOrCustomPanel::SetDescription(unsigned long nStrRef)
{
    STR_RES strRes;
    CSWGuiControl* pLabel;
    CSWGuiListBox* pList;

    g_pTlkTable->Fetch(nStrRef, strRes);
    m_cDescription.m_cText.m_cParams.SetText(strRes.m_sString);
    pList = &m_cDescriptionList;
    pList->ClearItems();
    CSWGuiExtent extent = m_cDescription.m_cExtent;
    if (strRes.m_sString.GetLength() > 0)
    {
        extent.m_nHeight = m_cDescription.m_cText.GetIdealHeight();
    }
    else
    {
        extent.m_nHeight = m_cDescription.m_cText.GetFontHeight();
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
// PC 0x00761C70 GOG 0x007619C0 Xbox 0x0013C4D0
CSWGuiQuickOrCustomPanel::CSWGuiQuickOrCustomPanel(CSWGuiManager* pManager,
                                                   CSWCCreature* pCreature)
    : CSWGuiPanel(pManager)
{
    m_pCreature = pCreature;
#ifdef _XBOX
    StartLoadFromLayout("QORCPNL_x", FALSE, TRUE);
#else
    StartLoadFromLayout("QORCPNL_p", FALSE, TRUE);
#endif
    InitControl(m_cQuickButton, "QUICK_CHAR_BTN", TRUE);
    InitControl(m_cCustomButton, "CUST_CHAR_BTN", TRUE);
    InitControl(m_cDescriptionList, "LB_DESC", TRUE);
    m_cDescriptionList.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_cRightAnalog, "LBL_RANALOG", TRUE);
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
    m_cQuickButton.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    m_cCustomButton.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
#ifndef _XBOX
    CSWGuiButton* pBack = &m_cBackButton;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this,
                    (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
#endif
    SetActiveControl(&m_cQuickButton, FALSE);
}

// Dead code: not in the PC executable
CResWOK::CResWOK()
{
    m_bLoaded = FALSE;
    m_nWOKSize = 0;
    m_pWOKData = NULL;
}

// Dead code: not in the PC executable
CResWOK::~CResWOK()
{
}

// Dead code: not in the PC executable
unsigned char* CResWOK::GetWOKDataPtr()
{
    return m_pWOKData;
}

// Dead code: not in the PC executable
unsigned long CResWOK::GetWOKSize()
{
    return m_nWOKSize;
}

// Dead code: not in the PC executable
BOOL CResWOK::IsLoaded()
{
    return m_bLoaded;
}

// Dead code: not in the PC executable
BOOL CResWOK::OnResourceFreed()  // Xbox 0x00331990
{
    m_bLoaded = FALSE;
    m_nWOKSize = 0;
    m_pWOKData = NULL;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResWOK::OnResourceServiced()  // Xbox 0x00161470
{
    unsigned char* pData;

    pData = (unsigned char*)m_pResource;
    if (pData == NULL)
    {
        return FALSE;
    }

    if (m_bLoaded)
    {
        return TRUE;
    }

    m_nWOKSize = m_nSize;
    m_pWOKData = pData;
    m_bLoaded = TRUE;
    return TRUE;
}

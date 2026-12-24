#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "swguiingameautopause.h"

#ifndef _XBOX
CSWGuiOptionsCheckbox::CSWGuiOptionsCheckbox()
{
}
#endif
// PC 0x006E7280  Xbox 0x001204F0
void CSWGuiInGameAutoPause::SetupOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->m_pClientExoApp->GetClientOptions();
    if (pOptions != NULL)
    {
        BOOL bEndOfCombatRound = pOptions->m_bAutopauseEndOfCombatRound;
        CSWGuiButtonToggle* pToggle0 = m_aCheckboxes[0].AsButtonToggle();
        pToggle0->m_bIsSelected = bEndOfCombatRound;
        BOOL bEnemySighted = pOptions->m_bAutopauseEnemySighted;
        CSWGuiButtonToggle* pToggle1 = m_aCheckboxes[1].AsButtonToggle();
        pToggle1->m_bIsSelected = bEnemySighted;
#ifdef _XBOX
        BOOL bPartyKilled = pOptions->m_bAutopausePartyKilled;
        CSWGuiButtonToggle* pToggle2 = m_aCheckboxes[2].AsButtonToggle();
        pToggle2->m_bIsSelected = bPartyKilled;
        BOOL bActionMenu = pOptions->m_bAutopauseActionMenu;
        CSWGuiButtonToggle* pToggle3 = m_aCheckboxes[3].AsButtonToggle();
        pToggle3->m_bIsSelected = bActionMenu;
        BOOL bVertMenu = pOptions->m_bPauseVertMenu;
        CSWGuiButtonToggle* pToggle4 = m_aCheckboxes[4].AsButtonToggle();
        pToggle4->m_bIsSelected = bVertMenu;
#else
        BOOL bMineSighted = pOptions->m_bAutopauseMineSighted;
        CSWGuiButtonToggle* pToggle2 = m_aCheckboxes[2].AsButtonToggle();
        pToggle2->m_bIsSelected = bMineSighted;
        BOOL bPartyKilled = pOptions->m_bAutopausePartyKilled;
        CSWGuiButtonToggle* pToggle3 = m_aCheckboxes[3].AsButtonToggle();
        pToggle3->m_bIsSelected = bPartyKilled;
        BOOL bActionMenu = pOptions->m_bAutopauseActionMenu;
        CSWGuiButtonToggle* pToggle4 = m_aCheckboxes[4].AsButtonToggle();
        pToggle4->m_bIsSelected = bActionMenu;
#endif
        BOOL bNewTargetSelected =
            pOptions->m_bAutopauseNewTargetSelected;
        CSWGuiButtonToggle* pToggle5 = m_aCheckboxes[5].AsButtonToggle();
        pToggle5->m_bIsSelected = bNewTargetSelected;
    }
}
// PC 0x006E73D0  Xbox 0x00120630
void CSWGuiInGameAutoPause::SaveOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->m_pClientExoApp->GetClientOptions();
    if (pOptions != NULL)
    {
        pOptions->m_bAutopauseEndOfCombatRound =
            m_aCheckboxes[0].AsButtonToggle()->m_bIsSelected;
        pOptions->m_bAutopauseEnemySighted =
            m_aCheckboxes[1].AsButtonToggle()->m_bIsSelected;
#ifdef _XBOX
        pOptions->m_bAutopausePartyKilled =
            m_aCheckboxes[2].AsButtonToggle()->m_bIsSelected;
        pOptions->m_bAutopauseActionMenu =
            m_aCheckboxes[3].AsButtonToggle()->m_bIsSelected;
        pOptions->m_bPauseVertMenu =
            m_aCheckboxes[4].AsButtonToggle()->m_bIsSelected;
#else
        pOptions->m_bAutopauseMineSighted =
            m_aCheckboxes[2].AsButtonToggle()->m_bIsSelected;
        pOptions->m_bAutopausePartyKilled =
            m_aCheckboxes[3].AsButtonToggle()->m_bIsSelected;
        pOptions->m_bAutopauseActionMenu =
            m_aCheckboxes[4].AsButtonToggle()->m_bIsSelected;
#endif
        pOptions->m_bAutopauseNewTargetSelected =
            m_aCheckboxes[5].AsButtonToggle()->m_bIsSelected;
    }
}
// Dead code: not in the PC executable
void CSWGuiInGameAutoPause::ClosePanel()
{
    SaveOptions();
    m_pManager->PopModalPanel();
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
}
// PC 0x006E74C0  Xbox 0x00120710
void CSWGuiInGameAutoPause::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            ClosePanel();
            break;
        case GUIEVENT_START_BUTTON:
            if (m_pActiveControl != NULL &&
                m_pActiveControl->AsButtonToggle() != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CHECKBOX_CHECK);
                CSWGuiButtonToggle* pToggle =
                    m_pActiveControl->AsButtonToggle();
                m_pActiveControl->AsButtonToggle()->SetSelected(
                    !pToggle->m_bIsSelected);
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006E7570
void CSWGuiInGameAutoPause::OnDefault(CSWGuiControl* pControl)
{
    CClientOptions* pOptions =
        g_pAppManager->m_pClientExoApp->GetClientOptions();
    pOptions->SetDefaultAutopauseOptions();
    SetupOptions();
}
// PC 0x006E75A0  Xbox 0x001207C0
void CSWGuiInGameAutoPause::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbxDetails;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, 0, 0, 0);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblRAnalog.SetVisible(bShowScrollIcon);
#else
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText = m_lblDescription.m_cText.m_cParams.m_sText;
    m_lbxDetails.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbxDetails.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbxDetails.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
// PC 0x006E7690  Xbox 0x00120900
void CSWGuiInGameAutoPause::OnEnterSlot(CSWGuiControl* pControl)
{
    SetDescription(pControl->m_nIndex);
}
// PC 0x006E76A0  Xbox 0x00120910
CSWGuiInGameAutoPause::CSWGuiInGameAutoPause(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optautopause");
    InitControl(m_aCheckboxes[0], "CB_ENDROUND", TRUE);
    InitControl(m_aCheckboxes[1], "CB_ENEMYSIGHTED", TRUE);
    InitControl(m_aCheckboxes[2], "CB_PARTYKILLED", TRUE);
    InitControl(m_aCheckboxes[3], "CB_HORIZMENU", TRUE);
    InitControl(m_aCheckboxes[4], "CB_VERTMENU", TRUE);
    InitControl(m_aCheckboxes[5], "CB_TRIGGERS", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbxDetails, "LB_DETAILS", TRUE);
    m_lbxDetails.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    CSWGuiOptionsCheckbox* pCheckbox = m_aCheckboxes;
    for (int nSlot = 6; nSlot != 0; nSlot--)
    {
        pCheckbox->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                            (PFNGUIEVENT)&CSWGuiInGameAutoPause::OnEnterSlot);
        pCheckbox++;
    }
    m_aCheckboxes[0].m_nIndex = STRREF_DESC_END_ROUND;
    m_aCheckboxes[1].m_nIndex = STRREF_DESC_ENEMY_SIGHTED;
    m_aCheckboxes[2].m_nIndex = STRREF_DESC_PARTY_KILLED;
    m_aCheckboxes[3].m_nIndex = STRREF_DESC_HORIZ_MENU;
    m_aCheckboxes[4].m_nIndex = STRREF_DESC_VERT_MENU;
    m_aCheckboxes[5].m_nIndex = STRREF_DESC_TRIGGERS;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDetails.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    SetupOptions();
    SetActiveControl(&m_aCheckboxes[0], FALSE);
#else
    {
        CResRef cLayout("optautopause");
        StartLoadFromLayout(cLayout);
    }
    InitControl(m_aCheckboxes[0], "CB_ENDROUND", TRUE);
    InitControl(m_aCheckboxes[1], "CB_ENEMYSIGHTED", TRUE);
    InitControl(m_aCheckboxes[2], "CB_MINESIGHTED", TRUE);
    InitControl(m_aCheckboxes[3], "CB_PARTYKILLED", TRUE);
    InitControl(m_aCheckboxes[4], "CB_ACTIONMENU", TRUE);
    InitControl(m_aCheckboxes[5], "CB_TRIGGERS", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbxDetails, "LB_DETAILS", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    m_lbxDetails.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    CSWGuiButton* pBack = &m_btnBack;
    InitControl(*pBack, "BTN_BACK", TRUE);
    CSWGuiOptionsCheckbox* pCheckbox = m_aCheckboxes;
    for (int nSlot = 6; nSlot != 0; nSlot--)
    {
        pCheckbox->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                            (PFNGUIEVENT)&CSWGuiInGameAutoPause::OnEnterSlot);
        pCheckbox++;
    }
    m_aCheckboxes[0].m_nIndex = STRREF_DESC_END_ROUND;
    m_aCheckboxes[1].m_nIndex = STRREF_DESC_ENEMY_SIGHTED;
    m_aCheckboxes[2].m_nIndex = STRREF_DESC_MINE_SIGHTED;
    m_aCheckboxes[3].m_nIndex = STRREF_DESC_PARTY_KILLED;
    m_aCheckboxes[4].m_nIndex = STRREF_DESC_ACTION_MENU;
    m_aCheckboxes[5].m_nIndex = STRREF_DESC_TARGET_CHANGE;
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDetails.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_A_BUTTON, this,
                       (PFNGUIEVENT)&CSWGuiInGameAutoPause::OnDefault);
    SetupOptions();
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    SetActiveControl(&m_aCheckboxes[0], FALSE);
#endif
}

#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "swguicustompanel.h"
#include "swguiskillschargen.h"
#include "swguiportraitchargen.h"
#include "guiingame.h"
#include "nwccreature.h"

enum SWGuiCustomPanelState
{
    CUSTOM_PANEL_STATE_PORTRAIT,
    CUSTOM_PANEL_STATE_ABILITIES,
    CUSTOM_PANEL_STATE_SKILLS,
    CUSTOM_PANEL_STATE_FEATS,
    CUSTOM_PANEL_STATE_NAME,
    CUSTOM_PANEL_STATE_PLAY
};
// PC 0x0075FF90 GOG 0x0075FDC0 Xbox 0x001375A0
void CSWGuiMainCharGen::NameChanged()
{
    SetNameString(m_pCreature->GetName());
}
// PC 0x0075FFF0 GOG 0x0075FE20 Xbox 0x0013AF80
void CSWGuiCustomPanel::SetState(int nState)
{
    m_nState = nState;
#ifdef _XBOX
    SetActiveControl(&m_aSteps[m_nState], FALSE);
    for (int i = 0; i < 6; i++)
    {
        if (i == m_nState)
        {
            m_aHilights[i].SetActive(TRUE);
            m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_aSteps[i].m_cBorder.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            CSWGuiTextParams* pParams = &m_aNumbers[i].m_cText.m_cParams;
            pParams->m_bPulsing = 1;
            pParams = &m_aSteps[i].m_cText.m_cParams;
            pParams->m_bPulsing = 1;
        }
        else
        {
            m_aHilights[i].SetActive(FALSE);
            CSWGuiTextParams* pParams = &m_aNumbers[i].m_cText.m_cParams;
            pParams->m_bPulsing = 0;
            pParams = &m_aSteps[i].m_cText.m_cParams;
            pParams->m_bPulsing = 0;
            if (i < m_nState)
            {
                m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                m_aSteps[i].m_cBorder.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
            }
            else
            {
                m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
                m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
                m_aSteps[i].m_cBorder.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
            }
        }
    }
#else
    if (nState == CUSTOM_PANEL_STATE_PORTRAIT)
    {
        m_btnBack.SetEnabled(FALSE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
        m_btnBack.m_cBorder.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
    }
    else
    {
        m_btnBack.SetEnabled(TRUE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnBack.m_cBorder.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
    }

    for (int i = 0; i < 6; i++)
    {
        if (i == m_nState)
        {
            m_aHilights[i].SetActive(TRUE);
            m_aNumbers[i].SetEnabled(TRUE);
            m_aSteps[i].SetEnabled(TRUE);
            m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_aSteps[i].m_cBorder.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            CSWGuiTextParams* pParams = &m_aNumbers[i].m_cText.m_cParams;
            pParams->m_bPulsing = 1;
            pParams = &m_aSteps[i].m_cText.m_cParams;
            pParams->m_bPulsing = 1;
        }
        else
        {
            m_aHilights[i].SetActive(FALSE);
            CSWGuiTextParams* pParams = &m_aNumbers[i].m_cText.m_cParams;
            pParams->m_bPulsing = 0;
            pParams = &m_aSteps[i].m_cText.m_cParams;
            pParams->m_bPulsing = 0;
            if (i < m_nState)
            {
                m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                m_aSteps[i].m_cBorder.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
                m_aNumbers[i].SetEnabled(FALSE);
                m_aSteps[i].SetEnabled(FALSE);
            }
            else
            {
                m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
                m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
                m_aSteps[i].m_cBorder.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
                m_aNumbers[i].SetEnabled(FALSE);
                m_aSteps[i].SetEnabled(FALSE);
            }
        }
    }
    SetActiveControl(&m_aSteps[m_nState], FALSE);
#endif
}
// PC 0x00760240 GOG 0x0075FDB0 Xbox 0x002CD320
void CSWGuiCustomPanel::SetParentPanel(CSWGuiPanel* pPanel)
{
    m_pParentPanel = pPanel;
}
// PC 0x00760250 GOG 0x00760070
void CSWGuiCustomPanel::OnSelectPortraitButton(CSWGuiControl* pControl)
{
    if (m_nState >= 0)
    {
#ifdef _XBOX
        BOOL bSelected = pControl->m_bSelected;
        if (bSelected)
#else
        if (pControl->m_bSelected)
#endif
        {
            CSWGuiPortraitCharGen* pPortrait =
                new CSWGuiPortraitCharGen(m_pManager, m_pCreature);
            pPortrait->SetParentPanel(this, 2);
            if (m_pCreature->GetAnimationBase() != NULL)
            {
                (m_pCreature->GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT))
                    ->PlayAnimation("pause2", 1.0f, 0, 0);
                (m_pCreature->GetAnimationBase()->GetModel(254))
                    ->PlayAnimation("pause2", 1.0f, 0, 0);
            }
            m_pManager->AddPanel(pPortrait, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
        }
    }
}
// PC 0x00760350 GOG 0x00760190
void CSWGuiCustomPanel::OnSelectNameButton(CSWGuiControl* pControl)
{
    CSWGuiNameChargen* pPanel;
    CSWGuiNameChargen* pNew;

    if (m_nState >= 4)
    {
        BOOL bSelected = pControl->m_bSelected;
        pPanel = NULL;
        if (bSelected)
        {
            pNew = new CSWGuiNameChargen(m_pManager, m_pCreature);
            pPanel = pNew;
            pPanel->SetParentPanel(this, 2);
            m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
}
// PC 0x007603E0 GOG 0x00760220
void CSWGuiCustomPanel::OnSelectFeatsButton(CSWGuiControl* pControl)
{
    CSWGuiFeatsCharGen* pNew;

    if (m_nState >= 3)
    {
        BOOL bSelected = pControl->m_bSelected;
        if (bSelected)
        {
            pNew = new CSWGuiFeatsCharGen(m_pManager, m_pCreature, FALSE, FALSE);
            pNew->m_pParentPanel = this;
            m_pManager->AddPanel(pNew, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
        }
    }
}
// PC 0x00760470 GOG 0x007602B0
void CSWGuiCustomPanel::OnSelectSkillsButton(CSWGuiControl* pControl)
{
    CSWGuiSkillsCharGen* pNew;

    if (m_nState >= 2)
    {
        BOOL bSelected = pControl->m_bSelected;
        if (bSelected)
        {
            pNew = new CSWGuiSkillsCharGen(m_pManager, m_pCreature, FALSE);
            pNew->m_pParentPanel = this;
            m_pManager->AddPanel(pNew, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
        }
    }
}
// PC 0x00760500 GOG 0x00760340
void CSWGuiCustomPanel::OnSelectAbilitiesButton(CSWGuiControl* pControl)
{
    CSWGuiAbilitiesCharGen* pNew;

    if (m_nState >= 1)
    {
        BOOL bSelected = pControl->m_bSelected;
        if (bSelected)
        {
            pNew = new CSWGuiAbilitiesCharGen(m_pManager, m_pCreature, FALSE);
            pNew->m_pParentPanel = this;
            m_pManager->AddPanel(pNew, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
        }
    }
}
// PC 0x00760590 GOG 0x007603D0
void CSWGuiCustomPanel::CancelledByChild()
{
    m_aSteps[m_nState].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    CSWGuiButton* pButton = &m_aSteps[m_nState];
    CSWGuiTextParams* pParams = &pButton->m_cText.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x007605D0 GOG 0x00760410 Xbox 0x0013B380
void CSWGuiCustomPanel::PortraitCreationCompleted()
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->PortraitChanged();
    SetState(1);
}
// PC 0x007605F0 GOG 0x00760430 Xbox 0x0013B3A0
void CSWGuiCustomPanel::NameCreationCompleted()
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->NameChanged();
    SetState(5);
}
// PC 0x00760610 GOG 0x00760450
void CSWGuiCustomPanel::AbilityCreationCompleted()
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->AbilitiesChanged();
    SetState(2);
}
// PC 0x00760630 GOG 0x00760470 Xbox 0x0013B3E0
void CSWGuiCustomPanel::SkillCreationCompleted()
{
    SetState(3);
}
// PC 0x00760640 GOG 0x00760480 Xbox 0x0013B3F0
void CSWGuiCustomPanel::FeatCreationCompleted()
{
    SetState(4);
}
// PC 0x00760650 GOG 0x00760490
void CSWGuiCustomPanel::ClearAbilities()
{
    CSWGuiMainCharGen* pMainCharGen = (CSWGuiMainCharGen*)m_pParentPanel;
    if (pMainCharGen != NULL)
    {
        pMainCharGen->ClearAbilities();
    }
    m_pCreature->m_pStats->m_nCreationStage = 30;
}

// Dead code: not in the PC executable
void CSWGuiCustomPanel::ClearFeats()
{
    CSWGuiMainCharGen* pMainCharGen = (CSWGuiMainCharGen*)m_pParentPanel;
    if (pMainCharGen != NULL)
    {
        pMainCharGen->ClearFeats();
    }
}

// Dead code: not in the PC executable
void CSWGuiCustomPanel::PlayGame()  // Xbox 0x0013A220
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->BeginPlayGame();
}
// PC 0x00760680 GOG 0x007604F0 Xbox 0x0013B400
void CSWGuiCustomPanel::CancelPanel()
{
#ifdef _XBOX
    if (m_nState == 0 && m_pParentPanel != NULL)
    {
        ((CSWGuiMainCharGen*)m_pParentPanel)->SetVisiblePanel(1);
    }
    else
    {
        m_nState--;
        SetState(m_nState);
        switch (m_nState)
        {
        case 1:
            ClearAbilities();
            break;
        case 2:
            ClearFeats();
            break;
        }
    }
#else
    CSWGuiMainCharGen* pMainCharGen = (CSWGuiMainCharGen*)m_pParentPanel;
    if (pMainCharGen != NULL)
    {
        pMainCharGen->SetVisiblePanel(1);
        ClearAbilities();
    }
    SetState(0);
#endif
}
// PC 0x007606C0 GOG 0x00760170 Xbox 0x0013B1B0
void CSWGuiCustomPanel::OnSelectPlayButton(CSWGuiControl* pControl)
{
    if (m_nState >= 5)
    {
        if (pControl->m_bSelected)
        {
            ((CSWGuiMainCharGen*)m_pParentPanel)->BeginPlayGame();
        }
    }
}
// PC 0x007606E0 GOG 0x00760530
void CSWGuiCustomPanel::ConfirmCancel(CSWGuiControl* pControl)
{
    CGuiInGame* pInGame = g_pAppManager->m_pClientExoApp->GetInGameGui();
    if (pInGame->m_pMessageBox->m_bAccepted)
    {
        CancelPanel();
    }
}
// PC 0x00760740 GOG 0x00760590 Xbox 0x0013B470
void CSWGuiCustomPanel::HandleInputEvent(int nEvent, int nState)
{
    int nCurrent;

    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
#ifdef _XBOX
            CancelPanel();
#else
            nCurrent = m_nState;
            if (nCurrent == 0)
            {
                CancelPanel();
                break;
            }
            m_nState = nCurrent - 1;
            SetState(nCurrent - 1);
            switch (m_nState)
            {
            case CUSTOM_PANEL_STATE_ABILITIES:
                ClearAbilities();
                break;
            case CUSTOM_PANEL_STATE_SKILLS:
                if (m_pParentPanel != NULL)
                {
                    ((CSWGuiMainCharGen*)m_pParentPanel)->ClearFeats();
                }
                break;
            }
#endif
            break;
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x00760800 GOG 0x00760650
void CSWGuiCustomPanel::OnCancelPressed(CSWGuiControl* pControl)
{
    if (m_nState != 0)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(TRUE);
        pMessageBox->SetMessage(STRREF_CONFIRM_CANCEL);
        pMessageBox->SetCallback(
            this, (CSWGuiEventHandler)&CSWGuiCustomPanel::ConfirmCancel, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    else
    {
        CancelPanel();
    }
}
// PC 0x00760890 GOG 0x007606E0 Xbox 0x0013B4D0
CSWGuiCustomPanel::CSWGuiCustomPanel(CSWGuiManager* pManager,
                                     CSWCCreature* pCreature)
    : CSWGuiPanel(pManager)
{
    CExoString sName;

    m_pManager = g_pAppManager->m_pClientExoApp->GetSWGuiManager();
    m_pCreature = pCreature;
#ifdef _XBOX
    StartLoadFromLayout("CUSTPNL_x", FALSE, TRUE);
#else
    StartLoadFromLayout("CUSTPNL_p", FALSE, TRUE);
#endif

    for (int i = 0; i < 6; i++)
    {
        sName.Format("LBL_%d", i + 1);
        InitControl(m_aHilights[i], sName, TRUE);
        m_aHilights[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
        sName.Format("BTN_STEPNAME%d", i + 1);
        InitControl(m_aSteps[i], sName, TRUE);
        sName.Format("LBL_NUM%d", i + 1);
        InitControl(m_aNumbers[i], sName, TRUE);
    }

#ifndef _XBOX
    CSWGuiButton* pBack = &m_btnBack;
    InitControl(*pBack, "BTN_BACK", TRUE);
    CSWGuiButton* pCancel = &m_btnCancel;
    InitControl(*pCancel, "BTN_CANCEL", TRUE);
#endif
    StopLoadFromLayout();

    m_aSteps[0].AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectPortraitButton);
    m_aSteps[1].AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectAbilitiesButton);
    m_aSteps[2].AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectSkillsButton);
    m_aSteps[3].AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectFeatsButton);
    m_aSteps[4].AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectNameButton);
    m_aSteps[5].AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectPlayButton);
    m_aSteps[0].AddEvent(GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectPortraitButton);
    m_aSteps[1].AddEvent(GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectAbilitiesButton);
    m_aSteps[2].AddEvent(GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectSkillsButton);
    m_aSteps[3].AddEvent(GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectFeatsButton);
    m_aSteps[4].AddEvent(GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectNameButton);
    m_aSteps[5].AddEvent(GUIEVENT_START_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnSelectPlayButton);

#ifndef _XBOX
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
    pCancel->m_bFocusable = 0;
    pCancel->AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiCustomPanel::OnCancelPressed);
#endif
    SetState(CUSTOM_PANEL_STATE_PORTRAIT);
}

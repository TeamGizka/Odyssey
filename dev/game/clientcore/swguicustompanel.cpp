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
// PC 0x006EEF60
void CSWGuiCustomPanel::SetParentPanel(CSWGuiPanel* pPanel)
{
    m_pParentPanel = pPanel;
}
// PC 0x006EEF70  Xbox 0x00124990
void CSWGuiMainCharGen::NameChanged()
{
    SetNameString(m_pCreature->GetName());
}
// PC 0x006EEFD0  Xbox 0x00127690
void CSWGuiCustomPanel::SetState(int nState)
{
    m_nState = nState;
#ifndef _XBOX
    if (nState == CUSTOM_PANEL_STATE_PORTRAIT)
    {
        m_btnBack.SetEnabled(FALSE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
    }
    else
    {
        m_btnBack.SetEnabled(TRUE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
    }
#endif

    for (int i = 0; i < 6; i++)
    {
        if (i == m_nState)
        {
            m_aHilights[i].SetActive(TRUE);
#ifndef _XBOX
            m_aNumbers[i].SetEnabled(TRUE);
            m_aSteps[i].SetEnabled(TRUE);
#endif
            m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_YELLOW);
            m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_YELLOW);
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
#ifdef _XBOX
                m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
#else
                m_aNumbers[i].SetEnabled(FALSE);
                m_aSteps[i].SetEnabled(FALSE);
#endif
            }
            else
            {
#ifdef _XBOX
                m_aNumbers[i].m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
                m_aSteps[i].m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
#else
                m_aNumbers[i].SetEnabled(FALSE);
                m_aSteps[i].SetEnabled(FALSE);
#endif
            }
        }
    }
    SetActiveControl(&m_aSteps[m_nState], FALSE);
}
// PC 0x006EF120  Xbox 0x00127770
void CSWGuiCustomPanel::OnSelectPortraitButton(CSWGuiControl* pControl)
{
#ifndef _XBOX
    if (m_nState >= 0)
#endif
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
// PC 0x006EF220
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
// PC 0x006EF240  Xbox 0x00127860
void CSWGuiCustomPanel::OnSelectNameButton(CSWGuiControl* pControl)
{
    CSWGuiNameChargen* pPanel;
    CSWGuiNameChargen* pNew;

#ifndef _XBOX
    if (m_nState >= 4)
#endif
    {
        BOOL bSelected = pControl->m_bSelected;
        pPanel = NULL;
        if (bSelected)
        {
            pNew = new CSWGuiNameChargen(m_pManager, m_pCreature);
            pPanel = pNew;
            pPanel->SetParentPanel(this, 2);
            m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
        }
    }
}
// PC 0x006EF2D0  Xbox 0x001278F0
void CSWGuiCustomPanel::OnSelectFeatsButton(CSWGuiControl* pControl)
{
    CSWGuiFeatsCharGen* pNew;

#ifndef _XBOX
    if (m_nState >= 3)
#endif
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
// PC 0x006EF360  Xbox 0x00127980
void CSWGuiCustomPanel::OnSelectSkillsButton(CSWGuiControl* pControl)
{
    CSWGuiSkillsCharGen* pNew;

#ifndef _XBOX
    if (m_nState >= 2)
#endif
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
// PC 0x006EF3F0  Xbox 0x00127A00
void CSWGuiCustomPanel::OnSelectAbilitiesButton(CSWGuiControl* pControl)
{
    CSWGuiAbilitiesCharGen* pNew;

#ifndef _XBOX
    if (m_nState >= 1)
#endif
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
// PC 0x006EF480
void CSWGuiCustomPanel::CancelledByChild()
{
    m_aSteps[m_nState].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_YELLOW);
    CSWGuiButton* pButton = &m_aSteps[m_nState];
    CSWGuiTextParams* pParams = &pButton->m_cText.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x006EF4C0  Xbox 0x00127A80
void CSWGuiCustomPanel::PortraitCreationCompleted()
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->PortraitChanged();
    SetState(1);
}
// PC 0x006EF4E0  Xbox 0x00127AA0
void CSWGuiCustomPanel::NameCreationCompleted()
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->NameChanged();
    SetState(5);
}
// PC 0x006EF500  Xbox 0x00127AC0
void CSWGuiCustomPanel::AbilityCreationCompleted()
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->AbilitiesChanged();
    SetState(2);
}
// PC 0x006EF520  Xbox 0x00127AE0
void CSWGuiCustomPanel::SkillCreationCompleted()
{
    SetState(3);
}
// PC 0x006EF530  Xbox 0x00127AF0
void CSWGuiCustomPanel::FeatCreationCompleted()
{
    SetState(4);
}
// PC 0x006EF540
void CSWGuiCustomPanel::ClearAbilities()
{
#ifdef _XBOX
    ((CSWGuiMainCharGen*)m_pParentPanel)->ClearAbilities();
#else
    CSWGuiMainCharGen* pMainCharGen = (CSWGuiMainCharGen*)m_pParentPanel;
    if (pMainCharGen != NULL)
    {
        pMainCharGen->ClearAbilities();
    }
#endif
    m_pCreature->m_pStats->m_nCreationStage = 30;
}
// Dead code: not in the PC executable
void CSWGuiCustomPanel::PlayGame()
{
    ((CSWGuiMainCharGen*)m_pParentPanel)->BeginPlayGame();
}
// PC 0x006EF570  Xbox 0x00127B00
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
        if (m_nState - 1 == 0)
        {
            ClearAbilities();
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
// PC 0x006EF5B0
void CSWGuiCustomPanel::ConfirmCancel(CSWGuiControl* pControl)
{
    CGuiInGame* pInGame = g_pAppManager->m_pClientExoApp->GetInGameGui();
    if (pInGame->m_pMessageBox->m_bAccepted)
    {
        CancelPanel();
    }
}
// PC 0x006EF610  Xbox 0x00127B50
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
            if (m_nState - 1 == 0)
            {
                ClearAbilities();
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
// PC 0x006EF6A0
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
// PC 0x006EF730  Xbox 0x00127BB0
CSWGuiCustomPanel::CSWGuiCustomPanel(CSWGuiManager* pManager,
                                     CSWCCreature* pCreature)
    : CSWGuiPanel(pManager)
{
    CExoString sName;

    m_pManager = g_pAppManager->m_pClientExoApp->GetSWGuiManager();
    m_pCreature = pCreature;
    StartLoadFromLayout("CUSTPNL");
    InitControl(m_lblBackground, "LBL_BG", TRUE);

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
    m_bCenterHorizontal = 1;
    m_bCenterVertical = 1;
}

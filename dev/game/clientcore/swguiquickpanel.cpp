#include <string.h>

#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "swguiquickpanel.h"

#include "guiingame.h"
#include "swguiingame.h"
#include "nwccreature.h"
#include "nwclass.h"
#include "nwccreaturestats.h"

#define SWGUIQUICKPANEL_DEBUG 0

// Dead code: not in the PC executable
void CSWGuiQuickPanel::CancelPanel()
{
#ifdef _XBOX
    if (m_nState == 0 && m_pMainCharGen != NULL)
    {
        m_pMainCharGen->SetVisiblePanel(1);
        m_pMainCharGen->ClearAbilities();
    }
    else
    {
        m_nState--;
        SetState(m_nState);
    }
#else
    if (m_pMainCharGen != NULL)
    {
        m_pMainCharGen->SetVisiblePanel(1);
        m_pMainCharGen->ClearAbilities();
    }
    SetState(0);
#endif
}
// PC 0x00760D20 GOG 0x00760B70 Xbox 0x0013B8F0
void CSWGuiQuickPanel::SetState(int nState)
{
    m_nState = nState;
#ifdef _XBOX
    SetActiveControl(&m_btnStep[m_nState], FALSE);
#else
    if (nState == 0)
    {
        m_btnBack.SetEnabled(FALSE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
    }
    else
    {
        m_btnBack.SetEnabled(TRUE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
    }
#endif
    for (int i = 0; i < 3; i++)
    {
        if (i == m_nState)
        {
            m_lblHilight[i].SetActive(TRUE);
#ifndef _XBOX
            m_lblNumber[i].SetEnabled(TRUE);
            m_btnStep[i].SetEnabled(TRUE);
#endif
            m_lblNumber[i].m_cText.m_cParams.SetColor(
                CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_btnStep[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_btnStep[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
            CSWGuiTextParams* pParams = &m_lblNumber[i].m_cText.m_cParams;
            pParams->m_bPulsing = 1;
            pParams = &m_btnStep[i].m_cText.m_cParams;
            pParams->m_bPulsing = 1;
        }
        else
        {
            m_lblHilight[i].SetActive(FALSE);
            CSWGuiTextParams* pParams = &m_lblNumber[i].m_cText.m_cParams;
            pParams->m_bPulsing = 0;
            pParams = &m_btnStep[i].m_cText.m_cParams;
            pParams->m_bPulsing = 0;
            if (i < m_nState)
            {
                m_lblNumber[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                m_btnStep[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                m_btnStep[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
#ifndef _XBOX
                m_lblNumber[i].SetEnabled(FALSE);
                m_btnStep[i].SetEnabled(FALSE);
#endif
            }
            else
            {
                m_lblNumber[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
                m_btnStep[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
                m_btnStep[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
#ifndef _XBOX
                m_lblNumber[i].SetEnabled(FALSE);
                m_btnStep[i].SetEnabled(FALSE);
#endif
            }
        }
    }
#ifndef _XBOX
    SetActiveControl(&m_btnStep[m_nState], FALSE);
#endif
}
// PC 0x00760F30 GOG 0x00760DA0 Xbox 0x0013BA70
void CSWGuiQuickPanel::OnSelectNameButton(CSWGuiControl* pControl)
{
    CSWGuiNameChargen* pPanel;
    CSWGuiNameChargen* pNew;

#ifndef _XBOX
    if (m_nState >= 1)
#endif
    {
        BOOL bSelected = pControl->m_bSelected;
        pPanel = NULL;
        if (bSelected)
        {
            pNew = new CSWGuiNameChargen(m_pManager, m_pCreature);
            pPanel = pNew;
            pPanel->SetParentPanel(this, 1);
            m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
}
// PC 0x00760FC0 GOG 0x00760E30
void CSWGuiQuickPanel::OnSelectPortraitButton(CSWGuiControl* pControl)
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
            pPortrait->SetParentPanel(this, 1);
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
// PC 0x007610C0 GOG 0x00760F30
void CSWGuiQuickPanel::CancelledByChild()
{
    if (m_nState == 0)
    {
        m_pMainCharGen->PortraitChanged();
    }
    m_btnStep[m_nState].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    CSWGuiButton* pButton = &m_btnStep[m_nState];
    CSWGuiTextParams* pParams = &pButton->m_cText.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x00761110 GOG 0x00760F80 Xbox 0x0013BB90
void CSWGuiQuickPanel::PortraitCreationCompleted()
{
    m_pMainCharGen->PortraitChanged();
    SetState(1);
}
// PC 0x00761130 GOG 0x00760FA0 Xbox 0x0013BBB0
void CSWGuiQuickPanel::NameCreationCompleted()
{
    m_pMainCharGen->NameChanged();
    SetState(2);
}
// PC 0x00761150 GOG 0x007604C0
CExoString CSWGuiCustomPanel::GetCurrentName()
{
    return ((CSWGuiMainCharGen*)m_pParentPanel)->m_sName;
}
// PC 0x00761180 GOG 0x00760D80 Xbox 0x0013BA50
void CSWGuiQuickPanel::OnSelectPlayButton(CSWGuiControl* pControl)
{
#ifndef _XBOX
    if (m_nState >= 2)
#endif
    {
        if (pControl->m_bSelected)
        {
            m_pMainCharGen->BeginPlayGame();
        }
    }
}
// PC 0x007611A0 GOG 0x00761220
void CSWGuiQuickPanel::ConfirmCancel(CSWGuiControl* pControl)
{
    CGuiInGame* pInGameGui = g_pAppManager->m_pClientExoApp->GetInGameGui();
    CSWGuiMessageBox* pMessageBox = pInGameGui->m_pMessageBox;
    if (pMessageBox->m_bAccepted)
    {
        CancelPanel();
    }
}
// PC 0x007611E0 GOG 0x00761280 Xbox 0x0013BDE0
void CSWGuiQuickPanel::HandleInputEvent(int nEvent, int nState)
{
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
            if (m_nState == 0)
            {
                CancelPanel();
            }
            else
            {
                m_nState--;
                SetState(m_nState);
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

// PC 0x00761150 GOG 0x007604C0
CExoString CSWGuiQuickPanel::GetCurrentName()
{
    return m_pMainCharGen->m_sName;
}
// PC 0x00761270 GOG 0x00760FC0 Xbox 0x0013BBD0
void CSWGuiQuickPanel::DoQuickStats()
{
    unsigned char nIndex = m_pCreature->GetStats()->GetNumClasses() - 1;
    int nClass = m_pCreature->GetStats()->GetClass(nIndex);
    CSWClass* pClass = &g_pRules->m_lstClasses[nClass];
    m_pCreature->GetStats()->SetSTRBase(pClass->GetStrength());
    m_pCreature->GetStats()->SetDEXBase(pClass->GetDexterity(), TRUE);
    m_pCreature->GetStats()->SetCONBase(pClass->GetConstitution());
    m_pCreature->GetStats()->SetWISBase(pClass->GetWisdom());
    m_pCreature->GetStats()->SetINTBase(pClass->GetIntelligence());
    m_pCreature->GetStats()->SetCHABase(pClass->GetCharisma());
    CExoArrayList<unsigned short> lstFeats;
    m_pCreature->GetStats()->AddGrantedFeats(NULL, true);
    m_pCreature->GetStats()->AddGrantedPowers(NULL);
    m_pCreature->GetStats()->AddDefaultPackageFeats(nClass, &lstFeats, TRUE, TRUE);
    for (int i = 0; i < lstFeats.num; i++)
    {
        m_pCreature->GetStats()->m_lstFeats.AddUnique(lstFeats[i]);
    }
    m_pCreature->GetStats()->m_nSkillPoints = 0;
    m_pCreature->GetStats()->AddSkillPointsPerLevel();
    m_pCreature->GetStats()->AddDefaultPackageSkills(nClass, TRUE);
    m_pCreature->GetStats()->UpdateAbilityModifiedSkillRanks();
}

// Dead code: not in the PC executable
void CSWGuiQuickPanel::PlayGame()  // Xbox 0x0013A220
{
    m_pMainCharGen->BeginPlayGame();
}
// PC 0x007614D0 GOG 0x00761310
void CSWGuiQuickPanel::OnCancelPressed(CSWGuiControl* pControl)
{
    if (m_nState != 0)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(TRUE);
        pMessageBox->SetMessage(CSWGuiCustomPanel::STRREF_CONFIRM_CANCEL);
        pMessageBox->SetCallback(
            this, (CSWGuiEventHandler)&CSWGuiQuickPanel::ConfirmCancel, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    else
    {
        if (SWGUIQUICKPANEL_DEBUG)
        {
            DoQuickStats();
        }
        CancelPanel();
    }
}
// PC 0x00761550 GOG 0x00761390 Xbox 0x0013BE70
CSWGuiQuickPanel::CSWGuiQuickPanel(CSWGuiManager* pManager,
                                   CSWCCreature* pCreature)
    : CSWGuiPanel(pManager)
{
    CExoString sName;

    m_pCreature = pCreature;
#ifdef _XBOX
    StartLoadFromLayout("QUICKPNL_x", FALSE);
#else
    StartLoadFromLayout("QUICKPNL_p", FALSE);
#endif
    for (int i = 0; i < 3; i++)
    {
        sName.Format("LBL_%d", i + 1);
        InitControl(m_lblHilight[i], sName, TRUE);
        m_lblHilight[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
        sName.Format("BTN_STEPNAME%d", i + 1);
        InitControl(m_btnStep[i], sName, TRUE);
        sName.Format("LBL_NUM%d", i + 1);
        InitControl(m_lblNumber[i], sName, TRUE);
    }
#ifndef _XBOX
    CSWGuiButton* pCancelButton = &m_btnCancel;
    InitControl(*pCancelButton, "BTN_CANCEL", TRUE);
    CSWGuiButton* pBackButton = &m_btnBack;
    InitControl(*pBackButton, "BTN_BACK", TRUE);
#endif
    StopLoadFromLayout();

    m_btnStep[0].AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiQuickPanel::OnSelectPortraitButton);
    m_btnStep[1].AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiEventHandler)&CSWGuiQuickPanel::OnSelectNameButton);
    m_btnStep[2].AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiEventHandler)&CSWGuiQuickPanel::OnSelectPlayButton);
    m_btnStep[0].AddEvent(
        GUIEVENT_START_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiQuickPanel::OnSelectPortraitButton);
    m_btnStep[1].AddEvent(
        GUIEVENT_START_BUTTON, this, (CSWGuiEventHandler)&CSWGuiQuickPanel::OnSelectNameButton);
#ifdef _XBOX
    m_btnStep[2].AddEvent(
        GUIEVENT_START_BUTTON, this, (CSWGuiEventHandler)&CSWGuiQuickPanel::OnSelectPlayButton);
#else
    m_btnStep[2].AddEvent(
        GUIEVENT_START_BUTTON, this, (CSWGuiEventHandler)&CSWGuiQuickPanel::OnCancelPressed);
    pBackButton->m_bFocusable = 0;
    pBackButton->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    pCancelButton->m_bFocusable = 0;
    pCancelButton->AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiEventHandler)&CSWGuiQuickPanel::OnCancelPressed);
#endif
    SetState(0);
}
// PC 0x00761950 GOG 0x00761260 Xbox 0x0013BDC0
void CSWGuiQuickPanel::OnPanelAdded()
{
    DoQuickStats();
    m_pMainCharGen->AbilitiesChanged();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}

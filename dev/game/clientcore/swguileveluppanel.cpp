#include "swguileveluppanel.h"
#include "swguiskillschargen.h"
#include "swguipowerslvlup.h"
#include "swguilevelupchargen.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "swguiingame.h"
#include "nwccreature.h"

#define SWGUILEVELUPPANEL_DEBUG 0

// PC 0x0075D590 GOG 0x0075D3B0
void CSWGuiLevelUpPanel::OnSelectAcceptButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        PlayGame();
    }
}
// PC 0x0075CE20 GOG 0x0075CEC0 Xbox 0x0013A430
void CSWGuiLevelUpPanel::OnSelectPowersButton(CSWGuiControl* pControl)
{
    CSWGuiPowersLevelUp* pPanel;

    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        pPanel =
            new CSWGuiPowersLevelUp(m_pManager, m_pCreature->GetObjectId());
        pPanel->m_pParentPanel = this;
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x0075CEA0 GOG 0x0075CF40 Xbox 0x0013A490
void CSWGuiLevelUpPanel::OnSelectFeatsButton(CSWGuiControl* pControl)
{
    CSWGuiFeatsCharGen* pPanel;
    unsigned char nGeneralFeats;
    unsigned char nBonusFeats;

    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        nGeneralFeats = 0;
        nBonusFeats = 0;
        m_pCreature->GetStats()->CalcNumberFeats(nGeneralFeats, nBonusFeats);
        pPanel = new CSWGuiFeatsCharGen(m_pManager, m_pCreature, TRUE,
                                        nGeneralFeats == 0);
        pPanel->m_pParentPanel = this;
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x0075CF50 GOG 0x0075CFF0 Xbox 0x0013A510
void CSWGuiLevelUpPanel::OnSelectSkillsButton(CSWGuiControl* pControl)
{
    CSWGuiSkillsCharGen* pPanel;

    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        pPanel = new CSWGuiSkillsCharGen(m_pManager, m_pCreature, TRUE);
        pPanel->m_pParentPanel = this;
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x0075CFD0 GOG 0x0075D070 Xbox 0x0013A570
void CSWGuiLevelUpPanel::OnSelectAbilitiesButton(CSWGuiControl* pControl)
{
    CSWGuiAbilitiesCharGen* pPanel;

    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        pPanel = new CSWGuiAbilitiesCharGen(m_pManager, m_pCreature, TRUE);
        pPanel->m_pParentPanel = this;
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x0075D050 GOG 0x0075CC40 Xbox 0x0013A220
void CSWGuiLevelUpPanel::NewAbilityScores(int nStr, int nDex, int nCon,
                                          int nInt, int nWis, int nCha,
                                          int nPoints)
{
    m_pParent->NewAbilityScores(nStr, nDex, nCon, nInt, nWis, nCha, nPoints);
}
// PC 0x0075D350 GOG 0x0075D0F0 Xbox 0x0013A5D0
void CSWGuiLevelUpPanel::CancelledByChild()
{
    m_nState--;
    ChangeState(FALSE);
    m_pParent->SetVisible(TRUE);
}
// PC 0x0075D380 GOG 0x0075D120 Xbox 0x0013A620
void CSWGuiLevelUpPanel::AbilitySelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    m_pParent->AbilitiesChanged();
    ChangeState(FALSE);
}
// PC 0x0075D3A0 GOG 0x0075D140 Xbox 0x0013A600
void CSWGuiLevelUpPanel::FeatSelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    ChangeState(FALSE);
}
// PC 0x0075D3A0 GOG 0x0075D140 Xbox 0x0013A600
void CSWGuiLevelUpPanel::SkillSelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    ChangeState(FALSE);
}
// PC 0x0075D3A0 GOG 0x0075D140 Xbox 0x0013A600
void CSWGuiLevelUpPanel::PowersSelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    ChangeState(FALSE);
}

// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearPowers()  // Xbox 0x0013A220
{
    m_pParent->ClearPowers();
}

// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearAbilities()  // Xbox 0x0013A220
{
    m_pParent->ClearAbilities();
}

// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearSkills()  // Xbox 0x0013A220
{
    m_pParent->ClearSkills();
}

// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearFeats()  // Xbox 0x0013A220
{
    m_pParent->ClearFeats();
}
// PC 0x0075D3C0 GOG 0x0075D160
void CSWGuiLevelUpPanel::PlayGame()
{
    if (m_anStateUsed[STATE_FEATS] == 0)
    {
        m_pCreature->m_pStats->AddGrantedFeats(NULL);
        m_pParent->SetVisible(TRUE);
        ChangeState(FALSE);
    }
    if (m_anStateUsed[STATE_POWERS] == 0)
    {
        m_pCreature->m_pStats->AddGrantedPowers(NULL);
        m_pParent->SetVisible(TRUE);
        ChangeState(FALSE);
    }
    m_pParent->BeginPlayGame();
}

#ifndef _XBOX
void CSWGuiLevelUpPanel::OnCancelPressed(CSWGuiControl* pControl)  // PC 0x0075D430 GOG 0x0075D1D0
{
    if (m_bCanCancel)
    {
        m_pParent->ClearPowers();
        m_pParent->ClearFeats();
        m_pParent->ClearSkills();
        m_pParent->ClearAbilities();
        m_nState = 0;
        ChangeState(TRUE);
    }
}
#endif
// PC 0x0075D480 GOG 0x0075D2A0 Xbox 0x0013A6B0
void CSWGuiLevelUpPanel::ShowGrantedPowers(CSWGuiControl* pControl)
{
    CExoArrayList<unsigned long> lPowers;
    m_pCreature->GetStats()->AddGrantedPowers(&lPowers);
    if (lPowers.num > 0)
    {
        CSWGuiSkillInfoBox* pInfoBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pSkillInfoBox;
        pInfoBox->SetSkillList(lPowers, CSWGuiInGameSkillEntry::ABILITY_POWER);
        pInfoBox->SetMessage(STRREF_POWERS_GRANTED);
        m_pManager->AddPanel(pInfoBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}
#ifndef _XBOX
// PC 0x0075D060 GOG 0x0075D220
void CSWGuiLevelUpPanel::SetCanCancel(BOOL bCanCancel)
{
    m_bCanCancel = bCanCancel;
    BOOL bEnable = (m_nState != m_nFirstState) || (bCanCancel);
    m_btnBack.SetEnabled(bEnable);
    Vector* pColor = &CGuiInGame::COLOR_NEW_TEXT;
    if (!bEnable)
    {
        pColor = &CGuiInGame::DISABLED_TEXT;
    }
    m_btnBack.m_cText.m_cParams.SetColor(*pColor);
    m_btnCancel.SetShown(m_bCanCancel);
}
#endif
// PC 0x0075D530 GOG 0x0075D350 Xbox 0x0013A740
void CSWGuiLevelUpPanel::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            ChangeState(TRUE);
            break;
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0075D0E0 GOG 0x0075CC50 Xbox 0x0013A230
void CSWGuiLevelUpPanel::ChangeState(BOOL bBack)
{
    int nStep;

    if (bBack)
    {
        if (m_nState == m_nFirstState)
        {
            if (m_bCanCancel)
            {
                m_pParent->CancelLevelUp();
                CSWGuiSkillInfoBox* pInfoBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()
                        ->m_pSkillInfoBox;
                if (m_pManager->PanelExists(pInfoBox))
                {
                    m_pManager->RemovePanel(pInfoBox);
                }
            }
            return;
        }
    }

    BOOL bSearching = TRUE;
    if (bBack)
    {
        nStep = m_nState - 1;
    }
    else
    {
        nStep = m_nState + 1;
    }

    while (bSearching && nStep >= 0 && nStep < STATE_COUNT)
    {
        if (m_anStateUsed[nStep] == 1)
        {
            bSearching = FALSE;
        }
        else if (bBack)
        {
            nStep--;
        }
        else
        {
            nStep++;
        }
    }

    if (nStep >= 0 && nStep < STATE_COUNT)
    {
        switch (nStep)
        {
        case STATE_POWERS:
            m_pParent->ClearPowers();
            break;
        case STATE_ABILITIES:
            m_pParent->ClearAbilities();
            break;
        case STATE_SKILLS:
            m_pParent->ClearSkills();
            break;
        case STATE_FEATS:
            m_pParent->ClearFeats();
            break;
        default:
            break;
        }
        m_nState = nStep;
        for (int i = 0; i < STATE_COUNT; i++)
        {
            if (i == m_nState)
            {
#ifndef _XBOX
                m_aNumbers[i].SetEnabled(TRUE);
                m_aSteps[i].SetEnabled(TRUE);
#endif
                m_aHilights[i].SetActive(TRUE);
                m_aNumbers[i].m_cText.m_cParams.SetColor(
                    CGuiInGame::COLOR_NEW_HIGHLIGHT);
                m_aSteps[i].m_cText.m_cParams.SetColor(
                    CGuiInGame::COLOR_NEW_HIGHLIGHT);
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
                    m_aNumbers[i].m_cText.m_cParams.SetColor(
                        CGuiInGame::COLOR_NEW_TEXT);
                    m_aSteps[i].m_cText.m_cParams.SetColor(
                        CGuiInGame::COLOR_NEW_TEXT);
                }
                else
                {
                    m_aNumbers[i].m_cText.m_cParams.SetColor(
                        CGuiInGame::DISABLED_TEXT);
                    m_aSteps[i].m_cText.m_cParams.SetColor(
                        CGuiInGame::DISABLED_TEXT);
#else
                    m_aNumbers[i].SetEnabled(FALSE);
                    m_aSteps[i].SetEnabled(FALSE);
                }
                else
                {
                    m_aNumbers[i].SetEnabled(FALSE);
                    m_aSteps[i].SetEnabled(FALSE);
#endif
                }
            }
        }
        SetActiveControl(&m_aSteps[m_nState], FALSE);
    }

#ifdef _XBOX
    if (m_nState == m_nFirstState)
    {
        m_pParent->DisplayBackLabel(FALSE);
    }
    else
    {
        m_pParent->DisplayBackLabel(TRUE);
    }
#else
    BOOL bEnable = (m_nState != m_nFirstState) || (m_bCanCancel);
    m_btnBack.SetEnabled(bEnable);
    Vector* pColor = &CGuiInGame::COLOR_NEW_TEXT;
    if (!bEnable)
    {
        pColor = &CGuiInGame::DISABLED_TEXT;
    }
    m_btnBack.m_cText.m_cParams.SetColor(*pColor);
#endif
}
// PC 0x0075D5B0 GOG 0x0075D3D0 Xbox 0x0013A900
CSWGuiLevelUpPanel::CSWGuiLevelUpPanel(CSWGuiManager* pManager,
                                       OBJECT_ID nCreature)
    : CSWGuiPanel(pManager)
{
    CExoString sName;
    int nNumber;

    m_bShowGrantedFeats = FALSE;
    m_bShowGrantedPowers = FALSE;
    m_pManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
    m_pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(nCreature);
    m_bCanCancel = FALSE;
    nNumber = 0;

#ifdef _XBOX
    StartLoadFromLayout("LEVELUPPNL_x");
#else
    StartLoadFromLayout("LEVELUPPNL_p");
#endif
    for (int i = 0; i < 5; i++)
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
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
#endif
    StopLoadFromLayout();

    if (m_pCreature->GetStats()->GetLevel() % 4 == 0)
    {
        m_aSteps[0].AddEvent(
            GUIEVENT_A_BUTTON, this,
            (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectAbilitiesButton);
        m_aSteps[0].AddEvent(
            GUIEVENT_START_BUTTON, this,
            (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectAbilitiesButton);
        m_anStateUsed[0] = 1;
        nNumber = 1;
        m_aNumbers[0].m_cText.m_cParams.SetText(nNumber);
    }
    else
    {
        m_aSteps[0].SetVisible(FALSE);
        m_aHilights[0].SetVisible(FALSE);
        m_aNumbers[0].SetVisible(FALSE);
        m_anStateUsed[0] = 0;
    }

    m_pCreature->GetStats()->m_nSkillPoints = 0;
    m_pCreature->GetStats()->AddSkillPointsPerLevel();
    int nSkillPoints = m_pCreature->GetStats()->m_nSkillPoints;
    if (nSkillPoints > 0)
    {
        m_aSteps[1].AddEvent(
            GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectSkillsButton);
        m_aSteps[1].AddEvent(
            GUIEVENT_START_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectSkillsButton);
        nNumber++;
        m_anStateUsed[1] = 1;
        m_aNumbers[1].m_cText.m_cParams.SetText(nNumber);
    }
    else
    {
        m_aSteps[1].SetVisible(FALSE);
        m_aHilights[1].SetVisible(FALSE);
        m_aNumbers[1].SetVisible(FALSE);
        m_anStateUsed[1] = 0;
    }

    unsigned char nGeneralFeats = 0;
    unsigned char nBonusFeats = 0;
    m_pCreature->GetStats()->CalcNumberFeats(nGeneralFeats, nBonusFeats);
    if (nGeneralFeats + nBonusFeats > 0)
    {
        m_aSteps[2].AddEvent(
            GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectFeatsButton);
        m_aSteps[2].AddEvent(
            GUIEVENT_START_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectFeatsButton);
        nNumber++;
        m_anStateUsed[2] = 1;
        m_aNumbers[2].m_cText.m_cParams.SetText(nNumber);
    }
    else
    {
        m_aSteps[2].SetVisible(FALSE);
        m_aHilights[2].SetVisible(FALSE);
        m_aNumbers[2].SetVisible(FALSE);
        m_anStateUsed[2] = 0;

        CExoArrayList<unsigned long> lstGrantedFeats;
        m_pCreature->GetStats()->AddGrantedFeats(&lstGrantedFeats);
        if (lstGrantedFeats.num > 0)
        {
            m_bShowGrantedFeats = TRUE;
        }
    }

    int nSpells = m_pCreature->GetStats()->ComputeNumberKnownSpellsLeft();
    if (nSpells > 0)
    {
        m_aSteps[3].AddEvent(
            GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectPowersButton);
        m_aSteps[3].AddEvent(
            GUIEVENT_START_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectPowersButton);
        nNumber++;
        m_anStateUsed[3] = 1;
        m_aNumbers[3].m_cText.m_cParams.SetText(nNumber);
    }
    else
    {
        m_aSteps[3].SetVisible(FALSE);
        m_aHilights[3].SetVisible(FALSE);
        m_aNumbers[3].SetVisible(FALSE);
        m_anStateUsed[3] = 0;
        CExoArrayList<unsigned long> lstGrantedPowers;
        m_pCreature->GetStats()->AddGrantedPowers(&lstGrantedPowers);
        if (lstGrantedPowers.num > 0)
        {
            m_bShowGrantedPowers = TRUE;
        }
    }

    m_aSteps[4].AddEvent(
        GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectAcceptButton);
    m_aSteps[4].AddEvent(
        GUIEVENT_START_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectAcceptButton);
    nNumber++;
    m_anStateUsed[4] = 1;
    m_aNumbers[4].m_cText.m_cParams.SetText(nNumber);

#ifndef _XBOX
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
                       (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
    m_btnCancel.SetFocusable(FALSE);
    m_btnCancel.AddEvent(GUIEVENT_A_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnCancelPressed);
#endif
}
// PC 0x0075DD30 GOG 0x0075DB50 Xbox 0x0013A7C0
void CSWGuiLevelUpPanel::OnPanelAdded()
{
    m_nState = -1;
    ChangeState(FALSE);
    m_nFirstState = m_nState;
    if (SWGUILEVELUPPANEL_DEBUG)
    {
        OnSelectAcceptButton(NULL);
    }
#ifndef _XBOX
    if (!m_bCanCancel)
    {
        m_btnBack.SetEnabled(FALSE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        m_btnCancel.SetVisible(FALSE);
    }
    CSWGuiPanel::OnPanelAdded();
#endif
    if (m_bShowGrantedFeats)
    {
        CExoArrayList<unsigned long> lFeats;
        m_pCreature->GetStats()->AddGrantedFeats(&lFeats);
        CSWGuiSkillInfoBox* pInfoBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pSkillInfoBox;
        pInfoBox->SetSkillList(lFeats, CSWGuiInGameSkillEntry::ABILITY_FEAT);
        pInfoBox->SetMessage(STRREF_FEATS_GRANTED);
        if (m_bShowGrantedPowers)
        {
            pInfoBox->SetCallback(this,
                                  (CSWGuiHandler)&CSWGuiLevelUpPanel::ShowGrantedPowers);
        }
        m_pManager->AddPanel(pInfoBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    if (m_bShowGrantedPowers && !m_bShowGrantedFeats)
    {
        CExoArrayList<unsigned long> lPowers;
        m_pCreature->GetStats()->AddGrantedPowers(&lPowers);
        CSWGuiSkillInfoBox* pInfoBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pSkillInfoBox;
        pInfoBox->SetSkillList(lPowers, CSWGuiInGameSkillEntry::ABILITY_POWER);
        pInfoBox->SetMessage(STRREF_POWERS_GRANTED);
        m_pManager->AddPanel(pInfoBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}


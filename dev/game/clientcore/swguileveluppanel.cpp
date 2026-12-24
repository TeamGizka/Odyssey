#include "swguileveluppanel.h"
#include "swguiskillschargen.h"
#include "swguipowerslvlup.h"
#include "swguilevelupchargen.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "swguiingame.h"
#include "nwccreature.h"
// PC 0x006EE0D0  Xbox 0x00126A40
void CSWGuiLevelUpPanel::NewAbilityScores(int nStr, int nDex, int nCon,
                                          int nInt, int nWis, int nCha,
                                          int nPoints)
{
    m_pParent->NewAbilityScores(nStr, nDex, nCon, nInt, nWis, nCha, nPoints);
}
// PC 0x006EE0E0  Xbox 0x00126A50
void CSWGuiLevelUpPanel::ChangeState(BOOL bBack)
{
    int nStep;

#ifdef _XBOX
    if (bBack && m_bCanCancel && m_nState == m_nFirstState)
    {
        m_pParent->CancelLevelUp();
        CSWGuiSkillInfoBox* pInfoBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pSkillInfoBox;
        if (m_pManager->PanelExists(pInfoBox))
        {
            m_pManager->RemovePanel(pInfoBox);
        }
        return;
    }
#else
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
#endif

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
                    CGuiInGame::COLOR_YELLOW);
                m_aSteps[i].m_cText.m_cParams.SetColor(
                    CGuiInGame::COLOR_YELLOW);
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
                        CGuiInGame::COLOR_BLUE);
                    m_aSteps[i].m_cText.m_cParams.SetColor(
                        CGuiInGame::COLOR_BLUE);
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
    Vector* pColor = &CGuiInGame::COLOR_BLUE;
    if (!bEnable)
    {
        pColor = &CGuiInGame::DISABLED_TEXT;
    }
    m_btnBack.m_cText.m_cParams.SetColor(*pColor);
#endif
}
// PC 0x006EE350  Xbox 0x00126C60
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
// PC 0x006EE3D0  Xbox 0x00126CE0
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
// PC 0x006EE480  Xbox 0x00126D90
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
// PC 0x006EE500  Xbox 0x00126E10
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
// PC 0x006EE580  Xbox 0x00126E90
void CSWGuiLevelUpPanel::CancelledByChild()
{
    m_nState--;
    ChangeState(FALSE);
    m_pParent->SetVisible(TRUE);
}
// PC 0x006EE5B0  Xbox 0x00126EC0
void CSWGuiLevelUpPanel::AbilitySelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    m_pParent->AbilitiesChanged();
    ChangeState(FALSE);
}
// PC 0x006EE5D0
void CSWGuiLevelUpPanel::FeatSelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    ChangeState(FALSE);
}
// PC 0x006EE5D0
void CSWGuiLevelUpPanel::SkillSelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    ChangeState(FALSE);
}
// PC 0x006EE5D0  Xbox 0x00126EE0
void CSWGuiLevelUpPanel::PowersSelectionCompleted()
{
    m_pParent->SetVisible(TRUE);
    ChangeState(FALSE);
}
// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearPowers()
{
    m_pParent->ClearPowers();
}
// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearAbilities()
{
    m_pParent->ClearAbilities();
}
// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearSkills()
{
    m_pParent->ClearSkills();
}
// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::ClearFeats()
{
    m_pParent->ClearFeats();
}

#ifndef _XBOX
void CSWGuiLevelUpPanel::OnCancelPressed(CSWGuiControl* pControl)  // PC 0x006EE5F0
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
// PC 0x006EE640
void CSWGuiLevelUpPanel::SetCanCancel(BOOL bCanCancel)
{
    m_bCanCancel = bCanCancel;
    BOOL bEnable = (m_nState != m_nFirstState) || (bCanCancel);
    m_btnBack.SetEnabled(bEnable);
    Vector* pColor = &CGuiInGame::COLOR_BLUE;
    if (!bEnable)
    {
        pColor = &CGuiInGame::DISABLED_TEXT;
    }
    m_btnBack.m_cText.m_cParams.SetColor(*pColor);
    m_btnCancel.SetShown(m_bCanCancel);
}
#endif
// PC 0x006EE6C0  Xbox 0x00126F00
void CSWGuiLevelUpPanel::OnPanelAdded()
{
    m_nState = -1;
    ChangeState(FALSE);
    m_nFirstState = m_nState;
#ifdef _XBOX
    m_pParent->DisplayBackLabel(m_bCanCancel);
#else
    if (!m_bCanCancel)
    {
        m_btnBack.SetEnabled(FALSE);
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        m_btnCancel.SetVisible(FALSE);
    }
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x006EE720  Xbox 0x00126F40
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
// Dead code: not in the PC executable
void CSWGuiLevelUpPanel::PlayGame()
{
    if (m_anStateUsed[2] == 0)
    {
        m_pCreature->m_pStats->AddGrantedFeats(NULL);
        FeatSelectionCompleted();
    }
    m_pParent->BeginPlayGame();
}
// PC 0x006EE780  Xbox 0x00126FA0
void CSWGuiLevelUpPanel::OnSelectAcceptButton(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        PlayGame();
    }
}
// PC 0x006EE7D0  Xbox 0x00126FF0
CSWGuiLevelUpPanel::CSWGuiLevelUpPanel(CSWGuiManager* pManager,
                                       OBJECT_ID nCreature)
    : CSWGuiPanel(pManager)
{
    CExoString sName;
    int nNumber;

    m_pManager = g_pAppManager->GetClientExoApp()->GetSWGuiManager();
    m_pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(nCreature);
    m_bCanCancel = FALSE;
    nNumber = 0;

    StartLoadFromLayout("LEVELUPPNL");
    InitControl(m_lblBackground, "LBL_BG", TRUE);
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
            CSWGuiSkillInfoBox* pInfoBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pSkillInfoBox;
            pInfoBox->SetSkillList(lstGrantedFeats, CSWGuiInGameSkillEntry::ABILITY_FEAT);
            pInfoBox->SetMessage(STRREF_FEATS_GRANTED);
            m_pManager->AddPanel(pInfoBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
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
    }

    m_aSteps[4].AddEvent(
        GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectAcceptButton);
    m_aSteps[4].AddEvent(
        GUIEVENT_START_BUTTON, this, (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnSelectAcceptButton);
    nNumber++;
    m_anStateUsed[4] = 1;
    m_aNumbers[4].m_cText.m_cParams.SetText(nNumber);

    m_bCenterHorizontal = 1;
    m_bCenterVertical = 1;
#ifndef _XBOX
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
                       (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
    m_btnCancel.SetFocusable(FALSE);
    m_btnCancel.AddEvent(GUIEVENT_A_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiLevelUpPanel::OnCancelPressed);
#endif
}


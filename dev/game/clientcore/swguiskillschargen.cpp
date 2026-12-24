#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "partytables.h"
#include "nwclass.h"
#include "nwscript.h"
#include "nwrace.h"
#include "nwskill.h"
#include "nwccreaturestats.h"
#include "swguiingame.h"
#include "guiingame.h"
#include "swguiabilitieschargen.h"
#include "swguiskillschargen.h"
#include "nwccreature.h"
#include "clientexoappinternal.h"
// PC 0x00765CF0 GOG 0x00765CE0 Xbox 0x00140550
void CSWGuiSkillsCharGen::OnPanelAdded()
{
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_ENTER_SKILL_SCREEN_CHAR_GEN, OBJECT_INVALID,
                                                       OBJECT_INVALID, 0);
}
// PC 0x00765D20 GOG 0x00765D10 Xbox 0x00140570
void CSWGuiSkillsCharGen::HandleCancelButton()
{
    if (m_pParentPanel != NULL)
    {
        if (m_bLevelUp == 0)
        {
            int i;

            for (i = 0; i < 8; i++)
            {
                m_pCreature->m_pStats->SetSkillRankBase(i, 0);
                if ((unsigned short)i < g_pRules->m_nNumSkills)
                {
                    m_pCreature->m_pStats->SkillRank(i) = 0;
                }
            }
            m_pCreature->m_pStats->m_nSkillPoints = 0;
        }
        m_pManager->PopModalPanel();
        m_pParentPanel->SetVisible(TRUE);
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        if (m_bLevelUp != 0)
        {
            static_cast<CSWGuiLevelUpPanel*>(m_pParentPanel)
                ->CancelledByChild();
        }
        else
        {
            static_cast<CSWGuiCustomPanel*>(m_pParentPanel)->CancelledByChild();
        }
    }
}
// PC 0x00765DD0 GOG 0x00765DC0 Xbox 0x00140620
void CSWGuiSkillsCharGen::OnExitPointsButton(CSWGuiControl* pControl)
{
    CSWGuiTextParams* pLabelParams;
    CSWGuiTextParams* pButtonParams;

    pLabelParams = &m_lblSkill[pControl->m_nIndex].m_cText.m_cParams;
    pLabelParams->m_bPulsing = 0;
    pButtonParams = &m_btnPoints[pControl->m_nIndex].m_cText.m_cParams;
    pButtonParams->m_bPulsing = 0;
}
// PC 0x00767AF0 GOG 0x00767910 Xbox 0x00142700
void CSWGuiSkillsCharGen::OnMinusButton()
{
#ifdef _XBOX
    if (m_pCreature->m_pStats->GetSkillRank((unsigned short)m_nSelected) ==
        m_aStartRank[m_nSelected])
    {
        return;
    }
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
#else
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;

    if (pStats->GetSkillRank((unsigned short)m_nSelected) ==
        m_aStartRank[m_nSelected])
    {
        return;
    }
#endif
    pStats->DecreaseSkillRank((unsigned short)m_nSelected,
                              m_aStartRank[m_nSelected]);
    CSWCLevelUpStats* pCurrentStats = m_pCreature->m_pStats;
    m_nPointsRemaining = pCurrentStats->m_nSkillPoints;
    pStats = m_pCreature->m_pStats;
    CExoString sRank(pStats->GetSkillRank(
        (unsigned short)m_nSelected));
    m_btnPoints[m_nSelected].m_cText.m_cParams.SetText(sRank);
    CExoString sRemaining(m_nPointsRemaining);
    m_lblRemainingSelections.m_cText.m_cParams.SetText(sRemaining);
    OnEnterPointsButton(&m_btnPoints[m_nSelected]);
#ifdef _XBOX
    CSWGuiControl* pPlusButton = &m_lblPlus[m_nSelected];
#else
    CSWGuiControl* pPlusButton = &m_btnPlus[m_nSelected];
#endif
    pPlusButton->SetVisible(TRUE);
    pStats = m_pCreature->m_pStats;
    if (pStats->GetSkillRank((unsigned short)m_nSelected) ==
        m_aStartRank[m_nSelected])
    {
#ifdef _XBOX
        CSWGuiControl* pMinusButton = &m_lblMinus[m_nSelected];
        pMinusButton->SetVisible(FALSE);
    }
    HilightArrow(&m_lblMinus[m_nSelected]);
#else
        CSWGuiControl* pMinusButton = &m_btnMinus[m_nSelected];
        pMinusButton->SetVisible(FALSE);
        m_btnMinus[m_nSelected].SetActive(FALSE);
    }
#endif
}
// PC 0x00767CF0 GOG 0x00767B10 Xbox 0x001428D0
void CSWGuiSkillsCharGen::OnPlusButton()
{
    BOOL bEnoughPoints = FALSE;
    BOOL bBelowMaxRank = FALSE;

    unsigned long nWarning = 0;
    switch (m_nSelected)
    {
    case CSWRules::SKILL_PERSUADE:
        if (!m_bAllSkills)
            nWarning = STRREF_PERSUADE_MAIN_CHARACTER_ONLY;
        break;
    case CSWRules::SKILL_TREAT_INJURY:
    case CSWRules::SKILL_STEALTH:
        {
            BOOL bDroidException = FALSE;
            if (m_nSelected == CSWRules::SKILL_STEALTH &&
                m_pCreature->GetServerCreature() != NULL &&
                m_pCreature->GetServerCreature()->GetTag().CompareNoCase("g0t0"))
            {
                bDroidException = TRUE;
            }
            if (m_bDroid && !bDroidException)
                nWarning = STRREF_DROID_SKILL_UNAVAILABLE;
        }
        break;
    }
    if (nWarning != 0)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetCallback(NULL, NULL, NULL);
        pMessageBox->SetMessage(nWarning);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        return;
    }

    int nMaxRank = m_pCreature->GetStats()->GetLevel() + 3;
    int nSkill = m_nSelected;
    BOOL bClassSkill = IsClassSkill(nSkill);
    if (!bClassSkill)
    {
        nMaxRank /= 2;
    }
    int nSkillPoints = GetCreature()->GetStats()->GetSkillPoints();
    nSkill = m_nSelected;
    if (nSkillPoints >= GetCreature()->GetStats()->GetSkillPointCostForSkillRank(
                                       nSkill, TRUE))
    {
        bEnoughPoints = TRUE;
    }
    nSkill = m_nSelected;
    CSWCCreature* pCreature = m_pCreature;
    if (pCreature->GetStats()->GetSkillRank(nSkill) <
        nMaxRank)
    {
        bBelowMaxRank = TRUE;
    }

    if (bBelowMaxRank != TRUE || bEnoughPoints != TRUE)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        CExoString sMessage;
        if (!bEnoughPoints)
        {
            sMessage = g_pTlkTable->GetSimpleString(STRREF_NOT_ENOUGH_SKILL_POINTS);
        }
        else if (!bBelowMaxRank)
        {
            if (bClassSkill)
            {
                sMessage = g_pTlkTable->GetSimpleString(STRREF_CLASS_SKILL_MAX_RANK);
            }
            else
            {
                sMessage = g_pTlkTable->GetSimpleString(
                    STRREF_CROSS_CLASS_SKILL_MAX_RANK);
            }
            g_pTlkTable->SetCustomToken(0, nMaxRank);
            g_pTlkTable->ParseStr(sMessage);
        }
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetCallback(NULL, NULL, NULL);
        pMessageBox->SetMessage(sMessage);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        return;
    }

    m_pCreature->GetStats()->IncreaseSkillRank(nSkill);
    m_nPointsRemaining = m_pCreature->GetStats()->m_nSkillPoints;
    CExoString sRank(m_pCreature->GetStats()->GetSkillRank(
        (unsigned short)m_nSelected));
    m_btnPoints[m_nSelected].m_cText.m_cParams.SetText(sRank);
    CExoString sRemaining(m_nPointsRemaining);
    m_lblRemainingSelections.m_cText.m_cParams.SetText(sRemaining);
    OnEnterPointsButton(&m_btnPoints[m_nSelected]);
#ifdef _XBOX
    m_lblMinus[m_nSelected].SetVisible(TRUE);
    if (m_pCreature->GetStats()->GetSkillRank((unsigned short)m_nSelected) ==
        nMaxRank)
    {
        m_lblPlus[m_nSelected].SetVisible(FALSE);
    }
    HilightArrow(&m_lblPlus[m_nSelected]);
#else
    m_btnMinus[m_nSelected].SetVisible(TRUE);
    if (m_pCreature->GetStats()->GetSkillRank((unsigned short)m_nSelected) ==
        nMaxRank)
    {
        m_btnPlus[m_nSelected].SetVisible(FALSE);
        m_btnPlus[m_nSelected].SetActive(FALSE);
    }
#endif
}
// PC 0x00768140 GOG 0x00767F60 Xbox 0x00142CA0
void CSWGuiSkillsCharGen::OnAcceptButton()
{
    if (m_nPointsRemaining > 0)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(TRUE);
        pMessageBox->SetMessage(STRREF_SKILL_POINTS_REMAINING);
        pMessageBox->SetCallback(
            this, (CSWGuiHandler)&CSWGuiSkillsCharGen::ConfirmAccept, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        return;
    }
    CompletePanel();
}
// PC 0x007681D0 GOG 0x00767FF0 Xbox 0x00142D30
void CSWGuiSkillsCharGen::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            HandleCancelButton();
            break;
        case GUIEVENT_DPAD_LEFT:
        case GUIEVENT_LEFT_STICK_LEFT:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            OnMinusButton();
            break;
        case GUIEVENT_DPAD_RIGHT:
        case GUIEVENT_LEFT_STICK_RIGHT:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            OnPlusButton();
            break;
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            OnAcceptButton();
            break;
        case GUIEVENT_Y_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            OnRecommendButton();
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x00766120 GOG 0x00765F60 Xbox 0x00140D40
void CSWGuiSkillsCharGen::OnEnterPointsButton(CSWGuiControl* pControl)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        BOOL bDisabled = FALSE;
        if (!m_bAllSkills)
        {
            CSWSkill* pSkill = &g_pRules->m_lstSkills[(unsigned short)i];
            BOOL bDroidException = FALSE;
            if (i == CSWSkill::SKILL_STEALTH &&
                m_pCreature->GetServerCreature()->GetTag().CompareNoCase("g0t0"))
            {
                bDroidException = TRUE;
            }
            if (!pSkill->m_bNPCCanUse ||
                (m_bDroid && !pSkill->m_bDroidCanUse && !bDroidException))
            {
                bDisabled = TRUE;
            }
        }

        if (pControl == &m_btnPoints[i])
        {
            m_nSelected = i;
            if (bDisabled)
            {
                m_btnPoints[i].m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
                m_lblSkill[i].m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
            }
            else
            {
                m_btnPoints[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
                m_lblSkill[i].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            }
        }
        else
        {
            if (bDisabled)
            {
                m_btnPoints[i].m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
                m_lblSkill[i].m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
            }
            else
            {
                m_btnPoints[i].m_cText.m_cParams.RestoreDefaultColor();
                m_lblSkill[i].m_cText.m_cParams.RestoreDefaultColor();
            }
        }
    }

    if (IsClassSkill((unsigned short)m_nSelected))
    {
        m_lblClassSkill.m_cText.m_cParams.SetStrRef(STRREF_CLASS_SKILL);
        m_lblClassSkill.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_BONUS);
    }
    else
    {
        m_lblClassSkill.m_cText.m_cParams.SetStrRef(STRREF_CROSS_CLASS_SKILL);
        m_lblClassSkill.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
    int nCost = pStats->GetSkillPointCostForSkillRank(
        (unsigned short)m_nSelected, TRUE);
    CExoString sCost(nCost);
    m_lblCostPoints.m_cText.m_cParams.SetText(sCost);
    SetDescription(m_sDescription[m_nSelected]);
    CSWGuiTextParams* pLabelParams = &m_lblSkill[m_nSelected].m_cText.m_cParams;
    pLabelParams->m_bPulsing = 1;
    CSWGuiTextParams* pButtonParams = &m_btnPoints[m_nSelected].m_cText.m_cParams;
    pButtonParams->m_bPulsing = 1;
    if (nCost == CSWCLevelUpStats::CLASS_SKILL_POINT_COST)
    {
        m_lblSkill[m_nSelected].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_BONUS);
        m_btnPoints[m_nSelected].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_BONUS);
    }
}
// PC 0x007663B0 GOG 0x007661F0 Xbox 0x00140FD0
void CSWGuiSkillsCharGen::ConfirmAccept(CSWGuiControl* pControl)
{
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->m_pMessageBox->m_bAccepted != 0)
    {
        CompletePanel();
    }
}
// PC 0x00766410 GOG 0x00766250 Xbox 0x00141030
void CSWGuiSkillsCharGen::OnRecommendButton()
{
    unsigned char nIndex = m_pCreature->GetStats()->GetNumClasses() - 1;
    unsigned char nClass = m_pCreature->GetStats()->GetClass(nIndex);
    unsigned char i;

    if (m_bLevelUp == 0)
    {
        m_pCreature->GetStats()->m_nSkillPoints = 0;
        m_pCreature->GetStats()->AddSkillPointsPerLevel();
        m_pCreature->GetStats()->ClearSkills();
        m_pCreature->GetStats()->UpdateAbilityModifiedSkillRanks();
    }
    else
    {
        CSWCLevelUpStats* pStats = m_pCreature->GetStats();
        unsigned short nPoints = m_nStartPoints;
        pStats->m_nSkillPoints = nPoints;
    }
    for (i = 0; i < g_pRules->m_nNumSkills; i++)
    {
        m_pCreature->GetStats()->SetSkillRankBase(i, m_aStartRank[i]);
    }
    m_pCreature->GetStats()->AddDefaultPackageSkills(nClass, m_bAllSkills);

    for (i = 0; i < g_pRules->m_nNumSkills; i++)
    {
        int nMaxRank = m_pCreature->GetStats()->GetLevel() + 3;
        if (!IsClassSkill(i))
        {
            nMaxRank /= 2;
        }
        {
            CExoString sRank(m_pCreature->GetStats()->GetSkillRank(i));
#ifdef _XBOX
            m_btnPoints[i].m_cText.m_cParams.SetText(sRank);
#else
            CSWGuiButton* pButton = &m_btnPoints[i];
            CSWGuiTextParams* pParams = &pButton->m_cText.m_cParams;
            pParams->SetText(sRank);
#endif
        }
#ifdef _XBOX
        if (m_bLevelUp != 0)
        {
            m_lblMinus[i].SetVisible(
                m_pCreature->GetStats()->GetSkillRank(i) != m_aStartRank[i]);
        }
        else
        {
            m_lblMinus[i].SetVisible(
                m_pCreature->GetStats()->GetSkillRank(i) != 0);
        }
        m_lblPlus[i].SetVisible(
            m_pCreature->GetStats()->GetSkillRank(i) != nMaxRank);
#else
        if (m_bLevelUp != 0)
        {
            m_btnMinus[i].SetVisible(
                m_pCreature->GetStats()->GetSkillRank(i) != m_aStartRank[i]);
        }
        else
        {
            m_btnMinus[i].SetVisible(
                m_pCreature->GetStats()->GetSkillRank(i) != 0);
        }
        m_btnPlus[i].SetVisible(
            m_pCreature->GetStats()->GetSkillRank(i) != nMaxRank);
#endif
        if (!m_bAllSkills)
        {
            CSWSkill* pSkill = &g_pRules->m_lstSkills[i];
            BOOL bDroidException = FALSE;
            if (i == CSWSkill::SKILL_STEALTH &&
                m_pCreature->GetServerCreature()->GetTag().CompareNoCase("g0t0"))
            {
                bDroidException = TRUE;
            }
            if (!pSkill->m_bNPCCanUse ||
                (m_bDroid && !pSkill->m_bDroidCanUse && !bDroidException))
            {
                m_lblSkill[i].m_cText.m_cParams.SetColor(
                    CGuiInGame::DISABLED_TEXT);
                m_btnPoints[i].m_cText.m_cParams.SetColor(
                    CGuiInGame::DISABLED_TEXT);
#ifdef _XBOX
                m_lblPlus[i].SetVisible(FALSE);
#else
                m_btnPlus[i].SetVisible(FALSE);
#endif
            }
        }
    }
    m_nPointsRemaining = m_pCreature->GetStats()->m_nSkillPoints;
    m_lblRemainingSelections.m_cText.m_cParams.SetText(m_nPointsRemaining);
    m_pCreature->GetStats()->UpdateAbilityModifiedSkillRanks();
}

// PC 0x00766800 GOG 0x00766640 Xbox 0x00141470
CSWGuiSkillsCharGen::CSWGuiSkillsCharGen(CSWGuiManager* pManager,
                                       CSWCCreature* pCreature, BOOL bLevelUp)
    : CSWGuiPanel(pManager)
{
    m_pCreature = pCreature;
    m_bLevelUp = bLevelUp;
#ifdef _XBOX
    m_bAllSkills = !bLevelUp ||
        (pCreature->GetServerCreature()->m_pStats->m_bIsPC &&
         g_pAppManager->GetServerExoApp() &&
         g_pAppManager->GetServerExoApp()->GetPartyTable() &&
         g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nControlledNPC == NPC_PLAYER);
#else
    CAppManager* pAppManager;
    m_bAllSkills = !bLevelUp ||
        (pCreature->GetServerCreature()->m_pStats->m_bIsPC &&
         (pAppManager = g_pAppManager)->GetServerExoApp() &&
         pAppManager->GetServerExoApp()->GetPartyTable() &&
         g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nControlledNPC == NPC_PLAYER);
#endif
    m_bDroid = m_pCreature->m_pStats->m_nRace == CSWRace::CRACE_DROID;
    unsigned char nClass = m_pCreature->m_pStats->GetClass(
        m_pCreature->m_pStats->GetNumClasses() - 1);
#ifdef _XBOX
    StartLoadFromLayout("SKCHRGEN_x");
#else
    StartLoadFromLayout("SKCHRGEN_p");
#endif
    InitControl(m_lblTitle, "MAIN_TITLE_LBL", TRUE);
    if (bLevelUp)
    {

        m_lblTitle.m_cText.m_cParams.SetStrRef(STRREF_LEVEL_UP);
    }
    InitControl(m_lblSubTitle, "SUB_TITLE_LBL", TRUE);
    InitControl(m_lblRemainingBox, "REMAINING_BOX_LBL", TRUE);
    InitControl(m_lblRemainingSelections, "REMAINING_SELECTIONS_LBL", TRUE);
    InitControl(m_lblSelectionsRemaining, "SELECTIONS_REMAINING_LBL", TRUE);
    InitControl(m_lblCost, "COST_LBL", TRUE);
    InitControl(m_lblCostPoints, "COST_POINTS_LBL", TRUE);
    InitControl(m_lblClassSkill, "CLASSSKL_LBL", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblAccept, "LBL_ACCEPT", TRUE);
    InitControl(m_lblRecommended, "LBL_RECOMMENDED", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
#else
    InitControl(m_btnAccept, "BTN_ACCEPT", TRUE);
    InitControl(m_btnRecommended, "BTN_RECOMMENDED", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[0], "COMPUTER_USE_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[0], "COMPUTER_USE_LBL", TRUE);
    InitControl(m_lblMinus[0], "COMPUTER_USE_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[0], "COMPUTER_USE_PLUS_LBL", TRUE);
    m_sDescription[0] = g_pRules->m_lstSkills[0].GetDescriptionText();
#else
    InitControl(m_btnPoints[0], "COMPUTER_USE_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[0], "COMPUTER_USE_LBL", TRUE);
    InitControl(m_btnMinus[0], "COM_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[0], "COM_PLUS_BTN", TRUE);
    m_sDescription[0] = g_pRules->m_lstSkills[0].GetDescriptionText();
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[1], "DEMOLITIONS_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[1], "DEMOLITIONS_LBL", TRUE);
    InitControl(m_lblMinus[1], "DEMOLITIONS_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[1], "DEMOLITIONS_PLUS_LBL", TRUE);
    m_sDescription[1] = g_pRules->m_lstSkills[1].GetDescriptionText();
#else
    InitControl(m_btnPoints[1], "DEMOLITIONS_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[1], "DEMOLITIONS_LBL", TRUE);
    InitControl(m_btnMinus[1], "DEM_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[1], "DEM_PLUS_BTN", TRUE);
    m_sDescription[1] = g_pRules->m_lstSkills[1].GetDescriptionText();
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[2], "STEALTH_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[2], "STEALTH_LBL", TRUE);
    InitControl(m_lblMinus[2], "STEALTH_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[2], "STEALTH_PLUS_LBL", TRUE);
    m_sDescription[2] = g_pRules->m_lstSkills[2].GetDescriptionText();
#else
    InitControl(m_btnPoints[2], "STEALTH_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[2], "STEALTH_LBL", TRUE);
    InitControl(m_btnMinus[2], "STE_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[2], "STE_PLUS_BTN", TRUE);
    m_sDescription[2] = g_pRules->m_lstSkills[2].GetDescriptionText();
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[4], "PERSUADE_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[4], "PERSUADE_LBL", TRUE);
    InitControl(m_lblMinus[4], "PERSUADE_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[4], "PERSUADE_PLUS_LBL", TRUE);
    m_sDescription[4] = g_pRules->m_lstSkills[4].GetDescriptionText();
#else
    InitControl(m_btnPoints[4], "PERSUADE_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[4], "PERSUADE_LBL", TRUE);
    InitControl(m_btnMinus[4], "PER_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[4], "PER_PLUS_BTN", TRUE);
    m_sDescription[4] = g_pRules->m_lstSkills[4].GetDescriptionText();
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[5], "REPAIR_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[5], "REPAIR_LBL", TRUE);
    InitControl(m_lblMinus[5], "REPAIR_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[5], "REPAIR_PLUS_LBL", TRUE);
    m_sDescription[5] = g_pRules->m_lstSkills[5].GetDescriptionText();
#else
    InitControl(m_btnPoints[5], "REPAIR_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[5], "REPAIR_LBL", TRUE);
    InitControl(m_btnMinus[5], "REP_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[5], "REP_PLUS_BTN", TRUE);
    m_sDescription[5] = g_pRules->m_lstSkills[5].GetDescriptionText();
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[6], "SECURITY_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[6], "SECURITY_LBL", TRUE);
    InitControl(m_lblMinus[6], "SECURITY_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[6], "SECURITY_PLUS_LBL", TRUE);
    m_sDescription[6] = g_pRules->m_lstSkills[6].GetDescriptionText();
#else
    InitControl(m_btnPoints[6], "SECURITY_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[6], "SECURITY_LBL", TRUE);
    InitControl(m_btnMinus[6], "SEC_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[6], "SEC_PLUS_BTN", TRUE);
    m_sDescription[6] = g_pRules->m_lstSkills[6].GetDescriptionText();
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[3], "AWARENESS_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[3], "AWARENESS_LBL", TRUE);
    InitControl(m_lblMinus[3], "AWARENESS_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[3], "AWARENESS_PLUS_LBL", TRUE);
    m_sDescription[3] = g_pRules->m_lstSkills[3].GetDescriptionText();
#else
    InitControl(m_btnPoints[3], "AWARENESS_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[3], "AWARENESS_LBL", TRUE);
    InitControl(m_btnMinus[3], "AWA_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[3], "AWA_PLUS_BTN", TRUE);
    m_sDescription[3] = g_pRules->m_lstSkills[3].GetDescriptionText();
#endif
#ifdef _XBOX
    InitControl(m_btnPoints[7], "TREAT_INJURY_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[7], "TREAT_INJURY_LBL", TRUE);
    InitControl(m_lblMinus[7], "TREAT_INJURY_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[7], "TREAT_INJURY_PLUS_LBL", TRUE);
    m_sDescription[7] = g_pRules->m_lstSkills[7].GetDescriptionText();
#else
    InitControl(m_btnPoints[7], "TREAT_INJURY_POINTS_BTN", TRUE);
    InitControl(m_lblSkill[7], "TREAT_INJURY_LBL", TRUE);
    InitControl(m_btnMinus[7], "TRE_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[7], "TRE_PLUS_BTN", TRUE);
    m_sDescription[7] = g_pRules->m_lstSkills[7].GetDescriptionText();
#endif
    StopLoadFromLayout();
#ifndef _XBOX
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent, static_cast<CSWGuiLabel*>(m_lbDescription.m_pProtoItem), 1.0f);
#else
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent, static_cast<CSWGuiLabel*>(m_lbDescription.m_pProtoItem));
#endif
    m_nSelected = 0;
    for (int i = 0; i < 8; i++)
    {
        m_btnPoints[i].AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiSkillsCharGen::OnEnterPointsButton);
        m_btnPoints[i].AddEvent(GUIEVENT_MOUSE_EXIT, this,
            (CSWGuiHandler)&CSWGuiSkillsCharGen::OnExitPointsButton);
        m_btnPoints[i].m_nIndex = i;
        CSWGuiTextParams* pSkillText;
        CSWGuiTextParams* pPointsText;
        if (m_pCreature->GetStats()->GetSkillPointCostForSkillRank(i, TRUE) !=
            CSWCLevelUpStats::CLASS_SKILL_POINT_COST)
        {
            pSkillText = &m_lblSkill[i].m_cText.m_cParams;
            pSkillText->SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
            pPointsText = &m_btnPoints[i].m_cText.m_cParams;
            pPointsText->SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
        }
        else
        {
            pSkillText = &m_lblSkill[i].m_cText.m_cParams;
            pSkillText->SetDefaultColor(CGuiInGame::COLOR_NEW_BONUS);
            pPointsText = &m_btnPoints[i].m_cText.m_cParams;
            pPointsText->SetDefaultColor(CGuiInGame::COLOR_NEW_BONUS);
        }
        if (!m_bLevelUp)
        {
            m_pCreature->GetStats()->SetSkillRankBase(i, 0);
            CSWCLevelUpStats* pStats = m_pCreature->GetStats();
            if ((unsigned short)i < g_pRules->m_nNumSkills)
            {
                pStats->SkillRank(i) = 0;
            }
        }
        m_aStartRank[i] = m_pCreature->GetStats()->GetSkillRank(i);
        {
            CExoString sRank(m_aStartRank[i]);
            pPointsText->SetText(sRank);
        }
#ifdef _XBOX
        m_lblMinus[i].SetVisible(FALSE);
        m_lblMinus[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
#endif
        int nMaxRank = GetCreature()->GetStats()->GetLevel() + CSWCLevelUpStats::SKILL_RANK_LEVEL_BONUS;
        if (!IsClassSkill(i))
        {
            nMaxRank /= 2;
        }
#ifdef _XBOX
        if (m_pCreature->GetStats()->GetSkillRank(i) == nMaxRank)
        {
            m_lblPlus[i].SetVisible(FALSE);
        }
        m_lblPlus[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
#else
        if (m_bLevelUp)
        {
            int nRank = m_pCreature->GetStats()->GetSkillRank(i);
            m_btnMinus[i].SetVisible(nRank != m_aStartRank[i]);
        }
        else
        {
            m_btnMinus[i].SetVisible(m_pCreature->GetStats()->GetSkillRank(i) != 0);
        }
        m_btnPlus[i].SetVisible(m_pCreature->GetStats()->GetSkillRank(i) != nMaxRank);
        m_btnMinus[i].SetFocusable(FALSE);
        m_btnPlus[i].SetFocusable(FALSE);
        m_btnMinus[i].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiSkillsCharGen::OnMinusButtonPushed);
        m_btnPlus[i].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiSkillsCharGen::OnPlusButtonPushed);
#endif
        if (!m_bAllSkills)
        {
            CSWSkill* pSkill = &g_pRules->m_lstSkills[(unsigned short)i];
            BOOL bDroidException = FALSE;
            if (i == CSWSkill::SKILL_STEALTH &&
                m_pCreature->GetServerCreature()->GetTag().CompareNoCase("g0t0"))
            {
                bDroidException = TRUE;
            }
            if (!pSkill->m_bNPCCanUse ||
                (m_bDroid && !pSkill->m_bDroidCanUse && !bDroidException))
            {
                pSkillText->SetColor(CGuiInGame::DISABLED_TEXT);
                pPointsText->SetColor(CGuiInGame::DISABLED_TEXT);
#ifdef _XBOX
                m_lblPlus[i].SetVisible(FALSE);
#else
                m_btnPlus[i].SetVisible(FALSE);
#endif
            }
        }
    }
#ifndef _XBOX
    m_btnAccept.SetFocusable(FALSE);
    m_btnAccept.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
    m_btnRecommended.SetFocusable(FALSE);
    m_btnRecommended.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiPanel::OnYButtonPressed);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
#endif
    m_pCreature->GetStats()->AddSkillPointsPerLevel();
    m_nStartPoints = m_nPointsRemaining = m_pCreature->GetStats()->GetSkillPoints();
    m_lblRemainingSelections.m_cText.m_cParams.SetText(m_nPointsRemaining);
    SetActiveControl(&m_btnPoints[m_nSelected], FALSE);
}
// PC 0x00765E00 GOG 0x00765DF0 Xbox 0x00140650
void CSWGuiSkillsCharGen::SetDescription(const CExoString& sDescription)
{

    m_lblDescription.m_cText.m_cParams.SetText(sDescription);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sDescription.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
#ifdef _XBOX
    m_lblRanalog.SetVisible(m_lbDescription.IsOversized());
#endif
}
// PC 0x00765EC0 GOG 0x00765EB0 Xbox 0x00140760
BOOL CSWGuiSkillsCharGen::IsClassSkill(unsigned short nSkill)
{
    int nClass;

    if (m_pCreature->m_pStats->HasClassSkillFeat(nSkill))
    {
        return TRUE;
    }
    for (int i = 0; i < m_pCreature->m_pStats->m_nClassCount; i++)
    {
        nClass = m_pCreature->m_pStats->GetClass(i);
        if (g_pRules->m_lstClasses[(unsigned char)nClass]
                .IsSkillClassSkill(nSkill))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00765F50 GOG 0x00765B10 Xbox 0x001408A0
CSWGuiSkillsCharGen::~CSWGuiSkillsCharGen()
{
    m_lbDescription.ClearItems();
}

// Dead code: not in the PC executable
void CSWGuiSkillsCharGen::CompletePanel()
{
    m_pManager->PopModalPanel();
    m_pParentPanel->SetVisible(TRUE);
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
    if (m_bLevelUp != 0)
    {
        static_cast<CSWGuiLevelUpPanel*>(m_pParentPanel)->SkillSelectionCompleted();
        return;
    }
    static_cast<CSWGuiCustomPanel*>(m_pParentPanel)->SkillCreationCompleted();
}

#ifdef _XBOX

void CSWGuiSkillsCharGen::Draw(float fElapsed)  // Xbox 0x001407F0
{
    int nCount = m_lArrowHilights.num;

    for (int i = nCount - 1; i >= 0; i--)
    {
        m_lArrowHilights[i].m_fTimeLeft -= fElapsed;
        if (m_lArrowHilights[i].m_fTimeLeft <= 0.0f)
        {
            m_lArrowHilights[i].m_pLabel->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
            m_lArrowHilights.DelIndex(i);
        }
    }
    CSWGuiPanel::Draw(fElapsed);
}

void CSWGuiSkillsCharGen::HilightArrow(CSWGuiLabel* pLabel)  // Xbox 0x001413C0
{
    int nCount = m_lArrowHilights.num;

    for (int i = 0; i < nCount; i++)
    {
        if (m_lArrowHilights[i].m_pLabel == pLabel)
        {
            m_lArrowHilights[i].m_fTimeLeft = 0.25f;
            return;
        }
    }
    m_lArrowHilights.SetSize(nCount + 1);
    m_lArrowHilights[nCount].m_pLabel = pLabel;
    m_lArrowHilights[nCount].m_fTimeLeft = 0.25f;
    pLabel->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
}
#endif

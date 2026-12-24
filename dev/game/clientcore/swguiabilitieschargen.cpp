#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "nwclass.h"
#include "nwccreaturestats.h"
#include "swguiabilitieschargen.h"
#include "swguiingame.h"
#include "nwccreature.h"
#include "swguiportrait.h"
#include "clientexoappinternal.h"
// PC 0x00768ED0 GOG 0x00768D10 Xbox 0x00143D30
CSWGuiAbilitiesCharGen::CSWGuiAbilitiesCharGen(CSWGuiManager* pManager,
                                               CSWCCreature* pCreature,
                                               BOOL bLevelUp)
    : CSWGuiPanel(pManager)
{
    STR_RES strRes;

    m_bLevelUp = bLevelUp;
    m_pCreature = pCreature;
#ifdef _XBOX
    StartLoadFromLayout("ABCHRGEN_x");
#else
    StartLoadFromLayout("ABCHRGEN_p");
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
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
#ifdef _XBOX
    InitControl(m_lblAbilityMod, "LBL_ABILITY_MOD", TRUE);
    InitControl(m_lblModifier, "LBL_MODIFIER", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblAccept, "LBL_ACCEPT", TRUE);
    InitControl(m_lblRecommended, "LBL_RECOMMENDED", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
#endif
#ifdef _XBOX
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
#else
    InitControl(m_btnAccept, "BTN_ACCEPT", TRUE);
    InitControl(m_btnRecommended, "BTN_RECOMMENDED", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
#endif

#ifdef _XBOX
    InitControl(m_btnPoints[0], "STR_POINTS_BTN", TRUE);
    InitControl(m_lblScore[0], "STR_LBL", TRUE);
    InitControl(m_lblMinus[0], "STR_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[0], "STR_PLUS_LBL", TRUE);
#else
    InitControl(m_btnPoints[0], "STR_POINTS_BTN", TRUE);
    InitControl(m_lblScore[0], "STR_LBL", TRUE);
    InitControl(m_btnMinus[0], "STR_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[0], "STR_PLUS_BTN", TRUE);
    InitControl(m_alblBonus[0], "LBL_BONUS_STR", TRUE);
#endif
    m_aDescriptionStrRef[0] = STRREF_STRENGTH_DESC;
#ifdef _XBOX
    InitControl(m_btnPoints[1], "DEX_POINTS_BTN", TRUE);
    InitControl(m_lblScore[1], "DEX_LBL", TRUE);
    InitControl(m_lblMinus[1], "DEX_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[1], "DEX_PLUS_LBL", TRUE);
#else
    InitControl(m_btnPoints[1], "DEX_POINTS_BTN", TRUE);
    InitControl(m_lblScore[1], "DEX_LBL", TRUE);
    InitControl(m_btnMinus[1], "DEX_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[1], "DEX_PLUS_BTN", TRUE);
    InitControl(m_alblBonus[1], "LBL_BONUS_DEX", TRUE);
#endif
    m_aDescriptionStrRef[1] = STRREF_DEXTERITY_DESC;
#ifdef _XBOX
    InitControl(m_btnPoints[2], "CON_POINTS_BTN", TRUE);
    InitControl(m_lblScore[2], "CON_LBL", TRUE);
    InitControl(m_lblMinus[2], "CON_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[2], "CON_PLUS_LBL", TRUE);
#else
    InitControl(m_btnPoints[2], "CON_POINTS_BTN", TRUE);
    InitControl(m_lblScore[2], "CON_LBL", TRUE);
    InitControl(m_btnMinus[2], "CON_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[2], "CON_PLUS_BTN", TRUE);
    InitControl(m_alblBonus[2], "LBL_BONUS_CON", TRUE);
#endif
    m_aDescriptionStrRef[2] = STRREF_CONSTITUTION_DESC;
#ifdef _XBOX
    InitControl(m_btnPoints[3], "WIS_POINTS_BTN", TRUE);
    InitControl(m_lblScore[3], "WIS_LBL", TRUE);
    InitControl(m_lblMinus[3], "WIS_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[3], "WIS_PLUS_LBL", TRUE);
#else
    InitControl(m_btnPoints[3], "WIS_POINTS_BTN", TRUE);
    InitControl(m_lblScore[3], "WIS_LBL", TRUE);
    InitControl(m_btnMinus[3], "WIS_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[3], "WIS_PLUS_BTN", TRUE);
    InitControl(m_alblBonus[3], "LBL_BONUS_WIS", TRUE);
#endif
    m_aDescriptionStrRef[3] = STRREF_WISDOM_DESC;
#ifdef _XBOX
    InitControl(m_btnPoints[4], "INT_POINTS_BTN", TRUE);
    InitControl(m_lblScore[4], "INT_LBL", TRUE);
    InitControl(m_lblMinus[4], "INT_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[4], "INT_PLUS_LBL", TRUE);
#else
    InitControl(m_btnPoints[4], "INT_POINTS_BTN", TRUE);
    InitControl(m_lblScore[4], "INT_LBL", TRUE);
    InitControl(m_btnMinus[4], "INT_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[4], "INT_PLUS_BTN", TRUE);
    InitControl(m_alblBonus[4], "LBL_BONUS_INT", TRUE);
#endif
    m_aDescriptionStrRef[4] = STRREF_INTELLIGENCE_DESC;
#ifdef _XBOX
    InitControl(m_btnPoints[5], "CHA_POINTS_BTN", TRUE);
    InitControl(m_lblScore[5], "CHA_LBL", TRUE);
    InitControl(m_lblMinus[5], "CHA_MINUS_LBL", TRUE);
    InitControl(m_lblPlus[5], "CHA_PLUS_LBL", TRUE);
#else
    InitControl(m_btnPoints[5], "CHA_POINTS_BTN", TRUE);
    InitControl(m_lblScore[5], "CHA_LBL", TRUE);
    InitControl(m_btnMinus[5], "CHA_MINUS_BTN", TRUE);
    InitControl(m_btnPlus[5], "CHA_PLUS_BTN", TRUE);
    InitControl(m_alblBonus[5], "LBL_BONUS_CHA", TRUE);
#endif
    m_aDescriptionStrRef[5] = STRREF_CHARISMA_DESC;
#ifndef _XBOX
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
#endif
    InitControl(m_lblPortrait, "LBL_PORTRAIT", TRUE);
    StopLoadFromLayout();
    m_vScoreTextColor = m_lblScore[0].m_cText.m_cParams.m_vColor;
    m_vScoreTextHighlightColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    m_vScoreBorderColor = m_lblScore[0].m_cBorder.m_cParams.m_vColor;
    m_vScoreBorderHighlightColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
#ifdef _XBOX
    m_vPlusBorderColor = m_lblPlus[0].m_cBorder.m_cParams.m_vColor;
#else
    m_vPlusBorderColor = m_btnPlus[0].m_cBorder.m_cParams.m_vColor;
#endif
    m_vPlusBorderHighlightColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    if (m_bLevelUp)
    {
        CSWSCreature* pServerCreature = m_pCreature->GetServerCreature();
        if (pServerCreature != NULL)
        {
            CSWSCreatureStats* pStats = pServerCreature->m_pStats;
            unsigned char nStrength = pStats->m_nStrengthBase;
            m_aScore[0] = nStrength;
            CSWSCreatureStats* pDexterityStats = pServerCreature->m_pStats;
            m_aScore[1] = pDexterityStats->m_nDexterityBase;
            CSWSCreatureStats* pConstitutionStats = pServerCreature->m_pStats;
            m_aScore[2] = pConstitutionStats->m_nConstitutionBase;
            CSWSCreatureStats* pWisdomStats = pServerCreature->m_pStats;
            m_aScore[3] = pWisdomStats->m_nWisdomBase;
            CSWSCreatureStats* pIntelligenceStats = pServerCreature->m_pStats;
            m_aScore[4] = pIntelligenceStats->m_nIntelligenceBase;
            CSWSCreatureStats* pCharismaStats = pServerCreature->m_pStats;
            m_aScore[5] = pCharismaStats->m_nCharismaBase;
        }
        else
        {
            unsigned char nStrength = m_pCreature->GetStats()->m_aAbilities[0];
            m_aScore[0] = nStrength;
            m_aScore[1] = m_pCreature->GetStats()->m_aAbilities[1];
            m_aScore[2] = m_pCreature->GetStats()->m_aAbilities[2];
            m_aScore[3] = m_pCreature->GetStats()->m_aAbilities[4];
            m_aScore[4] = m_pCreature->GetStats()->m_aAbilities[3];
            m_aScore[5] = m_pCreature->GetStats()->m_aAbilities[5];
        }
        m_aMinimumScore[0] = m_aScore[0];
        m_aMinimumScore[1] = m_aScore[1];
        m_aMinimumScore[2] = m_aScore[2];
        m_aMinimumScore[3] = m_aScore[3];
        m_aMinimumScore[4] = m_aScore[4];
        m_aMinimumScore[5] = m_aScore[5];
    }
    else
    {
        unsigned char nStrength = m_pCreature->GetStats()->m_aAbilities[0];
            m_aScore[0] = nStrength;
        m_aScore[1] = m_pCreature->GetStats()->m_aAbilities[1];
        m_aScore[2] = m_pCreature->GetStats()->m_aAbilities[2];
        m_aScore[3] = m_pCreature->GetStats()->m_aAbilities[4];
        m_aScore[4] = m_pCreature->GetStats()->m_aAbilities[3];
        m_aScore[5] = m_pCreature->GetStats()->m_aAbilities[5];
    }
    for (int i = 0; i < 6; i++)
    {
        m_btnPoints[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiAbilitiesCharGen::OnEnterPointsButton);
        m_btnPoints[i].AddEvent(
            GUIEVENT_MOUSE_EXIT, this,
            (CSWGuiHandler)&CSWGuiAbilitiesCharGen::OnExitPointsButton);
        {
            CExoString sScore(m_aScore[i]);
            m_btnPoints[i].m_cText.m_cParams.SetText(sScore);
        }
        m_btnPoints[i].m_nIndex = i;
#ifdef _XBOX
        m_lblMinus[i].SetVisible(FALSE);
        m_lblMinus[i].m_cBorder.m_cParams.m_vColor = m_vPlusBorderColor;
        m_lblPlus[i].m_cBorder.m_cParams.m_vColor = m_vPlusBorderColor;
#else
        if (m_bLevelUp)
        {
            m_btnMinus[i].SetVisible(FALSE);
        }
        else
        {
            m_btnMinus[i].SetVisible(m_aScore[i] != 8);
            m_btnPlus[i].SetVisible(m_aScore[i] != 18);
        }
        m_btnMinus[i].SetFocusable(FALSE);
        m_btnPlus[i].SetFocusable(FALSE);
        m_btnMinus[i].AddEvent(
            GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiAbilitiesCharGen::OnMinusButtonPushed);
        m_btnPlus[i].AddEvent(
            GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiAbilitiesCharGen::OnPlusButtonPushed);
        CExoString sBonus;
        CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
        int nModifier = pStats->CalcStatModifier((unsigned char)m_aScore[i]);
        if (nModifier < 0)
        {
            CExoString sNegative(nModifier);
            sBonus = sNegative;
        }
        else if (nModifier == 0)
        {
            sBonus = "-";
        }
        else if (nModifier > 0)
        {
            sBonus = CExoString("+") + CExoString(nModifier);
        }
        m_alblBonus[i].m_cText.m_cParams.SetText(sBonus);
#endif
    }
#ifndef _XBOX
    m_btnAccept.SetFocusable(FALSE);
    m_btnAccept.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
    m_btnRecommended.SetFocusable(FALSE);
    m_btnRecommended.AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiPanel::OnYButtonPressed);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
#endif
    if (m_bLevelUp)
    {
        if (m_pCreature->m_pStats->GetLevel() % 4 == 0)
        {
            m_nPointsRemaining = 1;
        }
        else
        {
            m_nPointsRemaining = 0;
        }
#ifdef _XBOX
        m_lblSelectionsRemaining.m_cText.m_cParams.SetText("Points Remaining");
#else
        m_lblSelectionsRemaining.m_cText.m_cParams.SetStrRef(STRREF_REMAINING_POINTS);
#endif
    }
    else
    {
        CSWCCreatureStats* pStats = m_pCreature->m_pStats;
        m_nPointsRemaining = pStats->m_nCreationStage;
    }
    m_lblRemainingSelections.m_cText.m_cParams.SetText(m_nPointsRemaining);
#ifndef _XBOX
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDescription.m_pProtoItem, 1.0f);
#else
    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent, (CSWGuiLabel*)m_lbDescription.m_pProtoItem);
#endif
    SetActiveControl(&m_btnPoints[0], FALSE);
    m_nSelected = 0;
    SetPortraitImage(&m_lblPortrait, m_pCreature->GetPortrait(FALSE));
}
// PC 0x00768320 GOG 0x007683A0 Xbox 0x00142F10
void CSWGuiAbilitiesCharGen::OnPanelAdded()
{
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    g_pAppManager->m_pClientExoApp->ShowTutorialWindow(TUTORIAL_ENTER_ATTRIBUTE_SCREEN, OBJECT_INVALID,
                                                       OBJECT_INVALID, 0);
}
// PC 0x00768350 GOG 0x007683D0 Xbox 0x00142F30
void CSWGuiAbilitiesCharGen::HandleCancelButton()
{
    if (m_pParentPanel != NULL)
    {
        m_pManager->PopModalPanel();
        m_pParentPanel->SetVisible(TRUE);
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        if (m_bLevelUp)
        {
            static_cast<CSWGuiLevelUpPanel*>(m_pParentPanel)
                ->CancelledByChild();
        }
        else
        {
            m_pCreature->m_pStats->m_nCreationStage = 30;
            static_cast<CSWGuiCustomPanel*>(m_pParentPanel)->CancelledByChild();
        }
    }
}
// PC 0x007683B0 GOG 0x00768430 Xbox 0x00142F90
void CSWGuiAbilitiesCharGen::OnExitPointsButton(CSWGuiControl* pControl)
{
    CSWGuiTextParams* pLabelParams;
    CSWGuiTextParams* pButtonParams;

    pLabelParams = &m_lblScore[pControl->m_nIndex].m_cText.m_cParams;
    pLabelParams->m_bPulsing = 0;
    pButtonParams = &m_btnPoints[pControl->m_nIndex].m_cText.m_cParams;
    pButtonParams->m_bPulsing = 0;
}
// PC 0x007683E0 GOG 0x00768140 Xbox 0x00142E80
int CSWGuiAbilitiesCharGen::DetermineCostToDecreaseScore(int nScore)
{
    if (m_bLevelUp)
    {
        return -1;
    }
    if (nScore <= 14 && nScore > 8)
    {
        return -1;
    }
    if (nScore >= 15 && nScore <= 16)
    {
        return -2;
    }
    if (nScore < 17)
    {
        return 0;
    }
    return -3;
}
// PC 0x00768430 GOG 0x00768190 Xbox 0x00142ED0
int CSWGuiAbilitiesCharGen::DetermineCostToIncreaseScore(int nScore)
{
    if (m_bLevelUp)
    {
        return 1;
    }
    if (nScore > 15)
    {
        return 3;
    }
    return (nScore > 13) + 1;
}
// PC 0x0076A350 GOG 0x0076A170 Xbox 0x00144E20
void CSWGuiAbilitiesCharGen::OnMinusButton()
{
#ifdef _XBOX
    if (m_bLevelUp && m_aScore[m_nSelected] == m_aMinimumScore[m_nSelected])
    {
        return;
    }
    if (!m_bLevelUp && m_aScore[m_nSelected] == 8)
#else
    int nScore = m_aScore[m_nSelected];

    if (m_bLevelUp && nScore == m_aMinimumScore[m_nSelected])
    {
        return;
    }
    if (!m_bLevelUp && nScore == 8)
#endif
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(STRREF_SCORE_BELOW_MINIMUM);
        pMessageBox->SetCallback(NULL, NULL, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        return;
    }
#ifdef _XBOX
    if (m_aScore[m_nSelected] > 8)
    {
        m_nPointsRemaining -= DetermineCostToDecreaseScore(m_aScore[m_nSelected]);
        m_aScore[m_nSelected]--;
    }
#else
    if (nScore > 8)
    {
        m_nPointsRemaining -= DetermineCostToDecreaseScore(nScore);
        m_aScore[m_nSelected]--;
    }
#endif

    CExoString sScore(m_aScore[m_nSelected]);
    m_btnPoints[m_nSelected].m_cText.m_cParams.SetText(sScore);
#ifndef _XBOX
    CExoString sBonus;
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
    int nModifier = pStats->CalcStatModifier((unsigned char)m_aScore[m_nSelected]);
    if (nModifier < 0)
    {
        CExoString sNegative(nModifier);
        sBonus = sNegative;
    }
    else if (nModifier == 0)
    {
        sBonus = "-";
    }
    else if (nModifier > 0)
    {
        sBonus = CExoString("+") + CExoString(nModifier);
    }
    m_alblBonus[m_nSelected].m_cText.m_cParams.SetText(sBonus);
#endif
    CExoString sRemaining(m_nPointsRemaining);
    m_lblRemainingSelections.m_cText.m_cParams.SetText(sRemaining);
    OnEnterPointsButton(&m_btnPoints[m_nSelected]);
    if ((m_bLevelUp &&
         m_aScore[m_nSelected] == m_aMinimumScore[m_nSelected]) ||
        (!m_bLevelUp && m_aScore[m_nSelected] == 8))
    {
#ifdef _XBOX
        m_lblMinus[m_nSelected].SetVisible(FALSE);
    }
    m_lblPlus[m_nSelected].SetVisible(TRUE);
    HilightArrow(&m_lblMinus[m_nSelected]);
#else
        m_btnMinus[m_nSelected].SetVisible(FALSE);
        m_btnMinus[m_nSelected].SetActive(FALSE);
    }
    m_btnPlus[m_nSelected].SetVisible(TRUE);
#endif
}
// PC 0x0076A650 GOG 0x0076A470 Xbox 0x00144FE0
void CSWGuiAbilitiesCharGen::OnPlusButton()
{
    int nRemaining = m_nPointsRemaining;

    if (nRemaining > 0)
    {
        BOOL bLevelUp = m_bLevelUp;

        if (bLevelUp || m_aScore[m_nSelected] != 18)
        {
            int nScore = m_aScore[m_nSelected];
            int nCost = DetermineCostToIncreaseScore(nScore);
            if (nRemaining - nCost >= 0 && (bLevelUp || nScore < 18))
            {
                m_nPointsRemaining =
                    nRemaining - DetermineCostToIncreaseScore(nScore);
                m_aScore[m_nSelected]++;
            }

            CExoString sScore(m_aScore[m_nSelected]);
            m_btnPoints[m_nSelected].m_cText.m_cParams.SetText(sScore);
#ifndef _XBOX
            CExoString sBonus;
            CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
            int nModifier = pStats->CalcStatModifier((unsigned char)m_aScore[m_nSelected]);
            if (nModifier < 0)
            {
                CExoString sNegative(nModifier);
                sBonus = sNegative;
            }
            else if (nModifier == 0)
            {
                sBonus = "-";
            }
            else if (nModifier > 0)
            {
                sBonus = CExoString("+") + CExoString(nModifier);
            }
            m_alblBonus[m_nSelected].m_cText.m_cParams.SetText(sBonus);
#endif
            CExoString sRemaining(m_nPointsRemaining);
            m_lblRemainingSelections.m_cText.m_cParams.SetText(sRemaining);
            OnEnterPointsButton(&m_btnPoints[m_nSelected]);
            if (!m_bLevelUp)
            {
                if (m_aScore[m_nSelected] == 18)
                {
#ifdef _XBOX
                    m_lblPlus[m_nSelected].SetVisible(FALSE);
                }
            }
            m_lblMinus[m_nSelected].SetVisible(TRUE);
            HilightArrow(&m_lblPlus[m_nSelected]);
#else
                    m_btnPlus[m_nSelected].SetVisible(FALSE);
                    m_btnPlus[m_nSelected].SetActive(FALSE);
                }
            }
            m_btnMinus[m_nSelected].SetVisible(TRUE);
#endif
        }
        else
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetMessage(STRREF_SCORE_ABOVE_MAXIMUM);
            pMessageBox->SetCallback(NULL, NULL, NULL);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
}
// PC 0x0076A960 GOG 0x0076A780 Xbox 0x001451B0
void CSWGuiAbilitiesCharGen::HandleInputEvent(int nEvent, int nState)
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
            if (m_nPointsRemaining > 0 || !m_bLevelUp)
            {
                OnRecommendButton();
            }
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
// PC 0x007686D0 GOG 0x007681D0 Xbox 0x001432F0
CSWGuiAbilitiesCharGen::~CSWGuiAbilitiesCharGen()
{
    m_lbDescription.ClearItems();
}
// PC 0x007688A0 GOG 0x007686E0 Xbox 0x001437E0
void CSWGuiAbilitiesCharGen::OnEnterPointsButton(CSWGuiControl* pControl)
{
    int i;

    for (i = 0; i < 6; i++)
    {
        if (pControl == &m_btnPoints[i])
        {
            m_nSelected = i;
            m_btnPoints[i].m_cText.m_cParams.SetColor(m_vScoreTextHighlightColor);
            m_lblScore[i].m_cText.m_cParams.SetColor(m_vScoreTextHighlightColor);
        }
        else
        {
            m_btnPoints[i].m_cText.m_cParams.SetColor(m_vScoreTextColor);
            m_lblScore[i].m_cText.m_cParams.SetColor(m_vScoreTextColor);
        }
    }

    int nScore = m_aScore[m_nSelected];
    CExoString sCost(DetermineCostToIncreaseScore(nScore));
    CExoString sModifier;
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
    int nModifier =
        pStats->CalcStatModifier((unsigned char)m_aScore[m_nSelected]);

    if (nModifier < 0)
    {
        CExoString sNegative(nModifier);
        sModifier = sNegative;
    }
    else if (nModifier == 0)
    {
        sModifier = "-";
    }
    else if (nModifier > 0)
    {
        sModifier = CExoString("+") + CExoString(nModifier);
    }

    m_lblCostPoints.m_cText.m_cParams.SetText(sCost);
#ifdef _XBOX
    m_lblAbilityMod.m_cText.m_cParams.SetText(sModifier);
#endif
    SetDescription(m_aDescriptionStrRef[m_nSelected]);
    CSWGuiTextParams* pLabelParams = &m_lblScore[m_nSelected].m_cText.m_cParams;
    pLabelParams->m_bPulsing = 1;
    CSWGuiTextParams* pButtonParams =
        &m_btnPoints[m_nSelected].m_cText.m_cParams;
    pButtonParams->m_bPulsing = 1;
}
// PC 0x00768AE0 GOG 0x00768920 Xbox 0x001439E0
void CSWGuiAbilitiesCharGen::OnAcceptButton()
{
    if (m_nPointsRemaining > 0)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
#ifdef _XBOX
        pMessageBox->SetMessage(STRREF_SPEND_ALL_POINTS_XBOX);
#else
        pMessageBox->SetMessage(STRREF_SPEND_ALL_POINTS);
#endif
        pMessageBox->SetCallback(NULL, NULL, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    else
    {
        CompletePanel();
    }
}
// PC 0x00768470 GOG 0x00768460 Xbox 0x00142FC0
void CSWGuiAbilitiesCharGen::CompletePanel()
{
    if (m_bLevelUp)
    {
        static_cast<CSWGuiLevelUpPanel*>(m_pParentPanel)
            ->NewAbilityScores(m_aScore[0], m_aScore[5], m_aScore[4],
                               m_aScore[3], m_aScore[2], m_aScore[1],
                               m_nPointsRemaining);
    }
    else
    {
        m_pCreature->m_pStats->SetSTRBase(m_aScore[0]);
        m_pCreature->m_pStats->SetCHABase(m_aScore[5]);
        m_pCreature->m_pStats->SetINTBase(m_aScore[4]);
        m_pCreature->m_pStats->SetWISBase(m_aScore[3]);
        m_pCreature->m_pStats->SetCONBase(m_aScore[2]);
        m_pCreature->m_pStats->SetDEXBase(m_aScore[1], TRUE);
        m_pCreature->m_pStats->m_nCreationStage = 0;
    }
    m_pManager->PopModalPanel();
    m_pParentPanel->SetVisible(TRUE);
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
    if (m_bLevelUp)
    {
        static_cast<CSWGuiLevelUpPanel*>(m_pParentPanel)
            ->AbilitySelectionCompleted();
    }
    else
    {
        static_cast<CSWGuiCustomPanel*>(m_pParentPanel)
            ->AbilityCreationCompleted();
    }
}

// PC 0x007685A0 GOG 0x00768590 Xbox 0x001430F0
void CSWGuiAbilitiesCharGen::SetDescription(unsigned long nStrRef)
{
    STR_RES strRes;

    g_pTlkTable->Fetch(nStrRef, strRes);
    m_lblDescription.m_cText.m_cParams.SetText(strRes.m_sString);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (strRes.m_sString.GetLength() > 0)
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
// PC 0x00768B40 GOG 0x00768980 Xbox 0x00143A40
void CSWGuiAbilitiesCharGen::OnRecommendButton()
{
    CSWClass* pClass;
    int i;

    if (m_bLevelUp)
    {
        unsigned char nLevel = m_pCreature->m_pStats->GetNumClasses() - 1;
        unsigned char nClass = m_pCreature->m_pStats->GetClass(nLevel);
        pClass = &g_pRules->m_lstClasses[nClass];
        switch (pClass->m_nPrimaryAbility)
        {
        case 0:
            m_aScore[0]++;
            break;
        case 3:
            m_aScore[4]++;
            break;
        case 5:
            m_aScore[5]++;
            break;
        case 4:
            m_aScore[3]++;
            break;
        case 1:
            m_aScore[1]++;
            break;
        case 2:
            m_aScore[2]++;
            break;
        }
    }
    else
    {
        unsigned char nLevel = m_pCreature->m_pStats->GetNumClasses() - 1;
        unsigned char nClass = m_pCreature->m_pStats->GetClass(nLevel);
        pClass = &g_pRules->m_lstClasses[nClass];
        m_aScore[0] = pClass->GetStrength();
        m_aScore[1] = pClass->GetDexterity();
        m_aScore[2] = pClass->GetConstitution();
        m_aScore[3] = pClass->GetWisdom();
        m_aScore[4] = pClass->GetIntelligence();
        m_aScore[5] = pClass->GetCharisma();
    }
    m_nPointsRemaining = 0;
    {
        CExoString sRemaining(0);
        m_lblRemainingSelections.m_cText.m_cParams.SetText(sRemaining);
    }
    for (i = 0; i < 6; i++)
    {
        {
            CExoString sScore(m_aScore[i]);
            m_btnPoints[i].m_cText.m_cParams.SetText(sScore);
        }
#ifndef _XBOX
        CExoString sBonus;
        CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
        int nModifier = pStats->CalcStatModifier((unsigned char)m_aScore[i]);
        if (nModifier < 0)
        {
            CExoString sNegative(nModifier);
            sBonus = sNegative;
        }
        else if (nModifier == 0)
        {
            sBonus = "-";
        }
        else if (nModifier > 0)
        {
            sBonus = CExoString("+") + CExoString(nModifier);
        }
        m_alblBonus[i].m_cText.m_cParams.SetText(sBonus);
#endif
        if (m_bLevelUp)
        {
#ifdef _XBOX
            m_lblMinus[i].SetVisible(m_aScore[i] != m_aMinimumScore[i]);
        }
        else
        {
            m_lblMinus[i].SetVisible(m_aScore[i] != 8);
            m_lblPlus[i].SetVisible(m_aScore[i] != 18);
#else
            m_btnMinus[i].SetVisible(m_aScore[i] != m_aMinimumScore[i]);
        }
        else
        {
            m_btnMinus[i].SetVisible(m_aScore[i] != 8);
            m_btnPlus[i].SetVisible(m_aScore[i] != 18);
#endif
        }
    }
    OnEnterPointsButton(&m_btnPoints[m_nSelected]);
}

#ifdef _XBOX

void CSWGuiAbilitiesCharGen::Draw(float fElapsed)  // Xbox 0x00143240
{
    int nCount = m_lArrowHilights.num;

    for (int i = nCount - 1; i >= 0; i--)
    {
        m_lArrowHilights[i].m_fTimeLeft -= fElapsed;
        if (m_lArrowHilights[i].m_fTimeLeft <= 0.0f)
        {
            m_lArrowHilights[i].m_pLabel->m_cBorder.m_cParams.m_vColor = m_vPlusBorderColor;
            m_lArrowHilights.DelIndex(i);
        }
    }
    CSWGuiPanel::Draw(fElapsed);
}

void CSWGuiAbilitiesCharGen::HilightArrow(CSWGuiLabel* pLabel)  // Xbox 0x00143C80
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
    pLabel->m_cBorder.m_cParams.m_vColor = m_vPlusBorderHighlightColor;
}
#endif

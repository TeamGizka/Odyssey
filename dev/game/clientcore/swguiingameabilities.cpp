#include "appmanager.h"
#include "clientexoapp.h"
#include "swparty.h"
#include "nwsobject.h"
#include "exoresman.h"
#include "nwclass.h"
#include "nwfeat.h"
#include "nwskill.h"
#include "nwspell.h"
#include "nwrules.h"
#include "exotlktable.h"
#include "nwccreaturestats.h"
#include "partytables.h"
#include "serverexoapp.h"
#include "swguiingame.h"
#include "guiingame.h"
#include "nwccreature.h"
#include "nwsarea.h"
#include "swguiingamecharacter.h"
#include "clientexoappinternal.h"

#define SWGUIINGAMEABILITIES_DEBUG 0


// Dead code: not in the PC executable
void CSWGuiInGameAbilities::CreateFeatList()
{
    if (m_pCreature != NULL)
    {
        CSWSCreature* pServerCreature = m_pCreature->GetServerCreature();
        m_cFeatChart.CreateFeatChart(pServerCreature->m_pStats);
        m_cFeatChart.SetSkillStatusAll(CSWGuiSkillFlow::STATUS_YELLOW);
        m_cFeatChart.SetTopLeft();
    }
}

// PC 0x00736580 GOG 0x007362A0 Xbox 0x000F2F60
void CSWGuiInGameAbilities::OnPanelRemoved()
{
    m_lbAbility.ClearItems();
    m_cPowerChart.ClearChart();
    m_cFeatChart.ClearChart();
}
// PC 0x007365B0 GOG 0x007362D0 Xbox 0x000F3020
void CSWGuiInGameAbilities::CreatePowerList()
{
    if (m_pCreature != NULL)
    {
        CSWSCreature* pServerCreature = m_pCreature->GetServerCreature();
        m_cPowerChart.CreatePowerChart(pServerCreature->m_pStats, FALSE);
        m_cPowerChart.SetSkillStatusAll(CSWGuiSkillFlow::STATUS_YELLOW);
        m_cPowerChart.SetTopLeft();
    }
}

// PC 0x007365F0 GOG 0x00736310 Xbox 0x000F3060
void CSWGuiInGameAbilities::UpdateDescriptionListBox(BOOL bShow)
{
#ifdef _XBOX
    CSWGuiListBox* pListBox = &m_lbDescription;
#else
    CSWGuiListBox* pListBox =
        g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode == 2
            ? &m_lbDescFeats
            : &m_lbDescription;
#endif
    pListBox->ClearItems();

    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (bShow)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }

    m_lblDescription.SetExtent(cExtent);

    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
#ifdef _XBOX
    m_lblRAnalog.SetVisible(m_lbDescription.IsOversized());
#endif
}

// Dead code: not in the PC executable
void CSWGuiInGameAbilities::OnChangeCharacter(CSWGuiControl* pControl)
{
}

void CSWGuiInGameAbilities::SetDescription(const CExoString& sText)  // Xbox 0x000F3150
{
    m_lblDescription.m_cText.m_cParams.SetText(sText);
    UpdateDescriptionListBox(sText.GetLength() > 0);
}

BOOL CSWGuiInGameAbilities::DisplayPowers()  // Xbox 0x000F3250
{
    unsigned char nClass = m_pCreature->m_pStats->GetClass(
        m_pCreature->m_pStats->GetNumClasses() - 1);
    return CSWClass::IsJedi((int)nClass);
}

#ifndef _XBOX
void CSWGuiInGameAbilities::SetButtonColor(CSWGuiControl* pControl)  // PC 0x00736730 GOG 0x00736450
{
    switch (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode)
    {
    case 0:
        m_btnSkills.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    case 1:
        m_btnPowers.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    case 2:
        m_btnFeats.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    }
}
#endif
// PC 0x00736790 GOG 0x007364B0 Xbox 0x000F3280
#ifdef _XBOX
enum { SKILL_ICON_WIDTH = 33, SKILL_ICON_HEIGHT = 36, SKILL_SELECTION_WIDTH = 18, SKILL_SELECTION_HEIGHT = 21 };
#else
enum { SKILL_ICON_WIDTH = 42, SKILL_ICON_HEIGHT = 42, SKILL_SELECTION_WIDTH = 27, SKILL_SELECTION_HEIGHT = 27 };
#endif
enum { SKILL_SELECTION_INSET = 7 };

void CSWGuiInGameSkillEntry::SetExtent(const CSWGuiExtent& cExtent)
{
    if (cExtent.m_nWidth > SKILL_ICON_WIDTH)
    {
        m_cExtent = cExtent;
        CSWGuiExtent cIcon;
        cIcon.m_nLeft = m_cExtent.m_nLeft;
        cIcon.m_nTop = m_cExtent.m_nTop;
        cIcon.m_nWidth = SKILL_ICON_WIDTH;
        cIcon.m_nHeight = SKILL_ICON_HEIGHT;
        m_cNormal.SetExtent(cIcon);
        m_cHilite.SetExtent(cIcon);
        CSWGuiExtent cSelection;
        cSelection.m_nLeft = m_cExtent.m_nLeft + SKILL_SELECTION_INSET;
        cSelection.m_nTop = m_cExtent.m_nTop + SKILL_SELECTION_INSET;
        cSelection.m_nWidth = SKILL_SELECTION_WIDTH;
        cSelection.m_nHeight = SKILL_SELECTION_HEIGHT;
        m_cSelection.SetExtent(cSelection);

        cIcon.m_nLeft += SKILL_ICON_WIDTH;
        cIcon.m_nWidth = m_cExtent.m_nWidth - SKILL_ICON_WIDTH;
        CSWGuiLabel::m_cBorder.SetExtent(cIcon);
        CSWGuiLabelHilight::m_cHilite.SetExtent(cIcon);
        m_cText.SetExtent(CSWGuiExtent::Intersection(
            CSWGuiLabel::m_cBorder.GetInnerExtent(),
            CSWGuiLabelHilight::m_cHilite.GetInnerExtent()));
    }
}
// PC 0x00737850 GOG 0x007375B0 Xbox 0x000F42A0
#ifdef _XBOX
void CSWGuiInGameAbilities::UpdateView()  // Xbox 0x000F42A0
{
    CExoArrayList<CSWGuiControl*> lstControls;
    CSWGuiExtent cExtent;

    SetDescription("");
    CSWGuiTextParams* pSkillsParams = &m_lblSkills.m_cText.m_cParams;
    pSkillsParams->m_bPulsing = 0;
    CSWGuiTextParams* pFeatsParams = &m_lblFeats.m_cText.m_cParams;
    pFeatsParams->m_bPulsing = 0;
    CSWGuiTextParams* pPowersParams = &m_lblPowers.m_cText.m_cParams;
    pPowersParams->m_bPulsing = 0;

    switch (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode)
    {
    case 2:
        pSkillsParams->SetColor(m_vTabColor);
        pFeatsParams->SetColor(m_vHiliteColor);
        pFeatsParams->m_bPulsing = 1;
        pPowersParams->SetColor(m_vTabColor);
        m_lblInfoBackground.SetVisible(FALSE);
        m_lblSkillRank.SetVisible(FALSE);
        m_lblRankValue.SetVisible(FALSE);
        m_lblBonus.SetVisible(FALSE);
        m_lblBonusValue.SetVisible(FALSE);
        m_lblTotal.SetVisible(FALSE);
        m_lblTotalValue.SetVisible(FALSE);
        m_alblBar[1].SetVisible(FALSE);
        cExtent = m_lbDescription.m_cExtent;
        cExtent.m_nHeight = DESCRIPTION_HEIGHT_FEATS;
        m_lbDescription.SetExtent(cExtent);
        m_lbAbility.AddControls(
            *reinterpret_cast<CExoArrayList<CSWGuiControl*>*>(&m_cFeatChart.m_cFlows),
            0, 0, 0);
        {
            unsigned char nRow = m_cFeatChart.m_nSelectedRow;
            m_lbAbility.SetSelectedControl(nRow, FALSE);
        }
        OnEnterFeat(m_cFeatChart.GetSelected());
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_ENTER_FEAT_SCREEN, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        break;
    case 1:
        pSkillsParams->SetColor(m_vTabColor);
        pFeatsParams->SetColor(m_vTabColor);
        pPowersParams->SetColor(m_vHiliteColor);
        pPowersParams->m_bPulsing = 1;
        m_lblName.m_cText.m_cParams.SetText("");
        m_lblRankValue.m_cText.m_cParams.SetText("");
        m_lblBonusValue.m_cText.m_cParams.SetText("");
        m_lblTotalValue.m_cText.m_cParams.SetText("");
        m_lblSkillRank.m_cText.m_cParams.SetStrRef(STRREF_BASE_COST);
        m_lblTotal.m_cText.m_cParams.SetStrRef(STRREF_COST_PER_USE);
        m_lblInfoBackground.SetVisible(TRUE);
        m_lblSkillRank.SetVisible(TRUE);
        m_lblRankValue.SetVisible(TRUE);
        m_lblBonus.SetVisible(TRUE);
        m_lblBonusValue.SetVisible(TRUE);
        m_lblTotal.SetVisible(TRUE);
        m_lblTotalValue.SetVisible(TRUE);
        m_alblBar[1].SetVisible(TRUE);
        cExtent = m_lbDescription.m_cExtent;
        cExtent.m_nHeight = DESCRIPTION_HEIGHT;
        m_lbDescription.SetExtent(cExtent);
        m_lbAbility.AddControls(
            *reinterpret_cast<CExoArrayList<CSWGuiControl*>*>(&m_cPowerChart.m_cFlows),
            0, 0, 0);
        {
            unsigned char nRow = m_cPowerChart.m_nSelectedRow;
            m_lbAbility.SetSelectedControl(nRow, FALSE);
        }
        OnEnterPower(m_cPowerChart.GetSelected());
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_ENTER_FORCE_POWER_SCREEN, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        break;
    case 0:
        pSkillsParams->SetColor(m_vHiliteColor);
        pSkillsParams->m_bPulsing = 1;
        pFeatsParams->SetColor(m_vTabColor);
        pPowersParams->SetColor(m_vTabColor);
        DisplayPowers();
        m_lblSkillRank.m_cText.m_cParams.SetStrRef(STRREF_SKILL_RANK);
        m_lblBonus.m_cText.m_cParams.SetStrRef(STRREF_BONUS);
        m_lblTotal.m_cText.m_cParams.SetStrRef(STRREF_TOTAL_RANK);
        m_lblInfoBackground.SetVisible(TRUE);
        m_lblSkillRank.SetVisible(TRUE);
        m_lblRankValue.SetVisible(TRUE);
        m_lblBonus.SetVisible(TRUE);
        m_lblBonusValue.SetVisible(TRUE);
        m_lblTotal.SetVisible(TRUE);
        m_lblTotalValue.SetVisible(TRUE);
        m_alblBar[1].SetVisible(TRUE);
        cExtent = m_lbDescription.m_cExtent;
        cExtent.m_nHeight = DESCRIPTION_HEIGHT;
        m_lbDescription.SetExtent(cExtent);
        {
            int nCount = m_lstSkills.num;
            if (nCount >= 10)
            {
                nCount = 10;
            }
            for (int i = 0; i < nCount; i++)
            {
                m_aSkillEntries[i].SetActive(FALSE);
                lstControls.Add(&m_aSkillEntries[i]);
            }
        }
        m_lbAbility.AddControls(lstControls, 0, 1, 0);
        m_lbAbility.SetSelectedControl(m_nSelectedSkill, FALSE);
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_ENTER_SKILL_SCREEN, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        break;
    }

    SetActiveControl(NULL, FALSE);
    SetActiveControl(&m_lbAbility, FALSE);
}
#else
void CSWGuiInGameAbilities::UpdateView()  // PC 0x00737850 GOG 0x007375B0
{
    CExoArrayList<CSWGuiControl*> lstControls;

    SetDescription("");

    switch (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode)
    {
    case 2:
        m_btnSkills.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnFeats.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_btnPowers.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_lblInfoBackground.SetVisible(FALSE);
        m_lblSkillRank.SetVisible(FALSE);
        m_lblRankValue.SetVisible(FALSE);
        m_lblBonus.SetVisible(FALSE);
        m_lblBonusValue.SetVisible(FALSE);
        m_lblTotal.SetVisible(FALSE);
        m_lblTotalValue.SetVisible(FALSE);
        m_lbDescFeats.SetVisible(TRUE);
        m_lbDescription.SetVisible(FALSE);
        m_lbAbility.AddControls(
            *reinterpret_cast<CExoArrayList<CSWGuiControl*>*>(&m_cFeatChart.m_cFlows),
            FALSE, FALSE, FALSE);
        {
            unsigned char nRow = m_cFeatChart.m_nSelectedRow;
            m_lbAbility.SetSelectedControl(nRow, FALSE);
        }
        OnEnterFeat(m_cFeatChart.GetSelected());
        g_pAppManager->m_pClientExoApp->ShowTutorialWindow(TUTORIAL_ENTER_FEAT_SCREEN, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        break;
    case 1:
        m_btnSkills.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnFeats.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnPowers.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_lblName.m_cText.m_cParams.SetText("");
        m_lblRankValue.m_cText.m_cParams.SetText("");
        m_lblBonusValue.m_cText.m_cParams.SetText("");
        m_lblTotalValue.m_cText.m_cParams.SetText("");
        m_lblSkillRank.m_cText.m_cParams.SetStrRef(STRREF_BASE_COST);
        m_lblTotal.m_cText.m_cParams.SetStrRef(STRREF_COST_PER_USE);
        m_lblInfoBackground.SetVisible(TRUE);
        m_lblSkillRank.SetVisible(TRUE);
        m_lblRankValue.SetVisible(TRUE);
        m_lblBonus.SetVisible(TRUE);
        m_lblBonusValue.SetVisible(TRUE);
        m_lblTotal.SetVisible(TRUE);
        m_lblTotalValue.SetVisible(TRUE);
        m_lbDescFeats.SetVisible(FALSE);
        m_lbDescription.SetVisible(TRUE);
        m_lbAbility.AddControls(
            *reinterpret_cast<CExoArrayList<CSWGuiControl*>*>(&m_cPowerChart.m_cFlows),
            FALSE, FALSE, FALSE);
        {
            unsigned char nRow = m_cPowerChart.m_nSelectedRow;
            m_lbAbility.SetSelectedControl(nRow, FALSE);
        }
        OnEnterPower(m_cPowerChart.GetSelected());
        g_pAppManager->m_pClientExoApp->ShowTutorialWindow(TUTORIAL_ENTER_FORCE_POWER_SCREEN, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        break;
    case 0:
        m_btnSkills.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_btnFeats.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnPowers.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_lblSkillRank.m_cText.m_cParams.SetStrRef(STRREF_SKILL_RANK);
        m_lblBonus.m_cText.m_cParams.SetStrRef(STRREF_BONUS);
        m_lblTotal.m_cText.m_cParams.SetStrRef(STRREF_TOTAL_RANK);
        m_lblInfoBackground.SetVisible(TRUE);
        m_lblSkillRank.SetVisible(TRUE);
        m_lblRankValue.SetVisible(TRUE);
        m_lblBonus.SetVisible(TRUE);
        m_lblBonusValue.SetVisible(TRUE);
        m_lblTotal.SetVisible(TRUE);
        m_lblTotalValue.SetVisible(TRUE);
        m_lbDescFeats.SetVisible(FALSE);
        m_lbDescription.SetVisible(TRUE);
        {
            int nCount = m_lstSkills.num;
            if (nCount >= 10)
            {
                nCount = 10;
            }
            for (int i = 0; i < nCount; i++)
            {
                m_aSkillEntries[i].SetActive(FALSE);
                lstControls.Add(&m_aSkillEntries[i]);
            }
        }
        m_lbAbility.AddControls(lstControls, FALSE, TRUE, FALSE);
        m_lbAbility.SetSelectedControl(m_nSelectedSkill, FALSE);
        g_pAppManager->m_pClientExoApp->ShowTutorialWindow(TUTORIAL_ENTER_SKILL_SCREEN, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        break;
    }

    SetActiveControl(NULL, FALSE);
    SetActiveControl(&m_lbAbility, FALSE);
}
#endif
// PC 0x007368C0 GOG 0x007365E0 Xbox 0x000F2F90
void CSWGuiInGameSkillEntry::Draw(float fElapsed)
{
    if (m_bActive)
    {
        CSWGuiLabelHilight::m_cHilite.Draw(fElapsed);
        m_cHilite.Draw(fElapsed);
    }
    else
    {
        CSWGuiLabel::m_cBorder.Draw(fElapsed);
        m_cNormal.Draw(fElapsed);
    }
    m_cSelection.Draw(fElapsed);
    m_cText.Draw(fElapsed);
}
// PC 0x00736920 GOG 0x00736680 Xbox 0x000F33B0
#ifdef _XBOX
void CSWGuiInGameSkillEntry::Initialize(CSWGuiText& cText,
                                        CSWGuiBorder& cBorder,
                                        CSWGuiBorder& cHilite, int nWidth,
                                        const Vector& vColor,
                                        const Vector& vHiliteColor)
#else
void CSWGuiInGameSkillEntry::Initialize(CSWGuiText& cText,
                                        CSWGuiBorder& cBorder,
                                        CSWGuiBorder& cHilite, int nWidth)
#endif
{
    m_cText.m_cParams = cText.m_cParams;
    CSWGuiBorderParams* pParams = &CSWGuiLabel::m_cBorder.m_cParams;
    *pParams = cBorder.m_cParams;
#ifdef _XBOX
    pParams->m_vColor = vColor;
#else
    pParams->m_vColor = CGuiInGame::COLOR_NEW_GREEN;
#endif
    pParams = &CSWGuiLabelHilight::m_cHilite.m_cParams;
    *pParams = cHilite.m_cParams;
#ifdef _XBOX
    pParams->m_vColor = vHiliteColor;
#endif
    pParams->SetPulsingAlpha(TRUE, TRUE, FALSE);
    pParams = &m_cNormal.m_cParams;
    {
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#ifdef _XBOX
        pParams->m_vColor = vColor;
#else
        pParams->m_vColor = CGuiInGame::COLOR_NEW_GREEN;
#endif
    }
    pParams = &m_cHilite.m_cParams;
    {
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#ifdef _XBOX
        pParams->m_vColor = vHiliteColor;
#endif
        pParams->SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    {
        CSWGuiExtent cExtent; cExtent.m_nLeft = 0; cExtent.m_nTop = 0; cExtent.m_nWidth = nWidth;
#ifndef _XBOX
        cExtent.m_nHeight = 42;
#else
        cExtent.m_nHeight = 36;
#endif
        SetExtent(cExtent);
    }
}
// PC 0x00736AF0 GOG 0x00736850 Xbox 0x000F35B0
void CSWGuiInGameSkillEntry::SetSkill(unsigned long nSkill,
                                      unsigned char nState)
{
    CResRef cIcon("inone");
    unsigned long nStrRef = 0;

    switch (nState)
    {
    case 0:
    {
        CSWSkill* pSkill = &g_pRules->m_lstSkills[(unsigned short)nSkill];
        if (pSkill != NULL)
        {
            CResRef* pTemp = &(cIcon = pSkill->m_sIcon);
            nStrRef = pSkill->m_nNameStrRef;
        }
        break;
    }
    case 1:
    {
        CSWFeat* pFeat = g_pRules->GetFeat(nSkill);
        if (pFeat != NULL)
        {
            CResRef* pTemp = &(cIcon = pFeat->m_cIcon);
            nStrRef = pFeat->m_nNameStrRef;
        }
        break;
    }
    case 2:
    {
        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSkill);
        if (pSpell != NULL)
        {
            CResRef* pTemp = &(cIcon = pSpell->m_resIcon);
            nStrRef = pSpell->m_nNameStrRef;
        }
        break;
    }
    }

    CSWGuiBorderParams* pParams = &m_cSelection.m_cParams;
    pParams->m_nFillStyle = 1;
    pParams->SetFillImage(cIcon, FALSE);
    m_cText.m_cParams.SetStrRef(nStrRef);
}
#include "swguiskillflowchartinl.h"
#ifdef _XBOX
CSWGuiInGameAbilities::CSWGuiInGameAbilities(CSWGuiManager* pManager)  // Xbox 0x000F4920
    : CSWGuiPanel(pManager)
{
    CExoString sName;

    StartLoadFromLayout("abilities_x");
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lbAbility, "LB_ABILITY", TRUE);
    InitControl(m_lblBonus, "LBL_BONUS", TRUE);
    InitControl(m_lblBonusValue, "LBL_BONUSVAL", TRUE);
    InitControl(m_lblSkillRank, "LBL_SKILLRANK", TRUE);
    InitControl(m_lblRankValue, "LBL_RANKVAL", TRUE);
    InitControl(m_lblTotal, "LBL_TOTAL", TRUE);
    InitControl(m_lblTotalValue, "LBL_TOTALVAL", TRUE);
    InitControl(m_lblName, "LBL_NAME", TRUE);
    InitControl(m_lblInfoBackground, "LBL_INFOBG", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblSkills, "LBL_SKILLS", TRUE);
    InitControl(m_lblFeats, "LBL_FEATS", TRUE);
    InitControl(m_lblPowers, "LBL_POWERS", TRUE);
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblExit, "LBL_EXIT", TRUE);
    InitControl(m_lblBlack, "LBL_BLACK", TRUE);
    InitControl(m_lblWhite, "LBL_WHITE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblFilter, "LBL_FILTER", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
    InitControl(m_alblBar[6], "LBL_BAR7", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    StopLoadFromLayout();

    CSWGuiLabelHilight* pProto = (CSWGuiLabelHilight*)m_lbAbility.m_pProtoItem;
    m_vTextColor = pProto->m_cText.m_cParams.m_vColor;
    m_vBorderColor = pProto->m_cBorder.m_cParams.m_vColor;
    m_vTabColor = m_lblSkills.m_cText.m_cParams.m_vColor;
    m_vHiliteColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    pProto->m_cHilite.m_cParams.m_vColor = m_vHiliteColor;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    int nWidth = m_lbAbility.GetItemWidth();
    for (int i = 0; i < 10; i++)
    {
        m_aSkillEntries[i].Initialize(pProto->m_cText, pProto->m_cBorder,
                                      pProto->m_cHilite, nWidth,
                                      m_vBorderColor, m_vHiliteColor);
        m_aSkillEntries[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameAbilities::OnEnterSkill);
    }

    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent,
                                (CSWGuiLabel*)m_lbDescription.m_pProtoItem,
                                1.0f);

    m_pCreature = NULL;
}
#else
CSWGuiInGameAbilities::CSWGuiInGameAbilities(CSWGuiManager* pManager)  // PC 0x00737ED0 GOG 0x00737C30
    : CSWGuiPanel(pManager)
{
    CExoString sName;

    StartLoadFromLayout("abilities_p");
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lbAbility, "LB_ABILITY", TRUE);
    InitControl(m_lblBonus, "LBL_BONUS", TRUE);
    InitControl(m_lblBonusValue, "LBL_BONUSVAL", TRUE);
    InitControl(m_lblSkillRank, "LBL_SKILLRANK", TRUE);
    InitControl(m_lblRankValue, "LBL_RANKVAL", TRUE);
    InitControl(m_lblTotal, "LBL_TOTAL", TRUE);
    InitControl(m_lblTotalValue, "LBL_TOTALVAL", TRUE);
    InitControl(m_lblName, "LBL_NAME", TRUE);
    InitControl(m_lblInfoBackground, "LBL_INFOBG", TRUE);
    InitControl(m_btnFeats, "BTN_FEATS", TRUE);
    InitControl(m_btnPowers, "BTN_POWERS", TRUE);
    InitControl(m_btnSkills, "BTN_SKILLS", TRUE);
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
    InitControl(m_lblFilter, "LBL_FILTER", TRUE);
    InitControl(m_lblAbilities, "LBL_ABILITIES", TRUE);
    InitControl(m_lbDescFeats, "LB_DESC_FEATS", TRUE);
    StopLoadFromLayout();

    CSWGuiLabelHilight* pProto = (CSWGuiLabelHilight*)m_lbAbility.m_pProtoItem;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    int nWidth = m_lbAbility.GetItemWidth();
    for (int i = 0; i < 10; i++)
    {
        m_aSkillEntries[i].Initialize(pProto->m_cText, pProto->m_cBorder,
                                      pProto->m_cHilite, nWidth);
        m_aSkillEntries[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameAbilities::OnEnterSkill);
    }

    m_lblDescription.Initialize(m_lbDescription.m_pProtoItem->m_cExtent,
                                (CSWGuiLabel*)m_lbDescription.m_pProtoItem,
                                1.0f);
    m_lbAbility.AddEvent(
        CSWGuiListBox::EVENT_SELECTION_CHANGED, this,
        (CSWGuiHandler)&CSWGuiInGameAbilities::OnAbilitySelectionChanged);
    m_lbAbility.SetSelectOnLeftClick(TRUE);

    m_btnFeats.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiInGameAbilities::OnFeatsButtonPressed);
    m_btnFeats.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiInGameAbilities::SetButtonColor);
    m_btnPowers.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiInGameAbilities::OnPowersButtonPressed);
    m_btnPowers.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                         (CSWGuiHandler)&CSWGuiInGameAbilities::SetButtonColor);
    m_btnSkills.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiInGameAbilities::OnSkillsButtonPressed);
    m_btnSkills.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                         (CSWGuiHandler)&CSWGuiInGameAbilities::SetButtonColor);
    m_btnExit.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);

    m_btnFeats.SetFocusable(FALSE);
    m_btnPowers.SetFocusable(FALSE);
    m_btnSkills.SetFocusable(FALSE);
    m_btnExit.SetFocusable(FALSE);

    m_pCreature = NULL;
}
#endif
// PC 0x00736C80 GOG 0x007369E0
CSWGuiInGameAbilities::~CSWGuiInGameAbilities()
{
    m_lbDescription.ClearItems();
#ifndef _XBOX
    m_lbDescFeats.ClearItems();
#endif
    m_lbAbility.ClearItems();
}
// PC 0x00738780 GOG 0x007384E0 Xbox 0x000F5480
void CSWGuiInGameAbilities::SetCharacter(CSWCCreature* pCreature)
{
    m_pCreature = pCreature;
    if (pCreature != NULL)
    {
        m_lbAbility.ClearItems();
        CreateFeatList();
        CreateSkillList();
        unsigned char nClass = m_pCreature->m_pStats->GetClass(
            m_pCreature->m_pStats->GetNumClasses() - 1);
        if (CSWClass::IsJedi((int)nClass))
        {
            CreatePowerList();
#ifdef _XBOX
            m_lblPowers.SetVisible(TRUE);
#else
            m_btnPowers.SetVisible(TRUE);
#endif
            UpdateView();
            return;
        }
        else
        {
#ifdef _XBOX
            m_lblPowers.SetVisible(FALSE);
#else
            m_btnPowers.SetVisible(FALSE);
#endif
            if (g_pAppManager->m_pClientExoApp->GetInGameGui()
                    ->m_nAbilityMode == 1)
            {
                g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode =
                    0;
            }
        }
        UpdateView();
    }
}

// Dead code: not in the PC executable
void CSWGuiInGameAbilities::UpdatePortraits()
{
}
// PC 0x00736E90 GOG 0x00736BF0 Xbox 0x000F3AB0
void CSWGuiInGameAbilities::OnEnterSkill(CSWGuiControl* pControl)
{
    m_nSelectedSkill = pControl->GetID();
    int nRank = m_lstSkills.element[m_nSelectedSkill].m_nRank;
    CSWSkill* pSkill = m_lstSkills.element[m_nSelectedSkill].m_pSkill;
    int nBonus = m_lstSkills.element[m_nSelectedSkill].m_nBonus;
    CExoString sBonus;
    Vector vColor;

    if (nBonus > 0)
    {
        sBonus = CExoString("+") + nBonus;
        vColor = CGuiInGame::COLOR_NEW_BONUS;
    }
    else if (nBonus < 0)
    {
        sBonus = nBonus;
        vColor = CGuiInGame::COLOR_RED;
    }
    else
    {
        sBonus = nBonus;
#ifdef _XBOX
        vColor = m_vTextColor;
#else
        vColor = CGuiInGame::COLOR_NEW_TEXT;
#endif
    }

    m_lblRankValue.m_cText.m_cParams.SetText(nRank);
    m_lblBonusValue.m_cText.m_cParams.SetText(sBonus);
    m_lblBonusValue.m_cText.m_cParams.SetColor(vColor);
    m_lblTotalValue.m_cText.m_cParams.SetText(
        nRank + nBonus);
    int nNameStrRef = pSkill->m_nNameStrRef;
    m_lblName.m_cText.m_cParams.SetStrRef(nNameStrRef);
    SetDescription(pSkill->GetDescriptionText());
}
// PC 0x00737110 GOG 0x00736E70 Xbox 0x000F3C90
void CSWGuiInGameAbilities::OnEnterFeat(unsigned short nFeat)
{
    CSWFeat* pFeat = g_pRules->GetFeat(nFeat);

    SetDescription(pFeat->GetDescriptionText());
    m_lblName.m_cText.m_cParams.SetStrRef(pFeat->m_nNameStrRef);
}
// PC 0x00737300 GOG 0x00737060 Xbox 0x000F36B0
void CSWGuiInGameAbilities::OnEnterPower(unsigned long nPower)
{
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nPower);
    if (pSpell == NULL)
    {
        return;
    }
    char cGoodEvil = pSpell->m_cGoodEvil;
    unsigned char nAlignment =
        m_pCreature->GetServerCreature()->GetStats()->m_nAlignmentGoodEvil / 10;
    CExoString sColumn;
    CExoString sBonus;
    CExoString sBonusValue;
    Vector vColor;
#ifdef _XBOX
    Vector vNeutral = m_vTextColor;
#else
    Vector vNeutral = CGuiInGame::COLOR_NEW_TEXT;
#endif

    if (cGoodEvil == 'E')
    {
        sColumn = "EvilCost";
    }
    else if (cGoodEvil == 'G')
    {
        sColumn = "GoodCost";
    }

    int nRoomForceRating = 0;
    CSWSArea* pArea = m_pCreature->GetServerCreature()->GetArea();
    if (pArea != NULL)
    {
        nRoomForceRating = pArea->GetRoomForceRating(
            m_pCreature->GetServerCreature()->m_vPosition);
    }
    char nCharismaModifier =
        m_pCreature->GetServerCreature()->GetStats()->m_nCharismaModifier;
    int nForm = m_pCreature->GetServerCreature()->GetForm();
    int nCost = pSpell->GetAdjustedForcePoints(
        nAlignment * 10, TRUE, nRoomForceRating, nForm, nCharismaModifier);
    int nAdjust = nCost - pSpell->GetForcePoints();

    if (nAdjust < 0)
    {
        sBonusValue.Format("%d", nAdjust);
        vColor = CGuiInGame::COLOR_NEW_BONUS;
        sBonus = g_pTlkTable->GetSimpleString(STRREF_ADJUSTMENT);
    }
    else if (nAdjust > 0)
    {
        sBonusValue.Format("+%d", nAdjust);
        vColor = CGuiInGame::COLOR_RED;
        sBonus = g_pTlkTable->GetSimpleString(STRREF_ADJUSTMENT);
    }
    else
    {
        sBonusValue.Format("%d", nAdjust);
        vColor = vNeutral;
        sBonus = g_pTlkTable->GetSimpleString(STRREF_ADJUSTMENT);
    }

    m_lblBonusValue.m_cText.m_cParams.SetText(sBonusValue);
    m_lblBonusValue.m_cText.m_cParams.SetColor(vColor);
    m_lblBonus.m_cText.m_cParams.SetText(sBonus);
    m_lblRankValue.m_cText.m_cParams.SetText(pSpell->GetForcePoints());
    m_lblTotalValue.m_cText.m_cParams.SetText(
        CExoString(pSpell->GetForcePoints() + nAdjust));
    if ((nPower == CSWSpell::FORCE_POWER_FORCE_CRUSH ||
         nPower == CSWSpell::FORCE_POWER_PRECOGNITION ||
         nPower == CSWSpell::FORCE_POWER_BATTLE_PRECOGNITION ||
         nPower == CSWSpell::FORCE_POWER_FORCE_ENLIGHTENMENT ||
         nPower == CSWSpell::FORCE_POWER_BEAST_TRICK ||
         nPower == CSWSpell::FORCE_POWER_BREATH_CONTROL ||
         nPower == CSWSpell::FORCE_POWER_FORCE_SIGHT) &&
        !m_pCreature->GetServerCreature()->GetStats()->HasSpell(0, nPower, FALSE))
    {
        m_lblName.m_cText.m_cParams.SetStrRef(STRREF_UNKNOWN_FORCE_POWER);
        SetDescription(STRREF_UNKNOWN_FORCE_POWER_DESC);
        m_lblBonusValue.m_cText.m_cParams.SetText("--");
        m_lblBonusValue.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
        m_lblRankValue.m_cText.m_cParams.SetText("--");
        m_lblTotalValue.m_cText.m_cParams.SetText("--");
    }
    else
    {
        m_lblName.m_cText.m_cParams.SetStrRef(pSpell->GetNameStrRef());
        SetDescription(pSpell->GetDescriptionStrRef());
    }
}

#ifndef _XBOX
void CSWGuiInGameAbilities::OnAbilitySelectionChanged(CSWGuiControl* pControl)  // PC 0x007377A0 GOG 0x00737500
{
    CSWGuiSkillFlow* pFlow =
        static_cast<CSWGuiSkillFlow*>(m_lbAbility.GetSelectedControl());

    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode == 1)
    {
#ifndef _XBOX
        unsigned int nPower = pFlow->SkillHitCheckMouse(
            m_lbAbility.GetMouseX(), m_lbAbility.GetMouseY());
#endif
#ifndef _XBOX
        unsigned short nId = nPower;
#endif

#ifndef _XBOX
        m_cPowerChart.SetSelectedSkill(nPower);
#endif
#ifndef _XBOX
        OnEnterPower(nId);
#endif
    }
    else if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode ==
             2)
    {
#ifndef _XBOX
        unsigned int nFeat = pFlow->SkillHitCheckMouse(m_lbAbility.GetMouseX(),
                                                       m_lbAbility.GetMouseY());
#endif
#ifndef _XBOX
        unsigned short nId = nFeat;
#endif

#ifndef _XBOX
        m_cFeatChart.SetSelectedSkill(nFeat);
#endif
#ifndef _XBOX
        OnEnterFeat(nId);
#endif
    }
}
#endif
// PC 0x00737D30 GOG 0x00737A90 Xbox 0x000F4810
void CSWGuiInGameAbilities::CreateSkillList()
{
    int nNumSkills = g_pRules->m_nNumSkills;
    CExoArrayList<CSWGuiSkillStruct>& lstSkills = m_lstSkills;
    lstSkills.num = 0;
    CSWSCreature* pCreature = m_pCreature->GetServerCreature();

    int i = 0;
    if (nNumSkills > 0)
    {
        CSWGuiInGameSkillEntry* pEntry = m_aSkillEntries;
        do
        {
            CSWSkill* pSkill = &g_pRules->m_lstSkills[(unsigned short)i];
            if (pSkill != NULL)
            {
                CSWGuiSkillStruct cSkill;
                cSkill.m_pSkill = pSkill;
                cSkill.m_nRank = pCreature->m_pStats->GetSkillRank(i, NULL, TRUE);
                cSkill.m_nBonus =
                    pCreature->m_pStats->GetSkillRank(i, NULL) - cSkill.m_nRank;
                m_lstSkills.Add(cSkill);
                pEntry->SetSkill(i, CSWGuiInGameSkillEntry::ABILITY_SKILL);
                pEntry++;
            }
            i++;
        } while (i < nNumSkills);
    }
    m_nSelectedSkill = 0;
}

#ifndef _XBOX
void CSWGuiInGameAbilities::OnFeatsButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode = 2;
    UpdateView();
}
#endif
// PC 0x007366A0 GOG 0x007363C0 Xbox 0x000F31B0
void CSWGuiInGameAbilities::SetDescription(unsigned long nStrRef)
{
    if (SWGUIINGAMEABILITIES_DEBUG)
    {
        EXOLOG("CSWGuiInGameAbilities::SetDescription() strref %d\n", nStrRef);
    }
    STR_RES strDescription;

    g_pTlkTable->Fetch(nStrRef, strDescription);
    m_lblDescription.m_cText.m_cParams.SetText(strDescription.m_sString);
    UpdateDescriptionListBox(strDescription.m_sString.GetLength() > 0);
}

#ifndef _XBOX
void CSWGuiInGameAbilities::OnPowersButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode = 1;
    UpdateView();
}
#endif

#ifndef _XBOX
void CSWGuiInGameAbilities::OnSkillsButtonPressed(CSWGuiControl* pControl)  // PC 0x00737EA0 GOG 0x00737C00
{
    g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode = 0;
    UpdateView();
}
#endif

#ifdef _XBOX
void CSWGuiInGameAbilities::OnPanelAdded()  // Xbox 0x000F5570
{
    SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0));
    m_lblBlack.SetVisible(g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1);
}
#else
void CSWGuiInGameAbilities::OnPanelAdded()  // PC 0x00738870 GOG 0x007385D0
{
    SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()->GetCharacter(0));
    m_btnExit.HandleMouseOver(FALSE);
    CSWGuiPanel::OnPanelAdded();
}
#endif
#ifndef _XBOX
// PC 0x007388B0 GOG 0x00738610
void CSWGuiInGameAbilities::UpdateCharacter()
{
    SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()->GetCharacter(0));
}
#endif

#ifdef _XBOX
void CSWGuiInGameAbilities::HandleInputEvent(int nEvent, int nState)  // Xbox 0x000F55C0
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_BLACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            g_pAppManager->GetClientExoApp()
                ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, 1);
            SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0));
            break;
        case GUIEVENT_Y_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            switch (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode)
            {
            case 0:
                if (DisplayPowers())
                {
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode = 1;
                }
                else
                {
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode = 2;
                }
                break;
            case 1:
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode = 2;
                break;
            case 2:
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode = 0;
                break;
            }
            UpdateView();
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui(FALSE))
            {
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
            }
            break;
        case GUIEVENT_DPAD_LEFT:
        case GUIEVENT_DPAD_RIGHT:
        case GUIEVENT_LEFT_STICK_LEFT:
        case GUIEVENT_LEFT_STICK_RIGHT:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode != 0)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_UP:
        case GUIEVENT_LEFT_STICK_DOWN:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode == 1)
            {
                OnEnterPower(m_cPowerChart.HandleInput(nEvent));
            }
            else if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nAbilityMode == 2)
            {
                OnEnterFeat(m_cFeatChart.HandleInput(nEvent));
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#else
void CSWGuiInGameAbilities::HandleInputEvent(int nEvent, int nState)  // PC 0x007388E0 GOG 0x00738640
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_NEXT_CHARACTER:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            g_pAppManager->m_pClientExoApp->ChangeCharacterToNextLivingPartyMember(
                FALSE, FALSE, 1);
            SetCharacter(
                g_pAppManager->m_pClientExoApp->GetSWParty()->GetCharacter(0));
            break;
        case GUIEVENT_Y_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            switch (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode)
            {
            case 0:
                if (DisplayPowers())
                {
                    g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode = 1;
                }
                else
                {
                    g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode = 2;
                }
                break;
            case 1:
                g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode = 2;
                break;
            case 2:
                g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode = 0;
                break;
            }
            UpdateView();
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        case GUIEVENT_EXIT:
            if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui(FALSE))
            {
                g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME, TRUE);
            }
            break;
        case GUIEVENT_DPAD_LEFT:
        case GUIEVENT_DPAD_RIGHT:
        case GUIEVENT_LEFT_STICK_LEFT:
        case GUIEVENT_LEFT_STICK_RIGHT:
            if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode != 0)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_UP:
        case GUIEVENT_LEFT_STICK_DOWN:
            if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode == 1)
            {
                OnEnterPower(m_cPowerChart.HandleInput(nEvent));
            }
            else if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nAbilityMode == 2)
            {
                OnEnterFeat(m_cFeatChart.HandleInput(nEvent));
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif

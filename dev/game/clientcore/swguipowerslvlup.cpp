#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "nwclass.h"
#include "nwccreaturestats.h"
#include "nwspell.h"
#include "guiingame.h"
#include "swguiingametutorialbox.h"
#include "swguiingame.h"
#include "swguileveluppanel.h"
#include "swguipowerslvlup.h"
#include "nwccreature.h"
#include "swguiskillflowchartinl.h"
#include "clientexoappinternal.h"
// PC 0x00763590 GOG 0x007633B0 Xbox 0x0013DBA0
CSWGuiPowersLevelUp::CSWGuiPowersLevelUp(CSWGuiManager* pManager,
                                         OBJECT_ID nCreature)
    : CSWGuiPanel(pManager)
{
    m_pManager = g_pAppManager->m_pClientExoApp->GetSWGuiManager();
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    m_pCreature = pClientExoApp->GetCreatureByGameObjectID(nCreature);
    CSWSCreatureStats* pServerStats =
        m_pCreature->GetServerCreature()->GetStats();
    m_bIsPC = pServerStats->m_bIsPC;
    m_nSelectedPower = -1;
#ifdef _XBOX
    StartLoadFromLayout("pwrlvlup_x");
#else
    StartLoadFromLayout("pwrlvlup_p");
#endif

    InitControl(m_lblTitle, "MAIN_TITLE_LBL", TRUE);
    InitControl(m_lblSubTitle, "SUB_TITLE_LBL", TRUE);
    InitControl(m_lblRemainingBox, "REMAINING_BOX_LBL", TRUE);
    InitControl(m_lblRemainingSelections, "REMAINING_SELECTIONS_LBL", TRUE);
    InitControl(m_lblSelectionsRemaining, "SELECTIONS_REMAINING_LBL", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lbPowers, "LB_POWERS", TRUE);
    InitControl(m_lblPower, "LBL_POWER", TRUE);
#ifdef _XBOX
    InitControl(m_lblRecommended, "RECOMMENDED_LBL", TRUE);
    InitControl(m_lblAccept, "ACCEPT_LBL", TRUE);
    InitControl(m_lblBack, "BACK_LBL", TRUE);
    InitControl(m_lblSelect, "SELECT_LBL", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
#endif
#ifndef _XBOX
    InitControl(m_btnRecommended, "RECOMMENDED_BTN", TRUE);
    InitControl(m_btnSelect, "SELECT_BTN", TRUE);
    InitControl(m_btnAccept, "ACCEPT_BTN", TRUE);
    InitControl(m_btnBack, "BACK_BTN", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
#endif
    StopLoadFromLayout();

    CExoString sPower = g_pTlkTable->GetSimpleString(42488);
    m_sSelectText = g_pTlkTable->GetSimpleString(38455) + " " + sPower;
    m_sDeselectText = g_pTlkTable->GetSimpleString(38456) + " " + sPower;

    m_lblDescription.Initialize(
        m_lbDescription.m_pProtoItem->m_cExtent,
        static_cast<CSWGuiLabel*>(m_lbDescription.m_pProtoItem), 1.0f);
    pServerStats = m_pCreature->GetServerCreature()->m_pStats;
    m_cChart.CreatePowerChart(pServerStats, TRUE);
    InitiatePowers();

#ifndef _XBOX
    m_lbPowers.AddEvent(
        CSWGuiListBox::EVENT_SELECTION_CHANGED, this,
        (CSWGuiHandler)&CSWGuiPowersLevelUp::OnPowerSelectionChanged);
    m_lbPowers.AddEvent(CSWGuiListBox::EVENT_DOUBLE_CLICK, this,
                        (CSWGuiHandler)&CSWGuiPowersLevelUp::OnDoubleClick);
    m_lbPowers.SetSelectOnLeftClick(TRUE);
    m_btnRecommended.SetFocusable(FALSE);
    m_btnRecommended.AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiPanel::OnYButtonPressed);
    m_btnSelect.SetFocusable(FALSE);
    m_btnSelect.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiPanel::OnXButtonPressed);
    m_btnAccept.SetFocusable(FALSE);
    m_btnAccept.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
#endif
    SetActiveControl(&m_lbPowers, FALSE);
}
// PC 0x00761FF0 GOG 0x00762010 Xbox 0x0013C850
void CSWGuiPowersLevelUp::ShowGranted(CSWGuiControl* pControl)
{
    CGuiInGame* pGui = g_pAppManager->m_pClientExoApp->GetInGameGui();
    m_pManager->AddPanel(pGui->m_pSkillInfoBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}
// PC 0x00762020 GOG 0x00762040 Xbox 0x0013C880
void CSWGuiPowersLevelUp::HandleCancelButton()
{
    if (m_pParentPanel != NULL)
    {
        m_pManager->PopModalPanel();
        m_pParentPanel->SetVisible(TRUE);
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        m_pParentPanel->CancelledByChild();
    }
}

#ifndef _XBOX
void CSWGuiPowersLevelUp::Draw(float fElapsed)  // PC 0x00762060 GOG 0x00762160
{
    switch (m_nPowerState)
    {
    case POWER_GRANTED:
    case POWER_LOCKED:
        m_btnSelect.m_cText.m_cParams.SetText(m_sDeselectText);
        m_btnSelect.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
        m_btnSelect.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_ICON_COLOR;
        break;
    case POWER_UNAVAILABLE:
        m_btnSelect.m_cText.m_cParams.SetText(m_sSelectText);
        m_btnSelect.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_GREEN);
        m_btnSelect.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_ICON_COLOR;
        break;
    }
    CSWGuiPanel::Draw(fElapsed);
}

#endif
// PC 0x007620D0 GOG 0x00761E10 Xbox 0x0013CBC0
CSWGuiPowersLevelUp::~CSWGuiPowersLevelUp()
{
    m_lbDescription.ClearItems();
    m_lbPowers.ClearItems();
}

// PC 0x007622D0 GOG 0x007623E0 Xbox 0x0013CFE0
void CSWGuiPowersLevelUp::OnPanelAdded()
{
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    if (m_bShowGrantedTutorial)
    {
        if (g_pAppManager->m_pClientExoApp->ShowTutorialWindow(
                TUTORIAL_ENTER_FORCE_POWER_SCREEN_CHAR_GEN, OBJECT_INVALID, OBJECT_INVALID, 0))
        {
            CGuiInGame* pGui =
                g_pAppManager->m_pClientExoApp->GetInGameGui();
            pGui->m_pTutorialBox->SetCallback(
                this, (CSWGuiHandler)&CSWGuiPowersLevelUp::ShowGranted, NULL);
        }
        else
        {
            CGuiInGame* pGui =
                g_pAppManager->m_pClientExoApp->GetInGameGui();
            m_pManager->AddPanel(pGui->m_pSkillInfoBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
}

// PC 0x00762350 GOG 0x00762080 Xbox 0x0013C8C0
void CSWGuiPowersLevelUp::OnAcceptButton()
{
    if (m_nPowersRemaining > 0 && m_lAvailable.num > 0)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetCallback(NULL, NULL, NULL);
#ifdef _XBOX
        pMessageBox->SetMessage(42188);
#else
        pMessageBox->SetMessage(125861);
#endif
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    else
    {
        unsigned int nClass =
            (unsigned char)(m_pCreature->m_pStats->m_nClassCount - 1);
        for (int i = 0; i < m_lChosen.num; i++)
        {
            m_pCreature->m_pStats->AddKnownSpell(nClass, m_lChosen.element[i]);
        }
        m_pManager->PopModalPanel();
        m_pParentPanel->SetVisible(TRUE);
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        m_pParentPanel->PowersSelectionCompleted();
    }
}
#ifndef _XBOX
#endif
// PC 0x00762640 GOG 0x00762460 Xbox 0x0013D060
void CSWGuiPowersLevelUp::OnEnterPower(unsigned long nPower)
{
#ifdef _XBOX
    DeterminePower(nPower, m_nPowerState);
    m_nSelectedPower = nPower;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nPower);

    switch (m_nPowerState)
    {
    case POWER_AVAILABLE:
        {
            CSWGuiTextParams* pParams = &m_lblSelect.m_cText.m_cParams;
            pParams->SetText(m_sSelectText);
            pParams->SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            break;
        }
    case POWER_CHOSEN:
        {
            CSWGuiTextParams* pParams = &m_lblSelect.m_cText.m_cParams;
            pParams->SetText(m_sDeselectText);
            pParams->SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            break;
        }
    case POWER_GRANTED:
        {
            CSWGuiTextParams* pParams = &m_lblSelect.m_cText.m_cParams;
            pParams->SetText(m_sDeselectText);
            pParams->SetColor(CGuiInGame::DISABLED_TEXT);
            break;
        }
    case POWER_UNAVAILABLE:
        {
            CSWGuiTextParams* pParams = &m_lblSelect.m_cText.m_cParams;
            pParams->SetText(m_sSelectText);
            pParams->SetColor(CGuiInGame::DISABLED_TEXT);
            break;
        }
    case POWER_LOCKED:
        {
            CSWGuiTextParams* pParams = &m_lblSelect.m_cText.m_cParams;
            pParams->SetText(m_sDeselectText);
            pParams->SetColor(CGuiInGame::DISABLED_TEXT);
            break;
        }
    }
#else
    DeterminePower(nPower, m_nPowerState);
    m_nSelectedPower = nPower;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nPower);

    switch (m_nPowerState)
    {
    case POWER_AVAILABLE:
        {
            CSWGuiTextParams* pParams = &m_btnSelect.m_cText.m_cParams;
            pParams->SetText(m_sSelectText);
            pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
            m_btnSelect.m_cBorder.m_cParams.m_vColor =
                CGuiInGame::COLOR_NEW_GREEN;
            break;
        }
    case POWER_CHOSEN:
        {
            CSWGuiTextParams* pParams = &m_btnSelect.m_cText.m_cParams;
            pParams->SetText(m_sDeselectText);
            pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
            m_btnSelect.m_cBorder.m_cParams.m_vColor =
                CGuiInGame::COLOR_NEW_GREEN;
            break;
        }
    case POWER_UNAVAILABLE:
        {
            CSWGuiTextParams* pParams = &m_btnSelect.m_cText.m_cParams;
            pParams->SetText(m_sSelectText);
            pParams->SetColor(CGuiInGame::COLOR_NEW_GREEN);
            m_btnSelect.m_cBorder.m_cParams.m_vColor =
                CGuiInGame::DISABLED_ICON_COLOR;
            break;
        }
    case POWER_GRANTED:
    case POWER_LOCKED:
        {
            CSWGuiTextParams* pParams = &m_btnSelect.m_cText.m_cParams;
            pParams->SetText(m_sDeselectText);
            pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
            m_btnSelect.m_cBorder.m_cParams.m_vColor =
                CGuiInGame::DISABLED_ICON_COLOR;
            break;
        }
    }
#endif
    m_lblPower.m_cText.m_cParams.SetStrRef(pSpell->m_nNameStrRef);
    SetDescription(pSpell->m_nDescriptionStrRef);
}
// PC 0x00762790 GOG 0x007625B0 Xbox 0x0013D140
void CSWGuiPowersLevelUp::BuildButtons()
{
    int i;
    int j;
    int k;

    m_cChart.SetSkillStatusAll(CSWGuiSkillFlow::STATUS_UNAVAILABLE);
    for (i = 0; i < m_lGranted.num; i++)
    {
        m_cChart.SetSkillStatus(m_lGranted.element[i], CSWGuiSkillFlow::STATUS_GRANTED);
    }
    for (j = 0; j < m_lChosen.num; j++)
    {
        m_cChart.SetSkillStatus(m_lChosen.element[j], CSWGuiSkillFlow::STATUS_CHOSEN);
    }
    for (k = 0; k < m_lAvailable.num; k++)
    {
        if (m_bIsPC == 0 &&
            (m_lAvailable.element[k] == CSWSpell::FORCE_POWER_AFFECT_MIND ||
             m_lAvailable.element[k] == CSWSpell::FORCE_POWER_DOMINATE))
        {
            m_cChart.SetSkillStatus(m_lAvailable.element[k], 3);
        }
        else
        {
            m_cChart.SetSkillStatus(m_lAvailable.element[k], CSWGuiSkillFlow::STATUS_AVAILABLE);
        }
    }
    for (int m = 0; m < m_lLocked.num; m++)
    {
        m_cChart.SetSkillStatus(m_lLocked.element[m],
                                CSWGuiSkillFlow::STATUS_GRANTED_ALTERNATE);
    }
    if (m_nSelectedPower == -1)
    {
        m_lbPowers.AddControls(
            *reinterpret_cast<CExoArrayList<CSWGuiControl*>*>(&m_cChart.m_cFlows),
            FALSE, TRUE, FALSE);
        m_nSelectedPower = m_cChart.SetTopLeft();
    }
    m_cChart.SetSelectedSkill(m_nSelectedPower);
    unsigned char nRow = m_cChart.m_nSelectedRow;
    m_lbPowers.SetSelectedControl(nRow, FALSE);
    OnEnterPower(m_nSelectedPower);
    CExoString sRemaining(m_nPowersRemaining);
    m_lblRemainingSelections.m_cText.m_cParams.SetText(sRemaining);
}
// PC 0x00762950 GOG 0x00762770 Xbox 0x0013D2C0
void CSWGuiPowersLevelUp::BuildAvailableList()
{
    CExoString sName;
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;

    for (unsigned short nSpell = 0;
         nSpell < g_pRules->m_pSpellArray->GetNumSpells(); nSpell++)
    {
        if (m_lGranted.IndexOf(nSpell) != -1 ||
            m_lChosen.IndexOf(nSpell) != -1 ||
            m_lAvailable.IndexOf(nSpell) != -1 ||
            m_lLocked.IndexOf(nSpell) != -1 ||
            !pStats->CanChooseSpell(nSpell, m_nSpellLevel, &m_lChosen))
        {
            continue;
        }

        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
        if (pSpell->m_aMasterSpells[0] == -2 || pSpell->m_nNameStrRef == 0)
        {
            continue;
        }

        sName = pSpell->GetSpellNameText();
        BOOL bFound = FALSE;
        int i = 0;
        while (!bFound && i < m_lAvailable.num)
        {
            unsigned long nAvailable = m_lAvailable.element[i];
            if (g_pRules->m_pSpellArray->GetSpell(nAvailable)
                    ->GetSpellNameText() > sName)
            {
                bFound = TRUE;
            }
            else
            {
                i++;
            }
        }
        if (bFound)
        {
            m_lAvailable.Insert(nSpell, i);
        }
        else
        {
            m_lAvailable.Add(nSpell);
        }
    }
}

#ifndef _XBOX
void CSWGuiPowersLevelUp::OnPowerSelectionChanged(CSWGuiControl* pControl)  // PC 0x00762B90 GOG 0x007629B0
{
    CSWGuiSkillFlow* pFlow =
        static_cast<CSWGuiSkillFlow*>(m_lbPowers.GetSelectedControl());
#ifndef _XBOX
    unsigned int nPower =
        pFlow->SkillHitCheckMouse(m_lbPowers.m_nMouseX, m_lbPowers.m_nMouseY);
#endif
#ifndef _XBOX
    unsigned short nId = nPower;
#endif

#ifndef _XBOX
    m_cChart.SetSelectedSkill(nPower);
#endif
#ifndef _XBOX
    OnEnterPower(nId);
#endif
}
#endif
// PC 0x00762BE0 GOG 0x00762A00 Xbox 0x0013D4E0
void CSWGuiPowersLevelUp::InitiatePowers()
{
    CExoString sName;
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;

    for (unsigned char nClass = 0; nClass < pStats->GetNumClasses(); nClass++)
    {
        for (unsigned char nIndex = 0;
             nIndex < pStats->GetNumberKnownSpells(nClass, 0); nIndex++)
        {
            unsigned long nSpell = pStats->GetKnownSpell(nClass, 0, nIndex);
            BOOL bFound = FALSE;
            int i = 0;
            sName = g_pRules->m_pSpellArray->GetSpell(nSpell)
                        ->GetSpellNameText();
            while (!bFound && i < m_lGranted.num)
            {
                unsigned long nGranted = m_lGranted.element[i];
                if (g_pRules->m_pSpellArray->GetSpell(nGranted)
                        ->GetSpellNameText() > sName)
                {
                    bFound = TRUE;
                }
                else
                {
                    i++;
                }
            }
            if (bFound)
            {
                m_lGranted.Insert(nSpell, i);
            }
            else
            {
                m_lGranted.Add(nSpell);
            }
        }
    }

    m_bShowGrantedTutorial = 0;
    CExoArrayList<unsigned long> lGranted;
    pStats->AddGrantedPowers(&lGranted);
    if (lGranted.num > 0)
    {
        for (int i = 0; i < lGranted.num; i++)
        {
            m_lLocked.Add(lGranted.element[i]);
        }
        for (int i = lGranted.num - 1; i >= 0; i--)
        {
            if (m_lGranted.Contains(lGranted.element[i]))
            {
                lGranted.DelIndex(i);
            }
        }
        CSWGuiSkillInfoBox* pInfoBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pSkillInfoBox;
        pInfoBox->SetSkillList(lGranted, CSWGuiInGameSkillEntry::ABILITY_POWER);
        pInfoBox->SetMessage(111635);
        m_bShowGrantedTutorial = 1;
    }
    m_nPowersRemaining = pStats->ComputeNumberKnownSpellsLeft();
    m_nSpellLevel = m_nPowersRemaining + 1;
    BuildAvailableList();
    BuildButtons();
}
// PC 0x00763080 GOG 0x00762EA0 Xbox 0x0013D940
void CSWGuiPowersLevelUp::AddChosenPower(unsigned long nPower)
{
    int nIndex = m_lAvailable.IndexOf(nPower);
    if (nIndex == -1)
    {
        return;
    }
    m_lAvailable.DelIndex(nIndex);

    BOOL bInsert = FALSE;
    CExoString sName = g_pRules->m_pSpellArray->GetSpell(nPower)->GetSpellNameText();
    int i = 0;
    while (!bInsert)
    {
        if (i < m_lChosen.num)
        {
            int nSpell = m_lChosen.element[i];
            if (g_pRules->m_pSpellArray->GetSpell(nSpell)->GetSpellNameText() > sName)
                bInsert = TRUE;
            else
                i++;
        }
        else
            break;
    }
    m_nPowersRemaining--;
    if (bInsert)
    {
        m_lChosen.Insert(nPower, i);
    }
    else
    {
        m_lChosen.Add(nPower);
    }
    BuildAvailableList();
}
// PC 0x00763230 GOG 0x00763050 Xbox 0x0013DAB0
void CSWGuiPowersLevelUp::RemoveChosenPower(unsigned long nPower)
{
    int nIndex = m_lChosen.IndexOf(nPower);
    if (nIndex == -1)
    {
        return;
    }
    m_lChosen.DelIndex(nIndex);
    m_nPowersRemaining++;

    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
    BOOL bRemoved = FALSE;
    for (int i = 0; i < m_lChosen.num; i++)
    {
        int nSpell = m_lChosen.element[i];
        if (!pStats->HasSpellPrereq(g_pRules->m_pSpellArray->GetSpell(nSpell),
                                    &m_lChosen))
        {
            RemoveChosenPower(m_lChosen.element[i]);
            bRemoved = TRUE;
            break;
        }
    }
    if (!bRemoved)
    {
        m_lAvailable.num = 0;
        BuildAvailableList();
    }
}
// PC 0x00763320 GOG 0x00763140 Xbox 0x0013E400
void CSWGuiPowersLevelUp::OnRecommendButton()
{
    CExoArrayList<unsigned long> lRecommended;
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
    int i;

    pStats->AddDefaultPackageSpells(&lRecommended);
    while (m_lChosen.num != 0)
    {
        RemoveChosenPower(m_lChosen.element[0]);
    }
    for (i = 0; i < lRecommended.num; i++)
    {
        AddChosenPower(lRecommended.element[i]);
    }
    CSWGuiSkillInfoBox* pInfoBox =
        g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pSkillInfoBox;
    pInfoBox->SetSkillList(lRecommended, CSWGuiInGameSkillEntry::ABILITY_POWER);
    pInfoBox->SetMessage(0xA511);
    if (m_pManager->PanelExists(pInfoBox))
    {
        m_pManager->RemovePanel(pInfoBox);
    }
    m_pManager->AddPanel(pInfoBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    BuildButtons();
}
// PC 0x00763D40 GOG 0x00763B60 Xbox 0x0013E5D0
void CSWGuiPowersLevelUp::HandleInputEvent(int nEvent, int nState)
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
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            OnAcceptButton();
            break;
        case GUIEVENT_Y_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            OnRecommendButton();
            break;
        case GUIEVENT_X_BUTTON:
            OnPowerPicked(m_cChart.GetSelected());
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        case GUIEVENT_DPAD_LEFT:
        case GUIEVENT_DPAD_RIGHT:
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_UP:
        case GUIEVENT_LEFT_STICK_DOWN:
        case GUIEVENT_LEFT_STICK_LEFT:
        case GUIEVENT_LEFT_STICK_RIGHT:
            OnEnterPower(m_cChart.HandleInput(nEvent));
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
// PC 0x00763430 GOG 0x00763250 Xbox 0x0013E4E0
void CSWGuiPowersLevelUp::OnPowerPicked(unsigned long nPower)
{
    unsigned char nState;
    unsigned long nMessage;

    DeterminePower(nPower, nState);
    switch (nState)
    {
    case POWER_AVAILABLE:
        if (m_bIsPC == 0 &&
            (nPower == CSWSpell::FORCE_POWER_AFFECT_MIND ||
             nPower == CSWSpell::FORCE_POWER_DOMINATE))
        {
            nMessage = STRREF_POWER_RESTRICTED;
        }
        else if (m_nPowersRemaining > 0)
        {
            AddChosenPower(nPower);
            BuildButtons();
            return;
        }
        else
        {
            nMessage = STRREF_NO_POWERS_REMAINING;
        }
        break;
    case POWER_CHOSEN:
        RemoveChosenPower(nPower);
        BuildButtons();
        return;
    case POWER_GRANTED:
        nMessage = STRREF_POWER_GRANTED;
        break;
    case POWER_UNAVAILABLE:
        nMessage = STRREF_POWER_UNAVAILABLE;
        break;
    case POWER_LOCKED:
        nMessage = STRREF_POWER_LOCKED;
        break;
    default:
        return;
    }

    CSWGuiMessageBox* pMessageBox =
        g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
    pMessageBox->SetAllowCancel(FALSE);
    pMessageBox->SetCallback(NULL, NULL, NULL);
    pMessageBox->SetMessage(nMessage);
    m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}

#ifndef _XBOX
void CSWGuiPowersLevelUp::OnDoubleClick(CSWGuiControl* pControl)  // PC 0x00763520 GOG 0x00763340
{
    int nSelected = m_cChart.GetSelected();
    CSWGuiSkillFlow* pFlow =
        static_cast<CSWGuiSkillFlow*>(m_lbPowers.GetSelectedControl());
#ifndef _XBOX
    unsigned int nPower = pFlow->SkillHitCheckMouse(m_lbPowers.GetMouseX(),
                                                    m_lbPowers.GetMouseY());
#endif

#ifndef _XBOX
    if (nPower == nSelected)
    {
        OnPowerPicked((unsigned short)nPower);
    }
#endif
}
#endif
// PC 0x00762430 GOG 0x007621D0 Xbox 0x0013C9A0
void CSWGuiPowersLevelUp::DeterminePower(unsigned long nPower,
                                         unsigned char& nState)
{
    if (m_lGranted.IndexOf(nPower) != -1)
    {
        nState = POWER_GRANTED;
    }
    else if (m_lChosen.IndexOf(nPower) != -1)
    {
        nState = POWER_CHOSEN;
    }
    else if (m_lAvailable.IndexOf(nPower) != -1)
    {
        nState = POWER_AVAILABLE;
    }
    else if (m_lLocked.IndexOf(nPower) != -1)
    {
        nState = POWER_LOCKED;
    }
    else
    {
        nState = POWER_UNAVAILABLE;
    }
}

// PC 0x007624F0 GOG 0x00762290 Xbox 0x0013CA60
void CSWGuiPowersLevelUp::SetDescription(unsigned long nStrRef)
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

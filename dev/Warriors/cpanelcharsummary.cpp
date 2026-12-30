///////////////////////////////////////////////////////////////////////////////
//  cpanelcharsummary.cpp
//
//  The summary of the character before the game starts.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exo2da.h"
#include "vmachinecommands.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelcharselect.h"
#include "cpanelcharsummary.h"
#include "cpanelloadingscreen.h"
#include "cpanelmodelview.h"
#include "cappbase.h"
#include "ccombat.h"
#include "crebootinfo.h"
#include "cwartlktable.h"

#define STRREF_HELP_ACCEPT          130126
#define STRREF_HELP_BACK            130127
#define STRREF_LOSE_CHANGES         73131
#define STRREF_STARTING_STYLE_1     125770
#define STRREF_STARTING_STYLE_2     125771

// The room for the model above the panel.
#define MODELVIEW_TOP               -16

// Health, focus and chi of an ability: ten points each, from ten on.
#define ABILITY_BASE                10
#define ABILITY_POINTS              10.0f

// The columns of players.2da.
#define PLAYERS_APPEARANCE          1
#define PLAYERS_LOADING_SCREEN      18

extern int doframebuffer;
BOOL g_bStartNewGame = TRUE;

// PC 0x00540190
CPanelCharSummary::CPanelCharSummary(CGuiManager* pManager)
    : CGuiPanel(pManager)
{
    m_nAppearance = -1;
    m_nGender = -1;
    m_bCustomCharacter = FALSE;
    m_bStarting = FALSE;

    StartLoadFromLayout("lti_char_sum");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblName, "LabelName", TRUE);
    InitControl(m_lblBody, "LabelBody", TRUE);
    InitControl(m_lblMind, "LabelMind", TRUE);
    InitControl(m_lblSpirit, "LabelSpirit", TRUE);
    InitControl(m_lblBodyStat, "LabelBodyStat", TRUE);
    InitControl(m_lblMindStat, "LabelMindStat", TRUE);
    InitControl(m_lblSpiritStat, "LabelSpiritStat", TRUE);
    InitControl(m_lblHealth, "LabelHealth", TRUE);
    InitControl(m_lblFocus, "LabelFocus", TRUE);
    InitControl(m_lblChi, "LabelChi", TRUE);
    InitControl(m_lblHealthStat, "LabelHealthStat", TRUE);
    InitControl(m_lblFocusStat, "LabelFocusStat", TRUE);
    InitControl(m_lblChiStat, "LabelChiStat", TRUE);
    InitControl(m_lblModelBorder, "LabelModelBorder", TRUE);
    InitControl(m_lblStartStyle, "lStartStyle", TRUE);
    InitControl(m_lblProgBack, "LabelProgBack", TRUE);
    InitControl(m_pbBody, "ProgBarBody", TRUE);
    InitControl(m_pbMind, "ProgBarMind", TRUE);
    InitControl(m_pbSpirit, "ProgBarSpirit", TRUE);
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    InitControl(m_lblStyleHeader1, "lStyleHeader1", TRUE);
    InitControl(m_lblStyleHeader2, "lStyleHeader2", TRUE);
    InitControl(m_lbDesc, "LBDesc", TRUE);
    InitControl(m_lblType, "LabelType", TRUE);
    InitControl(m_lblTypeTitle, "LabelTypeTitle", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharSummary::OnOKButton);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharSummary::OnOKButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharSummary::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharSummary::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharSummary::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharSummary::OnEnter);
    SetActiveControl(&m_btnAccept, FALSE);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelCharSummary::OnRStick);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelCharSummary::OnRStick);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelCharSummary::OnBackButton);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCharSummary::OnBackButton);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelCharSummary::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelCharSummary::OnPageDown);
    StopLoadFromLayout();
    CGuiBorderParams& cBodyFill = m_pbBody.m_cFill.m_cParams;
    CGuiBorderParams& cMindFill = m_pbMind.m_cFill.m_cParams;
    CGuiBorderParams& cSpiritFill = m_pbSpirit.m_cFill.m_cParams;
    cBodyFill.m_bRoundTilesX = FALSE;
    cMindFill.m_bRoundTilesX = FALSE;
    cSpiritFill.m_bRoundTilesX = FALSE;

    GrabModelView();
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelView()->SetAnimation(CPanelModelView::CUSTOM_MODEL_ANIMATION_GREET);
    }
}

// PC 0x0053FC60
CPanelCharSummary::~CPanelCharSummary()
{
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelView()->RemoveParentPanel(this);
    }
}

void CPanelCharSummary::GrabModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pModelView == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    }
    pModelView->AddParentPanel(this);
}

// PC 0x0053FEE0
void CPanelCharSummary::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_bCustomCharacter)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
            pPanel->SetTextLabel(STRREF_LOSE_CHANGES);
            pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharSummary::OnBackAccept);
            pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelCharSummary::OnBackAccept);
            pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharSummary::OnBackAccept);
        }
        else
        {
            OnBackAccept(pControl, nParam);
        }
    }
}

// PC 0x0053F0F0
void CPanelCharSummary::OnBackAccept(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHAR_SUMMARY);
    ((CPanelCharacterSelect*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CHARACTER_SELECT))->ClearCustomData();
    ((CPanelCharacterSelect*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CHARACTER_SELECT))->UseCustomData();
    m_pManager->PlayGuiSound(GUI_SOUND_B_BUTTON);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
}

// PC 0x0053F160
void CPanelCharSummary::OnOKButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->PlayGuiSound(GUI_SOUND_START);
        m_bStarting = TRUE;
        if (m_pManager != NULL && m_pManager->AsWarriorsManager() != NULL)
        {
            m_pManager->AsWarriorsManager()->SetFade(FALSE, 0.0f, 2.0f, Vector(0.0f, 0.0f, 0.0f));
        }
    }
}

// PC 0x0053F1F0
void CPanelCharSummary::SetBody(int nBody)
{
    CExoString sText(nBody);
    m_lblBodyStat.m_cText.m_cParams.SetText(sText);
    m_lblBodyStat.m_nUserData = nBody;
    int nHealth = (int)((nBody + ABILITY_BASE) * ABILITY_POINTS);
    sText = nHealth;
    m_lblHealthStat.m_cText.m_cParams.SetText(sText);
    m_lblHealthStat.m_nUserData = nHealth;
}

// PC 0x0053F2D0
void CPanelCharSummary::SetMind(int nMind)
{
    CExoString sText(nMind);
    m_lblMindStat.m_cText.m_cParams.SetText(sText);
    m_lblMindStat.m_nUserData = nMind;
    int nFocus = (int)((nMind + ABILITY_BASE) * ABILITY_POINTS);
    sText = nFocus;
    m_lblFocusStat.m_cText.m_cParams.SetText(sText);
    m_lblFocusStat.m_nUserData = nFocus;
}

// PC 0x0053F3B0
void CPanelCharSummary::SetSpirit(int nSpirit)
{
    CExoString sText(nSpirit);
    m_lblSpiritStat.m_cText.m_cParams.SetText(sText);
    m_lblSpiritStat.m_nUserData = nSpirit;
    int nChi = (int)((nSpirit + ABILITY_BASE) * ABILITY_POINTS);
    sText = nChi;
    m_lblChiStat.m_cText.m_cParams.SetText(sText);
    m_lblChiStat.m_nUserData = nChi;
}

// PC 0x0053F490
void CPanelCharSummary::SetName(CExoString& sName)
{
    m_lblName.m_cText.m_cParams.SetText(sName);
}

// PC 0x00540B10
void CPanelCharSummary::Run()
{
    if (Kiosk)
    {
        SetupReboot();
        return;
    }
    int nBody = m_lblBodyStat.m_nUserData;
    int nMind = m_lblMindStat.m_nUserData;
    int nSpirit = m_lblSpiritStat.m_nUserData;
    int nMax = nBody + nMind + nSpirit - 6;
    m_pbBody.SetMaxValue(nMax + 2);
    m_pbMind.SetMaxValue(nMax + 2);
    m_pbSpirit.SetMaxValue(nMax + 2);
    m_pbBody.SetCurValue(0, 0.0f);
    m_pbMind.SetCurValue(0, 0.0f);
    m_pbSpirit.SetCurValue(0, 0.0f);
    m_pbBody.SetCurValue(nBody, 1.0f);
    m_pbMind.SetCurValue(nMind, 1.0f);
    m_pbSpirit.SetCurValue(nSpirit, 1.0f);
}

// PC 0x0053F4A0
void CPanelCharSummary::Draw(float fElapsed)
{
    if (E3 == BUILDTYPE_E3)
    {
        if (g_bStartNewGame)
        {
            g_bStartNewGame = FALSE;
            OnOKButton(NULL, 1);
        }
    }
    else
    {
        int nFrameBuffer = doframebuffer;
        doframebuffer = 0;
        CGuiPanel::Draw(fElapsed);
        doframebuffer = nFrameBuffer;
    }
}

// PC 0x00540BE0
void CPanelCharSummary::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);
    if (m_bStarting)
    {
        if (m_pManager->AsWarriorsManager()->IsFadeDone())
        {
            SetupReboot();
            m_bStarting = FALSE;
        }
    }
}

// PC 0x0054A970
void CPanelCharSummary::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x0053F4F0
void CPanelCharSummary::SetStartingStyle(int nStyle1, int nStyle2)
{
    unsigned int nStyle1Name;
    unsigned int nStyle2Name;
    if (nStyle1 >= 0)
    {
        unsigned int& nName1 = nStyle1Name;
        unsigned int& nName2 = nStyle2Name;
        nName1 = g_pAppBase->GetCombat()->GetStyleNameStrRef(nStyle1);
        nName2 = g_pAppBase->GetCombat()->GetStyleNameStrRef(nStyle2);
        m_lblStyleHeader1.m_cText.m_cParams.SetStrRef(nStyle1Name);
        m_lblStyleHeader1.m_nUserData = nStyle1;
        m_lblStyleHeader2.m_cText.m_cParams.SetStrRef(nStyle2Name);
        m_lblStyleHeader2.m_nUserData = nStyle2;
    }
    m_lbDesc.ClearItems();
    CGuiLabel* pProto = (CGuiLabel*)m_lbDesc.m_pProtoItem;
    CGuiExtent cExtent = pProto->m_cExtent;
    CGuiLabel* pLabel = new CGuiLabel;
    pLabel->Initialize(cExtent, pProto);
    CExoString sText;
    if (nStyle1 >= 0)
    {
        unsigned int nStyle1Description = g_pAppBase->GetCombat()->GetStyleDescriptionStrRef(nStyle1);
        unsigned int nStyle2Description = g_pAppBase->GetCombat()->GetStyleDescriptionStrRef(nStyle2);
        CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
        sText = pTlkTable->GetSimpleString(STRREF_STARTING_STYLE_1, TRUE, 0);
        sText = sText + pTlkTable->GetSimpleString(nStyle1Name, TRUE, 0) + CExoString("\n");
        sText = sText + pTlkTable->GetSimpleString(nStyle1Description, TRUE, 0);
        sText = sText + CExoString("\n\n");
        sText = sText + pTlkTable->GetSimpleString(STRREF_STARTING_STYLE_2, TRUE, 0);
        sText = sText + pTlkTable->GetSimpleString(nStyle2Name, TRUE, 0) + CExoString("\n");
        sText = sText + pTlkTable->GetSimpleString(nStyle2Description, TRUE, 0);
    }
    pLabel->m_cText.m_cParams.SetText(sText);
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    m_lbDesc.AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
    if (cExtent.m_nHeight > m_lbDesc.m_cExtent.m_nHeight)
    {
        m_lbDesc.SetItemsOversized(TRUE);
    }
    else
    {
        m_lbDesc.SetItemsOversized(FALSE);
    }
}

// PC 0x0053FA20
void CPanelCharSummary::SetType(unsigned long nStrRef)
{
    m_lblType.m_cText.m_cParams.SetStrRef(nStrRef);
}

void CPanelCharSummary::OnLStick(CGuiControl* pControl, long nParam)
{
}

// PC 0x0053FA30
void CPanelCharSummary::OnRStick(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
    else if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0053FA90
void CPanelCharSummary::PlaceModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pModelView->GetCurrentParent() == this)
    {
        pModelView->SetExtent(CGuiExtent(0, MODELVIEW_TOP, m_cExtent.m_nLeft, m_cExtent.m_nHeight));
    }
}

// PC 0x0053FF80
void CPanelCharSummary::SetupReboot()
{
    CRebootInfoNewGame* pRebootInfo = new CRebootInfoNewGame;
    pRebootInfo->m_nAppearance = m_nAppearance;
    pRebootInfo->m_nGender = m_nGender;
    pRebootInfo->m_nGamepad = g_pAppBase->m_cXbInput.m_nLastGamepad;
    pRebootInfo->m_nBody = m_lblBodyStat.m_nUserData;
    pRebootInfo->m_nMind = m_lblMindStat.m_nUserData;
    pRebootInfo->m_nSpirit = m_lblSpiritStat.m_nUserData;
    pRebootInfo->m_nHealth = m_lblHealthStat.m_nUserData;
    pRebootInfo->m_nFocus = m_lblFocusStat.m_nUserData;
    pRebootInfo->m_nChi = m_lblChiStat.m_nUserData;
    pRebootInfo->m_sName = m_lblName.m_cText.m_cParams.m_sText;
    pRebootInfo->m_nStyle1 = m_lblStyleHeader1.m_nUserData;
    pRebootInfo->m_nStyle2 = m_lblStyleHeader2.m_nUserData;
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(1);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
    int nScreenSet = GetLoadingScreenSet();
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(nScreenSet);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(STRREF_INVALID, TRUE);
    pRebootInfo->m_nScreenIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nScreenIndex;
    pRebootInfo->m_nMovieIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex;
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieIndex(-1, FALSE);
    pRebootInfo->m_nLoadMovie = -1;
    g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CHAR_SUMMARY);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_KEYBOARD);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CHARACTER_SELECT);
}

// PC 0x0053FAF0
int CPanelCharSummary::GetLoadingScreenSet()
{
    C2DA* p2DA = new C2DA("players", FALSE);
    p2DA->Load2DArray();
    int nScreenSet = 0;
    int nRows = p2DA->GetNumRows();
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        int nAppearance;
        if ((p2DA->GetINTEntry(nRow, PLAYERS_APPEARANCE, &nAppearance) ? nAppearance : 0) == m_nAppearance)
        {
            int nValue;
            nScreenSet = p2DA->GetINTEntry(nRow, PLAYERS_LOADING_SCREEN, &nValue) ? nValue : 0;
        }
    }
    delete p2DA;
    return nScreenSet;
}

void CPanelCharSummary::OnHelp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        SetStartingStyle(-1, -1);
    }
}

// PC 0x0053FBD0
void CPanelCharSummary::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnAccept)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
}

// PC 0x0053FC20
void CPanelCharSummary::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x0053FC40
void CPanelCharSummary::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

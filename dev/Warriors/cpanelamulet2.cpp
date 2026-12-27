///////////////////////////////////////////////////////////////////////////////
//  cpanelamulet2.cpp
//
//  The panels of the Dragon Amulet: the gems it holds and the player's
//  statistics.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdlib.h>
#include "exobase.h"
#include "vmachinecommands.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelingameloop.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "camulet.h"
#include "cgem.h"
#include "cinputtypemanager.h"
#include "cgameoptions.h"
#include "cwartlktable.h"
#include "cpanelamulet2.h"

#define STRREF_ORGANIZE_NOT_NEEDED  111127
#define STRREF_ORGANIZE_CONFIRM     129406
#define STRREF_IN_COMBAT            129681
#define STRREF_NO_AMULET            34425
#define STRREF_AMULET_FULL          129163
#define STRREF_GEM_TYPE_SLOTTED     114377
#define STRREF_TOTAL_GEMS           119400
#define STRREF_SLOTS_USED           129401
#define STRREF_EQUIP_GEM            77528
#define STRREF_REMOVE_GEM           129152
#define STRREF_EXIT                 115254

#define STRREF_HELP_SELECT          130135
#define STRREF_HELP_STATS           130136
#define STRREF_HELP_ORGANIZE        105923
#define STRREF_HELP_BACK            88618
#define STRREF_HELP_GEMS            130137
#define STRREF_HELP_NONE            130138
#define STRREF_HELP_STATS_BACK      130071

#define GUI_SOUND_GEM_REMOVED       14
#define GUI_SOUND_GEM_EQUIPPED      15

#define AMULET_NUM_BUTTONS          4

#define MAX_OF(a, b)                (((a) < (b)) ? (b) : (a))

// How strongly the amulet and its slots light up
static float g_fAmuletAlpha = 0.23f;
static float g_afSlotAlpha[AMULET_NUM_OPEN_SLOTS] = { 0.23f, 0.25f, 0.25f, 0.28f, 0.28f, 0.28f, 0.28f };

CExoArrayList<CGuiControl*> g_lControlsToDelete;

// The user data of a gem in the list: over zero the slot of the amulet and
// one, else the index in the player's collection with its sign turned.
static inline int GetAmuletSlot(CGuiControl* pControl)
{
    int nData = pControl->GetUserData();
    return nData > 0 ? nData - 1 : -1;
}

static inline int GetRepositoryIndex(CGuiControl* pControl)
{
    int nData = pControl->GetUserData();
    return nData <= 0 ? -nData : -1;
}

static inline void SetIgnoreMouse(CGuiControl& cControl, BOOL bIgnore)
{
    cControl.m_bIgnoreMouse = bIgnore;
    if (bIgnore)
    {
        cControl.m_bMouseClicks = FALSE;
        cControl.m_bHilightOnOver = FALSE;
        cControl.m_bSelectable = FALSE;
    }
}

static inline int GetFocusMax(CPlayerCreature* pPlayer)
{
    return (int)pPlayer->m_cFocus.GetStatMax();
}

// PC 0x00534600
CGuiEquipableGemButton::CGuiEquipableGemButton()
{
}

// PC 0x00534650
void CGuiEquipableGemButton::Draw(float fElapsed)
{
    CGuiIconTextButton::Draw(fElapsed);
    m_cAmuletIcon.Draw(fElapsed);
}

// PC 0x00534680
void CGuiEquipableGemButton::SetExtent(const CGuiExtent& cExtent)
{
    CGuiExtent cButton = cExtent;
    int nLeft = cExtent.m_nLeft;
    CGuiExtent cIcon = m_cAmuletIcon.m_cExtent;
    cButton.m_nLeft += cIcon.m_nWidth;
    cButton.m_nWidth -= cIcon.m_nWidth;
    CGuiIconTextButton::SetExtent(cButton);
    cIcon = m_cIcon.m_cExtent;
    cIcon.m_nLeft = nLeft;
    m_cAmuletIcon.SetExtent(cIcon);
}

// PC 0x00535A60
CPanelAmuletStats::CPanelAmuletStats(CManagerWarriors* pManager)
    : CPanelAmuletBase(pManager)
{
    StartLoadFromLayout("lti_amulet3");
    InitControl(m_btnBack, "ButtonBack", TRUE);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmuletStats::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelAmuletStats::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmuletStats::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelAmuletStats::OnExit);
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    pWarriorsManager->GetPanel(PANEL_HELP_BAR)->SetVisible(TRUE);
    InitControl(m_lblAmulet, "LabelAmulet", TRUE);
    InitControl(m_lbDescription, "LBDescription", TRUE);
    InitControl(m_lblBack, "LabelButtonB", TRUE);
    InitControl(m_lblBackText, "LabelButtonBText", TRUE);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    m_nNumSlots = m_pAmulet->GetMaxNumOpenSlots();
    m_pGemSlots = new CFlashingGem[m_nNumSlots];
    CExoString sSlot("LabelSlot_");
    CExoString sTag;
    for (int nSlot = 0; nSlot < m_nNumSlots; nSlot++)
    {
        sTag = sSlot;
        sTag = sTag + CExoString(nSlot + 1);
        InitControl(m_pGemSlots[nSlot], sTag, TRUE);
        m_pGemSlots[nSlot].m_cFlash.SetExtent(m_pGemSlots[nSlot].m_cBorder.m_cExtent);
        m_pGemSlots[nSlot].m_cFlash.m_cParams.SetFillImage("ui_impact");
    }
    switch (m_pAmulet->GetState())
    {
    case 1:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_1");
        break;
    case 2:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_2");
        break;
    case 3:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_3");
        break;
    case 4:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_4");
        break;
    }
    InitControl(m_lblBaseScores, "LabelBaseScores", TRUE);
    InitControl(m_lblBody, "LabelBody", TRUE);
    InitControl(m_lblHealth, "LabelHealth", TRUE);
    InitControl(m_lblSpirit, "LabelSpirit", TRUE);
    InitControl(m_lblChi, "LabelChi", TRUE);
    InitControl(m_lblMind, "LabelMind", TRUE);
    InitControl(m_lblFocus, "LabelFocus", TRUE);
    InitControl(m_lblStatsTitle, "lTitle", TRUE);
    InitControl(m_lblCharm1, "lCharm1", TRUE);
    InitControl(m_lblCharm2, "lCharm2", TRUE);
    InitControl(m_lblIntui1, "lIntui1", TRUE);
    InitControl(m_lblIntui2, "lIntui2", TRUE);
    InitControl(m_lblIntimi1, "lIntimi1", TRUE);
    InitControl(m_lblIntimi2, "lIntimi2", TRUE);
    InitControl(m_lblCharm, "lCharm", TRUE);
    InitControl(m_lblIntui, "lIntui", TRUE);
    InitControl(m_lblIntimi, "lIntimi", TRUE);
    InitControl(m_lblBodyDisplay, "LabelBodyDisplay", TRUE);
    InitControl(m_lblHealthDisp, "LabelHealthDisp", TRUE);
    InitControl(m_lblSpiritDisp, "LabelSpiritDisp", TRUE);
    InitControl(m_lblChiDisplay, "LabelChiDisplay", TRUE);
    InitControl(m_lblMindDisplay, "LabelMindDisplay", TRUE);
    InitControl(m_lblFocusDisp, "LabelFocusDisp", TRUE);
    InitControl(m_lblCharm1Score, "lCharm1Score", TRUE);
    InitControl(m_lblCharm2Score, "lCharm2Score", TRUE);
    InitControl(m_lblIntui1Score, "lIntui1Score", TRUE);
    InitControl(m_lblIntui2Score, "lIntui2Score", TRUE);
    InitControl(m_lblIntimi1Score, "lIntimi1Score", TRUE);
    InitControl(m_lblIntimi2Score, "lIntimi2Score", TRUE);
    InitControl(m_lblNumCharm, "lNumCharm", TRUE);
    InitControl(m_lblNumIntui, "lNumIntui", TRUE);
    InitControl(m_lblNumIntimi, "lNumIntimi", TRUE);
    StopLoadFromLayout();
    LoadAmulet();
    DisplayStats();
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelAmuletStats::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelAmuletStats::OnBackButton);
    SetActiveControl(&m_btnBack, FALSE);
}

// PC 0x00534790
void CPanelAmuletStats::DisplayStats()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    m_lblBodyDisplay.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nBody, 1)));
    m_lblSpiritDisp.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nSpirit, 1)));
    m_lblMindDisplay.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nMind, 1)));
    m_lblHealthDisp.m_cText.m_cParams.SetText(CExoString(MAX_OF((int)pPlayer->GetHealthBase(), 0)));
    m_lblChiDisplay.m_cText.m_cParams.SetText(CExoString(MAX_OF((int)pPlayer->GetChiBase(), 0)));
    m_lblFocusDisp.m_cText.m_cParams.SetText(CExoString(MAX_OF((int)pPlayer->m_cFocus.GetStatMax(), 0)));
    m_lblCharm1Score.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nBody, 1)));
    m_lblCharm2Score.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nMind, 1)));
    m_lblIntui1Score.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nSpirit, 1)));
    m_lblIntui2Score.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nMind, 1)));
    m_lblIntimi1Score.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nSpirit, 1)));
    m_lblIntimi2Score.m_cText.m_cParams.SetText(CExoString(MAX_OF(pPlayer->m_nBody, 1)));
    m_lblNumCharm.m_cText.m_cParams.SetText(CExoString(pPlayer->GetCharm()));
    m_lblNumIntui.m_cText.m_cParams.SetText(CExoString(pPlayer->GetIntuition()));
    m_lblNumIntimi.m_cText.m_cParams.SetText(CExoString(pPlayer->GetIntimidate()));
}

// PC 0x00534760
void CPanelAmuletStats::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AMULET_STATS);
    }
}

// PC 0x00534720
void CPanelAmuletStats::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_STATS_BACK);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_NONE);
    }
}

void CPanelAmuletStats::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_NONE);
}

// PC 0x00536F50
CPanelAmulet2::CPanelAmulet2(CManagerWarriors* pManager)
    : CPanelAmuletBase(pManager)
{
    StartLoadFromLayout("lti_amuletinv");
    InitControl(m_lbGems, "ListBoxGems", TRUE);
    if (m_pAmulet->GetState())
    {
        InitControl(m_lblAmulet, "LabelAmulet", TRUE);
    }
    InitControl(m_lbDescription, "LBDescription", TRUE);
    InitControl(m_lblLegend, "LLegend", TRUE);
    InitControl(m_lblAmu, "Lamu", TRUE);
    InitControl(m_btnSelect, "ButtonSelect", TRUE);
    InitControl(m_btnStats, "ButtonStats", TRUE);
    InitControl(m_btnOrganize, "ButtonOrganize", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    if (g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        CGuiButton* pButton = m_btnBack.AsButton();
        pButton->m_cText.m_cParams.SetStrRef(STRREF_EXIT);
    }
    m_btnSelect.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet2::OnEnter);
    m_btnSelect.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelAmulet2::OnExit);
    m_btnStats.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet2::OnEnter);
    m_btnStats.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelAmulet2::OnExit);
    m_btnOrganize.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet2::OnEnter);
    m_btnOrganize.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelAmulet2::OnExit);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet2::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelAmulet2::OnExit);
    m_lbGems.SetClickSelectItems(TRUE);
    m_lbGems.SetActivateSelection(TRUE);
    m_lbGems.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet2::OnEnter);
    m_lbGems.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmuletBase::OnEquipButtonPress);
    m_lbGems.AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelAmuletBase::OnSelectGem);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelAmulet2::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelAmulet2::OnListDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelAmulet2::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelAmulet2::OnPageDown);
    AddEvent(GUIEVENT_BACK, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelAmulet2::OnButtonLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelAmulet2::OnButtonRight);
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    pWarriorsManager->GetPanel(PANEL_HELP_BAR)->SetVisible(TRUE);
    InitControl(m_lblGemList, "LabelGemList", TRUE);
    InitControl(m_lblGemDsc, "LabelGemDsc", TRUE);
    InitControl(m_lblTotalText, "lTotalText", TRUE);
    InitControl(m_lblUsedText, "lUsedText", TRUE);
    BOOL bNoGems = !m_pAmulet->GetState() && g_pAppBase->GetCampaign()->GetPlayerCreature()->m_lGemRepository.num == 0;
    if (bNoGems)
    {
        InitControl(m_lblNoAmulet, "LabelNoAmulet", TRUE);
    }
    int nNumSlots = m_pAmulet->GetMaxNumOpenSlots();
    m_nNumSlots = nNumSlots;
    m_pGemSlots = new CFlashingGem[nNumSlots];
    CExoString sSlot("LabelSlot_");
    CExoString sTag;
    for (int nSlot = 0; nSlot < m_nNumSlots; nSlot++)
    {
        sTag = sSlot;
        sTag = sTag + CExoString(nSlot + 1);
        InitControl(m_pGemSlots[nSlot], sTag, TRUE);
        m_pGemSlots[nSlot].m_cFlash.SetExtent(m_pGemSlots[nSlot].m_cBorder.m_cExtent);
        m_pGemSlots[nSlot].m_cFlash.m_cParams.SetFillImage("ui_impact");
        m_pGemSlots[nSlot].m_cBorder.m_cParams.SetAlpha(g_afSlotAlpha[nSlot]);
    }
    m_lblAmulet.m_cBorder.m_cParams.SetAlpha(g_fAmuletAlpha);
    if (!bNoGems && Kiosk != 1)
    {
        m_btnSelect.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmuletBase::OnEquipButtonPress);
        m_btnSelect.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelAmuletBase::OnEquipButtonPress);
        m_btnStats.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmuletBase::OnGoToCharStats);
        m_btnStats.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelAmuletBase::OnGoToCharStats);
        m_btnOrganize.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmuletBase::OnReorderButtonPress);
        m_btnOrganize.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelAmuletBase::OnReorderButtonPress);
    }
    switch (m_pAmulet->GetState())
    {
    case 1:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_1");
        break;
    case 2:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_2");
        break;
    case 3:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_3");
        break;
    case 4:
        m_lblAmulet.m_cBorder.m_cParams.SetFillImage("ui_amulet_4");
        break;
    }
    StopLoadFromLayout();
    CGuiListBox& lbDescription = m_lbDescription;
    m_lblDescription.Initialize(lbDescription.GetProtoItem()->m_cExtent, (CGuiLabel*)lbDescription.GetProtoItem());
    m_lbDescription.SetAutoScroll(0.01f, 0.01f);
    m_lbDescription.SetAutoScrollSpeed(0.0f, 0.0f);
    Refresh(FALSE);
    if (Kiosk == 1)
    {
        m_lblSelectText.m_cEventScheduler.AddEventFade(1.0f, 0.5f, 0.5f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblStatsText.m_cEventScheduler.AddEventFade(1.0f, 0.5f, 0.5f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    if (!m_pAmulet->GetState() || g_pAppBase->GetCampaign()->GetPlayerCreature()->GetLevelUpDisabled())
    {
        m_lblStats.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.5f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblStatsText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.5f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblSelect.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.5f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblSelectText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.5f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    int nNumGems = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_lGemRepository.num;
    if (nNumGems + m_pAmulet->GetMaxNumOpenSlots() <= 0)
    {
        SetIgnoreMouse(m_btnSelect, TRUE);
        m_btnSelect.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        SetIgnoreMouse(m_btnStats, TRUE);
        m_btnStats.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        SetIgnoreMouse(m_btnOrganize, TRUE);
        m_btnOrganize.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        SetActiveControl(&m_btnBack, FALSE);
    }
    else
    {
        SetActiveControl(&m_btnSelect, FALSE);
    }
    SetTotalGemsText();
    SetUsedSlotsText();
}
//
//
//

// PC 0x00534570
void CPanelAmulet2::SetActiveButton(int nButton)
{
    switch (nButton)
    {
    case 0:
        SetActiveControl(&m_btnSelect, FALSE);
        break;
    case 1:
        SetActiveControl(&m_btnStats, FALSE);
        break;
    case 2:
        SetActiveControl(&m_btnOrganize, FALSE);
        break;
    default:
        SetActiveControl(&m_btnBack, FALSE);
        break;
    }
}

// PC 0x00534490
void CPanelAmulet2::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnSelect)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT);
    }
    else if (pControl == &m_btnStats)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_STATS);
    }
    else if (pControl == &m_btnOrganize)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ORGANIZE);
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else if (pControl == &m_lbGems)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_GEMS);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_NONE);
    }
}

// PC 0x00534550
void CPanelAmulet2::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_NONE);
}

void CPanelAmulet2::OnListUp(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbGems)
    {
        m_lbGems.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

void CPanelAmulet2::OnListDown(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbGems)
    {
        m_lbGems.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x005345C0
void CPanelAmulet2::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDescription.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x005345E0
void CPanelAmulet2::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDescription.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x00534FB0
void CPanelAmulet2::OnButtonLeft(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        m_nActiveButton--;
        if (m_nActiveButton < 0)
        {
            m_nActiveButton = AMULET_NUM_BUTTONS - 1;
        }
        SetActiveButton(m_nActiveButton);
    }
}

// PC 0x00534FE0
void CPanelAmulet2::OnButtonRight(CGuiControl* pControl, long nParam)
{
    if (nParam < 0)
    {
        m_nActiveButton++;
        if (m_nActiveButton > AMULET_NUM_BUTTONS - 1)
        {
            m_nActiveButton = 0;
        }
        SetActiveButton(m_nActiveButton);
    }
}

// PC 0x00534090
CPanelAmuletBase::CPanelAmuletBase(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_pAmulet = &g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cAmulet;
    m_pGemSlots = NULL;
    m_pInputTypeManager = NULL;
    m_fPulsePeriod = 4.0f / ((rand() % 100) * (3.0f / 99.0f) + 1.0f);
}

// PC 0x00534BA0
CPanelAmuletBase::~CPanelAmuletBase()
{
    if (m_pGemSlots != NULL)
    {
        delete[] m_pGemSlots;
        m_pGemSlots = NULL;
    }
    delete m_pInputTypeManager;
    m_pInputTypeManager = NULL;
}

// PC 0x005342B0
void CPanelAmuletBase::HandleInputEvent(int nEvent, long nParam)
{
    if (nParam)
    {
        switch (nEvent)
        {
        case GUIEVENT_RSTICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_UP, nParam);
            break;
        case GUIEVENT_RSTICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, nParam);
            break;
        }
    }
    if (m_pInputTypeManager != NULL && nParam && nEvent >= GUIEVENT_BACK && nEvent <= GUIEVENT_CANCEL)
    {
        if (!m_sExitScript.IsEmpty())
        {
            g_pAppBase->GetVirtualMachine()->RunScript(&m_sExitScript, 0xFFFFFFFF, FALSE);
        }
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AMULET);
    }
    if (m_pAmulet->GetState() || nEvent != GUIEVENT_X)
    {
        CGuiPanel::HandleInputEvent(nEvent, nParam);
    }
}

// PC 0x00536D30
void CPanelAmuletBase::Refresh(BOOL bSelectNext)
{
    CGuiListBox::COrganizationInfo cInfo = m_lbGems.GetOrganizationInfo();
    LoadGemList();
    LoadAmulet();
    if (cInfo.m_nSelectedItem >= 0)
    {
        m_lbGems.SetOrganizationInfo(cInfo);
        if (bSelectNext && !cInfo.m_bTopAnchored && cInfo.m_nSelectedItem + 1 < m_lbGems.GetNumItems())
        {
            m_lbGems.SetSelectedControl(cInfo.m_nSelectedItem + 1, FALSE);
        }
    }
    else if (m_lbGems.GetNumItems() > 0)
    {
        m_lbGems.SetSelectedControl(0, FALSE);
    }
    float fAlpha = !g_pAppBase->GetCampaign()->GetPlayerCreature()->IsGemRepositorySortedByPrice() && m_lbGems.GetNumItems() != 0 ? 1.0f : 0.5f;
    m_lblOrganizeText.m_cEventScheduler.AddEventFade(0.0f, fAlpha, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00536A90
void CPanelAmuletBase::LoadGemList()
{
    CExoArrayList<CGuiControl*> lControls;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nNumSlots = m_pAmulet->GetMaxNumOpenSlots();
    int i;
    for (i = 0; i < nNumSlots; i++)
    {
        if (m_pAmulet->m_pGems[i] != NULL)
        {
            CGuiControl* pControl = CreateGemControl(m_pAmulet->m_pGems[i], TRUE);
            pControl->SetUserData(i + 1);
            lControls.Add(pControl);
        }
    }
    int nNumGems = pPlayer->m_lGemRepository.num;
    for (i = nNumGems - 1; i >= 0; i--)
    {
        CGem* pGem = pPlayer->m_lGemRepository[i];
        EXOASSERT(pGem);
        CGuiControl* pControl = CreateGemControl(pGem, FALSE);
        pControl->SetUserData(-i);
        lControls.Add(pControl);
    }
    for (i = 0; i < m_lbGems.GetNumItems(); i++)
    {
        g_lControlsToDelete.Add(m_lbGems.GetControl(i));
    }
    m_lbGems.AddControls(lControls, FALSE, FALSE, TRUE, TRUE);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x005357E0
CGuiEquipableGemButton* CPanelAmuletBase::CreateGemControl(CGem* pGem, BOOL bEquipped)
{
    EXOASSERT(pGem);
    CGuiEquipableGemButton* pButton = new CGuiEquipableGemButton;
    CGuiButton* pProto = (CGuiButton*)m_lbGems.GetProtoItem();
    pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite,
                        m_lbGems.GetItemWidth() - pProto->m_cExtent.m_nHeight, pProto->m_cExtent.m_nHeight, 0);
    pButton->m_cText.SetStrRef(pGem->GetNameStrRef());
    CResRef cIcon = pGem->m_cIcon;
    CResRef cIconHilite = pGem->m_cIcon;
    cIconHilite += "h";
    pButton->InitializeIcon(cIcon, cIconHilite, "i_amulet_on", TRUE, 2);
    pButton->m_bFixedIconSize = TRUE;
    CGuiExtent cExtent = pButton->m_cExtent;
    int nHeight = pButton->m_cText.GetIdealHeight(-1);
    if (cExtent.m_nHeight < nHeight)
    {
        cExtent.m_nHeight = nHeight;
        pButton->CGuiButton::SetExtent(cExtent);
    }
    if (bEquipped)
    {
        pButton->m_cAmuletIcon.m_cParams.SetFillImage("ui_amuicon");
        pButton->m_cAmuletIcon.SetExtent(pButton->m_cIcon.m_cExtent);
    }
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmuletBase::OnSelectGem);
    pButton->m_nClickSound = GUISOUND_NONE;
    pButton->m_cText.SetAlignment((pButton->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
    return pButton;
}

// PC 0x00535610
void CPanelAmuletBase::LoadAmulet()
{
    CExoArrayList<CGuiControl*> lControls;
    int nNumSlots = m_pAmulet->GetMaxNumOpenSlots();
    for (int i = 0; i < nNumSlots; i++)
    {
        CGem* pGem = m_pAmulet->m_pGems[i];
        CResRef cIcon;
        if (pGem != NULL)
        {
            cIcon = CResRef(pGem->m_cIcon);
        }
        CFlashingGem* pSlot = &m_pGemSlots[i];
        if (pSlot != NULL)
        {
            pSlot->m_cBorder.m_cParams.SetFillImage(cIcon);
        }
    }
}

// PC 0x00534DB0
void CPanelAmuletBase::SetDescription(unsigned int nStrRef)
{
    CGuiListBox* pList = &m_lbDescription;
    CGuiLabel* pLabel = &m_lblDescription;
    if (nStrRef)
    {
        pLabel->m_cText.m_cParams.SetStrRef(nStrRef);
    }
    else
    {
        pLabel->m_cText.m_cParams.SetText("");
    }
    pList->ClearItems();
    CGuiExtent cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    if (cExtent.m_nHeight < 1)
    {
        cExtent.m_nHeight = pLabel->m_cText.GetFontHeight();
    }
    pLabel->SetExtent(cExtent);
    CGuiControl* pControl = pLabel;
    pList->AddControls(&pControl, 1, FALSE, FALSE, FALSE, TRUE);
    pList->SetSelectedControl(pLabel, FALSE);
    pList->SetItemsOversized(pList->IsOversized());
}

//
//
//
//
//
//
// PC 0x00535550
void CPanelAmuletBase::OnSelectGem(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && nParam <= 2)
    {
        if (m_pLastSelected != NULL && m_pLastSelected == pControl)
        {
            OnEquipButtonPress(pControl, nParam);
            return;
        }
        m_pLastSelected = pControl;
        CGem* pGem = GetGemFromListboxControl(pControl, NULL);
        EXOASSERT(pGem);
        SetDescription(pGem->m_nDescStrRef);
        m_lblSelectText.m_cText.m_cParams.SetStrRef(GetAmuletSlot(pControl) >= 0 ? STRREF_REMOVE_GEM : STRREF_EQUIP_GEM);
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00535080
CGem* CPanelAmuletBase::GetGemFromListboxControl(CGuiControl* pControl, int* pbEquipped)
{
    CGem* pGem;
    int nSlot = GetAmuletSlot(pControl);
    if (nSlot >= 0)
    {
        pGem = m_pAmulet->m_pGems[nSlot];
        if (pbEquipped != NULL)
        {
            *pbEquipped = TRUE;
        }
    }
    else
    {
        int nIndex = GetRepositoryIndex(pControl);
        EXOASSERT(nIndex >= 0);
        pGem = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_lGemRepository[nIndex];
        if (pbEquipped != NULL)
        {
            *pbEquipped = FALSE;
        }
    }


    // A gem of the list is always one of the two
    EXOASSERT(pGem);
    return pGem;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00535160
void CPanelAmuletBase::OnEquipButtonPress(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_lbGems.GetSelectedItem() >= 0)
    {
        CGuiControl* pSelected = m_lbGems.GetSelectedControl();
        BOOL bEquipped = FALSE;
        CGem* pGem = GetGemFromListboxControl(pSelected, &bEquipped);
        EXOASSERT(pGem);
        int nGemId = pGem->m_nGemId;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState())
        {
            if (bEquipped || m_pAmulet->GetState())
            {
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
                m_pManager->AsWarriorsManager()->GetConfirmation()->HideCancelButton(TRUE);
                m_pManager->AsWarriorsManager()->GetConfirmation()->SetTextLabel(STRREF_IN_COMBAT);
                return;
            }
        }
        else if (bEquipped)
        {
            int nSlot = GetAmuletSlot(pSelected);
            g_pAppBase->GetCampaign()->GetPlayerCreature()->MoveGemFromAmuletToInventory(nSlot);
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_GEM_REMOVED);
            Refresh(FALSE);
            SetUsedSlotsText();
            return;
        }
        if (!m_pAmulet->GetState())
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            m_pManager->AsWarriorsManager()->GetConfirmation()->HideCancelButton(TRUE);
            m_pManager->AsWarriorsManager()->GetConfirmation()->SetTextLabel(STRREF_NO_AMULET);
            return;
        }
        if (!g_pAppBase->GetCampaign()->GetPlayerCreature()->CanEquipGem(nGemId))
        {
            int nStrRef = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGemAlignmentStrRef(nGemId);
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            m_pManager->AsWarriorsManager()->GetConfirmation()->HideCancelButton(TRUE);
            m_pManager->AsWarriorsManager()->GetConfirmation()->SetTextLabel(nStrRef);
            return;
        }
        int nNumSlots = m_pAmulet->GetMaxNumOpenSlots();
        int nSlot;
        for (nSlot = 0; nSlot < nNumSlots; nSlot++)
        {
            CGem* pSlotGem = m_pAmulet->m_pGems[nSlot];
            if (pGem->m_nUniqueSet && pSlotGem != NULL && pGem->m_nUniqueSet == pSlotGem->m_nUniqueSet)
            {
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
                m_pManager->AsWarriorsManager()->GetConfirmation()->HideCancelButton(TRUE);
                m_pManager->AsWarriorsManager()->GetConfirmation()->SetTextLabel(STRREF_GEM_TYPE_SLOTTED);
                return;
            }
        }
        nNumSlots = m_pAmulet->GetMaxNumOpenSlots();
        for (nSlot = 0; nSlot < nNumSlots; nSlot++)
        {
            if (m_pAmulet->m_pGems[nSlot] == NULL)
            {
                break;
            }
        }
        if (nSlot == nNumSlots)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            m_pManager->AsWarriorsManager()->GetConfirmation()->HideCancelButton(TRUE);
            m_pManager->AsWarriorsManager()->GetConfirmation()->SetTextLabel(STRREF_AMULET_FULL);
            return;
        }
        int nIndex = GetRepositoryIndex(pSelected);
        g_pAppBase->GetCampaign()->GetPlayerCreature()->MoveGemFromInventoryToAmulet(nIndex, nSlot);
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_GEM_EQUIPPED);
        Refresh(TRUE);
        SetUsedSlotsText();
    }
}

// PC 0x00534370
void CPanelAmuletBase::OnGoToCharStats(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_AMULET_STATS, 0);
    }
}

// PC 0x00536E60
void CPanelAmuletBase::OnReorderButtonPress(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
        if (!g_pAppBase->GetCampaign()->GetPlayerCreature()->IsGemRepositorySortedByPrice())
        {
            CPanelConfirmation* pConfirm = m_pManager->AsWarriorsManager()->GetConfirmation();
            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmuletBase::OnReorderConfirmed);
            pConfirm = m_pManager->AsWarriorsManager()->GetConfirmation();
            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelAmuletBase::OnReorderConfirmed);
            m_pManager->AsWarriorsManager()->GetConfirmation()->SetTextLabel(STRREF_ORGANIZE_CONFIRM);
        }
        else
        {
            m_pManager->AsWarriorsManager()->GetConfirmation()->HideCancelButton(TRUE);
            m_pManager->AsWarriorsManager()->GetConfirmation()->SetTextLabel(STRREF_ORGANIZE_NOT_NEEDED);
        }
    }
}

// PC 0x00536E10
void CPanelAmuletBase::OnReorderConfirmed(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SortGemRepositoryByPrice();
        Refresh(FALSE);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}

// PC 0x00534F00
void CPanelAmuletBase::SetTotalGemsText()
{
    CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_TOTAL_GEMS, TRUE, FALSE);
    int nNumGems = m_lbGems.GetNumItems();
    CExoString sText;
    sText.Format(sFormat.CStr(), nNumGems);
    m_lblTotalText.m_cText.m_cParams.SetText(sText);
}

// PC 0x005343B0
void CPanelAmuletBase::SetUsedSlotsText()
{
    CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_SLOTS_USED, TRUE, FALSE);
    int nNumSlots = 0;
    int nUsedSlots = 0;
    if (m_pAmulet != NULL)
    {
        nNumSlots = m_pAmulet->GetMaxNumOpenSlots();
        int nUsed = nNumSlots - m_pAmulet->GetNumEmptySlots();
        nUsedSlots = MAX_OF(nUsed, 0);
    }
    CExoString sText;
    sText.Format(sFormat.CStr(), nUsedSlots, nNumSlots);
    m_lblUsedText.m_cText.m_cParams.SetText(sText);
}

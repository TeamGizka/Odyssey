///////////////////////////////////////////////////////////////////////////////
//  cpanelcharselect.cpp
//
//  The character selection panel of a new game.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exo2da.h"
#include "vmachinecommands.h"
#include "../Aurora/aurora.h"
#include "cguimanager.h"
#include "cguikeyboard.h"
#include "cpanelcharselect.h"
#include "cpanelcharsummary.h"
#include "cpanelcustomstats.h"
#include "cpanelcustomstyle.h"
#include "cpanelhelpbar.h"
#include "cpanelmenu.h"
#include "cpanelmodelview.h"
#include "cappbase.h"
#include "ccombat.h"
#include "crules.h"
#include "cwartlktable.h"
#include "worldtimer.h"

// The help texts of the controls.
#define STRREF_HELP_CHARACTER       130139
#define STRREF_HELP_ACCEPT          130126
#define STRREF_HELP_MAIN_MENU       130088
#define STRREF_HELP_CUSTOMIZE       130140
#define STRREF_HELP_HELP            130104
#define STRREF_HELP_MASTER          130254

#define STRREF_ENTER_NAME           301
#define STRREF_CUSTOM_CHARACTER     30279
#define STRREF_CUSTOM_DESCRIPTION   51696
#define STRREF_NO_STYLE             35668
#define STRREF_SELECT_CHARACTER     130648

// SetDescription without a player.
#define PLAYER_CUSTOM               -1
#define PLAYER_HELP                 -5

// The players the kiosk version offers.
#define KIOSK_LAST_PLAYER           2

// The room for the model above the panel.
#define MODELVIEW_TOP               -16

// CPlayerSelectData::m_nSelectable
#define PLAYER_SELECTABLE_ALWAYS    1
#define PLAYER_SELECTABLE_PREORDER  2

// The columns of players.2da.
#define PLAYERS_APPEARANCE          1
#define PLAYERS_NAME                2
#define PLAYERS_STYLE1              3
#define PLAYERS_STYLE2              4
#define PLAYERS_BODY                5
#define PLAYERS_MIND                6
#define PLAYERS_SPIRIT              7
#define PLAYERS_HEALTH              8
#define PLAYERS_FOCUS               9
#define PLAYERS_CHI                 10
#define PLAYERS_DESCRIPTION         11
#define PLAYERS_GENDER              12
#define PLAYERS_SELECTABLE          13
#define PLAYERS_IDLE_ANIMATION      14
#define PLAYERS_RARE_ANIMATION      15
#define PLAYERS_TYPE                16
#define PLAYERS_HIDE_IN_KIOSK       17

// The columns of appearance.2da.
#define APPEARANCE_MODEL            1
#define APPEARANCE_PORTRAIT         25

// The rare animation of the character is played once in so many.
#define RARE_ANIMATION_CHANCE       50
#define GENDER_FEMALE               1

// INFERRED: an unread rectangle in the executable, stored as the other panels store theirs.
// DEBT: the name, and which of the panels from the amulet to this one it belongs to.
static CGuiExtent s_cDescriptionExtent(215, 130, 365, 260);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0053E560
CPanelCharacterSelect::CPanelCharacterSelect(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_pModel = NULL;
    m_nCurrentPlayer = -1;
    m_pRebootInfo = NULL;
    m_bCustomPlayer = 0;
    m_pCustomData = NULL;

    StartLoadFromLayout("lti_char_select2");
    AddEvent(GUIEVENT_LTRIGGER, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnLeftTrigger);
    AddEvent(GUIEVENT_RTRIGGER, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnRight);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnRStickDown);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnBackButton);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnBackButton);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnPageDown);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnTechnique, "ButtonTechnique", TRUE);
    InitControl(m_btnHelp, "ButtonHelp", TRUE);
    InitControl(m_btnName, "bNameStr", TRUE);
    InitControl(m_btnMaster, "ButtonMaster", TRUE);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnEnter);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnSelectButton);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnSelectButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnEnter);
    m_btnTechnique.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnCustomizeButton);
    m_btnTechnique.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnCustomizeButton);
    m_btnTechnique.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnEnter);
    m_btnHelp.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnHelp);
    m_btnHelp.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnHelp);
    m_btnHelp.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnEnter);
    m_btnHelp.SetVisible(FALSE);
    m_btnMaster.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnMaster);
    m_btnMaster.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnMaster);
    m_btnMaster.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnEnter);
    BOOL bSaveExists = g_pAppBase->m_bJadeMasterSaveExists;
    if (!bSaveExists)
    {
        m_btnMaster.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    m_btnName.AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnLeft);
    m_btnName.AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnRight);
    m_btnName.AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnMouseWheel);
    m_btnName.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnNameClick);
    m_btnName.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnEnter);
    m_btnName.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelCharacterSelect::OnExit);
    CPanelHelpBar* pHelpBar = pManager->AsWarriorsManager()->GetHelpBar();
    pHelpBar->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lblArrowLeft, "LabelArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "LabelArrowRight", TRUE);
    InitControl(m_lblName, "LabelName", TRUE);
    InitControl(m_lblDescription, "LabelDescStr", TRUE);
    InitControl(m_lblStyle, "LabelStyleStr", TRUE);
    InitControl(m_lblStyle1, "lStyle1", TRUE);
    InitControl(m_lblStyle2, "lStyle2", TRUE);
    InitControl(m_lblMind, "LabelMind", TRUE);
    InitControl(m_lblSpirit, "LabelSpirit", TRUE);
    InitControl(m_lblBody, "LabelBody", TRUE);
    InitControl(m_pbMind, "ProgressMind", TRUE);
    InitControl(m_pbBody, "ProgressBody", TRUE);
    InitControl(m_pbSpirit, "ProgressSpirit", TRUE);
    InitControl(m_lbDescription, "ListBoxDescStr", TRUE);
    InitControl(m_lblType, "LabelStatDesc", TRUE);
    InitControl(m_lblTypeTitle, "LabelStatDescT", TRUE);
    InitControl(m_lblModelBorder, "LabelModelBorder", TRUE);
    InitControl(m_lblBodyStat, "LabelBodyStat", TRUE);
    InitControl(m_lblMindStat, "LabelMindStat", TRUE);
    InitControl(m_lblSpiritStat, "LabelSpiritStat", TRUE);
    StopLoadFromLayout();

    SetActiveControl(&m_btnName, FALSE);
    CreatePlayersFrom2DA();
    CGuiExtent cExtent = m_cExtent;
    SetExtent(cExtent);
    SetValidRangesOnProgressBars();
    int nCount = m_lPlayers.num;
    int nStart = rand() % nCount;
    m_nCurrentPlayer = nStart;
    if (Kiosk)
    {
        do
        {
            if (!m_lPlayers[m_nCurrentPlayer]->m_bHideInKiosk)
            {
                break;
            }
            m_nCurrentPlayer = (m_nCurrentPlayer + 1) % m_lPlayers.num;
        } while (m_nCurrentPlayer != nStart);
    }
    m_nStatOffset = 0;
    UpdateStats(0);
    g_pAppBase->m_bInMainMenu = FALSE;
    m_lblDescription.SetVisible(FALSE);
    ClearCustomData();
}

//
// PC 0x0053D2E0
CPanelCharacterSelect::~CPanelCharacterSelect()
{
    for (int nPlayer = 0; nPlayer < m_lPlayers.GetSize(); nPlayer++)
    {
        delete m_lPlayers[nPlayer];
    }
    m_lPlayers.SetSize(0);
    g_pAppBase->m_bInMainMenu = TRUE;
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelView()->RemoveParentPanel(this);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_MODEL_VIEW);
    }
}

// PC 0x0053D950
void CPanelCharacterSelect::Draw(float fElapsed)
{
    if (m_pModel != NULL && m_pModel->GetNumberAnimations() <= 1)
    {
        m_pModel->PlayAnimation(GetRandomAnimation().CStr(), 1.0f, 'a', 0.0f, 0.5f, NULL);
    }
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_CHARACTER_MODEL_SELECT) == NULL && m_pManager->AsWarriorsManager()->GetPanel(PANEL_CHAR_SUMMARY) == NULL)
    {
        CGuiPanel::Draw(fElapsed);
    }
}

// PC 0x0053C8A0
void CPanelCharacterSelect::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x0053C380
void CPanelCharacterSelect::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        CPanelHelpBar* pHelpBar = m_pManager->AsWarriorsManager()->GetHelpBar();
        pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_SELECT);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MENU, 0);
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU)->SetVisible(TRUE);
        ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ReloadRoomParameters();
        if (E3 != BUILDTYPE_NORMAL)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_E3_START, 0);
            ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ShowTitleControls(FALSE);
        }
        else
        {
            ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ShowMenu(TRUE, 0.0f);
        }
    }
}

// PC 0x0053C4A0
void CPanelCharacterSelect::OnMouseWheel(CGuiControl* pControl, long nParam)
{
    if (((CGuiMouseInfo*)nParam)->m_nWheel > 0)
    {
        m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
    }
    else
    {
        m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, -1);
    }
}

// PC 0x0053C4E0
void CPanelCharacterSelect::OnMaster(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (g_pAppBase->m_bJadeMasterSaveExists)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_MASTER, 0);
        }
        else
        {
            m_pManager->PlayGuiSound(GUI_SOUND_B_BUTTON);
        }
    }
}

// PC 0x0053C520
void CPanelCharacterSelect::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnName)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CHARACTER);
        m_lblArrowLeft.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
        m_lblArrowRight.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    else if (pControl == &m_btnAccept)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_MAIN_MENU);
    }
    else if (pControl == &m_btnTechnique)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CUSTOMIZE);
    }
    else if (pControl == &m_btnHelp)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_HELP);
    }
    else if (pControl == &m_btnMaster)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_MASTER);
    }
}

// PC 0x0053C610
void CPanelCharacterSelect::OnExit(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnName)
    {
        m_lblArrowLeft.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
        m_lblArrowLeft.m_cBorder.m_cParams.SetAlpha(1.0f);
        m_lblArrowRight.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
        m_lblArrowRight.m_cBorder.m_cParams.SetAlpha(1.0f);
    }
}

// PC 0x0053C660
void CPanelCharacterSelect::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDescription.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x0053C680
void CPanelCharacterSelect::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDescription.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x0053C6A0
void CPanelCharacterSelect::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0053DA20
void CPanelCharacterSelect::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        BOOL bAvailable = !Kiosk || (m_nCurrentPlayer >= 0 && m_nCurrentPlayer <= KIOSK_LAST_PLAYER);
        if (bAvailable && m_lPlayers[m_nCurrentPlayer]->m_nSelectable)
        {
            m_pManager->PlayGuiSound(GUI_SOUND_A_BUTTON);
            CPlayerSelectData* pPlayer = m_lPlayers[m_nCurrentPlayer];
            CExoString sName = g_pExoBase->GetTlkTable()->GetSimpleString(pPlayer->m_nNameStrRef, TRUE, 0);
            if (E3 != BUILDTYPE_E3 && !Kiosk)
            {
                ShowKeyboard(sName, pPlayer->m_nGender);
            }
            else
            {
                OnKeyboardOK(sName);
            }
        }
        else
        {
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        }
    }
}

// PC 0x0053DB80
void CPanelCharacterSelect::OnCustomizeButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (E3 != BUILDTYPE_E3)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CUSTOM_STATS, 0);
            if (m_pCustomData != NULL)
            {
                m_pCustomData->Reset();
            }
            else
            {
                m_pCustomData = new CCustomizeData;
            }
            m_pManager->AsWarriorsManager()->GetCustomStats()->SetCustomData(m_pCustomData);
        }
    }
}

// PC 0x0053C6D0
void CPanelCharacterSelect::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

// PC 0x0053E440
void CPanelCharacterSelect::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        UpdateStats(-1);
    }
}

// PC 0x0053C8C0
void CPanelCharacterSelect::OnKeyboardOK(const CExoString& sText)
{
    g_pAppBase->GetGuiManager()->DeleteKeyBoard();
    m_sName = sText;
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHAR_SUMMARY, 0);
    CPanelCharSummary* pSummary = (CPanelCharSummary*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CHAR_SUMMARY);
    if (pSummary != NULL)
    {
        pSummary->SetName(m_sName);
        int nBody = m_pCustomData != NULL ? m_pCustomData->m_nBody : m_lPlayers[m_nCurrentPlayer]->m_nBody;
        int nMind = m_pCustomData != NULL ? m_pCustomData->m_nMind : m_lPlayers[m_nCurrentPlayer]->m_nMind;
        int nSpirit = m_pCustomData != NULL ? m_pCustomData->m_nSpirit : m_lPlayers[m_nCurrentPlayer]->m_nSpirit;
        int nStyle1 = m_pCustomData != NULL ? m_pCustomData->m_nStyle2 : m_lPlayers[m_nCurrentPlayer]->m_nStyle1;
        int nStyle2 = m_pCustomData != NULL ? m_pCustomData->m_nStyle1 : m_lPlayers[m_nCurrentPlayer]->m_nStyle2;
        pSummary->m_nAppearance = m_lPlayers[m_nCurrentPlayer]->m_nAppearance;
        pSummary->m_nGender = m_lPlayers[m_nCurrentPlayer]->m_nGender;
        pSummary->SetBody(nBody);
        pSummary->SetMind(nMind);
        pSummary->SetSpirit(nSpirit);
        pSummary->SetStartingStyle(nStyle1, nStyle2);
        pSummary->SetType(m_lblType.m_cText.m_cParams.m_nStrRef);
        pSummary->m_bCustomCharacter = m_pCustomData != NULL;
        pSummary->Run();
    }
}

// PC 0x0053E470
void CPanelCharacterSelect::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        UpdateStats(1);
    }
}

// PC 0x0053E4A0
void CPanelCharacterSelect::OnLeftTrigger(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        UpdateStats(-1);
    }
}

// PC 0x0053E4D0
void CPanelCharacterSelect::OnNameClick(CGuiControl* pControl, long nParam)
{
    CGuiMouseInfo* pMouseInfo = (CGuiMouseInfo*)nParam;
    int nX = pMouseInfo->m_nX;
    int nY = pMouseInfo->m_nY;
    pMouseInfo->GetGUILocalCoords(this, nX, nY);
    if (nX >= 14 && nX <= 40)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        UpdateStats(-1);
    }
    else if (nX >= 308 && nX <= 334)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        UpdateStats(1);
    }
}

// PC 0x0053E3C0
void CPanelCharacterSelect::UpdateStats(int nDirection)
{
    int nPlayer = (m_nCurrentPlayer + nDirection) % m_lPlayers.num;
    if (nPlayer < 0)
    {
        nPlayer = m_lPlayers.num - 1;
    }
    if (Kiosk)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
        if (pModelView != NULL)
        {
            pModelView->ShowDisable(!(nPlayer >= 0 && nPlayer <= KIOSK_LAST_PLAYER));
        }
    }
    SetToPlayer(nPlayer);
}

// PC 0x0053DC20
void CPanelCharacterSelect::OnHelp(CGuiControl* pControl, long nParam)
{
    SetDescription(PLAYER_HELP);
}

// PC 0x0053DC30
void CPanelCharacterSelect::CreatePlayersFrom2DA()
{
    C2DA* p2DA;
    if (Kiosk)
    {
        p2DA = new C2DA("jdk_players", FALSE);
    }
    else
    {
        p2DA = new C2DA("players", FALSE);
    }
    p2DA->Load2DArray();
    C2DA* pAppearance = g_pRules->Get2DArrays()->GetAppearanceTable();
    int nRows = p2DA->GetNumRows();
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        int nSelectable;
        p2DA->GetINTEntry(nRow, PLAYERS_SELECTABLE, &nSelectable);
        if (nSelectable == PLAYER_SELECTABLE_ALWAYS || (Preorder && nSelectable == PLAYER_SELECTABLE_PREORDER))
        {
            CPlayerSelectData* pPlayer = new CPlayerSelectData;
            pPlayer->m_nRow = nRow;
            int nAppearance;
            pPlayer->m_nAppearance = p2DA->GetINTEntry(nRow, PLAYERS_APPEARANCE, &nAppearance) ? nAppearance : 0;
            pAppearance->GetCExoStringEntry(pPlayer->m_nAppearance, APPEARANCE_MODEL, &pPlayer->m_sModel);
            pAppearance->GetCExoStringEntry(pPlayer->m_nAppearance, APPEARANCE_PORTRAIT, &pPlayer->m_sPortrait);
            p2DA->GetINTEntry(nRow, PLAYERS_NAME, &pPlayer->m_nNameStrRef);
            p2DA->GetINTEntry(nRow, PLAYERS_DESCRIPTION, &pPlayer->m_nDescriptionStrRef);
            int nGender;
            p2DA->GetINTEntry(nRow, PLAYERS_GENDER, &nGender);
            pPlayer->m_nGender = nGender;
            p2DA->GetINTEntry(nRow, PLAYERS_BODY, &pPlayer->m_nBody);
            p2DA->GetINTEntry(nRow, PLAYERS_MIND, &pPlayer->m_nMind);
            p2DA->GetINTEntry(nRow, PLAYERS_SPIRIT, &pPlayer->m_nSpirit);
            p2DA->GetINTEntry(nRow, PLAYERS_HEALTH, &pPlayer->m_nHealth);
            p2DA->GetINTEntry(nRow, PLAYERS_FOCUS, &pPlayer->m_nFocus);
            p2DA->GetINTEntry(nRow, PLAYERS_CHI, &pPlayer->m_nChi);
            p2DA->GetINTEntry(nRow, PLAYERS_SELECTABLE, &pPlayer->m_nSelectable);
            p2DA->GetCExoStringEntry(nRow, PLAYERS_IDLE_ANIMATION, &pPlayer->m_sIdleAnimation);
            p2DA->GetCExoStringEntry(nRow, PLAYERS_RARE_ANIMATION, &pPlayer->m_sRareAnimation);
            p2DA->GetINTEntry(nRow, PLAYERS_TYPE, &pPlayer->m_nTypeStrRef);
            BOOL bHideInKiosk;
            pPlayer->m_bHideInKiosk = p2DA->GetINTEntry(nRow, PLAYERS_HIDE_IN_KIOSK, &bHideInKiosk) ? bHideInKiosk : FALSE;
            int nStyle;
            if (p2DA->GetINTEntry(nRow, PLAYERS_STYLE1, &nStyle))
            {
                pPlayer->m_nStyle1StrRef = g_pAppBase->GetCombat()->GetStyleNameStrRef(nStyle);
                pPlayer->m_nStyle1 = nStyle;
            }
            else
            {
                pPlayer->m_nStyle1StrRef = STRREF_NO_STYLE;
                pPlayer->m_nStyle1 = -1;
            }
            if (p2DA->GetINTEntry(nRow, PLAYERS_STYLE2, &nStyle))
            {
                pPlayer->m_nStyle2StrRef = g_pAppBase->GetCombat()->GetStyleNameStrRef(nStyle);
                pPlayer->m_nStyle2 = nStyle;
            }
            else
            {
                pPlayer->m_nStyle2StrRef = STRREF_NO_STYLE;
                pPlayer->m_nStyle2 = -1;
            }
            m_lPlayers.Add(pPlayer);
        }
    }
    p2DA->Unload2DArray();
    delete p2DA;
}

// PC 0x0053C760
void CPanelCharacterSelect::OnKeyboardCancel(const CExoString& sText)
{
    if (m_pCustomData != NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CUSTOM_STYLE, 0);
        m_pManager->AsWarriorsManager()->GetCustomStyle()->SetCustomData(m_pCustomData);
    }
}

// PC 0x0053E030
void CPanelCharacterSelect::SetToPlayer(int nPlayer)
{
    if (nPlayer >= 0 && nPlayer < m_lPlayers.num)
    {
        m_nCurrentPlayer = nPlayer;
        CPlayerSelectData* pPlayer = m_lPlayers[nPlayer];
        m_btnName.m_cText.m_cParams.SetStrRef(pPlayer->m_nNameStrRef);
        STRREF nStyle1StrRef;
        STRREF nStyle2StrRef;
        if (m_pCustomData != NULL)
        {
            CCombat* pCombat = g_pAppBase->GetCombat();
            nStyle1StrRef = pCombat->GetStyleNameStrRef(m_pCustomData->m_nStyle1);
            nStyle2StrRef = pCombat->GetStyleNameStrRef(m_pCustomData->m_nStyle2);
        }
        else
        {
            nStyle1StrRef = pPlayer->m_nStyle1StrRef;
            nStyle2StrRef = pPlayer->m_nStyle2StrRef;
        }
        CExoString sText = g_pAppBase->GetTlkTable()->GetSimpleString(nStyle1StrRef, TRUE, 0);
        m_lblStyle1.m_cText.m_cParams.SetText(sText);
        sText = g_pAppBase->GetTlkTable()->GetSimpleString(nStyle2StrRef, TRUE, 0);
        m_lblStyle2.m_cText.m_cParams.SetText(sText);
        int nBody = m_pCustomData != NULL ? m_pCustomData->m_nBody : pPlayer->m_nBody;
        int nMind = m_pCustomData != NULL ? m_pCustomData->m_nMind : pPlayer->m_nMind;
        int nSpirit = m_pCustomData != NULL ? m_pCustomData->m_nSpirit : pPlayer->m_nSpirit;
        m_pbBody.SetCurValue(nBody, 0.25f);
        m_pbMind.SetCurValue(nMind, 0.25f);
        m_pbSpirit.SetCurValue(nSpirit, 0.25f);
        m_lblBodyStat.m_cText.m_cParams.SetText(CExoString(nBody));
        m_lblMindStat.m_cText.m_cParams.SetText(CExoString(nMind));
        m_lblSpiritStat.m_cText.m_cParams.SetText(CExoString(nSpirit));
        if (m_pCustomData != NULL)
        {
            m_lblType.m_cText.m_cParams.SetStrRef(STRREF_CUSTOM_CHARACTER);
            SetDescription(PLAYER_CUSTOM);
        }
        else
        {
            m_lblType.m_cText.m_cParams.SetStrRef(pPlayer->m_nTypeStrRef);
            SetDescription(nPlayer);
        }
        CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
        if (pModelView != NULL)
        {
            pModelView->SetModel(pPlayer->m_nRow);
        }
    }
}

// PC 0x0053CBA0
void CPanelCharacterSelect::SetDescription(int nPlayer)
{
    m_lbDescription.ClearItems();
    CExoString sText;
    if (nPlayer != PLAYER_HELP)
    {
        STRREF nDescription;
        STRREF nStyle1Description;
        STRREF nStyle2Description;
        STRREF nStyle1Name;
        STRREF nStyle2Name;
        if (nPlayer >= 0)
        {
            CPlayerSelectData* pPlayer = m_lPlayers[nPlayer];
            nDescription = pPlayer->m_nDescriptionStrRef;
            CCombat* pCombat = g_pAppBase->GetCombat();
            int nStyle1 = pPlayer->m_nStyle1;
            nStyle1Description = pCombat->GetStyleDescriptionStrRef(nStyle1);
            int nStyle2 = pPlayer->m_nStyle2;
            nStyle2Description = pCombat->GetStyleDescriptionStrRef(nStyle2);
            nStyle1Name = pCombat->GetStyleNameStrRef(nStyle1);
            nStyle2Name = pCombat->GetStyleNameStrRef(nStyle2);
        }
        else
        {
            nDescription = STRREF_CUSTOM_DESCRIPTION;
            nStyle1Description = 0;
            nStyle2Description = 0;
            nStyle1Name = 0;
            nStyle2Name = 0;
        }
        CTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
        sText = pTlkTable->GetSimpleString(nDescription, TRUE, 0);
        if (nStyle1Description != 0)
        {
            sText = sText + CExoString("\n\n");
            sText = sText + pTlkTable->GetSimpleString(nStyle1Name, TRUE, 0) + CExoString("\n");
            sText = sText + pTlkTable->GetSimpleString(nStyle1Description, TRUE, 0);
        }
        if (nStyle2Description != 0)
        {
            sText = sText + CExoString("\n\n");
            sText = sText + pTlkTable->GetSimpleString(nStyle2Name, TRUE, 0) + CExoString("\n");
            sText = sText + pTlkTable->GetSimpleString(nStyle2Description, TRUE, 0);
        }
    }
    else
    {
        sText = STRREF_SELECT_CHARACTER;
    }
    CGuiExtent cExtent = m_lbDescription.m_cExtent;
    cExtent.m_nWidth -= m_lbDescription.m_cScrollBar.m_cExtent.m_nWidth;
    m_lblDescription.SetExtent(cExtent);
    m_lblDescription.m_cText.m_cParams.SetText(sText);
    int nHeight = m_lblDescription.m_cText.GetIdealHeight(-1);
    if (nHeight == 0)
    {
        nHeight = 1;
    }
    cExtent.m_nHeight = nHeight;
    m_lblDescription.SetExtent(cExtent);
    CGuiControl* pLabel = &m_lblDescription;
    m_lbDescription.AddControls(&pLabel, 1, FALSE, FALSE, FALSE, TRUE);
    if (nHeight > m_lbDescription.m_cExtent.m_nHeight)
    {
        m_lbDescription.SetItemsOversized(TRUE);
    }
    else
    {
        m_lbDescription.SetItemsOversized(FALSE);
    }
}

// Dead code: not in the PC executable
void CPanelCharacterSelect::LoadRIMs()
{
}

// Dead code: not in the PC executable
void CPanelCharacterSelect::UnloadRIMs()
{
}

// PC 0x0053C7B0
void CPanelCharacterSelect::ClearCustomData()
{
    delete m_pCustomData;
    m_pCustomData = NULL;
}

// PC 0x0053D060
void CPanelCharacterSelect::SetValidRangesOnProgressBars()
{
    int nCount = m_lPlayers.num;
    int nMax = 0;
    for (int nPlayer = 0; nPlayer < nCount; nPlayer++)
    {
        CPlayerSelectData* pPlayer = m_lPlayers[nPlayer];
        int nTotal = pPlayer->m_nBody + pPlayer->m_nMind + pPlayer->m_nSpirit;
        if (nMax < nTotal)
        {
            nMax = nTotal;
        }
    }
    nMax -= 4;
    m_pbMind.SetMaxValue(nMax);
    m_pbBody.SetMaxValue(nMax);
    m_pbSpirit.SetMaxValue(nMax);
    m_pbMind.m_cBorder.m_cParams.m_bRoundTilesX = FALSE;
    m_pbMind.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbBody.m_cBorder.m_cParams.m_bRoundTilesX = FALSE;
    m_pbBody.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbSpirit.m_cBorder.m_cParams.m_bRoundTilesX = FALSE;
    m_pbSpirit.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
}

// Dead code: not in the PC executable
void CPanelCharacterSelect::LoadRoom()
{
}

// PC 0x0053D110
CExoString CPanelCharacterSelect::GetRandomAnimation()
{
    CExoString sAnimation;
    if (rand() % RARE_ANIMATION_CHANCE == 1)
    {
        sAnimation = m_lPlayers[m_nCurrentPlayer]->m_sRareAnimation;
    }
    else
    {
        sAnimation = m_lPlayers[m_nCurrentPlayer]->m_sIdleAnimation;
    }
    return sAnimation;
}

// PC 0x0053E2C0
void CPanelCharacterSelect::SetToPlayerIndex(int nAppearance, BOOL bForce)
{
    int nCount = m_lPlayers.num;
    for (int nPlayer = 0; nPlayer < nCount; nPlayer++)
    {
        if (m_lPlayers[nPlayer]->m_nAppearance == nAppearance)
        {
            if (bForce || nPlayer != m_nCurrentPlayer)
            {
                SetToPlayer(nPlayer);
            }
            break;
        }
    }
}

// Dead code: not in the PC executable
CExoString CPanelCharacterSelect::GetAnimName(int nAnimation)
{
    return "";
}

// Dead code: not in the PC executable
void CPanelCharacterSelect::OnRStickSideMove(CGuiControl* pControl, long nParam)
{
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        if (nParam == 1)
        {
            m_pManager->AsWarriorsManager()->GetModelView()->SetAnimation((CPanelModelView::eCustomModelAnimation)5);
        }
        else if (nParam == -1)
        {
            m_pManager->AsWarriorsManager()->GetModelView()->SetAnimation((CPanelModelView::eCustomModelAnimation)4);
        }
    }
}

// PC 0x0053E340
void CPanelCharacterSelect::UseCustomData()
{
    if (m_pCustomData != NULL && m_pCustomData->m_nBody == 0 && m_pCustomData->m_nMind == 0 &&
        m_pCustomData->m_nSpirit == 0)
    {
        delete m_pCustomData;
        m_pCustomData = NULL;
    }
    SetToPlayer(m_nCurrentPlayer);
}

// PC 0x0053D210
void CPanelCharacterSelect::ShowKeyboard(CExoString sName, int nGender)
{
    g_pAppBase->GetGuiManager()->NewKeyBoard(STRREF_ENTER_NAME);
    CGuiKeyBoard* pKeyBoard = (CGuiKeyBoard*)g_pAppBase->GetGuiManager()->m_pKeyBoard;
    EXOASSERT(pKeyBoard);
    pKeyBoard->m_bFemale = nGender == GENDER_FEMALE ? TRUE : FALSE;
    pKeyBoard->AddEventDONE(this, (PFNKEYBOARDEVENT)&CPanelCharacterSelect::OnKeyboardOK);
    pKeyBoard->AddEventCANCEL(this, (PFNKEYBOARDEVENT)&CPanelCharacterSelect::OnKeyboardCancel);
    pKeyBoard->SetOriginalText(sName);
}

void CPanelCharacterSelect::OnDefaultButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_pCustomData != NULL)
        {
            delete m_pCustomData;
            m_pCustomData = NULL;
            SetToPlayer(m_nCurrentPlayer);
        }
    }
}

// PC 0x0053C7D0
void CPanelCharacterSelect::PlaceModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pModelView == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pModelView = m_pManager->AsWarriorsManager()->GetModelView();
        pModelView->AddParentPanel(this);
        pModelView->SetBorder("ui_cg_backbor");
    }
    if (pModelView->GetCurrentParent() == this)
    {
        pModelView->SetExtent(CGuiExtent(0, MODELVIEW_TOP, m_cExtent.m_nLeft, m_cExtent.m_nHeight));
    }
}

// PC 0x0053E390
void CPanelCharacterSelect::StartKeyboard()
{
    OnSelectButton(NULL, 1);
}

// PC 0x0053C870
void CPanelCharacterSelect::HandleInputEvent(int nEvent, long nParam)
{
    CGuiPanel::HandleInputEvent(nEvent, nParam);
    if (Kiosk)
    {
        g_pAppBase->GetWorldTimer()->SetSnapshotTime(1.0f);
    }
}

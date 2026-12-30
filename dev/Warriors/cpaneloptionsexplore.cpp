///////////////////////////////////////////////////////////////////////////////
//  cpaneloptionsexplore.cpp
//
//  The controller options panel.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "cguimanager.h"
#include "cpaneloptionsexplore.h"
#include "cappbase.h"
#include "cgameoptions.h"
#include "xbinput.h"
#define STRREF_OK                    120
#define STRREF_TARGET_RIGHT          177
#define STRREF_HEAD_CAM              179
#define STRREF_RESET_CAMERA          182
#define STRREF_TARGET_LEFT           184
#define STRREF_SCHEME_DEFAULT_DESC   181
#define STRREF_SCHEME_ALTERNATE_DESC 183
#define STRREF_SCHEME_CUSTOM_DESC    185
#define STRREF_COMBAT                187
#define STRREF_KICK                  190
#define STRREF_PUNCH                 191
#define STRREF_ACTION                194
#define STRREF_BLOCK                 235
#define STRREF_CHI_STRIKE            236
#define STRREF_FOCUS                 237
#define STRREF_CHI_HEAL              378
#define STRREF_COMBAT_MODE           14922
#define STRREF_EXPLORE_MODE          15103
#define STRREF_FOCUS_RUN             42313
#define STRREF_PRESS_BUTTON          57201
#define STRREF_MINIMAP               74363

// The schemes the list of the panel offers.
static const unsigned long s_anControlSchemes[] =
{
    CONTROL_SCHEME_DEFAULT,
    CONTROL_SCHEME_ALTERNATE,
};

// What the panel says about each of them.
static const unsigned long s_anControlSchemeDescriptions[] =
{
    STRREF_SCHEME_DEFAULT_DESC,
    STRREF_SCHEME_ALTERNATE_DESC,
};

// PC 0x005778E0
CPanelNewButton::CPanelNewButton(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("newbutton");
    InitControl(m_lblPress, "LabelPress", TRUE);
    StopLoadFromLayout();
}

// PC 0x005789C0
CPanelOptionsController::CPanelOptionsController(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_cInputTypeManager(INPUT_TYPE_GUI)
{
    CExoString sName;

    m_pGameOptions = g_pAppBase->GetGameOptions();
    m_pGameOptions->SetControllerType(g_pAppBase->m_cXbInput.GetControllerType(g_pAppBase->m_cXbInput.m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState));

    StartLoadFromLayout("opt_controller");
    AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelOptionsController::SaveAndExit);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsController::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelOptionsController::OnBackButton);
    AddEvent(GUIEVENT_LTRIGGER, this, (PFNGUIEVENT)&CPanelOptionsController::OnRightLeftTrigger);
    AddEvent(GUIEVENT_RTRIGGER, this, (PFNGUIEVENT)&CPanelOptionsController::OnRightLeftTrigger);

    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lblOptionsDesc, "OptionsDescLabel", TRUE);
    InitControl(m_lblImage, "LabelImage", TRUE);
    InitControl(m_lbModes, "ListBoxModes", TRUE);
    InitControl(m_lblInfo, "LabelInfo", TRUE);
    InitControl(m_lblMode, "LabelMode", TRUE);
    InitControl(m_lblButtonA, "LabelButtonA", TRUE);
    InitControl(m_lblButtonAText, "LabelButtonAText", TRUE);
    InitControl(m_lblButtonB, "LabelButtonB", TRUE);
    InitControl(m_lblButtonBText, "LabelButtonBText", TRUE);
    InitControl(m_lblDPad, "LabelDPad", TRUE);
    InitControl(m_lblDPadText, "LabelDPadText", TRUE);
    InitControl(m_lblTrig, "LabelTrig", TRUE);
    InitControl(m_lblTrigText, "LabelTrigText", TRUE);

    for (int nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
    {
        sName.Format("ActionButton%d", nButton);
        InitControl(m_aActionButtons[nButton], sName, TRUE);
        sName.Format("ButtonImage%d", nButton);
        InitControl(m_aButtonImages[nButton], sName, TRUE);
        m_aActionButtons[nButton].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsController::SpawnNewButton);
        m_aActionButtons[nButton].AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelOptionsController::SpawnNewButton);
    }
    StopLoadFromLayout();

    m_pNewButton = new CPanelNewButton((CManagerWarriors*)m_pManager);
    m_pNewButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsController::ButtonA);
    m_pNewButton->AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsController::ButtonB);
    m_pNewButton->AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelOptionsController::ButtonX);
    m_pNewButton->AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CPanelOptionsController::ButtonY);
    m_pNewButton->AddEvent(GUIEVENT_LTRIGGER, this, (PFNGUIEVENT)&CPanelOptionsController::TriggerLeft);
    m_pNewButton->AddEvent(GUIEVENT_RTRIGGER, this, (PFNGUIEVENT)&CPanelOptionsController::TriggerRight);
    m_pNewButton->AddEvent(GUIEVENT_WHITE, this, (PFNGUIEVENT)&CPanelOptionsController::ButtonWhite);
    m_pNewButton->AddEvent(GUIEVENT_BLACK, this, (PFNGUIEVENT)&CPanelOptionsController::ButtonBlack);

    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lControls;
    CGuiControl* pProto = m_lbModes.GetProtoItem();
    cExtent = pProto->m_cExtent;
    for (unsigned int nScheme = 0; nScheme < sizeof(s_anControlSchemes) / sizeof(s_anControlSchemes[0]); nScheme++)
    {
        if (m_pGameOptions->m_nControllerType != GAMEOPTIONS_CONTROLLER_TYPE_S2 ||
            s_anControlSchemes[nScheme] == CONTROL_SCHEME_CUSTOM)
        {
            CGuiLabelHilight* pLabel = new CGuiLabelHilight();
            pLabel->Initialize(cExtent, (CGuiLabelHilight*)pProto);
            pLabel->m_cText.m_cParams.SetStrRef(s_anControlSchemes[nScheme]);
            pLabel->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsController::ControlSchemePressed);
            pLabel->AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelOptionsController::ControlSchemePressed);
            pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsController::OnControlSchemeSelect);
            lControls.Add(pLabel);
        }
    }

    m_bCustomizing = FALSE;
    m_nMode = CONTROL_MODE_EXPLORE;
    m_lblMode.m_cText.m_cParams.SetStrRef(STRREF_EXPLORE_MODE);
    InitCustom();
    m_lbModes.AddControls(lControls, TRUE, FALSE, FALSE, TRUE);
    SetActiveControl(&m_lbModes, FALSE);
    CGameOptions* pOptions = m_pGameOptions;
    m_lbModes.SetSelectedControl(m_nMode == CONTROL_MODE_COMBAT ? pOptions->m_nCombatControlScheme : pOptions->m_nExploreControlScheme, FALSE);
}

void CPanelOptionsController::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

// PC 0x00578100
void CPanelOptionsController::SetupDefaultControls()
{
    ResetActionButtons();
    if (m_nMode == CONTROL_MODE_COMBAT)
    {
        int nMode = CONTROL_MODE_COMBAT;
        SetAction(nMode, 0, GAMEOPTIONS_COMBAT_ATTACK);
        SetAction(nMode, 1, GAMEOPTIONS_COMBAT_BLOCK);
        SetAction(nMode, 2, GAMEOPTIONS_COMBAT_STRONG_ATTACK);
        SetAction(nMode, 3, GAMEOPTIONS_COMBAT_FOCUS);
        SetAction(nMode, 6, GAMEOPTIONS_COMBAT_TARGET_LEFT);
        SetAction(nMode, 7, GAMEOPTIONS_COMBAT_TARGET_RIGHT);
        SetAction(nMode, 5, GAMEOPTIONS_COMBAT_CHI_HEAL);
        SetAction(nMode, 4, GAMEOPTIONS_COMBAT_CHI_STRIKE);
    }
    else
    {
        int nMode = CONTROL_MODE_EXPLORE;
        SetAction(nMode, 0, GAMEOPTIONS_EXPLORE_EXPLORE);
        SetAction(nMode, 1, GAMEOPTIONS_EXPLORE_STAND_STILL);
        SetAction(nMode, 2, GAMEOPTIONS_EXPLORE_PAUSE);
        SetAction(nMode, 3, GAMEOPTIONS_EXPLORE_FOCUS);
        SetAction(nMode, 6, GAMEOPTIONS_EXPLORE_TARGET_LEFT);
        SetAction(nMode, 7, GAMEOPTIONS_EXPLORE_TARGET_RIGHT);
        SetAction(nMode, 5, GAMEOPTIONS_EXPLORE_CHI_HEAL);
        SetAction(nMode, 4, GAMEOPTIONS_EXPLORE_HEAD_CAM);
    }
    DrawButtons();
}

// PC 0x005782E0
void CPanelOptionsController::SetupAlternateControls()
{
    if (m_nMode == CONTROL_MODE_COMBAT)
    {
        int nMode = CONTROL_MODE_COMBAT;
        SetAction(nMode, 0, GAMEOPTIONS_COMBAT_ATTACK);
        SetAction(nMode, 1, GAMEOPTIONS_COMBAT_BLOCK);
        SetAction(nMode, 2, GAMEOPTIONS_COMBAT_STRONG_ATTACK);
        SetAction(nMode, 3, GAMEOPTIONS_COMBAT_CHI_HEAL);
        SetAction(nMode, 6, GAMEOPTIONS_COMBAT_TARGET_LEFT);
        SetAction(nMode, 7, GAMEOPTIONS_COMBAT_TARGET_RIGHT);
        SetAction(nMode, 5, GAMEOPTIONS_COMBAT_FOCUS);
        SetAction(nMode, 4, GAMEOPTIONS_COMBAT_CHI_STRIKE);
    }
    else
    {
        int nMode = CONTROL_MODE_EXPLORE;
        SetAction(nMode, 0, GAMEOPTIONS_EXPLORE_EXPLORE);
        SetAction(nMode, 1, GAMEOPTIONS_EXPLORE_STAND_STILL);
        SetAction(nMode, 2, GAMEOPTIONS_EXPLORE_PAUSE);
        SetAction(nMode, 3, GAMEOPTIONS_EXPLORE_FOCUS);
        SetAction(nMode, 6, GAMEOPTIONS_EXPLORE_TARGET_LEFT);
        SetAction(nMode, 7, GAMEOPTIONS_EXPLORE_TARGET_RIGHT);
        SetAction(nMode, 5, GAMEOPTIONS_EXPLORE_CHI_HEAL);
        SetAction(nMode, 4, GAMEOPTIONS_EXPLORE_HEAD_CAM);
    }
    DrawButtons();
}

// PC 0x005784B0
void CPanelOptionsController::SetupCustomControls()
{
    int nButton;
    if (m_nMode == CONTROL_MODE_COMBAT)
    {
        for (nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
        {
            SetAction(m_nMode, nButton, m_anCombatActions[nButton]);
        }
    }
    else if (m_nMode == CONTROL_MODE_EXPLORE)
    {
        for (nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
        {
            SetAction(m_nMode, nButton, m_anExploreActions[nButton]);
        }
    }
    DrawButtons();
}

STRREF CPanelOptionsController::GetStringForCustomButton(int nButton, int nMode)
{
    if (nButton >= 0 && nButton < CONTROL_NUM_BUTTONS)
    {
        if (nMode == CONTROL_MODE_COMBAT)
        {
            return GetStringForCustomAction(m_anCombatActions[nButton], nMode);
        }
        else if (nMode == CONTROL_MODE_EXPLORE)
        {
            return GetStringForCustomAction(m_anExploreActions[nButton], nMode);
        }
    }
    return CONTROL_STRREF_UNASSIGNED;
}

// PC 0x00577990
STRREF CPanelOptionsController::GetStringForCustomAction(int nAction, int nMode)
{
    STRREF nStrRef = CONTROL_STRREF_UNASSIGNED;
    if (nMode == CONTROL_MODE_COMBAT)
    {
        switch (nAction)
        {
            case GAMEOPTIONS_COMBAT_BLOCK:
                nStrRef = STRREF_BLOCK;
                break;
            case GAMEOPTIONS_COMBAT_ATTACK:
                nStrRef = STRREF_PUNCH;
                break;
            case GAMEOPTIONS_COMBAT_STRONG_ATTACK:
                nStrRef = STRREF_KICK;
                break;
            case GAMEOPTIONS_COMBAT_CHI_HEAL:
                nStrRef = STRREF_CHI_HEAL;
                break;
            case GAMEOPTIONS_COMBAT_CHI_STRIKE:
                nStrRef = STRREF_CHI_STRIKE;
                break;
            case GAMEOPTIONS_COMBAT_FOCUS:
                nStrRef = STRREF_FOCUS;
                break;
            case GAMEOPTIONS_COMBAT_TARGET_RIGHT:
                nStrRef = STRREF_TARGET_RIGHT;
                break;
            case GAMEOPTIONS_COMBAT_TARGET_LEFT:
                nStrRef = STRREF_TARGET_LEFT;
                break;
            default:
                nStrRef = CONTROL_STRREF_UNASSIGNED;
                break;
        }
    }
    else if (nMode == CONTROL_MODE_EXPLORE)
    {
        switch (nAction)
        {
            case GAMEOPTIONS_EXPLORE_EXPLORE:
                nStrRef = STRREF_ACTION;
                break;
            case GAMEOPTIONS_EXPLORE_CHI_HEAL:
                nStrRef = STRREF_CHI_HEAL;
                break;
            case GAMEOPTIONS_EXPLORE_KICK:
                nStrRef = STRREF_KICK;
                break;
            case GAMEOPTIONS_EXPLORE_COMBAT:
                nStrRef = STRREF_COMBAT;
                break;
            case GAMEOPTIONS_EXPLORE_HEAD_CAM:
                nStrRef = STRREF_HEAD_CAM;
                break;
            case GAMEOPTIONS_EXPLORE_STAND_STILL:
                nStrRef = STRREF_RESET_CAMERA;
                break;
            case GAMEOPTIONS_EXPLORE_TARGET_LEFT:
                nStrRef = STRREF_TARGET_RIGHT;
                break;
            case GAMEOPTIONS_EXPLORE_TARGET_RIGHT:
                nStrRef = STRREF_TARGET_LEFT;
                break;
            case GAMEOPTIONS_EXPLORE_FOCUS:
                nStrRef = STRREF_FOCUS_RUN;
                break;
            case GAMEOPTIONS_EXPLORE_PAUSE:
                nStrRef = STRREF_MINIMAP;
                break;
            default:
                nStrRef = CONTROL_STRREF_UNASSIGNED;
                break;
        }
    }
    return nStrRef;
}

// PC 0x00577A90
int CPanelOptionsController::GetCustomActionForString(STRREF nStrRef, int nMode)
{
    if (nMode == CONTROL_MODE_COMBAT)
    {
        for (int nAction = 0; nAction < CONTROL_NUM_COMBAT_ACTIONS; nAction++)
        {
            if (GetStringForCustomAction(nAction, nMode) == nStrRef)
            {
                return nAction;
            }
        }
    }
    else if (nMode == CONTROL_MODE_EXPLORE)
    {
        for (int nAction = 0; nAction < CONTROL_NUM_EXPLORE_ACTIONS; nAction++)
        {
            if (GetStringForCustomAction(nAction, nMode) == nStrRef)
            {
                return nAction;
            }
        }
    }
    return -1;
}

void CPanelOptionsController::CustomDone(CGuiControl* pControl, long nParam)
{
    m_bCustomizing = FALSE;
    SetActiveControl(&m_lbModes, FALSE);
    SetupCustomControls();
}

// PC 0x00578530
void CPanelOptionsController::OnControlSchemeSelect(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        unsigned long nDescription;
        switch (((CGuiLabel*)pControl)->m_cText.m_cParams.m_nStrRef)
        {
        case CONTROL_SCHEME_DEFAULT:
            nDescription = s_anControlSchemeDescriptions[0];
            SetupDefaultControls();
            break;
        case CONTROL_SCHEME_ALTERNATE:
            nDescription = s_anControlSchemeDescriptions[1];
            SetupAlternateControls();
            break;
        case CONTROL_SCHEME_CUSTOM:
            nDescription = STRREF_SCHEME_CUSTOM_DESC;
            SetupCustomControls();
            break;
        default:
            return;
        }
        m_lblOptionsDesc.m_cText.m_cParams.SetStrRef(nDescription);
        m_lblImage.m_cBorder.m_cParams.SetFillImage(m_pGameOptions->m_cControllerLayout, FALSE);
        SendControlToBack(&m_lblImage);
    }
}

// PC 0x00577B00
void CPanelOptionsController::WriteOptions()
{
    for (unsigned int nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
    {
        m_pGameOptions->SetActionForButton(CONTROL_MODE_EXPLORE, nButton, m_anExploreActions[nButton]);
        m_pGameOptions->SetActionForButton(CONTROL_MODE_COMBAT, nButton, m_anCombatActions[nButton]);
    }
    m_pGameOptions->SaveToDisk();
    g_pAppBase->SetEventDescriptions();
}

// PC 0x00577B60
void CPanelOptionsController::DrawButtons()
{
    for (int nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
    {
        m_aButtonImages[nButton].m_cBorder.m_cParams.SetFillImage(m_pGameOptions->GetImageForButton(nButton));
        m_aButtonImages[nButton].m_bVisible = TRUE;
    }
}

// PC 0x00577BB0
void CPanelOptionsController::ControlSchemePressed(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        unsigned long nScheme = ((CGuiLabel*)pControl)->m_cText.m_cParams.m_nStrRef;
        if (nScheme == CONTROL_SCHEME_DEFAULT || nScheme == CONTROL_SCHEME_ALTERNATE)
        {
            for (int nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
            {
                if (m_nMode == CONTROL_MODE_EXPLORE)
                {
                    m_anExploreActions[nButton] = GetCustomActionForString(m_aActionButtons[nButton].m_cText.m_cParams.m_nStrRef, m_nMode);
                }
                else if (m_nMode == CONTROL_MODE_COMBAT)
                {
                    m_anCombatActions[nButton] = GetCustomActionForString(m_aActionButtons[nButton].m_cText.m_cParams.m_nStrRef, m_nMode);
                }
            }
            m_pManager->AddPanel(m_pNewButton, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            m_pManager->BringPanelToFront(m_pNewButton);
            m_pNewButton->m_lblPress.m_cText.m_cParams.SetStrRef(STRREF_OK);
            int nSchemeIndex = (nScheme != CONTROL_SCHEME_DEFAULT);
            CGameOptions* pOptions = m_pGameOptions;
            if (m_nMode == CONTROL_MODE_COMBAT)
            {
                pOptions->m_nCombatControlScheme = nSchemeIndex;
            }
            else
            {
                pOptions->m_nExploreControlScheme = nSchemeIndex;
            }
            WriteOptions();
        }
        else if (nScheme == CONTROL_SCHEME_CUSTOM)
        {
            CGuiControl* pButton = &m_aActionButtons[0];
            pButton->SetActive(TRUE);
            SetActiveControl(pButton, FALSE);
            m_bCustomizing = TRUE;
        }
    }
}

// PC 0x005785C0
void CPanelOptionsController::OnRightLeftTrigger(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        ChangeMode();
    }
}

// PC 0x00577CE0
void CPanelOptionsController::SpawnNewButton(CGuiControl* pControl, long nParam)
{
    m_pManager->AddPanel(m_pNewButton, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    m_pManager->BringPanelToFront(m_pNewButton);
    m_pNewButton->m_lblPress.m_cText.m_cParams.SetStrRef(STRREF_PRESS_BUTTON);
}

// PC 0x005785E0
void CPanelOptionsController::SaveAndExit(CGuiControl* pControl, long nParam)
{
    if (m_bCustomizing == TRUE)
    {
        m_bCustomizing = FALSE;
        SetActiveControl(&m_lbModes, FALSE);
        SetupCustomControls();
        CGameOptions* pOptions = m_pGameOptions;
        if (m_nMode == CONTROL_MODE_COMBAT)
        {
            pOptions->m_nCombatControlScheme = 2;
        }
        else
        {
            pOptions->m_nExploreControlScheme = 2;
        }
        WriteOptions();
    }
    else if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_A_BUTTON);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONTROL_DISPLAY);
        if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
        }
    }
}

// PC 0x005786A0
void CPanelOptionsController::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (m_bCustomizing == TRUE)
    {
        InitCustom();
        m_bCustomizing = FALSE;
        SetActiveControl(&m_lbModes, FALSE);
        SetupCustomControls();
    }
    else if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONTROL_DISPLAY);
        if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_IN_GAME_LOOP) != NULL &&
            !g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
        }
    }
}

// PC 0x00578740
void CPanelOptionsController::TriggerLeft(CGuiControl* pControl, long nParam)
{
    AssignButton(6);
    m_pManager->RemovePanel(m_pNewButton);
}

// PC 0x00577D20
void CPanelOptionsController::ChangeMode()
{
    if (m_bCustomizing != TRUE)
    {
        if (m_nMode == CONTROL_MODE_COMBAT)
        {
            m_nMode = CONTROL_MODE_EXPLORE;
            m_lblMode.m_cText.m_cParams.SetStrRef(STRREF_EXPLORE_MODE);
        }
        else if (m_nMode == CONTROL_MODE_EXPLORE)
        {
            m_nMode = CONTROL_MODE_COMBAT;
            m_lblMode.m_cText.m_cParams.SetStrRef(STRREF_COMBAT_MODE);
        }
        CGameOptions* pOptions = m_pGameOptions;
        int nScheme;
        if (m_nMode == CONTROL_MODE_COMBAT)
        {
            nScheme = pOptions->m_nCombatControlScheme;
        }
        else
        {
            nScheme = pOptions->m_nExploreControlScheme;
        }
        m_lbModes.SetSelectedControl(nScheme, FALSE);
    }
}

// PC 0x00578790
void CPanelOptionsController::TriggerRight(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        AssignButton(7);
        m_pManager->RemovePanel(m_pNewButton);
    }
}

// PC 0x00577DB0
void CPanelOptionsController::InitCustom()
{
    for (int nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
    {
        m_anExploreActions[nButton] = m_pGameOptions->GetActionForButton(CONTROL_MODE_EXPLORE, nButton);
        if (m_anExploreActions[nButton] < 0 || m_anExploreActions[nButton] >= CONTROL_NUM_EXPLORE_ACTIONS)
        {
            m_anExploreActions[nButton] = -1;
        }
        m_anCombatActions[nButton] = m_pGameOptions->GetActionForButton(CONTROL_MODE_COMBAT, nButton);
        if (m_anCombatActions[nButton] < 0 || m_anCombatActions[nButton] >= CONTROL_NUM_EXPLORE_ACTIONS)
        {
            m_anCombatActions[nButton] = -1;
        }
    }
}

// PC 0x005787E0
void CPanelOptionsController::ButtonA(CGuiControl* pControl, long nParam)
{
    AssignButton(0);
    m_pManager->RemovePanel(m_pNewButton);
}

// PC 0x00578830
void CPanelOptionsController::ButtonB(CGuiControl* pControl, long nParam)
{
    AssignButton(1);
    m_pManager->RemovePanel(m_pNewButton);
}

// PC 0x00578880
void CPanelOptionsController::ButtonX(CGuiControl* pControl, long nParam)
{
    AssignButton(2);
    m_pManager->RemovePanel(m_pNewButton);
}

// PC 0x00577E10
void CPanelOptionsController::ResetActionButtons()
{
    int nAction;
    for (nAction = 0; nAction < CONTROL_NUM_EXPLORE_ACTIONS; nAction++)
    {
        m_aExploreActions[nAction].m_nButton = -1;
        m_aExploreActions[nAction].m_nStrRef = CONTROL_STRREF_UNASSIGNED;
        m_aExploreActions[nAction].m_nAction = -1;
    }
    for (nAction = 0; nAction < CONTROL_NUM_COMBAT_ACTIONS; nAction++)
    {
        m_aCombatActions[nAction].m_nButton = -1;
        m_aCombatActions[nAction].m_nStrRef = CONTROL_STRREF_UNASSIGNED;
        m_aCombatActions[nAction].m_nAction = -1;
    }

    m_aExploreActions[0].m_nStrRef = STRREF_ACTION;
    m_aExploreActions[1].m_nStrRef = STRREF_CHI_HEAL;
    m_aExploreActions[2].m_nStrRef = STRREF_RESET_CAMERA;
    m_aExploreActions[3].m_nStrRef = STRREF_HEAD_CAM;
    m_aExploreActions[4].m_nStrRef = STRREF_COMBAT;
    m_aExploreActions[5].m_nStrRef = STRREF_TARGET_RIGHT;
    m_aExploreActions[6].m_nStrRef = STRREF_TARGET_LEFT;
    m_aExploreActions[7].m_nStrRef = STRREF_FOCUS_RUN;
    m_aExploreActions[8].m_nStrRef = STRREF_KICK;
    m_aExploreActions[9].m_nStrRef = STRREF_MINIMAP;

    m_aCombatActions[GAMEOPTIONS_COMBAT_ATTACK].m_nStrRef = STRREF_PUNCH;
    m_aCombatActions[GAMEOPTIONS_COMBAT_STRONG_ATTACK].m_nStrRef = STRREF_KICK;
    m_aCombatActions[GAMEOPTIONS_COMBAT_BLOCK].m_nStrRef = STRREF_BLOCK;
    m_aCombatActions[GAMEOPTIONS_COMBAT_CHI_HEAL].m_nStrRef = STRREF_CHI_HEAL;
    m_aCombatActions[GAMEOPTIONS_COMBAT_CHI_STRIKE].m_nStrRef = STRREF_CHI_STRIKE;
    m_aCombatActions[GAMEOPTIONS_COMBAT_FOCUS].m_nStrRef = STRREF_FOCUS;
    m_aCombatActions[GAMEOPTIONS_COMBAT_TARGET_RIGHT].m_nStrRef = STRREF_TARGET_RIGHT;
    m_aCombatActions[GAMEOPTIONS_COMBAT_TARGET_LEFT].m_nStrRef = STRREF_TARGET_LEFT;
}

// PC 0x00578010
void CPanelOptionsController::SetAction(int nMode, int nButton, int nAction)
{
    if (nButton >= 0 && nButton <= CONTROL_NUM_BUTTONS)
    {
        int nSetAction = -1;
        STRREF nStrRef = CONTROL_STRREF_UNASSIGNED;
        if (nAction >= 0)
        {
            if (nMode == CONTROL_MODE_COMBAT)
            {
                if (nAction < CONTROL_NUM_COMBAT_ACTIONS)
                {
                    nSetAction = nAction;
                    nStrRef = m_aCombatActions[nAction].m_nStrRef;
                }
            }
            else if (nMode == CONTROL_MODE_EXPLORE && nAction < CONTROL_NUM_EXPLORE_ACTIONS)
            {
                nSetAction = nAction;
                nStrRef = m_aExploreActions[nAction].m_nStrRef;
            }
        }
        m_aActionButtons[nButton].SetUserData(nSetAction);
        m_aActionButtons[nButton].m_cText.m_cParams.SetStrRef(nStrRef);
    }
}

// PC 0x005788D0
void CPanelOptionsController::ButtonY(CGuiControl* pControl, long nParam)
{
    AssignButton(3);
    m_pManager->RemovePanel(m_pNewButton);
}

// PC 0x00578920
void CPanelOptionsController::ButtonWhite(CGuiControl* pControl, long nParam)
{
    AssignButton(5);
    m_pManager->RemovePanel(m_pNewButton);
}

// PC 0x00578970
void CPanelOptionsController::ButtonBlack(CGuiControl* pControl, long nParam)
{
    AssignButton(4);
    m_pManager->RemovePanel(m_pNewButton);
}

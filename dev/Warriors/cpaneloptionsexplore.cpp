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

// The schemes the list of the panel offers.
static const unsigned long s_anControlSchemes[] =
{
    CONTROL_SCHEME_DEFAULT,
    CONTROL_SCHEME_ALTERNATE,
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
    m_pGameOptions->SetControllerType(g_pAppBase->m_cXbInput.GetControllerType(g_pAppBase->m_cXbInput.m_cGUIInput.m_aActions[GUIACTION_GAMEPAD].m_nState));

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
    CGuiControl* pProto = m_lbModes.m_pProtoItem;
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
    m_lblMode.m_cText.m_cParams.SetStrRef(0x3AFF);
    InitCustom();
    m_lbModes.AddControls(lControls, TRUE, FALSE, FALSE, TRUE);
    SetActiveControl(&m_lbModes, FALSE);
    CGameOptions* pOptions = m_pGameOptions;
    m_lbModes.SetSelectedControl(m_nMode == CONTROL_MODE_COMBAT ? pOptions->m_nCombatControlScheme : pOptions->m_nExploreControlScheme, FALSE);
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
        g_pAppBase->GetGuiManager()->PlayGuiSound(0);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONTROL_DISPLAY);
        if (!g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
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
        g_pAppBase->GetGuiManager()->PlayGuiSound(1);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONTROL_DISPLAY);
        if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_IN_GAME_LOOP) != NULL &&
            !g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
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
    m_pManager->AddPanel(m_pNewButton, 1, 1);
    m_pManager->BringPanelToFront(m_pNewButton);
    m_pNewButton->m_lblPress.m_cText.m_cParams.SetStrRef(0xDF71);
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

// PC 0x005788D0
void CPanelOptionsController::ButtonY(CGuiControl* pControl, long nParam)
{
    AssignButton(3);
    m_pManager->RemovePanel(m_pNewButton);
}

// PC 0x00578740
void CPanelOptionsController::TriggerLeft(CGuiControl* pControl, long nParam)
{
    AssignButton(6);
    m_pManager->RemovePanel(m_pNewButton);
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

// PC 0x00577990
unsigned long CPanelOptionsController::GetActionStrRef(int nAction, int nMode)
{
    unsigned long nStrRef = CONTROL_STRREF_UNASSIGNED;
    if (nMode == CONTROL_MODE_COMBAT)
    {
        switch (nAction)
        {
            case 2:
                nStrRef = 0xEB;
                break;
            case 0:
                nStrRef = 0xBF;
                break;
            case 1:
                nStrRef = 0xBE;
                break;
            case 3:
                nStrRef = 0x17A;
                break;
            case 4:
                nStrRef = 0xEC;
                break;
            case 5:
                nStrRef = 0xED;
                break;
            case 6:
                nStrRef = 0xB1;
                break;
            case 7:
                nStrRef = 0xB8;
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
            case 0:
                nStrRef = 0xC2;
                break;
            case 1:
                nStrRef = 0x17A;
                break;
            case 8:
                nStrRef = 0xBE;
                break;
            case 4:
                nStrRef = 0xBB;
                break;
            case 3:
                nStrRef = 0xB3;
                break;
            case 2:
                nStrRef = 0xB6;
                break;
            case 5:
                nStrRef = 0xB1;
                break;
            case 6:
                nStrRef = 0xB8;
                break;
            case 7:
                nStrRef = 0xA549;
                break;
            case 9:
                nStrRef = 0x1227B;
                break;
            default:
                nStrRef = CONTROL_STRREF_UNASSIGNED;
                break;
        }
    }
    return nStrRef;
}

// PC 0x00577A90
int CPanelOptionsController::GetActionForStrRef(unsigned long nStrRef, int nMode)
{
    if (nMode == CONTROL_MODE_COMBAT)
    {
        for (int nAction = 0; nAction < CONTROL_NUM_COMBAT_ACTIONS; nAction++)
        {
            if (GetActionStrRef(nAction, CONTROL_MODE_COMBAT) == nStrRef)
            {
                return nAction;
            }
        }
    }
    else if (nMode == CONTROL_MODE_EXPLORE)
    {
        for (int nAction = 0; nAction < CONTROL_NUM_EXPLORE_ACTIONS; nAction++)
        {
            if (GetActionStrRef(nAction, CONTROL_MODE_EXPLORE) == nStrRef)
            {
                return nAction;
            }
        }
    }
    return -1;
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
                    m_anExploreActions[nButton] = GetActionForStrRef(m_aActionButtons[nButton].m_cText.m_cParams.m_nStrRef, CONTROL_MODE_EXPLORE);
                }
                else if (m_nMode == CONTROL_MODE_COMBAT)
                {
                    m_anCombatActions[nButton] = GetActionForStrRef(m_aActionButtons[nButton].m_cText.m_cParams.m_nStrRef, CONTROL_MODE_COMBAT);
                }
            }
            m_pManager->AddPanel(m_pNewButton, 1, 1);
            m_pManager->BringPanelToFront(m_pNewButton);
            m_pNewButton->m_lblPress.m_cText.m_cParams.SetStrRef(0x78);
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

// PC 0x00578530
void CPanelOptionsController::OnControlSchemeSelect(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        unsigned long nDescription;
        switch (((CGuiLabel*)pControl)->m_cText.m_cParams.m_nStrRef)
        {
        case CONTROL_SCHEME_DEFAULT:
            nDescription = 0xB5;
            SetupDefaultControls();
            break;
        case CONTROL_SCHEME_ALTERNATE:
            nDescription = 0xB7;
            SetupAlternateControls();
            break;
        case CONTROL_SCHEME_CUSTOM:
            nDescription = 0xB9;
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

// PC 0x00578100
void CPanelOptionsController::SetupDefaultControls()
{
    ResetActionButtons();
    if (m_nMode == CONTROL_MODE_COMBAT)
    {
        m_aActionButtons[0].m_nUserData = 0;
        m_aActionButtons[0].m_cText.m_cParams.SetStrRef(m_aCombatActions[0].m_nStrRef);
        m_aActionButtons[1].m_nUserData = 2;
        m_aActionButtons[1].m_cText.m_cParams.SetStrRef(m_aCombatActions[2].m_nStrRef);
        m_aActionButtons[2].m_nUserData = 1;
        m_aActionButtons[2].m_cText.m_cParams.SetStrRef(m_aCombatActions[1].m_nStrRef);
        m_aActionButtons[3].m_nUserData = 5;
        m_aActionButtons[3].m_cText.m_cParams.SetStrRef(m_aCombatActions[5].m_nStrRef);
        m_aActionButtons[6].m_nUserData = 7;
        m_aActionButtons[6].m_cText.m_cParams.SetStrRef(m_aCombatActions[7].m_nStrRef);
        m_aActionButtons[7].m_nUserData = 6;
        m_aActionButtons[7].m_cText.m_cParams.SetStrRef(m_aCombatActions[6].m_nStrRef);
        m_aActionButtons[5].m_nUserData = 3;
        m_aActionButtons[5].m_cText.m_cParams.SetStrRef(m_aCombatActions[3].m_nStrRef);
        m_aActionButtons[4].m_nUserData = 4;
        m_aActionButtons[4].m_cText.m_cParams.SetStrRef(m_aCombatActions[4].m_nStrRef);
    }
    else
    {
        m_aActionButtons[0].m_nUserData = 0;
        m_aActionButtons[0].m_cText.m_cParams.SetStrRef(m_aExploreActions[0].m_nStrRef);
        m_aActionButtons[1].m_nUserData = 2;
        m_aActionButtons[1].m_cText.m_cParams.SetStrRef(m_aExploreActions[2].m_nStrRef);
        m_aActionButtons[2].m_nUserData = 9;
        m_aActionButtons[2].m_cText.m_cParams.SetStrRef(m_aExploreActions[9].m_nStrRef);
        m_aActionButtons[3].m_nUserData = 7;
        m_aActionButtons[3].m_cText.m_cParams.SetStrRef(m_aExploreActions[7].m_nStrRef);
        m_aActionButtons[6].m_nUserData = 5;
        m_aActionButtons[6].m_cText.m_cParams.SetStrRef(m_aExploreActions[5].m_nStrRef);
        m_aActionButtons[7].m_nUserData = 6;
        m_aActionButtons[7].m_cText.m_cParams.SetStrRef(m_aExploreActions[6].m_nStrRef);
        m_aActionButtons[5].m_nUserData = 1;
        m_aActionButtons[5].m_cText.m_cParams.SetStrRef(m_aExploreActions[1].m_nStrRef);
        m_aActionButtons[4].m_nUserData = 3;
        m_aActionButtons[4].m_cText.m_cParams.SetStrRef(m_aExploreActions[3].m_nStrRef);
    }
    DrawButtons();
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

    m_aExploreActions[0].m_nStrRef = 0xC2;
    m_aExploreActions[1].m_nStrRef = 0x17A;
    m_aExploreActions[2].m_nStrRef = 0xB6;
    m_aExploreActions[3].m_nStrRef = 0xB3;
    m_aExploreActions[4].m_nStrRef = 0xBB;
    m_aExploreActions[5].m_nStrRef = 0xB1;
    m_aExploreActions[6].m_nStrRef = 0xB8;
    m_aExploreActions[7].m_nStrRef = 0xA549;
    m_aExploreActions[8].m_nStrRef = 0xBE;
    m_aExploreActions[9].m_nStrRef = 0x1227B;

    m_aCombatActions[0].m_nStrRef = 0xBF;
    m_aCombatActions[1].m_nStrRef = 0xBE;
    m_aCombatActions[2].m_nStrRef = 0xEB;
    m_aCombatActions[3].m_nStrRef = 0x17A;
    m_aCombatActions[4].m_nStrRef = 0xEC;
    m_aCombatActions[5].m_nStrRef = 0xED;
    m_aCombatActions[6].m_nStrRef = 0xB1;
    m_aCombatActions[7].m_nStrRef = 0xB8;
}

// PC 0x00578010
void CPanelOptionsController::SetAction(int nMode, int nButton, int nAction)
{
    if (nButton >= 0 && nButton <= CONTROL_NUM_BUTTONS)
    {
        int nSetAction = -1;
        unsigned long nStrRef = CONTROL_STRREF_UNASSIGNED;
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
        m_aActionButtons[nButton].m_nUserData = nSetAction;
        m_aActionButtons[nButton].m_cText.m_cParams.SetStrRef(nStrRef);
    }
}

// PC 0x00577B60
void CPanelOptionsController::DrawButtons()
{
    for (int nButton = 0; nButton < CONTROL_NUM_BUTTONS; nButton++)
    {
        m_aButtonImages[nButton].m_cBorder.m_cParams.SetFillImage(m_pGameOptions->GetImageForButton(nButton));
        m_aButtonImages[nButton].m_bEnabled = TRUE;
    }
}

// PC 0x005782E0
void CPanelOptionsController::SetupAlternateControls()
{
    if (m_nMode == CONTROL_MODE_COMBAT)
    {
        m_aActionButtons[0].m_nUserData = 0;
        m_aActionButtons[0].m_cText.m_cParams.SetStrRef(m_aCombatActions[0].m_nStrRef);
        m_aActionButtons[1].m_nUserData = 2;
        m_aActionButtons[1].m_cText.m_cParams.SetStrRef(m_aCombatActions[2].m_nStrRef);
        m_aActionButtons[2].m_nUserData = 1;
        m_aActionButtons[2].m_cText.m_cParams.SetStrRef(m_aCombatActions[1].m_nStrRef);
        m_aActionButtons[3].m_nUserData = 3;
        m_aActionButtons[3].m_cText.m_cParams.SetStrRef(m_aCombatActions[3].m_nStrRef);
        m_aActionButtons[6].m_nUserData = 7;
        m_aActionButtons[6].m_cText.m_cParams.SetStrRef(m_aCombatActions[7].m_nStrRef);
        m_aActionButtons[7].m_nUserData = 6;
        m_aActionButtons[7].m_cText.m_cParams.SetStrRef(m_aCombatActions[6].m_nStrRef);
        m_aActionButtons[5].m_nUserData = 5;
        m_aActionButtons[5].m_cText.m_cParams.SetStrRef(m_aCombatActions[5].m_nStrRef);
        m_aActionButtons[4].m_nUserData = 4;
        m_aActionButtons[4].m_cText.m_cParams.SetStrRef(m_aCombatActions[4].m_nStrRef);
    }
    else
    {
        m_aActionButtons[0].m_nUserData = 0;
        m_aActionButtons[0].m_cText.m_cParams.SetStrRef(m_aExploreActions[0].m_nStrRef);
        m_aActionButtons[1].m_nUserData = 2;
        m_aActionButtons[1].m_cText.m_cParams.SetStrRef(m_aExploreActions[2].m_nStrRef);
        m_aActionButtons[2].m_nUserData = 9;
        m_aActionButtons[2].m_cText.m_cParams.SetStrRef(m_aExploreActions[9].m_nStrRef);
        m_aActionButtons[3].m_nUserData = 7;
        m_aActionButtons[3].m_cText.m_cParams.SetStrRef(m_aExploreActions[7].m_nStrRef);
        m_aActionButtons[6].m_nUserData = 5;
        m_aActionButtons[6].m_cText.m_cParams.SetStrRef(m_aExploreActions[5].m_nStrRef);
        m_aActionButtons[7].m_nUserData = 6;
        m_aActionButtons[7].m_cText.m_cParams.SetStrRef(m_aExploreActions[6].m_nStrRef);
        m_aActionButtons[5].m_nUserData = 1;
        m_aActionButtons[5].m_cText.m_cParams.SetStrRef(m_aExploreActions[1].m_nStrRef);
        m_aActionButtons[4].m_nUserData = 3;
        m_aActionButtons[4].m_cText.m_cParams.SetStrRef(m_aExploreActions[3].m_nStrRef);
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

// PC 0x00577D20
void CPanelOptionsController::ChangeMode()
{
    if (m_bCustomizing != TRUE)
    {
        if (m_nMode == CONTROL_MODE_COMBAT)
        {
            m_nMode = CONTROL_MODE_EXPLORE;
            m_lblMode.m_cText.m_cParams.SetStrRef(0x3AFF);
        }
        else if (m_nMode == CONTROL_MODE_EXPLORE)
        {
            m_nMode = CONTROL_MODE_COMBAT;
            m_lblMode.m_cText.m_cParams.SetStrRef(0x3A4A);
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

// PC 0x00579380
CPanelOptionsController::~CPanelOptionsController()
{
    m_pNewButton->SetToBeDeleted(FALSE);
    m_pNewButton = NULL;
}

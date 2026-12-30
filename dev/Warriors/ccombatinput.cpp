///////////////////////////////////////////////////////////////////////////////
//  ccombatinput.cpp
//
//  The combat input of the player: the button events between two updates, and
//  the buttons that are active.
///////////////////////////////////////////////////////////////////////////////

#include "ccombatinput.h"
#include "../Math3D/math3d.h"
#include "aimaster.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "CCreature.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "cplayercreature.h"
#include "scriptevent.h"
#include "ctutorial.h"
#include "worldtimer.h"
#include "cplayercontrol.h"
#include "cbehaviourcamera.h"
#include "cfloatymanager.h"
#include "cgameeffect.h"
#include "ccrusteffect.h"
#include "cstatuslist.h"
#include "exotlktable.h"
#include "cpanelload.h"
#include "cpanelloadingscreen.h"
#include "cpanelcombathealth.h"
#include "cpanelcombatstyleselector.h"
#include "cpreventgamefromdrawing.h"
#include "crebootinfo.h"
#include "cgameoptions.h"
#include "cguidebugpanel.h"
#include "../Aurora/aurbehavior.h"
#include "../Aurora/aurcamera.h"
#include "../exosound/exosound.h"


#define SCRIPTEVENT_TYPE_COMBAT         11

// The button that opens the pause panel's controller page
#define COMBAT_BUTTON_START             14
#define COMBAT_BUTTON_BLOCK             16
#define COMBAT_BUTTON_ATTACK            0
#define COMBAT_BUTTON_SPECIAL           17

// The bits of the active buttons
#define ACTIVE_BUTTON_SPECIAL           0x1
#define ACTIVE_BUTTON_START             0x2
#define ACTIVE_BUTTON_ATTACK            0x4
#define ACTIVE_BUTTON_HEAL              0x8
#define ACTIVE_BUTTON_CHI               0x10

// The bits of the moves the buttons ask for
#define MOVE_INPUT_SPECIAL              0x1
#define MOVE_INPUT_ATTACK               0x10
#define MOVE_INPUT_START                0x100

// The free evasion takes no attack
#define STYLE_FREE_EVASION              76
#define ANIMATION_EVADE_FIRST           194
#define ANIMATION_EVADE_SECOND          195
#define ANIMATION_EVADE_THIRD           196

// The actions of the player's input
#define COMBATACTION_CHI                3
#define COMBATACTION_DEBUG              6
#define COMBATACTION_FOCUS              11
#define COMBATACTION_FIRST_PERSON       12
#define COMBATACTION_HEAL               13
#define COMBATACTION_MOVE_Y             15
#define COMBATACTION_PAUSE              16
#define COMBATACTION_MENU               18
#define COMBATACTION_MOVE_X             19
#define COMBATACTION_STYLE_DOWN         20
#define COMBATACTION_STYLE_LEFT         21
#define COMBATACTION_STYLE_RIGHT        23
#define COMBATACTION_STYLE_UP           24
#define COMBATACTION_SELECT_NEXT        25
#define COMBATACTION_SELECT_PREVIOUS    26
#define COMBATACTION_STYLE_1            28
#define COMBATACTION_QUICK_LOAD         41
#define COMBATACTION_COUNT              43

// The buttons a script can switch off and wait for
#define ACTIVE_HEAL                     3
#define ACTIVE_CHI                      4
#define ACTIVE_FOCUS                    5
#define ACTIVE_SELECT_NEXT              6
#define ACTIVE_SELECT_PREVIOUS          7
#define ACTIVE_SELECT_ANY               8
#define ACTIVE_PAUSE                    9
#define ACTIVE_TARGET_LOCK              10
#define ACTIVE_STYLE                    13

// What a monitored button did
#define COMBATINPUT_MOVE_FOCUS_ON       1048
#define COMBATINPUT_MOVE_FOCUS_OFF      1049
#define COMBATINPUT_MOVE_EVADE          1050
#define COMBATINPUT_MOVE_SELECT_NEXT    1052
#define COMBATINPUT_MOVE_SELECT_PREVIOUS 1053
#define COMBATINPUT_MOVE_SELECT_ANY     1054
#define COMBATINPUT_MOVE_TARGET_LOCK    1055
#define COMBATINPUT_MOVE_PAUSE_ON       1056
#define COMBATINPUT_MOVE_PAUSE_OFF      1057
#define COMBATINPUT_MOVE_CHI_OFF        1058
#define COMBATINPUT_MOVE_CHI_ON         1059
#define COMBATINPUT_MOVE_HEAL_ON        1060
#define COMBATINPUT_MOVE_HEAL_OFF       1061
#define COMBATINPUT_MOVE_STYLE          1064

// The chi modes of a creature, and the three steps of its focused chi
#define CHI_MODE_CHARGE                 0
#define CHI_MODE_FOCUS                  1
#define CHI_MODE_STRIKE                 2
#define STATUS_FOCUS_START              19
#define STATUS_FOCUS_LOOP               20
#define STATUS_FOCUS_END                21

#define INPUT_AXIS_SCALE                (1.0f / 32767.0f)
#define FOCUS_LEAVE_COST                -0.2f
#define TARGET_INPUT_DELAY              2
#define AREA_INDEX_TURNED_CAMERA        81  // the area with the camera above the player
#define SOUNDSET_ENTRY_CHI              7
#define FLOATY_TYPE_TRANSFORMED         16
#define CRUST_EFFECT_FOCUS_EMPTY        181
#define TLK_STRREF_QUICK_SAVE           130592
#define TLK_STRREF_NO_CHI               113474
#define TLK_STRREF_NO_HEAL_TRANSFORMED  115440

extern const BOOL EnableDebugMenu;



#define STRREF_TUTORIAL_BUTTON_Y        107590
#define Y_POUNDING_TIME                 5000000
#define Y_POUNDING_COUNT                3

char* ToggleFlyCamInput(char* sArguments)
{
    static char sResult[64];
    int nToggle;
    CCombat* pCombat = g_pAppBase->GetCombat();
    int nCount = sscanf(sArguments, "%d", &nToggle);
    if (pCombat && nCount > 0)
    {
        pCombat->m_pCombatInput->m_bFlyCamInput = nToggle;
        _snprintf(sResult, sizeof(sResult), "Sussess!");
    }
    else
    {
        _snprintf(sResult, sizeof(sResult), "CCombatInput :: Toggle failed");
    }
    return sResult;
}

// PC 0x0044A940
CCombatInput::CCombatInput(CCombat* pCombat)
{
    m_bReleasePending = FALSE;
    Reset();
    m_pCombat = pCombat;
    for (int i = 0; i < COMBAT_BUTTON_COUNT; i++)
    {
        SetButtonActiveState(i, TRUE);
    }
}

// PC 0x00448F40
void CCombatInput::Reset()
{
    m_nMoveX = 0;
    m_nMoveY = 0;
    m_nFlushDelay = 0;
    m_bFlyCamInput = 0;
    m_nInputDelay = 0;
    SoftReset();
    if (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature())
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetStatus(STATUS_HEALING, FALSE, 0xFFFFFFFF, 2.0f);
        g_pAppBase->GetCampaign()->GetPlayerCreature()->StopCharging();
    }
}

// PC 0x00448B30
void CCombatInput::SoftReset()
{
    m_nMoves = 0;
    m_nButtons = 0;
    for (int i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
    {
        m_aPressEvents[i].Reset();
        m_aReleaseEvents[i].Reset();
    }
    if (m_bReleasePending)
    {
        m_pCombat->m_pCombatStyles->ReleaseMove(COMBAT_BUTTON_BLOCK, NULL);
        m_bReleasePending = FALSE;
    }
    m_bAcceptHold = 1;
}

// No code of its own in the executable: every call is expanded
void CCombatInputEventStorage::Reset()
{
    m_nEvent = COMBATINPUT_NO_EVENT;
    m_nButton = COMBATINPUT_NO_EVENT;
}

// PC 0x00448FC0
void CCombatInput::HandleInputEvent(CActionTrigger* pTrigger)
{
    CPlayerCreature* pPlayerCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nAction = 0;
    float fTurn = pTrigger[2].m_fValue;
    float fLook = pTrigger[1].m_fValue;
    int nControlTurned = FALSE;

    // whether the style lets the player evade now
    int nAnimation = pPlayerCreature->GetCurrentAnimation();
    int nStyle = pPlayerCreature->GetCurrentStyle();
    bool bEvading = nStyle == STYLE_FREE_EVASION && (nAnimation == ANIMATION_EVADE_FIRST || nAnimation == ANIMATION_EVADE_SECOND || nAnimation == ANIMATION_EVADE_THIRD);
    BOOL bCanEvade;
    if (g_pAppBase->GetCombat()->m_pCombatStyles->GetStyleTree()->m_pStyleGroups[nStyle].m_bEvasionAllowed || (nStyle == STYLE_FREE_EVASION && !bEvading))
    {
        bCanEvade = TRUE;
    }
    else
    {
        bCanEvade = FALSE;
    }
    if (pPlayerCreature->GetPlayerControl()->AsCPlayerControlCamRelative())
    {
        nControlTurned = pPlayerCreature->GetPlayerControl()->AsCPlayerControlCamRelative()->m_bReversed;
    }

    InputSettings* pSettings = &g_pAppBase->GetXbInput()->m_aGamepads[0].m_cInputSettings;
    pPlayerCreature->m_fPreviousTurnInput = pPlayerCreature->m_fTurnInput;
    pPlayerCreature->m_fPreviousLookInput = pPlayerCreature->m_fLookInput;
    pPlayerCreature->m_fTurnInput = fTurn;
    pPlayerCreature->m_fLookInput = fLook;
    if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
    {
        CCameraKingdom* pKingdom = (CCameraKingdom*)g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1);
        pKingdom->HandleInput(-pTrigger[COMBATACTION_MOVE_Y].m_fValue, pTrigger[COMBATACTION_MOVE_X].m_fValue, pTrigger, g_pAppBase->GetFrameTime());
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA && !pPlayer->m_bCameraTransition)
    {
        pPlayer->SetCameraBehavior(BEHAVIOUR_TYPE_COMBAT_CAMERA, NULL);
    }

    bool bFirstPerson = false;
    BOOL bTurnedCamera = FALSE;
    if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && g_pAppBase->GetCampaign()->GetActiveAreaIndex() == AREA_INDEX_TURNED_CAMERA)
    {
        bTurnedCamera = TRUE;
    }
    BOOL bCanOpenMenu = TRUE;
    for (nAction = 0; nAction < COMBATACTION_COUNT; nAction++)
    {
        BOOL bMoveX = FALSE;
        BOOL bMoveY = FALSE;
        int nState = 0;
        if (bTurnedCamera && nAction == COMBATACTION_MOVE_X)
        {
            bMoveY = TRUE;
        }
        else if (bTurnedCamera && nAction == COMBATACTION_MOVE_Y)
        {
            pTrigger[nAction].m_fValue = -pTrigger[nAction].m_fValue;
            bMoveX = TRUE;
        }
        else if (!bTurnedCamera && nAction == COMBATACTION_MOVE_Y)
        {
            bMoveY = TRUE;
        }
        else if (nAction == COMBATACTION_MOVE_X)
        {
            bMoveX = TRUE;
        }
        else
        {
            nState = pTrigger[nAction].m_nState;
        }
        if (bMoveX)
        {
            int nMove = pTrigger[nAction].m_nState;
            m_nMoveX = nMove;
            if (pSettings->m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_DOUBLE_TAP || pSettings->m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BOTH)
            {
                if (pTrigger[nAction].m_nNumTaps >= 1 && bCanEvade)
                {
                    *(float*)&m_nMoveX = pTrigger[nAction].m_nLastValue * INPUT_AXIS_SCALE;
                    m_nButtons = MOVE_INPUT_ATTACK;
                    m_pCombat->m_pCombatStyles->FireMonitoredButtonEvent(COMBATINPUT_MOVE_EVADE);
                    if (bTurnedCamera)
                    {
                        float fValue = pTrigger[COMBATACTION_MOVE_Y].m_nLastValue * INPUT_AXIS_SCALE;
                        if (!pPlayerCreature->GetMainCombatTarget().IsValid())
                        {
                            float fCameraYaw = Yaw(g_pAppBase->GetCampaign()->m_pCamera->GetOrientation());
                            Quaternion qTurn = YawPitchRoll((fCameraYaw - Yaw(pPlayerCreature->m_cPositional.m_vOrientation)), 0.0f, 0.0f);
                            Vector vEvade = qTurn * Vector(0.0f, fValue, 0.0f);
                            vEvade.Normalize();
                            pPlayerCreature->DoEvasion(vEvade.GetX(), vEvade.m_fY, 0);
                        }
                        else if (nControlTurned)
                        {
                            pPlayerCreature->DoEvasion(fValue, 0.0f, 0);
                        }
                        else
                        {
                            pPlayerCreature->DoEvasion(-fValue, 0.0f, 0);
                        }
                        pTrigger[nAction].m_nNumTaps = 0;
                        pPlayerCreature->GetPlayerControl()->UpDown(0.0f);
                        pPlayerCreature->GetPlayerControl()->LeftRight(0.0f);
                    }
                    else
                    {
                        pPlayerCreature->DoEvasion(pTrigger[COMBATACTION_MOVE_X].m_nLastValue * INPUT_AXIS_SCALE, 0.0f, 0);
                        pTrigger[nAction].m_nNumTaps = 0;
                        pPlayerCreature->GetPlayerControl()->UpDown(0.0f);
                        pPlayerCreature->GetPlayerControl()->LeftRight(0.0f);
                    }
                }
            }
        }
        if (bMoveY)
        {
            int nMove = pTrigger[nAction].m_nState;
            m_nMoveY = nMove;
            if (pSettings->m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_DOUBLE_TAP || pSettings->m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BOTH)
            {
                if (pTrigger[nAction].m_nNumTaps >= 1 && bCanEvade)
                {
                    *(float*)&m_nMoveY = pTrigger[nAction].m_nLastValue * INPUT_AXIS_SCALE;
                    m_nButtons = MOVE_INPUT_ATTACK;
                    m_pCombat->GetCombatStyles()->FireMonitoredButtonEvent(COMBATINPUT_MOVE_EVADE);
                    if (bTurnedCamera)
                    {
                        float fValue = pTrigger[COMBATACTION_MOVE_X].m_nLastValue * INPUT_AXIS_SCALE;
                        if (!pPlayerCreature->GetMainCombatTarget().IsValid())
                        {
                            float fCameraYaw = Yaw(g_pAppBase->GetCampaign()->m_pCamera->GetOrientation());

                            Quaternion qTurn = YawPitchRoll((fCameraYaw - Yaw(pPlayerCreature->m_cPositional.m_vOrientation)), 0.0f, 0.0f);
                            Vector vEvade = qTurn * Vector(fValue, 0.0f, 0.0f);
                            vEvade.Normalize();
                            pPlayerCreature->DoEvasion(vEvade.m_fX, vEvade.m_fY, 0);
                        }
                        else if (nControlTurned)
                        {
                            pPlayerCreature->DoEvasion(0.0f, -fValue, 0);
                        }
                        else
                        {
                            pPlayerCreature->DoEvasion(0.0f, fValue, 0);
                        }
                    }
                    else
                    {
                        pPlayerCreature->DoEvasion(0.0f, pTrigger[COMBATACTION_MOVE_Y].m_nLastValue * INPUT_AXIS_SCALE, 0);
                    }
                    pTrigger[nAction].m_nNumTaps = 0;
                    pPlayerCreature->GetPlayerControl()->UpDown(0.0f);
                    pPlayerCreature->GetPlayerControl()->LeftRight(0.0f);
                }
            }
        }
        if (nState)
        {
            if (!g_pAppBase->IsPlayerInCombatState())
            {
                g_pAppBase->DeactivatePlayerCombatAreas();
                break;
            }
            switch (nAction)
            {
            case COMBATACTION_FOCUS:
                if (m_nActiveButtons & (1 << ACTIVE_FOCUS))
                {
                    CPlayerCreature* pFocusPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                    if (pFocusPlayer && pFocusPlayer->GetPolymorphed())
                    {
                        break;
                    }
                    if (nState != COMBATINPUT_PRESS || g_pAppBase->m_bCombatPaused)
                    {
                        break;
                    }
                    if (g_pAppBase->GetCampaign()->m_nCountYPound)
                    {
                        CheckYButtonPounding();
                    }
                    if (g_pAppBase->GetFocusCreature() != CObjectId::INVALID_ID)
                    {
                        if (g_pAppBase->GetFocusCreature() != pFocusPlayer->GetId())
                        {
                            int nFocus = (int)(pFocusPlayer->GetFocusMax() * FOCUS_LEAVE_COST);  // leaving the focus of somebody else costs focus
                            nFocus = min(nFocus, 0);
                            if (pFocusPlayer->m_cFocus.m_fStatCur > 0.0f)
                            {
                                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYFOCUS, 0);
                                pEffect->SetCreator(g_pAppBase->GetFocusCreature());
                                pEffect->SetSubType(CGameEffect::SUBTYPE_SUPERNATURAL);
                                pEffect->SetInteger(0, nFocus);
                                pEffect->SetUnblockable(TRUE);
                                pFocusPlayer->ApplyEffect(pEffect, FALSE, FALSE);
                            }
                            else
                            {
                                if (!CCrustEffect::IsEffectActive(pFocusPlayer->GetId(), CRUST_EFFECT_FOCUS_EMPTY, FALSE))
                                {
                                    CCrustEffect::Create(CRUST_EFFECT_FOCUS_EMPTY, pFocusPlayer->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                                }
                                break;
                            }
                        }
                        g_pAppBase->DeactivateFocusMode(TRUE, TRUE);
                        FireMonitoredButtonEvent(ACTIVE_FOCUS, COMBATINPUT_MOVE_FOCUS_OFF);
                    }
                    else if (!pFocusPlayer->GetStatus(STATUS_STUNT_MODEL_LOADED))
                    {
                        g_pAppBase->ActivateFocusMode(pFocusPlayer->GetId());
                        FireMonitoredButtonEvent(ACTIVE_FOCUS, COMBATINPUT_MOVE_FOCUS_ON);
                    }
                }
                break;
            case COMBATACTION_MENU:
                if (nState == COMBATINPUT_PRESS && bCanOpenMenu)
                {
                    g_pAppBase->GetCampaign()->GetSavedGameImage(TRUE, FALSE);
                    g_pAppBase->m_bInGameMenuRequested = TRUE;
                }
                break;
            case COMBATACTION_QUICK_LOAD:
                if (nState == COMBATINPUT_PRESS)
                {
                    STR_RES cSaveName;
                    g_pExoBase->GetTlkTable()->Fetch(TLK_STRREF_QUICK_SAVE, cSaveName, 0, FALSE, TRUE);
                    CExoString sImage;
                    CExoString sDirectory(cSaveName.m_sString.CStr());
                    sImage.Format("SAVE:%s\\SaveImage", sDirectory.CStr());
                    sImage = g_pExoBase->GetExoAliasList()->ResolveFileName(sImage, RESTYPE_TGA, FALSE);
                    if (CPanelSave::ValidateFile(sImage, FALSE) == 0 && CCampaign::CopyToInProgress(sDirectory, FALSE) == 0)
                    {
                        g_pAppBase->GetGameOptions()->SaveToDisk();
                        g_pExoSound->SetMusicState(0, FALSE, TRUE);
                        g_pExoSound->ActivateUpdateThread();
                        BOOL bPresent = CPreventGameFromDrawing::m_nReferences == 0;
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(30);
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(-1, TRUE);
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) != NULL)
                        {
                            UpdateScreen(FALSE, bPresent);
                        }
                        CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame;
                        pRebootInfo->SetSaveName(sDirectory);
                        pRebootInfo->m_nBuildType = E3;
                        pRebootInfo->SetGamepad(g_pAppBase->GetXbInput()->m_cGUIInput.m_aActions[GUIACTION_GAMEPAD].m_nState);
                        pRebootInfo->m_nLoadMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
                        pRebootInfo->SetScreenIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->GetScreenIndex());
                        pRebootInfo->SetMovieIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex);
                        g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
                        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) != NULL)
                        {
                            UpdateScreen(FALSE, bPresent);
                        }
                    }
                    else
                    {
                        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
                    }
                    g_pExoSound->DeactivateUpdateThread();
                }
                break;
            case COMBATACTION_HEAL:
                if (m_nActiveButtons & ACTIVE_BUTTON_HEAL)
                {
                    if (nState == COMBATINPUT_PRESS || nState == COMBATINPUT_HOLD || nState == -COMBATINPUT_HOLD)
                    {
                        if (!g_pAppBase->m_bCombatPaused)
                        {
                            if (pPlayer->GetChi() > 0 && (unsigned int)pPlayer->GetHealth() < (unsigned int)pPlayer->GetHealthBase() && !pPlayer->GetStatus(STATUS_TRANSFORMED))
                            {
                                if (!pPlayer->GetStatus(STATUS_STUNT_MODEL_LOADED))
                                {
                                    pPlayer->SetStatus(STATUS_HEALING, TRUE, -1, 2.0f);
                                    FireMonitoredButtonEvent(ACTIVE_HEAL, COMBATINPUT_MOVE_HEAL_ON);
                                }
                            }
                            else if (pPlayer->GetStatus(STATUS_TRANSFORMED))
                            {
                                if (nState == COMBATINPUT_PRESS)
                                {
                                    CFloatyManager().CreateFloatyTextFireAndForget(pPlayer, FLOATY_TYPE_TRANSFORMED, TLK_STRREF_NO_HEAL_TRANSFORMED);
                                }
                            }
                            else if (nState == COMBATINPUT_PRESS)
                            {
                                if (pPlayer->GetChi() <= 0)
                                {
                                    if (!CCrustEffect::IsEffectActive(pPlayer->GetId(), CRUST_EFFECT_NO_CHI, TRUE))
                                    {
                                        CCrustEffect::Create(CRUST_EFFECT_NO_CHI, pPlayer->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                                        CFloatyManager().CreateFloatyTextFireAndForget(pPlayer, FLOATY_TYPE_CHI, TLK_STRREF_NO_CHI);
                                    }
                                }
                                else if ((unsigned int)pPlayer->GetHealth() >= (unsigned int)pPlayer->GetHealthBase())
                                {
                                    pPlayer->PlayHealSound();
                                    ((CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))->PulseHealth(0.5f);
                                }
                            }
                        }
                    }
                    else
                    {
                        pPlayer->SetStatus(STATUS_HEALING, FALSE, -1, 2.0f);
                        FireMonitoredButtonEvent(ACTIVE_HEAL, COMBATINPUT_MOVE_HEAL_OFF);
                    }
                }
                break;
            case COMBATACTION_STYLE_DOWN:
            case COMBATACTION_STYLE_LEFT:
            case COMBATACTION_STYLE_RIGHT:
            case COMBATACTION_STYLE_UP:
            case COMBATACTION_STYLE_1:
            case COMBATACTION_STYLE_1 + 1:
            case COMBATACTION_STYLE_1 + 2:
            case COMBATACTION_STYLE_1 + 3:
            case COMBATACTION_STYLE_1 + 4:
            case COMBATACTION_STYLE_1 + 5:
            case COMBATACTION_STYLE_1 + 6:
            case COMBATACTION_STYLE_1 + 7:
            case COMBATACTION_STYLE_1 + 8:
            case COMBATACTION_STYLE_1 + 9:
                if (!pPlayer->GetStatus(STATUS_STYLE_LOCKED) && GetButtonActiveState(ACTIVE_STYLE))
                {
                    CPanelCombatStyleSelector1* pSelector = g_pAppBase->GetGuiManager()->GetCombatStyleSelector();
                    if (pSelector)
                    {
                        if (pSelector->m_pActiveControl)
                        {
                            switch (nAction)
                            {
                            case COMBATACTION_STYLE_LEFT:
                                pSelector->OnLeft(NULL, nState);
                                break;
                            case COMBATACTION_STYLE_RIGHT:
                                pSelector->OnRight(NULL, nState);
                                break;
                            case COMBATACTION_STYLE_UP:
                                pSelector->OnUp(NULL, nState);
                                break;
                            case COMBATACTION_STYLE_DOWN:
                                pSelector->OnDown(NULL, nState);
                                break;
                            default:
                                pSelector->OnStyleKey((CGuiControl*)(nAction - COMBATACTION_STYLE_1), nState);
                                break;
                            }
                        }
                        else
                        {
                            pSelector->SetActiveToFirst();
                        }
                    }
                    FireMonitoredButtonEvent(ACTIVE_STYLE, COMBATINPUT_MOVE_STYLE);
                }
                break;
            case COMBATACTION_SELECT_NEXT:
                if (GetButtonActiveState(ACTIVE_SELECT_NEXT))
                {
                    if (nState == COMBATINPUT_PRESS)
                    {
                        if (g_pAppBase->m_cSelectModes.m_nSelectNextMode == 0)
                        {
                            if (GetButtonActiveState(ACTIVE_TARGET_LOCK) && (pTrigger[COMBATACTION_SELECT_PREVIOUS].m_nState == COMBATINPUT_PRESS || pTrigger[COMBATACTION_SELECT_PREVIOUS].m_nState == COMBATINPUT_HOLD))
                            {
                                // both buttons turn the lock on and off
                                if (!m_nInputDelay)
                                {
                                    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetTargetLock())
                                    {
                                        FireMonitoredButtonEvent(ACTIVE_TARGET_LOCK, COMBATINPUT_MOVE_TARGET_LOCK);
                                        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTargetLock(FALSE);
                                    }
                                    else
                                    {
                                        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTargetLock(TRUE);
                                    }
                                    m_nInputDelay = TARGET_INPUT_DELAY;
                                }
                            }
                            else
                            {
                                if (!g_pAppBase->GetCampaign()->GetPlayerCreature()->GetTargetLock())
                                {
                                    m_nInputDelay = TARGET_INPUT_DELAY;
                                }
                                g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTargetLock(TRUE);
                                m_pCombat->SelectNextCombatTarget(TRUE);
                                if (GetButtonActiveState(ACTIVE_SELECT_ANY))
                                {
                                    FireMonitoredButtonEvent(ACTIVE_SELECT_ANY, COMBATINPUT_MOVE_SELECT_ANY);
                                }
                                else
                                {
                                    FireMonitoredButtonEvent(ACTIVE_SELECT_NEXT, COMBATINPUT_MOVE_SELECT_NEXT);
                                }
                            }
                        }
                        else if (g_pAppBase->m_cSelectModes.m_nSelectNextMode == 1)
                        {
                            if (g_pAppBase->m_nInputClass == 0)
                            {
                                g_pAppBase->SetGamePaused(TRUE, FALSE);
                                g_pAppBase->GetGuiManager()->NewPanel(PANEL_STYLE_SWITCH_BIG, 0);
                            }
                        }
                    }
                    else if (nState == -COMBATINPUT_PRESS)
                    {
                        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STYLE_SWITCH_BIG);
                    }
                }
                break;
            case COMBATACTION_SELECT_PREVIOUS:
                if (GetButtonActiveState(ACTIVE_SELECT_PREVIOUS) && nState == COMBATINPUT_PRESS)
                {
                    if (GetButtonActiveState(ACTIVE_TARGET_LOCK) && (pTrigger[COMBATACTION_SELECT_NEXT].m_nState == COMBATINPUT_PRESS || pTrigger[COMBATACTION_SELECT_NEXT].m_nState == COMBATINPUT_HOLD))
                    {
                        if (!m_nInputDelay)
                        {
                            if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetTargetLock())
                            {
                                FireMonitoredButtonEvent(ACTIVE_TARGET_LOCK, COMBATINPUT_MOVE_TARGET_LOCK);
                                g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTargetLock(FALSE);
                            }
                            else
                            {
                                g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTargetLock(TRUE);
                            }
                            m_nInputDelay = TARGET_INPUT_DELAY;
                        }
                    }
                    else
                    {
                        if (!g_pAppBase->GetCampaign()->GetPlayerCreature()->GetTargetLock())
                        {
                            m_nInputDelay = TARGET_INPUT_DELAY;
                        }
                        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTargetLock(TRUE);
                        m_pCombat->SelectNextCombatTarget(FALSE);
                        if (GetButtonActiveState(ACTIVE_SELECT_ANY))
                        {
                            FireMonitoredButtonEvent(ACTIVE_SELECT_ANY, COMBATINPUT_MOVE_SELECT_ANY);
                        }
                        else
                        {
                            FireMonitoredButtonEvent(ACTIVE_SELECT_PREVIOUS, COMBATINPUT_MOVE_SELECT_PREVIOUS);
                        }
                    }
                }
                break;
            case COMBATACTION_DEBUG:
                if (nState > 0 && E3 != 1 && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED) && EnableDebugMenu)
                {
                    g_pAppBase->GetGuiManager()->OpenDebugPanel(NULL);
                    g_pAppBase->RequestPause();
                }
                break;
            case COMBATACTION_FIRST_PERSON:
                if (nState > 0 && !g_pAppBase->m_bCombatPaused && E3 != 1 && !pPlayer->GetStatus(STATUS_EVASION) && !pPlayer->m_pCamTransitionManager->m_bLockCamera)
                {
                    pPlayer->SetCameraBehavior(BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA, NULL);
                    g_pAppBase->SetCombatPaused(TRUE, FALSE);
                    bFirstPerson = true;
                }
                break;
            case COMBATACTION_PAUSE:
                if (GetButtonActiveState(ACTIVE_PAUSE) && !bFirstPerson && nState == COMBATINPUT_PRESS)
                {
                    g_pAppBase->SetCombatPaused(!g_pAppBase->m_bCombatPaused, TRUE);
                    bCanOpenMenu = FALSE;
                    if (g_pAppBase->m_bCombatPaused)
                    {
                        FireMonitoredButtonEvent(ACTIVE_PAUSE, COMBATINPUT_MOVE_PAUSE_ON);
                    }
                    else
                    {
                        FireMonitoredButtonEvent(ACTIVE_PAUSE, COMBATINPUT_MOVE_PAUSE_OFF);
                    }
                }
                break;
            case COMBATACTION_CHI:
                if ((m_nActiveButtons & ACTIVE_BUTTON_CHI) && !pPlayer->GetStatus(STATUS_STUNT_MODEL_LOADED) && !g_pAppBase->m_bCombatPaused)
                {
                    switch (pPlayer->m_nChiMode)
                    {
                    case CHI_MODE_STRIKE:
                        if (nState == COMBATINPUT_PRESS)
                        {
                            if (pPlayer->GetStatus(STATUS_CHI_MODE))
                            {
                                pPlayer->SetStatus(STATUS_CHI_MODE, FALSE, -1, 2.0f);
                                FireMonitoredButtonEvent(ACTIVE_CHI, COMBATINPUT_MOVE_CHI_OFF);
                            }
                            else if (pPlayer->GetChi() > 0)
                            {
                                pPlayer->SetStatus(STATUS_CHI_MODE, TRUE, -1, 2.0f);
                                pPlayer->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_CHI);
                                FireMonitoredButtonEvent(ACTIVE_CHI, COMBATINPUT_MOVE_CHI_ON);
                            }
                            else
                            {
                                CCrustEffect::Create(CRUST_EFFECT_NO_CHI, pPlayer->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                                CFloatyManager().CreateFloatyTextFireAndForget(pPlayer, FLOATY_TYPE_CHI, TLK_STRREF_NO_CHI);
                            }
                        }
                        break;
                    case CHI_MODE_FOCUS:
                        if (nState == COMBATINPUT_PRESS)
                        {
                            int nQuanta = m_pCombat->m_pCombatStyles->GetStyleTree()->GetStyleGroup(pPlayer->GetCurrentStyle())->m_nChargeQuanta;
                            if (pPlayer->GetStatus(STATUS_FOCUS_START))
                            {
                                if (pPlayer->GetChi() >= nQuanta * 2)
                                {
                                    pPlayer->SetStatus(STATUS_FOCUS_START, FALSE, -1, 2.0f);
                                    pPlayer->SetStatus(STATUS_FOCUS_LOOP, TRUE, -1, 2.0f);
                                    pPlayer->m_fChiCharge = (float)pPlayer->GetChiCharge() + nQuanta;
                                }
                            }
                            else if (pPlayer->GetStatus(STATUS_FOCUS_LOOP))
                            {
                                if (pPlayer->GetChi() >= nQuanta * 3)
                                {
                                    pPlayer->SetStatus(STATUS_FOCUS_LOOP, FALSE, -1, 2.0f);
                                    pPlayer->SetStatus(STATUS_FOCUS_END, TRUE, -1, 2.0f);
                                    pPlayer->m_fChiCharge = (float)pPlayer->GetChiCharge() + nQuanta;
                                }
                            }
                            else if (!pPlayer->GetStatus(STATUS_FOCUS_END))
                            {
                                if (pPlayer->GetChi() >= nQuanta)
                                {
                                    pPlayer->SetStatus(STATUS_FOCUS_START, TRUE, -1, 2.0f);
                                    pPlayer->m_fChiCharge = (float)nQuanta;
                                }
                            }
                        }
                        break;
                    case CHI_MODE_CHARGE:
                        AddEvent(nState, nAction);
                        break;
                    default:
                        pPlayer->SetChiMode(STATUS_CHI_MODE);
                        break;
                    }
                }
                break;
            case 4:
            case 10:
                break;
            default:
                if (!pPlayer->GetStatus(STATUS_STUNT_MODEL_LOADED))
                {
                    AddEvent(nState, nAction);
                }
                else if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED))
                {
                    if (nAction == COMBAT_BUTTON_START)
                    {
                        ((CPanelPaused*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED))->ShowController();
                    }
                }
                break;
            }
        }
        else if (!bMoveX && !bMoveY && nAction == COMBAT_BUTTON_ATTACK && (m_nButtons & MOVE_INPUT_ATTACK))
        {
            // the button was let go while nobody listened
            for (int i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
            {
                if (g_pAppBase->m_bCombatPaused)
                {
                    m_bReleasePending = TRUE;
                }
                else if (m_aReleaseEvents[i].m_nButton == COMBATINPUT_NO_EVENT)
                {
                    m_aReleaseEvents[i].m_nButton = COMBAT_BUTTON_ATTACK;
                    m_aReleaseEvents[i].m_nEvent = COMBATINPUT_RELEASE;
                    break;
                }
            }
        }
    }
}

// PC 0x0044A8D0
void CCombatInput::Update()
{
    if (!IsQueueEmpty())
    {
        if (m_nFlushDelay > 1)
        {
            m_nFlushDelay = 0;
            FlushInput();
        }
        m_nFlushDelay++;
    }
    if (m_nInputDelay)
    {
        m_nInputDelay--;
    }
    m_pCombat->m_pCombatStyles->ExecuteMovement(*(float*)&m_nMoveX, *(float*)&m_nMoveY, NULL);
}

// PC 0x00448BD0
void CCombatInput::FlushInput()
{
    unsigned long nMoves = 0;
    BOOL bPaused = g_pAppBase->m_bCombatPaused;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nAnimation = pPlayer->GetCurrentAnimation();
    bool bEvading = pPlayer->GetCurrentStyle() == STYLE_FREE_EVASION && (nAnimation == ANIMATION_EVADE_FIRST || nAnimation == ANIMATION_EVADE_SECOND || nAnimation == ANIMATION_EVADE_THIRD);
    while (!IsQueueEmpty())
    {
        int i;
        if (bPaused)
        {
            for (i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
            {
                m_aPressEvents[i].Reset();
            }
        }
        else
        {
            for (i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
            {
                CCombatInputEventStorage& cEvent = m_aPressEvents[i];
                if (cEvent.m_nEvent == COMBATINPUT_PRESS)
                {
                    switch (cEvent.m_nButton)
                    {
                    case COMBAT_BUTTON_SPECIAL:
                        if ((m_nActiveButtons & ACTIVE_BUTTON_SPECIAL) && !(nMoves & MOVE_INPUT_SPECIAL))
                        {
                            nMoves |= MOVE_INPUT_SPECIAL;
                        }
                        break;
                    case COMBAT_BUTTON_START:
                        if ((m_nActiveButtons & ACTIVE_BUTTON_START) && !(nMoves & MOVE_INPUT_START))
                        {
                            nMoves |= MOVE_INPUT_START;
                        }
                        break;
                    }
                }
                if (cEvent.m_nEvent == COMBATINPUT_PRESS || (m_bAcceptHold && cEvent.m_nEvent == COMBATINPUT_HOLD))
                {
                    m_bAcceptHold = 0;
                    if (cEvent.m_nButton == COMBAT_BUTTON_ATTACK)
                    {
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))
                        {
                            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
                        }
                        if ((m_nActiveButtons & ACTIVE_BUTTON_ATTACK) && !bEvading && !(nMoves & MOVE_INPUT_ATTACK))
                        {
                            nMoves |= MOVE_INPUT_ATTACK;
                        }
                    }
                }
                cEvent.Reset();
            }
        }
        m_nButtons |= nMoves;
        if (nMoves)
        {
            m_pCombat->m_pCombatStyles->ExecuteMove(nMoves, NULL);
        }
        nMoves = 0;
        for (i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
        {
            if (m_aReleaseEvents[i].m_nEvent == COMBATINPUT_RELEASE)
            {
                switch (m_aReleaseEvents[i].m_nButton)
                {
                case COMBAT_BUTTON_ATTACK:
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))
                    {
                        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
                    }
                    if (m_nActiveButtons & ACTIVE_BUTTON_ATTACK)
                    {
                        if (!bEvading)
                        {
                            if ((nMoves & MOVE_INPUT_ATTACK) || !(m_nButtons & MOVE_INPUT_ATTACK))
                            {
                                break;
                            }
                            nMoves |= MOVE_INPUT_ATTACK;
                            m_nButtons &= ~MOVE_INPUT_ATTACK;
                        }
                        m_nButtons &= ~MOVE_INPUT_ATTACK;
                    }
                    break;
                case COMBAT_BUTTON_START:
                    if ((m_nActiveButtons & ACTIVE_BUTTON_START) && !(nMoves & MOVE_INPUT_START) && (m_nButtons & MOVE_INPUT_START))
                    {
                        nMoves |= MOVE_INPUT_START;
                        m_nButtons &= ~MOVE_INPUT_START;
                    }
                    break;
                case COMBAT_BUTTON_SPECIAL:
                    if ((m_nActiveButtons & ACTIVE_BUTTON_SPECIAL) && !(nMoves & MOVE_INPUT_SPECIAL) && (m_nButtons & MOVE_INPUT_SPECIAL))
                    {
                        nMoves |= MOVE_INPUT_SPECIAL;
                        m_nButtons &= ~MOVE_INPUT_SPECIAL;
                    }
                    break;
                }
            }
            m_pCombat->m_pCombatStyles->UpdateCombo(m_aReleaseEvents[i].m_nButton);
            m_aReleaseEvents[i].Reset();
        }
        if (nMoves)
        {
            m_pCombat->m_pCombatStyles->ReleaseMove(nMoves, NULL);
        }
        m_nMoves = nMoves = 0;
    }
}

// No code of its own in the executable: every call is expanded
BOOL CCombatInput::IsQueueEmpty()
{
    for (int i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
    {
        if (m_aReleaseEvents[i].m_nButton != COMBATINPUT_NO_EVENT || m_aPressEvents[i].m_nButton != COMBATINPUT_NO_EVENT)
        {
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x00448900
void CCombatInput::AddEvent(int nEvent, int nButton)
{
    if (nButton == COMBAT_BUTTON_START && g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED) && nEvent == COMBATINPUT_PRESS)
    {
        ((CPanelPaused*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED))->ShowController();
        return;
    }
    for (int i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
    {
        if (nEvent == COMBATINPUT_PRESS || nEvent == -COMBATINPUT_PRESS || nEvent == COMBATINPUT_HOLD || nEvent == -COMBATINPUT_HOLD)
        {
            if (m_aPressEvents[i].m_nButton == COMBATINPUT_NO_EVENT)
            {
                m_aPressEvents[i].m_nButton = nButton;
                m_aPressEvents[i].m_nEvent = nEvent;
                return;
            }
        }
        else if (nEvent == COMBATINPUT_RELEASE || nEvent == -COMBATINPUT_RELEASE)
        {
            if (g_pAppBase->m_bCombatPaused)
            {
                if (nButton == 0)
                {
                    m_bReleasePending = TRUE;
                }
            }
            else if (m_aReleaseEvents[i].m_nButton == COMBATINPUT_NO_EVENT)
            {
                m_aReleaseEvents[i].m_nButton = nButton;
                m_aReleaseEvents[i].m_nEvent = nEvent;
                return;
            }
        }
    }
}

// PC 0x004489D0
BOOL CCombatInput::GetButtonActiveState(int nButton)
{
    if (nButton >= 0 && nButton < COMBAT_BUTTON_COUNT)
    {
        return (m_nActiveButtons & (1 << nButton)) == (1 << nButton);
    }
    return FALSE;
}

// PC 0x00448A00
void CCombatInput::SetButtonActiveState(int nButton, BOOL bActive)
{
    if (nButton >= 0 && nButton < COMBAT_BUTTON_COUNT)
    {
        unsigned int nMask = 1 << nButton;
        if (bActive)
        {
            m_nActiveButtons |= nMask;
        }
        else
        {
            m_nActiveButtons &= ~nMask;
        }
    }
}

// PC 0x00448A30
void CCombatInput::FireMonitoredButtonEvent(int nEvent, int nMove)
{
    if (m_pCombat->GetSignalBlockBroken() && m_pCombat->m_nMonitoredButton != -1)
    {
        int nSignal = COMBATINPUT_MOVE_OTHER;
        if (nEvent == m_pCombat->m_nMonitoredButton)
        {
            nSignal = nMove;
        }
        CScriptEvent* pScriptEvent = new CScriptEvent();
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_COMBAT;
        pScriptEvent->SetInteger(0, nSignal);
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId(), g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    }
}

// PC 0x00448E40
void CCombatInput::CheckYButtonPounding()
{
    static int nButtonCount;
    static unsigned __int64 nTimeSinceFirstPounding;

    if (g_pAppBase->GetCampaign()->GetChapter() <= 1)
    {
        if (g_pAppBase->GetWorldTimer()->GetSnapshotTime() - nTimeSinceFirstPounding > Y_POUNDING_TIME)
        {
            nTimeSinceFirstPounding = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
            nButtonCount = 1;
        }
        else
        {
            nButtonCount++;
            if (nButtonCount >= Y_POUNDING_COUNT)
            {
                CTutorial cTutorial;
                cTutorial.ShowTutorialForce(TUTORIAL_BUTTON_Y, STRREF_TUTORIAL_BUTTON_Y);
                g_pAppBase->GetCampaign()->m_nCountYPound = 0;
            }
        }
    }
}

CCombatInputEventStorage::CCombatInputEventStorage()
{
    Reset();
}

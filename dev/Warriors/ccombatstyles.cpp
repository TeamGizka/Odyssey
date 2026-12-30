///////////////////////////////////////////////////////////////////////////////
//  ccombatstyles.cpp
//
//  The style moves of the player: the buttons that select a move, the moves
//  it chains to and the animations they queue.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "ccombatstyles.h"
#include "aimaster.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatai_npc.h"
#include "ccombatanimation.h"
#include "ccombatinput.h"
#include "CCreature.h"
#include "ccrusteffect.h"
#include "ccutscenemoves.h"
#include "cgameeffect.h"
#include "cplayercontrol.h"
#include "cplayercreature.h"
#include "crules.h"
#include "scriptevent.h"
#include "cstyledescriptor.h"
#include "../Aurora/aurcamera.h"
#include "cbehaviourcamera.h"

#define CHI_MODE_STRIKE                 2
#define MOVE_NONE                       -1
#define MOVE_BLOCK                      0
#define MOVE_CHARGE                     1
#define MOVE_MAX_CHAIN                  10
#define MOVE_ALL_LINES                  9999

#define MOVE_INPUT_LIGHT                0x0001
#define MOVE_INPUT_BLOCK                0x0010
#define MOVE_INPUT_HEAVY                0x0100
#define MOVE_INPUT_AREA                 0x0101
#define MOVE_INPUT_CHARGE               0x1000
#define MOVE_INPUT_ALL                  0x1111

#define COMBAT_BUTTON_LIGHT             0
#define COMBAT_BUTTON_HEAVY             1
#define COMBAT_BUTTON_BLOCK             2
#define COMBAT_BUTTON_CHARGE            3
#define COMBAT_BUTTON_POWER             11
#define COMBAT_BUTTON_AREA              12
#define COMBAT_BUTTON_HEAVY_RELEASE     14
#define COMBAT_BUTTON_LEFT_TRIGGER      15
#define COMBAT_BUTTON_LIGHT_RELEASE     17
#define COMBAT_BUTTON_RIGHT_TRIGGER     19

#define MONITORED_NONE                  -1
#define MONITORED_LIGHT_COMBO2          15
#define MONITORED_LIGHT_COMBO3          16
#define MONITORED_LIGHT_COMBO4          17
#define MONITORED_HEAVY_COMBO2          18
#define MONITORED_HEAVY_COMBO3          19
#define MONITORED_HEAVY_COMBO4          20

#define COMBAT_EVENT_LIGHT              1040
#define COMBAT_EVENT_LIGHT_COMBO2       1041
#define COMBAT_EVENT_LIGHT_COMBO3       1042
#define COMBAT_EVENT_LIGHT_COMBO4       1043
#define COMBAT_EVENT_HEAVY              1044
#define COMBAT_EVENT_HEAVY_COMBO2       1045
#define COMBAT_EVENT_HEAVY_COMBO3       1046
#define COMBAT_EVENT_HEAVY_COMBO4       1047
#define COMBAT_EVENT_BLOCK              1050
#define COMBAT_EVENT_BLOCK_RELEASED     1051
#define COMBAT_EVENT_POWER              1062
#define COMBAT_EVENT_AREA               1063
#define COMBAT_EVENT_WRONG_BUTTON       1065

#define STATUS_HELD                     2
#define STATUS_CUTSCENE_HOLD            50

#define ANIMATION_BLOCK                 74
#define ANIMATION_EVADE_FIRST           194
#define ANIMATION_EVADE_SECOND          195
#define ANIMATION_EVADE_THIRD           196
#define BLOCK_BLEND_TIME                0.5f
#define EVADE_INPUT_DEAD_ZONE           0.1
#define CRUSTEFFECT_NO_CHI              180
#define TWODA_STYLES                    77
#define STYLE_FREE_EVASION              76
#define AREA_ARENA                      81

#define STYLESUPERLIST_COLUMN_STYLEDATA 4
#define CUTSCENEMOVES_COLUMN_NEXTMOVE   5
#define CUTSCENEMOVES_COLUMN_ANIMATION  7

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0044B940
CCombatStyles::CCombatStyles(CCombat* pCombat)
{
    Reset();
    m_pCombat = pCombat;
    m_nMaxMoves = MOVE_ALL_LINES;
    for (int i = 0; i < 7; i++)
    {
        m_anStyleOrder[i] = i;
    }
}

// Dead code: not in the PC executable
void CCombatStyles::DumpState()
{
}

// PC 0x0044AE60
int CCombatStyles::Reset()
{
    m_cMove.m_nInput = 0;
    m_cMove.m_nPreviousMove = MOVE_ANY;
    m_cMove.m_nCharge = 0;
    m_nInput = 0;
    m_bActivatingBlock = FALSE;
    return 0;
}

// PC 0x0044B9E0
void CCombatStyles::ExecuteMovement(float fSideways, float fForward, CPlayerCreature* pCreature)
{
    if (pCreature == NULL)
    {
        pCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    }

    int nAnimation = pCreature->GetCurrentAnimation();
    int nStyle = pCreature->GetCurrentStyle();
    bool bEvading = nStyle == STYLE_FREE_EVASION && (nAnimation == ANIMATION_EVADE_FIRST || nAnimation == ANIMATION_EVADE_SECOND || nAnimation == ANIMATION_EVADE_THIRD);
    BOOL bEvasionAllowed = g_pAppBase->GetCombat()->m_pCombatStyles->GetStyleTree()->GetEvasionAllowed(pCreature->GetCurrentStyle()) || (nStyle == STYLE_FREE_EVASION && !bEvading);
    if (GetCombat()->m_pCombatInput->m_nButtons == MOVE_INPUT_BLOCK && bEvasionAllowed)
    {
        int nControlScheme = g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD];
        if ((nControlScheme == 1 || nControlScheme == 2) && (fabs(fSideways) >= EVADE_INPUT_DEAD_ZONE || fabs(fForward) >= EVADE_INPUT_DEAD_ZONE))
        {
            BOOL bEvaded;
            if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && g_pAppBase->GetCampaign()->GetActiveAreaIndex() == AREA_ARENA)
            {
                if (!pCreature->GetMainCombatTarget().IsValid())
                {
                    float fYaw = Yaw(g_pAppBase->GetCampaign()->m_pCamera->GetOrientation());
                    Quaternion qTurn = YawPitchRoll(fYaw - Yaw(pCreature->m_cPositional.m_vOrientation), 0.0f, 0.0f);
                    Vector vDirection;
                    if (fabs(fForward) > fabs(fSideways))
                    {
                        vDirection = qTurn * Vector(fForward, 0.0f, 0.0f);
                    }
                    else
                    {
                        Vector vSideways;
                        vSideways.m_fY = fSideways;
                        vDirection = qTurn * -vSideways;
                    }
                    vDirection.Normalize();
                    bEvaded = pCreature->DoEvasion(vDirection.GetX(), vDirection.m_fY, m_cMove.m_nInput);
                }
                else if (pCreature->GetPlayerControl()->AsCPlayerControlCamRelative() && pCreature->GetPlayerControl()->AsCPlayerControlCamRelative()->m_bReversed)
                {
                    bEvaded = pCreature->DoEvasion(-fSideways, -fForward, m_cMove.m_nInput);
                }
                else
                {
                    bEvaded = pCreature->DoEvasion(fSideways, fForward, m_cMove.m_nInput);
                }
            }
            else
            {
                bEvaded = pCreature->DoEvasion(fSideways, fForward, m_cMove.m_nInput);
            }
            if (bEvaded)
            {
                g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl()->UpDown(0.0f);
                g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl()->LeftRight(0.0f);
            }
        }
    }
    else if (pCreature->GetCombatAnimation()->IsMovementAllowed() && !pCreature->GetIsStunnedOrKnockedDown())
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl()->UpDown(-fForward);
        g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl()->LeftRight(fSideways);
    }
}

// PC 0x0044C3C0
void CCombatStyles::ReleaseMove(unsigned long nInput, CPlayerCreature* pCreature)
{
    if (pCreature == NULL)
    {
        pCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    }

    CSimpleMoveStorage cMove;
    cMove.m_nInput = nInput;
    cMove.m_nCharge = -1;
    cMove.m_nPreviousMove = m_cMove.m_nPreviousMove;
    DoMoveReleaseResolution(&cMove, pCreature);
    m_cMove.m_nCharge = 0;
    m_cMove.m_nInput = 0;
}

// PC 0x0044CB00
void CCombatStyles::ExecuteMove(unsigned long nInput, CPlayerCreature* pCreature)
{
    if (pCreature == NULL)
    {
        pCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    }

    if (!GetCombat()->m_pCombatInput->GetButtonActiveState(COMBAT_BUTTON_POWER) && (nInput & MOVE_INPUT_HEAVY))
    {
        m_cMove.m_nInput = MOVE_INPUT_LIGHT;
        m_nInput = MOVE_INPUT_LIGHT;
    }
    else if (!GetCombat()->m_pCombatInput->GetButtonActiveState(COMBAT_BUTTON_AREA) && (nInput & MOVE_INPUT_AREA) == MOVE_INPUT_AREA)
    {
        m_cMove.m_nInput = MOVE_INPUT_LIGHT;
        m_nInput = MOVE_INPUT_LIGHT;
    }
    else
    {
        m_nInput |= nInput;
        m_cMove.m_nInput = nInput;
    }

    int nAnimation;
    m_cMove.m_nCharge = 0;
    int nMove;
    GetCombat()->m_pCombatInput->m_nMoves = 0;
    unsigned int nType = m_cMove.m_nInput & MOVE_INPUT_ALL;
    int nLastMove = m_cMove.m_nPreviousMove;
    if (nType == MOVE_INPUT_BLOCK)
    {
        nMove = MOVE_BLOCK;
        pCreature->m_nBlockAnimation = ANIMATION_BLOCK;
        nAnimation = ANIMATION_BLOCK;
    }
    else if (nType == MOVE_INPUT_CHARGE)
    {
        nMove = MOVE_CHARGE;
        pCreature->m_nBlockAnimation = ANIMATION_BLOCK;
        nAnimation = ANIMATION_BLOCK;
    }
    else
    {
        nMove = DoMoveResolution(&m_cMove, &nAnimation, pCreature, FALSE);
    }

    BOOL bHeld = (pCreature->GetStatus(STATUS_HELD) && nMove != MOVE_BLOCK) || pCreature->GetStatus(STATUS_HELPLESS) || pCreature->GetStatus(STATUS_CUTSCENE_HOLD) || nMove == MOVE_NONE;
    if (bHeld)
    {
        m_nInput &= ~nInput;
        return;
    }
    switch (nMove)
    {
    default:
        {
            unsigned int nStyle = pCreature->GetCurrentStyle();
            int nPrevious = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->GetPreviousMove();
            int nPressed = m_cMove.m_nInput;
            CCombatAnimationElement cElement;
            BOOL bCombo = nLastMove == nPrevious && nLastMove != MOVE_ANY && nLastMove != MOVE_NONE;
            cElement.m_nAnimation = nAnimation;
            cElement.m_nMove = nMove;
            cElement.m_nStyle = pCreature->GetCurrentStyle();
            cElement.m_nStyleLevel = pCreature->GetCurrentStyleLevel();
            cElement.m_bInputBased = TRUE;
            cElement.m_nInput = nPressed;
            cElement.m_bCombo = bCombo;
            if (pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE))
            {
                if (nPressed == pCreature->m_nLastInput)
                {
                    pCreature->m_nRepeatedMoves++;
                }
                else
                {
                    pCreature->m_nRepeatedMoves = 0;
                }
                pCreature->m_nLastInput = nPressed;
                pCreature->m_nLastAnimation = cElement.m_nAnimation;
                pCreature->m_nLastStyle = cElement.m_nStyle;
            }
        }
        break;
    case MOVE_CHARGE:
        m_cMove.m_nPreviousMove = MOVE_ANY;
        pCreature->StartCharging();
        break;
    case MOVE_BLOCK:
        m_cMove.m_nPreviousMove = MOVE_ANY;
        ActivateBlocking(nAnimation, pCreature);
        if (GetCombat()->m_bSignalBlockBroken && GetCombat()->m_nMonitoredButton != MONITORED_NONE)
        {
            if (GetCombat()->m_nMonitoredButton == COMBAT_BUTTON_BLOCK)
            {
                FireMonitoredButtonEvent(COMBAT_EVENT_BLOCK);
            }
            else
            {
                FireMonitoredButtonEvent(COMBAT_EVENT_WRONG_BUTTON);
            }
        }
        pCreature->m_nRepeatedMoves = 0;
        break;
    }
}

// Dead code: not in the PC executable
void CCombatStyles::ChargeChi(int nAnimation, CCreature* pCreature)
{
    pCreature->StartCharging();
}

// Dead code: not in the PC executable
int CCombatStyles::DoComboMoveLookup(unsigned long nInput, int nPreviousMove, int nCharge, BOOL bPayCosts, int* pnAnimation, CPlayerCreature* pCreature)
{
    unsigned int nStyle = pCreature->GetCurrentStyle();
    pCreature->GetCurrentStyleLevel();
    CStyleStorage* pStorage = m_cStyleTree.GetStyleStorage(nStyle);
    if (pStorage == NULL)
    {
        return MOVE_NONE;
    }
    for (int nMove = pStorage->GetNumMoves() - 1; nMove >= 0; nMove--)
    {
        unsigned long nMoveInput = pStorage->GetMove(nMove)->m_nInput;
        unsigned long nPrereqChoices = pStorage->GetMove(nMove)->m_nPrereqChoices;
        unsigned long nMovesLearned = pCreature->GetCurrentStyleDescriptor()->m_cAdvanceInfo.m_nMovesLearned;
        int nPrevious = pStorage->GetMove(nMove)->GetPreviousMove();
        if ((nInput & nMoveInput) == nMoveInput && nPrevious == nPreviousMove &&
            (nPrereqChoices == 0 || (nMovesLearned & nPrereqChoices) == nPrereqChoices))
        {
            *pnAnimation = pStorage->GetMove(nMove)->m_nAnimation;
            if (pStorage->m_bUseDefault)
            {
                *pnAnimation += m_cStyleTree.GetSharedAnimStorage()->GetNumMoves();
            }
            if (bPayCosts != TRUE)
            {
                return nMove;
            }

            CGameEffect* pHealthEffect = NULL;
            CGameEffect* pChiEffect = NULL;
            CGameEffect* pDrunkEffect = NULL;
            int nChiCost = pStorage->GetMove(nMove)->m_nChiCost;
            int nHealthCost = pStorage->GetMove(nMove)->m_nHealthCost;
            int nDrunkCost = pStorage->GetMove(nMove)->m_nDrunkCost;
            if (nHealthCost > 0 && (int)g_pAppBase->GetCampaign()->GetPlayerCreature()->m_fHealth < nHealthCost)
            {
                continue;
            }
            if (nHealthCost != 0)
            {
                pHealthEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYHEALTH, 0);
                pHealthEffect->SetSubType(CGameEffect::SUBTYPE_EXTRAORDINARY);
                pHealthEffect->SetInteger(0, -nHealthCost);
            }
            if (nChiCost > 0 && (int)g_pAppBase->GetCampaign()->GetPlayerCreature()->m_fChi < nChiCost)
            {
                delete pHealthEffect;
                continue;
            }
            if (nChiCost != 0)
            {
                pChiEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYCHI, 0);
                pChiEffect->SetSubType(CGameEffect::SUBTYPE_EXTRAORDINARY);
                pChiEffect->SetInteger(0, -nChiCost);
            }
            if (nDrunkCost > 0 && (int)g_pAppBase->GetCampaign()->GetPlayerCreature()->m_fChi < nDrunkCost)
            {
                delete pChiEffect;
                delete pHealthEffect;
                continue;
            }
            if (nChiCost != 0)
            {
                pDrunkEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYDRUNK, 0);
                pDrunkEffect->SetSubType(CGameEffect::SUBTYPE_EXTRAORDINARY);
                pDrunkEffect->SetInteger(0, -nDrunkCost);
            }
            if (pChiEffect != NULL)
            {
                g_pAppBase->GetCampaign()->GetPlayerCreature()->ApplyEffect(pChiEffect, FALSE, FALSE);
            }
            if (pHealthEffect != NULL)
            {
                g_pAppBase->GetCampaign()->GetPlayerCreature()->ApplyEffect(pHealthEffect, FALSE, FALSE);
            }
            if (pDrunkEffect != NULL)
            {
                g_pAppBase->GetCampaign()->GetPlayerCreature()->ApplyEffect(pDrunkEffect, FALSE, FALSE);
            }
            return nMove;
        }
    }
    return MOVE_NONE;
}

// PC 0x0044BF40
int CCombatStyles::DoMoveReleaseResolution(CSimpleMoveStorage* pMove, CPlayerCreature* pCreature)
{
    int nAnimation = 0;
    unsigned long nInput = pMove->m_nInput;
    if (nInput != 0)
    {
        int nMove;
        int nPreviousMove = pMove->m_nPreviousMove;
        if (pCreature->GetStatus(STATUS_BLOCKING) && (pMove->m_nInput & MOVE_INPUT_BLOCK))
        {
            nAnimation = pCreature->m_nBlockAnimation;
            nMove = MOVE_BLOCK;
        }
        else if ((pMove->m_nInput & MOVE_INPUT_ALL) == MOVE_INPUT_BLOCK)
        {
            nAnimation = pCreature->m_nBlockAnimation;
            nMove = MOVE_BLOCK;
        }
        else if ((pMove->m_nInput & MOVE_INPUT_ALL) == MOVE_INPUT_CHARGE)
        {
            nMove = MOVE_CHARGE;
        }
        else
        {
            nMove = DoMoveLookup(nInput, nPreviousMove, pMove->m_nCharge, TRUE, &nAnimation, pCreature);
        }

        if (nMove == MOVE_BLOCK)
        {
            DeactivateBlocking(nAnimation, pCreature, FALSE);
            if (m_pCombat->m_bSignalBlockBroken && m_pCombat->m_nMonitoredButton != MONITORED_NONE)
            {
                if (m_pCombat->m_nMonitoredButton == COMBAT_BUTTON_BLOCK)
                {
                    FireMonitoredButtonEvent(COMBAT_EVENT_BLOCK_RELEASED);
                }
                else
                {
                    FireMonitoredButtonEvent(COMBAT_EVENT_WRONG_BUTTON);
                }
            }
        }
        else if (nMove == MOVE_CHARGE)
        {
            pCreature->StopCharging();
        }
        return nMove;
    }
    return MOVE_ANY;
}

// Dead code: not in the PC executable
void CCombatStyles::StopChargingChi(int nAnimation, CCreature* pCreature)
{
    pCreature->StopCharging();
}

// PC 0x0044C420
int CCombatStyles::DoMoveResolution(CSimpleMoveStorage* pMove, int* pnAnimation, CPlayerCreature* pCreature, BOOL bRelease)
{
    unsigned long nInput = pMove->m_nInput;
    if (nInput != 0)
    {
        int nPreviousMove = pMove->m_nPreviousMove;
        int nMove;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pCombatAnimation->IsAnimationPlaying() == TRUE)
        {
            nMove = DoMoveLookup(nInput, nPreviousMove, pMove->m_nCharge, FALSE, pnAnimation, pCreature);
            if (nMove == MOVE_NONE)
            {
                return MOVE_NONE;
            }
        }
        else
        {
            nMove = DoMoveLookup(nInput, nPreviousMove, pMove->m_nCharge, FALSE, pnAnimation, pCreature);
        }
        if (nMove != MOVE_NONE)
        {
            pMove->m_nPreviousMove = nMove;
            CheckMonitoredCombo(nMove);
            return nMove;
        }
    }
    return MOVE_NONE;
}

// PC 0x0044AE80
int CCombatStyles::DoMoveLookup(unsigned long nInput, int nPreviousMove, int nCharge, BOOL bRelease, int* pnAnimation, CPlayerCreature* pCreature)
{
    unsigned int nStyle = pCreature->GetCurrentStyle();
    pCreature->GetCurrentStyleLevel();
    if (m_cStyleTree.GetStyleStorage(nStyle) == NULL)
    {
        return MOVE_NONE;
    }
    unsigned long nMovesLearned = 0;
    for (int nMove = m_cStyleTree.GetStyleStorage(nStyle)->GetNumMoves() - 1; nMove >= 0; nMove--)
    {
        unsigned int nMoveInput = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nInput;
        int nPrevious = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->GetPreviousMove();
        unsigned long nPrereqChoices = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nPrereqChoices;
        CStyleAdvanceInfo* pAdvanceInfo = &pCreature->GetCurrentStyleDescriptor()->m_cAdvanceInfo;
        nMovesLearned = pAdvanceInfo->m_nMovesLearned;
        if (nPrevious != nPreviousMove && nPrevious != MOVE_ANY && nPrevious != MOVE_NONE)
        {
            continue;
        }
        BOOL bValid = (nInput & nMoveInput) == nMoveInput &&
                      (nPrereqChoices == 0 || (nMovesLearned & nPrereqChoices) == nPrereqChoices);
        if (bValid)
        {
            *pnAnimation = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nAnimation;
            if (m_cStyleTree.GetStyleStorage(nStyle)->m_bUseDefault)
            {
                *pnAnimation += m_cStyleTree.GetSharedAnimStorage()->GetNumMoves();
            }
            int nChiCost;
            int nHealthCost;
            int nDrunkCost;
            int nChiQuantaCost;
            if (!bRelease)
            {
                nChiCost = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nChiCost;
                nHealthCost = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nHealthCost;
                nDrunkCost = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nDrunkCost;

                nChiQuantaCost = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nChiQuantaCost;
            }
            else
            {
                nChiCost = 0;
                nHealthCost = 0;
                nDrunkCost = 0;
                nChiQuantaCost = 0;
            }
            if (*pnAnimation >= 0)
            {
                BOOL bFailed = (nHealthCost > 0 && (int)pCreature->m_fHealth < nHealthCost) || (nChiCost > 0 && (int)pCreature->m_fChi <= 0) || (nDrunkCost > 0 && (int)pCreature->m_fDrunk < nDrunkCost);
                if (bFailed)
                {
                    if (nChiCost > 0 && (int)pCreature->m_fChi <= 0)
                    {
                        if (!CCrustEffect::IsEffectActive(pCreature->m_oidSelf, CRUSTEFFECT_NO_CHI, TRUE))
                        {
                            CCrustEffect::Create(CRUSTEFFECT_NO_CHI, pCreature->m_oidSelf, (EffectLodability)1, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                        }
                    }
                }
                else if (pCreature->m_nChiMode == CHI_MODE_STRIKE)
                {
                    if (!pCreature->GetStatus(STATUS_CHI_MODE) &&
                        nChiQuantaCost * m_cStyleTree.GetStyleGroup(nStyle)->m_nChargeQuanta > 0)
                    {
                        bFailed = TRUE;
                    }
                }
                else if ((int)pCreature->m_fChiCharge < nChiQuantaCost * m_cStyleTree.GetStyleGroup(nStyle)->m_nChargeQuanta)
                {
                    bFailed = TRUE;
                }
                if (!bFailed)
                {
                    return nMove;
                }
            }
        }
    }
    return MOVE_NONE;
}

// Dead code: not in the PC executable
BOOL CCombatStyles::DoPreBoundMove()
{
    return FALSE;
}

// PC 0x0044B3B0
int CCombatStyles::ExecuteMoveByLineNumber(int nLineNumber, CCreature* pCreature)
{
    unsigned int nStyle = pCreature->GetCurrentStyle();
    unsigned char nStyleLevel = pCreature->GetCurrentStyleLevel();
    int anMoves[MOVE_MAX_CHAIN];
    int nNumMoves = 0;

    anMoves[0] = nLineNumber;
    int nAnimation = -1;
    if (m_cStyleTree.GetStyleStorage(nStyle) == NULL || m_cStyleTree.GetStyleStorage(nStyle)->GetNumMoves() > m_nMaxMoves || m_cStyleTree.GetStyleStorage(nStyle)->GetNumMoves() < 0)
    {
        return 0;
    }

    int nMove = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nLineNumber)->GetPreviousMove();
    BOOL bCombo = FALSE;
    while (nMove != MOVE_ANY && nMove != MOVE_NONE)
    {
        nNumMoves++;
        if (nNumMoves >= MOVE_MAX_CHAIN)
        {
            break;
        }
        anMoves[nNumMoves] = nMove;
        nMove = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->GetPreviousMove();
        bCombo = TRUE;
    }

    CCombatAnimationElement cElement;
    for (; nNumMoves >= 0; nNumMoves--)
    {
        nAnimation = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(anMoves[nNumMoves])->m_nAnimation;
        if (m_cStyleTree.GetStyleStorage(nStyle)->m_bUseDefault)
        {
            nAnimation += m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves;
        }
        cElement.m_nAnimation = nAnimation;
        cElement.m_nMove = anMoves[nNumMoves];
        cElement.m_nStyle = nStyle;
        cElement.m_nStyleLevel = nStyleLevel;
        cElement.m_nInput = 0;
        cElement.m_bCombo = bCombo;
        pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE);
    }
    return nAnimation;
}

// PC 0x0044C4A0
int CCombatStyles::ExecuteCutSceneMoveByLineNumber(int nLineNumber, CCreature* pPerformer, CCreature* pTarget, BOOL bInterruptible)
{
    int nCutsceneMove = pPerformer->m_nCutsceneMove;
    CCutsceneStyleMove* pCutsceneMove = g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(nCutsceneMove);
    if (pCutsceneMove == NULL)
    {
        return FALSE;
    }

    unsigned int nStyle = pPerformer->GetCurrentStyle();
    unsigned char nStyleLevel = pPerformer->GetCurrentStyleLevel();
    int nStyleData = 0;
    C2DA* pStyleList = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST);
    pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_STYLEDATA, &nStyleData);
    C2DA* pStyles = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLES);
    BOOL bUseExcel = FALSE;
    pStyles->GetINTEntry(nStyleData, "UseExcel", &bUseExcel);
    C2DA* pMoves = new C2DA();
    BOOL bLoad2DA = TRUE;
    if (g_pRules->Get2DArrays()->GetUseExcel() && bUseExcel)
    {
        CExoString sWorkbook;
        CExoString sSheet;
        pStyles->GetCExoStringEntry(nStyleData, "Workbook", &sWorkbook);
        bLoad2DA = !pMoves->Load2DArray(sWorkbook, "CutSceneMoves");
    }
    if (bLoad2DA)
    {
        CExoString s2DA;
        pStyles->GetCExoStringEntry(nStyleData, "CutSceneMove2DA", &s2DA);
        pMoves->SetResRef(s2DA, FALSE);
        pMoves->Load2DArray();
    }

    int nAnimation = -1;
    int nNextMove;
    if (pMoves->GetNumRows() > m_nMaxMoves || pMoves->GetNumRows() < 0)
    {
        g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->RemoveCutsceneMove(nCutsceneMove, TRUE, TRUE);
        return FALSE;
    }
    if (pTarget == NULL || pTarget->GetIsStunnedOrKnockedDown())
    {
        pPerformer->SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
    }
    else
    {
        if (pPerformer->GetMainCombatTarget() != pTarget->GetId())
        {
            pPerformer->SetMainCombatTarget(pTarget->GetId(), TRUE);
        }
        pPerformer->ReorientToCombatTarget(pTarget, TRUE, TRUE);
        if (!pCutsceneMove->m_bInterrupts)
        {
            pTarget->SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
        }
    }

    BOOL bInRange = TRUE;
    if (bInterruptible && pTarget)
    {
        float fDistance = fastmag(pPerformer->m_cPositional.m_vPosition - pTarget->m_cPositional.m_vPosition);
        pMoves->GetINTEntry(nLineNumber, CUTSCENEMOVES_COLUMN_ANIMATION, &nAnimation);
        if (m_cStyleTree.GetStyleStorage(nStyle)->m_bUseDefault)
        {
            nAnimation += m_cStyleTree.GetSharedAnimStorage()->GetNumMoves();
        }
        pPerformer->GetCombatAI()->SetCreatureVariables(pPerformer->GetId(), pTarget->GetId(), TRUE);
        float fMaxRange = pPerformer->GetCombatAI()->GetMoveMaxRange(nAnimation, nStyle);
        if (fDistance > fMaxRange)
        {
            float fMoveDistance = fDistance - fMaxRange;
            if (fMoveDistance >= 0.1f)
            {
                int nSpeed = MOVESPEED_WALK;
                if (fMoveDistance > 1.0f)
                {
                    pPerformer->SetStatus(STATUS_NO_COMBAT_WALK, TRUE, -1, 2.0f);
                    nSpeed = MOVESPEED_RUN;
                }
                pPerformer->GetCombatAI()->m_nCombatSpeed = nSpeed;
                pPerformer->m_bCombatAITargetted = TRUE;
                pPerformer->GetCombatAI()->MoveCloser(fMoveDistance);
                pCutsceneMove->m_bWaiting = TRUE;
                pCutsceneMove->m_bInterruptible = FALSE;
            }
            bInRange = FALSE;
        }
    }

    if (bInRange)
    {
        int anMoves[MOVE_MAX_CHAIN];
        int nNumMoves = 0;
        anMoves[0] = nLineNumber;
        pMoves->GetINTEntry(nLineNumber, CUTSCENEMOVES_COLUMN_NEXTMOVE, &nNextMove);
        while (nNextMove != MOVE_ANY && nNextMove != -1)
        {
            nNumMoves++;
            if (nNumMoves >= MOVE_MAX_CHAIN)
            {
                break;
            }
            anMoves[nNumMoves] = nNextMove;
            pMoves->GetINTEntry(nNextMove, CUTSCENEMOVES_COLUMN_NEXTMOVE, &nNextMove);
        }

        BOOL bCombo = FALSE;
        if (nNumMoves > 0)
        {
            bCombo = TRUE;
        }
        CCombatAnimationElement cElement;
        for (; nNumMoves >= 0; nNumMoves--)
        {
            pMoves->GetINTEntry(anMoves[nNumMoves], CUTSCENEMOVES_COLUMN_ANIMATION, &nAnimation);
            if (m_cStyleTree.GetStyleStorage(nStyle)->m_bUseDefault)
            {
                nAnimation += m_cStyleTree.GetSharedAnimStorage()->GetNumMoves();
            }
            cElement.m_nAnimation = nAnimation;
            cElement.m_nStyle = nStyle;
            cElement.m_nStyleLevel = nStyleLevel;
            cElement.m_nInput = 0;
            cElement.m_bCombo = bCombo;
            if (!pPerformer->GetCombatAnimation()->QueueCombatAnimation(cElement, TRUE))
            {
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->RemoveCutsceneMove(nCutsceneMove, TRUE, TRUE);
                break;
            }
            if (nNumMoves == 0)
            {
                pCutsceneMove->m_nLastAnimation = GetLastMoveAnimation(nAnimation, pPerformer);
            }
        }
    }
    delete pMoves;
    return nAnimation;
}

// PC 0x0044C050
int CCombatStyles::GetLastMoveAnimation(int nAnimation, CCreature* pCreature)
{
    int nLast = nAnimation;
    unsigned int nStyle = pCreature->GetCurrentStyle();
    int nContinue = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nLast, nStyle);
    while (nContinue != -1)
    {
        if (m_cStyleTree.GetStyleStorage(nStyle)->m_bUseDefault)
        {
            nContinue += m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves;
        }
        nLast = nContinue;
        nContinue = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nContinue, nStyle);
    }
    return nLast;
}

// PC 0x0044B5E0
void CCombatStyles::UpdateCombo(int nButton)
{
    switch (nButton)
    {
    case COMBAT_BUTTON_LIGHT_RELEASE:
        m_nInput &= ~MOVE_INPUT_LIGHT;
        break;
    case COMBAT_BUTTON_LIGHT:
        m_nInput &= ~MOVE_INPUT_BLOCK;
        break;
    case COMBAT_BUTTON_HEAVY_RELEASE:
        m_nInput &= ~MOVE_INPUT_HEAVY;
        break;
    case COMBAT_BUTTON_CHARGE:
        m_nInput &= ~MOVE_INPUT_CHARGE;
        break;
    case COMBAT_BUTTON_RIGHT_TRIGGER:
        m_nInput &= 0x11001111;
        break;
    case COMBAT_BUTTON_LEFT_TRIGGER:
        m_nInput &= 0x00111111;
        break;
    }
}

// Dead code: not in the PC executable
void CCombatStyles::PrintLastFiveMoves()
{
}

// PC 0x0044B660
void CCombatStyles::ActivateBlocking(int nAnimation, CCreature* pCreature)
{
    if (!m_bActivatingBlock)
    {
        m_bActivatingBlock = TRUE;

        CCombatAnimationElement cElement;
        EXOASSERTMSG(pCreature != NULL, "Activate Blocking on a NULL creature");
        if (!pCreature->GetStatus(STATUS_EVASION) && !pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) && !pCreature->GetStatus(STATUS_CUTSCENE_HOLD))
        {
            if (pCreature->GetCombatAnimation()->IsDelayed())
            {
                pCreature->GetCombatAnimation()->CountDownDelay(TRUE);
            }
            cElement.m_nAnimation = nAnimation;
            cElement.m_nMove = 0;
            cElement.m_nStyle = pCreature->GetCurrentStyle();
            cElement.m_nStyleLevel = pCreature->GetCurrentStyleLevel();
            cElement.m_nInput = 0;
            cElement.m_bInputBased = TRUE;
            cElement.m_bCombo = TRUE;
            cElement.m_nType = COMBAT_ANIM_TYPE_BLOCK;
            cElement.m_fBlendTime = BLOCK_BLEND_TIME;
            pCreature->GetCombatAnimation()->PlayBlockingAnimation(cElement);
        }
        m_bActivatingBlock = FALSE;
    }
}

// PC 0x0044B790
void CCombatStyles::DeactivateBlocking(int nAnimation, CCreature* pCreature, BOOL bInstant)
{
    if (pCreature->GetCombatAnimation()->GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK) != -1)
    {
        pCreature->GetCombatAnimation()->ResetAndRemoveAllOfType(COMBAT_ANIM_TYPE_BLOCK);
        pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
    }
    pCreature->EndBlockEffects(TRUE);
}

// PC 0x0044C0D0
void CCombatStyles::CheckMonitoredCombo(int nMove)
{
    int nMonitored = m_pCombat->m_nMonitoredButton;
    int nCombo = 0;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!m_pCombat->m_bSignalBlockBroken || nMonitored == MONITORED_NONE)
    {
        return;
    }

    unsigned int nStyle = pPlayer->GetCurrentStyle();
    pPlayer->GetCurrentStyleLevel();
    int nInput = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nInput;
    switch (nMonitored)
    {
    case COMBAT_BUTTON_AREA:
        if ((nInput & MOVE_INPUT_AREA) == MOVE_INPUT_AREA)
        {
            FireMonitoredButtonEvent(COMBAT_EVENT_AREA);
            return;
        }
        break;
    case COMBAT_BUTTON_POWER:
        if (nInput & MOVE_INPUT_HEAVY)
        {
            FireMonitoredButtonEvent(COMBAT_EVENT_POWER);
            return;
        }
        break;
    }

    int nPrevious = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->GetPreviousMove();
    while (nPrevious != MOVE_ANY)
    {
        nCombo++;
        nPrevious = m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nPrevious)->GetPreviousMove();
    }
    switch (nCombo)
    {
    case 0:
        if (nMonitored == COMBAT_BUTTON_LIGHT)
        {
            if (nInput & MOVE_INPUT_LIGHT)
            {
                FireMonitoredButtonEvent(COMBAT_EVENT_LIGHT);
                return;
            }
        }
        else if (nMonitored == COMBAT_BUTTON_HEAVY && (nInput & MOVE_INPUT_HEAVY))
        {
            FireMonitoredButtonEvent(COMBAT_EVENT_HEAVY);
            return;
        }
        break;
    case 1:
        if (nMonitored == MONITORED_LIGHT_COMBO2)
        {
            if (nInput & MOVE_INPUT_LIGHT)
            {
                FireMonitoredButtonEvent(COMBAT_EVENT_LIGHT_COMBO2);
                return;
            }
        }
        else if (nMonitored == MONITORED_HEAVY_COMBO2 && (nInput & MOVE_INPUT_HEAVY))
        {
            FireMonitoredButtonEvent(COMBAT_EVENT_HEAVY_COMBO2);
            return;
        }
        break;
    case 2:
        if (nMonitored == MONITORED_LIGHT_COMBO3)
        {
            if (nInput & MOVE_INPUT_LIGHT)
            {
                FireMonitoredButtonEvent(COMBAT_EVENT_LIGHT_COMBO3);
                return;
            }
        }
        else if (nMonitored == MONITORED_HEAVY_COMBO3 && (nInput & MOVE_INPUT_HEAVY))
        {
            FireMonitoredButtonEvent(COMBAT_EVENT_HEAVY_COMBO3);
            return;
        }
        break;
    case 3:
        if (nMonitored == MONITORED_LIGHT_COMBO4)
        {
            if (nInput & MOVE_INPUT_LIGHT)
            {
                FireMonitoredButtonEvent(COMBAT_EVENT_LIGHT_COMBO4);
                return;
            }
        }
        else if (nMonitored == MONITORED_HEAVY_COMBO4 && (nInput & MOVE_INPUT_HEAVY))
        {
            FireMonitoredButtonEvent(COMBAT_EVENT_HEAVY_COMBO4);
            return;
        }
        break;
    }
    FireMonitoredButtonEvent(COMBAT_EVENT_WRONG_BUTTON);
}

// PC 0x0044B7E0
void CCombatStyles::FireMonitoredButtonEvent(int nEvent)
{
    CScriptEvent* pScriptEvent = new CScriptEvent();
    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_COMBAT;
    pScriptEvent->SetInteger(0, nEvent);
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId(), g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
}

// PC 0x0044B8C0
int CCombatStyles::GetContinuingAnimation(int nAnimation, unsigned long nStyle)
{
    if (m_cStyleTree.GetStyleStorage(nStyle) == NULL)
    {
        return -1;
    }

    int nContinue = m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nContinueAnim;
    if (nContinue < 0)
    {
        nContinue = -1;
    }
    if (nAnimation > m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves)
    {
        if (nContinue > m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->m_nNumMoves)
        {
            return -1;
        }
    }
    else
    {
        if (nContinue > m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves)
        {
            return -1;
        }
    }
    return nContinue;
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

// Dead code: not in the PC executable
char* PlayMoveByLineNumber(char* sArguments)
{
    int nLineNumber = 9999;
    if (sscanf(sArguments, "%d", &nLineNumber) <= 0)
    {
        EXOWARNING(FALSE, "PlayMoveByLineNumber() : Failed to parse in parameter.\n");
    }
    CCombat* pCombat = g_pAppBase->GetCombat();
    CCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    pCombat->GetCombatStyles()->ExecuteMoveByLineNumber(nLineNumber, pPlayer);
    return "Success";
}

char* ReinitializeStyles(char* sArguments)
{
    CCombat* pCombat = g_pAppBase->GetCombat();
    CExoString sTable("simplestyle");
    g_pExoResMan->UpdateResourceDirectory("Override4:");
    CStyleTreeStorage* pStyleTree = pCombat->GetCombatStyles()->GetStyleTree();
    CResRef cTable(sTable);
    pStyleTree->Clean();
    pStyleTree->Load();
    return "Success";
}

extern const int combatinputstyle = 0x2F;
extern const int combatinputstylemaxmoves = 3;

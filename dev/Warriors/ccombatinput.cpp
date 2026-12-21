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
#include "cscriptevent.h"
#include "ctutorial.h"
#include "worldtimer.h"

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

// The bits of the moves the buttons ask for
#define MOVE_INPUT_SPECIAL              0x1
#define MOVE_INPUT_ATTACK               0x10
#define MOVE_INPUT_START                0x100

// The free evasion takes no attack
#define STYLE_FREE_EVASION              76
#define ANIMATION_EVADE_FIRST           194
#define ANIMATION_EVADE_SECOND          195
#define ANIMATION_EVADE_THIRD           196


#define STRREF_TUTORIAL_BUTTON_Y        107590
#define Y_POUNDING_TIME                 5000000
#define Y_POUNDING_COUNT                3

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
void CCombatInput::SetButtonActiveState(int nButton, int bActive)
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

// PC 0x00448B30
void CCombatInput::SoftReset()
{
    m_nReserved4 = 0;
    m_nButtons = 0;
    for (int i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
    {
        m_aPressEvents[i].m_nEvent = COMBATINPUT_NO_EVENT;
        m_aPressEvents[i].m_nButton = COMBATINPUT_NO_EVENT;
        m_aReleaseEvents[i].m_nEvent = COMBATINPUT_NO_EVENT;
        m_aReleaseEvents[i].m_nButton = COMBATINPUT_NO_EVENT;
    }
    if (m_bReleasePending)
    {
        m_pCombat->m_pCombatStyles->ReleaseMove(COMBAT_BUTTON_BLOCK, NULL);
        m_bReleasePending = FALSE;
    }
    m_nReserved24 = 1;
}

// PC 0x00448BD0
void CCombatInput::FlushInput()
{
    unsigned int nMoves = 0;
    int bPaused = g_pAppBase->m_bCombatPaused;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nAnimation = pPlayer->GetCurrentAnimation();
    bool bEvading = pPlayer->GetCurrentStyle() == STYLE_FREE_EVASION && (nAnimation == ANIMATION_EVADE_FIRST || nAnimation == ANIMATION_EVADE_SECOND || nAnimation == ANIMATION_EVADE_THIRD);
    while (HasPendingEvents())
    {
        int i;
        if (bPaused)
        {
            for (i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
            {
                m_aPressEvents[i].Clear();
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
                if (cEvent.m_nEvent == COMBATINPUT_PRESS || (m_nReserved24 && cEvent.m_nEvent == COMBATINPUT_HOLD))
                {
                    m_nReserved24 = 0;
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
                cEvent.m_nEvent = COMBATINPUT_NO_EVENT;
                cEvent.m_nButton = COMBATINPUT_NO_EVENT;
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
            m_aReleaseEvents[i].m_nEvent = COMBATINPUT_NO_EVENT;
            m_aReleaseEvents[i].m_nButton = COMBATINPUT_NO_EVENT;
        }
        if (nMoves)
        {
            m_pCombat->m_pCombatStyles->ReleaseMove(nMoves, NULL);
        }
        m_nReserved4 = nMoves = 0;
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

// PC 0x00448F40
void CCombatInput::Reset()
{
    m_nMoveX = 0;
    m_nMoveY = 0;
    m_nFlushDelay = 0;
    m_nReserved152 = 0;
    m_nInputDelay = 0;
    SoftReset();
    if (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature())
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetStatus(STATUS_HEALING, FALSE, 0xFFFFFFFF, 2.0f);
        g_pAppBase->GetCampaign()->GetPlayerCreature()->StopCharging();
    }
}

// PC 0x0044A8D0
void CCombatInput::Update()
{
    for (int i = 0; i < COMBATINPUT_EVENT_COUNT; i++)
    {
        if (m_aReleaseEvents[i].m_nButton != COMBATINPUT_NO_EVENT || m_aPressEvents[i].m_nButton != COMBATINPUT_NO_EVENT)
        {
            if (m_nFlushDelay > 1)
            {
                m_nFlushDelay = 0;
                FlushInput();
            }
            m_nFlushDelay++;
            break;
        }
    }
    if (m_nInputDelay)
    {
        m_nInputDelay--;
    }
    m_pCombat->m_pCombatStyles->ExecuteMovement(*(float*)&m_nMoveX, *(float*)&m_nMoveY, NULL);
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

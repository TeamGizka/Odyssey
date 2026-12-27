///////////////////////////////////////////////////////////////////////////////
//  cpanelcombatstyleselector.cpp
//
//  The panel the player picks a combat style on.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cpanelcombatstyleselector.h"
#include "cpanelstyleflash.h"
#include "cpanelstyleselectquick.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "cplayercreature.h"
#include "cgameoptions.h"
#include "crules.h"
#include "cwartlktable.h"
#include "../Aurora/aurora.h"

// How long a direction is held before the list of the styles opens.
#define STYLE_HOLD_TIME             0.5f

// The pause between two changes of style.
#define STYLE_ACTION_DELAY          0.5f

// How far the flash grows on each side of the icon.
#define STYLE_FLASH_BORDER          16

// The room between two icons of the bar.
#define STYLE_ICON_SPACING          30

int CPanelCombatStyleSelector1::m_showingCross;

// PC 0x00540C20
void CPanelCombatStyleSelector::PerformAction(unsigned char nSlot, BOOL bForce)
{
    if (nSlot < STYLEMAPPING_NUM_SLOTS)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            int nStyle = pPlayer->m_cStyleMapping.m_anStyle[nSlot];
            pPlayer->m_cStyleMapping.m_nCurrentSlot = nStyle;
            if (nStyle != -1 && !pPlayer->GetStatus(STATUS_NO_TRANSFORMATION) && !pPlayer->GetStatus(STATUS_STYLE_LOCKED))
            {
                pPlayer->StartStyleSwitch(nStyle, FALSE, TRUE);
            }
        }
    }
}

// PC 0x00540C90
void CPanelCombatStyleSelector::HandleInputEvent(int nEvent, long nParam)
{
    if (!g_pAppBase->m_nInputClass)
    {
        CGuiPanel::HandleInputEvent(nEvent, nParam);
    }
}

// PC 0x00540CB0
int CPanelCombatStyleSelector1::DirectionOfStyle(unsigned int nStyleId)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!m_showingCross)
    {
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            if (pPlayer->m_cStyleMapping.m_anStyle[nSlot] == nStyleId)
            {
                return nSlot;
            }
        }
    }
    else if (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_LEFT] == nStyleId)
    {
        return STYLE_DIRECTION_LEFT;
    }
    else if (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_RIGHT] == nStyleId)
    {
        return STYLE_DIRECTION_RIGHT;
    }
    else if (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_UP] == nStyleId)
    {
        return STYLE_DIRECTION_UP;
    }
    else
    {
        return (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_DOWN] == nStyleId) ? STYLE_DIRECTION_DOWN : STYLE_DIRECTION_NONE;
    }
    return STYLE_DIRECTION_NONE;
}

// PC 0x00540D40
BOOL CPanelCombatStyleSelector1::IsIconDisabled(int nStyleId)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nChi = pPlayer->GetRequirementForStyle(nStyleId, STAT_CHI, NULL);
    int nFocus = pPlayer->GetRequirementForStyle(nStyleId, STAT_FOCUS, NULL);
    BOOL bLowFocus = (int)pPlayer->m_cFocus.m_fStatCur < nFocus;
    BOOL bLowChi = pPlayer->GetChi() < nChi;
    return bLowChi | bLowFocus;
}

// PC 0x00540DE0
int CPanelCombatStyleSelector1::GetTopOfStyleName()
{
    int nTop = GUI_SCREEN_HEIGHT;
    if (GetVisible() && m_lblStyleName.m_bEnabled)
    {
        nTop = m_lblStyleName.m_cExtent.m_nTop;
    }
    return nTop;
}

// PC 0x00540E10
void CPanelCombatStyleSelector1::ResyncToPlayer()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        int nChi = pPlayer->GetChi();
        int nFocus = (int)pPlayer->m_cFocus.m_fStatCur;
        BOOL bChanged = FALSE;
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            if (m_aRequirements[nSlot].m_bLowChi)
            {
                if (m_aRequirements[nSlot].m_nChi <= nChi)
                {
                    m_aRequirements[nSlot].m_bLowChi = FALSE;
                    bChanged = TRUE;
                }
            }
            else if (m_aRequirements[nSlot].m_nChi > nChi)
            {
                m_aRequirements[nSlot].m_bLowChi = TRUE;
                bChanged = TRUE;
            }
            if (m_aRequirements[nSlot].m_bLowFocus)
            {
                if (m_aRequirements[nSlot].m_nFocus <= nFocus)
                {
                    m_aRequirements[nSlot].m_bLowFocus = FALSE;
                    bChanged = TRUE;
                }
            }
            else if (m_aRequirements[nSlot].m_nFocus > nFocus)
            {
                m_aRequirements[nSlot].m_bLowFocus = TRUE;
                bChanged = TRUE;
            }
        }
        if (bChanged)
        {
            SetupIcons(TRUE);
        }
    }
}

// PC 0x00540EF0
void CPanelCombatStyleSelector1::SetExploreDirection(int nDirection)
{
    if (m_showingCross)
    {
        float fRotation = 0.0f;
        switch (nDirection)
        {
            case STYLE_DIRECTION_LEFT:
                fRotation = 90.0f;
                break;
            case STYLE_DIRECTION_RIGHT:
                fRotation = 270.0f;
                break;
            case STYLE_DIRECTION_UP:
                fRotation = 0.0f;
                break;
            case STYLE_DIRECTION_DOWN:
                fRotation = 180.0f;
                break;
        }
        m_lblExploreDir.m_cBorder.m_cParams.m_fRotation = fRotation;
    }
}

// PC 0x00540F70
void CPanelCombatStyleSelector1::SetName(int nStyleId)
{
    m_lblStyleName.m_cText.m_cParams.SetText("");
    if (nStyleId == -1)
    {
        m_lblStyleName.m_cEventScheduler.AddEventFade(m_lblStyleName.m_cBorder.m_cParams.m_fHilightAlpha, 0.0f, 0.05f, 0.25f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        return;
    }
    BOOL bChanged = nStyleId != m_nCurrentStyle;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        m_nPendingName = nStyleId;
        return;
    }

    int nIndex = pPlayer->GetStyleIndexOfStyleID(nStyleId);
    if (nIndex >= 0)
    {
        CStyleDescriptor* pStyle = pPlayer->m_lStyles[nIndex];
        m_lblStyleName.m_cText.SetStrRef(pStyle->m_nNameStrRef);
    }
    CGuiExtent cExtent = m_lblStyleName.m_cExtent;
    int nBottom = cExtent.m_nHeight + cExtent.m_nTop;
    int nBorder = m_lblStyleName.m_cBorder.m_cParams.GetBorderDim() >> 1;
    cExtent.m_nHeight = m_lblStyleName.m_cText.GetIdealHeight(-1) + nBorder;
    cExtent.m_nTop = nBottom - cExtent.m_nHeight;
    m_lblStyleName.SetExtent(cExtent);
    if (bChanged)
    {
        m_lblStyleName.m_cEventScheduler.AddEventFade(m_lblStyleName.m_cBorder.m_cParams.m_fHilightAlpha, 1.0f, 0.05f, 0.15f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lblStyleName.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.25f, 5.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x00541130
void CPanelCombatStyleSelector1::DoTimer(int nParam)
{
    if (m_nDirection < 0)
    {
        return;
    }
    if (nParam == 3 || nParam == -3)
    {
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        if (pManager->GetPanel(PANEL_STYLE_SELECT_QUICK) == NULL)
        {
            m_bHeld = TRUE;
        }
    }
    else if (nParam == 2 || nParam == -2 || nParam == 1 || nParam == -1)
    {
        m_bHeld = FALSE;
        m_fHeldTime = 0.0f;
    }
    if (m_bHeld && m_fHeldTime >= STYLE_HOLD_TIME)
    {
        m_bHeld = FALSE;
        m_fHeldTime = 0.0f;
        CGuiExtent cExtent;
        if (!m_showingCross)
        {
            cExtent = m_lIcons[m_nDirection].m_cExtent;
        }
        else
        {
            if (m_nDirection == STYLE_DIRECTION_LEFT)
            {
                cExtent = m_lblLeft.m_cExtent;
            }
            else if (m_nDirection == STYLE_DIRECTION_RIGHT)
            {
                cExtent = m_lblRight.m_cExtent;
            }
            else if (m_nDirection == STYLE_DIRECTION_UP)
            {
                cExtent = m_lblUp.m_cExtent;
            }
            else if (m_nDirection == STYLE_DIRECTION_DOWN)
            {
                cExtent = m_lblDown.m_cExtent;
            }
        }
        cExtent.m_nLeft += m_cExtent.m_nLeft;
        cExtent.m_nTop += m_cExtent.m_nTop;
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_STYLE_SELECT_QUICK, 0);
            CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
            CPanelStyleSelectQuick2* pPanel = (CPanelStyleSelectQuick2*)pManager->GetPanel(PANEL_STYLE_SELECT_QUICK);
            if (pPanel != NULL)
            {
                pPanel->m_nSlot = m_nDirection;
                pPanel->SetCurrentStyleID(pPlayer->m_cStyleMapping.m_anStyle[m_nDirection]);
                pPanel->SetOriginExtent(cExtent);
            }
        }
    }
}

// PC 0x005412E0
void CPanelCombatStyleSelector1::ShowFlash(int nDirection)
{
    if (!GetVisible())
    {
        return;
    }
    CGuiLabel* pLabel = NULL;
    if (!m_showingCross)
    {
        if (nDirection != STYLE_DIRECTION_NONE)
        {
            pLabel = &m_lIcons[nDirection];
        }
    }
    else
    {
        switch (nDirection)
        {
            case STYLE_DIRECTION_LEFT:
                pLabel = &m_lblLeft;
                break;
            case STYLE_DIRECTION_RIGHT:
                pLabel = &m_lblRight;
                break;
            case STYLE_DIRECTION_UP:
                pLabel = &m_lblUp;
                break;
            case STYLE_DIRECTION_DOWN:
                pLabel = &m_lblDown;
                break;
        }
    }
    if (pLabel != NULL)
    {
        m_lblFlash.SetExtent(pLabel->m_cExtent);
        CResRef cIcon = pLabel->m_cBorder.m_cParams.m_cFillImage;
        m_lblFlash.m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
        CGuiExtent cTo = pLabel->m_cExtent;
        cTo.m_nLeft -= STYLE_FLASH_BORDER;
        cTo.m_nTop -= STYLE_FLASH_BORDER;
        cTo.m_nWidth += 2 * STYLE_FLASH_BORDER;
        cTo.m_nHeight += 2 * STYLE_FLASH_BORDER;
        m_lblFlash.m_cEventScheduler.AddEventMove(m_lblFlash.m_cExtent, cTo, 0.75f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lblFlash.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.75f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        if (g_pAppBase->GetCampaign()->GetChapter() <= 1 && g_pAppBase->GetGameOptions()->m_nReserved188 > 0)
        {
            CGuiExtent cScreen(cTo.m_nLeft + m_cExtent.m_nLeft, cTo.m_nTop + m_cExtent.m_nTop, cTo.m_nWidth, cTo.m_nHeight);
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_STYLE_FLASH, 0);
            CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
            CPanelStyleFlash* pFlash = (CPanelStyleFlash*)pManager->GetPanel(PANEL_STYLE_FLASH);
            pFlash->Flash(cIcon, cScreen);
        }
    }
}

// PC 0x005414D0
CGuiLabel* CPanelCombatStyleSelector1::GetDirectionLabel(int nDirection)
{
    if (!m_showingCross)
    {
        return &m_lIcons[nDirection];
    }
    CGuiLabel* pLabel = NULL;
    switch (nDirection)
    {
        case STYLE_DIRECTION_LEFT:
            pLabel = &m_lblLeft;
            break;
        case STYLE_DIRECTION_RIGHT:
            pLabel = &m_lblRight;
            break;
        case STYLE_DIRECTION_UP:
            pLabel = &m_lblUp;
            break;
        case STYLE_DIRECTION_DOWN:
            pLabel = &m_lblDown;
            break;
    }
    return pLabel;
}

// PC 0x00541570
void CPanelCombatStyleSelector1::ActivateDirectionCombat(int nDirection)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        return;
    }
    if (m_showingCross)
    {
        BOOL bLeft = FALSE;
        BOOL bRight = FALSE;
        BOOL bUp = FALSE;
        BOOL bDown = FALSE;
        BOOL bNone = FALSE;
        float fLeft = 0.0f;
        float fRight = 0.0f;
        float fUp = 0.0f;
        float fDown = 0.0f;
        float fNone = 0.0f;
        switch (nDirection)
        {
            case STYLE_DIRECTION_LEFT:
                bLeft = TRUE;
                fLeft = m_fControlsAlpha;
                break;
            case STYLE_DIRECTION_UP:
                bUp = TRUE;
                fUp = m_fControlsAlpha;
                break;
            case STYLE_DIRECTION_RIGHT:
                bRight = TRUE;
                fRight = m_fControlsAlpha;
                break;
            case STYLE_DIRECTION_DOWN:
                bDown = TRUE;
                fDown = m_fControlsAlpha;
                break;
            default:
                bNone = TRUE;
                fNone = m_fControlsAlpha;
                break;
        }
        m_lblCross.m_cBorder.m_cParams.m_fHilightAlpha = fNone;
        m_lblCrossLeft.m_cBorder.m_cParams.m_fHilightAlpha = fLeft;
        m_lblCrossRight.m_cBorder.m_cParams.m_fHilightAlpha = fRight;
        m_lblCrossUp.m_cBorder.m_cParams.m_fHilightAlpha = fUp;
        m_lblCrossDown.m_cBorder.m_cParams.m_fHilightAlpha = fDown;
        m_lblCross.SetEnabledFlag(bNone);
        m_lblCrossLeft.SetEnabledFlag(bLeft);
        m_lblCrossRight.SetEnabledFlag(bRight);
        m_lblCrossUp.SetEnabledFlag(bUp);
        m_lblCrossDown.SetEnabledFlag(bDown);
    }
    if (nDirection >= 0)
    {
        SetName(pPlayer->m_cStyleMapping.m_anStyle[nDirection]);
    }
}

// PC 0x005416F0
void CPanelCombatStyleSelector1::ActivateDirectionExplore(int nDirection)
{
    if (m_showingCross)
    {
        m_lblCross.m_bEnabled = TRUE;
    }
    SetExploreDirection(nDirection);
    if (nDirection >= 0)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            SetName(pPlayer->m_cStyleMapping.m_anStyle[nDirection]);
        }
    }
}

// PC 0x00541740
void CPanelCombatStyleSelector1::ShowCross(BOOL bShow)
{
    int i;
    m_showingCross = bShow;
    if (!g_pAppBase->m_cXbInput.m_pJoystick)
    {
        m_showingCross = FALSE;
    }
    if (m_showingCross)
    {
        for (i = 0; i < m_lIcons.num; i++)
        {
            CGuiLabel* pLabel = &m_lIcons[i];
            pLabel->m_bEnabled = FALSE;
        }
        for (i = 0; i < m_lHotKeys.num; i++)
        {
            CGuiLabel* pLabel = &m_lHotKeys[i];
            pLabel->m_bEnabled = FALSE;
        }
    }
    else
    {
        for (i = 0; i < m_lIcons.num; i++)
        {
            CGuiLabel* pLabel = &m_lIcons[i];
            pLabel->m_bEnabled = TRUE;
        }
        for (i = 0; i < m_lHotKeys.num; i++)
        {
            CGuiLabel* pLabel = &m_lHotKeys[i];
            pLabel->m_bEnabled = TRUE;
        }
        m_lblCross.m_bEnabled = FALSE;
        m_lblCrossLeft.m_bEnabled = FALSE;
        m_lblCrossRight.m_bEnabled = FALSE;
        m_lblCrossUp.m_bEnabled = FALSE;
        m_lblCrossDown.m_bEnabled = FALSE;
        m_lblLeft.m_bEnabled = FALSE;
        m_lblRight.m_bEnabled = FALSE;
        m_lblUp.m_bEnabled = FALSE;
        m_lblDown.m_bEnabled = FALSE;
        m_lblExploreDir.m_bEnabled = FALSE;
    }
    SetupIcons(TRUE);
}

// PC 0x00541920
void CPanelCombatStyleSelector1::Update(float fElapsed)
{
    if (m_showingCross)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL && !pPlayer->GetCombatState())
        {
            m_lblExploreDir.m_bEnabled = TRUE;
        }
        else
        {
            m_lblExploreDir.m_bEnabled = FALSE;
        }
    }
    BOOL bGamepad = g_pExoBase->GetTlkTable()->m_nDevice == CTlkTable::INPUT_DEVICE_GAMEPAD;
    if (bGamepad != m_showingCross)
    {
        ShowCross(bGamepad);
    }
    CGuiPanel::Update(fElapsed);
}

// PC 0x00541990
void CPanelCombatStyleSelector1::Draw(float fElapsed)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer == NULL || !pPlayer->GetStatus(STATUS_STYLE_LOCKED))
    {
        if (m_bSetupPending)
        {
            SetupIcons(TRUE);
            m_bSetupPending = FALSE;
        }
        if (m_nPendingName >= 0 && g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
        {
            SetName(m_nPendingName);
            m_nPendingName = -1;
        }
        if (m_bHeld)
        {
            m_fHeldTime += fElapsed;
        }
        if (m_fActionDelay > 0.0f)
        {
            m_fActionDelay -= fElapsed;
        }
        CGuiPanel::Draw(fElapsed);
    }
}

// PC 0x00541A60
void CPanelCombatStyleSelector1::ActivateDirection(int nDirection)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        return;
    }
    if (!m_showingCross)
    {
        if (nDirection >= 0)
        {
            CPlayerCreature* pStylePlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pStylePlayer != NULL)
            {
                SetName(pStylePlayer->m_cStyleMapping.m_anStyle[nDirection]);
            }
        }
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            if (nSlot == nDirection)
            {
                m_lHotKeys[nSlot].m_cText.m_cParams.SetColor(Vector(0.6f, 0.48f, 0.1f));
            }
            else
            {
                m_lHotKeys[nSlot].m_cText.m_cParams.SetColor(Vector(0.1f, 0.1f, 0.1f));
            }
        }
    }
    else if (pPlayer->GetCombatState())
    {
        ActivateDirectionCombat(nDirection);
    }
    else
    {
        ActivateDirectionExplore(nDirection);
    }
}

// PC 0x00541BA0
void CPanelCombatStyleSelector1::SetupDirection(int nDirection)
{
    CGuiLabel* pLabel = GetDirectionLabel(nDirection);
    if (pLabel == NULL)
    {
        return;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nStyle = pPlayer->m_cStyleMapping.m_anStyle[nDirection];
    int nCombatState = pPlayer->GetCombatState();
    int nCurrentStyle = pPlayer->GetCurrentStyle();
    if (nStyle != -1)
    {
        m_aRequirements[nDirection].m_nFocus = pPlayer->GetRequirementForStyle(nStyle, STAT_FOCUS, NULL);
        m_aRequirements[nDirection].m_nChi = pPlayer->GetRequirementForStyle(nStyle, STAT_CHI, NULL);
        pLabel->m_bEnabled = TRUE;
        if (!m_showingCross)
        {
            CGuiLabel* pHotKey = &m_lHotKeys[nDirection];
            pHotKey->m_bEnabled = TRUE;
        }
        int nIndex = pPlayer->GetStyleIndexOfStyleID(nStyle);
        CStyleDescriptor* pStyle = pPlayer->m_lStyles[nIndex];
        CResRef cIcon = pStyle->m_sIcon;
        if (IsIconDisabled(nStyle))
        {
            cIcon += "d";
        }
        pLabel->m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
        if (nCombatState)
        {
            if (nCurrentStyle == nStyle)
            {
                ActivateDirection(nDirection);
            }
        }
        else if (m_nDirection == nDirection)
        {
            ActivateDirection(nDirection);
        }
    }
    else
    {
        pLabel->m_bEnabled = FALSE;
        pLabel->m_cBorder.m_cParams.SetFillImage("");
        //
        if (!m_showingCross)
        {
            CGuiLabel* pHotKey = &m_lHotKeys[nDirection];
            pHotKey->m_bEnabled = FALSE;
        }
    }
}

// PC 0x00541DA0
void CPanelCombatStyleSelector1::SetAllControlsAlpha(float fAlpha)
{
    int nSlot;
    m_fControlsAlpha = fAlpha;
    if (!m_showingCross)
    {
        for (nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            float fFrom = m_lIcons[nSlot].m_cBorder.m_cParams.m_fHilightAlpha;
            m_lIcons[nSlot].m_cBorder.m_cEventScheduler.AddEventFade(fFrom, fAlpha, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
            fFrom = m_lHotKeys[nSlot].m_cBorder.m_cParams.m_fHilightAlpha;
            m_lHotKeys[nSlot].m_cBorder.m_cEventScheduler.AddEventFade(fFrom, fAlpha, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
    }
    else
    {
        m_lblCross.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblCrossLeft.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblCrossRight.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblCrossUp.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblCrossDown.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblLeft.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblRight.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblUp.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_lblDown.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    }
    m_lblStyleName.m_cEventScheduler.AddEventFade(fAlpha, fAlpha, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    int nDirection = DirectionOfStyle(m_nCurrentStyle);
    ActivateDirection(nDirection);
}

// PC 0x00541F60
void CPanelCombatStyleSelector1::HandleDirectionPress(int nDirection)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL && !pPlayer->GetCombatState())
    {
        ActivateDirection(nDirection);
    }
}

// PC 0x00541F90
void CPanelCombatStyleSelector1::OnRight(CGuiControl* pControl, long nParam)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->GetIsStunnedOrKnockedDown();
    }
    if (nParam >= 0)
    {
        ShowCross(TRUE);
        BOOL bPressed = FALSE;
        if (nParam != 2)
        {
            if (nParam == 1)
            {
                m_nDirection = STYLE_DIRECTION_RIGHT;
                HandleDirectionPress(STYLE_DIRECTION_RIGHT);
            }
            bPressed = TRUE;
        }
        DoTimer(nParam);
        if (!bPressed && g_pAppBase->GetGuiManager()->m_pPanel120 == NULL)
        {
            pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer != NULL && pPlayer->GetCombatState())
            {
                if (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_RIGHT] == -1)
                {
                    m_pManager->PlayGuiSound(GUI_SOUND_DENIED);
                }
                else
                {
                    PerformAction(STYLE_DIRECTION_RIGHT, TRUE);
                }
            }
        }
    }
}

// PC 0x00542050
void CPanelCombatStyleSelector1::OnLeftWork(CGuiControl* pControl, long nParam, BOOL bForce)
{
    ShowCross(TRUE);
    BOOL bPressed = FALSE;
    if (nParam != -2)
    {
        if (nParam == -1)
        {
            m_nDirection = STYLE_DIRECTION_LEFT;
            HandleDirectionPress(STYLE_DIRECTION_LEFT);
        }
        bPressed = TRUE;
    }
    DoTimer(nParam);
    if (!bPressed && g_pAppBase->GetGuiManager()->m_pPanel120 == NULL)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL && pPlayer->GetCombatState())
        {
            if (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_LEFT] == -1)
            {
                m_pManager->PlayGuiSound(GUI_SOUND_DENIED);
            }
            else
            {
                PerformAction(STYLE_DIRECTION_LEFT, bForce);
            }
        }
    }
}

// PC 0x00542100
void CPanelCombatStyleSelector1::OnUp(CGuiControl* pControl, long nParam)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->GetIsStunnedOrKnockedDown();
    }
    if (nParam >= 0)
    {
        ShowCross(TRUE);
        BOOL bPressed = FALSE;
        if (nParam != 2)
        {
            if (nParam == 1)
            {
                m_nDirection = STYLE_DIRECTION_UP;
                HandleDirectionPress(STYLE_DIRECTION_UP);
            }
            bPressed = TRUE;
        }
        DoTimer(nParam);
        if (!bPressed && g_pAppBase->GetGuiManager()->m_pPanel120 == NULL)
        {
            pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer != NULL && pPlayer->GetCombatState())
            {
                if (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_UP] == -1)
                {
                    m_pManager->PlayGuiSound(GUI_SOUND_DENIED);
                }
                else
                {
                    PerformAction(STYLE_DIRECTION_UP, TRUE);
                }
            }
        }
    }
}

// PC 0x005421D0
void CPanelCombatStyleSelector1::OnDown(CGuiControl* pControl, long nParam)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->GetIsStunnedOrKnockedDown();
    }
    if (nParam <= 0)
    {
        ShowCross(TRUE);
        BOOL bPressed = FALSE;
        if (nParam != -2)
        {
            if (nParam == -1)
            {
                m_nDirection = STYLE_DIRECTION_DOWN;
                HandleDirectionPress(STYLE_DIRECTION_DOWN);
            }
            bPressed = TRUE;
        }
        DoTimer(nParam);
        if (!bPressed && g_pAppBase->GetGuiManager()->m_pPanel120 == NULL)
        {
            pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer != NULL && pPlayer->GetCombatState())
            {
                if (pPlayer->m_cStyleMapping.m_anStyle[STYLE_DIRECTION_DOWN] == -1)
                {
                    m_pManager->PlayGuiSound(GUI_SOUND_DENIED);
                }
                else
                {
                    PerformAction(STYLE_DIRECTION_DOWN, TRUE);
                }
            }
        }
    }
}

// PC 0x005422A0
void CPanelCombatStyleSelector1::OnStyleKey(CGuiControl* pControl, long nParam)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->GetIsStunnedOrKnockedDown();
    }
    if (nParam >= 0)
    {
        ShowCross(FALSE);
        BOOL bPressed = FALSE;
        if (nParam != 2)
        {
            if (nParam == 1)
            {
                m_nDirection = (int)pControl;
                HandleDirectionPress((int)pControl);
            }
            bPressed = TRUE;
        }
        DoTimer(nParam);
        if (!bPressed && g_pAppBase->GetGuiManager()->m_pPanel120 == NULL)
        {
            pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer != NULL && pPlayer->GetCombatState())
            {
                if (pPlayer->m_cStyleMapping.m_anStyle[m_nDirection] == -1)
                {
                    m_pManager->PlayGuiSound(GUI_SOUND_DENIED);
                }
                else
                {
                    PerformAction((unsigned char)m_nDirection, TRUE);
                }
            }
        }
    }
}

// PC 0x00542380
void CPanelCombatStyleSelector1::SetupIcons(BOOL bForce)
{
    if (!GetVisible())
    {
        m_bSetupPending = TRUE;
        return;
    }
    CResRef cIcon;
    if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        ActivateDirection(STYLE_DIRECTION_NONE);
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            SetupDirection(nSlot);
        }
        SetupDirection(STYLE_DIRECTION_LEFT);
        SetupDirection(STYLE_DIRECTION_RIGHT);
        SetupDirection(STYLE_DIRECTION_UP);
        SetupDirection(STYLE_DIRECTION_DOWN);
    }
    AurMakeCurrent();
    m_bIconsChanged = TRUE;
}

// PC 0x00542440
void CPanelCombatStyleSelector1::PerformAction(unsigned char nSlot, BOOL bForce)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        if (pPlayer->GetStatus(STATUS_NO_TRANSFORMATION))
        {
            return;
        }
        if (!pPlayer->GetCombatState())
        {
            ActivateDirection(nSlot);
            return;
        }
    }
    if (m_fActionDelay <= 0.0f)
    {
        m_fActionDelay = STYLE_ACTION_DELAY;
        int nStyle = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cStyleMapping.m_anStyle[nSlot];
        if (pPlayer->CanAffordStyleSwitch(nStyle, TRUE) && !pPlayer->GetStatus(STATUS_TRANSFORMATION_DONE))
        {
            if (pPlayer->GetCombatState())
            {
                CPanelCombatStyleSelector::PerformAction(nSlot, FALSE);
            }
            if (nStyle == m_nCurrentStyle)
            {
                m_bIconsChanged = TRUE;
            }
            SetToStyleId(nStyle, TRUE);
        }
    }
}

// PC 0x00542520
void CPanelCombatStyleSelector1::SetToImprovWeaponMode(BOOL bImprovWeapon)
{
    if (bImprovWeapon)
    {
        SetAllControlsAlpha(0.5f);
        m_lblStyleName.m_cEventScheduler.AddEventFade(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    else
    {
        SetAllControlsAlpha(1.0f);
    }
}

// PC 0x00542570
void CPanelCombatStyleSelector1::OnLeft(CGuiControl* pControl, long nParam)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->GetIsStunnedOrKnockedDown();
    }
    if (nParam <= 0)
    {
        OnLeftWork(pControl, nParam, TRUE);
    }
}

// PC 0x005425C0
CPanelCombatStyleSelector1::CPanelCombatStyleSelector1(CManagerWarriors* pManager)
    : CPanelCombatStyleSelector(pManager), m_bSetupPending(FALSE), m_nPendingName(-1), m_fHeldTime(0.0f),
      m_fActionDelay(0.0f), m_bHeld(FALSE), m_nDirection(STYLE_DIRECTION_NONE), m_nCurrentStyle(-1),
      m_fControlsAlpha(1.0f)
{
    SetVisible(FALSE);
    CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
    BOOL bGamepad = pTlkTable->m_nDevice == CTlkTable::INPUT_DEVICE_GAMEPAD;

    StartLoadFromLayout("lti_floatstyle");
    InitControl(m_lblCross, "LabelCross", TRUE);
    InitControl(m_lblCrossLeft, "LabelCrossLeft", TRUE);
    InitControl(m_lblCrossRight, "LabelCrossRight", TRUE);
    InitControl(m_lblCrossUp, "LabelCrossUp", TRUE);
    InitControl(m_lblCrossDown, "LabelCrossDown", TRUE);
    InitControl(m_lblStyleName, "LabelStyleName", TRUE);
    InitControl(m_lblLeft, "LabelLeft", TRUE);
    InitControl(m_lblRight, "LabelRight", TRUE);
    InitControl(m_lblUp, "LabelUp", TRUE);
    InitControl(m_lblDown, "LabelDown", TRUE);
    InitControl(m_lblFlash, "LabelFlash", TRUE);
    InitControl(m_lblExploreDir, "lExploreDir", TRUE);
    m_lblCrossLeft.m_bEnabled = FALSE;
    m_lblCrossRight.m_bEnabled = FALSE;
    m_lblCrossUp.m_bEnabled = FALSE;
    m_lblCrossDown.m_bEnabled = FALSE;
    m_lblCross.m_bEnabled = FALSE;

    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelCombatStyleSelector1::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelCombatStyleSelector1::OnDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelCombatStyleSelector1::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelCombatStyleSelector1::OnRight);

    m_lIcons.SetSize(STYLEMAPPING_NUM_SLOTS);
    m_lHotKeys.SetSize(STYLEMAPPING_NUM_SLOTS);
    CGuiLabel lblIcon;
    CGuiLabel lblHotKey;
    InitControl(lblIcon, "LabelIcon", FALSE);
    InitControl(lblHotKey, "LabelHotKey", FALSE);
    for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
    {
        CGuiExtent cExtent = lblIcon.m_cExtent;
        CGuiBorderParams cBorder = lblIcon.m_cBorder.m_cParams;
        CGuiTextParams cText = lblIcon.m_cText.m_cParams;
        cExtent.m_nLeft += nSlot * STYLE_ICON_SPACING;
        m_lIcons[nSlot].Initialize(cExtent, cText, cBorder);
        AddControl(&m_lIcons[nSlot]);

        cExtent = lblHotKey.m_cExtent;
        cBorder = lblHotKey.m_cBorder.m_cParams;
        cText = lblHotKey.m_cText.m_cParams;
        cExtent.m_nLeft += nSlot * STYLE_ICON_SPACING;
        cText.SetText(CExoString((nSlot + 1) % STYLEMAPPING_NUM_SLOTS));
        m_lHotKeys[nSlot].Initialize(cExtent, cText, cBorder);
        AddControl(&m_lHotKeys[nSlot]);
    }
    StopLoadFromLayout();

    m_lblCrossLeft.m_bEnabled = FALSE;
    m_lblCrossRight.m_bEnabled = FALSE;
    m_lblCrossUp.m_bEnabled = FALSE;
    m_lblCrossDown.m_bEnabled = FALSE;
    m_lblCross.m_bEnabled = FALSE;
    SetActiveControl(&m_lblStyleName, FALSE);
    m_lblFlash.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    SetupIcons(TRUE);

    BOOL bFound = FALSE;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        int nStyle = pPlayer->m_cStyleMapping.m_nCurrentSlot;
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            if (pPlayer->m_cStyleMapping.m_anStyle[nSlot] == nStyle)
            {
                PerformAction(nSlot, FALSE);
                bFound = TRUE;
                break;
            }
        }
    }
    if (!bFound)
    {
        OnLeftWork(NULL, -2, FALSE);
    }
    ShowCross(bGamepad);
}

// PC 0x00542FF0
void CPanelCombatStyleSelector1::SetActiveToFirst()
{
    OnLeft(NULL, 1);
}

// PC 0x00543000
CGuiExtent* CPanelCombatStyleSelector1::GetStyleNameExtent()
{
    return &m_lblStyleName.m_cExtent;
}

// PC 0x00543010
void CPanelCombatStyleSelector1::ShowStyleName(BOOL bShow)
{
    m_lblStyleName.m_bEnabled = bShow;
}

// PC 0x00543030
void CPanelCombatStyleSelector1::SetToStyleId(unsigned int nStyleId, BOOL bInstant)
{
    BOOL bFlash = bInstant;
    BOOL bSameStyle = !m_bIconsChanged && m_nCurrentStyle == nStyleId;
    if (bSameStyle)
    {
        if (!bFlash)
        {
            return;
        }
        bFlash = FALSE;
    }
    m_bIconsChanged = FALSE;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nDirection = DirectionOfStyle(nStyleId);
    bFlash &= pPlayer->GetCombatState();
    SetName(nStyleId);
    if (m_nCurrentStyle >= 0 && bFlash && pPlayer->GetCombatState())
    {
        ShowFlash(nDirection);
    }
    ActivateDirection(nDirection);
    m_nCurrentStyle = nStyleId;
    if (g_pAppBase->GetCampaign()->GetHexGridSize() <= 0 && !g_pAppBase->GetCampaign()->m_bCombatStyleShoutOverride)
    {
        CExoString sSoundSet;
        C2DA* pAppearance = g_pRules->Get2DArrays()->GetAppearanceTable();
        int nAppearance = pPlayer->GetAppearanceType();
        if (pPlayer->GetStatus(STATUS_NO_TRANSFORMATION))
        {
            nAppearance = pPlayer->GetStatusFlag(STATUS_NO_TRANSFORMATION);
        }
        pAppearance->GetCExoStringEntry(nAppearance, "DefaultSoundSet", &sSoundSet);
        BOOL bTransformed = pPlayer->GetStatus(STATUS_TRANSFORMED);
        if (!bTransformed)
        {
            pPlayer->SoundSource_SetSoundSet(sSoundSet);
        }
        if (bFlash)
        {
            CStyleStorage* pStyle = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyleId);
            if (pStyle != NULL)
            {
                pPlayer->SoundSource_PlayStyleSwitchSound(pStyle->m_sSoundSet);
            }
        }
        if (bTransformed)
        {
            pPlayer->SoundSource_SetSoundSet(sSoundSet);
        }
    }
}

// PC 0x00543250
CPanelCombatStyleSelector1::~CPanelCombatStyleSelector1()
{
    m_lIcons.RemoveAll();
    m_lHotKeys.RemoveAll();
}

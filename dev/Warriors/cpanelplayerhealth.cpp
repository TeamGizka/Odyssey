///////////////////////////////////////////////////////////////////////////////
//  cpanelplayerhealth.cpp
//
//  The health, chi and focus bars of the player, the combat timer and the
//  combat counter.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelcombathealth.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "carea.h"
#include "ctutorial.h"
#include "cpanelcombatstyleselector.h"
#include "../Aurora/aurscene.h"
#include "../script/script.h"

#define TLK_STRREF_TUTORIAL_NO_FOCUS    122731
#define TLK_STRREF_TUTORIAL_NO_CHI      122732

#define COMBAT_TIMER_DOWN               0
#define COMBAT_TIMER_OFF                1
#define COMBAT_TIMER_UP                 2
#define COMBAT_TIMER_START              3

#define COMBAT_TIMER_SECONDS_PER_MINUTE         60.0
#define COMBAT_TIMER_MICROSECONDS_PER_SECOND    1000000.0f
#define COMBAT_TIMER_MICROSECONDS_PER_MINUTE    60000000
#define COMBAT_TIMER_SECONDS_PER_MICROSECOND    0.000001

#define COMBAT_BAR_WIDTH_PER_POINT      0.2f
#define COMBAT_BAR_MIN_WIDTH            20.0f
#define COMBAT_BAR_MAX_WIDTH            300.0f

#define COMBAT_LOW_HEALTH               0.1f

// PC 0x0057DA90
CPanelCombatHealth::CPanelCombatHealth(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_nTimerState(COMBAT_TIMER_OFF), m_nTimerMinutes(0), m_fTimerSeconds(0.0), m_nTimerFinishMinutes(0), m_fTimerFinishSeconds(0.0)
{
    CGuiPanel::SetVisible(FALSE);
    m_bStatsChanged = TRUE;
    StartLoadFromLayout("lti_fltingcombat");
    m_nCombatCounter = -2;
    InitControl(m_lblBack, "lPCBack", TRUE);
    InitControl(m_lblTimer, "LabelText", TRUE);
    InitControl(m_lblCount, "LabelCount", TRUE);
    InitControl(m_pbHealth, "ProgBarPlayerHealth", TRUE);
    InitControl(m_pbChi, "ProgBarPlayerChi", TRUE);
    InitControl(m_pbChiReserve, "ProgBarPlayerChiReserve", TRUE);
    InitControl(m_pbFocus, "PBFocus", TRUE);
    InitControl(m_lblLowHealth, "LabelLowHealth", TRUE);
    InitControl(m_lblLowChi, "LabelLowChi", TRUE);
    InitControl(m_lblHealthFlash, "LabelHealthFlash", TRUE);
    InitControl(m_lblChiFlash, "LabelChiFlash", TRUE);
    InitControl(m_lblFocusFlash, "LabelFocusFlash", TRUE);
    m_lblHealthFlash.m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblHealthFlash.SetExtent(m_pbHealth.m_cExtent);
    m_lblChiFlash.m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblChiFlash.SetExtent(m_pbChi.m_cExtent);
    m_lblFocusFlash.m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblFocusFlash.SetExtent(m_pbFocus.m_cExtent);
    m_lblLowHealth.m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblLowHealth.SetExtent(m_pbHealth.m_cExtent);
    m_lblLowChi.m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblLowChi.SetExtent(m_pbChi.m_cExtent);
    m_pbHealth.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbChi.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbFocus.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    StopLoadFromLayout();
    CGuiExtent cExtent = m_pbChi.m_cExtent;
    m_pbChiReserve.SetExtent(cExtent);
    if (m_pbChiReserve.m_bActive)
    {
        BringControlToFront(&m_pbChiReserve);
    }
    m_lblCount.SetEnabledFlag(FALSE);
    m_nBarWidth = m_pbHealth.m_cExtent.m_nWidth;
}

// PC 0x0057E0F0
void CPanelCombatHealth::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);
    UpdateStats();

    BOOL bChanged = FALSE;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        int nHealthWidth = m_pbHealth.m_cFill.m_cExtent.m_nWidth;
        int nHealth = (int)pPlayer->m_fHealth;
        int nOldHealth = m_pbHealth.m_nCurValue;
        if (nOldHealth != nHealth)
        {
            bChanged = TRUE;
        }
        m_pbHealth.SetCurValue(nHealth, 0.0f);
        if (nOldHealth > nHealth)
        {
            int nLost = nHealthWidth - m_pbHealth.m_cFill.m_cExtent.m_nWidth;
            int nRight = m_pbHealth.m_cFill.m_cExtent.GetRight();
            CGuiExtent cExtent = m_pbHealth.m_cFill.m_cExtent;
            cExtent.m_nWidth = nLost;
            cExtent.m_nLeft = min(nRight + nLost, m_pbHealth.m_cExtent.GetRight()) - nLost;
            m_lblHealthFlash.m_cEventScheduler.AddEventFade(0.05f, 0.5f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblHealthFlash.m_cEventScheduler.AddEventFade(0.5f, 0.0f, 0.05f, 0.5f, 0.5f, GUI_EVENT_TYPE_APPEND);
            int nBorderDim = m_pbHealth.m_cFill.m_cParams.GetBorderDim();
            if (nBorderDim > 0)
            {
                cExtent.m_nTop += nBorderDim;
                cExtent.m_nHeight -= 2 * nBorderDim;
            }
            m_lblHealthFlash.SetExtent(cExtent);
        }

        int nFocusWidth = m_pbFocus.m_cFill.m_cExtent.m_nWidth;
        int nFocus = (int)pPlayer->m_cFocus.m_fStatCur;
        int nOldFocus = m_pbFocus.m_nCurValue;
        if (nOldFocus != nFocus)
        {
            bChanged = TRUE;
        }
        m_pbFocus.SetCurValue(nFocus, 0.0f);
        if (nOldFocus > nFocus)
        {
            int nLost = nFocusWidth - m_pbFocus.m_cFill.m_cExtent.m_nWidth;
            int nRight = m_pbFocus.m_cFill.m_cExtent.GetRight();
            CGuiExtent cExtent = m_pbFocus.m_cFill.m_cExtent;
            cExtent.m_nWidth = nLost;
            cExtent.m_nLeft = min(nRight + nLost, m_pbFocus.m_cExtent.GetRight()) - nLost;
            m_lblFocusFlash.m_cEventScheduler.AddEventFade(0.05f, 0.5f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblFocusFlash.m_cEventScheduler.AddEventFade(0.5f, 0.0f, 0.05f, 0.5f, 0.5f, GUI_EVENT_TYPE_APPEND);
            m_lblFocusFlash.SetExtent(cExtent);
        }
        if (nOldFocus > 0 && nFocus == 0 && !pPlayer->m_bLevelUpDisabled)
        {
            CTutorial().ShowTutorial(TUTORIAL_GENERAL_TEXT2, TLK_STRREF_TUTORIAL_NO_FOCUS, "", pPlayer->GetId());
        }

        int nOldChi = m_pbChi.m_nCurValue;
        int nChi = (int)pPlayer->m_fChi;
        int nChiWidth = m_pbChi.m_cFill.m_cExtent.m_nWidth;
        if (nOldChi != nChi)
        {
            bChanged = TRUE;
        }
        m_pbChi.SetCurValue(nChi, 0.0f);
        if (nOldChi > nChi)
        {
            CGuiExtent cExtent = m_pbChi.m_cFill.m_cExtent;
            int nLost = nChiWidth - m_pbChi.m_cFill.m_cExtent.m_nWidth;
            int nRight = m_pbChi.m_cFill.m_cExtent.GetRight();
            cExtent.m_nWidth = nLost;
            cExtent.m_nLeft = min(nRight + nLost, m_pbChi.m_cExtent.GetRight()) - nLost;
            m_lblChiFlash.m_cEventScheduler.AddEventFade(0.05f, 0.5f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblChiFlash.m_cEventScheduler.AddEventFade(0.5f, 0.0f, 0.05f, 0.5f, 0.5f, GUI_EVENT_TYPE_APPEND);
            m_lblChiFlash.SetExtent(cExtent);
        }
        if (nOldChi > 0 && nChi == 0)
        {
            CTutorial().ShowTutorial(TUTORIAL_GENERAL_TEXT2, TLK_STRREF_TUTORIAL_NO_CHI, "", pPlayer->GetId());
        }

        int nChiReserve = (int)pPlayer->m_fChiCharge;
        CGuiProgressBar& pbChiReserve = m_pbChiReserve;
        pbChiReserve.SetCurValue(nChiReserve, 0.0f);
        if (m_bStatsChanged)
        {
            ResizeProgressBars();
            m_bStatsChanged = FALSE;
        }
        float fHealth = pPlayer->m_fHealth;
        if (fHealth / pPlayer->GetHealthBase() < COMBAT_LOW_HEALTH && m_lblLowHealth.m_cBorder.m_cParams.m_fHilightAlpha == 0.0f)
        {
            m_lblLowHealth.m_cEventScheduler.AddEventFade(0.05f, 0.5f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblLowHealth.m_cEventScheduler.AddEventFade(0.5f, 0.0f, 0.05f, 0.5f, 0.5f, GUI_EVENT_TYPE_APPEND);
            m_lblLowHealth.SetExtent(m_pbHealth.m_cExtent);
        }
        unsigned long nChiMax = pPlayer->GetChiBase();
        if (pPlayer->GetStatus(STATUS_POISON_HEALTH))
        {
            m_pbHealth.m_cFill.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
        }
        else
        {
            m_pbHealth.m_cFill.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
        }
    }

    if (m_nTimerState != COMBAT_TIMER_OFF)
    {
        unsigned __int64 nElapsed = (unsigned __int64)(g_pAppBase->m_fElapsed * COMBAT_TIMER_MICROSECONDS_PER_SECOND);
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        float fSpeed = pArea->m_pScene->GetEnvironmentSpeed();
        nElapsed = (unsigned __int64)(nElapsed * fSpeed);
        double fSeconds = (nElapsed % COMBAT_TIMER_MICROSECONDS_PER_MINUTE) * COMBAT_TIMER_SECONDS_PER_MICROSECOND;
        int nMinutes = (int)(nElapsed / COMBAT_TIMER_MICROSECONDS_PER_MINUTE);
        if (m_nTimerState == COMBAT_TIMER_START)
        {
            if (m_nTimerFinishMinutes < m_nTimerMinutes)
            {
                m_nTimerState = COMBAT_TIMER_DOWN;
            }
            else if (m_nTimerFinishMinutes > m_nTimerMinutes)
            {
                m_nTimerState = COMBAT_TIMER_UP;
            }
            else if (m_fTimerFinishSeconds < m_fTimerSeconds)
            {
                m_nTimerState = COMBAT_TIMER_DOWN;
            }
            else if (m_fTimerFinishSeconds > m_fTimerSeconds)
            {
                m_nTimerState = COMBAT_TIMER_UP;
            }
            else
            {
                m_nTimerState = COMBAT_TIMER_OFF;
            }
        }
        BOOL bFinished = FALSE;
        if (m_nTimerState == COMBAT_TIMER_UP)
        {
            m_fTimerSeconds += fSeconds;
            while (m_fTimerSeconds > COMBAT_TIMER_SECONDS_PER_MINUTE)
            {
                m_fTimerSeconds -= COMBAT_TIMER_SECONDS_PER_MINUTE;
                nMinutes++;
            }
            m_nTimerMinutes += nMinutes;
            if (m_nTimerMinutes >= m_nTimerFinishMinutes && m_fTimerSeconds >= m_fTimerFinishSeconds)
            {
                bFinished = TRUE;
            }
        }
        else if (m_nTimerState == COMBAT_TIMER_DOWN)
        {
            m_nTimerMinutes -= nMinutes;
            m_fTimerSeconds -= fSeconds;
            while (m_nTimerMinutes > 0 && m_fTimerSeconds < 0.0)
            {
                m_nTimerMinutes--;
                m_fTimerSeconds += COMBAT_TIMER_SECONDS_PER_MINUTE;
            }
            if (m_nTimerMinutes <= m_nTimerFinishMinutes && m_fTimerSeconds <= m_fTimerFinishSeconds)
            {
                bFinished = TRUE;
            }
        }
        if (bFinished)
        {
            m_nTimerState = COMBAT_TIMER_OFF;
            if (m_cTimerScript != "")
            {
                CExoString sScript(m_cTimerScript.GetResRefStr());
                m_cTimerScript = "";
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, OBJECT_INVALID, FALSE);
            }
        }
    }

    if (m_nTimerState != COMBAT_TIMER_OFF)
    {
        m_lblTimer.SetEnabledFlag(TRUE);
        CExoString sTimer;
        sTimer.Format("%02d:%02d", m_nTimerMinutes, (int)m_fTimerSeconds);
        m_lblTimer.m_cText.m_cParams.SetText(sTimer);
        if (m_lblCount.m_bEnabled)
        {
            CGuiExtent cExtent = m_lblTimer.m_cExtent;
            cExtent.m_nLeft = max(0, GUI_SCREEN_WIDTH / 2 - cExtent.m_nWidth);
            m_lblTimer.SetExtent(cExtent);
        }
        else
        {
            CGuiExtent cExtent = m_lblTimer.m_cExtent;
            cExtent.m_nLeft = max(0, GUI_SCREEN_WIDTH / 2 - (cExtent.m_nWidth >> 1));
            m_lblTimer.SetExtent(cExtent);
        }
    }
    else
    {
        m_lblTimer.SetEnabledFlag(FALSE);
    }

    if (m_lblCount.m_bEnabled)
    {
        m_lblCount.m_cText.m_cParams.SetText(CExoString(m_nCombatCounter));
        if (m_nTimerState == COMBAT_TIMER_OFF)
        {
            CGuiExtent cExtent = m_lblCount.m_cExtent;
            cExtent.m_nLeft = max(0, GUI_SCREEN_WIDTH / 2 - (cExtent.m_nWidth >> 1));
            m_lblCount.SetExtent(cExtent);
        }
        else
        {

            m_lblCount.m_cExtent.m_nLeft = GUI_SCREEN_WIDTH / 2;
            m_lblCount.SetExtent(m_lblCount.m_cExtent);
        }
    }

    if (bChanged)
    {
        CManagerWarriors* pWarriorsManager = m_pManager->AsWarriorsManager();
        if (pWarriorsManager->GetCombatStyleSelector())
        {
            pWarriorsManager->GetCombatStyleSelector()->ResyncToPlayer();
        }
    }
}
// PC 0x0057D780
void CPanelCombatHealth::UpdateStats()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        int nHealthMax = pPlayer->GetHealthBase();
        int nChiMax = pPlayer->GetChiBase();
        int nFocusMax = (int)pPlayer->m_cFocus.m_fStatMax;
        if (pPlayer->m_bLevelUpDisabled)
        {
            nFocusMax++;
        }
        m_pbHealth.SetMaxValue(nHealthMax);
        m_pbChi.SetMaxValue(nChiMax);
        m_pbChiReserve.SetMaxValue(nChiMax);
        m_pbFocus.SetMaxValue(nFocusMax);
    }
}

// PC 0x0057D890
void CPanelCombatHealth::ResizeProgressBars()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    float fHealthWidth = (int)pPlayer->GetHealthBase() * COMBAT_BAR_WIDTH_PER_POINT + COMBAT_BAR_MIN_WIDTH;
    float fChiWidth = (int)pPlayer->GetChiBase() * COMBAT_BAR_WIDTH_PER_POINT + COMBAT_BAR_MIN_WIDTH;
    float fFocusWidth = (int)(pPlayer->m_cFocus.m_fStatMax * COMBAT_BAR_WIDTH_PER_POINT) + COMBAT_BAR_MIN_WIDTH;
    float fWidest = max(fHealthWidth, fChiWidth);
    fWidest = max(fWidest, fFocusWidth);
    if (fWidest > COMBAT_BAR_MAX_WIDTH)
    {
        float fScale = COMBAT_BAR_MAX_WIDTH / fWidest;
        fHealthWidth *= fScale;
        fChiWidth *= fScale;
        fFocusWidth *= fScale;
    }
    CGuiExtent cExtent = m_pbHealth.m_cExtent;
    cExtent.m_nWidth = (int)fHealthWidth;
    m_pbHealth.SetExtent(cExtent);
    cExtent = m_pbChi.m_cExtent;
    cExtent.m_nWidth = (int)fChiWidth;
    m_pbChi.SetExtent(cExtent);
    cExtent = m_pbFocus.m_cExtent;
    cExtent.m_nWidth = (int)fFocusWidth;
    m_pbFocus.SetExtent(cExtent);
}

// PC 0x0057D830
void CPanelCombatHealth::PulseHealth(float fTime)
{
    if (m_pbHealth.m_cFill.m_cEventScheduler.GetNumPendingEvents() <= 0)
    {
        float fHalf = fTime * 0.5f;
        m_pbHealth.m_cFill.m_cEventScheduler.AddEventFade(m_pbHealth.m_cFill.m_cParams.m_fHilightAlpha, 0.0f, 0.05f, fHalf, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_pbHealth.m_cFill.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fHalf, fHalf, GUI_EVENT_TYPE_APPEND);
    }
}

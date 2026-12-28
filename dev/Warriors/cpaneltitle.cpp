///////////////////////////////////////////////////////////////////////////////
//  cpaneltitle.cpp
//
//  The title screen: the logo and the legend over the scene of the start.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpaneltitle.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "../exosound/exosound.h"

// The logo and the legend come up slowly
#define TITLE_FADE_ALPHA            0.01f
#define TITLE_FADE_STEP             0.01f
#define TITLE_FADE_TIME             1.5f

#define TITLE_LOGO_MOVE_TIME        0.5f

CPanelTitle::CPanelTitle(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    if (pManager->GetPanel(PANEL_START_SCENE) == NULL)
    {
        pManager->NewPanel(PANEL_START_SCENE, 0);
        pManager->SendPanelToBack(pManager->GetPanel(PANEL_START_SCENE));
    }
    StartLoadFromLayout("maintitle");
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelTitle::OnStartButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelTitle::OnStartButton);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelTitle::OnAttractButton);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    StopLoadFromLayout();
    m_nLogoBottom = m_lblTitle.m_cExtent.m_nTop + m_lblTitle.m_cExtent.m_nHeight;
    m_lblTitle.m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblLegend.m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

void CPanelTitle::OnStartButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pExoSound->Play2DOneShotCue("gui_button_a", SOUND_CUE_DEFAULT_FLAGS);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MENU, 0);
    }
}

void CPanelTitle::OnAttractButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->ActivateAttractMode();
    }
}

void CPanelTitle::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
    if (m_lblTitle.m_cBorder.m_cParams.m_fHilightAlpha == 0.0f)
    {
        m_lblTitle.m_cEventScheduler.AddEventFade(TITLE_FADE_ALPHA, 1.0f, TITLE_FADE_STEP, TITLE_FADE_TIME, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblLegend.m_cEventScheduler.AddEventFade(TITLE_FADE_ALPHA, 1.0f, TITLE_FADE_STEP, TITLE_FADE_TIME, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_MENU) == NULL)
    {
        MoveLogoTo(m_nLogoBottom, TITLE_LOGO_MOVE_TIME);
    }
}

void CPanelTitle::MoveLogoTo(int nBottom, float fDuration)
{
    CGuiExtent cExtent = m_lblTitle.m_cExtent;
    if (cExtent.m_nTop + cExtent.m_nHeight != nBottom)
    {
        cExtent.m_nTop = nBottom - cExtent.m_nHeight;
        m_lblTitle.m_cEventScheduler.AddEventMove(m_lblTitle.m_cExtent, cExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
    }
}

///////////////////////////////////////////////////////////////////////////////
//  cpanelringscrolling.cpp
//
//  The two images that scroll past each other around the screen.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cappbase.h"
#include "cguimanager.h"
#include "cpanelringscrolling.h"

// PC 0x00580E60
CPanelRingScrolling::CPanelRingScrolling(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_bScrolling(TRUE)
{
    StartLoadFromLayout("ringscrolling");
    InitControl(m_lblLeft, "LabelLeft", TRUE);
    InitControl(m_lblRight, "LabelRight", TRUE);
    StopLoadFromLayout();
}

void CPanelRingScrolling::SetImages(CExoString& sLeft, CExoString& sRight)
{
    m_lblLeft.m_cBorder.m_cParams.SetFillImage(sLeft.CStr(), FALSE);
    m_lblRight.m_cBorder.m_cParams.SetFillImage(sRight.CStr(), FALSE);
}

void CPanelRingScrolling::Run(float fFadeTime, float fScrollTime)
{
    CGuiExtent cRight(640, 0, 640, 480);
    CGuiExtent cScreen(0, 0, 640, 480);
    CGuiExtent cLeft(-640, 0, 640, 480);
    const CGuiExtent& cLeftFrom = m_bScrolling ? cLeft : cScreen;
    const CGuiExtent& cLeftTo = m_bScrolling ? cScreen : cLeft;
    const CGuiExtent& cRightFrom = m_bScrolling ? cScreen : cRight;
    const CGuiExtent& cRightTo = m_bScrolling ? cRight : cScreen;
    m_lblLeft.SetExtent(cLeftFrom);
    m_lblRight.SetExtent(cRightFrom);
    m_lblLeft.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fFadeTime, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblRight.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fFadeTime, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblLeft.m_cEventScheduler.AddEventMove(cLeftFrom, cLeftTo, fScrollTime, fFadeTime, GUI_EVENT_TYPE_APPEND);
    m_lblRight.m_cEventScheduler.AddEventMove(cRightFrom, cRightTo, fScrollTime, fFadeTime, GUI_EVENT_TYPE_APPEND);
    m_lblLeft.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fFadeTime, fFadeTime + fScrollTime, GUI_EVENT_TYPE_APPEND);
    m_lblRight.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fFadeTime, fFadeTime + fScrollTime, GUI_EVENT_TYPE_APPEND);
    g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_TRIGGER);
}

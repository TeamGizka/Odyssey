///////////////////////////////////////////////////////////////////////////////
//  cpaneltutorial.cpp
//
//  The panel that shows the image of a tutorial.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpaneltutorial.h"
#include "cguimanager.h"

// The label that asks to go on fades out to this and comes back.
#define TUTORIAL_CONTINUE_MIN_ALPHA     0.3f

// PC 0x0058B2A0
CPanelTutorial::CPanelTutorial(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("tutorial");
    InitControl(m_lblContinue, "LabelContinue", TRUE);
    InitControl(m_lblImage, "LabelImage", TRUE);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelTutorial::OnOk);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelTutorial::OnOk);
    StopLoadFromLayout();
    m_lblContinue.m_cEventScheduler.AddEventFade(1.0f, TUTORIAL_CONTINUE_MIN_ALPHA, 0.01f, 0.5f, 5.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x0058B190
void CPanelTutorial::OnOk(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_TUTORIAL);
}

// PC 0x0058B1B0
void CPanelTutorial::SetImage(CExoString sImage)
{
    m_lblImage.m_cBorder.m_cParams.SetFillImage(sImage, 0);
}

// PC 0x0058B220
void CPanelTutorial::Draw(float fElapsed)
{
    if (m_lblContinue.m_cBorder.m_cParams.m_fHilightAlpha <= TUTORIAL_CONTINUE_MIN_ALPHA)
    {
        m_lblContinue.m_cEventScheduler.AddEventFade(0.31f, 1.0f, 0.01f, 0.5f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lblContinue.m_cEventScheduler.AddEventFade(1.0f, TUTORIAL_CONTINUE_MIN_ALPHA, 0.01f, 0.5f, 5.0f, GUI_EVENT_TYPE_APPEND);
        m_lblContinue.m_cBorder.m_cParams.m_fHilightAlpha = 0.31f;
    }
    CGuiPanel::Draw(fElapsed);
}

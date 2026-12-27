///////////////////////////////////////////////////////////////////////////////
//  cpanelhint.cpp
//
//  The hint that fades in and out over the game.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelhint.h"

// PC 0x00554380
CPanelHint::CPanelHint(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("hint");
    InitControl(m_lblIcon, "LabelIcon", TRUE);
    InitControl(m_lblHint, "LabelHint", TRUE);
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_lblBack, "LabelBack", TRUE);
    StopLoadFromLayout();
}

// PC 0x00554500
void CPanelHint::SetHintText(unsigned int nStrRef)
{
    m_lblText.m_cText.m_cParams.SetStrRef(nStrRef);
}

// PC 0x00554510
void CPanelHint::Fade(BOOL bFadeIn, float fDelay)
{
    float fFrom;
    float fTo;
    if (bFadeIn)
    {
        fFrom = 0.0f;
        fTo = 1.0f;
    }
    else
    {
        fFrom = 1.0f;
        fTo = 0.0f;
    }
    m_lblIcon.m_cEventScheduler.AddEventFade(fFrom, fTo, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblHint.m_cEventScheduler.AddEventFade(fFrom, fTo, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblText.m_cEventScheduler.AddEventFade(fFrom, fTo, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblBack.m_cEventScheduler.AddEventFade(fFrom, fTo, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
}

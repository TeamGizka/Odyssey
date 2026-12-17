///////////////////////////////////////////////////////////////////////////////
//  cpaneloneprogressbar.cpp
//
//  A floating panel with a health and a chi bar.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "cguimanager.h"
#include "cpaneloneprogressbar.h"

// PC 0x0056ED80
CPanelOneProgressBar::CPanelOneProgressBar(CManagerWarriors* pManager)
    : CPanelFloaty(pManager)
{
    StartLoadFromLayout("combathealth");
    InitControl(m_pbHealth, "ProgressBarHealth", TRUE);
    InitControl(m_pbChi, "ProgressBarChi", TRUE);
    StopLoadFromLayout();
}

// PC 0x0056ECF0
void CPanelOneProgressBar::SetMaxValue(int nMaxValue)
{
    m_pbHealth.SetMaxValue(nMaxValue);
}

// PC 0x0056ED00
void CPanelOneProgressBar::SetCurValue(int nValue, float fTime)
{
    m_pbHealth.SetCurValue(nValue, fTime);
}

// PC 0x0056ED10
void CPanelOneProgressBar::SetHealthBarImage(CExoString sImage)
{
    m_pbHealth.m_cFill.m_cParams.SetFillImage(sImage);
}

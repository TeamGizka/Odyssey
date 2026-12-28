///////////////////////////////////////////////////////////////////////////////
//  cpanelhideload.cpp
//
//  The panel that hides the screen while a load runs.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelhideload.h"

// PC 0x005541E0
CPanelHideLoad::CPanelHideLoad(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("hideload");
    InitControl(m_pbMain, "pbMain", TRUE);
    InitControl(m_lblLLoading, "LLoading", TRUE);
    StopLoadFromLayout();
    m_pbMain.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
}

// PC 0x00554190
void CPanelHideLoad::Run(float fDelay, BOOL bDelete)
{
    int nMaxValue = m_pbMain.m_nMaxValue;
    m_pbMain.SetCurValue(0, 0.0f);
    m_pbMain.SetCurValue(nMaxValue, fDelay);
    if (bDelete)
    {
        m_fDeleteTimer = fDelay + 1.0f;
    }
}

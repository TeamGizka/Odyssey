#ifndef _CPANELSPLASHSCREENS_H_
#define _CPANELSPLASHSCREENS_H_

#include "cgui.h"
#include "cguimanager.h"

// PC 0x0047A3E0
inline void CManagerWarriors::ShowSplashScreens(const CResRef& c2DA)
{
    m_pSplashScreens = new CPanelSplashScreens(this, c2DA);
    AddPanel(m_pSplashScreens, TRUE, TRUE);
}

#endif

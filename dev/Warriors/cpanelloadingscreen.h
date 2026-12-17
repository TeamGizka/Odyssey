#ifndef _CPANELLOADINGSCREEN_H_
#define _CPANELLOADINGSCREEN_H_

#include "cgui.h"

#define LOADINGSCREEN_SET_END_GAME  667

///////////////////////////////////////////////////////////////////////////////
//  CPanelLoadingScreen
//
//  The loading screen: the declaration the scripts need.
///////////////////////////////////////////////////////////////////////////////

class CPanelLoadingScreen : public CGuiPanel
{
public:
    void SetSteps(int nSteps);
    void SetCurrentStep(int nStep);
    void SetScreenSet(int nScreenSet);
    void UpdateLabel(unsigned int nStrRef, int bForce);

    unsigned char m_pReserved212[4036];     // +212, not named yet
    int m_nScreenIndex;                     // +4248
    int m_nMovieIndex;                      // +4252
    CExoArrayList<CResRef> m_lMovies;       // +4256
};

void UpdateScreen(int bClear, int bPresent);

#endif

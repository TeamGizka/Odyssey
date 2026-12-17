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
    void IncrementStep();
    void SetScreenSet(int nScreenSet);
    void SetScreenIndex(int nScreenIndex);
    void SetMovieIndex(int nMovieIndex, int bThreaded);
    void UpdateLabel(unsigned int nStrRef, int bForce);
    void AddMovie(const CExoString& sMovie)
    {
        m_lMovies.Add(CResRef(sMovie));
    }

    unsigned char m_pReserved212[4028];     // +212, not named yet
    int m_bThreadedMovie;                   // +4240
    unsigned char m_pReserved4244[4];       // +4244, not named yet
    int m_nScreenIndex;                     // +4248
    int m_nMovieIndex;                      // +4252
    CExoArrayList<CResRef> m_lMovies;       // +4256
};

void UpdateScreen(int bClear, int bPresent);

#endif

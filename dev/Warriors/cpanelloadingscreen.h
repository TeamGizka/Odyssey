#ifndef _CPANELLOADINGSCREEN_H_
#define _CPANELLOADINGSCREEN_H_

#include "cgui.h"
#include "cguicontrol.h"

class C2DA;
class CExoMoviePlayer;
class CGamePause;
class CManagerWarriors;

#define LOADINGSCREEN_SET_END_GAME  667

///////////////////////////////////////////////////////////////////////////////
//  CPanelLoadingScreen
//
//  The loading screen and the movies played over it (4328 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelLoadingScreen : public CGuiPanel
{
public:
    CPanelLoadingScreen(CManagerWarriors* pManager, unsigned int bAutoSave);
    virtual ~CPanelLoadingScreen();
    virtual void Update(float fElapsed);
    virtual void Draw(float fElapsed);

    void OnA(CGuiControl* pControl, long nParam);
    void SetSteps(int nSteps);
    void SetAreaTag(const CExoString& sAreaTag) { m_sAreaTag = sAreaTag; }
    void SetLoadingText(unsigned int nStrRef) { m_lblLoading.m_cText.m_cParams.SetStrRef(nStrRef); }
    void SetCurrentStep(int nStep);
    void IncrementStep();
    C2DA* GetLoading2DA();
    C2DA* GetMovie2DA();
    void SetBackground(const CExoString& sImage);
    int GetNextLoadScreenHint(BOOL bTechnical);
    void UpdateLabel(unsigned int nStrRef, BOOL bTechnical);
    void SetSubtitle(const CExoString& sText);
    void InitializeThreadedMovie();
    void StartThreadedMovie();
    void SetScreenIndex(int nScreenIndex);
    void SetMovieIndex(int nMovieIndex, BOOL bThreaded);
    void SetScreenSet(int nScreenSet);
    void FinishThreadedMovie();
    void UpdateThreadedMovie(float fElapsed);
    void UpdateBackground();
    void UpdateMovies(float);
    void UpdateSubtitle(const CExoString&);
    // PC 0x004265F0
    const CResRef& GetMovie(int nMovie) { return m_lMovies[nMovie]; }
    void SetMovieName(const CExoString& sMovie)
    {
        m_lMovies.Add(sMovie);
    }

    CGuiProgressBar m_pbProgress;           // +212
    CGuiLabel m_lblShade;                   // +768
    CGuiLabel m_lblLogo;                    // +1264
    CGuiLabel m_lblHint;                    // +1760
    CGuiLabel m_lblSkip;                    // +2256
    CGuiLabel m_lblReserved2752;            // +2752, in no layout
    CGuiLabel m_lblLoading;                 // +3248
    CGuiLabel m_lblSubtitle;                // +3744
    BOOL m_bThreadedMovie;                   // +4240
    int m_nReserved4244;                    // +4244, not named yet
    int m_nScreenIndex;                     // +4248
    int GetScreenIndex() { return m_nScreenIndex; }
    int m_nMovieIndex;                      // +4252, the strref of the hint shown
    CExoArrayList<CResRef> m_lMovies;       // +4256
    CExoArrayList<CResRef> m_lCompleteScripts;// +4268, run as the movies end
    unsigned long m_nHintsUsed;             // +4280
    CExoString m_sAreaTag;                  // +4284
    int m_nReserved4296;                    // +4296, not named yet
    BOOL m_bSkipped;                         // +4300
    CGamePause* m_pGamePause;               // +4304
    void* m_hMovieThread;                   // +4308
    void* m_hMovieDone;                     // +4312, the event set when the movie ends
    CExoMoviePlayer* m_pMoviePlayer;        // +4316
    unsigned __int64 m_nLastHintTime;       // +4320
};

void UpdateScreen(BOOL bClear, BOOL bPresent);

#endif

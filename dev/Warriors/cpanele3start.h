#ifndef _CPANELE3START_H_
#define _CPANELE3START_H_

#include "cgui.h"
#include "cguicontrol.h"

class CExoMoviePlayer;
class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelE3Start
//
//  The start screen of the E3 demonstration (7404 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelE3Start : public CGuiPanel
{
public:
    CPanelE3Start(CManagerWarriors* pManager);
    virtual ~CPanelE3Start();
    virtual void Draw(float fElapsed);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnStartAttractModeButton(CGuiControl* pControl, long nParam);
    void OnLoadButton(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void UpdateMovies(float fElapsed);

    CGuiButton m_btnDemo1;                  // +212
    CGuiButton m_btnDemo2;                  // +920
    CGuiButton m_btnDemo3;                  // +1628
    CGuiLabel m_lblReserved2336;            // +2336
    CGuiLabel m_lblReserved2832;            // +2832
    CGuiLabel m_lblReserved3328;            // +3328
    CGuiLabel m_lblLogo;                    // +3824
    CGuiLabel m_lblDescription;             // +4320
    CGuiLabel m_lblHelp;                    // +4816
    CGuiLabel m_lblA;                       // +5312
    CExoMoviePlayer* m_pMoviePlayer1;       // +5808
    CExoMoviePlayer* m_pMoviePlayer2;       // +5812
    CExoMoviePlayer* m_pMoviePlayer3;       // +5816
    CGuiExtent m_cScreenExtent[3];          // +5820
    CGuiLabel m_lblScreen[3];               // +5868
    CResRef m_sMovie[3];                    // +7356
};

#endif

#ifndef _CPANELCOMBATHEALTH_H_
#define _CPANELCOMBATHEALTH_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

#define COMBAT_TIMER_DOWN               0
#define COMBAT_TIMER_OFF                1
#define COMBAT_TIMER_UP                 2
#define COMBAT_TIMER_START              3
//
//

class CPanelCombatHealth : public CGuiPanel
{
public:
    CPanelCombatHealth(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    virtual void Update(float fElapsed);

    void UpdateStats();
    void ResizeProgressBars();
    void PulseHealth(float fTime);
    void AllowFadeAway(BOOL);

    CGuiLabel m_lblTimer;                   // +212
    CGuiLabel m_lblCount;                   // +708
    CGuiLabel m_lblHealthFlash;             // +1204
    CGuiLabel m_lblChiFlash;                // +1700
    CGuiLabel m_lblFocusFlash;              // +2196
    CGuiProgressBar m_pbHealth;             // +2692
    CGuiProgressBar m_pbChi;                // +3248
    CGuiProgressBar m_pbChiReserve;         // +3804
    CGuiProgressBar m_pbFocus;              // +4360
    CGuiLabel m_lblBack;                    // +4916
    CGuiLabel m_lblLowHealth;               // +5412
    CGuiLabel m_lblLowChi;                  // +5908
    int m_nBarWidth;                        // +6404
    int m_nTimerState;                      // +6408
    int m_nTimerMinutes;                    // +6412
    double m_fTimerSeconds;                 // +6416
    int m_nTimerFinishMinutes;              // +6424
    unsigned char m_pReserved6428[4];       // +6428
    double m_fTimerFinishSeconds;           // +6432
    CResRef m_cTimerScript;                 // +6440
    BOOL m_bStatsChanged;                   // +6456
    int m_nCombatCounter;                   // +6460
};

#endif

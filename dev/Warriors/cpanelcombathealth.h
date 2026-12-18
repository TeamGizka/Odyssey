#ifndef _CPANELCOMBATHEALTH_H_
#define _CPANELCOMBATHEALTH_H_

#include "cgui.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelCombatHealth
//
//  The combat health panel: the health and chi bars, the combat timer and
//  the combat counter (6464 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelCombatHealth : public CGuiPanel
{
public:
    CPanelCombatHealth(CManagerWarriors* pManager);
    virtual ~CPanelCombatHealth();

    void UpdateStats();

    unsigned char m_pReserved212[552];      // +212, not named yet
    unsigned long m_bReserved764 : 1;       // +764, not named yet
    unsigned long m_bCombatCounterOn : 1;
    unsigned long m_nCounterFlagsUnused : 30;
    unsigned char m_pReserved768[5640];     // +768, not named yet
    int m_nTimerState;                      // +6408
    int m_nTimerMinutes;                    // +6412
    double m_fTimerSeconds;                 // +6416
    int m_nTimerFinishMinutes;              // +6424
    unsigned char m_pReserved6428[4];       // +6428, not named yet
    double m_fTimerFinishSeconds;           // +6432
    CResRef m_cTimerScript;                 // +6440
    int m_bStatsChanged;                    // +6456, the player's base stats changed
    int m_nCombatCounter;                   // +6460
};

#endif

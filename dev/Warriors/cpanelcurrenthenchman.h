#ifndef _CPANELCURRENTHENCHMAN_H_
#define _CPANELCURRENTHENCHMAN_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelCurrentSelectedHenchman
//
//  The panel of the selected henchman: its portrait and the statuses on it.
///////////////////////////////////////////////////////////////////////////////

class CPanelCurrentSelectedHenchman : public CGuiPanel
{
public:
    CPanelCurrentSelectedHenchman(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed)
    {
        CGuiPanel::Draw(fElapsed);
    }

    virtual void Update(float fElapsed);

    void RebuildStatusList(CExoArrayList<unsigned long>& lStatuses);
    void SetHenchmanStatus(unsigned long nStatus, BOOL bAdd);
    void SetCurrentSelectedHenchman(unsigned char nHenchman, unsigned char nSubtype);

    CGuiLabel m_lblCurSelHench;             // +212, the portrait
    CGuiLabel m_lblBack;                    // +708
    CGuiLabel m_lblDead;                    // +1204
    CGuiProgressBar m_pbHealth;             // +1700
    CGuiProgressBar m_pbReserved2256;       // +2256, in no layout
    CGuiListBox m_lbStatus;                 // +2812
};

#endif

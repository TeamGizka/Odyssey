#ifndef _CPANELCURRENTHENCHMAN_H_
#define _CPANELCURRENTHENCHMAN_H_

#include "cgui.h"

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
    virtual ~CPanelCurrentSelectedHenchman();

    void SetHenchmanStatus(unsigned int nStatus, int bAdd);
    void SetCurrentSelectedHenchman(unsigned char nHenchman, unsigned char nSubtype);
};

#endif

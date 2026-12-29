#ifndef _CPANELIMPROVWEAPON_H_
#define _CPANELIMPROVWEAPON_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelimprovweapon.h
//
//  The improvised weapon in the hand of the player and what is left of it.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelImprovWeapon : public CGuiPanel
{
public:
    CPanelImprovWeapon(CManagerWarriors* pManager);
    virtual ~CPanelImprovWeapon();

    void InitWeapon(CResRef cIcon, unsigned long nWeapon, int nDuration);
    void ModValue(int nValue);
    BOOL IsValid();

    CGuiLabel m_lblIcon;                    // +212
    CGuiProgressBar m_pbRemain;             // +708
};

#endif

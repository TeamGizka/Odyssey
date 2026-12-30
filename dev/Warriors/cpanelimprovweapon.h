#ifndef _CPANELIMPROVWEAPON_H_
#define _CPANELIMPROVWEAPON_H_

//
//
//
//
//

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

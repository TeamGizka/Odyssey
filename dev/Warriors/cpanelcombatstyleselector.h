#ifndef _CPANELCOMBATSTYLESELECTOR_H_
#define _CPANELCOMBATSTYLESELECTOR_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelCombatStyleSelector1
//
//  The panel the player picks a combat style on.
///////////////////////////////////////////////////////////////////////////////

class CPanelCombatStyleSelector1 : public CGuiPanel
{
public:
    virtual void OnRight(CGuiControl* pControl, long nParam);
    virtual void OnLeft(CGuiControl* pControl, long nParam);
    virtual void OnUp(CGuiControl* pControl, long nParam);
    virtual void OnDown(CGuiControl* pControl, long nParam);
    virtual void OnStyleKey(CGuiControl* pControl, long nParam);
    virtual void SetupIcons(int bForce);
    virtual void SetToStyleId(unsigned int nStyleId, int bInstant);
    virtual int SetActiveToFirst();
    virtual void PerformAction(unsigned char nSlot, int bForce);
    virtual CGuiExtent* GetStyleNameExtent();
    virtual void ShowStyleName(int bShow);
    virtual void SetChiStyleGood(int bGood);
    virtual void SetFocusStyleGood(int bGood);
    virtual int GetTopOfStyleName();
    virtual void ResyncToPlayer();
    virtual void SetToImprovWeaponMode(int bImprovWeapon);

    static int m_showingCross;
};

#endif

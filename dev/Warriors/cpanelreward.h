#ifndef _CPANELREWARD_H_
#define _CPANELREWARD_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelReward
//
//  The reward screen: the declaration the scripts need.
///////////////////////////////////////////////////////////////////////////////

class CPanelReward : public CGuiPanel
{
public:
    void AddRewardXP(int nXP);
    void AddRewardSilver(int nSilver);
    void AddText(int nStrRef, CExoString sText);
    void SetScript(CExoString sScript);
};

#endif

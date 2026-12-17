#ifndef _CPANELMGSPECIALSELECT_H_
#define _CPANELMGSPECIALSELECT_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelMGSpecialSelect
//
//  The special weapon selection of a minigame: the declaration the scripts need.
///////////////////////////////////////////////////////////////////////////////

class CPanelMGSpecialSelect : public CGuiPanel
{
public:
    void SetMGData(int nMissionGroup, CExoString& sAreaTag, CExoString& sWaypoint, bool bUnused1, int nUnused2, bool bUnused3);
};

#endif

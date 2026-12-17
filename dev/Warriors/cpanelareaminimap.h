#ifndef _CPANELAREAMINIMAP_H_
#define _CPANELAREAMINIMAP_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelAreaMiniMap
//
//  The mini map of the area: the declaration the scripts need.
///////////////////////////////////////////////////////////////////////////////

class CPanelAreaMiniMap : public CGuiPanel
{
public:
    void SetMapMode(int nMode);
};

#endif

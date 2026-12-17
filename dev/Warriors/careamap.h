#ifndef _CAREAMAP_H_
#define _CAREAMAP_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelAreaMiniMap
//
//  The mini map of the area in the corner of the game screen.
///////////////////////////////////////////////////////////////////////////////

class CPanelAreaMiniMap : public CGuiPanel
{
public:
    void SetArea(CExoString sAreaTag);

    static int m_eMode;
};

#endif

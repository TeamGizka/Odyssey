#ifndef _CWORLDMAP_H_
#define _CWORLDMAP_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelWorldMap
//
//  The world map page of the in-game ring: the declaration the ring needs.
///////////////////////////////////////////////////////////////////////////////

class CPanelWorldMap : public CGuiPanel
{
public:
    void SetToArea(CExoString sArea);
    void ShowWorldMap();
};

#endif

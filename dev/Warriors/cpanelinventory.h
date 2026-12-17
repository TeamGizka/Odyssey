#ifndef _CPANELINVENTORY_H_
#define _CPANELINVENTORY_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelInventory
//
//  The inventory of the player.
///////////////////////////////////////////////////////////////////////////////

class CPanelInventory : public CGuiPanel
{
public:
    enum eFilter
    {
        FILTER_PLOT = 2
    };

    void AddFilter(eFilter nFilter);
    void SetTitle(unsigned int nStrRef);
};

#endif

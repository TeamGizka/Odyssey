///////////////////////////////////////////////////////////////////////////////
//  cpanelstylemapper.h
//
//  The mapping cross of the style menu.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELSTYLEMAPPER_H_
#define _CPANELSTYLEMAPPER_H_

#include "cguimappingcross.h"

class CPanelStyleMapper : public CPanelMappingCross
{
public:
    CPanelStyleMapper(CManagerWarriors* pManager);
    virtual ~CPanelStyleMapper();
    virtual void OnLeft(CGuiControl* pControl, long nParam);
    virtual void OnRight(CGuiControl* pControl, long nParam);
    virtual void OnUp(CGuiControl* pControl, long nParam);
    virtual void OnDown(CGuiControl* pControl, long nParam);
    virtual ePanelTypes GetPanelEnum();
};

#endif

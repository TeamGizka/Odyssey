#ifndef _CGUIDYNAMIC_H_
#define _CGUIDYNAMIC_H_

//
//
//
//
//

#include "cgui.h"
#include "cguicontrol.h"

//
//
//
class CGuiDynamic : public CGuiPanel
{
public:
    CGuiDynamic(CGuiManager* pManager, const CResRef& cLayout);
    virtual ~CGuiDynamic();
};

#endif

#ifndef _CGUIAREATRANSITION_H_
#define _CGUIAREATRANSITION_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CGuiAreaTransition
//
//  The area transition panel: the text shown while an area loads.
///////////////////////////////////////////////////////////////////////////////

class CGuiAreaTransition : public CGuiPanel
{
public:
    CGuiAreaTransition(CManagerWarriors* pManager);
    virtual ~CGuiAreaTransition();

    void SetAreaTransitionText(CExoLocString& lsText);

    CGuiLabel m_lblAreaTrans;               // +212
};

#endif

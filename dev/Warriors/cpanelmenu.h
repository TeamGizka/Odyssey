#ifndef _CPANELMENU_H_
#define _CPANELMENU_H_

#include "cgui.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelMenu
//
//  The main menu: the declaration the other panels need.
///////////////////////////////////////////////////////////////////////////////

class CPanelMenu : public CGuiPanel
{
public:
    void ShowMenu(int bShow, float fDelay);
};

#endif

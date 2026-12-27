#ifndef _CPANELRINGSCROLLING_H_
#define _CPANELRINGSCROLLING_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelringscrolling.h
//
//  The two images that scroll past each other around the screen (1208 bytes).
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelRingScrolling : public CGuiPanel
{
public:
    CPanelRingScrolling(CManagerWarriors* pManager);
    void Run(float, float);
    void SetImages(CExoString&, CExoString&);

    BOOL m_bScrolling;                       // +212
    CGuiLabel m_lblLeft;                    // +216
    CGuiLabel m_lblRight;                   // +712
};

#endif

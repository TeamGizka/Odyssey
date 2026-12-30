#ifndef _CPANELTEXTANDIMAGES_H_
#define _CPANELTEXTANDIMAGES_H_

#include "cgui.h"
#include "cguicontrol.h"

///////////////////////////////////////////////////////////////////////////////
//  cpaneltextandimages.h
//
//  A panel with a text and the images of the buttons it names.
///////////////////////////////////////////////////////////////////////////////

class CPanelTextAndImages : public CGuiPanel
{
public:
    CPanelTextAndImages(CManagerWarriors* pManager);

    void MakeHeightOptimal();
    void SetText(CExoString sText, BOOL bResize);
    int GetOptimalHeight();
    void OnA(CGuiControl* pControl, long nParam);
    void Reorganize();
    void SetImage1(CResRef, BOOL);
    void SetImage2(CResRef, BOOL);
    void SetText(unsigned long);

    CGuiLabel m_lblImage1;                  // +212
    CGuiLabel m_lblImage2;                  // +708
    CGuiLabel m_lblText;                    // +1204
    CGuiLabel m_lblReserved1700;            // +1700, not in the layout
    BOOL m_bTextSet;                         // +2196
};

#endif

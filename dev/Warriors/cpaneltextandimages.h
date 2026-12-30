#ifndef _CPANELTEXTANDIMAGES_H_
#define _CPANELTEXTANDIMAGES_H_

#include "cgui.h"
#include "cguicontrol.h"

//
//
//
//
//

class CPanelTextAndImages : public CGuiPanel
{
public:
    CPanelTextAndImages(CManagerWarriors* pManager);

    void MakeHeightOptimal();
    void SetText(CExoString sText, BOOL bResize);
    int GetOptimalHeight();
    void OnA(CGuiControl* pControl, long nParam);
    void Reorganize();
    void SetImage1(CResRef cImage, BOOL bResize);
    void SetImage2(CResRef cImage, BOOL bResize);
    void SetText(STRREF nStrRef);

    CGuiLabel m_lblImage1;                  // +212
    CGuiLabel m_lblImage2;                  // +708
    CGuiLabel m_lblText;                    // +1204
    CGuiLabel m_lblPrompt;                  // +1700
    BOOL m_bTextSet;                        // +2196
};

#endif

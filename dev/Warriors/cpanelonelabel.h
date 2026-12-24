#ifndef _CPANELONELABEL_H_
#define _CPANELONELABEL_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelonelabel.h
//
//  A floating panel with one text and its shadow.
///////////////////////////////////////////////////////////////////////////////

#include "cfloatypanels.h"

class CPanelOneLabel : public CPanelFloaty
{
public:
    CPanelOneLabel(CManagerWarriors* pManager);

    void Resize(int nWidth, int nHeight);
    void SetText(const CExoString& sText, Vector vColor, BOOL bResize, int nWidth);
    void SetImage(const CResRef& cImage, int nWidth, int nHeight);
    void Move(int nLeft, int nTop, int nWidth, int nHeight);

    CGuiLabel m_lblText;                    // +216
    CGuiLabel m_lblShadow;                  // +712
};

#endif

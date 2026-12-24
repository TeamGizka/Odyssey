#ifndef _CPANELLABELANDICON_H_
#define _CPANELLABELANDICON_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanellabelandicon.h
//
//  A floating panel with an icon and a text beside it.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"
#include "cfloatypanels.h"

class CManagerWarriors;

class CPanelLabelAndIcon : public CPanelFloaty
{
public:
    CPanelLabelAndIcon(CManagerWarriors* pManager);

    void Resize(int nWidth, int nHeight);
    void Move(int nLeft, int nTop, int nWidth, int nHeight);
    void SetText(const CExoString& sText, Vector vColor, BOOL bResize, int nWidth);
    void SetIcon(const CResRef& cIcon);

    CGuiIconTextButton m_btnText;           // +216
};

#endif

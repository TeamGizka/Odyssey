#ifndef _CGUISTANCE_H_
#define _CGUISTANCE_H_

///////////////////////////////////////////////////////////////////////////////
//  cguistance.h
//
//  The choices for one style: map it to a button, spend points on it or read
//  about it.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CStyleDescriptorSimple;

// The entries of the list
#define STYLE_CHOICE_MAP            0
#define STYLE_CHOICE_LEVEL_UP       1
#define STYLE_CHOICE_INFO           2
#define NUM_STYLE_CHOICES           3

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleChoices
///////////////////////////////////////////////////////////////////////////////
class CPanelStyleChoices : public CGuiPanel
{
public:
    CPanelStyleChoices(CManagerWarriors* pManager, CStyleDescriptorSimple* pStyle, unsigned char nIndex, unsigned long nLeft, unsigned long nTop);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnActionButton(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnErrorMessageConfirmation(CGuiControl* pControl, long nParam);
    void DisplayErrorMessage(unsigned long nStrRef);

    CGuiListBox m_lbChoices;
    CGuiLabel m_lblButtonA;
    CGuiLabel m_lblButtonAText;
    CGuiLabel m_lblButtonB;
    CGuiLabel m_lblButtonBText;
    CStyleDescriptorSimple* m_pStyle;
    unsigned char m_nIndex;                 // only stored
};

#endif

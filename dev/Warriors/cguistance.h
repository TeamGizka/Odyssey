#ifndef _CGUISTANCE_H_
#define _CGUISTANCE_H_

//
//
//
//
//
//

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CStyleDescriptorSimple;

//
#define STYLE_CHOICE_MAP            0
#define STYLE_CHOICE_LEVEL_UP       1
#define STYLE_CHOICE_INFO           2
#define NUM_STYLE_CHOICES           3

//
//
//
class CPanelStyleChoices : public CGuiPanel
{
public:
    CPanelStyleChoices(CManagerWarriors* pManager, CStyleDescriptorSimple* pStyle, unsigned char nIndex, unsigned long nLeft, unsigned long nTop);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnActionButton(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnErrorMessageConfirmation(CGuiControl* pControl, long nParam);
    void DisplayErrorMessage(STRREF nStrRef);

    CGuiListBox m_lbChoices;
    CGuiLabel m_lblButtonA;
    CGuiLabel m_lblButtonAText;
    CGuiLabel m_lblButtonB;
    CGuiLabel m_lblButtonBText;
    CStyleDescriptorSimple* m_pStyle;
    unsigned char m_nIndex;
};

#endif

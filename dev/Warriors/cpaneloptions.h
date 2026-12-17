#ifndef _CPANELOPTIONS_H_
#define _CPANELOPTIONS_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpaneloptions.h
//
//  The options panels: the main options list and its pages.
///////////////////////////////////////////////////////////////////////////////

#define NUM_OPTIONS_BUTTONS         7
#define NUM_OPTIONS_BUTTONS_SHOWN   6

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptions
///////////////////////////////////////////////////////////////////////////////
class CPanelOptions : public CGuiPanel
{
public:
    CPanelOptions(CManagerWarriors* pManager);
    virtual ~CPanelOptions();

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam)
    {
    }
    void OnQuitConfirmation(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);

    static const unsigned int aButtonStrRefOptions[NUM_OPTIONS_BUTTONS];
    static const unsigned int aDescStrRefOptions[NUM_OPTIONS_BUTTONS];
    static int iLastKnownIndex;

    CGuiButton m_btnBack;                   // +212
    CGuiButton m_btnAccept;                 // +920
    CGuiLabel m_lblTitle;                   // +1628
    CGuiListBox m_lbOptions;                // +2124
    CGuiLabel m_lblDescription;             // +3480
    CGuiLabel m_lblHelp;                    // +3976
    CGuiLabel m_lblLegend;                  // +4472
    CGuiLabel m_lblOptions;                 // +4968
    CGamePause m_cGamePause;                // +5464
};

#endif

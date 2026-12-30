#ifndef _CPANELESRB_H_
#define _CPANELESRB_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

#define ESRB_PANEL_NONE            0
#define ESRB_PANEL_SEIZURE         1
#define ESRB_PANEL_ESRB            2
#define ESRB_PANEL_LTIGM           3
#define ESRB_PANEL_2KG             4
#define ESRB_PANEL_BIOWARE         5
#define ESRB_PANEL_LTIGM_2         6
#define ESRB_PANEL_LTI_BLANK       7
#define ESRB_PANEL_NO_LOGOS        8
#define ESRB_PANEL_LEGAL           9
#define ESRB_PANEL_DONE            10

///////////////////////////////////////////////////////////////////////////////
//  CPanelESRB
//
//  The screens before the title screen (724 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelESRB : public CGuiPanel
{
public:
    CPanelESRB(CManagerWarriors* pManager);
    virtual ~CPanelESRB();
    virtual void Draw(float fElapsed);
    virtual void Update(float fElapsed);

    void OnScrollDone(CGuiControl* pControl, long nParam);
    void OnA(CGuiControl* pControl, long nParam);
    void SetScrollingParameters();
    void ShowSeizure();
    void ShowLegal();
    void ShowLTI_BLANK();
    void Show2KG();
    void ShowLTIGM();
    void ShowBioware();
    void NextPanel();
    void ShowESRB();
    void ShowMGS();
    void ShowScrollingLabel(BOOL);

    int m_nPanel;                           // +212, the panel shown now (ESRB_PANEL_)
    CGuiLabelScrolling* m_pScrollingLabel;  // +216
    CGuiLabel m_lblLegal;                   // +220
    float m_fPanelTime;                     // +716, the seconds left for the panel
    BOOL m_bCanSkip;                         // +720
};

#endif

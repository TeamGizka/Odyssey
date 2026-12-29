///////////////////////////////////////////////////////////////////////////////
//  cpaneloptionsexplore.h
//
//  The controller options panel: the control schemes of the explore and the
//  combat mode, and the custom button setup.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELOPTIONSEXPLORE_H_
#define _CPANELOPTIONSEXPLORE_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"
#include "cinputtypemanager.h"

class CManagerWarriors;
class CGameOptions;

// The control modes the panel switches between with the triggers.
#define CONTROL_MODE_EXPLORE            0
#define CONTROL_MODE_COMBAT             1

#define CONTROL_NUM_BUTTONS             10
#define CONTROL_NUM_EXPLORE_ACTIONS     10
#define CONTROL_NUM_COMBAT_ACTIONS      8

// The control schemes, by the strref of their name.
#define CONTROL_SCHEME_DEFAULT          0xB0
#define CONTROL_SCHEME_ALTERNATE        0xB2
#define CONTROL_SCHEME_CUSTOM           0xB4

// "UNASSIGNED", the text of a button without an action.
#define CONTROL_STRREF_UNASSIGNED       0xC1

///////////////////////////////////////////////////////////////////////////////
//  CPanelNewButton
//
//  The prompt shown while the player presses the button for an action.
///////////////////////////////////////////////////////////////////////////////
class CPanelNewButton : public CGuiPanel
{
public:
    CPanelNewButton(CManagerWarriors* pManager);

    CGuiLabel m_lblPress;                   // +212
};

///////////////////////////////////////////////////////////////////////////////
//  CControllerAction
//
//  One action of a mode: its name and the button it is on.
///////////////////////////////////////////////////////////////////////////////
struct CControllerAction
{
    CControllerAction()
    {
        m_nButton = -1;
        m_nStrRef = CONTROL_STRREF_UNASSIGNED;
        m_nAction = -1;
    }

    int m_nButton;                          // +0
    STRREF m_nStrRef;                       // +4
    int m_nAction;                          // +8
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptionsController
///////////////////////////////////////////////////////////////////////////////
class CPanelOptionsController : public CGuiPanel
{
public:
    CPanelOptionsController(CManagerWarriors* pManager);
    // PC 0x00579380
    virtual ~CPanelOptionsController()
    {
        m_pNewButton->SetToBeDeleted(FALSE);
        m_pNewButton = NULL;
    }
    virtual void Draw(float fElapsed)
    {
        CGuiPanel::Draw(fElapsed);
    }

    STRREF GetActionStrRef(int nAction, int nMode);
    int GetActionForStrRef(STRREF nStrRef, int nMode);
    void WriteOptions();
    void DrawButtons();
    void ControlSchemePressed(CGuiControl* pControl, long nParam);
    void SpawnNewButton(CGuiControl* pControl, long nParam);
    void ChangeMode();
    void InitCustom();
    void ResetActionButtons();
    void SetAction(int nMode, int nButton, int nAction);
    void SetupDefaultControls();
    void SetupAlternateControls();
    void SetupCustomControls();
    void AssignButton(int nButton)
    {
        if (m_bCustomizing)
        {
            CGuiControl* pActive = m_pActiveControl;
            CGuiButton* pButton = &m_aActionButtons[nButton];
            if (pActive != pButton)
            {
                int nAction = pButton->m_nUserData;
                int nOther = pActive->m_nUserData;
                if (nOther != nAction)
                {
                    pActive->m_nUserData = nAction;
                    pButton->m_nUserData = nOther;
                    SetupCustomControls();
                }
            }
        }
    }
    void OnControlSchemeSelect(CGuiControl* pControl, long nParam);
    void OnRightLeftTrigger(CGuiControl* pControl, long nParam);
    void SaveAndExit(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void TriggerLeft(CGuiControl* pControl, long nParam);
    void TriggerRight(CGuiControl* pControl, long nParam);
    void ButtonA(CGuiControl* pControl, long nParam);
    void ButtonB(CGuiControl* pControl, long nParam);
    void ButtonX(CGuiControl* pControl, long nParam);
    void ButtonY(CGuiControl* pControl, long nParam);
    void ButtonWhite(CGuiControl* pControl, long nParam);
    void ButtonBlack(CGuiControl* pControl, long nParam);
    void CustomDone(CGuiControl* pControl, long nParam);
    int GetCustomActionForString(unsigned long, int);
    STRREF GetStringForCustomAction(int, int);
    STRREF GetStringForCustomButton(int, int);

    CGuiListBox m_lbModes;                                      // +212
    CGuiLabel m_lblInfo;                                        // +1568
    CGuiLabel m_lblTitle;                                       // +2064
    CGuiLabel m_lblOptionsDesc;                                 // +2560
    CGuiLabel m_lblImage;                                       // +3056
    CGuiLabel m_lblMode;                                        // +3552
    CGuiButton m_aActionButtons[CONTROL_NUM_BUTTONS];           // +4048
    CGuiLabel m_aButtonImages[CONTROL_NUM_BUTTONS];             // +11128
    CGamePause m_cGamePause;                                    // +16088
    int m_anExploreActions[CONTROL_NUM_BUTTONS];                // +16092
    int m_anCombatActions[CONTROL_NUM_BUTTONS];                 // +16132
    CControllerAction m_aExploreActions[CONTROL_NUM_EXPLORE_ACTIONS];   // +16172
    CControllerAction m_aCombatActions[CONTROL_NUM_COMBAT_ACTIONS];     // +16292
    CGuiLabel m_lblButtonA;                                     // +16388
    CGuiLabel m_lblButtonAText;                                 // +16884
    CGuiLabel m_lblButtonB;                                     // +17380
    CGuiLabel m_lblButtonBText;                                 // +17876
    CGuiLabel m_lblDPad;                                        // +18372
    CGuiLabel m_lblDPadText;                                    // +18868
    CGuiLabel m_lblTrig;                                        // +19364
    CGuiLabel m_lblTrigText;                                    // +19860
    CGameOptions* m_pGameOptions;                               // +20356
    int m_nMode;                                                // +20360
    BOOL m_bCustomizing;                                         // +20364
    CInputTypeManager m_cInputTypeManager;                      // +20368
    CPanelNewButton* m_pNewButton;                              // +20372
};

#endif

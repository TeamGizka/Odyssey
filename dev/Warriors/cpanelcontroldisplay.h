///////////////////////////////////////////////////////////////////////////////
//  cpanelcontroldisplay.h
//
//  The panels that show and change the keys and the controller buttons.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELCONTROLDISPLAY_H_
#define _CPANELCONTROLDISPLAY_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"
#include "cinputtypemanager.h"
#include "Lti/inputsettings.h"

class CManagerWarriors;

// How long a message stays before the next mode, in milliseconds.
#define CONTROL_MODE_WAIT_TIME      1500

// The steps of a change, m_nShowMode of both panels.
enum
{
    CONTROL_MODE_START = 0,
    CONTROL_MODE_SELECT = 1,
    CONTROL_MODE_WAIT = 2,
    CONTROL_MODE_LISTEN = 3,
    CONTROL_MODE_CONFIRM = 4,
    CONTROL_MODE_NOT_BOUND = 5,
    CONTROL_MODE_BOUND = 6,
    CONTROL_MODE_AXIS = 7
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelControlDisplay
//
//  The keys and mouse buttons of the actions.
///////////////////////////////////////////////////////////////////////////////
class CPanelControlDisplay : public CGuiPanel
{
public:
    static const STRREF STRREF_SELECT_ACTION;
    static const STRREF STRREF_PRESS_KEY_OR_MOUSE;
    static const STRREF STRREF_PRESS_KEY;
    static const STRREF STRREF_NOT_BOUND;
    static const STRREF STRREF_BOUND;

    CPanelControlDisplay(CManagerWarriors* pManager);
    virtual ~CPanelControlDisplay();
    virtual void Update(float fElapsed);

    void SetWaitTimer();
    void SetNextShowMode();

    void OnSelect(CGuiControl* pControl, long nParam);
    void OnOk(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnMouseChangeItem(CGuiControl* pControl, long nParam);
    void OnSetDefault(CGuiControl* pControl, long nParam);
    void ConfirmSaveChanges(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnReboundConfirmYes(CGuiControl* pControl, long nParam);
    void OnReboundConfirmNo(CGuiControl* pControl, long nParam);
    void OnChangeItem(CGuiControl* pControl, long nParam);
    void OnModeLeft(CGuiControl* pControl, long nParam);
    void OnModeRight(CGuiControl* pControl, long nParam);
    void UpdateScreenInfo();

    CGuiListBox m_lbAction;                     // +212
    CGuiListBox m_lbKeys[2];                    // +1568
    CGuiLabel m_lblButtonA;                     // +4280
    CGuiLabel m_lblButtonAText;                 // +4776
    CGuiLabel m_lblButtonB;                     // +5272
    CGuiLabel m_lblButtonBText;                 // +5768
    CGuiLabel m_lblTitle;                       // +6264
    CGuiLabel m_lblBG;                          // +6760
    CGuiLabel m_lblAction;                      // +7256
    CGuiLabel m_lblKey1;                        // +7752
    CGuiLabel m_lblKey2;                        // +8248
    CGuiButton m_btnAccept;                     // +8744
    CGuiButton m_btnCancel;                     // +9452
    CGuiButton m_btnDefault;                    // +10160
    CGuiButton m_btnModeLeft;                   // +10868
    CGuiButton m_btnModeRight;                  // +11576
    CGuiButton m_btnMode;                       // +12284
    CGuiLabel m_lblDirections;                  // +12992
    int m_nNumActions;                          // +13488
    int m_nWaitTime;                            // +13492
    int m_nWaitStart;                           // +13496
    int m_nColumn;                              // +13500, the key list in use
    InputSettings m_cSettings;                  // +13504
    int m_nConflictAction;                      // +26464, the action that has the new key
    int m_nConflictColumn;                      // +26468
    int m_nNewKey;                              // +26472
    int m_nMode;                                // +26476
    CInputTypeManager m_cInputType;             // +26480
    CGamePause m_cGamePause;                    // +26484
    int m_nShowMode;                            // +26488, CONTROL_MODE_*
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelControllerDisplay
//
//  The controller buttons of the actions.
///////////////////////////////////////////////////////////////////////////////
class CPanelControllerDisplay : public CGuiPanel
{
public:
    static const STRREF STRREF_SELECT_ACTION;
    static const STRREF STRREF_PRESS_KEY_OR_MOUSE;
    static const STRREF STRREF_PRESS_KEY;
    static const STRREF STRREF_NOT_BOUND;
    static const STRREF STRREF_BOUND;

    CPanelControllerDisplay(CManagerWarriors* pManager);
    virtual ~CPanelControllerDisplay();
    virtual void Update(float fElapsed);

    void SetWaitTimer();
    void SetNextShowMode();

    void OnSelect(CGuiControl* pControl, long nParam);
    void OnOk(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnMouseChangeItem(CGuiControl* pControl, long nParam);
    void OnSetDefault(CGuiControl* pControl, long nParam);
    void ConfirmSaveChanges(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnReboundConfirmYes(CGuiControl* pControl, long nParam);
    void OnReboundConfirmNo(CGuiControl* pControl, long nParam);
    void OnChangeItem(CGuiControl* pControl, long nParam);
    void OnModeLeft(CGuiControl* pControl, long nParam);
    void OnModeRight(CGuiControl* pControl, long nParam);
    void UpdateScreenInfo();

    CGuiListBox m_lbAction;                     // +212
    CGuiListBox m_lbBound;                      // +1568
    CGuiLabel m_lblButtonA;                     // +2924
    CGuiLabel m_lblButtonAText;                 // +3420
    CGuiLabel m_lblButtonB;                     // +3916
    CGuiLabel m_lblButtonBText;                 // +4412
    CGuiLabel m_lblTitle;                       // +4908
    CGuiLabel m_lblBG;                          // +5404
    CGuiLabel m_lblAction;                      // +5900
    CGuiLabel m_lblBound;                       // +6396
    CGuiButton m_btnAccept;                     // +6892
    CGuiButton m_btnCancel;                     // +7600
    CGuiButton m_btnDefault;                    // +8308
    CGuiButton m_btnModeLeft;                   // +9016
    CGuiButton m_btnModeRight;                  // +9724
    CGuiButton m_btnMode;                       // +10432
    CGuiLabel m_lblDirections;                  // +11140
    int m_nNumActions;                          // +11636
    int m_nWaitTime;                            // +11640
    int m_nWaitStart;                           // +11644
    InputSettings m_cSettings;                  // +11648
    int m_nConflictAction;                      // +24608, the action that has the new button
    int m_nNewButton;                           // +24612
    BOOL m_bJoystickLoaded;                      // +24616
    int m_nMode;                                // +24620
    CInputTypeManager m_cInputType;             // +24624
    CGamePause m_cGamePause;                    // +24628
    int m_nShowMode;                            // +24632, CONTROL_MODE_*
};

#endif

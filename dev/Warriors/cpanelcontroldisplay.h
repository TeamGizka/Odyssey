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
    CGuiLabel m_lblReserved4280;                // +4280, not named yet
    CGuiLabel m_lblReserved4776;                // +4776, not named yet
    CGuiLabel m_lblReserved5272;                // +5272, not named yet
    CGuiLabel m_lblReserved5768;                // +5768, not named yet
    CGuiLabel m_lblTitle;                       // +6264
    CGuiLabel m_lblBG;                          // +6760
    CGuiLabel m_lblAction;                      // +7256
    CGuiLabel m_lblKey1;                        // +7752
    CGuiLabel m_lblKey2;                        // +8248
    CGuiButton m_btnAccept;                     // +8744
    CGuiButton m_btnCancel;                     // +9452
    CGuiButton m_btnDefault;                    // +10160
    CGuiButton m_btnReserved10868;              // +10868, not named yet
    CGuiButton m_btnReserved11576;              // +11576, not named yet
    CGuiButton m_btnReserved12284;              // +12284, not named yet
    CGuiLabel m_lblDirections;                  // +12992
    int m_nNumActions;                          // +13488
    int m_nWaitTime;                            // +13492
    int m_nWaitStart;                           // +13496
    int m_nColumn;                              // +13500, the key list in use
    InputSettings m_cSettings;                  // +13504
    int m_nConflictAction;                      // +26464, the action that has the new key
    int m_nConflictColumn;                      // +26468
    int m_nNewKey;                              // +26472
    int m_nReserved26476;                       // +26476, not named yet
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
    CGuiLabel m_lblReserved2924;                // +2924, not named yet
    CGuiLabel m_lblReserved3420;                // +3420, not named yet
    CGuiLabel m_lblReserved3916;                // +3916, not named yet
    CGuiLabel m_lblReserved4412;                // +4412, not named yet
    CGuiLabel m_lblTitle;                       // +4908
    CGuiLabel m_lblBG;                          // +5404
    CGuiLabel m_lblAction;                      // +5900
    CGuiLabel m_lblBound;                       // +6396
    CGuiButton m_btnAccept;                     // +6892
    CGuiButton m_btnCancel;                     // +7600
    CGuiButton m_btnDefault;                    // +8308
    CGuiButton m_btnReserved9016;               // +9016, not named yet
    CGuiButton m_btnReserved9724;               // +9724, not named yet
    CGuiButton m_btnReserved10432;              // +10432, not named yet
    CGuiLabel m_lblDirections;                  // +11140
    int m_nNumActions;                          // +11636
    int m_nWaitTime;                            // +11640
    int m_nWaitStart;                           // +11644
    InputSettings m_cSettings;                  // +11648
    int m_nConflictAction;                      // +24608, the action that has the new button
    int m_nNewButton;                           // +24612
    BOOL m_bJoystickLoaded;                      // +24616
    int m_nReserved24620;                       // +24620, not named yet
    CInputTypeManager m_cInputType;             // +24624
    CGamePause m_cGamePause;                    // +24628
    int m_nShowMode;                            // +24632, CONTROL_MODE_*
};

#endif

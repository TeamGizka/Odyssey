#ifndef _CPANELCOMBATSTYLESELECTOR_H_
#define _CPANELCOMBATSTYLESELECTOR_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cstyledescriptor.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpanelcombatstyleselector.h
//
//  The panel the player picks a combat style on.
///////////////////////////////////////////////////////////////////////////////

#define STYLE_DIRECTION_NONE        -1
#define STYLE_DIRECTION_LEFT        0
#define STYLE_DIRECTION_RIGHT       1
#define STYLE_DIRECTION_UP          2
#define STYLE_DIRECTION_DOWN        3

class CPanelCombatStyleSelector : public CGuiPanel
{
public:
    CPanelCombatStyleSelector(CManagerWarriors* pManager)
        : CGuiPanel((CGuiManager*)pManager)
    {
    }
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void OnRight(CGuiControl* pControl, long nParam) = 0;
    virtual void OnLeft(CGuiControl* pControl, long nParam) = 0;
    virtual void OnUp(CGuiControl* pControl, long nParam) = 0;
    virtual void OnDown(CGuiControl* pControl, long nParam) = 0;
    virtual void OnStyleKey(CGuiControl* pControl, long nParam) = 0;
    virtual void SetupIcons(BOOL bForce) = 0;
    virtual void SetToStyleId(unsigned int nStyleId, BOOL bInstant) = 0;
    virtual void SetActiveToFirst() = 0;
    virtual void PerformAction(unsigned char nSlot, BOOL bForce);
    virtual CGuiExtent* GetStyleNameExtent() = 0;
    virtual void ShowStyleName(BOOL bShow) = 0;
    virtual void SetChiStyleGood(BOOL bGood) {}
    virtual void SetFocusStyleGood(BOOL bGood) {}
    virtual int GetTopOfStyleName() = 0;
    virtual void ResyncToPlayer() = 0;
    virtual void SetToImprovWeaponMode(BOOL bImprovWeapon) = 0;
};

// What a style of the panel costs, and whether the player is short of it.
struct CStyleRequirement
{
    CStyleRequirement()
    {
        m_nFocus = 0;
        m_nChi = 0;
        m_bLowChi = FALSE;
        m_bLowFocus = FALSE;
    }

    int m_nFocus;
    int m_nChi;
    BOOL m_bLowChi;
    BOOL m_bLowFocus;
};

class CPanelCombatStyleSelector1 : public CPanelCombatStyleSelector
{
public:
    CPanelCombatStyleSelector1(CManagerWarriors* pManager);
    virtual ~CPanelCombatStyleSelector1();
    virtual void Draw(float fElapsed);
    virtual void Update(float fElapsed);
    virtual void OnRight(CGuiControl* pControl, long nParam);
    virtual void OnLeft(CGuiControl* pControl, long nParam);
    virtual void OnUp(CGuiControl* pControl, long nParam);
    virtual void OnDown(CGuiControl* pControl, long nParam);
    virtual void OnStyleKey(CGuiControl* pControl, long nParam);
    virtual void SetupIcons(BOOL bForce);
    virtual void SetToStyleId(unsigned int nStyleId, BOOL bInstant);
    // PC 0x00542FF0
    virtual void SetActiveToFirst()
    {
        OnLeft(NULL, 1);
    }
    virtual void PerformAction(unsigned char nSlot, BOOL bForce);
    // PC 0x00543000
    virtual CGuiExtent* GetStyleNameExtent()
    {
        return &m_lblStyleName.m_cExtent;
    }
    // PC 0x00543010
    virtual void ShowStyleName(BOOL bShow)
    {
        m_lblStyleName.m_bEnabled = bShow;
    }
    virtual int GetTopOfStyleName();
    virtual void ResyncToPlayer();
    virtual void SetToImprovWeaponMode(BOOL bImprovWeapon);

    int DirectionOfStyle(unsigned int nStyleId);
    BOOL IsIconDisabled(int nStyleId);
    void SetExploreDirection(int nDirection);
    void SetName(int nStyleId);
    void DoTimer(int nParam);
    void ShowFlash(int nDirection);
    CGuiLabel* GetDirectionLabel(int nDirection);
    CGuiLabel* GetDirectionalIconLabel(int nDirection);
    void ActivateDirectionCombat(int nDirection);
    void ActivateDirectionExplore(int nDirection);
    void ShowCross(BOOL bShow);
    void ActivateDirection(int nDirection);
    void SetupDirection(int nDirection);
    void SetAllControlsAlpha(float fAlpha);
    void HandleDirectionPress(int nDirection);
    void OnLeftWork(CGuiControl* pControl, long nParam, BOOL bForce);
    int GetStyleType(int);
    BOOL IsAcceptingInput();
    void SetExploreCursor(int nExploreCursor);

    CGuiLabel m_lblStyleName;               // +212
    CGuiLabel m_lblFlash;                   // +708
    CExoArrayList<CGuiLabel> m_lIcons;      // +1204
    CExoArrayList<CGuiLabel> m_lHotKeys;    // +1216
    CGuiLabel m_lblCross;                   // +1228
    CGuiLabel m_lblCrossLeft;               // +1724
    CGuiLabel m_lblCrossRight;              // +2220
    CGuiLabel m_lblCrossUp;                 // +2716
    CGuiLabel m_lblCrossDown;               // +3212
    CGuiLabel m_lblLeft;                    // +3708
    CGuiLabel m_lblRight;                   // +4204
    CGuiLabel m_lblUp;                      // +4700
    CGuiLabel m_lblDown;                    // +5196
    CGuiLabel m_lblExploreDir;              // +5692
    BOOL m_bSetupPending;                    // +6188, the icons are set up when the panel is seen
    int m_nPendingName;                     // +6192, the style to name once there is a player
    float m_fHeldTime;                      // +6196
    float m_fActionDelay;                   // +6200
    BOOL m_bHeld;                            // +6204
    int m_nDirection;                       // +6208
    int m_nCurrentStyle;                    // +6212
    BOOL m_bIconsChanged;                    // +6216
    CStyleRequirement m_aRequirements[STYLEMAPPING_NUM_SLOTS]; // +6220
    float m_fControlsAlpha;                 // +6380

    static int m_showingCross;
};

///////////////////////////////////////////////////////////////////////////////
//  Inline functions of the manager
///////////////////////////////////////////////////////////////////////////////

// PC 0x004ACE90
inline void CManagerWarriors::NewCombatStyleSelector()
{
    m_pPanel108 = new CPanelCombatStyleSelector1(this);
    AddPanel(m_pPanel108, FALSE, TRUE);
}

#endif

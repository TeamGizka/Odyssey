#ifndef _CPANELSTYLESELECTQUICK_H_
#define _CPANELSTYLESELECTQUICK_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpanelstyleselectquick.h
//
//  The quick change list: the player picks the style to put in a style slot
//  from a list of the styles they know, with the icons of the first four.
///////////////////////////////////////////////////////////////////////////////

// The icons shown beside the list, one for each of the first styles
#define QUICKCHANGE_NUM_ICONS       4

///////////////////////////////////////////////////////////////////////////////
//  CQuickChangeData
//
//  One style of the list (528 bytes).
///////////////////////////////////////////////////////////////////////////////

class CQuickChangeData
{
public:
    // PC 0x00589C30
    CQuickChangeData()
    {
        m_nStyle = -1;
        m_nLevel = -1;
    }

    CExoString m_sName;                     // +0
    CExoString m_sIcon;                     // +12
    int m_nStyle;                           // +24
    int m_nLevel;                           // +28
    CGuiLabel m_lblIcon;                    // +32, not used by CPanelStyleSelectQuick2
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleSelectQuick
//
//  The first quick change list: a row of seven icons that turns past the
//  chosen style in the middle.
///////////////////////////////////////////////////////////////////////////////

// The icons of the row and the place of the chosen one
#define QUICKSELECT_NUM_ICONS       7
#define QUICKSELECT_CENTER          3

class CPanelStyleSelectQuick : public CGuiPanel
{
public:
    CPanelStyleSelectQuick(CManagerWarriors* pManager);
    virtual ~CPanelStyleSelectQuick();

    void OnA(CGuiControl* pControl, long nParam);
    void OnB(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void InitData();
    void PurgeDataList();
    void ScrollOnePosition(BOOL bRight, BOOL bAppend);
    void SortData();
    BOOL SetCurrentStyleID(int nStyle);
    void SetCenterIndex(int nIndex, BOOL bInstant);
    void Open();
    void Close();
    void SetOriginExtent(CGuiExtent cExtent);

    CGuiLabel m_lblStyleName;                           // +212
    CGuiLabel m_lblSelect;                              // +708
    CGuiLabel m_lblArrows[2];                           // +1204, not used
    CGuiLabel m_lblStyles[QUICKSELECT_NUM_ICONS];       // +2196
    CGuiLabel m_lblBackground;                          // +5668
    CGuiLabel m_lblTitle;                               // +6164
    CGamePause m_cGamePause;                            // +6660
    CExoArrayList<CQuickChangeData*> m_lData;           // +6664
    int m_nCenter;                                      // +6676, the style in the middle
    int m_nSlot;                                        // +6680, the style slot being changed
    CGuiExtent m_cOriginExtent;                         // +6684, the background when closed
    CGuiExtent m_cBackgroundExtent;                     // +6700, the background when open
    CGuiExtent m_cStyleExtents[QUICKSELECT_NUM_ICONS];  // +6716, the places of the row
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleSelectQuick2
///////////////////////////////////////////////////////////////////////////////

class CPanelStyleSelectQuick2 : public CGuiPanel
{
public:
    CPanelStyleSelectQuick2(CManagerWarriors* pManager);
    virtual ~CPanelStyleSelectQuick2();
    virtual void Draw(float fElapsed);

    void OnEnter(CGuiControl* pControl, long nParam);
    void OnB(CGuiControl* pControl, long nParam);
    void OnA(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void SetOriginExtent(CGuiExtent cExtent);
    BOOL SetCurrentStyleID(int nStyle);
    void InitData();
    void SortData();
    void PurgeDataList();
    void LoadListBox();
    void ResyncIcons();

    CGuiLabel m_lblTitle;                               // +212
    CGuiListBox m_lbStyles;                             // +708
    CGuiLabel m_lblIcons[QUICKCHANGE_NUM_ICONS];        // +2064
    CGuiLabel m_lblLevels[QUICKCHANGE_NUM_ICONS];       // +4048
    CGuiButton m_btnCancel;                             // +6032
    CGamePause m_cGamePause;                            // +6740
    CExoArrayList<CQuickChangeData*> m_lData;           // +6744
    int m_nSlot;                                        // +6756, the style slot being changed
    BOOL m_bResync;                                      // +6760, ResyncIcons on the next Draw
    BOOL m_bFaded;                                       // +6764, the style selector was faded in
};

#endif

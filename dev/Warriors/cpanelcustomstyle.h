#ifndef _CPANELCUSTOMSTYLE_H_
#define _CPANELCUSTOMSTYLE_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CCustomizeData;

///////////////////////////////////////////////////////////////////////////////
//  CustomStyleData
//
//  A style a new character may begin with (36 bytes).
///////////////////////////////////////////////////////////////////////////////

struct CustomStyleData
{
    CExoString m_sSelectedIcon;             // +0
    CExoString m_sIcon;                     // +12
    int m_nStyle;                           // +24
    BOOL m_bLocked;                          // +28, every character has the style
    int m_nNameStrRef;                      // +32
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCustomStyle
//
//  The combat styles of a character made by the player (4228 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelCustomStyle : public CGuiPanel
{
public:
    CPanelCustomStyle(CManagerWarriors* pManager);
    virtual ~CPanelCustomStyle();
    virtual void SetExtent(const CGuiExtent& cExtent);

    void OnStyleSelect(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnAcceptChar(CGuiControl* pControl, long nParam);
    void OnHelp(CGuiControl* pControl, long nParam);
    void OnA(CGuiControl* pControl, long nParam);
    void OnB(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnX(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam) {}
    void ShowMessage(unsigned int nStrRef);
    void SetDescription(unsigned int nStrRef);
    void PlaceModelView();
    void Sort2DAInfo();
    void SyncControls();
    void PreselectLockedStyles();
    void SetCustomData(CCustomizeData* pCustomData);
    void ClearStyleDataArray();
    void Load2DAInfo();
    void FillStyles();
    void CloseDown();
    void GrabModelView();
    void OnEnterStyle(CGuiControl* pControl, long nParam);
    void OnStyleClicked(CGuiControl* pControl, long nParam);
    void OnY(CGuiControl* pControl, long nParam);
    void UpdateAText();
    void UpdateXText();
    void UpdateYText();

    CGuiLabel m_lblTitle;                   // +212
    CExoArrayList<CGuiButton> m_lButtons;   // +708
    CExoArrayList<CGuiLabel> m_lIcons;      // +720
    CExoArrayList<CustomStyleData*> m_lStyleData;// +732
    CGuiListBox m_lbDesc;                   // +744
    CGuiButton m_btnDone;                   // +2100
    CGuiButton m_btnBack;                   // +2808
    CGuiButton m_btnHelp;                   // +3516
    CCustomizeData* m_pCustomData;          // +4224
};

#endif

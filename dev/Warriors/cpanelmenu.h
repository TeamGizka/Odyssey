#ifndef _CPANELMENU_H_
#define _CPANELMENU_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CRoom;

//
#define MENU_BUTTON_HEIGHT          25

//
//
//
//
//
//

class CPanelMenu : public CGuiPanel
{
public:
    //
    struct CMenuItem
    {
        CMenuItem()
        {
            m_nStrRef = 0;
            m_nHelpStrRef = 0;
        }
        CMenuItem(STRREF nStrRef, STRREF nHelpStrRef)
        {
            m_nStrRef = nStrRef;
            m_nHelpStrRef = nHelpStrRef;
        }
        CMenuItem& operator=(const CMenuItem& cItem)
        {
            STRREF nHelpStrRef = cItem.m_nHelpStrRef;
            m_nStrRef = cItem.m_nStrRef;
            m_nHelpStrRef = nHelpStrRef;
            return *this;
        }
        STRREF m_nStrRef;
        STRREF m_nHelpStrRef;
    };

    CPanelMenu(CManagerWarriors* pManager, BOOL bSkipIntro);
    virtual ~CPanelMenu();
    virtual void PostCreation();
    virtual void Update(float fElapsed);

    void OnQuitCancel(CGuiControl* pControl, long nParam);
    void OnQuitConfirmation(CGuiControl* pControl, long nParam);
    void OnNewGameConfirmation(CGuiControl* pControl, long nParam);
    void StartNewGame();
    void ShowTitleControls(BOOL bShow);
    void OnDiskFullConfirm(CGuiControl* pControl, long nParam);
    CExoString GetRoomToLoad();
    void ReloadRoomParameters();
    void Exit(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void ShowMenu(BOOL bShow, float fDelay);
    void LoadRoom();
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void InitMenuItems();
    void ActivateNextInRing(STRREF nStrRef, int nDirection);
    static void ActivatePanel(STRREF nStrRef, BOOL bActivate);
    BOOL DemosExist();
    static BOOL IsRingPanel(STRREF nStrRef);
    void KioskShowMenu();
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnStartAttractModeButton(CGuiControl* pControl, long nParam);

    static CExoArrayList<CMenuItem> aButtonStrRefPreGame;
    static int m_nLastUsedButtonIndex;

    CGuiLabel m_lblTitle;                   // +212
    CGuiListBox m_lbButtons;                // +708
    CGuiLabel m_lblLegend;                  // +2064
    CGuiLabel m_lblLegends;                 // +2560
    CGuiLabel m_lblHelp;                    // +3056
    CGuiLabel m_lblLogos;                   // +3552
    CGuiLabel m_lblVersion;                 // +4048
    CGui3DSceneView m_cSceneView;           // +4544
    CRoom* m_pRoom;                         // +4700
    BOOL m_bMenuShown;                      // +4704
    BOOL m_bDiskSpaceChecked;               // +4708
    BOOL m_bStartingNewGame;                // +4712
    CResRef m_cListBackground;              // +4716
    BOOL m_bSkipIntro;                      // +4732
};

#endif

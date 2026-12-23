#ifndef __SWGUIMAINMENU_H__
#define __SWGUIMAINMENU_H__

#include "swguidrawable.h"
#include "swguicontrol.h"
#include "swgui.h"
class CSWGuiControl;
class CSWGuiManager;

class CSWGuiMainMenu : public CSWGuiPanel
{
public:
    class CErrorMessageData
    {
    public:
#ifdef _XBOX
        CErrorMessageData()
        {
            m_bHideButtons = FALSE;
            m_bAllowCancel = FALSE;
            m_pCallbackObject = NULL;
            m_pfnCallback = 0;
        }
        CExoString m_sMessage;
        BOOL m_bHideButtons;
        BOOL m_bAllowCancel;
        CSWGuiObject* m_pCallbackObject;
        CSWGuiHandler m_pfnCallback;
#else
        CExoString m_sMessage;
        unsigned char m_aUnmapped08[0x10];
#endif
    };

    CSWGuiMainMenu(CSWGuiManager* pManager);
    virtual ~CSWGuiMainMenu();

#ifndef _XBOX
    virtual void Draw(float fElapsed);
#endif
    virtual void HandleInputEvent(int nEvent, int nState);
    virtual void OnPanelAdded();

    void LoadFromLayout(CSWGuiManager* pManager);
    void OnNewGamePicked(CSWGuiControl* pControl);
    void OnLoadSaveGame(CSWGuiControl* pControl);
    void OnMoviesPicked(CSWGuiControl* pControl);
    void OnOptionsPicked(CSWGuiControl* pControl);
    void OnEnterButton(CSWGuiControl* pControl);
    void OnExitButton(CSWGuiControl* pControl);
    void LaunchDashboard(CSWGuiControl* pControl);
    void OnQuitButtonPressed(CSWGuiControl* pControl);
    void ClearListBox();
    void DeleteModuleList();
#ifdef _XBOX
    void DisplayErrorMessage(const CErrorMessageData& cMessage);

    void DisplayCurrentErrorMessage();
    void HandleErrorMessageExit(CSWGuiControl* pControl);
#endif
    void OnModulePicked(CSWGuiControl* pControl);
    void PopulateModules();
    void OnLoadGamePicked();
    void OnWarpButtonPressed(CSWGuiControl* pControl);

    CSWGuiListBox m_lbModules;
    CExoArrayList<CExoString> m_lstModules;
    int m_nMenuState;
    CExoArrayList<CErrorMessageData> m_lstErrorMessages;
    CSWGui3DSceneView m_view3D;
    CSWGuiButton m_btnNewGame;
    CSWGuiButton m_btnLoadGame;
    CSWGuiButton m_btnMovies;
    CSWGuiButton m_btnOptions;
    CSWGuiButton m_btnCredits;
#ifdef _XBOX
    CSWGuiLabel m_lblWarp;
    CSWGuiLabel m_lblY;
#endif
    CSWGuiLabel m_lblNewContent;
    CSWGuiLabel m_alblBackdrop[2];
#ifndef _XBOX
    CSWGuiButton m_btnExit;
    CSWGuiButton m_btnWarp;
    BOOL m_bReady;
    int m_nDrawCount;
#endif
};

#include "swgui.h"
class CSWGuiManager;

class CSWGuiTitleMovies : public CSWGuiPanel
{
public:

    enum { STRREF_CREDITS = 47918 };

    CSWGuiTitleMovies(CSWGuiManager* pManager);
    virtual ~CSWGuiTitleMovies();
    virtual void HandleInputEvent(int nEvent, int nState);

    void OnMoviePicked(CSWGuiControl* pControl);
    void PopulateMovies();

    CSWGuiListBox m_lbxMovies;
    CSWGuiLabel m_lblTitle;
#ifdef _XBOX
    CSWGuiLabel m_lblBack;
    CSWGuiLabel m_lblA;
    CSWGuiLabel m_lblB;
    CSWGuiLabel m_lblPlayMovie;
#else
    CSWGuiButton m_btnBack;
#endif
    CExoArrayList<CExoString> m_lMovieNames;
};

#endif

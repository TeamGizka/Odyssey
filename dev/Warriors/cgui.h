#ifndef _CGUI_H_
#define _CGUI_H_

///////////////////////////////////////////////////////////////////////////////
//  cgui.h
//
//  The interface manager, the panels it keeps and the mouse.
///////////////////////////////////////////////////////////////////////////////

#include "cpreventgamefromdrawing.h"
#include "cguicontrol.h"
#include "resgff.h"
#include "cinputtypemanager.h"

class CGuiPanel;
class CGuiManager;
class CGuiLayoutLoader;
class CInputTypeManager;
class CActionTrigger;
class CManagerWarriors;

// The size of the screen the layouts are made for.
#define GUI_SCREEN_WIDTH            640
#define GUI_SCREEN_HEIGHT           480

///////////////////////////////////////////////////////////////////////////////
//  CGuiMouseInfo
///////////////////////////////////////////////////////////////////////////////
class CGuiMouseInfo
{
public:
    CGuiMouseInfo();

    void Update(const CActionTrigger* pTrigger);
    void DoMouseEvents();
    static void ReleaseMouse(CGuiObject* pObject);
    void GetGUILocalCoords(CGuiObject* pObject, int& nX, int& nY);
    void ShowMouseCursor();
    void HideMouseCursor();
    void DrawCursor(float);
    int GetMouseTags(CExoString*, int);
    void SetMouseCursorImage(CExoString, int, int);

    static CGuiObject* g_pMouseCapture;

    int m_nX;
    int m_nY;
    unsigned long m_nClickTime;
    int m_nClickCount;
    int m_nLastX;
    int m_nLastY;
    int m_nDeltaX;
    int m_nDeltaY;
    int m_nCursor;
    int GetCursor() const { return m_nCursor; }
    CGuiBorder* m_pCursor;
    CGuiObject* m_pMouseOver;
    union
    {
        struct
        {
            unsigned long m_bLeftClick : 1;
            unsigned long m_bRightClick : 1;
            unsigned long m_bMiddleClick : 1;
            unsigned long m_bDoubleClick : 1;
            unsigned long m_bWheelEvent : 1;
            unsigned long m_bMouseEnter : 1;
            unsigned long m_nMouseFlagsUnused : 26;
        };
        unsigned long m_nMouseEvents;
    };
    union
    {
        struct
        {
            unsigned long m_bLeftRelease : 1;
            unsigned long m_bRightRelease : 1;
            unsigned long m_bMiddleRelease : 1;
            unsigned long m_nReleaseFlagsUnused : 29;
        };
        unsigned long m_nReleaseEvents;
    };
    int m_nButtons;
    int m_nWheel;
    int m_nButtonEvent;
    CExoString* m_psTags;
    int m_nTags;
    int m_nMaxTags;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiPanel
///////////////////////////////////////////////////////////////////////////////
class CGuiPanel : public CGuiObject
{
public:
    CGuiPanel(CGuiManager* pManager);
    virtual ~CGuiPanel();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void SetActiveControl(CGuiControl* pControl, BOOL bPlaySound);
    virtual CGuiPanel* AsCGuiPanel()
    {
        return this;
    }
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void CaptureMouse(CGuiObject* pObject)
    {
        m_pMouseCapture = pObject;
        CGuiMouseInfo::g_pMouseCapture = this;
    }
    virtual void ReleaseMouse(CGuiObject* pObject)
    {
        m_pMouseCapture = NULL;
        CGuiMouseInfo::ReleaseMouse(this);
    }
    virtual CGuiObject* HitCheckMouse(int nX, int nY);
    virtual void PostCreation();
    virtual void Draw(float fElapsed);
    virtual void Update(float fElapsed);
    virtual void OnPanelAdded()
    {
    }
    virtual void OnPanelRemoved()
    {
    }
    virtual void SetVisible(BOOL bVisible);
    virtual BOOL GetVisible()
    {
        return m_bVisible;
    }
    virtual void SetToBeDeleted(BOOL bToBeDeleted)
    {
        m_bToBeDeleted = bToBeDeleted;
        m_nExitState = DELETE_ME;
        StartGameDrawing();
    }
    virtual CExoString GetFullScreenBG();
    virtual void DrawBeforeAllControls(float fElapsed)
    {
    }
    virtual void DrawAfterAllControls(float fElapsed)
    {
    }

    void StartLoadFromLayout(const CResRef& cLayout);
    void StopLoadFromLayout();
    void SetBackground(const CResRef& cBackground);
    void StartGameDrawing();
    void StopGameDrawing();
    void GrabInput();
    void ReleaseInput()
    {
        if (m_pInputTypeManager != NULL)
        {
            delete m_pInputTypeManager;
            m_pInputTypeManager = NULL;
        }
    }
    void ResChangeUpdate();
    CGuiControl* GetControl(int nIndex) { return m_lControls[nIndex]; }
    void ConnectControlMoves();
    void InitControl(CGuiControl& cControl, const CExoString& sTag,
                     BOOL bAdd);
    void AddControl(CGuiControl* pControl);
    void RemoveControl(CGuiControl* pControl);
    void BringControlToFront(CGuiControl* pControl);
    void SendControlToBack(CGuiControl* pControl);
    void AddEvent(int nEvent, CGuiObject* pObject, PFNGUIEVENT pHandler);
    void BringControlForward(CGuiControl* pControl);
    void ClearControls();
    void SendControlBack(CGuiControl* pControl);
    float GetAlpha() { return m_fAlpha; }
    CGuiManager* GetManager()
    {
        return m_pManager;
    }
    CGuiControl* GetActiveControl()
    {
        return m_pActiveControl;
    }
    // PC 0x005335C0
    void CenterPanel()
    {
        CGuiExtent cExtent = m_cExtent;
        cExtent.m_nLeft = (GUI_SCREEN_WIDTH - cExtent.m_nWidth) / 2;
        cExtent.m_nTop = (GUI_SCREEN_HEIGHT - cExtent.m_nHeight) / 2;
        SetExtent(cExtent);
    }
    void SetAlpha(float fAlpha)
    {
        m_fAlpha = max(min(fAlpha, 1.0f), 0.0f);
    }

    void SetDeleteTimer(float fDelay) { m_fDeleteTimer = fDelay; }
    void ClearExitState()
    {
        m_bToBeDeleted = FALSE;
        m_nExitState = 0;
    }
    void SetStopsGameDrawing(BOOL bStopsGameDrawing)
    {
        m_bStopsGameDrawing = bStopsGameDrawing;
        SetVisible(m_bVisible);
    }
    void SetWantsInput(BOOL bWantsInput)
    {
        m_bWantsInput = bWantsInput;
        SetVisible(m_bVisible);
    }
    void SetModal(BOOL bModal)
    {
        m_bModal = bModal;
    }

    // What the manager does with a panel that ends (m_nExitState)
    static const unsigned char LEAVE_ME_ALONE;
    static const unsigned char REMOVE_ME;
    static const unsigned char DELETE_ME;

    CGuiManager* m_pManager;
    CGuiControl* m_pActiveControl;
    CExoArrayList<CGuiControl*> m_lControls;
    CResGFF* m_pLayout;
    CResList m_lLayoutControls;
    unsigned long m_bLoading : 1;
    unsigned long m_bVisible : 1;
    unsigned long m_bModal : 1;
    unsigned long m_bDrawGame : 1;
    unsigned long m_bCenter : 1;
    unsigned long m_bNeedToDraw : 1;
    unsigned long m_bToBeDeleted : 1;
    unsigned long m_nExitState : 2;
    unsigned long m_bGrabsInput : 1;
    unsigned long m_bPassInputToControl : 1;
    unsigned long m_nPanelFlagsUnused : 21;
    unsigned char m_nFullScreenBG;
    float m_fAlpha;
    Vector m_vColor;
    CGuiBorder* m_pBackground;
    char m_nOpenSound;
    CExoArrayList<CGuiControlEvent> m_lEvents;
    float m_fDeleteTimer;
    BOOL m_bDrawControls;
    unsigned int m_nTutorial;
    CGuiEventScheduler m_cEventScheduler;
    CPreventGameFromDrawing* m_pGameDrawBlock;
    BOOL m_bStopsGameDrawing;
    CInputTypeManager* m_pInputTypeManager;
    BOOL m_bWantsInput;
};

#define GUI_FULLSCREEN_BG_COUNT 5

#define GUI_PANEL_FLAG_PUSH_MODAL   1
#define GUI_PANEL_FLAG_MODAL        2

///////////////////////////////////////////////////////////////////////////////
//  CGuiManager
///////////////////////////////////////////////////////////////////////////////
class CGuiManager
{
public:
    CGuiManager();
    virtual CManagerWarriors* AsWarriorsManager()
    {
        return NULL;
    }
    virtual void DeletePanel(CGuiPanel* pPanel)
    {
    }
    virtual void InputEventPassThrough(int nEvent, int nParam)
    {
    }
    virtual void ClearSelfDestroyingPanels()
    {
    }
    ~CGuiManager();

    int LoadGuiSounds();
    void PlayGuiSound(char nSound);
    void DrawPCBG(float fElapsed);
    int GetPosInModalStack(CGuiPanel* pPanel);
    int GetPosInPanelList(CGuiPanel* pPanel);
    BOOL HitCheckMouse(int nX, int nY, CGuiPanel** ppPanel);
    void DetermineNeedToDraw();
    void AddPanel(CGuiPanel* pPanel, int nFlags, BOOL bPlaySound);
    void BringPanelToFront(CGuiPanel* pPanel);
    void SendPanelToBack(CGuiPanel* pPanel);
    int PushModalPanel(CGuiPanel* pPanel);
    CGuiPanel* PopModalPanel();
    BOOL RemovePanel(CGuiPanel* pPanel);
    void UnloadGuiSounds()
    {
        if (m_psGuiSounds != NULL)
        {
            delete[] m_psGuiSounds;
            m_psGuiSounds = NULL;
        }
        m_nGuiSounds = 0;
    }
    void HandleInputEvent(const CActionTrigger* pTrigger);
    void Draw(float fElapsed);
    void BringPanelForward(CGuiPanel* pPanel);
    void ClearPanels();
    void DrawSafeRegion(float fElapsed);
    void GetSafeMargin(int& nX, int& nY);
    void HideAllPanels();
    BOOL IsOnTop(CGuiPanel* pPanel);
    BOOL PanelExists(CGuiPanel* pPanel);
    void SendPanelBack(CGuiPanel* pPanel);
    void ShowAllPanels();
    void Update(float fElapsed);

    static CExoString FULLSCREEN_BGS[GUI_FULLSCREEN_BG_COUNT];
    static CGuiMouseInfo m_MouseInfo;

    int m_nUnused4;
    BOOL m_bNeedToDraw;
    int m_nUnused12;
    short m_nScreenWidth;
    short m_nScreenHeight;
    unsigned char m_nBackgroundPanels;
    unsigned char m_bInputGrabbed;
    CExoString m_sFullScreenBG;
    CGuiLabel* m_pFullScreenBG;
    CGuiControl* m_pControl40;              // +40, not named yet
    CGuiControl* m_pControl44;              // +44, not named yet
    CExoArrayList<CGuiPanel*> m_lPanels;
    CExoArrayList<CGuiPanel*> m_lModalStack;
    CExoString* m_psGuiSounds;
    char m_nGuiSounds;

    // The border of a television picture
    static const unsigned char MARGIN_NTSC_VERTICAL;
    static const unsigned char MARGIN_NTSC_HORIZONTAL;
};

inline CExoString CGuiPanel::GetFullScreenBG()
{
    return CGuiManager::FULLSCREEN_BGS[m_nFullScreenBG];
}

#endif

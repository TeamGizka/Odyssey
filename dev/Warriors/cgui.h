#ifndef _CGUI_H_
#define _CGUI_H_

///////////////////////////////////////////////////////////////////////////////
//  cgui.h
//
//  The interface manager, the panels it keeps and the mouse.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "resgff.h"
class CGuiObject;
class CGuiControl;
class CGuiNavigable;
class CGuiLabel;
class CGuiLabelHilight;
class CGuiButton;
class CGuiButtonToggle;
class CGuiSlider;
class CGuiProgressBar;
class CGuiScrollBar;
class CGuiListBox;
class CGuiLabelScrolling;
class CGuiTreeView;
class CGuiPanel;
class CGuiManager;
class CResGFF;
class CResList;
class CResStruct;

typedef void (CGuiObject::*PFNGUIEVENT)(CGuiControl* pControl, long nParam);

///////////////////////////////////////////////////////////////////////////////
//  Input events of the interface
///////////////////////////////////////////////////////////////////////////////
#define GUIEVENT_NONE               0
#define GUIEVENT_ACTIVATE           5
#define GUIEVENT_BACK               6
#define GUIEVENT_CANCEL             7
#define GUIEVENT_BLACK              8
#define GUIEVENT_MOUSE_CLICK        9
#define GUIEVENT_WHITE              10
#define GUIEVENT_X                  11
#define GUIEVENT_Y                  12
#define GUIEVENT_DOWN               13
#define GUIEVENT_RSTICK_DOWN        14
#define GUIEVENT_LEFT               18
#define GUIEVENT_LTRIGGER           20
#define GUIEVENT_RIGHT              22
#define GUIEVENT_RTRIGGER           24
#define GUIEVENT_UP                 25
#define GUIEVENT_RSTICK_LEFT        19
#define GUIEVENT_RSTICK_RIGHT       23
#define GUIEVENT_RSTICK_UP          26
#define GUIEVENT_ACTIVE_ON          29
#define GUIEVENT_ACTIVE_OFF         30
#define GUIEVENT_MOUSE_ENTER        33
#define GUIEVENT_MOUSE_WHEEL        34
#define GUIEVENT_MOUSE_DOWN         35
#define GUIEVENT_MOUSE_UP           36
#define GUIEVENT_MOUSE_MOVE         37
#define GUIEVENT_MOUSE_MIDDLE_DOWN  37
#define GUIEVENT_MOUSE_MIDDLE_UP    38
#define GUIEVENT_MOUSE_RIGHT_DOWN   39
#define GUIEVENT_MOUSE_RIGHT_UP     40
#define GUIEVENT_MOUSE_FIRST        33
#define GUIEVENT_MOUSE_LAST         40
#define GUIEVENT_SELECT             41
#define GUIEVENT_SELECT_UP          42
#define GUIEVENT_SCROLL_UP          43
#define GUIEVENT_SCROLL_DOWN        44
#define GUIEVENT_SLIDER_CHANGED     45
#define GUIEVENT_PAGE_UP            46
#define GUIEVENT_PAGE_DOWN          47

#define CONTROL_NONE                0
#define CONTROL_LABEL               4
#define CONTROL_LABEL_HILIGHT       5
#define CONTROL_BUTTON              6
#define CONTROL_BUTTON_TOGGLE       7
#define CONTROL_SLIDER              8

#define GUI_NAVIGATE_UP             0
#define GUI_NAVIGATE_LEFT           1
#define GUI_NAVIGATE_DOWN           2
#define GUI_NAVIGATE_RIGHT          3
#define GUI_NAVIGATE_DIRECTIONS     4

#define GUISOUND_NONE               ((char)0xff)

// The control types of the layout that no list has as its item
#define CONTROL_SCROLLBAR           9
#define CONTROL_PROGRESSBAR         10
#define CONTROL_LISTBOX             11

///////////////////////////////////////////////////////////////////////////////
//  CGuiExtent
///////////////////////////////////////////////////////////////////////////////
class CGuiExtent
{
public:

    CGuiExtent()
    {
        m_nLeft = m_nTop = m_nWidth = m_nHeight = 0;
    }

    CGuiExtent(int nLeft, int nTop, int nWidth, int nHeight)
    {
        m_nLeft = nLeft;
        m_nTop = nTop;
        m_nWidth = nWidth;
        m_nHeight = nHeight;
    }

    int Load(CResGFF* pGFF, CResStruct& cStruct);

    static CGuiExtent Intersection(const CGuiExtent& extentFirst,
                                   const CGuiExtent& extentSecond);
    static CGuiExtent Union(const CGuiExtent& extentFirst,
                            const CGuiExtent& extentSecond);

    BOOL Contains(int nX, int nY) const;

    int GetRight() const { return m_nLeft + m_nWidth; }
    int GetBottom() const { return m_nTop + m_nHeight; }

    int m_nLeft;
    int m_nTop;
    int GetTop() const { return m_nTop; }
    int m_nWidth;
    int m_nHeight;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiObject
///////////////////////////////////////////////////////////////////////////////
class CGuiObject
{
public:
    CGuiObject()
        : m_pMouseCapture(NULL), m_pMouseOver(NULL)
    {
    }
    virtual ~CGuiObject()
    {
    }
    virtual void SetExtent(const CGuiExtent& cExtent)
    {
        m_cExtent = cExtent;
    }
    virtual void SetActiveControl(CGuiControl* pControl, BOOL bPlaySound)
    {
    }
    virtual CGuiPanel* AsCGuiPanel()
    {
        return NULL;
    }
    virtual CGuiListBox* AsCGuiListBox()
    {
        return NULL;
    }
    virtual CGuiControl* AsCGuiControl()
    {
        return NULL;
    }
    virtual void HandleInputEvent(int nEvent, long nParam)
    {
    }
    virtual void CaptureMouse(CGuiObject* pObject)
    {
        m_pMouseCapture = pObject;
    }
    // PC 0x0051B5B0
    virtual void ReleaseMouse(CGuiObject* pObject)
    {
        m_pMouseCapture = NULL;
    }
    virtual CGuiObject* HitCheckMouse(int nX, int nY);

    CGuiExtent m_cExtent;
    CGuiObject* m_pMouseCapture;
    CGuiObject* m_pMouseOver;
    CExoString m_sTag;
};

struct CGuiControlEvent
{
    CGuiObject* m_pObject;
    PFNGUIEVENT m_pHandler;
    int m_nEvent;
};
#include "cguieventscheduler.h"
#include "cinputtypemanager.h"

class CGuiBorder;
class CGuiLayoutLoader;
class CInputTypeManager;
class CActionTrigger;
class CManagerWarriors;
class CPreventGameFromDrawing;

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
    virtual CGuiObject* HitCheckMouse(int nLocalX, int nLocalY);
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
    void ReleaseInput();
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
    // Dead code: not in the PC executable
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
    unsigned long m_nTutorial;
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
    void UnloadGuiSounds();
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

    int m_nCursorState;
    BOOL m_bNeedToDraw;
    int m_nDrawCount;
    short m_nScreenWidth;
    short m_nScreenHeight;
    unsigned char m_nBackgroundPanels;
    unsigned char m_bInputGrabbed;
    CExoString m_sFullScreenBG;
    CGuiLabel* m_pFullScreenBG;
    CGuiPanel* m_pSafeRegionPanel;          // +40
    CGuiLabel* m_pSafeRegionBorder;         // +44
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

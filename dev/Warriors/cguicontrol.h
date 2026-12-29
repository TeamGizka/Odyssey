#ifndef _CGUICONTROL_H_
#define _CGUICONTROL_H_

///////////////////////////////////////////////////////////////////////////////
//  cguicontrol.h
//
//  The interface objects and the controls the panels are built of: labels,
//  buttons, toggles, sliders, progress bars, scroll bars, list boxes and the
//  scene view.
///////////////////////////////////////////////////////////////////////////////

#include "cguidrawable.h"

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

///////////////////////////////////////////////////////////////////////////////
//  CGuiControl
///////////////////////////////////////////////////////////////////////////////
class CGuiControl : public CGuiObject
{
public:
    CGuiControl();
    virtual ~CGuiControl();
    virtual CGuiControl* AsCGuiControl()
    {
        return this;
    }
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual CGuiObject* HitCheckMouse(int nX, int nY);
    virtual int GetIdealHeight()
    {
        return m_cExtent.m_nHeight;
    }
    virtual void Draw(float fElapsed);
    virtual void Update(float fElapsed);
    virtual void SetActive(BOOL bActive)
    {
        m_bActive = bActive;
    }
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiNavigable* AsNavigable()
    {
        return NULL;
    }
    virtual CGuiLabel* AsLabel()
    {
        return NULL;
    }
    virtual CGuiLabelHilight* AsLabelHilight()
    {
        return NULL;
    }
    virtual CGuiButton* AsButton()
    {
        return NULL;
    }
    virtual CGuiButtonToggle* AsButtonToggle()
    {
        return NULL;
    }
    virtual CGuiSlider* AsSlider()
    {
        return NULL;
    }
    virtual CGuiProgressBar* AsProgressBar()
    {
        return NULL;
    }
    virtual CGuiScrollBar* AsScrollBar()
    {
        return NULL;
    }
    virtual CGuiListBox* AsListBox()
    {
        return NULL;
    }
    virtual CGuiLabelScrolling* AsLabelScrolling()
    {
        return NULL;
    }
    virtual CGuiTreeView* AsTreeView()
    {
        return NULL;
    }
    virtual CGuiControl* GetNextValidControl(int nDirection)
    {
        return m_bEnabled ? this : NULL;
    }
    virtual void CaptureMouse(CGuiObject* pObject)
    {
        m_pMouseCapture = pObject;
        if (m_pParent != NULL)
        {
            m_pParent->CaptureMouse(this);
        }
    }
    virtual void ReleaseMouse(CGuiObject* pObject)
    {
        m_pMouseCapture = NULL;
        if (m_pParent != NULL)
        {
            m_pParent->ReleaseMouse(this);
        }
    }

    void AddEvent(int nEvent, CGuiObject* pObject, PFNGUIEVENT pHandler);
    int GetEvent(int nEvent, CGuiObject** ppObject, PFNGUIEVENT* ppHandler);
    void Load(CGuiObject* pParent, CResGFF* pGFF, CResStruct& cStruct,
              const CExoString& sName);
    void Load(CGuiObject* pParent, CResGFF* pGFF, CResList& lControls,
              const CExoString& sName);
    int GetEnabled() { return m_bEnabled; }
    void SetEnabledFlag(BOOL bEnabled) { m_bEnabled = bEnabled; }
    // Setters of the mouse flags, names inferred from the members
    void SetIgnoreMouse(BOOL bIgnoreMouse)
    {
        m_bIgnoreMouse = bIgnoreMouse;
        if (bIgnoreMouse)
        {
            m_bMouseClicks = FALSE;
            m_bHilightOnOver = FALSE;
            m_bSelectable = FALSE;
        }
    }
    void SetMouseClicks(BOOL bMouseClicks)
    {
        m_bMouseClicks = bMouseClicks;
        if (bMouseClicks)
        {
            m_bIgnoreMouse = FALSE;
        }
    }
    void SetHilightOnOver(BOOL bHilightOnOver)
    {
        m_bHilightOnOver = bHilightOnOver;
        if (bHilightOnOver)
        {
            m_bSelectable = FALSE;
            m_bIgnoreMouse = FALSE;
        }
    }
    void SetSelectable(BOOL bSelectable)
    {
        m_bSelectable = bSelectable;
        if (bSelectable)
        {
            m_bHilightOnOver = FALSE;
            m_bIgnoreMouse = FALSE;
        }
    }

    int GetUserData()
    {
        return m_nUserData;
    }
    void SetUserData(int nUserData) { m_nUserData = nUserData; }
    void AddEventFade(float fFrom, float fTo, float fStep, float fDuration, float fDelay, GuiEventType nType) { m_cEventScheduler.AddEventFade(fFrom, fTo, fStep, fDuration, fDelay, nType); }
    int GetID() const { return m_nID; }
    CGuiObject* GetParent() { return m_pParent; }
    int GetActive() { return m_bActive; } // name inferred: getter of SetActive
    char GetFocusSound() { return m_nFocusSound; } // name inferred

    CGuiObject* m_pParent;
    CExoArrayList<CGuiControlEvent> m_lEvents;
    unsigned long m_bActive : 1;
    unsigned long m_bEnabled : 1;
    unsigned long m_bIgnoreMouse : 1;
    unsigned long m_bMouseClicks : 1;
    unsigned long m_bHilightOnOver : 1;
    unsigned long m_bSelectable : 1;
    // the other 26 bits of the flags word are never copied or read
    int m_nEvent;
    long m_nEventParam;
    int m_nID;
    char m_nClickSound;
    char m_nFocusSound;
    int m_nUserData;
    int m_b6VertexPoly;
    CGuiEventScheduler m_cEventScheduler;
};

///////////////////////////////////////////////////////////////////////////////
//  CGui3DSceneView
///////////////////////////////////////////////////////////////////////////////
class CGui3DSceneView : public CGuiControl
{
public:
    CGui3DSceneView()
    {
        SetIgnoreMouse(TRUE);
        m_pScene = NULL;
        ResetScene();
    }
    virtual ~CGui3DSceneView()
    {
        if (GetScene() != NULL)
        {
            delete GetScene();
        }
        m_pScene = NULL;
    }
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    void ResetScene();
    CGuiScene* GetScene() { return m_pScene; }
    CGuiScene* m_pScene;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiNavigable
///////////////////////////////////////////////////////////////////////////////
class CGuiNavigable : public CGuiControl
{
public:
    CGuiNavigable();
//
//
//
//
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiNavigable* AsNavigable()
    {
        return this;
    }
    virtual CGuiControl* GetNextValidControl(int nDirection);

    void SetMoveToControl(int nDirection, CGuiControl* pControl);
    int GetMoveToControl(int nDirection);

    CGuiControl* m_apMoveToControl[GUI_NAVIGATE_DIRECTIONS];
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiLabel
///////////////////////////////////////////////////////////////////////////////
class CGuiLabel : public CGuiControl
{
public:
    CGuiLabel()
    {
        SetIgnoreMouse(TRUE);
    }
    void SetText(const CExoString& sText) { m_cText.m_cParams.SetText(sText); }
    CGuiText* GetText() { return &m_cText; }
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiLabel* AsLabel()
    {
        return this;
    }
    void SetEdgeImage(const CResRef& cImage) { m_cBorder.m_cParams.SetEdgeImage(cImage); }
    void SetCornerImage(const CResRef& cImage) { m_cBorder.m_cParams.SetCornerImage(cImage); }
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiTextParams& cText,
                            const CGuiBorderParams& cBorder);
    virtual void Initialize(const CGuiExtent& cExtent, CGuiLabel* pProto);
    CGuiBorder* GetBorder() { return &m_cBorder; }
    CGuiBorder m_cBorder;
    CGuiText m_cText;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiLabelHilight
///////////////////////////////////////////////////////////////////////////////
class CGuiLabelHilight : public CGuiLabel
{
public:
    CGuiBorder* GetHilite() { return &m_cHilite; }
//
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiLabelHilight* AsLabelHilight()
    {
        return this;
    }
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiTextParams& cText,
                            const CGuiBorderParams& cBorder,
                            const CGuiBorderParams& cHilite);
    virtual void Initialize(const CGuiExtent& cExtent,
                            CGuiLabelHilight* pProto);

    CGuiBorder m_cHilite;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiButton
///////////////////////////////////////////////////////////////////////////////
class CGuiButton : public CGuiNavigable
{
public:
    CGuiBorder* GetBorder() { return &m_cBorder; }
    CGuiText* GetText() { return &m_cText; }
//
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiButton* AsButton()
    {
        return this;
    }
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiTextParams& cText,
                            const CGuiBorderParams& cBorder,
                            const CGuiBorderParams& cHilite);
    virtual void Initialize(const CGuiExtent& cExtent, CGuiButton* pProto);
    float GetAlpha() { return m_cBorder.m_cParams.m_fHilightAlpha; }
    void SetAlpha(float fAlpha)
    {
        m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_cText.m_cParams.m_fAlpha = fAlpha;
    }

    CGuiBorder m_cBorder;
    CGuiBorder m_cHilite;
    CGuiText m_cText;
};

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
///////////////////////////////////////////////////////////////////////////////
//  CGuiButtonToggle
///////////////////////////////////////////////////////////////////////////////
class CGuiButtonToggle : public CGuiButton
{
public:
    CGuiButtonToggle();
//
//
//
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiButtonToggle* AsButtonToggle()
    {
        return this;
    }
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiTextParams& cText,
                            const CGuiBorderParams& cBorder,
                            const CGuiBorderParams& cHilite,
                            const CGuiBorderParams& cToggleBorder,
                            const CGuiBorderParams& cToggleHilite);
    virtual void Initialize(const CGuiExtent& cExtent,
                            CGuiButtonToggle* pProto);

    int m_nToggleEvent;
    unsigned long m_bIsSelected : 1;
    unsigned long m_nToggleFlagsUnused : 31;
    CGuiBorder m_cToggleBorder;
    CGuiBorder m_cToggleHilite;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiSlider
///////////////////////////////////////////////////////////////////////////////
class CGuiSlider : public CGuiNavigable
{
public:
    CGuiSlider();
    CGuiBorder* GetBorder() { return &m_cBorder; }
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiSlider* AsSlider()
    {
        return this;
    }
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiBorderParams& cBorder,
                            const CGuiBorderParams& cHilite,
                            const CResRef& cThumb);
    virtual void Initialize(const CGuiExtent& cExtent, CGuiSlider* pProto);

    void SetMaxValue(int nMaxValue);
    void SetCurValue(int nValue);
    int GetMaxValue()
    {
        return m_nMaxValue;
    }
    int GetCurValue()
    {
        return m_nCurValue;
    }
    int GetValueFromPosition(int nPosition);

    int m_nMaxValue;
    int m_nCurValue;
    char m_nSlideSound;
    int m_nDragOffset;
    int m_nDragStartValue;
    CGuiBorder m_cBorder;
    CGuiBorder m_cHilite;
    CGuiImage m_cThumb;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiProgressBar
///////////////////////////////////////////////////////////////////////////////
class CGuiProgressBar : public CGuiControl
{
public:
    CGuiProgressBar();
    CGuiBorder* GetBorder() { return &m_cBorder; }
    CGuiBorder* GetFill() { return &m_cFill; }
//
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiProgressBar* AsProgressBar()
    {
        return this;
    }
    virtual void SetExtent(const CGuiExtent& cExtent, float fFraction);
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiBorderParams& cBorder,
                            const CGuiBorderParams& cFill);
    virtual void Initialize(const CGuiExtent& cExtent,
                            CGuiProgressBar* pProto);

    void SetMaxValue(int nMaxValue);
    void SetCurValue(int nValue, float fTime);

    void SetStartFromLeft(BOOL bStartFromLeft)
    {
        if (m_bStartFromLeft != bStartFromLeft)
        {
            m_bStartFromLeft = bStartFromLeft;
            SetExtent(m_cExtent);
        }
    }

    int m_nMaxValue;
    int m_nCurValue;
    unsigned long m_bStartFromLeft : 1;
    unsigned long m_nProgressFlagsUnused : 31;
    CGuiBorder m_cBorder;
    CGuiBorder m_cFill;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiProgressBarReveal
//
//  The bar that uncovers its fill instead of stretching it.
///////////////////////////////////////////////////////////////////////////////
class CGuiProgressBarReveal : public CGuiProgressBar
{
public:
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    CGuiExtent m_cStartExtent;
};

#define GUI_SCROLLBAR_MIN_THUMB_SIZE 4

///////////////////////////////////////////////////////////////////////////////
//  CGuiScrollBar
///////////////////////////////////////////////////////////////////////////////
class CGuiScrollBar : public CGuiControl
{
public:

    enum ScrollBarPart
    {
        SCROLLBAR_NONE = 0,
        SCROLLBAR_TOP_ARROW = 1,
        SCROLLBAR_BOTTOM_ARROW = 2,
        SCROLLBAR_THUMB = 3,
        SCROLLBAR_BEFORE_THUMB = 4,
        SCROLLBAR_AFTER_THUMB = 5
    };

    CGuiScrollBar();
    BOOL GetTopArrowOn();
    BOOL GetBottomArrowOn();
    CGuiBorder* GetBorder() { return &m_cBorder; }
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Draw(float fElapsed);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiScrollBar* AsScrollBar()
    {
        return this;
    }
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiBorderParams& cBorder,
                            const CResRef& cArrow, const CResRef& cThumb);
    virtual void Initialize(const CGuiExtent& cExtent,
                            CGuiScrollBar* pProto);









    void SetMaxValue(int nMaxValue, unsigned char bScrollOnly = FALSE);
    void SetCurValue(int nValue);
    void SetVisibleValue(int nValue);
    int GetValueFromPosition(int nPosition);

    int m_nMaxValue;
    int m_nCurValue;
    int m_nVisibleValue;
    int m_nTopValue;
    int m_nDragOffset;
    int m_nDragStartValue;
    unsigned long m_bDrawMode : 1;
    unsigned long m_bScrollOnly : 1;
    unsigned long m_nScrollFlagsUnused : 30;
    CGuiBorder m_cBorder;
    CGuiImage m_cThumb;
    CGuiImage m_cArrow;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiListBox
///////////////////////////////////////////////////////////////////////////////
class CGuiListBox : public CGuiNavigable
{
public:

    enum Event
    {
        EVENT_SELECTION_CHANGED = 504,
        EVENT_DOUBLE_CLICK = 505
    };

    CGuiBorder* GetBorder() { return &m_cBorder; }

    struct COrganizationInfo
    {
        short m_nSelectedItem;
        short m_nTopVisibleItem;
        short m_nBottomVisibleItem;
        BOOL m_bTopAnchored;
    };

    CGuiListBox();
    virtual ~CGuiListBox();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void SetActiveControl(CGuiControl* pControl, BOOL bPlaySound)
    {
        SetSelectedControl(pControl, bPlaySound);
    }
    virtual CGuiListBox* AsCGuiListBox()
    {
        return this;
    }
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual CGuiObject* HitCheckMouse(int nX, int nY);
    virtual void Draw(float fElapsed);
    virtual void SetActive(BOOL bActive);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiListBox* AsListBox()
    {
        return this;
    }
    virtual CGuiListBox* AsSWGuiListBox()
    {
        return this;
    }
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiBorderParams& cBorder, int nPadding);
    virtual void Initialize(const CGuiExtent& cExtent, CGuiListBox* pProto);
    virtual void InitializeScrollBar(CGuiExtent& cExtent,
                                     const CGuiBorderParams& cBorder,
                                     const CResRef& sUpArrow,
                                     const CResRef& sDownArrow, BOOL bLeft);

    static void UpdateArrowPulsing(float fElapsed);
    void SetScrollBarExtent(int nWidth, BOOL bUpdate);
    void SetScrollBarOnLeft(BOOL bLeft)
    {
        if (m_bScrollBarOnLeft != bLeft)
        {
            m_bScrollBarOnLeft = bLeft;
            SetScrollBarExtent(m_cScrollBar.m_cExtent.m_nWidth, TRUE);
        }
    }
    int GetNumSegments() // PC 0x0051E7C0
    {
        if (m_cItemExtent.m_nHeight != 0)
        {
            return (int)(m_nItemHeight * m_fScrollStep / m_nVisibleHeight + 0.9999f) -
                   (int)m_fScrollStep + 1;
        }
        return 1;
    }
    BOOL IsOversized() // PC 0x00520720
    {
        return m_nItemHeight + m_nPadding > m_cItemExtent.m_nHeight &&
               m_lItems.GetSize() > 0 && !m_bUnequalItems;
    }
    void OrganizeControls();
    void OrganizeUnequal();
    void OrganizeOversized();
    short GetTopForVisibleUnequal(short nItem);
    int IsControlFullyInView(CGuiControl* pControl);
    void ClearAutoScroll();
    COrganizationInfo GetOrganizationInfo();
    void SetOrganizationInfo(COrganizationInfo cInfo);

    static float m_fArrowAlpha;
    static float m_fArrowAlphaPulseTime;
    static bool m_bArrowAlphaPulseUp;

    CGuiControl* GetControl(int nIndex);
    CGuiControl* GetSelectedControl();
    void ClearItems();
    void ClearItem(int nIndex);
    void SetOwnsItems(BOOL bOwnsItems) { m_bOwnsItems = bOwnsItems; }
    void AddControls(CExoArrayList<CGuiControl*>& lControls, BOOL bOwnsItems,
                     BOOL bRestoreExtents, BOOL bUnequalItems,
                     BOOL bCheckDuplicates);
    void AddControls(CGuiControl** pControls, int nCount, BOOL bOwnsItems,
                     BOOL bRestoreExtents, BOOL bUnequalItems,
                     BOOL bCheckDuplicates);
    void SetSelectedControl(CGuiControl* pControl, BOOL bPlaySound);
    void SetSelectedControl(int nIndex, BOOL bPlaySound);
    void SetClickSelectItems(BOOL bClickSelect);
    int GetSelectedItem()
    {
        return m_nSelectedItem;
    }
    void SetOversizedScrolling()
    {
        m_bShowScrollBar = TRUE;
        m_bItemsOversized = TRUE;
    }
    void SetItemsOversized(BOOL bItemsOversized)
    {
        m_bItemsOversized = bItemsOversized;
    }
    void SetActivateSelection(BOOL bActivateSelection)
    {
        m_bActivateSelection = bActivateSelection;
    }
    int GetNumItems()
    {
        return m_lItems.GetSize();
    }
    void SetTopVisible(short nTopItem, bool bOrganize) // PC 0x00522CB0
    {
        m_nTopVisibleItem = nTopItem;
        if (bOrganize)
        {
            if (IsOversized())
            {
                OrganizeOversized();
            }
            else
            {
                OrganizeControls();
            }
        }
    }
    int GetItemWidth()
    {
        return m_cItemExtent.m_nWidth - 2 * m_nPadding;
    }
    void SetPadding(int nPadding);
    void SetClipItems(BOOL bClipItems) { m_bClipItems = bClipItems; }
    void SetAutoScroll(float fDelay, float fRepeat)
    {
        m_fAutoScrollRepeat = fRepeat;
        m_fAutoScrollDelay = fDelay;
    }
    void SetAutoScrollSpeed(float fSpeed, float fStartSpeed)  // name inferred: the speed twin of SetAutoScroll; the PC CPanelHenchmen ctor stores both speeds through the list box address, no Mac/Android symbol
    {
        m_fAutoScrollStartSpeed = fStartSpeed;
        m_fAutoScrollSpeed = fSpeed;
    }
    void LoadProtoItem(CResGFF* pGFF, CResStruct& cStruct);
    void ReplaceControl(int, CGuiControl*, int);
    void SetupAddedControl(CGuiControl* pControl, int);
    BOOL m_bMouseScrolling;
    BOOL m_bMouseSelecting;
    CGuiBorder m_cBorder;
    CGuiBorder m_cHilite;
    CGuiScrollBar m_cScrollBar;
    CGuiExtent m_cItemExtent;
    CExoArrayList<CGuiControl*> m_lItems;
    CExoArrayList<CGuiExtent> m_lItemExtents;
    int m_nVisibleHeight;
    int m_nItemHeight;
    float m_fScrollStep;
    unsigned long m_bOwnsItems : 1;
    unsigned long m_bRestoreExtents : 1;
    unsigned long m_bOrganizePending : 1;
    unsigned long m_bScrollBarOnLeft : 1;
    unsigned long m_bShowScrollBar : 1;
    unsigned long m_bLooping : 1;
    unsigned long m_bTopAnchored : 1;
    unsigned long m_bUnequalItems : 1;
    unsigned long m_bScrollOnly : 1;
    unsigned long m_bClipItems : 1;
    unsigned long m_bPulseArrows : 1;
    unsigned long m_nCONTROLTYPE : 4;
    unsigned long m_bItemsOversized : 1;
    unsigned long m_bClickSelectItems : 1;
    unsigned long m_bActivateSelection : 1;
    unsigned long m_bHideScrollIcon : 1;
    unsigned long m_bOversizedItems : 1;
    unsigned long m_nListFlagsUnused : 12;
    unsigned char m_nPadding;
    char m_nSelectSound;
    short m_nScrollPosition;
    short m_nVisibleItems;
    short m_nSelectedItem;
    short m_nTopVisibleItem;
    short m_nBottomVisibleItem;
    CGuiControl* m_pProtoItem;
    CGuiControl* GetProtoItem() { return m_pProtoItem; }
    Vector m_vColor;
    float m_fAutoScrollTime;
    float m_fAutoScrollDelay;
    float m_fAutoScrollRepeat;
    float m_fAutoScrollSpeed;
    float m_fAutoScrollStartSpeed;
    float m_fAutoScrollMaxSpeed;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiLabelScrolling
///////////////////////////////////////////////////////////////////////////////
class CGuiLabelScrolling : public CGuiLabel
{
public:
    CGuiLabelScrolling();
    virtual void Draw(float fElapsed);
    virtual CGuiLabelScrolling* AsLabelScrolling()
    {
        return this;
    }
    virtual void SetStrRef(unsigned long nStrRef);
    virtual void SetString(const CExoString& sString);
    // PC 0x005240B0
    virtual void SetViewPort(CGuiExtent& cViewPort)
    {
        m_cViewPort = cViewPort;
    }
    // PC 0x005240E0
    virtual CGuiExtent* GetViewPort()
    {
        return &m_cViewPort;
    }

    void AddEventDONESCROLL(CGuiObject* pObject, PFNGUIEVENT pHandler);
    void OnDoneScroll();

    CGuiExtent m_cViewPort;
    float m_fScrollSpeed;
    float m_fScrollPosition;
    float m_fScrollDelay;
    unsigned int m_nLineHeight;
    int m_nScrollDirection;
    int m_nLines;
    PFNGUIEVENT m_pDoneHandler;
    CGuiObject* m_pDoneObject;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiTreeView
//  A label that opens and closes, with up to eight branches of its own kind.
///////////////////////////////////////////////////////////////////////////////
#define GUI_TREEVIEW_MAX_BRANCHES 8
#define GUI_TREEVIEW_BRANCH_HEIGHT 20
#define GUI_TREEVIEW_IMAGE_SIZE 8
#define GUIEVENT_TREE_EXPAND 31
#define GUIEVENT_TREE_COLLAPSE 32

class CGuiTreeView : public CGuiNavigable
{
public:
    CGuiTreeView();
    virtual ~CGuiTreeView();
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Draw(float fElapsed);
    virtual void SetActive(BOOL bActive);
    virtual void Load(CResGFF* pGFF, CResStruct& cStruct);
    virtual CGuiTreeView* AsTreeView()
    {
        return this;
    }
    virtual void InitializeRoot(CGuiLabelHilight* pProto);
    virtual void Initialize(const CGuiExtent& cExtent,
                            const CGuiTextParams& cText,
                            const CGuiBorderParams& cBorder);
    virtual void Initialize(const CGuiExtent& cExtent,
                            CGuiLabelHilight* pProto);

    CGuiTreeView* GetTreeRoot();
    void FinalizeTree();
    void OrganizeTree();
    int OrganizeTree(int nTop, int nDepth);
    BOOL AddBranch(CGuiTreeView* pBranch, unsigned long nStrRef);
    BOOL AddBranch(CGuiTreeView* pBranch, CExoLocString& lsText);
    void SetCollapsed(BOOL bCollapsed);
    CGuiTreeView* GetBranch(int nBranch);
    int GetDepth();
    void SetNextActiveBranch(int nDirection);
    CGuiTreeView* GetActiveBranch();
    CGuiLabelHilight* GetLabel() { return &m_cLabel; }
    CGuiBorder* GetBorder() { return m_cLabel.GetBorder(); }

    int m_nNumBranches;
    int m_nBranchIndex;
    unsigned int m_nSeparatorStrRef;
    CGuiTreeView* m_pBranches[GUI_TREEVIEW_MAX_BRANCHES];
    CGuiTreeView* m_pParentBranch;
    CGuiLabelHilight* m_pProto;
    CGuiLabelHilight m_cLabel;
    CResRef m_cCollapsedImage;
    CResRef m_cExpandedImage;
    CGuiImage m_cCollapsed;
    CGuiImage m_cExpanded;
    BOOL m_bCollapsed;
    BOOL m_bCanCollapse;
    BOOL m_bHideRoot;
    CGuiExtent m_cViewPort;
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiIconTextButton
//  A button with an icon before its text: the icon's frame, the frame of the
//  chosen button and the icon itself.
///////////////////////////////////////////////////////////////////////////////
class CGuiIconTextButton : public CGuiButton
{
public:
    CGuiIconTextButton();
    virtual ~CGuiIconTextButton();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Initialize(const CGuiExtent& cExtent, const CGuiTextParams& cText,
                            const CGuiBorderParams& cBorder, const CGuiBorderParams& cHilite)
    {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        EXOASSERTMSG(FALSE, "CGuiIconTextLabel::Initialize - don't call this");
    }
    virtual void Initialize(const CGuiExtent& cExtent, CGuiButton* pProto)
    { EXOASSERTMSG(FALSE, "CGuiInGameItemEntry::Initialize - don't call this"); }
    virtual void Initialize(CGuiText& cText, CGuiBorder& cBorder,
                            CGuiBorder& cHilite, int nWidth, int nHeight,
                            BOOL bPulsing);

    void InitializeIcon(CExoString sIcon, CExoString sIconHilite, BOOL bPulsing);
    void InitializeIcon(CResRef cIconImage, CResRef cIconHilite, CResRef cIcon,
                        BOOL bPulsing, int nFillMode);
    BOOL IsDimmed();
    void SetDimmed(BOOL bDimmed);

    CGuiBorder m_cIcon;                     // +708
    CGuiBorder m_cIconHilite;               // +904
    CGuiBorder m_cIconImage;                // +1100
    BOOL m_bFixedIconSize;                   // +1296
};

#endif

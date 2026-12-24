#ifndef __SWGUI_H__
#define __SWGUI_H__

#ifndef SWGUI_PCVIRTUAL
#ifdef _XBOX
#define SWGUI_PCVIRTUAL
#else
#define SWGUI_PCVIRTUAL virtual
#endif
#endif

#define SWGUI_PANEL_FLAG_PUSH_MODAL 1
#define SWGUI_PANEL_FLAG_MODAL 2
#define SWGUI_PANEL_FLAG_OVERLAY 4

class CSWGuiPanel;
class CSWGuiManager;
class CSWGuiMessageBox;
struct CSWGuiTimedControl;
class CSWGuiInterfaceAction;
class CSWCCreature;
class CSWCObject;
typedef void (CSWCObject::*PFNMENUACTION)(unsigned long, CSWCCreature*);
#include "swguicontrol.h"
class CAurObject;
class CClientExoAppInternal;
class CRes;
class CResRef;
class CSWGuiControl;
class CSWGuiExtent;
class CSWGuiObject;
class CSWGuiScene;
class CSWGuiToolTipPanel;
class CExoSoundSource;
#include "resgff.h"

enum SWGuiInputEvent
{
    GUIEVENT_MOUSE_ENTER = 0,
    GUIEVENT_MOUSE_EXIT = 1,

    GUIEVENT_A_BUTTON = 39,
    GUIEVENT_B_BUTTON = 40,
    GUIEVENT_X_BUTTON = 41,
    GUIEVENT_Y_BUTTON = 42,
    GUIEVENT_BLACK_BUTTON = 43,
    GUIEVENT_WHITE_BUTTON = 44,
    GUIEVENT_START_BUTTON = 45,
    GUIEVENT_BACK_BUTTON = 46,
    GUIEVENT_DPAD_LEFT = 47,
    GUIEVENT_DPAD_RIGHT = 48,
    GUIEVENT_DPAD_UP = 49,
    GUIEVENT_DPAD_DOWN = 50,
    GUIEVENT_LEFT_TRIGGER = 53,
    GUIEVENT_RIGHT_TRIGGER = 54,
    GUIEVENT_RIGHT_STICK_UP = 57,
    GUIEVENT_RIGHT_STICK_DOWN = 58,
    GUIEVENT_RIGHT_STICK_LEFT = 59,
    GUIEVENT_RIGHT_STICK_RIGHT = 60,
    GUIEVENT_LEFT_STICK_UP = 61,
    GUIEVENT_LEFT_STICK_DOWN = 62,
    GUIEVENT_LEFT_STICK_LEFT = 63,
    GUIEVENT_LEFT_STICK_RIGHT = 64,

    GUIEVENT_RIGHT_CLICK = 68,

    GUIEVENT_NEXT_CHARACTER = 206,
    GUIEVENT_SOLO = 207,
    GUIEVENT_MENU_EQUIPMENT = 209,
    GUIEVENT_MENU_INVENTORY = 210,
    GUIEVENT_MENU_CHARACTER = 211,
    GUIEVENT_MENU_ABILITIES = 212,
    GUIEVENT_MENU_MESSAGES = 213,
    GUIEVENT_MENU_JOURNAL = 214,
    GUIEVENT_MENU_MAP = 215,
    GUIEVENT_MENU_OPTIONS = 216,
    GUIEVENT_EXIT = 223,
    GUIEVENT_CLEAR_ALL = 240,
    GUIEVENT_PAUSE = 241,
    GUIEVENT_PREVIOUS_MENU = 243,
    GUIEVENT_NEXT_MENU = 244,
    GUIEVENT_CLEAR_ONE = 245,
    GUIEVENT_STEALTH = 264,
    GUIEVENT_SWITCH_WEAPONS = 265,

    GUIEVENT_MOUSE_WHEEL_UP = 500,
    GUIEVENT_MOUSE_WHEEL_DOWN = 501,

    GUIEVENT_SCROLLBAR_UP = 507,
    GUIEVENT_SCROLLBAR_DOWN = 508,
    GUIEVENT_SCROLLBAR_PAGE_UP = 509,
    GUIEVENT_SCROLLBAR_PAGE_DOWN = 510
};

#define GUIEVENT_LEFT_STICK_Y 51
#define GUIEVENT_LEFT_STICK_X 52
#define GUIEVENT_RIGHT_STICK_Y 55
#define GUIEVENT_RIGHT_STICK_X 56

#define GUIEVENT_KEY_ESCAPE 180
#define GUIEVENT_KEY_RETURN 181
#define GUIEVENT_KEY_UP 182
#define GUIEVENT_KEY_DOWN 183
#define GUIEVENT_KEY_LEFT 184
#define GUIEVENT_KEY_RIGHT 185
#define GUIEVENT_KEY_NUMPADENTER 187

#define GUIEVENT_ACTIVATE_LEFT_ACTION 226
#define GUIEVENT_ACTIVATE_MIDDLE_ACTION 228
#define GUIEVENT_ACTIVATE_RIGHT_ACTION 230
#define GUIEVENT_ACTIVATE_FRIENDLY_POWER 232
#define GUIEVENT_ACTIVATE_MEDICAL_ITEM 234
#define GUIEVENT_ACTIVATE_MINE 236
#define GUIEVENT_ACTIVATE_NON_MEDICAL_ITEM 238
#define GUIEVENT_ACTION_MENU_UP 248
#define GUIEVENT_ACTION_MENU_DOWN 249

#define GUIEVENT_DIALOG_SKIP 505

class CSWGuiPanel : public CSWGuiObject
{
public:

    enum { EXITSTATE_REMOVE = 1, EXITSTATE_DELETE = 2 };

    CSWGuiPanel(CSWGuiManager* pManager);
    virtual ~CSWGuiPanel();

    virtual void SetExtent(const CSWGuiExtent& cExtent);
    virtual void SetActiveControl(CSWGuiControl* pControl, BOOL bPlaySound);
    // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual CSWGuiPanel* AsSWGuiPanel()
    {
        return this;
    }

    virtual void Draw(float fElapsed);
    // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    virtual void Update(float fElapsed)
    {
    }

    virtual void HandleInputEvent(int nEvent, int nState);
    virtual CSWGuiControl* HitCheckMouse(int nX, int nY);
    SWGUI_PCVIRTUAL CSWGuiControl* GetActiveControl()
    {
        return m_pActiveControl;
    }
    virtual void OnPanelAdded();
    virtual void OnPanelRemoved();
    SWGUI_PCVIRTUAL void OnAButtonPressed(CSWGuiControl* pControl)  // PC 0x0040B890 GOG 0x0040B850
    {
        return HandleInputEvent(GUIEVENT_A_BUTTON, 1);
    }
    SWGUI_PCVIRTUAL void OnBButtonPressed(CSWGuiControl* pControl)  // PC 0x0040B8A0 GOG 0x0040B860
    {
        return HandleInputEvent(GUIEVENT_B_BUTTON, 1);
    }
    SWGUI_PCVIRTUAL void OnXButtonPressed(CSWGuiControl* pControl)  // PC 0x0040B8B0 GOG 0x0040B870
    {
        return HandleInputEvent(GUIEVENT_X_BUTTON, 1);
    }
    SWGUI_PCVIRTUAL void OnYButtonPressed(CSWGuiControl* pControl)  // PC 0x0040B8C0 GOG 0x0040B880
    {
        return HandleInputEvent(GUIEVENT_Y_BUTTON, 1);
    }
    SWGUI_PCVIRTUAL void OnBlackButtonPressed(CSWGuiControl* pControl)  // PC 0x0040B8D0 GOG 0x0040B890
    {
        return HandleInputEvent(GUIEVENT_BLACK_BUTTON, 1);
    }
    SWGUI_PCVIRTUAL CExoString GetFullScreenBG();
    SWGUI_PCVIRTUAL void ResetFont();

    void SetVisible(BOOL bVisible);

    CSWGuiManager* GetManager()
    {
        return m_pManager;
    }
    void SetAlpha(float fAlpha)  // PC 0x00404B70 GOG 0x00404B70
    {
        m_fAlpha = max(min(fAlpha, 1.0f), 0.0f);
    }
    void SetBackground(const CResRef& cBackground);
    void CenterPanel();
    void ConnectControlMoves();
    void GetExtentAccountingForPanelOffset(CSWGuiExtent* pExtent);
#ifndef _XBOX
    void GetLocalMouseCoords(int* pnX, int* pnY);
#endif
    void AddControl(CSWGuiControl* pControl);
    CSWGuiControl* GetControl(int nIndex);
    void SetToBeRemoved(BOOL bToBeRemoved)  // PC 0x00639690 GOG 0x00639590 Xbox 0x0001B3F0
    {
        m_bDeferredRemoval = bToBeRemoved;
        if (m_nExitState != EXITSTATE_DELETE)
        {
            m_nExitState = EXITSTATE_REMOVE;
        }
    }
    void StartLoadFromLayout(const CResRef& cLayout, BOOL bScalePosition = TRUE, BOOL bScaleSize = TRUE);
    void StopLoadFromLayout();
    void InitControl(CSWGuiControl& cControl, const CExoString& sName,
                     BOOL bRequired, BOOL bScale = TRUE);

#ifndef _XBOX
    BOOL m_bUseFont;
#endif
    CSWGuiManager* m_pManager;
    CSWGuiControl* m_pActiveControl;
    CExoArrayList<CSWGuiControl*> m_lControls;
    CResGFF* m_pLayout;
    CResList m_lLayoutControls;
#ifndef _XBOX
    unsigned long m_bPositioned : 1;
#endif
    unsigned long m_bLoadingLayout : 1;
    unsigned long m_bVisible : 1;
    unsigned long m_bModal : 1;
    unsigned long m_bCenterHorizontal : 1;
    unsigned long m_bCenterVertical : 1;
    unsigned long m_bNeedsDraw : 1;
    unsigned long m_bDeferredRemoval : 1;
    unsigned long m_nExitState : 2;
    unsigned long : 21;
#ifndef _XBOX
    unsigned char m_nBackground;
#endif
    float m_fAlpha;
    Vector m_vColor;
    CSWGuiBorder* m_pBorder;
    char m_nOpenSound;
    void BringControlForward(CSWGuiControl*);
    void BringControlToFront(CSWGuiControl*);
    void ClearControls();
    void RemoveControl(CSWGuiControl*);
    void SendControlBack(CSWGuiControl*);
    void SendControlToBack(CSWGuiControl*);
};

class CSWGuiDynamic : public CSWGuiPanel
{
public:
    CSWGuiDynamic(CSWGuiManager* pManager, const CResRef& cLayout);
    virtual ~CSWGuiDynamic();
};

class CSWGuiManager
{
public:

    void ClearPanels()
    {
        m_lPanels = CExoArrayList<CSWGuiPanel*>();
    }
    static CExoString FULLSCREEN_BGS[5];

    enum { SAFE_MARGIN_X = 48, SAFE_MARGIN_Y = 36 };

    enum { CURSOR_DEFAULT = 1, CURSOR_UNSELECTED_TARGET = 45 };

    static const char SOUND_ACTION_CHANGE = 7;
    static const unsigned long DIRECTION_CHANGE_DELAY = 150;
    enum
    {
        MOUSECAPTURE_LEFT = 1,
        GUISOUND_CLICKED_DEFAULT = 0,
        GUISOUND_ENTERED_DEFAULT = 1,
        GUISOUND_ERROR_DEFAULT = 2,
        GUISOUND_CHECKBOX_CHECK = 3,
        GUISOUND_FULLSCREEN_PANEL_ADDED = 4,
        GUISOUND_FULLSCREEN_PANEL_REMOVED = 5,
        GUISOUND_ACTION_MENU_USE = 6,
        GUISOUND_ACTION_MENU_SCROLL = 7,
        GUISOUND_ACTION_MENU_QUEUE = 8,
        GUISOUND_INVENTORY_ADD = 9,
        GUISOUND_INVENTORY_SELECT = 10,
        GUISOUND_INVENTORY_DROP = 11,
        GUISOUND_LEVEL_UP_NOTIFY = 12,
        GUISOUND_QUEST_NEW_NOTIFY = 13,
        GUISOUND_QUEST_COMPLETE_NOTIFY = 14,
        GUISOUND_PROMPT = 15,
        GUISOUND_UPGRADE = 16,
        GUISOUND_DARKSIDE = 17,
        GUISOUND_LIGHTSIDE = 18
    };

    static Vector DISABLED_TEXT;
    static Vector COLOR_YELLOW;

    void PlayGuiSound(char nSound);
    CSWGuiPanel* PopModalPanel();
    void AddPanel(CSWGuiPanel* pPanel, int nFlags, BOOL bPlaySound);
    BOOL PanelExists(CSWGuiPanel* pPanel);
    BOOL IsOnTop(CSWGuiPanel* pPanel);
    BOOL RemovePanel(CSWGuiPanel* pPanel);
#ifndef _XBOX
    void ReleaseMouse(CSWGuiObject* pObject);
#endif

#ifndef _XBOX
    int m_nMouseX;
    int m_nMouseY;
    CSWGuiControl* m_pMouseOverControl;
    int m_nMouseCaptureType;
    CSWGuiObject* m_pMouseCapture;
#endif

#ifndef _XBOX
    CSWGuiControl* m_pLastMouseOverControl;
    CSWGuiEditbox* m_pKeyFocus;
    unsigned long m_bLeftMouseDown : 1;
    unsigned long m_bRightMouseDown : 1;
    unsigned long m_bCursorCentered : 1;
    unsigned long m_bToolTipShown : 1;
    CSWGuiScene* m_pMouseScene;
    CAurObject* m_pMouseCursor;
    CResRef m_resCursor;
    int m_nMouseCursor;
    CSWGuiToolTipPanel* m_pToolTipPanel;
    CSWGuiControl* m_pToolTipControl;
    float m_fToolTipTimer;
    float m_fToolTipDelay;
    BOOL m_bToolTipDisabled;
    CSWGuiControl* m_pToolTipDisabledControl;
    CSWGuiControl* m_pDragControl;
    int m_nOldMouseX;
    int m_nOldMouseY;
#endif
    float m_fGuiScale;
    unsigned long m_nLastKeyTime;
    int m_nLastInputEvent;
    short m_nWidth;
    short m_nHeight;
    unsigned char m_nBackgroundPanels;
    unsigned char m_nLastDirection;
#ifndef _XBOX
    CExoString m_sBackground;
    CSWGuiLabel* m_pPCBackground;
#endif
    CSWGuiPanel* m_pSafeRegionPanel;
    CSWGuiLabel* m_pSafeRegionBorder;
    CExoArrayList<CSWGuiPanel*> m_lPanels;
    CExoArrayList<CSWGuiPanel*> m_lModalPanels;
    CExoSoundSource** m_apGuiSounds;
    char m_nGuiSounds;
#ifndef _XBOX
    void ShowSoftwareMouse();
#endif
    void HideSoftwareMouse();
#ifndef _XBOX
    void DeactivateSoftwareMouse();
#endif
#ifndef _XBOX
    void SetSoftwareMouseCursor(int nCursor, BOOL bCentered, BOOL bForce);
#endif
#ifndef _XBOX
    int HandleLMouseDown(BOOL bDown);
#endif
#ifndef _XBOX
    int HandleRMouseDown();
#endif
#ifndef _XBOX
    BOOL HandleRMouseUp();
#endif
#ifndef _XBOX
    void UpdateAllFonts();
#endif
    static CExoString GetScreenResolutionString(unsigned long nWidth,
                                                unsigned long nHeight);
    int HitCheckMouse(int nX, int nY, CSWGuiPanel** ppPanel,
                      CSWGuiControl** ppControl, BOOL bModalOnly);
    CSWGuiManager();
    ~CSWGuiManager();
    int LoadGuiSounds();
    void UnloadGuiSounds();
#ifndef _XBOX
    BOOL HandleLMouseUp();
#endif
#ifndef _XBOX
    void CaptureMouse(CSWGuiObject* pObject, int nType);
#endif
#ifndef _XBOX
    int ActivateSoftwareMouse();
#endif
#ifndef _XBOX
    void ChangeToolTipText(const CExoString& sText);
#endif
#ifndef _XBOX
    void ReloadPanels(int nWidth, int nHeight);
#endif
#ifndef _XBOX
    void ReloadToolTipPanel();
#endif
#ifndef _XBOX
    void StoreCurrentMousePosition();
#endif
    void GetSafeMargin(int& nX, int& nY);
    int GetPosInModalStack(CSWGuiPanel* pPanel);
    int GetPosInPanelList(CSWGuiPanel* pPanel);
    void DetermineNeedToDraw();
#ifndef _XBOX
    void DrawPCBG(float fElapsed);
#endif
    int HandleKeyPress(int nKey);
#ifndef _XBOX
    CSWGuiControl* UpdateMouseOverControl();
#endif
    void GetUpdatedFontName(char* sFont);
#ifndef _XBOX
    void DisplayToolTip(const CExoString& sText);
#endif
#ifndef _XBOX
    void ResetToolTipTimer();
#endif
#ifndef _XBOX
    void SetTemporarilyDisableToolTip(BOOL bDisable);
#endif
    void SendPanelToBack(CSWGuiPanel* pPanel);
    int PushModalPanel(CSWGuiPanel* pPanel);
    void SetSize(int nWidth, int nHeight);
    void DrawSafeRegion(float fElapsed);
    void HideAllPanels();
#ifndef _XBOX
    void RemoveToolTip();
#endif
#ifndef _XBOX
    void HandleMouseMove(int nX, int nY);
#endif
#ifndef _XBOX
    int HandleZMouse(int nDelta);
#endif
#ifndef _XBOX
    void MoveMouseToPosition(int nX, int nY);
#endif
#ifndef _XBOX
    void RestoreOldMousePosition();
#endif
    void HandleInputEvent(int nEvent, int nState);
    void Draw(float fElapsed);
    void Update(float fElapsed);
    void SetGuiScale(float fScale);
    void StoreMouseForMouseTeleportingToButtons();
    void RestoreMouseForMouseTeleportingToButtons();
    void BringPanelForward(CSWGuiPanel*);
    void BringPanelToFront(CSWGuiPanel*);
    void SendPanelBack(CSWGuiPanel*);
    void ShowAllPanels();
};

#define SWGUI_MESSAGEEVENT_OK 502
#define SWGUI_MESSAGEEVENT_CANCEL 503

class CSWGuiMessageBox : public CSWGuiPanel
{
public:
    CSWGuiMessageBox(CSWGuiManager* pManager);
    CSWGuiMessageBox(CSWGuiManager* pManager, int nStyle);
    virtual void SetMessage(CExoString sMessage);
    virtual void SetMessage(unsigned long nStrRef);
    virtual void SetOkButtonMessage(unsigned long nStrRef);
    virtual void SetCancelButtonMessage(unsigned long nStrRef);
    virtual void HideButtons();
    virtual void ResetButtonMessage();
    virtual void HandleInputEvent(int nEvent, int nState);
    virtual void OnPanelAdded();
    virtual void OnPanelRemoved();

    void SetAllowCancel(BOOL bAllowCancel);
    void SetIcon(const CResRef& cIcon);
    void SetCallback(CSWGuiObject* pObject, CSWGuiHandler pHandler,
                    CSWGuiControl* pControl);
    void UpdateControls();
    void AddMessageLabel();
    void FixMessageLabel();
    void SetMessageColors(Vector vBorderColor, Vector vTextColor);
#ifndef _XBOX
    void OnOkButtonPressed(CSWGuiControl* pControl); void OnCancelButtonPressed(CSWGuiControl* pControl);
#else
    void DisplayLoadError(unsigned long nStrRef); void OnLoadError(CSWGuiControl* pControl);
#endif
    void OnDeath(CSWGuiControl* pControl); void DisplayDeathMessage();

    unsigned long m_bAccepted : 1;
    unsigned long m_bAllowCancel : 1;
    unsigned long m_bShowButtons : 1;
    unsigned long m_bHideButtons : 1;
    unsigned long m_bHasIcon : 1;
    CSWGuiHandler m_pCallback;
    CSWGuiObject* m_pCallbackObject;
    CSWGuiControl* m_pCallbackControl;
    CSWGuiLabel m_lblMessage;
    CSWGuiLabel m_lblIcon;
#ifdef _XBOX
    CSWGuiLabel m_lblA;
    CSWGuiLabel m_lblB;
    CSWGuiLabel m_lblOk;
    CSWGuiLabel m_lblCancel;
    CSWGuiLabel m_lblRAnalog;
#else
    CSWGuiButton m_btnOk;
    CSWGuiButton m_btnCancel;
#endif
    CSWGuiListBox m_lbMessage;
    CSWGuiExtent m_cPanelExtent;
    CSWGuiExtent m_cMessageExtent;
#ifdef _XBOX

    int m_nLblABottomOffset;
    int m_nLblBBottomOffset;
    int m_nLblRAnalogRightOffset;
#endif
    int m_nPreviousInputClass;
    int m_nStyle;
#ifndef _XBOX
    BOOL m_bFocusOk;
#endif
    BOOL m_bPausedGame;
    void SetAllowDismissal(int);
};

struct CSWGuiTimedControl
{
public:
    CSWGuiControl* m_pControl;
    float m_fTimeLeft;
};

#ifndef _XBOX
#pragma pack(push, 4)
#endif
class CSWGuiInterfaceAction
{
public:

    static const int INVALID_ACTION = -1;

    enum Action
    {

        ACTION_DIALOG = 1002,
        ACTION_OPEN_DOOR = 1010,
        ACTION_SECURITY = 1011,
        ACTION_DISABLE_MINE = 1012,
        ACTION_BASH = 1013,
        ACTION_USE_PLACEABLE = 1015,
        ACTION_RECOVER_MINE = 1026,
        ACTION_NO_ACTION = 1028
    };

    static const unsigned long SPELL_ACTION_MASK = 0x20000000;

    static const unsigned long FEAT_ACTION_MASK = 0x10000000;

    enum { STRREF_SELF = 38005 };
    enum DisabledReason
    {
        DISABLED_REASON_NONE = 0,
        DISABLED_REASON_FORCE_POINTS = 1,
        DISABLED_REASON_FORBIDDEN_ITEM = 2,
        DISABLED_REASON_REQUIRED_ITEM = 3,
        DISABLED_REASON_RANGE = 4,

        DISABLED_REASON_FULL_HEALTH = 5,
        DISABLED_REASON_DEAD = 6,
        DISABLED_REASON_HIT_POINTS = 7
    };

    enum { STRREF_ATTACK = 375 };
    enum { ACTION_ATTACK = 1003 };
    // PC 0x0050B780 GOG 0x0050B7E0
    CSWGuiInterfaceAction()
    {
        Clear();
    }
    void Clear();

    CExoString m_sName;
    int m_nAction;
    PFNMENUACTION m_pfnAction;
    OBJECT_ID m_oidTarget;
    CResRef m_resIcon;
    unsigned long m_bEnabled : 1;
    unsigned long m_nDisabledReason : 4;

    unsigned long : 27;
#ifdef _XBOX
    unsigned char m_bRevertActionBar;
#else
    int m_nStackSize;
    unsigned char m_bRevertActionBar;
#endif
};
#ifndef _XBOX
#pragma pack(pop)
#endif

#include "swguiskillflowchart.h"
#include "swguicontrol.h"
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "swguidrawable.h"

class CSWGuiControl;
class CSWGuiPanel;
class CSWGuiObject;
class CSWGuiButtonToggle;

class CSWGuiManager;

#include "swguicontrol.h"
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "swguidrawable.h"

class CSWGuiManager;
class CSWGuiControl;
class CSWGuiObject;

class CSWGuiText;
#include "swguiskillflowchart.h"
#include "swgui.h"
#include "swguicontrol.h"
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "swguidrawable.h"
#include "resgff.h"

class CSWGuiControl;
class CSWGuiPanel;
class CSWGuiObject;

class CSWGuiManager;
class CSWGuiNavigable;
class CSWGuiListBox;

class CSWGuiListBox;

class CSWGuiBorder;
class CSWGuiToolTipPanel;
class CAurObject;
class CExoSoundSource;

class CSWGuiToolTipPanel : public CSWGuiPanel
{
public:
    CSWGuiToolTipPanel(CSWGuiManager* pManager);

    void SetToolTipText(const CExoString& sText);
#ifndef _XBOX
    void PositionToolTip();
#endif

    CSWGuiLabel m_lblToolTip;
};

extern BOOL g_bDrawSafeRegion;

#define PC_BACKGROUND_SUFFIX_COMPUTER 4

#define PC_BACKGROUND_SUFFIX_PAZAAK 2
extern char* g_asMouseCursorNames[];
extern unsigned long g_nGUIWidth;
extern unsigned long g_nGUIHeight;

#endif

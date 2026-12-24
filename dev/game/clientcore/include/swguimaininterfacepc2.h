#ifndef __SWGUIMAININTERFACEPC2_H__
#define __SWGUIMAININTERFACEPC2_H__

#include "swguicontrol.h"
#include "swgui.h"
#include "swguiingamecharacter.h"
#include "guiingame.h"
class CResRef;
class CSWCCreature;
class CSWCObject;
class CSWGuiControl;
class CSWGuiExtent;
class CSWGuiManager;
class CSWGuiMainInterfaceChar;
class CSWGuiMainInterface;
class CAurGUIImageInternal;

enum CSWGuiMainInterfaceStatusEffectFlags
{
    STATUS_EFFECT_ENABLED = 2,
    STATUS_EFFECT_DISPLAYED = 1
};

struct CSWGuiControlFlags
{
#ifdef _XBOX
    unsigned long m_bTargetChanged : 1;
#endif
    unsigned long m_bAttackJustQueued : 1;
    unsigned long m_bEnabled : 1;
#ifdef _XBOX
    unsigned long m_nMuzzleFlashState : 29;
#else
    unsigned long m_nMuzzleFlashState : 30;
#endif
};
class CSWSCombatRound;
class CSWSCombatRoundAction;
class CSWSObjectActionNode;
class Vector;

#ifndef _XBOX
class CSWGuiCharButton : public CSWGuiButton
{
public:
    CSWGuiMainInterfaceChar* m_pCharacter;
    CExoString m_sToolTipText;

    enum ToolTipStringRef
    {
        STRREF_FORCE = 1060,
        STRREF_VITALITY = 1061,
        STRREF_LEVEL = 32154,
        STRREF_XP_NEEDED = 109865
    };
    void SetCharPointer(CSWGuiMainInterfaceChar* pCharacter);
    void UpdateToolTipText();
    SWGUI_PCVIRTUAL BOOL DisplayToolTip();
    virtual void Draw(float);
};
#endif

#ifdef _XBOX
class CSWGuiCharBar : public CSWGuiProgressBar
{
public:
    CSWGuiExtent m_cStartExtent; virtual void SetExtent(const CSWGuiExtent& cExtent); virtual void Draw(float fElapsed);
};
#endif

#define SWGUI_FLOATY_TEXT_MAX_LINES 5

class CSWGuiFloatyText : public CSWGuiBlackenedLabel
{
public:
    float m_fTimeLeft;
    float m_fDuration;
    OBJECT_ID m_oidObject;
    unsigned char m_bActive;
    short m_nScreenX;
    short m_nScreenY;
    void CreateEntry(OBJECT_ID, CExoString const&, Vector const&, float);
    BOOL IncrementPosition();
    virtual void Update(float);

    static CSWGuiMainInterface* m_pMainInterface;
};

class CSWGuiMainInterfaceAction
{
public:

    enum ToolTipStringRef
    {
        STRREF_ACTION_MENU_UP = 48784,
        STRREF_ACTION_MENU_DOWN = 48802,
        STRREF_ACTIVATE_FRIENDLY_POWER = 48803,
        STRREF_ACTIVATE_MEDICAL_ITEM = 48804,
        STRREF_ACTIVATE_NON_MEDICAL_ITEM = 48805,
        STRREF_ACTIVATE_MINE = 48806,
        STRREF_ACTIVATE_LEFT_ACTION = 48792,
        STRREF_ACTIVATE_MIDDLE_ACTION = 48807,
        STRREF_ACTIVATE_RIGHT_ACTION = 48808,
        STRREF_SELECT_BEHAVIOR = 125001,
        STRREF_ACTIVATE_FORM = 125002
    };
#ifndef _XBOX
    CSWGuiButton m_btnAction;
    CSWGuiButton m_btnIcon;
    CSWGuiButton m_btnUp;
    CSWGuiButton m_btnDown;
    float m_fFadeTimer;
    char m_nFadeSteps;
    BOOL m_bTarget;
    void Pulse(BOOL bPulse);
    CSWGuiControl* HitCheckMouse(int, int);
    BOOL GetActive();
#else
    CSWGuiExtent m_cArrowExtent;
    CSWGuiExtent m_cArrowBExtent;
    CSWGuiExtent m_cBorderExtent;
    CSWGuiExtent m_cBorderBExtent;
    CSWGuiExtent m_cIconExtent;
    CSWGuiExtent m_cIconBExtent;
    CSWGuiLabel m_lblIcon;
    CSWGuiLabel m_lblIconB;
    CSWGuiLabelHilight m_lbhArrow;
    CSWGuiLabelHilight m_lbhBorder;
    float m_fFadeTimer;
    float m_fSlideTimer;
    char m_nFadeSteps;
    void StopSlide();

    void Pulse()
    {
        m_nFadeSteps = 2;
        m_fFadeTimer = 0.1f;
    }
#endif
    void Draw(float);
#ifdef _XBOX
    void Update(float fElapsed, BOOL bHidden);
#else
    void Update(float);
#endif
#ifndef _XBOX
    void SetIcon(CResRef const&, CExoString const&, BOOL, unsigned char);
#else
    void SetIcon(CResRef const& cIcon, BOOL bEnabled, BOOL bHidden, unsigned char nSlide);
#endif
    CSWGuiMainInterfaceAction();
#ifndef _XBOX
    void Show(BOOL, BOOL);
#else
    void Show(BOOL bActive, BOOL bEmpty, BOOL bArrow, BOOL bHidden);
#endif
    ~CSWGuiMainInterfaceAction();
#ifndef _XBOX
    void Initialize(CSWGuiMainInterface* pMainInterface, int nAction, BOOL bTarget);
#else
    void Initialize(CSWGuiMainInterface* pMainInterface, int nAction);
#endif
    void SetSelected(bool);
};

#ifndef _XBOX
class CSWGuiTargetActionMenu
{
public:
    CExoArrayList<CSWGuiInterfaceAction> m_aActionLists[3];
    int m_aSelectedActions[4][3];
    CSWGuiMainInterfaceAction m_aActions[3];
    CSWGuiMainInterface* m_pMainInterface;
    CSWGuiExtent m_cExtent;

    CSWGuiExtent m_cBounds;

    enum { MENU_POINT_SPACING = 32 };
    enum { STRREF_EMPTY = 125550, STRREF_NOTHING = 125551 };
    CSWGuiLabel m_cNameLabel;
    CSWGuiLabel m_cNameBackground;
    CSWGuiLabel m_cHealthBackground;
    CSWGuiProgressBar m_cHealthBar;

    float m_fFeedbackTimer;
    float m_fMouseOverTimer;
    unsigned long m_nFeedbackStrRef;
    unsigned char m_nHealthBarSpacing;
    unsigned char m_nActionSpacing;
    char m_nTargetType;
    char m_nSelectedAction;
    unsigned int m_bVisible : 1;
    unsigned int m_bMouseOver : 1;
    unsigned int : 30;
    char IsTargetActionMenuControl(CSWGuiControl*);
    void ResetFont();
    void SetFriend(BOOL, BOOL);
    void SetNameLabel(CExoString const&);
    void UpdateNameLabel(CSWCObject*);
    void Draw(float);
    void UpdateTimers(float fElapsed);
    CSWGuiControl* HitCheckMouse(int, int);
    void PositionMenu(CSWCCreature*, CSWCObject*);
    void SelectNextAction(int nMenu);
    void SelectPrevAction(int nMenu);
    void PopulateMenus(CSWCCreature*, BOOL, CSWCObject*);
    void DoTargetAction(int, BOOL);
    ~CSWGuiTargetActionMenu();
    CSWGuiTargetActionMenu();
    void Initialize(CSWGuiMainInterface* pMainInterface);
};
#endif

class CSWGuiMainInterfaceChar
{
public:

    enum { MAX_LARGE_STACK_COUNT = 9, MAX_SMALL_STACK_COUNT = 5 };

    enum LabelIndex
    {
        LABEL_BACK, LABEL_DEBILATATED, LABEL_DISABLED,
#ifdef _XBOX
        LABEL_LEVELUP, LABEL_CHAR, LABEL_PICKNPC
#else
        LABEL_LEVELUP, LABEL_CHAR
#endif
    };
    enum BarIndex { BAR_VIT, BAR_FORCE };
#ifndef _XBOX
    int m_nCurHealth;
    int m_nMaxHealth;

    int m_nCurForce;
    int m_nMaxForce;
    int m_nLevel;
    int m_nXPNeeded;
    CExoString m_sName;
    CExoString m_sDescription;
#endif
#ifndef _XBOX
    CSWGuiLabel m_aLabels[5];
    CSWGuiProgressBarReveal m_aBars[2];
#else
    CSWGuiLabel m_aLabels[6];
    CSWGuiCharBar m_aBars[2];
#endif
    CSWGuiLabel m_cBuffLabel;
    CSWGuiLabel m_cDebuffLabel;
#ifndef _XBOX
    CSWGuiCharButton m_cCharButton;
#endif
    short m_nStartY;
    short m_nStartX;
    short m_nEndY;
    short m_nEndX;
    unsigned char m_nBuffCount;
    unsigned char m_nDebuffCount;
    void SetupGoto(int nPosition, int nCount, CSWGuiManager* pManager);
#ifndef _XBOX
    BOOL m_bToolTipDirty;
#else
    Vector m_vBackColor;
#endif
    void Adjust(float);
    void DrawStack(float fElapsed, BOOL bLarge, BOOL bBuff);
    void DrawEffects(float fElapsed, BOOL bLarge);

    enum PortraitState { PORTRAIT_DEAD = 1, PORTRAIT_DEBILITATED = 2,
                         PORTRAIT_LEVEL_UP = 4 };
    void SetPortrait(const CResRef& cPortrait)
    {
        m_aLabels[LABEL_CHAR].m_cBorder.m_cParams.SetFillImage(cPortrait, FALSE);
    }
    void SetForce(int nCurForce, int nMaxForce)
    {
        if (nMaxForce == 0)
        {
            m_aBars[BAR_FORCE].SetMaxValue(1);
            m_aBars[BAR_FORCE].SetCurValue(0);
        }
        else
        {
            m_aBars[BAR_FORCE].SetMaxValue(nMaxForce);
            m_aBars[BAR_FORCE].SetCurValue(nCurForce);
        }
#ifndef _XBOX
        m_nCurForce = nCurForce;
        m_nMaxForce = nMaxForce;
        m_bToolTipDirty = TRUE;
#endif
    }
#ifndef _XBOX
    void SetLevel(int nLevel)
    {
        m_nLevel = nLevel;
        m_bToolTipDirty = TRUE;
    }
    void SetXPNeeded(int nXPNeeded)
    {
        m_nXPNeeded = nXPNeeded;
        m_bToolTipDirty = TRUE;
    }
#endif
#ifndef SWGUIINGAME_SOURCE
    void SetHealth(int nCurHealth, int nMaxHealth, BOOL bAlive)
    {
        m_aBars[0].SetMaxValue(nMaxHealth);
        m_aBars[0].SetCurValue(nCurHealth);
#ifdef _XBOX
        m_aBars[0].m_cFill.m_cParams.m_vColor = bAlive ? CGuiInGame::COLOR_GREEN
                                                                 : CGuiInGame::COLOR_RED;
#else
        m_aBars[0].m_cFill.m_cParams.SetColor(bAlive ? CGuiInGame::COLOR_GREEN
                                                          : CGuiInGame::COLOR_RED);
        m_nMaxHealth = nMaxHealth;
        m_nCurHealth = nCurHealth;
        m_bToolTipDirty = TRUE;
#endif
    }
#else
    void SetHealth(int nCurHealth, int nMaxHealth, BOOL bAlive);
#endif
#ifdef _XBOX
    void Show(BOOL, unsigned char, unsigned char, unsigned char, BOOL);
#else
    void Show(BOOL, unsigned char, unsigned char, unsigned char);
#endif
    void Initialize(CSWGuiMainInterface*, int);
    CSWGuiMainInterfaceChar();
    ~CSWGuiMainInterfaceChar();
};

class CSWGuiMainInterfaceStatus
{
public:
    CSWGuiLabel m_cLabel;
    float m_fDisplayTime;
#ifndef _XBOX
    int m_nDisplayFlags;
#else
    unsigned int m_bDisplayed : 1;
    unsigned int m_bWasEnabled : 1;
    unsigned int m_bPaused : 1;
#endif
    unsigned char m_nStatusEffect;
    void Initialize(CSWGuiMainInterface*, unsigned char);
    void ShiftControl(int nOffset);
    void Show(BOOL bShow)
    {
        if (bShow)
        {
            if (m_cLabel.m_bVisible == 0)
            {
                m_cLabel.SetVisible(TRUE);
            }
            m_fDisplayTime = 4.0f;
#ifndef _XBOX
            m_nDisplayFlags |= STATUS_EFFECT_DISPLAYED;
#else
            m_bDisplayed = TRUE;
#endif
        }
        else
        {
            m_cLabel.SetVisible(FALSE);
        }
    }
    void Update(float);
    CSWGuiMainInterfaceStatus();
};

class CSWGuiMainInterface : public CSWGuiPanel
{
public:

    enum { ACTION_QUEUE_ICON_COUNT = 4 };

    static const int STICKY_RETICLE_MAX_SIZE = 64;
    static const int STICKY_RETICLE_CREATURE_MIN_SIZE = 16;
    static const int STICKY_RETICLE_OBJECT_MIN_SIZE = 32;
    static const int STICKY_RETICLE_MARGIN = 32;
    static const int STICKY_RETICLE_NEAR_RANGE = 5;
    static const int STICKY_RETICLE_FAR_RANGE = 30;
    static const int STICKY_RETICLE_OBJECT_FAR_RANGE = 10;

    enum { ACTION_QUEUE_FIRST_ICON = 4, ACTION_ICON_COUNT = 7 };

    enum { ACTION_FORM_FLAG = 0x20000000 };

    static const int FOG_POINT_SPAN = 4;
#ifdef _XBOX
    enum { MINIMAP_SOURCE_WIDTH = 496, MINIMAP_SOURCE_HEIGHT = 248 };
#else
    enum { MINIMAP_SOURCE_WIDTH = 588, MINIMAP_SOURCE_HEIGHT = 294 };
#endif

    static const unsigned long STRREF_COMBAT_MODE_ENGAGED = 111303;

    static const unsigned long STRREF_DEBILITATED = 47915;

    static const unsigned long STRREF_FORCE_DEPLETED = 38613;
    static const unsigned long STRREF_RESTRICTED_BY_ARMOR = 38614;
    static const unsigned long STRREF_MISSING_ITEM = 38615;
    static const unsigned long STRREF_TARGET_TOO_CLOSE = 42422;
    static const unsigned long STRREF_FULL_HEALTH = 42498;
    static const unsigned long STRREF_PC_DEAD = 47936;
#ifdef _XBOX
    static const unsigned long STRREF_NOT_ENOUGH_HIT_POINTS = 48437;
    static const unsigned long STRREF_XBOX_USE_ITEM_ON = 48056;
    static const unsigned long STRREF_XBOX_CANNOT_USE_ITEM_ON = 48057;
    static const unsigned long STRREF_XBOX_USE_ITEM_CANCEL = 48362;
#endif

    static const unsigned long STRREF_HOTKEY_HELP = 48972;
    static const unsigned long STRREF_MENU_EQUIPMENT = 31387;
    static const unsigned long STRREF_MENU_INVENTORY = 48621;
    static const unsigned long STRREF_MENU_CHARACTER = 48782;
    static const unsigned long STRREF_MENU_MAP = 32181;
    static const unsigned long STRREF_MENU_ABILITIES = 48623;
    static const unsigned long STRREF_MENU_JOURNAL = 48627;
    static const unsigned long STRREF_MENU_OPTIONS = 1584;
    static const unsigned long STRREF_MENU_MESSAGES = 124289;
    static const unsigned long STRREF_PAUSE = 48798;
    static const unsigned long STRREF_SOLO = 48799;
    static const unsigned long STRREF_STEALTH = 247;
    static const unsigned long STRREF_CLEAR_ONE = 48800;
    static const unsigned long STRREF_CLEAR_ALL = 109864;
    static const unsigned long STRREF_SWITCH_WEAPONS = 49127;
    static const unsigned long STRREF_USE_ITEM_SELECT_MEMBER = 124446;
    static const unsigned long STRREF_USE_ITEM_ON = 124447;
    static const unsigned long STRREF_CANNOT_USE_ITEM_ON = 124448;
    static const unsigned long STRREF_USE_ITEM_CANCEL = 124449;

#ifdef _XBOX
    enum { NUM_TARGET_TYPES = 5, NUM_PERSONAL_MENUS = 7 };
#endif
    enum
    {
        CANCEL_ITEM_SELECT_LEFT = 4,
        CANCEL_ITEM_SELECT_TOP = 398,
        CANCEL_ITEM_SELECT_WIDTH = 252,
        CANCEL_ITEM_SELECT_HEIGHT = 96
    };
#ifndef _XBOX
    OBJECT_ID m_nTargetId;

    OBJECT_ID m_oidPlayerCharacter;
    float m_fActionDescriptionTimer;

    unsigned long m_nActionDescription;
    CExoArrayList<CSWGuiInterfaceAction> m_aPersonalActionLists[7];
    CSWGuiTargetActionMenu m_cTargetActionMenu;
#endif
#ifndef _XBOX
    char IsTargetActionMenuControl(CSWGuiControl* pControl)
    {
        return m_cTargetActionMenu.IsTargetActionMenuControl(pControl);
    }
#endif
#ifndef _XBOX
    int m_aSelectedPersonalActions[7];
    int m_nDefaultAction;
    float m_fScaleX;
    float m_fScaleY;

    CSWGuiLabel m_aMoulding[2];

    CSWGuiMainInterfaceChar m_aCharacters[3];
    CSWGuiMainInterfaceChar m_cTransitionCharacter;
    float m_fPortraitTransitionTime;

    CSWGuiLabel m_lblReticle;

    CSWGuiLabel m_lblStickyReticle;
    OBJECT_ID m_oidStickyTarget;
    float m_fTargetUpdateDelay;
    CExoArrayList<CSWGuiFloatyText*> m_lFloatyText;

    CSWGuiLabel m_lblMapborder;

    CSWGuiLabel m_lblMap;
    CSWGuiLabel m_lblArrow;

    CSWGuiExtent m_cMapViewport;
    int m_nMapWidth;
    int m_nMapHeight;
    CSWGuiButton m_btnMinimap;

    CSWGuiLabel m_aActionIcons[ACTION_QUEUE_ICON_COUNT];
    CSWGuiLabel m_aCombatbg[2];
    CSWGuiLabelHilight m_lblHighlight;
    CSWGuiButton m_btnClearone;
    CSWGuiButton m_btnClearone2;
    CSWGuiButton m_btnClearall;

    CSWGuiLabel m_lblActionQueueBackground;
    CSWGuiLabel m_lblCmbtmodemsg;
    CSWGuiLabel m_cCombatMessageBackground;
    CSWGuiLabel m_cToolTip;
    BOOL m_bToolTipShown;

    float m_fCombatMessageDuration;
    float m_fCombatMessageTime;
    unsigned long m_nCombatMessage;

    CSWGuiMainInterfaceAction m_aPersonalActions[7];
    CSWGuiLabel m_cActionDescription;
    CSWGuiLabel m_cActionDescriptionBackground;
    int m_nActionDescriptionBottom;
    unsigned char m_nInterfaceOffset;
    CSWGuiControlFlags m_cActionDescriptionState;

    CSWGuiMainInterfaceStatus m_aEffects[13];
    CSWGuiButton m_btnEqu;
    CSWGuiButton m_btnInv;
    CSWGuiButton m_btnChar;
    CSWGuiButton m_btnAbi;
    CSWGuiButton m_btnMsg;
    CSWGuiButton m_btnJou;
    CSWGuiButton m_btnMap;
    CSWGuiButton m_btnOpt;
    CSWGuiLabel m_lblMenubg;
    CSWGuiLabel m_lblArrowMargin;
    CSWGuiButtonToggle m_tbPause;
    CSWGuiButtonToggle m_tbSolo;
    CSWGuiButtonToggle m_tbStealth;
    CSWGuiButton m_btnSwapWeapons;

    CAurGUIImageInternal* m_pBlackDot;
    BOOL m_bSelectingUseItemTarget;
    int m_nUseItemTargetMember;
    OBJECT_ID m_oidUseItemPending;
    CSWGuiButton m_btnCancelPartyItemSelect;
    float m_fFormMessageTime;
    unsigned long m_nFormMessage;
    BOOL m_bPersonalActionScrolled;
#else
    OBJECT_ID m_nTargetId;
    OBJECT_ID m_oidPlayerCharacter;
    float m_fActionDescriptionTimer;
    unsigned long m_nActionDescription;
    CExoArrayList<CSWGuiInterfaceAction> m_aPersonalActionLists[NUM_PERSONAL_MENUS];
    int m_aSelectedPersonalActions[NUM_TARGET_TYPES][NUM_PERSONAL_MENUS];
    int m_nDefaultAction;
    CSWGuiMainInterfaceChar m_aCharacters[3];
    CSWGuiMainInterfaceChar m_cTransitionCharacter;
    float m_fPortraitTransitionTime;
    CSWGuiLabel m_lblName;
    CSWGuiLabel m_lblReticle;
    CSWGuiLabel m_lblIndicate;
    CSWGuiCharBar m_pbHealth;
    float m_fTargetUpdateDelay;
    CExoArrayList<CSWGuiFloatyText*> m_lFloatyText;
    CSWGuiLabel m_lblMapborder;
    CSWGuiLabel m_lblMap;
    CSWGuiLabel m_lblArrow;
    CSWGuiExtent m_cMapViewport;
    int m_nMapWidth;
    int m_nMapHeight;
    CSWGuiLabel m_aActionIcons[ACTION_QUEUE_ICON_COUNT];
    CSWGuiLabel m_lblBg1;
    CSWGuiLabel m_lblBg2;
    CSWGuiLabelHilight m_lblHighlight;
    CSWGuiLabel m_lblActionQueueBackground;
    CSWGuiLabel m_lblCmbtmodemsg;
    float m_fCombatMessageDuration;
    float m_fCombatMessageTime;
    unsigned long m_nCombatMessage;
    CSWGuiMainInterfaceAction m_aPersonalActions[NUM_PERSONAL_MENUS];
    CSWGuiLabel m_cActionDescription;
    CSWGuiLabel m_cActionDescriptionBackground;
    CSWGuiLabel m_lblActiondescbg2;
    CSWGuiLabel m_lblSolomode;
    BOOL m_bActionBarFadeEnabled;
    float m_fActionBarAlpha;
    float m_fActionBarFadeTimer;
    BOOL m_bActionBarHidden;
    float m_fActionBarIdleTime;
    float m_fActionBarFadeTime;
    float m_fActionBarTargetAlpha;
    float m_fActionBarIdleElapsed;
    float m_fActionBarFadeElapsed;
    BOOL m_bActionBarFading;
    float m_fActionBarIdleRemaining;
    float m_fActionBarFadeRemaining;
    float m_fActionBarAlphaScale;
    unsigned char m_aSelectedMenu[NUM_TARGET_TYPES];
    unsigned char m_nSelectedAction;
    unsigned char m_nTargetType;
    unsigned char m_nActionDescriptionMargin;
    unsigned char m_nInterfaceOffset;
    CSWGuiControlFlags m_cActionDescriptionState;
    int m_nQueuedAction;
    BOOL m_bSelectingUseItemTarget;
    int m_nUseItemTargetMember;
    OBJECT_ID m_oidUseItemPending;
    CSWGuiLabel m_lblHelp;
    CSWGuiExtent m_cActionDescriptionBackgroundExtent;
    CSWGuiMainInterfaceStatus m_aEffects[GUI_STATUS_COUNT];
    float m_fFormMessageTime;
    unsigned long m_nFormMessage;
    Vector m_vIndicateColor;
    BOOL m_bPersonalActionScrolled;
    int m_nLeaderNPC;
#endif
    void SetActionDescription(CExoString const&);
    int SetTarget(OBJECT_ID, int);
    void ShowActionIcon(int&, CResRef const&, CResRef const&, BOOL, BOOL);
    void OnDefaultActionFocus(CSWGuiControl*);
    void DisplayToolTipMessage();
    void RemoveToolTipMessage();
#ifndef _XBOX
    SWGUI_PCVIRTUAL void ResetFont();
    virtual CSWGuiControl* HitCheckMouse(int, int);
#endif
    virtual void Update(float);
#ifndef _XBOX
    void UpdateActionDescription();
#else
    void UpdateActionDescription(CSWGuiControl* pControl);
    void DrawActionDescription(float fElapsed);
    virtual void HandleInputEvent(int nEvent, int nState);
#endif
    void GetActionIcon(CSWSCombatRound*, CSWSObjectActionNode*,
                      CSWSCombatRoundAction*, int&, CResRef&, CResRef&);
    void ShiftControl(CSWGuiControl& cControl, int nOffset);
    void ShowActionQueue(BOOL);
    void SetCombatMessage(unsigned long nMessage);
    void UpdatePortraits();
    void InitializeMap();
#ifdef _XBOX
    void StartRotation();
#else
    int StartRotation();
#endif
    void ShowFlashingStatus(unsigned char nEffect);
    void RemoveFloatyText(CSWGuiFloatyText*);
#ifdef _XBOX
    void OnCombatXButton(int nEvent, BOOL bKeepSelection); void OnNonCombatXButton();
#endif
    void OnCombatYButton();
    void UpdateAndDrawFogOfWar(CSWGuiExtent const&);
    void OnMenuButtonPressed(CSWGuiControl*);
    void OnTargetActionFocus(CSWGuiControl*);
    void OnTargetUpArrowPressed(CSWGuiControl*);
    void OnTargetDownArrowPressed(CSWGuiControl*);
    void OnSwapWeaponsPressed(CSWGuiControl*);
    void OnCancelPartyItemSelect(CSWGuiControl*);
    void RevertActionBarStates();
#ifdef _XBOX
    void SelectNextUseItemTarget();
    void SelectPreviousUseItemTarget();
    void SetActionBarAlpha(float fAlpha);
    void SetPartyBarAlpha(float fAlpha);
    void ParseTargetName(CExoString& sName);
    enum { STRREF_EMPTY = 125550, STRREF_NOTHING = 125551 };
#endif
    void UpdateGameMenu();
    void OnCharacterEntered(CSWGuiControl*);
    void OnCharacterExited(CSWGuiControl*);
    void OnPersonalActionExit(CSWGuiControl*);
    void OnPauseButtonPressed(CSWGuiControl*);
    void OnSoloButtonPressed(CSWGuiControl*);
    void OnStealthButtonPressed(CSWGuiControl*);
    void OnCharacterClicked(CSWGuiControl*);
    void OnCharacterRightClicked(CSWGuiControl*);
    void ClearOneAction();
    void ClearAllActions();
    void QueueActiveAction();
    void ClearSelectedAction();
    int GetActiveActionIdx(int);
    void RelayoutActionMenu(int, bool);
    void AddHelpPanel(int, bool);
    void SelectNextPersonalAction(int);
    void SelectPrevPersonalAction(int);
    void UpdateStickyTarget();
    int GetActionMenuSelected();
    void UpdateActionMenuSelected(int);
    void PopupActionMenu(int);
    void ShowHelp(CSWGuiControl*);
    void HideHelp(CSWGuiControl*);
    void HandleButtonActionX(CSWGuiControl*);
    void SetupPauseGuiExtent(CSWGuiExtent*);
    void PopulateMenus(BOOL bForce);
    void UpdateActionQueue();
    void UpdateIndicator(float);
    void DrawMap(float);
    void DoTargetAction(int, BOOL);
    void DoPersonalAction(int, BOOL);
    void OnActionUpArrowPressed(CSWGuiControl*);
    void OnActionDownArrowPressed(CSWGuiControl*); void OnClearOneButtonPressed(CSWGuiControl*); void OnClearAllButtonPressed(CSWGuiControl*);
#ifndef _XBOX
    ~CSWGuiMainInterface();
#endif
    virtual void Draw(float);
    void AddFloatyText(OBJECT_ID, CExoString const&, Vector const&, float);
    void OnDefaultActionLeft(CSWGuiControl*);
    CSWGuiMainInterface(CSWGuiManager*);
#ifdef _XBOX
    void ResetPartyMemberItemUse()
    {
        m_nUseItemTargetMember = 0;
        m_bSelectingUseItemTarget = FALSE;
    }
#else
    void ResetPartyMemberItemUse();
#endif
    void CombatEffectivenessIncreased(CSWSCreature*);
    void CombatEffectivenessReduced(CSWSCreature*);
    void Quicksave(CSWGuiControl*);
    int GetActionByIndex(int);
    int GetActionsFromActionIndex(int, int&, unsigned long*);
    void HandleButtonAction(CSWGuiControl*);
    void HandleButtonAction(int, int);
    BOOL HasForceResistance(CSWSCreature*);
};

#endif

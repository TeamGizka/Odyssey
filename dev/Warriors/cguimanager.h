#ifndef _CGUIMANAGER_H_
#define _CGUIMANAGER_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CGuiManager
//
//  The interface screens: the manager is declared with the panels in cgui.h.
///////////////////////////////////////////////////////////////////////////////

// Rows of guisounds.2da
#define GUI_SOUND_A_BUTTON              0
#define GUI_SOUND_B_BUTTON              1
#define GUI_SOUND_START_BUTTON          2
#define GUI_SOUND_BACK_BUTTON           3
#define GUI_SOUND_THUMBSTICK_SCROLLING  4
#define GUI_SOUND_TRIGGER               5
#define GUI_SOUND_ERROR                 6
#define GUI_SOUND_STYLE_SCROLLING       7
#define GUI_SOUND_STYLE_SELECT          8
#define GUI_SOUND_JOURNAL_UPDATE        9
#define GUI_SOUND_JOURNAL_DONE          10
#define GUI_SOUND_START                 11
#define GUI_SOUND_VOLUME_SLIDERS        12
#define GUI_SOUND_HEAL_DENIED           13
#define GUI_SOUND_GEM_REMOVED           14
#define GUI_SOUND_GEM_EQUIPPED          15
#define GUI_SOUND_MONEY                 16

class CPanelModelView;
class CPanelCharacterSelect;
class CPanelConfirmation;
class CPanelLoad;
class CPanelLoadingScreen;
class CPanelMenu;
class CPanelCustomStats;
class CPanelCustomStyle;
class CPanelHelpBar;
class CPanelImprovWeapon;
class CPanelCurrentSelectedHenchman;
class CPanelCombatHealth;
class CPanelInGameLoop;
class CPanelStyle;
class CPanelAreaMiniMap;
class CPanelConversationEntry;
class CPanelConversationReply;
class CPanelReward;
class CGuiKeyBoardSymbols;

///////////////////////////////////////////////////////////////////////////////
//  CManagerWarriors
//
//  The game's interface manager and its panels.
///////////////////////////////////////////////////////////////////////////////

class CGuiPanel;

enum ePanelTypes
{
    PANEL_NONE = 0,
    PANEL_TITLE_SCREEN = 1,
    PANEL_MENU = 2,
    PANEL_LOAD,
    PANEL_SAVE,
    PANEL_CHARACTER_SELECT,
    PANEL_CHARACTER_MODEL_SELECT,
    PANEL_CONFIRMATION,
    PANEL_OPTIONS,
    PANEL_OPTIONS_AUDIO,
    PANEL_OPTIONS_VIDEO,
    PANEL_OPTIONS_DIFFICULTY,
    PANEL_OPTIONS_FEEDBACK,
    PANEL_OPTIONS_CONTROL,
    PANEL_OPTIONS_CONTROLLER,
    PANEL_KEYBOARD = 17,
    PANEL_KEYBOARD_SYMBOLS,
    PANEL_JOURNAL, PANEL_RESERVED20,
    PANEL_INPUT_PANIC = 21,
    PANEL_CONVERSATION_ENTRY,
    PANEL_CONVERSATION_REPLY,
    PANEL_FLOATING_TEXT,
    PANEL_INVENTORY,
    PANEL_STYLE_INFO,
    PANEL_STYLE,
    PANEL_AREA_MAP = 29,
    PANEL_AREA_MINI_MAP,
    PANEL_SAVE_IN_PROGRESS,
    PANEL_CURRENT_SELECTED_HENCHMAN = 33,
    PANEL_CHARACTER_RECORD = 35,
    PANEL_CHARACTER_LEVEL_UP,
    PANEL_CHARACTER_PROGRESS,
    PANEL_MODULE_LOAD,
    PANEL_COMBAT_HEALTH = 39,
    PANEL_PC_STYLE_MAP = 43,
    PANEL_IN_GAME_LOOP,
    PANEL_RESERVED47 = 47, PANEL_STORE = 48,
    PANEL_WORLD_MAP,
    PANEL_AMULET = 55,
    PANEL_STYLE_TRAINING,
    PANEL_STYLE_TRAINING_POPUP,
    PANEL_MINIGAME,
    PANEL_AMULET_STATS,
    PANEL_PAUSED = 61,
    PANEL_RESERVED62,
    PANEL_STYLE_SWITCH_BIG = 63,
    PANEL_PLAYER_DEATH,
    PANEL_LOADING_SCREEN,
    PANEL_AREA_TRANSITION,
    PANEL_REWARD,
    PANEL_PLAYER_STATUS,
    PANEL_RING_SCROLLING,
    PANEL_CHAR_SUMMARY,
    PANEL_FOCUS_TIME,
    PANEL_START_SCENE,
    PANEL_E3_START = 74,
    PANEL_E3_DISABLED,
    PANEL_HINT, PANEL_RESERVED77,
    PANEL_E3_QUIT_GAME = 78,
    PANEL_FOCUS_MODE,
    PANEL_TUTORIAL,
    PANEL_STYLE_SELECT_QUICK,
    PANEL_STYLE_MAPPER,
    PANEL_HENCHMEN,
    PANEL_AREA_SELECT,
    PANEL_STATIC,
    PANEL_STATIC_FULL_SCREEN,
    PANEL_MG_SPECIAL_SELECT,
    PANEL_STYLE_FLASH,
    PANEL_IMPROV_WEAPON,
    PANEL_MG_SPECIALS,
    PANEL_CONTROL_DISPLAY,
    PANEL_TEXT_AND_IMAGES,
    PANEL_CUTSCENE_SKIP,
    PANEL_FOCUS_STATS,
    PANEL_MODEL_VIEW,
    PANEL_CUSTOM_STATS,
    PANEL_CUSTOM_STYLE,
    PANEL_CONVERSATION_STATS,
    PANEL_ESRB,
    PANEL_MAP_LEGEND,
    PANEL_FREE_TARGET_MODE,
    PANEL_HENCHMAN_MODE,
    PANEL_HIDE_LOAD,
    PANEL_MG_DEATH,
    PANEL_CUSTOM_VIDEO,
    PANEL_HELP_BAR,
    PANEL_CONTROLLER_DISPLAY,
    PANEL_MASTER
};

#define NUM_PANEL_TYPES 109
#define HIDE_GUI_IN_GAME_LOOP 1             // why the panels of the game screen are hidden
#define HIDE_GUI_COMBAT 32
class CGuiFade;
class CRoom;
class CManagerWarriors;
class CStore;
class CStyleDescriptorSimple;
class CPanelCombatStyleSelector1;

class C2DA;

class CGuiHideReasons
{
public:
    CGuiHideReasons() { m_nReasons = 0; }
    BOOL IsHidden() { return m_nReasons != 0 && m_nReasons != HIDE_GUI_COMBAT; }
    unsigned int m_nReasons;
};
class CPanelInventory;
class CPanelSplashScreens : public CGuiPanel
{
public:
    CPanelSplashScreens(CManagerWarriors* pManager, const CResRef& c2DA);
    virtual ~CPanelSplashScreens();
    virtual void Draw(float fElapsed);

    void OnSkip(CGuiControl* pControl, long nParam);
    void DisplayCurrent();

    int m_nCurrent;                         // +212, the row shown
    unsigned __int64 m_nEndUpdate;          // +216, the update it is shown until
    BOOL m_bSkippable;                       // +224
    BOOL m_bMusicStopped;                    // +228
    C2DA* m_p2DA;                           // +232
};

class CManagerWarriors : public CGuiManager
{
public:
    CManagerWarriors();
    virtual CManagerWarriors* AsWarriorsManager()
    {
        return this;
    }
    virtual void DeletePanel(CGuiPanel* pPanel);
    virtual void InputEventPassThrough(int nEvent, int nParam);
    virtual void ClearSelfDestroyingPanels()
    {
    }
    virtual ~CManagerWarriors();

    void NewPanel(ePanelTypes nPanel, unsigned int nParam);
    void OpenDebugPanel(char* szFile);
    CGuiPanel* GetPanel(ePanelTypes nPanel);
    void DeletePanel(ePanelTypes nPanel);
    CPanelModelView* GetModelView() { return (CPanelModelView*)GetPanel(PANEL_MODEL_VIEW); }
    CPanelCharacterSelect* GetCharacterSelect() { return (CPanelCharacterSelect*)GetPanel(PANEL_CHARACTER_SELECT); }
    CPanelLoadingScreen* GetLoadingScreen() { return (CPanelLoadingScreen*)GetPanel(PANEL_LOADING_SCREEN); }
    CPanelMenu* GetMenu() { return (CPanelMenu*)GetPanel(PANEL_MENU); }
    CPanelLoad* GetLoad() { return (CPanelLoad*)GetPanel(PANEL_LOAD); }
    BOOL IsPanelOpen(ePanelTypes nPanel) { return GetPanel(nPanel) != NULL; }
    CGuiFade* GetFade() { return m_pFade; }
    CPanelConfirmation* GetConfirmation() { return (CPanelConfirmation*)GetPanel(PANEL_CONFIRMATION); }
    CPanelCustomStats* GetCustomStats() { return (CPanelCustomStats*)GetPanel(PANEL_CUSTOM_STATS); }
    CPanelCustomStyle* GetCustomStyle() { return (CPanelCustomStyle*)GetPanel(PANEL_CUSTOM_STYLE); }
    CPanelHelpBar* GetHelpBar() { return (CPanelHelpBar*)GetPanel(PANEL_HELP_BAR); }
    CPanelImprovWeapon* GetImprovWeapon() { return (CPanelImprovWeapon*)GetPanel(PANEL_IMPROV_WEAPON); }
    CPanelCurrentSelectedHenchman* GetCurrentSelectedHenchman() { return (CPanelCurrentSelectedHenchman*)GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN); }
    CPanelAreaMiniMap* GetAreaMiniMap() { return (CPanelAreaMiniMap*)GetPanel(PANEL_AREA_MINI_MAP); }
    CPanelConversationEntry* GetConversationEntry() { return (CPanelConversationEntry*)GetPanel(PANEL_CONVERSATION_ENTRY); }
    CPanelConversationReply* GetConversationReply() { return (CPanelConversationReply*)GetPanel(PANEL_CONVERSATION_REPLY); }
    CPanelReward* GetReward() { return (CPanelReward*)GetPanel(PANEL_REWARD); }
    CGuiKeyBoardSymbols* GetKeyBoardSymbols() { return (CGuiKeyBoardSymbols*)GetPanel(PANEL_KEYBOARD_SYMBOLS); }
    ePanelTypes GetPanelType(CGuiPanel* pPanel)
    {
        if (pPanel == NULL)
        {
            return PANEL_NONE;
        }
        int nType = PANEL_NONE;
        for (int nPanel = 1; nPanel != NUM_PANEL_TYPES; nPanel++)
        {
            if (m_pPanels[nPanel] == pPanel)
            {
                nType = nPanel;
                break;
            }
        }
        return (ePanelTypes)nType;
    }
    void ClearPanelsTransition();
    void SetFade(BOOL bFadeIn, float fFadeStart, float fFadeLength, Vector vColor);
    int IsFadeDone();
    void EndFade();
    void SaveGameScene();
    void RestoreGameScene();
    void SetHelpBarText(const CExoString& sText);
    void SetHelpBarText(unsigned int nStrRef);
    void ShowAllInGameGUIs(BOOL bShow, int nReason);
    void ShowSplashScreens(const CResRef& c2DA);
    void ShowMGInGameStats();
    void ShowMessagePanel();
    void HideMessagePanel()
    {
        if (m_pPanel124)
        {
            m_pPanel124->SetToBeDeleted(FALSE);
            m_pPanel124 = NULL;
        }
    }
    void HideScoreBoard()
    {
        if (m_pPanel116)
        {
            m_pPanel116->SetToBeDeleted(FALSE);
            m_pPanel116 = NULL;
        }
    }
    void HideChapterScreen()
    {
        if (m_pChapterScreen)
        {
            m_pChapterScreen->SetToBeDeleted(FALSE);
            m_pChapterScreen = NULL;
        }
    }
    void HideStyleInfoPanel()
    {
        if (m_pPanel96)
        {
            m_pPanel96->SetToBeDeleted(FALSE);
            m_pPanel96 = NULL;
        }
    }
    void HideDebugPanel()
    {
        if (m_pPanel120)
        {
            m_pPanel120->SetToBeDeleted(FALSE);
            m_pPanel120 = NULL;
        }
    }
    void HidePlayerDeathPanel()
    {
        if (m_pPanels[PANEL_PLAYER_DEATH])
        {
            m_pPanels[PANEL_PLAYER_DEATH]->SetToBeDeleted(FALSE);
            m_pPanels[PANEL_PLAYER_DEATH] = NULL;
        }
    }
    void NewKeyBoard(unsigned int nTitleStrRef);
    void DeleteKeyBoard();
    void ShowScoreBoard(int nBoard);
    void ShowChapterScreen(unsigned long nTitle, unsigned long nText, const CExoString& sSound, float fScrollSpeed, BOOL bSkippable, CResRef cBackground, BOOL bOverrideTitleColor, const Vector& vTitleColor, BOOL bOverrideTextColor, const Vector& vTextColor, BOOL bOverrideGUI, CResRef cGui);
    void ShowWorldMap(CExoString sArea);
    void NewCombatStyleSelector();
    void NewCurrentSelectedObject();
    void NewStyleLevelUp(CStyleDescriptorSimple* pStyle);
    void FadeCycle(float, float, Vector);
    void ResetFade();

    CGuiFade* m_pFade;                      // +80
    CGuiPanel* m_pKeyBoard;                 // +84
    CGuiPanel* m_pChapterScreen;            // +88
    CPanelSplashScreens* m_pSplashScreens;  // +92
    CGuiPanel* m_pPanel96;                  // +96, not named yet
    CGuiPanel* m_pPanel100;                 // +100, not named yet
    CGuiPanel* GetPanel100() const { return m_pPanel100; }
    CGuiPanel* m_pPanel104;                 // +104, not named yet
    CPanelCombatStyleSelector1* GetCombatStyleSelector() { return m_pPanel108; }
    CPanelCombatStyleSelector1* m_pPanel108; // +108, the combat style selector
    CGuiPanel* m_pPanel112;                 // +112, not named yet
    CGuiPanel* m_pPanel116;                 // +116, not named yet
    CGuiPanel* m_pPanel120;                 // +120, not named yet
    CGuiPanel* m_pPanel124;                 // +124, not named yet
    CGuiPanel* m_pPanel128;                 // +128, not named yet
    CGuiPanel* m_pPanel132;                 // +132, not named yet
    int IsGameSceneSaved() { return m_bGameSceneSaved; }
    CPanelModelView* GetModelViewPanel() { return (CPanelModelView*)m_pPanels[PANEL_MODEL_VIEW]; }
    CPanelCombatHealth* GetCombatHealthPanel() { return (CPanelCombatHealth*)m_pPanels[PANEL_COMBAT_HEALTH]; }
    CPanelStyle* GetStylePanel() { return (CPanelStyle*)m_pPanels[PANEL_STYLE]; }
    CPanelInventory* GetInventoryPanel() { return (CPanelInventory*)m_pPanels[PANEL_INVENTORY]; }
    CPanelInGameLoop* GetInGameLoopPanel() { return (CPanelInGameLoop*)m_pPanels[PANEL_IN_GAME_LOOP]; }
    void HideModelView()
    {
        if (m_pPanels[PANEL_MODEL_VIEW])
        {
            m_pPanels[PANEL_MODEL_VIEW]->SetToBeDeleted(FALSE);
            m_pPanels[PANEL_MODEL_VIEW] = NULL;
        }
    }
    BOOL m_bGameSceneSaved;                  // +136
    CGuiPanel** m_pPanels;                  // +140, NUM_PANEL_TYPES entries
    CInputTypeManager* m_pInputTypeManager; // +144
    CGuiHideReasons m_cHiddenInGameGUIs;    // +148
    CRoom* m_pSavedRoom;                    // +152
};

inline void CManagerWarriors::ShowSplashScreens(const CResRef& c2DA)
{
    m_pSplashScreens = new CPanelSplashScreens(this, c2DA);
    AddPanel(m_pSplashScreens, TRUE, TRUE);
}

#endif

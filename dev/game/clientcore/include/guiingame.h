#ifndef __GUIINGAME_H__
#define __GUIINGAME_H__

#define GUI_DIALOG_CAMERA_LOOK_AHEAD_DISTANCE 5.0f

#define GUI_COMPUTER_CAMERA_DEFAULT_FOV 55.0f

#define SAVEGAME_UNNUMBERED ((unsigned long)-1)

const unsigned char GUI_STATUS_JOURNAL = 0;
const unsigned char GUI_STATUS_CREDITS = 1;
const unsigned char GUI_STATUS_XP = 2;
const unsigned char GUI_STATUS_STEALTH_XP = 3;
const unsigned char GUI_STATUS_DARK_SHIFT = 4;
const unsigned char GUI_STATUS_LIGHT_SHIFT = 5;
const unsigned char GUI_STATUS_NET_SHIFT = 6;
const unsigned char GUI_STATUS_ITEM_RECEIVED = 7;
const unsigned char GUI_STATUS_ITEM_LOST = 8;
const unsigned char GUI_STATUS_INFLUENCE_GAIN = 9;
const unsigned char GUI_STATUS_INFLUENCE_LOST = 10;
const unsigned char GUI_STATUS_MAX_FP_GAIN = 11;
const unsigned char GUI_STATUS_MAX_FP_LOST = 12;

const unsigned char GUI_STATUS_COUNT = 13;

const unsigned char GUI_STATUS_LEVEL_UP = 100;
const unsigned char GUI_STATUS_NEW_QUEST = 101;
const unsigned char GUI_STATUS_QUEST_COMPLETE = 102;


class CExoLinkedListInternal;
class CExoStreamingSoundSource;
class CResRef;
class CSWGuiBarkBubble;
class CSWGuiDialog;
class CSWGuiDialogComputer;
class CSWGuiDialogComputerCamera;
class CSWGuiDialogLetterbox;
class CSWGuiFade;
class CSWGuiControllerLossBox;
class CSWGuiCreateMedicalItem;
class CSWGuiDeathDisplay;
class CSWDemoScreen;
class CSWGuiCreateItemMenu;
class CSWGuiCreateItemSubMenu;
class CSWGuiContainer;
class CSWGuiExamine;
class CSWGuiLoadModuleDebugMenu;
class CSWGuiPowersFeatsSkillsDebugMenu;
class CSWGuiExtent;
class CSWGuiInGameCharacter;
class CSWGuiInGameAreaTransition;
class CSWGuiInGameMenu;
class CSWGuiInGameMessages;
class CSWGuiInGamePause;
class CSWGuiInGameSoloModeQuery;
class CSWGuiManager;
class CSWGuiMessageBox;
class CSWGuiPanel;
class CSWGuiPartySelection;
class CSWGuiSkillInfoBox;
class CSWGuiSwoopUpgrade;
class CSWGuiStore;
class CSWGuiStatusSummary;
class CSWGuiTutorialBox;
class CSWGuiUpgradeSelection;
class CStatusSummary;
class Quaternion;
class Vector;
class CSWGuiMainInterface;
#include "math3d.h"
#include "exobase.h"
#include "exoresman.h"

class CGuiInGameMessage
{
public:
    enum { COLOR_RED = 1 };
    CExoString m_sMessage;
    unsigned long m_nType;
    unsigned char m_nColor;

    CGuiInGameMessage& operator=(const CGuiInGameMessage& message)
    {
        m_sMessage = message.m_sMessage;
        m_nType = message.m_nType;
        m_nColor = message.m_nColor;
        return *this;
    }
};

class SFeedbackMessage
{
public:
    CExoString m_sMessage;
    unsigned long m_nType;
    unsigned char m_nColor;
};

class SDialogMessage
{
public:
    CExoString m_sMessage;
    CExoString m_sSpeaker;
};

class CGuiInGameDialogMessage
{
public:
    CExoString m_sMessage;
    CExoString m_sSpeaker;

    CGuiInGameDialogMessage& operator=(const CGuiInGameDialogMessage& message)
    {
        m_sMessage = message.m_sMessage;
        m_sSpeaker = message.m_sSpeaker;
        return *this;
    }
};

class CPlaceableCamera
{
public:
    int m_nCameraID;
    Vector m_vPosition;
    Quaternion m_qOrientation;

    float m_fPitch;
    float m_fHeight;
    float m_fFieldOfView;
    float m_fMicRange;
};

class CGuiInGame
{
public:
    CGuiInGame();
    ~CGuiInGame();
    void DoQuickLoad();
    void ClearMapDisplays();
    int GetTopMenuOverrideCharacter();
    void SetTopMenuOverrideCharacter(int nCharacter);
    void ShowGameMenuChangeButtons(BOOL bShow);
    void UpdateAbilitiesCharacter();
    void UpdateInventory();
    void ResetTutorialWindowTracker();

    enum { MESSAGE_BUFFER_CAPACITY = 64 };

    enum { MAX_PLACEABLE_CAMERAS = 70 };

    enum { IN_GAME_SCREEN_PARTY_SELECTION = 4, IN_GAME_SCREEN_COUNT = 8 };

    enum { MAX_DIALOG_SPANNING_TEXT = 8 };

    enum
    {
        SCREEN_NONE = -1,
        SCREEN_EQUIP = 0,
        SCREEN_INVENTORY = 1,
        SCREEN_CHARACTER = 2,
        SCREEN_ABILITIES = 3,
        SCREEN_MESSAGES = 4,
        SCREEN_JOURNAL = 5,
        SCREEN_MAP = 6,
        SCREEN_OPTIONS = 7
    };

    enum
    {
        GUISTATUS_SHOW_MAIN_INTERFACE = 1,
        GUISTATUS_DIALOG = 2,
        GUISTATUS_HIDE_MAIN_INTERFACE = 3,
        GUISTATUS_RESTORE_MAIN_INTERFACE = 4
    };

    enum { CAMERA_VIDEO_EFFECT_DEFAULT = -1, CAMERA_VIDEO_EFFECT_UNCHANGED = -2 };
    enum { CAMERA_VIDEO_EFFECT_SECURITY_NO_LABEL = 10 };

    enum
    {
        GUISTATE_MAIN_INTERFACE = 1,
        GUISTATE_DIALOG = 2,
        GUISTATE_HIDDEN = 3
    };

    enum DialogSelection
    {
        DIALOG_SELECTION_CLOSE = -2
    };

    enum { DIALOG_REPLY_INDEX_NONE = -1 };

    enum DialogFade
    {
        DIALOG_FADE_NONE = 0,
        DIALOG_FADE_OUT = 1,
        DIALOG_FADE_OUT_ALTERNATE = 4
    };

    enum DialogShot
    {
        DIALOG_SHOT_CLOSEUP = 1,
        DIALOG_SHOT_KEEP = 5,
        DIALOG_SHOT_COMPUTER = 6
    };
    static Vector ENABLED_ICON_COLOR;
    static Vector COLOR_BLUE;
    static Vector COLOR_YELLOW;
    static Vector COLOR_CYAN;
    static Vector COLOR_RED;
    static Vector COLOR_GREEN;
    static Vector DISABLED_ICON_COLOR;
    static Vector COLOR_BLACK;
    static Vector COLOR_WHITE;
    static Vector COLOR_ORANGE;
    static Vector COLOR_PURPLE;
    static Vector DISABLED_TEXT;
    static Vector COLOR_NEW_GREEN;
    static Vector COLOR_NEW_HIGHLIGHT;
    static Vector COLOR_NEW_TEXT;
    static Vector COLOR_NEW_BONUS;
    static Vector COLOR_LIGHT_GOLD;
    static Vector COLOR_DARK_GOLD;
    static Vector COLOR_DARK_TAN;
    static Vector COLOR_PAZAAK_GOLD;
    static Vector COLOR_UPGRADE_TEXT;
    static Vector COLOR_UPGRADE_BORDER;
    static Vector STANDARD_BLUE;
    static Vector COLOR_TRANSPARENT;

    BOOL GetCanClick();
    void AddFloatyText(OBJECT_ID oidObject, const CExoString& sText,
                      const Vector& vColor, float fDuration);
    BOOL CopyQuickSaveGameToFutureGame(unsigned long nSaveGame,
                                    const CExoString& sSaveName);
    BOOL UnpackQuickSaveGame(unsigned long nSaveGame,
                           const CExoString& sSaveName);
    BOOL GetCanOrientInDialog(OBJECT_ID oidObject);
    BOOL GetCanHeadFollowInDialog(OBJECT_ID oidObject);
    void ClearDialogAnimationData();
    void ClearLastDialogAnimationData();
    BOOL CloseDialog();
#ifdef _XBOX
    void ClearDialogReplyText(); void SetGlobalUnpauseableState(BOOL bUnpauseable); void PostDialogConversationText(const CExoString& sConversation); void PostDialogSoundText(const CExoString& sSound);
#endif
    BOOL GetMiniMapVisible();
    BOOL IsOnDialogNonDependantList(const CExoString& sName);
    void AddToDialogNonDependantList(const CExoString& sName);
    void ClearDialogNonDependantList();
    unsigned char GetInterfaceOffset();
    void HidePowersFeatsSkillsDebugMenu();
    BOOL Initialize();
    void InitializeGlobal();
    BOOL InitializeShotCamera();
    Vector GetDialogCameraPosition(BOOL bLookAhead);
    OBJECT_ID GetDialogCamera();
    BOOL GetHoldWorldFadeInForDialog()
    {
        return m_bHoldWorldFadeInForDialog;
    }
    BOOL SetAnimatedCamera(unsigned short nAnimation, float fFieldOfView);
    void ShutDownGlobal();
    void ShutDown();
    BOOL TutorialReasonWillShowWindow(unsigned char nReason);

    enum { TUTORIAL_WINDOW_COUNT = 256 };
    int GetTutorialWindowHasBeenShown(unsigned char nReason);
    void SetTutorialWindowHasBeenShown(unsigned char nReason, BOOL bShown);
    BOOL ShowTutorialWindow(unsigned char nReason, OBJECT_ID oidInstigator,
                            OBJECT_ID oidTarget, unsigned long nActionParam);
    BOOL SetTutorialReason(unsigned char nReason);
    void SetMainInterfaceTarget(OBJECT_ID oidTarget, int nFlags);
    void StartGlobalFade(BOOL bFadeIn, float fFadeStart, float fFadeLength, const Vector& vColor);
    void ShowBarkBubble(OBJECT_ID oidObject, const CExoString& sText,
                        const CResRef& cSound, BOOL bForceVisible);
    void RePopulateMainInterface();
    void ChangeCharacter();
    CExoString GetCameraAnimationName(unsigned short nAnimation);
    BOOL IsDialogStuntAnimation(unsigned short nAnimation);
    BOOL IsLoopingDialogStuntAnimation(unsigned short nAnimation);
    BOOL IsFireForgetDialogStuntAnimation(unsigned short nAnimation);
    BOOL IsFireForgetDialogAnimation(unsigned short nAnimation);
    BOOL IsLoopingDialogAnimation(unsigned short nAnimation);
    BOOL IsOverlayDialogAnimation(unsigned short nAnimation);
    void SetDeferredFOVCallForAnimatedCutscenes(float fFieldOfView);
    BOOL GetBarkBubbleVisible(int& nTop);
    BOOL GetFadeOverridePanelVisible();
    void ShowPartySelection(const CExoString& sExitScript, BOOL bFromScript,
                            int nForceNPC1, int nForceNPC2, BOOL bAllowCancel);
    void MarkNoClickEvent(unsigned long nMilliseconds);
    void SuppressStatusSummary(int nNumEntries);
    BOOL CanPlayDialogAnimations(OBJECT_ID oidObject);
    void GetStatusSummary(CStatusSummary& cSummary);
    void SetStatusSummary(const CStatusSummary& cSummary);
    BOOL GetPendingStatusSummary();
    void ShowStatusSummary();
    BOOL HideSWInGameGui(BOOL bHide);
#ifdef _XBOX
    BOOL HideSWInGameGui();
#endif
    void NextSWInGameGui();
    void PrevSWInGameGui();
    void ResetInterfaceFont();
    void ResetInterfaceForSize();
    void InitializeMap();
    void HideExamineBox();
    void HideStoreGui();
    void ShowStoreGui(OBJECT_ID oidStore, OBJECT_ID oidCreature);
    void HideUpgradeScreen();
    void ShowChemicalUpgradeScreen(OBJECT_ID oidCharacter);
    void HideChemicalUpgradeScreen();
    void ShowSwoopUpgradeScreen(OBJECT_ID oidItem);
    void HideSwoopUpgradeScreen();
    void EnableCharacterChangeButtons(BOOL bEnable);
    void DisplayDeathMessage();
    void RemoveDeathMessage(bool bLoading);
    void RemoveGUIPopUps();
    void HideSoloMode();
    void HideSubItemCreateMenu();
    void HideLoadModuleDebugMenu();
    void ShowDebugMenu();
    void ShowSoloModeQuery(int nQuery);
    int ShowSWInGameGui(int nMenu);
#ifdef _XBOX
    int ShowSWInGameGui();
#endif
    void ShowContainerGui(OBJECT_ID oidContainer, int nGuiType);
    void ShowExamineBox(unsigned long nStrRef, int nReturnInputClass);
    BOOL SetLevelUpMode(BOOL bMode);
    int InitializeStuntModelData(unsigned long nModels);
    BOOL LoadStuntModelsForDialog();
    void UnloadStuntModelsForDialog();
    void ShowReplyChosen(unsigned long nReply, unsigned long nReplyCount, const CExoString& sText);
    void SetConversationType(unsigned long nType, unsigned char nComputerType);
    void ClearRepliesData();
    int InitializeRepliesData(unsigned long nReplies);

    BOOL HandleDialogReplies(
        unsigned long nPlayerId, OBJECT_ID oidSpeaker,
        unsigned char nComputerType, CExoString* psText,
        unsigned long* pnReplyIndex, OBJECT_ID* poidListener,
        unsigned long* pnCameraAngle, int* pnCameraId, float* pfCameraHeight,
        float* pfTargetHeight, unsigned long* pnWaitFlags, unsigned short* pnCameraAnimation,
        float* pfFieldOfView, int* pnVideoEffect, unsigned char* pnFadeType,
        Vector* pvFadeColor, float* pfFadeDelay, float* pfFadeLength,
        unsigned long nEntries, unsigned long nReplies,
        unsigned long nReplyContext, unsigned long* pnAnimations,
        OBJECT_ID** ppnAnimationIDs, unsigned short** ppnAnimationFlags,
        BOOL bEndOfDialog);

    BOOL HandleDialogEntry(unsigned long nPlayerId, OBJECT_ID oidTarget,
                           OBJECT_ID oidSpeaker, OBJECT_ID oidListener,
                           OBJECT_ID oidCamera, unsigned char nGender,
                           const CExoString& sText, unsigned long nAnimations,
                           OBJECT_ID* pAnimationObjects,
                           unsigned short* pAnimations, unsigned long nCameraAngle,
                           int nCameraId, float fCameraHeight, float fTargetHeight,
                           unsigned long nWaitFlags, unsigned short nCameraAnimation,
                           float fFieldOfView, int nVideoEffect, unsigned char nFadeType,
                           const Vector& vFadeColor, float fFadeDelay,
                           float fFadeLength, BOOL bSoundActive);
    void SetReplyData(unsigned long nReply, const CExoString& sText,
                      unsigned long nReplyIndex, OBJECT_ID oidListener,
                      unsigned long nCameraAngle, int nCameraId, float fCameraHeight,
                      float fTargetHeight, unsigned long nWaitFlags,
                      unsigned short nCameraAnimation, float fFieldOfView, int nVideoEffect,
                      unsigned char nFadeType, const Vector& vFadeColor,
                      float fFadeDelay, float fFadeLength, unsigned long nAnimations,
                      OBJECT_ID* pnAnimationIDs,
                      unsigned short* pnAnimationFlags);
    void SetDialogAnimationData(unsigned long nIndex, OBJECT_ID nAnimation,
                                unsigned short nFlags);
    int StoreLastDialogAnimationData();
    int ResetDialogAnimations();
    void ResetTalkAnimations();
    BOOL InitializeDialogAnimationData(unsigned long nAnimations);
    void HideContainerGui();
    void HideGalaxyMapGui();
    void ShowItemCreateMenu();
    void SetupPauseGuiExtent(CSWGuiExtent* pExtent);
    BOOL IsPauseGUIVisible();

    enum
    {
        PAUSE_REASON_TUTORIAL = 2,
        PAUSE_REASON_CONTAINER = 3,
        PAUSE_REASON_INPUT = 4,
        PAUSE_REASON_STATUS_SUMMARY = 6,
        PAUSE_REASON_ACTION_SELECTED = 10
    };
    void SetPaused(BOOL bPaused, unsigned char nReason);
    void SetJournalDone(BOOL bDone);

    BOOL GetJournalDone()
    {
        return m_bJournalDone;
    }

    CSWGuiMessageBox* GetMessageBox()
    {
        return m_pMessageBox;
    }
    CSWGuiDeathDisplay* GetDeathDisplay()
    {
        return m_pDeathDisplay;
    }
    CSWGuiMainInterface* GetMainInterface();
#ifndef _XBOX
    void SetGlobalUnpauseableState(BOOL bUnpauseable);
#endif
    BOOL GetPartyAccessPanelUp(BOOL bAny); int GetCurrentEquipScreenNPC();
    BOOL GetGlobalFadeActive();
    void UpdateStatus(unsigned char nMessage, int nValue); SFeedbackMessage* GetMessageBuffer();
    int GetMessageBufferSize();

    enum ChatMessageMask
    {
        MESSAGE_MASK_CHAT_TALK = 1,
        MESSAGE_MASK_CHAT_TELL = 2,
        MESSAGE_MASK_CHAT_SHOUT = 4,
        MESSAGE_MASK_CHAT_WHISPER = 8,
        MESSAGE_MASK_CHAT_PARTY = 64
    };

    static const unsigned long MESSAGE_MASK_HS_MODE = 0x80;

    static const unsigned long MESSAGE_MASK_DEBUG_INFO = 0x10000000;
    void AppendToMsgBuffer(const CExoString& sMessage, unsigned long nType,
                           unsigned char nColor);
    void AppendToCombatBuffer(const CExoString& sMessage, unsigned long nType,
                              unsigned char nColor);
    void AppendToDialogBuffer(const CExoString& sSpeaker,
                              const CExoString& sMessage);
    void ToggleOff();
    void AppendToDialogBuffer(const CExoString& sMessage,
                              OBJECT_ID oidSpeaker);
    void SetCombatMessage(unsigned long nMessage);
    CSWGuiPanel* GetGuiInGameScreenPanel(unsigned char nScreen);
    void HideItemCreateMenu();
    void CreateDeathMenuGUI();
    void DestroyDeathMenuGUI();
    void UnToggleOff();
    void ShowSubItemCreateMenu(unsigned long nSubType);
    void ShowDemoScreen(CExoString sImage, int nMinShowTime, int nStrRef, int nLeft, int nTop);
    void HideDemoScreen();
    void DialogGuiDoneScroll();
    CExoString DialogNodeSpanningTextParse(const CExoString& sText);
    void StopGlobalFade();
    BOOL IsGlobalFading();
    BOOL IsGlobalFadeObscuring();
    BOOL IsCameraDialog();
    void ShowDialogMessage();
    void ShowDialogReplies(unsigned long nStartIndex, unsigned long nReplyContext);
    void UnlockDialogParticipantOrientations();
    void SetDialogFade(BOOL bFadeIn, float fDelay, float fLength, const Vector& vColor);
    void UpdateShotCamera(unsigned long nShot, int nCamera, float fPitch,
                          float fHeight, unsigned long nWaitFlags, int nVideoEffect);
    BOOL IsInDialog(OBJECT_ID oidObject);
    void EndDialogCamera();
    void ShowAreaTransition(OBJECT_ID oidArea, const Vector& vPosition);
#ifdef _XBOX

    OBJECT_ID GetAreaTransitionObject();

#else
    void SetAreaTransition(OBJECT_ID oidArea, const Vector& vPosition);
    void UpdateAreaTransitionGUI();
#endif
    void HideAreaTransition();
    Vector GetAreaTranstionPosition();
    BOOL SetDialogSelection(int nReply, int nReplyCount, BOOL bSelected);
    BOOL InitializePlaceableCameras(int nCameras);
    void SetPlaceableCamera(int nCamera, int nCameraID,
                            const Vector& vPosition,
                            const Quaternion& qOrientation, float fPitch,
                            float fHeight, float fFieldOfView, float fMicRange);
    CPlaceableCamera* GetPlaceableCamera(int nCamera);

    enum { DIALOG_REPLY_ESCAPE = -3 };
    void UpdateDialog();
    void SetDialogAnimations();

    void HandleDialogSelection(int nReply, BOOL bSelected);
    void HandleDialogClose(BOOL bClose);
    void HandleInventoryClose(BOOL bClose);
    void UpdateDialogLipSync();
    void FadeAndStopDialogAmbientTrack();
    void LoadAmbientTrackForDialog(const CResRef& cAmbientTrack);
    void SwitchToSWInGameGui(int nMenu);
    void UpdateMessageGUI(CSWGuiPanel* pPanel);

    void StopBarkBubble(BOOL bFade);
    void PauseBarkBubble();
    void ResumeBarkBubble();
    void UpdateCreatedInGameGUI(int nOldScreen, int nNewScreen);
    void ShowFlashingStatus(unsigned char nStatus);
    void EndControllerPauseState();
    void EnterControllerPauseState();
    void UpdateControllerPauseState();
    void SetGlobalDialogState(int nState);
    void SetDialogLipSync(OBJECT_ID nSoundId, const CResRef& cSound);
    BOOL HandleDialogSound(OBJECT_ID oidSpeaker, const CResRef& cSound);
    void LoadCameraModelForDialog(const CResRef& cCameraModel);
    void SetStuntModelData(unsigned long nModel, OBJECT_ID oidObject,
                           const CResRef& cModel);
    BOOL HandleDialogModels(unsigned long nPlayerId, unsigned long nModels,
                            OBJECT_ID* pObjectIds, CResRef* pModels,
                            const CResRef& cCameraModel, const CResRef& cAmbientTrack);
    void ShowDialogEntry(const CExoString& sMessage, OBJECT_ID oidOwner,
                         OBJECT_ID oidSpeaker);
    void ResetComputerCameraShot();
    void CleanUpEntryNode();
    void CleanUpReplyNode();
    BOOL HandleDialogReplyChosen(unsigned long nPlayerId, unsigned long nReply,
                                 unsigned long nEntry, const CExoString& sText,
                                 OBJECT_ID oidTokenTarget, unsigned char nFlags,
                                 BOOL bSelected);
    void SetSWGuiStatus(int nStatus, BOOL bActive);

    BOOL m_bInitialized;
    BOOL m_bPanelsLoaded;

    CSWGuiInGameMenu* m_pInGameMenu;
    CSWGuiPanel* m_apScreenPanels[IN_GAME_SCREEN_COUNT];
    int m_nLastGuiPanel;

    int m_pPartySelection;

    int m_nSWGuiState;
    CSWGuiManager* m_pGuiManager;
    CSWGuiDialog* m_pDialog;
    CSWGuiDialog* m_pCameraDialog;
    CSWGuiDialogComputer* m_pComputerDialog;

    CSWGuiDialogComputerCamera* m_pComputerScreen;
    CSWGuiBarkBubble* m_pBarkBubble;
    CSWGuiExamine* m_pExamineBox;
    CSWGuiContainer* m_pContainer;
    CSWGuiCreateItemMenu* m_pItemCreateMenu;
    CSWGuiCreateItemSubMenu* m_pSubItemCreateMenu;
    CSWGuiDialogLetterbox* m_pDialogTop;
    CSWGuiDialogLetterbox* m_pDialogLetterbox;
    CSWGuiDialogLetterbox* m_pDialogFade;
    CSWGuiFade* m_pGlobalFade;
    CSWGuiLoadModuleDebugMenu* m_pLoadModuleDebugMenu;
    CSWGuiPowersFeatsSkillsDebugMenu* m_pPowersFeatsSkillsDebugMenu;

    CSWGuiInGameMessages* m_pMessagesPanel;
    CSWGuiInGamePause* m_pPausePanel;

    CSWGuiPanel* m_pGalaxyMap;

    CSWGuiStore* m_pStorePanel;

    CSWGuiUpgradeSelection* m_pUpgradeScreen;
    CSWGuiCreateMedicalItem* m_pChemicalUpgradeScreen;
    CSWGuiSwoopUpgrade* m_pSwoopUpgradeScreen;
    CSWGuiInGameSoloModeQuery* m_pSoloModeQuery;
    CSWGuiMainInterface* m_pMainInterface;
    CSWGuiInGameAreaTransition* m_pAreaTransition;
    CSWGuiMessageBox* m_pMessageBox;
    CSWGuiMessageBox* m_pDatapad;
    CSWGuiDeathDisplay* m_pDeathDisplay;
    CSWGuiSkillInfoBox* m_pSkillInfoBox;
    CSWGuiTutorialBox* m_pTutorialBox;
    CSWGuiControllerLossBox* m_pControllerLossBox;
    CSWGuiStatusSummary* m_pStatusSummary;
    int m_nDemoScreenState;
    CSWDemoScreen* m_pDemoScreen;
    CStatusSummary* m_pPendingStatusSummary;
    BOOL m_bDialogEntryShown;
    int m_nGlobalDialogState;
    unsigned char m_aUnknownB8[0xC0 - 0xB8];
    BOOL m_bAnimatedCut;
    BOOL m_bOldHitCheck;
    int m_nDialogReply;
    int m_nDialogReplyCount;
    BOOL m_bDialogReplySelected;
    int m_nDialogReplySelection;
    unsigned long m_nGlobalUnpauseableState;
    BOOL m_bControllerPauseActive;
    BOOL m_bPausedByCombatBeforeControllerPause;

    BOOL m_bComputerCameraShot;
    Vector m_vComputerCameraShot;
    float m_fComputerCameraMicRange;
    CGuiInGameMessage* m_pMessageBuffer;
    CGuiInGameDialogMessage* m_pDialogBuffer;
    CGuiInGameMessage* m_pCombatBuffer;
    unsigned long m_MessageBufferSize;
    unsigned long m_nDialogBufferSize;
    unsigned long m_nCombatBufferSize;
    BOOL m_bItemCreateMenuAvailable;
    int m_LevelUpMode;

    BOOL m_bReplyPending;
    int m_nReplies;
    CExoString* m_asReplyText;
    unsigned long* m_pnReplyIndex;
    OBJECT_ID* m_poidReplyListener;
    unsigned long* m_pnReplyCameraAngle;
    int* m_pnReplyCameraId;
    float* m_pfReplyCameraHeight;
    float* m_pfReplyTargetHeight;
    unsigned long* m_pnReplyWaitFlags;
    unsigned short* m_pnReplyCameraAnimation;
    float* m_pfReplyFieldOfView;
    int* m_pnReplyVideoEffect;
    unsigned char* m_pnReplyFadeType;
    Vector* m_pvReplyFadeColor;
    float* m_pfReplyFadeDelay;
    float* m_pfReplyFadeLength;

    int* m_pnReplyAnimations;
    OBJECT_ID** m_ppnReplyAnimationIDs;
    unsigned short** m_ppnReplyAnimationFlags;

    unsigned long m_nComputerCameraWaitFlags;
    unsigned short m_nDialogCameraAnimation;

    BOOL m_bDialogCameraAnimationActive;

    BOOL m_bDialogSoundQueried;
    OBJECT_ID m_oidDialogObject1;
    OBJECT_ID m_oidDialogObject2;
    OBJECT_ID m_oidPreviousDialogObject1;
    OBJECT_ID m_oidPreviousDialogObject2;

    OBJECT_ID m_oidDialogSoundObject;
    OBJECT_ID m_oidDialogCamera;

    OBJECT_ID m_oidCameraAnimationObject;
    unsigned long m_nStuntModels;
    OBJECT_ID* m_pnStuntModelIDs;
    CResRef* m_pStuntModelResRefs;
    int m_nDialogAnimations;
    int m_nLastDialogAnimations;
    OBJECT_ID* m_pDialogAnimations;
    unsigned short* m_pDialogAnimationFlags;
    OBJECT_ID* m_pLastDialogAnimations;
    unsigned short* m_pLastDialogAnimationFlags;
    int m_nPlaceableCameras;
    CPlaceableCamera m_aPlaceableCameras[MAX_PLACEABLE_CAMERAS];

    BOOL m_bPendingDialogBark;
    CExoString m_sPendingDialogBark;
    BOOL m_bShotCameraInitialized;
    BOOL m_bAnimatedCameraActive;
    BOOL m_bAnimatedCameraLoaded;
    float m_fAnimatedCameraTime;
    int m_nAnimatedCameraFrame;
    int m_nDialogCameraState;
    BOOL m_bPaused;

#ifndef _XBOX
    int m_nPauseState;
#endif
    CExoStreamingSoundSource* m_pDialogSound;
    CExoLinkedList<unsigned long> m_lDialogNoOrientList;
    CExoLinkedList<unsigned long> m_lDialogNoHeadFollowList;
    CExoLinkedList<CExoString> m_lDialogNonDependantList;

    int m_nDialogSpanningTextRemaining;
    int m_nDialogSpanningTextCount;
    CExoString m_asDialogSpanningText[MAX_DIALOG_SPANNING_TEXT];
    BOOL m_bHoldWorldFadeInForDialog;

    BOOL m_bShowDialogDebugText;
    int m_nDialogReplyRow;
    OBJECT_ID m_oidPostDialogCharacterSwitch;
    unsigned char m_aTutorialWindowsShown[33];
    BOOL m_bCreditSequenceInProgress;
    void StartCreditSequence(const Vector& vColor, const CExoString& sMusic);
    int m_nDialogScrollWait;
    BOOL m_bDialogScrollFinished;

    float m_fDialogCameraPullBackRange;
    CExoStreamingSoundSource* m_pDialogAmbientTrack;
#ifdef _XBOX
    CExoStreamingSoundSource* m_pCreditsMusic;
#endif
    unsigned char m_nAbilityMode;
    unsigned char m_nInventoryFilter;
    unsigned long m_bJournalDone : 1;

    enum { MESSAGE_TYPE_DIALOG = 0, MESSAGE_TYPE_FEEDBACK = 1, MESSAGE_TYPE_COMBAT = 2, MESSAGE_TYPE_EFFECTS = 3 };
    unsigned char m_nMessageType;
    unsigned long m_nNoClickDay;
    unsigned long m_nNoClickTime;
    unsigned long m_nNoClickDuration;

    BOOL m_bUsePartyCharacterForDialog;
    OBJECT_ID m_nDialogSoundId;
    CResRef m_cDialogSound;

    OBJECT_ID m_aDialogParticipants[3];
    BOOL m_bDeferredFOVCall;
    float m_fDeferredFieldOfView;
    BOOL m_bTransitionScriptRunning;
#ifdef _XBOX
    BOOL m_bPlayCreditsMusic;

    void SetPlayCreditsMusic(BOOL bPlay) { m_bPlayCreditsMusic = bPlay; }
#endif
    BOOL m_bInputActiveBeforeControllerPause;
#ifndef _XBOX
    Vector m_vAreaTransition;
    OBJECT_ID m_oidAreaTransition;

    BOOL m_bCameraRelativeAreaTransition;
    BOOL m_bDanceDanceMalak;
#endif
    BOOL m_bFadeUntilScript;
    BOOL m_bVideoEffectEnabled;
    BOOL m_bKeepStealthInDialog;
    CExoArrayList<CExoLocString> m_aItemsReceived;
    CExoArrayList<unsigned short> m_aSortedFeats;
    CExoArrayList<unsigned long> m_aSortedPowers;
    void ShowGalaxyMapGui(int nPlanet);
    BOOL ShowLevelUpGUI(BOOL bAutomatic);
    void ShowUpgradeScreen(OBJECT_ID oidItem, OBJECT_ID oidCharacter = 0x7f000000,
                           BOOL bDisableItemCreation = FALSE, BOOL bDisableUpgrade = FALSE,
                           CExoString sOverride2DA = "");
    void SetShotFromScript(int nCamera, int nVideoEffect);
    void SetComputerCameraShot(int nCamera, unsigned long nWaitFlags,
                               int nVideoEffect);
    void SetLockObjectOrientationInDialog(OBJECT_ID oidObject, BOOL bLock);
    void SetLockHeadFollowInDialog(OBJECT_ID oidObject, BOOL bLock);
    BOOL IsAnimationPlayingInDialog();
    BOOL IsFadingInDialog();
    void AddReceivedItemToList(const CExoLocString& sName) { m_aItemsReceived.Add(sName); }  // Xbox 0x00203660
    void SetKeepStealthInDialog(BOOL bKeep) { m_bKeepStealthInDialog = bKeep; }
    BOOL IsCameraAnimationPlayingInDialog();
    BOOL GetAreaTransitionVisible();
    CGuiInGameMessage* GetCombatMessage();
    void HideBarkBubble();
    void HideDebugMenu();
    void IncrementStartConversation();
    void PreloadMaps();
    void SetGuiInGameInventoryDirty(int);
    void ShowLoadModuleDebugMenu();
    void ShowPowersFeatsSkillsDebugMenu();
    void ToggleSWGui();
};

#include "swgui.h"
class CExoStreamingSoundSource;
class CResRef;
class CSWGuiExtent;
class CSWGuiManager;

class CSWGuiBarkBubble : public CSWGuiPanel
{
public:

    enum { BARK_DISTANCE_SQUARED = 36 };
    CSWGuiLabel m_lblBarkText;
    CSWGuiExtent m_cInitialExtent;
    float m_fTimeLeft;
    CExoStreamingSoundSource* m_pSoundSource;
    int m_nStartTime;
    OBJECT_ID m_oidSpeaker;
    BOOL m_bSoundStarted;
    unsigned int m_bForceVisible : 1;
    unsigned int : 31;
    int m_nBarkX;
    int m_nBarkY;
    CSWGuiBarkBubble(CSWGuiManager*);
    virtual ~CSWGuiBarkBubble();
    void SetBark(OBJECT_ID, CExoString const&, CResRef const&, BOOL);
    void Pause();
    void Resume();
    void StopBark(BOOL);
    virtual void Draw(float);
    virtual void OnPanelAdded();
    virtual void SetExtent(const CSWGuiExtent&);
};

extern BOOL g_bCreateAllGUIs;

#endif

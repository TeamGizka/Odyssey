#ifndef __CLIENTEXOAPPINTERNAL_H__
#define __CLIENTEXOAPPINTERNAL_H__

#include "exoimeui.h"

#define CLIENT_MOUSE_HIDE_LOAD_SCREEN 2

#define CLIENT_MOUSE_HIDE_EVIL_ENDING 128

#define CLIENT_RUMBLE_DURATION 600000

#define CLIENT_RUMBLE_DEFAULT_CUTOFF 10.0f

#define CLIENT_CAMERA_ZOOM_THRESHOLD 0.0001f

#define CLIENT_LOAD_HINT_PROGRESS_LIMIT 95

#define CLIENT_DEATH_SEQUENCE_DURATION 4.0f
#define CLIENT_DEATH_SEQUENCE_MIN_SPEED 0.2f

class CCharacterGenerationPanel;
class CExoImeUI;
class CExoLinkedListInternal;
class CExoMoviePlayer;
void ChangeResolutionForMovie();
void RestoreResolutionFromMovie();
class CExoStreamingSoundSource;
class CGameObjectArray;
class CNetLayer;
class CResRef;
class CSoundSetList;
class CSWCCMessageData;
class CSWCCreature;
class CSWCJournal;
class CSWCDungeonMaster;
class CSWCPlayer;
class CSWCMessage;
class CSWCModule;
class CSWCObject;
class CAurCamera;
class CAurObject;
template <class T> class List;
class CSWCWorldJournal;
class CSWGuiControl;
class CSWGuiLegalScreen;
class CSWGuiLoadScreen;
class CSWGuiMainMenu;
class CSWGuiPanel;
class CSWParty;
class CSWPlayerControl;
class CSWSDialog;
class CWorldTimer;
class Vector;
#include "exobase.h"
#include "clientexoapp.h"
#include "exoresman.h"
#include "nwportrait.h"
#include "worldtimer.h"
#include "math3d.h"

#include "exotlktable.h"

struct CGuiStringStruct
{
    unsigned long m_nStrRef;
    CExoString m_sString;
};

struct CLiveContentStruct
{
    CExoString m_sName;
    BOOL m_bCorrupt;
    BOOL m_bExists;
};

struct CSWRumbleInstance
{
    int m_nPattern;
    float m_fTime;
    BOOL m_bFirstUpdate;
};

struct CHostileHilite
{
    OBJECT_ID m_oidObject;
    float m_fTimeRemaining;
};

class CGameObject;
class CClientOptions;
class CGuiInGame;
class CSWGuiManager;
class CSWGuiInterfaceAction;
class CExoInput;
class CSWRumblePattern;

class CClientAIMaster;
class CExoFile;
class CServerInfo;
class CSWCArea;
class CSWCAreaOfEffectObject;
class CSWCDoor;
class CSWCItem;
class CSWMiniGameObjectArray;
class CSWCPlaceable;
class CSWCProjectile;
class CSWCSoundObject;
class CSWCTrigger;
extern CExoInput* g_pExoInput;
extern BOOL g_bLeftMouseDown;
extern BOOL g_bMouseCameraRotateToggle;
extern float g_fMouseSensitivity;
extern BOOL g_bShiftActionState;
extern CSWGuiManager* g_pGuiMan;
extern int g_nScreenWidth;
extern int g_nScreenHeight;
extern float CameraPersonalSpace;
extern int RenderQA;
extern int RenderPosition;

#define CLIENT_OBJECT_LOOK_DURATION 10.0f
#define CLIENT_HOSTILE_HILITE_DURATION 0.25f
#define CLIENT_PASSIVE_SELECTION_RANGE 30.0f
#define CLIENT_PASSIVE_SELECTION_HEIGHT 10.0f
#define CLIENT_SIGHTED_LINGER_TIME 10.0f
#define CLIENT_TARGET_INVISIBLE_LIMIT 1.0f
#define CLIENT_TARGET_CHANGE_DELAY 1.5f
enum { CLIENT_DEBUG_PATH_SQUARES = 200 };
const OBJECT_ID CLIENT_RENDER_LOCK_PLAYER = (OBJECT_ID)-9999;

class CClientMsgSysAdmin;
class CGuiAreaLoadscreen;

struct CNearestStruct
{

    enum
    {
        CAN_SEE_UNKNOWN = -1
    };

    OBJECT_ID m_oidObject;
#ifdef _XBOX
    int m_nCanSee;
#else
    char m_nCanSee;

    unsigned long m_bInFront : 1;
    unsigned long m_nMuzzleFlashState : 31;
#endif
};
int TestNearestStruct(void* pObjectId, CNearestStruct cNearest);

class CConnectionLib;
class CResRef;

#define CLIENT_DIALOG_SEND_WAIT_INTERVAL 1000
#define CLIENT_DIALOG_SEND_RETRY_BACKDATE 2000

struct CPlayBackEventNode
{
    CPlayBackEventNode()  // PC 0x0066FC10 GOG 0x0066F9B0
    {
        nTime = 0;
        cType = 0;
        nKey = 0;
        nInputEvent = 0;
        nInputValue = 0;
        nPlayerId = 0;
        bGuaranteed = FALSE;
        pMessage = NULL;
        nMessageSize = 0;
        fX = 0.0f;
        fY = 0.0f;
        fZ = 0.0f;
    }

    enum EventType
    {
        KEY_DOWN = 'K', CHARACTER = 'C', CONNECTION = 'L',
        MESSAGE = 'M', INPUT = 'I', INPUT_END = 'Z',
        CAMERA = 'V', POSITION = 'Y', PLAYER_POSITION = 'X'
    };
    int nTime;
    char cType;
    unsigned short nKey;
    int nInputEvent;
    int nInputValue;
    unsigned long nPlayerId;
    BOOL bGuaranteed;
    unsigned char* pMessage;
    unsigned long nMessageSize;
    float fX;
    float fY;
    float fZ;
    OBJECT_ID oidObject;
};

struct CQueuedAnim
{
    CExoString sAnimation;
    float fDuration;
    BOOL bLooping;
    unsigned short nAnimation;
};

class CSWGuiStore;
class CClientExoAppInternal
{
public:

    enum CharacterExportState
    {
        CHARACTER_EXPORT_IDLE = 0,
        CHARACTER_EXPORT_PENDING = 1
    };

    static const unsigned long VIDEO_STARTUP_WIDTH = 640;
    static const unsigned long VIDEO_STARTUP_HEIGHT = 480;
    static const unsigned long VIDEO_FALLBACK_WIDTH = 800;
    static const unsigned long VIDEO_FALLBACK_HEIGHT = 600;
    static const unsigned char VIDEO_BITS_PER_PIXEL = 32;
    static const unsigned long VIDEO_REFRESH_RATE = 60;

    static const unsigned long VIDEO_MAX_STANDARD_REFRESH_RATE = 85;

    static const unsigned long VIDEO_XGA_WIDTH = 1024;
    static const unsigned long VIDEO_XGA_HEIGHT = 768;
    static const unsigned long VIDEO_SXGA_WIDTH = 1280;
    static const unsigned long VIDEO_SXGA_HEIGHT = 1024;
    static const unsigned long VIDEO_SXGA_4_3_HEIGHT = 960;
    static const unsigned long VIDEO_UXGA_WIDTH = 1600;
    static const unsigned long VIDEO_UXGA_HEIGHT = 1200;
    enum VideoModeSelection
    {
        VIDEO_MODE_WINDOWED = 1, VIDEO_MODE_FULLSCREEN = 2
    };

    enum { VIDEO_WINDOW_WIDTH_LIMIT = 639, VIDEO_WINDOW_HEIGHT_LIMIT = 479 };

    enum { PLAYBACK_RECORD_LENGTH = 80, PLAYBACK_COMMAND_LENGTH = 64,
           SCREENSHOT_NAME_LENGTH = 16, SCREENSHOT_MAX_INDEX = 99999 };
    void PlayBackInputEvents();
    BOOL GetVideoModeSpec(unsigned long nVideoMode, unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnBitsPerPixel, unsigned long* pnRefreshRate);
    CSWGuiStore* GetStorePanel();
#ifdef _XBOX
    void HandleInputEvent(int nEvent, int nValue);
#else
    BOOL HandleInputEvent(int nEvent, int nValue);
#endif

    enum InputActionEvent
    {
        INPUT_EVENT_FREE_LOOK = 1, INPUT_EVENT_PAUSE = 2,
        INPUT_EVENT_MOVE_FORWARD = 3, INPUT_EVENT_MOVE_BACK = 4,
        INPUT_EVENT_NEXT_TARGET = 5, INPUT_EVENT_PREVIOUS_TARGET = 6,
        INPUT_EVENT_NEXT_CHARACTER = 9, INPUT_EVENT_SOLO_MODE = 10,
        INPUT_EVENT_EXIT = 11, INPUT_EVENT_RESTORE_CAMERA = 15,
        INPUT_EVENT_FIRE = 25, INPUT_EVENT_FIRE_SECONDARY = 26,
        INPUT_EVENT_MOUSE_X = 65, INPUT_EVENT_MOUSE_Y = 66,
        INPUT_EVENT_MOUSE_LEFT = 67, INPUT_EVENT_MOUSE_RIGHT = 68,
        INPUT_EVENT_MOUSE_MIDDLE = 69,
        INPUT_EVENT_MOUSE_WHEEL = 70, INPUT_EVENT_CAMERA_RESET = 72,
        INPUT_EVENT_CAMERA_LEFT = 73, INPUT_EVENT_CAMERA_RIGHT = 74,
        INPUT_EVENT_CAMERA_UP = 75, INPUT_EVENT_CAMERA_DOWN = 76,
        INPUT_EVENT_SCREENSHOT = 80, INPUT_EVENT_GUI_ACCEPT = 181,
        INPUT_EVENT_ACTION_UP = 200, INPUT_EVENT_ACTION_DOWN = 201,
        INPUT_EVENT_SELECT_PREVIOUS = 204, INPUT_EVENT_SELECT_NEXT = 205,
        INPUT_EVENT_SOLO_TOGGLE = 207, INPUT_EVENT_FREE_LOOK_TOGGLE = 208,
        INPUT_EVENT_EQUIP = 209, INPUT_EVENT_INVENTORY = 210,
        INPUT_EVENT_CHARACTER = 211, INPUT_EVENT_ABILITIES = 212,
        INPUT_EVENT_MESSAGES = 213, INPUT_EVENT_JOURNAL = 214,
        INPUT_EVENT_MAP = 215, INPUT_EVENT_OPTIONS = 216,
        INPUT_EVENT_MINIGAME_FIRE = 217, INPUT_EVENT_QUICK_SAVE = 218,
        INPUT_EVENT_ROTATE_LEFT = 219, INPUT_EVENT_ROTATE_RIGHT = 220,
        INPUT_EVENT_ALTERNATE_ACTIONS = 221, INPUT_EVENT_ALTERNATE_ACTIONS2 = 222,
        INPUT_EVENT_PAUSE_TOGGLE = 224, INPUT_EVENT_TOOLTIPS = 225,
        INPUT_EVENT_DEFAULT_ACTION = 239, INPUT_EVENT_CANCEL_COMBAT = 240,
        INPUT_EVENT_COMBAT_PAUSE = 241, INPUT_EVENT_FLOURISH = 242,
        INPUT_EVENT_CLEAR_ACTION = 245,

        INPUT_EVENT_ACTION_MENU_LEFT = 246, INPUT_EVENT_ACTION_MENU_RIGHT = 247,
        INPUT_EVENT_QUEUE_ACTION = 250,
        INPUT_EVENT_CLEAR_ACTION_ALTERNATE = 251,
        INPUT_EVENT_ACTION_MENU_SHOW_MENU = 252,
        INPUT_EVENT_PAUSE_ALTERNATE = 253, INPUT_EVENT_QUICK_LOAD = 263,
        INPUT_EVENT_STEALTH = 264, INPUT_EVENT_SWAP_WEAPONS = 265
    };

    enum { PAUSE_REASON_CONTAINER = 3, PAUSE_REASON_INPUT = 4, AUTOPAUSE_NEW_TARGET = 8,
           TUTORIAL_PAUSE = 6, TUTORIAL_OPTIONS = 7,
           STRREF_PLAYER_DEAD = 42628, QUICK_LOAD_COOLDOWN = 1000 };
    enum
    {
        PAUSE_STATE_PAUSED = 1,
        PAUSE_STATE_COMBAT = 2
    };

    enum
    {
        PAUSE_TYPE_PAUSED_MASK = 0x01,
        PAUSE_TYPE_COMBAT_MASK = 0x02
    };

    struct SPauseStateFlags
    {
        unsigned char m_bPaused : 1;
        unsigned char m_bPausedByCombat : 1;
        unsigned char m_nMuzzleFlashState : 6;
    };

    struct SPauseFlagBits
    {
        unsigned long m_bLastTargetChanged : 1;
        unsigned long m_bAnyButtonSkipsMovie : 1;
        unsigned long m_bTogglePauseAtEndOfFrame : 1;
#ifdef _XBOX
        unsigned long m_bAutoPaused : 1;
        unsigned long m_nMuzzleFlashState : 28;
#else
        unsigned long m_nMuzzleFlashState : 29;
#endif
    };

    union SPauseFlags
    {
        int m_nPauseFlags;
        SPauseFlagBits m_Bits;
    };

#ifdef _XBOX
    struct SAnalogMove
    {
        float m_fX;
        float m_fY;
        float m_fZ;

        void Clear()
        {
            m_fX = 0.0f;
            m_fY = 0.0f;
            m_fZ = 0.0f;
        }
    };
#endif

    struct SAnalogInput
    {
        int m_nLeftX;
        int m_nLeftY;
        int m_nRightX;
        int m_nRightY;

        void Clear()
        {
            m_nLeftX = 0;
            m_nLeftY = 0;
            m_nRightX = 0;
            m_nRightY = 0;
        }
    };

    struct SAutoPauseFlagBits
    {
        unsigned long m_bAutoPaused : 1;
        unsigned long m_nMuzzleFlashState : 31;
    };

    union SAutoPauseFlags
    {
        int m_nAutoPauseFlags;
        SAutoPauseFlagBits m_Bits;
    };

    union SPauseState
    {
        unsigned char m_nPauseState;
        SPauseStateFlags m_Flags;
    };

    void DisableInput();
    void EnableInput();
#ifndef _XBOX
    BOOL PerformXMouseMoveAction(int nX);
    BOOL PerformYMouseMoveAction(int nY);
#endif
    void HandleMouseClickInWorld();
#ifndef _XBOX
    void PerformLButtonDownAction(int nArg);
#endif
#ifndef _XBOX
    void PerformLButtonUpAction();
#endif
    void PerformRButtonDownAction();
    BOOL PerformRButtonUpAction();
    void PerformMButtonDownAction();
    void PerformMButtonUpAction();
    void PerformZMouseMoveAction(int nZ);
    void SetMouseCursor(int nCursor, BOOL bCentered, BOOL bMouseDown);
#ifndef _XBOX
    void RestoreMousePositionTo(int nX, int nY);
    void HideMouse(int nFlags);
    void ShowMouse(int nFlags);
#endif
    BOOL DismissInGameGUI();
#ifdef _XBOX

    void SetInputClass(int nClass);
    void SetInputClass(int nClass, BOOL) { SetInputClass(nClass); }
#else
    void SetInputClass(int nClass, BOOL bHideInterface);
#endif
    int ActionIconToMouseCursor(int nAction, BOOL bMultipleActions);
    CResRef ActionIconToCursorResref(int nAction, BOOL bMultipleActions);
    void HandleMouseOver(OBJECT_ID oidObject, const Vector& vPosition,
                         BOOL bForceUpdate);

    void GetDefaultActions();
    BOOL WalkPlayerToPoint(float fX, float fY, float fZ, BOOL bRun, OBJECT_ID oidTarget,
                           BOOL bShowWalkTo);
    BOOL GetDebugMode();
    int SetDebugMode(int nDebugMode);
    int ServerToClientObjectId(OBJECT_ID oidServerObject);

    void BeginIntro();
    void HandleIntroDelete();
    void CreateQuestJournal();
    void CreateWorldJournal();
    void DestroyWorldJournal();
    void DestroyQuestJournal();
    void JournalUpdated(BOOL bFromServer, BOOL bActive, const CExoString& sName);
    BOOL GetObjectName(OBJECT_ID oidObject, CExoString& sName);
    void AddFeedbackMessage(unsigned short nType, CSWCCMessageData* pMessageData,
                            const CExoString& sMessage);
    void SetCharacterFile(unsigned long nDataSize, unsigned char* pCharacterData,
                         BOOL bSubDir);
    void ResetCharacterFile();
    void DisplayMainMenu(BOOL bScanContent);
    void DestroyMainMenuPanel();
    void DisplayStartScreen();
    void ShutDownLegalScreen();
    void UnloadModule();
    void CleanUpModuleServices();
    CSWCModule* CreateModule();
    void ExitProgram();
    void HandleExitGameButton(CSWGuiControl* pControl);
    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
    CClientOptions* GetClientOptions();
    CSWCModule* GetModule();
    CSWCCreature* GetPlayerCreature();

    BOOL GetPlayerMovementInput();
    CAurCamera* GetModuleCamera();
    CGameObjectArray* GetGameObjectArray() { return m_pGameObjectArray; }
    CGameObject* GetGameObject(OBJECT_ID oidObject)
    {
        CGameObject* pGameObject = NULL;
        GetGameObjectArray()->GetGameObject(oidObject, &pGameObject);
        return pGameObject;
    }
    CSWCPlayer* GetPlayerByGameObjectID(OBJECT_ID oidObject);
    CSWCStore* GetStoreByGameObjectID(OBJECT_ID oidObject);
    CSWCItem* GetItemByGameObjectID(OBJECT_ID nId);
    CSWCCreature* GetCreatureByGameObjectID(OBJECT_ID nId);
    CSWCArea* GetAreaByGameObjectID(OBJECT_ID oidObject);
    CSWCTrigger* GetTriggerByGameObjectID(OBJECT_ID oidObject);
    CSWCProjectile* GetProjectileByGameObjectID(OBJECT_ID oidObject);
    CSWCPlaceable* GetPlaceableByGameObjectID(OBJECT_ID oidObject);
    CSWCDoor* GetDoorByGameObjectID(OBJECT_ID oidObject);
    CSWCAreaOfEffectObject* GetAreaOfEffectByGameObjectID(
        OBJECT_ID oidObject);
    CSWCSoundObject* GetSoundObjectByGameObjectID(OBJECT_ID oidObject);
    CSWCModule* GetModuleByGameObjectID(OBJECT_ID oidObject);
    BOOL GetPauseState(unsigned char nPauseType);
    BOOL GetControlledCharacterDead();
    CWorldTimer* GetActiveTimer(OBJECT_ID oidObject);
    void AddToPauseExclusionList(OBJECT_ID oidObject);
    void ReprocessExclusionList();
#ifdef _XBOX
    BOOL SendSaveGameRequest(unsigned long nPlayerId,
                             const CExoString& sSaveName);
#else
    BOOL SendSaveGameRequest(unsigned long nPlayerId,
                             const CExoString& sSaveName,
                             const CExoString& sSaveDir);
#endif
    BOOL SendLoadGameRequest(unsigned long nPlayerId,
                             const CExoString& sSaveName,
                             const CExoString& sSaveDir);
    CSWCPlayer* GetPlayerByPlayerID(unsigned long nPlayerId);
    CSWCPlayer* GetPlayerByPlayerName(const CExoString& sPlayerName);
    CSWCPlayer* GetPlayerByCreatureName(const CExoString& sCreatureName);
    void AttachPlayerGameObjectToArea();
    BOOL InitializeInGameGUI();

    void InitializeClientOptions();
#ifdef _XBOX
    BOOL AddPatchFiles(BOOL bRemoveFirst);
#endif
    void InitializeSoundOptions();
    void ServerModeChange(unsigned char nServerMode);
    void AddObjectToHitcheckIgnoreList(OBJECT_ID oidObject);
    void AddCreatureModelDirectlyToIgnoreList(OBJECT_ID oidCreature,
                                              List<CAurObject*>* pIgnoreList);
    void AddObjectModelDirectlyToIgnoreList(OBJECT_ID oidObject,
                                           List<CAurObject*>* pIgnoreList);
    void AddSimpleObjectModelDirectlyToIgnoreList(OBJECT_ID oidObject,
                                                 List<CAurObject*>* pIgnoreList);
    void AddItemModelDirectlyToIgnoreList(OBJECT_ID oidItem,
                                          List<CAurObject*>* pIgnoreList);
    void RemoveObjectFromHitcheckIgnoreList(OBJECT_ID oidObject);
    void EmptyHitcheckIgnoreList();
    void SetHitcheckIgnoreList(List<CAurObject*>* pIgnoreList);
    int SetPlayerCreature(OBJECT_ID oidObject);
    int HandleMessage(unsigned long nPlayerId, unsigned char* pMessage,
                      unsigned long nSize, BOOL bGuaranteed);
    BOOL AdmitNetworkAddress(unsigned long nAddress, const CExoString& sAddress);
    void PlayerListChange(unsigned long nPlayerId, BOOL bAdded, BOOL bGuaranteed);
    BOOL ContinueMessageProcessing();
    BOOL Initialize();
    BOOL IsHostingServer();
    void ClearCameraInput();
    BOOL MainLoop();
    void ProcessInput(float fElapsed);
    void OnGainFocus();
    void OnLostFocus();
    void InformMoviePlayerOfWindowsPosChanged();
    void InformMoviePlayerOfWindowsPosChanging(long nPosition);
    void OnCDChange();
    void AddCDKey(const CExoString& sCDKey);
    void ClearAllCDKeys();
    void UpdateSoundEngine();
    CGuiAreaLoadscreen* StartLoadBar(int nType, char* sImage, BOOL bShow);
    int GetLoadBarProgress();
    void DoPassiveSelection(float fElapsed);
    int Uninitialize();
    BOOL ReadVideoModeSettings(unsigned long* pnWidth, unsigned long* pnHeight,
                               unsigned char* pnBitsPerPixel,
                               unsigned long* pnRefreshRate);
    unsigned long GetNearestVideoMode(unsigned long nWidth, unsigned long nHeight,
                                      unsigned char nBitsPerPixel, unsigned long nRefreshRate);
    unsigned long GetVideoMode(unsigned long nWidth, unsigned long nHeight, unsigned char nBitsPerPixel, unsigned long nRefreshRate);
    void ReadAndSetVideoMode(BOOL bStartup, BOOL bFullScreen);
    void OnVideoChange();
    void UpdateCamera(float fDeltaTime);

    enum { CAMERA_TURN_INPUT = 0x11C, CAMERA_SCROLL_PIXELS = 40,
           CAMERA_EDGE_MIN_PIXELS = 2, CAPTURE_EVENTS_RECORD = 1 };
    void AddDownloadedResources();
    BOOL AttachPatchFiles(BOOL bAttach);
#ifndef _XBOX
    BOOL StartServices(BOOL bPlayLoadMusic, const CExoString& sModule,
                       const CExoString& sLoadMusic, const CExoString& sLoadScreen,
                       unsigned long nPlayerId);
#else
    void StartServices(BOOL bPlayLoadMusic, const CExoString& sModule, const CExoString& sLoadMusic, const CExoString& sLoadScreen, unsigned long nPlayerId);
#endif
    void SetEventDescriptions();
    void ReloadDynamicEventDescriptions();
    void StopServices();
    enum DoDLResDirParam { DLRESDIR_ADD = 0, DLRESDIR_REMOVE = 1 };
    void DoDownloadedResourceDirectories(DoDLResDirParam nParam, BOOL bFlag);

    enum InputContext
    {
        INPUT_CONTEXT_PC = 0, INPUT_CONTEXT_MINIGAME = 1,
        INPUT_CONTEXT_PC_GUI = 2, INPUT_CONTEXT_DIALOG = 3,
        INPUT_CONTEXT_FREE_LOOK = 4, INPUT_CONTEXT_MOVIE = 5
    };
    enum InputEvent
    {
        INPUT_KEY_RETURN = 181, INPUT_KEY_UP = 182, INPUT_KEY_DOWN = 183,
        INPUT_KEY_LEFT = 184, INPUT_KEY_RIGHT = 185, INPUT_KEY_NUMPADENTER = 187,
        INPUT_SCREENSHOT = 80,
        INPUT_JOYSTICK_Y = 7, INPUT_JOYSTICK_Y_BUTTON = 4,
        INPUT_JOYSTICK_X = 8, INPUT_JOYSTICK_X_BUTTON = 3,
        INPUT_JOYSTICK_SLIDER0 = 12, INPUT_JOYSTICK_SLIDER1 = 13,
        INPUT_JOYSTICK_BUTTON8 = 11,
        INPUT_MINIGAME_MOUSE_X = 23, INPUT_MINIGAME_MOUSE_Y = 24,
        INPUT_MINIGAME_MOUSE_BUTTON0 = 25, INPUT_MINIGAME_MOUSE_BUTTON1 = 26,
        INPUT_MOUSE_X = 65, INPUT_MOUSE_Y = 66,
        INPUT_MOUSE_BUTTON0 = 67, INPUT_MOUSE_BUTTON1 = 68,
        INPUT_MOUSE_BUTTON2 = 69, INPUT_MOUSE_Z = 70,
        INPUT_ACTION_FIRST = 200, INPUT_ACTION_LAST = 269,
        INPUT_PAIRED_ACTION_FIRST = 280, INPUT_PAIRED_ACTION_LAST = 286
    };
    void ShutDownToMainMenu();
    void ShowServerMem();
    void ShutDownLoadGameLoadBar();
    BOOL SetVideoMode(unsigned long nVideoMode);
    BOOL SetVideoMode(unsigned long nVideoMode, unsigned char nModeSelection);
    int SetTexturePack(unsigned char nTexturePack);
    int SetTexturePack(unsigned char nTexturePack, BOOL bApplyNow);
    void LoadItemDropSoundList();
    int GetItemDropSound(unsigned char nType);
    void EndLoadBar();
    void HandleLoadBarExit(BOOL bExit);
    void HandleCDKeyPanelExit(BOOL bExit);
    void OnPlayModulePanelExit(BOOL bExit);
    BOOL SendCharacterResponse(BOOL bAccept);
    void RenderTilePathNodes(BOOL bRender);
    void RestartMoviesIfNecessary();
    void StartMenuMusic(BOOL bCultTheme, int nVolume, int nPriorityGroup);

    enum { MENU_MUSIC_VOLUME = 127, MENU_MUSIC_PRIORITY_GROUP = 2 };
    void StopMenuMusic();
    void StopLoadMusic();
    CExoStreamingSoundSource* AquireLoadMusic(const CResRef& cResRef);
    void StartLoadMusic();
    unsigned char GetActivePauseState();
    void QueryExitProgram();
    void OnExit();
    void SetInputActive(BOOL bActive, BOOL bClearEvents);
    void TurnOffKeyboardModal();
    BOOL IsPlayerCreature(CSWCCreature* pCreature);
    void ShowLoadScreen(BOOL bFade, BOOL bPlayMusic, BOOL bSaving);
#ifdef _XBOX
    void HideLoadScreen(BOOL bFade, BOOL bStopLoadMusic);
#else
    void HideLoadScreen(BOOL bFade, BOOL bStopLoadMusic, BOOL bUpdateScreen);
#endif
    BOOL GetLoadScreenVisible();
    CExoString& SetPlayerCharacterName(const CExoString& sName);
    CExoString& GetPlayerCharacterName();
    int GetAreaNotReadyToDisplay() { return m_nAreaNotReadyToDisplay; }
    BOOL GetViewTriggers();
    void SetViewTriggers(BOOL bViewTriggers);
    BOOL PlayLoadModuleMovies();
#ifdef _XBOX
    int PlayMovie(const CExoString& sMovie, int& nResult, BOOL bAnyButtonSkips, BOOL bNoMusic,
                  int nSoundModeFlags = 0);
#else
    int PlayMovie(const CExoString& sMovie, int& nResult, BOOL bAnyButtonSkips, BOOL bNoMusic,
                  int nSoundModeFlags);
#endif
    void StallServerCode();
#ifdef _XBOX
    int WaitForMovie();
#else
    int WaitForMovie(int nFlags);
#endif
    void StopMovie();
    void PauseMovie();
    void UnpauseMovie();
    BOOL IsOnExclusionList(OBJECT_ID oidObject);
    void InitializeMoviePlayer();
    void UpdateMoviePlayer();
    void ShutDownMoviePlayer();
    void UnloadSuperModelSet();
    BOOL IsMoviePlaying();
    BOOL AddMovieToExoArrayList(const CExoString& sMovie,
                                CExoArrayList<CExoString>& lstMovies);
    int PlayMoviesInExoArrayList(CExoArrayList<CExoString>& lstMovies,
                                 int& nResult, int nWait, int nMode,
                                 CExoArrayList<int>* lstSkippable,
                                 int nSoundModeFlags);
    BOOL AddMoveToModuleMovie(const CExoString& sMovie);
    BOOL StartMovie(const CResRef& cMovie);
    void ClearMovies();
    void IndicateObject(CSWCObject* pObject, int nFlags);

    void ShowObject(CSWCObject* pObject, BOOL bLookAt, BOOL bMoveCamera,
                   BOOL bUserAction);
    CSWCObject* SelectNearestObject(BOOL bNext, unsigned char nFilter);
    void ResetDriveAcceleration();
    void ResetDrivingTimers(float fTime);
    void DrivePlayer(unsigned char nDirection);
    void UpdateDriveMode();
    void BarkString(OBJECT_ID oidObject, const CExoString& sText,
                   const CResRef& cSound, BOOL bForceVisible);
    void StopSoundPlayingInDialog();
    BOOL IsSoundPlayingInDialog();
    BOOL GetPausedByCombat();
    void SetPausedByCombat(BOOL bPaused, unsigned char nPauseType, BOOL bForce);
    void ChangeCharacter(int nCharacter, BOOL bPlaySound);
    BOOL SetGameOver(BOOL bGameOver);
    void SetGameSpeed(float fSpeed);
    void RunDeathSequence();
    void UpdateDeathSequence();
    void SetLastPartyMemberTempKilled(OBJECT_ID oidObject);
    void SetCanSendDialog(BOOL bCanSend);
    void SetCaptureEventPlayBackRate(int nRate);
    void SetCaptureEvents(const CExoString& sFileName);
    void SetCaptureEventPlayBack(const CExoString& sFileName);
    void ReadPlayBackInputEvents();
    void HurryDeathSequence();
    BOOL GetCanSendDialog(OBJECT_ID oidSpeaker, OBJECT_ID oidListener,
                          CSWSDialog* pDialog);
    int GetClientRangedAnimation(OBJECT_ID oidAttacker, int nAttackType, BOOL bOverride, int nOverrideAnimation);
    int GetClientMeleeAnimation(OBJECT_ID oidAttacker, OBJECT_ID oidTarget,
                                unsigned short nAnimation, int nAttack, BOOL bOverride, int nOverrideAnimation);
    void AddQueuedAnim(const CExoString& sObject, unsigned short nAnimation, float fSpeed, BOOL bLoop);
    void SetLoadScreenByModuleName(const CExoString& sModule);
#ifdef _XBOX

    void MountDownloadedContent(BOOL bRemove, BOOL bShowProgress);
    void AddCorruptContentMessage();
#endif
#ifdef _XBOX
    void SetLoadMusic(const CExoString& sMusic) { m_sLoadMusic = sMusic; }
#else
#endif
    void SetLoadBarProgress(int nProgress, BOOL bUpdateHint);
    void DisplayOptionsLoadError();
    void UpdateLoadingScreenHint();
    void SetLastTarget(OBJECT_ID oidObject, BOOL bChanged);
    int SetRunScript(const CExoString& sScript);
    void UpdateRoom(const Vector& vPosition);
    void StartPazaakGame(int nSideDeck, const CExoString& sEndScript, int nWager, BOOL bTutorial,
                        OBJECT_ID oidOpponent);
    void EndPazaakGame(int nResult, int nWager, BOOL bPlayAgain,
                      OBJECT_ID oidOpponent);
    BOOL CrownFutureLeader();
    BOOL PlayRumblePattern(int nPattern);
    int StopRumblePattern(int nPattern);
    void UpdateRumble(float fDeltaTime);
    void TogglePartyFollow();
    void NextPartyFormation();
    int ChangeControlType(int nControlType);
    void SetCombatMode(int nMode);
    void UpdateCombatMode();
    void PlayerFlourishWeapons();
    unsigned char CanFlourish();

    enum FloatyTextType
    {
        FLOATY_TEXT_DAMAGE = 0, FLOATY_TEXT_HEAL = 1, FLOATY_TEXT_MISS = 2,
        FLOATY_TEXT_XP = 3, FLOATY_TEXT_LEVEL = 4,
        FLOATY_TEXT_SNEAK_ATTACK = 5, FLOATY_TEXT_SPOTTED = 6
    };
    enum FloatyTextStringRef
    {
        STRREF_FLOATY_MISS = 1373, STRREF_FLOATY_XP = 38551,
        STRREF_FLOATY_LEVEL = 32154, STRREF_FLOATY_SNEAK_ATTACK = 1391,
        STRREF_FLOATY_SPOTTED = 42403
    };
    void AddFloatyText(OBJECT_ID oidObject, unsigned char nType, int nValue);
    CExoString GetGUIString(unsigned long nStrRef);
    void SetAutoPaused(BOOL bAuto, unsigned char nPauseType);
    void SetLoadScreenHint(unsigned long nHint);
    unsigned long GetLoadScreenHint();
    void EnableVideoEffect(int nEffect);
    void DisableVideoEffect();
    void DelayNextEnemyAutoPause();
    BOOL ShowTutorialWindow(unsigned char nTutorial, OBJECT_ID oidInstigator,
                            OBJECT_ID oidTarget, unsigned long nActionParam);
    int ClearCachedCreatures(CSWCCreature* pCreature);
    void LookUpAndPerformRumbleWithCutOff(int nEntry, unsigned char nTable,
                                          const Vector& vPosition);
    int SaveOptions();
#ifdef _XBOX
    int LoadOptions();
#else
    int LoadOptions(BOOL bSetAntiAliasing);
#endif
    void DoQuickSave();
    BOOL ChangeCharacterToNextLivingPartyMember(BOOL bCheckDead, BOOL bPlaySound,
                                                unsigned char nPartyMembers);
#ifdef _XBOX
    BOOL ChangeCharacterToNextLivingPartyMember(BOOL bCheckDead, BOOL bPlaySound);
#endif
    void HideMovieFadePanel();
    void PauseAllSoundsForMovieLostFocus();
    void ResumeStreamMusicForMovie();
    ~CClientExoAppInternal();
    CClientExoAppInternal();

    enum { CAPTURE_PLAYBACK_DEFAULT_RATE = 30 };
    static const unsigned long VIDEO_MODE_UNSET = 0xFFFFFFFF;
    static const unsigned char TEXTURE_PACK_UNSET = 0xFF;

    enum { CLIENT_VIDEO_EFFECT_DISABLED = -2, AUTO_PAUSE_TYPE_UNSET = 0xFF,
           TUTORIAL_REASON_UNSET = 0xFF };
    CExoString GetLoadMusicByModuleName(const CExoString& sModule);
    void SetPauseState(unsigned char nPauseState, BOOL bPause,
                      CExoLinkedList<OBJECT_ID>* pExclusionList);
    void ClearPauseExclusionList();

    enum { LOAD_SCREEN_HINT_INTERVAL = 10000, STORY_HINT_AREAS = 10 };

    enum { LOAD_SCREEN_HINT_GAMEPLAY = 1, LOAD_SCREEN_HINT_STORY = 2 };
    int GetNextLoadScreenHintSTRREF(const CExoString& sModule,
                                    unsigned char nHintType);
    void BusyWaitMenuMusic();
    void BusyWaitMuteSound();
    void SetMouseMode(unsigned char nMode);
    int GetIsJoystickConnected();
#ifndef _XBOX
    void SetToolTipInstantMode(BOOL bInstant);
#endif
    void CancelMovie();
    void FadeAndStopStreamingSoundSource(CExoStreamingSoundSource* pSource,
                                         unsigned long nFadeTime);
    void StartCreditSequence(const Vector& vColor, const CExoString& sMusic);
    void StopCreditSequence();
    void PlayCharacterSelectSound(CSWCCreature* pCreature);
    void EnableMouseAtEndOfLoadModuleMovie();
    void SetEvilEndingHackInProgress(BOOL bInProgress);
    void DoScreenShot();
    BOOL AddMovieToMovieQueue(const CExoString& sMovie, int nFlags);
    int PlayMovieQueue(int nFlags);
    BOOL IsValidResolution(unsigned long nWidth, unsigned long nHeight);
    CExoString GetDisplayCharacterForKey(int nKey);
    BOOL DontUseThisSetPlayerCreature(OBJECT_ID oidObject);
    void UpdateHostileHilite(float fElapsedTime);

    CSWMiniGameObjectArray* m_pMiniGameObjectArray;
    CClientOptions* m_pClientOptions;
    CServerInfo* m_pServerInfo;
    CClientAIMaster* m_pClientAIMaster;
    CNetLayer* m_pNetLayer;
    CGameObjectArray* m_pGameObjectArray;
    CSWCModule* m_pModule;
    CExoLinkedList<CSWCPlayer> m_lstPlayerList;
    OBJECT_ID m_nPlayerCreatureId;
    CWorldTimer* m_pWorldTimer;
    CWorldTimer* m_pCombatTimer;
    CWorldTimer* m_pPauseTimer;
    CWorldTimer* m_pAnimationTimer;
    CConnectionLib* m_pConnectionLib;
    CSWCJournal* m_pQuestJournal;
    CSWCWorldJournal* m_pWorldJournal;
    CGuiInGame* m_pGuiInGame;
    int m_nMainMenuPanel;
    int m_nLoadGamePanel;
    int m_nSaveGamePanel;
    int m_nPlayModulePanel;
    int m_nLoadModulePanel;
    OBJECT_ID m_oidContainerOpened;
    int m_nLevelUpPanel;
    int m_nPageInternet;
    int m_nServerListPanel;
    int m_nSplashPanel;
    CCharacterGenerationPanel* m_pCharGenPanel;

    struct CPazaakData
    {
        CPazaakData()
        {
            m_bIsRunning = FALSE;
            m_nResult = 0;
            m_nWager = 0;
            m_nSideDeck = 0;
        }
        ~CPazaakData();
        BOOL m_bIsRunning;
        CExoString m_sEndScript;
        int m_nWager;
        int m_nResult;
        int m_nSideDeck;
    } m_PazaakState;
    CExoFile* m_pCaptureEventFile;
    int m_nCaptureEvents;
    int m_nCaptureEventPlayBack;
    int m_nCaptureEventPlayBackRate;
    CExoLinkedList<CPlayBackEventNode> m_lstPlayBackEvents;
    int m_nInputClass;
    int m_nLastInputClass;
    int m_nHitCheckMaterialMask;
    unsigned char m_bPlayBackInputEnd;

    float m_fCameraZoom;
    float m_fCameraYawDelta;
    float m_fCameraPitchDelta;
    Vector m_vCameraPosition;
    Vector m_vCameraTarget;
    int m_nCameraScrollX;
    int m_nCameraScrollY;
    int m_nCameraScrollZ;
    BOOL m_bClientImeUI;
    CExoImeUI* m_pImeUI;
#ifdef _XBOX
    BOOL m_bCameraTiltActive;
#else
    int m_nDriveMode;
#endif
    int m_nDriveStopTimeLow;
    int m_nDriveStopTimeHigh;
    int m_nDriveTimeLow;
    int m_nDriveTimeHigh;
    int m_nDriveInputTimeLow;
    int m_nDriveInputTimeHigh;
    BOOL m_bDriveAborted;
    int m_anKeyboardModal[7];
#ifdef _XBOX
    SAnalogMove m_AnalogMove;
    float m_fAnalogTurn;
#else
    SAnalogInput m_AnalogInput;
#endif
    CExoMoviePlayer* m_pMoviePlayer;
    unsigned char m_aMoviePlayerState[0xC];
    CExoString m_sClientName;
    int m_nClientLanguage;
    unsigned short m_nServerMode;
    CSWCMessage* m_pSWCMessage;
    BOOL m_bScreenShot;
    char m_szScreenShot[SCREENSHOT_NAME_LENGTH];
    CExoLinkedList<CQueuedAnim> m_lstPlayerAnimations;

    float m_fPlayerAnimationTime;
    OBJECT_ID m_oidPlayerAnimationTarget;
    int m_nPlayerAnimation;
    int m_nPlayerAnimationFlags;
    unsigned char m_nPlayerAnimationState;
    unsigned char m_aUnmapped17D[11];
    BOOL m_bSuppressLoadBar;
    BOOL m_bLoadBarState;
    CExoLinkedList<OBJECT_ID> m_lstHitcheckIgnoreList;
    int m_nDebugMode;
    int m_nDebugFlags;
    int m_nDebugTarget;

    unsigned long m_nVideoMode;
    unsigned char m_nTexturePack;
    BOOL m_bEndGamePending;
    BOOL m_bShowEndGameDeathMessage;
    BOOL m_bGuiGameSlow;
    unsigned char* m_pCharacterFile;
    unsigned long m_nCharacterFileSize;
    BOOL m_bCharacterFileSubDir;
    CClientMsgSysAdmin* m_pClientMsgSysAdmin;
    CSoundSetList* m_pSoundSetList;
    CResRef* m_pItemDropSounds;
    SPauseState m_PauseState;
    CExoLinkedList<OBJECT_ID>* m_pPauseExclusionList;
    BOOL m_bViewTriggers;
    CExoArrayList<CExoString> m_aCDKeys;
    CExoString m_sEndMovie;
    BOOL m_bStartMenuMusicOnMovieEnd;
    BOOL m_bSendAreaLoadedMessageAfterMovie;
    BOOL m_bMoviePending;
    BOOL m_bMovieDisabled;
    BOOL m_bSkipIntro;
    BOOL m_bEnableMouseAtEndOfLoadModuleMovie;
    BOOL m_bClientInitialized;
    BOOL m_bApplicationIdsMatch;
    Vector m_vLastWalkToPoint;
    unsigned char m_aUnmapped218[8];
    BOOL m_bInStartNewModule;
    OBJECT_ID m_oidLastDialogSpeaker;
    BOOL m_bCanSendDialog;
    int m_nCanSendDialogTime;
    BOOL m_bDialogSent;
    BOOL m_bDialogModelsSent;
    CExoStreamingSoundSource* m_pMenuMusic;
    CExoStreamingSoundSource* m_pLoadMusic;
    BOOL m_bSaveStallEventSuppressed;
    BOOL m_bRenderTilePathNodes;
    class CSWCVisualEffect* m_pWalkToRingVFX;
    BOOL m_bModuleServicesPending;
    BOOL m_bExitGame;
    BOOL m_bExitGamePending;
    BOOL m_bReachedMainMenu;
    BOOL m_bShowWalkToRingVFX;
#ifdef _XBOX
    unsigned char m_nCodeWord;
#endif

    int m_nCharacterExportState;
    BOOL m_bShutDownToMainMenuPending;
    BOOL m_bOptionsPanelOpen;
    BOOL m_bAreaSoundsHeld;
    CSWParty* m_pSWParty;
    CSWGuiManager* m_pSWGuiManager;
    CSWGuiLoadScreen* m_pGuiLoadScreen;
    CSWGuiLegalScreen* m_pLegalScreen;
    CSWGuiMainMenu* m_pMainMenu;
    CSWGuiPanel* m_pStartupPanel;
    int m_nAreaNotReadyToDisplay;
    OBJECT_ID m_oidReattachedCreature;
    BOOL m_bPlayerCharacterNameSet;
    CExoString m_sPlayerCharacterName;
    int m_nControlType;
    CSWPlayerControl* m_pPlayerControl;

    float m_fDriveActionDelay;

    CExoArrayList<CNearestStruct> m_aNearestObjects;
    int m_nLastTarget;
#ifndef _XBOX
    OBJECT_ID m_oidLastClickedOnTarget;
#endif
    BOOL m_bInputDisabled;
    int m_nGameOver;
    BOOL m_bGameOverPending;

    unsigned long m_nDeathSequenceLastTime;
    float m_fDeathSequenceElapsed;
    float m_fDeathSequenceScale;
    OBJECT_ID m_oidLastPartyMemberTempKilled;
    CExoArrayList<CExoString> m_aMoveToModuleMovies;
#ifndef _XBOX
    CExoArrayList<CExoString> m_aMovieQueue;
    CExoArrayList<int> m_aMovieQueueFlags;
#endif
    CExoString m_sLoadScreenImage;
    CExoString m_sLoadMusic;
    BOOL m_bShowLoadScreen;
    int m_nLoadFromIFO;
    CExoArrayList<CHostileHilite> m_aHostileHilites;
    int m_nCombatMode;
    BOOL m_bEnemySighted;
    BOOL m_bMineSighted;
    BOOL m_bRunScript;
    CExoString m_sRunScript;
    OBJECT_ID m_oidFutureLeader;
#ifdef _XBOX

    BOOL m_bMinGlobalRim;
#endif
    int m_nLoadingSaveGame;
    CExoArrayList<CSWRumblePattern> m_aRumblePatterns;
    CExoArrayList<CSWRumbleInstance> m_aRumbleInstances;
    CExoArrayList<CGuiStringStruct> m_aGuiStrings;
    OBJECT_ID m_oidInvisibleTarget;
    float m_fTargetInvisibleTime;

    float m_fMovingTargetTime;

    float m_fStatusSummaryDelay;
    float m_fEndGamePendingDelay;
    float m_fTargetChanging;
    SPauseFlags m_PauseFlags;
#ifndef _XBOX
    BOOL m_bTogglePause;
    SAutoPauseFlags m_AutoPauseFlags;
#endif
    unsigned char m_nTogglePauseType;
    float m_fEnemyAutoPauseDelay;
    float m_fEnemyAutoPauseTimer;

    float m_fCombatAutoPauseTimer;
    unsigned char m_nDelayedAutoPauseType;
    float m_fEnemyAutoPauseCooldown;
    float m_fMineSightedTime;
    int m_nEnemyAutoPauseCount;
    int m_nVideoEffect;
    OBJECT_ID m_oidTutorialInstigator;
    OBJECT_ID m_oidTutorialTarget;
    unsigned long m_nTutorialActionParam;
    unsigned char m_nTutorialReason;
    OBJECT_ID m_oidCachedCreature;
    CSWCCreature* m_pCachedCreature;
    CExoStreamingSoundSource* m_pEvilEndingHackSound;
#ifndef _XBOX
    int m_nMouseX;
    int m_nMouseY;
    int m_nLastMouseX;
    int m_nLastMouseY;
    int m_nMouseHidden;
    float m_fMouseHideTime;
#endif
    unsigned long m_nAttackMashTutorialTimer;
    unsigned char m_aLoadSteps[8];

    enum { INPUT_HISTORY_LENGTH = 10 };
    unsigned long m_anInputHistory[INPUT_HISTORY_LENGTH];
    unsigned char m_nInputHistoryCount;
    CLiveContentStruct m_aLiveContentNames[7];
    unsigned long m_nLoadScreenHintUpdateTimer;
    unsigned long m_nLoadScreenStartTime;
    unsigned char m_nGamePlayHint;
    unsigned char m_anStoryHint[STORY_HINT_AREAS];
    BOOL m_bMainMenuTransition;
    unsigned char m_nModuleResourcesLoaded;
    BOOL m_bEndGameInputLocked;
    int m_nEndGameInputLockTime;
#ifndef _XBOX
    BOOL m_bCharacterChangeInProgress;
    OBJECT_ID m_oidMouseOverTarget;
    Vector m_vMouseOverPosition;
    BOOL m_bCreditSequenceInProgress;
    BOOL m_bEvilEndingHackInProgress;
    int m_nSoundPausedByCombat;

    CExoArrayList<CSWGuiInterfaceAction> m_aDefaultActions;
    unsigned char m_nSuperModelSet;
#else
    BOOL m_bMissingFilePending;
    BOOL m_bCharacterChangeInProgress;
    unsigned char m_nSuperModelSet;
    int m_nMissingFileType;

#endif
};

class CSWCPlayer
{
public:
    virtual CSWCDungeonMaster* AsSWCDungeonMaster() { return NULL; }  // PC 0x004065A0 GOG 0x00406570 Xbox 0x00316120
    unsigned long m_nPlayerId;
    int m_nLanguage;
    CExoString m_sPlayerName;
    CSWPortrait m_cPrimaryPCPortrait;
    unsigned short m_nPrimaryPCPortraitId;

    OBJECT_ID m_oidControlledObject;

    OBJECT_ID m_oidPrimaryPC;
    OBJECT_ID GetPrimaryPC() { return m_oidPrimaryPC; }
    CExoString m_sPrimaryPCName;
    void SetPrimaryPCPortraitResRef(CResRef cPortrait);
    void SetPrimaryPCPortraitId(unsigned short nPortraitId);
    unsigned long GetPlayerId() { return m_nPlayerId; }
    CSWCPlayer(unsigned long nPlayerId);
};

#include "exobase.h"

class CClientMsgSysAdmin
{
public:
    int GetTokenPair(unsigned char* pData, unsigned long nSize,
                     CExoString& sCategory, CExoString& sName,
                     CExoString& sValue);
    BOOL SendSysAdminToServerMessage(const CExoString& sMessage);
    BOOL SendSysAdminToServerBootPlayer(unsigned long nPlayerId);
    BOOL SendSysAdminToServerBanPlayer(unsigned long nPlayerId);
    BOOL SendSysAdminToServerChangeSAPassword(const CExoString& sPassword);
    BOOL SendSysAdminToServerChangeGMPassword(const CExoString& sPassword);
    BOOL HandleServerToSysAdminMessage(unsigned char* pData,
                                       unsigned long nSize);
};

#endif

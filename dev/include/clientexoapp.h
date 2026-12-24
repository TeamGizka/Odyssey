#ifndef __CLIENTEXOAPP_H__
#define __CLIENTEXOAPP_H__

#define GUI_STRREF_ITEM_RANGE 38565

#define GUI_STRREF_ITEM_ON_HIT 38583
#define GUI_STRREF_CHANCE 38574
#define GUI_STRREF_SECONDS 47878
#define GUI_STRREF_DC 49135

#define GUI_STRREF_ITEM_DEFENCE_BONUS 38593
#define GUI_STRREF_ITEM_MAX_DEXTERITY_BONUS 42144
#define GUI_STRREF_VERSUS 1395

#define GUI_STRREF_DAMAGE_PHYSICAL 38552
#define GUI_STRREF_DAMAGE_UNIVERSAL 38553
#define GUI_STRREF_DAMAGE_ACID 38554
#define GUI_STRREF_DAMAGE_COLD 38555
#define GUI_STRREF_DAMAGE_LIGHT_SIDE 38556
#define GUI_STRREF_DAMAGE_ELECTRICAL 38557
#define GUI_STRREF_DAMAGE_FIRE 38558
#define GUI_STRREF_DAMAGE_DARK_SIDE 38559
#define GUI_STRREF_DAMAGE_SONIC 38560
#define GUI_STRREF_DAMAGE_ION 38561
#define GUI_STRREF_DAMAGE_BLASTER 38562
#define GUI_STRREF_DAMAGE_POISON 41903
#define GUI_STRREF_PATH_TO_TARGET_BLOCKED 47859
#define GUI_STRREF_RETURN_TO_SPACEPORT 32179
#define GUI_STRREF_RETURN_TO_EBON_HAWK 42120

#define GUI_STRREF_ITEM_SINGLE_USE 783
#define GUI_STRREF_ITEM_USES 41899
#define GUI_STRREF_UNLIMITED 41900
#define GUI_STRREF_ITEM_SAVES 41935
#define GUI_STRREF_ITEM_SKILLS 41936
#define GUI_STRREF_ITEM_FORCE_RESIST 41930
#define GUI_STRREF_ITEM_VULNERABILITY 41898
#define GUI_STRREF_ITEM_RESTRICTED_TO 41934

#define GUI_STRREF_ITEM_ATTACK_MODIFIER 38566

const unsigned short FEEDBACK_MESSAGE_JOURNAL_UPDATED = 184;

const unsigned short FEEDBACK_MESSAGE_CHARACTER_EXPORT_SUCCESS = 216;
const unsigned short FEEDBACK_MESSAGE_CHARACTER_EXPORT_FAILED = 217;

const unsigned short FEEDBACK_MESSAGE_SAVE_GAME_STARTED = 225;
const unsigned short FEEDBACK_MESSAGE_SAVE_GAME_FINISHED = 226;

class CCharacterGenerationPanel;
class CClientAIMaster;
class CExoFile;
class CExoStreamingSoundSource;
class CGuiInGame;
class CResRef;
class CSoundSetList;
class CSWCCMessageData;
class CSWCPlaceable;
class CSWCSoundObject;
class CSWCTrigger;
class CSWCVisualEffect;
class CSWMiniGame;
class CSWMiniGameObjectArray;
class CSWSDialog;
class CServerInfo;
class Vector;
class CAurCamera;
#include "exobase.h"
#include "gameobjectarray.h"
#include "netlayer.h"

class CSWCArea;
class CSWCDoor;
class CSWCProjectile;

class CClientExoAppInternal;

enum ClientInputClass
{
    INPUT_CLASS_GAME = 0,

    INPUT_CLASS_MINIGAME = 1,
    INPUT_CLASS_GUI = 2,

    INPUT_CLASS_DIALOG = 3,
    INPUT_CLASS_FREE_LOOK = 4
};

enum ClientMouseHideFlags
{

    MOUSE_HIDE_MINIGAME = 1,
    MOUSE_HIDE_CAMERA_ROTATE = 0x20
};

#define MOUSE_HIDE_ALL 0xffff
class CNetLayer;
class CSWCPlayer;
class CSWGuiManager;
class CSWGuiStore;
class CPathfindInformation;
class CSWCCreature;
class CSWCArea;
class CWorldTimer;
class CSWCModule;
class CSWCObject;
class CAurObject;
template <class T> class List;
class CGameObjectArray;
class CClientOptions;
class CSWParty;
class CSWCItem;
class CSWCModule;
class CSWCJournal;
class CSWCMessage;
class CSWCAreaOfEffectObject;
class CSWCWorldJournal;
class CGuiAreaLoadscreen;
class CClientMsgSysAdmin;

class CExoLinkedList;
class CExoString;

class CConnectionLib;
class CExoImeUI;

extern float g_fFPS;

class CClientExoApp : public CBaseExoApp
{
public:

    enum ServerMode
    {
        SERVER_MODE_RESET = 0,
        SERVER_MODE_RUN_REQUESTED = 1,
        SERVER_MODE_CHARACTER_LOGIN = 2
    };
    static const unsigned char TUTORIAL_USE_FRIENDLY_FORCE_POWER = 3;
    static const unsigned char TUTORIAL_USE_HOSTILE_FORCE_POWER = 4;
    static const unsigned char TUTORIAL_RECEIVE_JOURNAL_ENTRY = 14;
    static const unsigned long TUTORIAL_BASH = 33;
    static const unsigned char TUTORIAL_ATTACK = 34;
    static const unsigned char TUTORIAL_ATTACK_BUTTON_MASH = 35;




    static const unsigned long ATTACK_MASH_TUTORIAL_DELAY = 3000;
    static const unsigned long TUTORIAL_RETURN_TO_BASE_BUTTON = 39;
    static const unsigned char TUTORIAL_PARTY_SELECTION = 41;




    CClientExoApp();
    ~CClientExoApp();

    virtual void PlayerListChange(unsigned long nPlayerId, BOOL bAdded,
                                  BOOL bGuaranteed = FALSE);
    virtual int HandleMessage(unsigned long nPlayerId, unsigned char* pMessage,
                              unsigned long nSize, BOOL bGuaranteed);
    virtual float GetFPS() { return g_fFPS; }  // PC 0x005EE350  Xbox 0x0001C1A0
    virtual BOOL ContinueMessageProcessing();
    virtual CNetLayer* GetNetLayer();
    virtual void ShutDownToMainMenu();
    void ShowServerMem();
    BOOL IsHostingServer();
    virtual CConnectionLib* GetConnectionLib();
    virtual CExoLocString* GetModuleDescription();
    virtual unsigned long GetApplicationId();
    CGuiAreaLoadscreen* StartLoadBar(int nType, char* sImage, BOOL bShow);

    CSWCModule* GetModule();
    CSWCMessage* GetSWCMessage();
    CGuiInGame* GetInGameGui();
    CSWGuiStore* GetStorePanel();
    CSWGuiManager* GetSWGuiManager();
    CSWCCreature* GetCreatureByGameObjectID(OBJECT_ID nId);
    CSWCModule* GetModuleByGameObjectID(OBJECT_ID oidObject);
    CSWCAreaOfEffectObject* GetAreaOfEffectByGameObjectID(
        OBJECT_ID oidObject);
    CSWCSoundObject* GetSoundObjectByGameObjectID(OBJECT_ID oidObject);
    CSWCWorldJournal* GetWorldJournal();
    void DestroyWorldJournal();
    BOOL GetInStartNewModule();
    void SetInStartNewModule(BOOL bInStartNewModule);
    CSWCDoor* GetDoorByGameObjectID(OBJECT_ID oidObject);
    CSWCPlaceable* GetPlaceableByGameObjectID(OBJECT_ID oidObject);
    void SetPausedByCombat(BOOL bPaused, unsigned char nPauseType, BOOL bForce);

    enum AutoPauseReason
    {

        AUTOPAUSE_ENEMY_SIGHTED = 1,
        AUTOPAUSE_END_OF_COMBAT_ROUND = 5,
        AUTOPAUSE_ACTION_MENU_USED = 7,
        AUTOPAUSE_NEW_TARGET = 8,
        AUTOPAUSE_PARTY_MEMBER_KILLED = 9,
        AUTOPAUSE_MINE_SIGHTED = 11
    };
    static const unsigned char TUTORIAL_HOSTILE_CREATURE_ENCOUNTERED = 21;
    BOOL GetPausedByCombat();
    CSWMiniGame* GetMiniGame();
    BOOL StartMovie(const CResRef& cMovie);
    void SetAutoPaused(BOOL bAuto, unsigned char nPauseType);
    int GetCombatMode();
    BOOL GetAutoPaused();
    void PlayerFlourishWeapons();
    CWorldTimer* GetWorldTimer();
    CWorldTimer* GetPauseTimer();
    CSWCObject* GetGameObject(OBJECT_ID oidObject);
    OBJECT_ID ServerToClientObjectId(OBJECT_ID oidServer);
    void DebugValidatePosition(OBJECT_ID oidArea, OBJECT_ID oidCreature, Vector vPosition);
    BOOL DebugValidatePath(OBJECT_ID oidCreature, BOOL bTempWayPoints);
    BOOL DebugValidatePath_Point(CSWSArea* pArea, Vector vPoint);
    BOOL DebugValidatePath_Segment(CSWSArea* pArea, CPathfindInformation* pPathfind, Vector vStart, Vector vEnd);
    void BarkString(OBJECT_ID oidObject, const CExoString& sText,
                   const CResRef& cSound, BOOL bForceVisible);
    void StopSoundPlayingInDialog();
    BOOL IsSoundPlayingInDialog();
    CGameObjectArray* GetGameObjectArray();
    CSWMiniGameObjectArray* GetMGOArray();
    int GetHitCheckMaterialMask();
    CClientOptions* GetClientOptions();
    int GetInputClass();
    BOOL GetInFreeLook();
    CExoString GetDisplayCharacterForKey(int nKey);
    int GetPazaakResults(int* pnResult, int* pnWager);
    void SetEndGamePending(BOOL bPending, float fDelay, BOOL bShowDeathMessage);
    BOOL GetDisplayEndGameGui();
    void EnableVideoEffect(int nEffect);
    void DisableVideoEffect();
    int GetVideoEffectType();
    CSWParty* GetSWParty();
    void NextPartyFormation();
    CSWCCreature* GetPlayerCreature();
    OBJECT_ID GetPlayerCreatureId();

    enum { GUI_STRREF_ITEM_PROPERTY_HEADING = 0x609, GUI_STRREF_NONE = 363,
           GUI_STRREF_ATTACK = 375, GUI_STRREF_DAMAGE = 31385,
           GUI_STRREF_PHYSICAL = 38552,
           GUI_STRREF_FEATS_REQUIRED = 38536,
           GUI_STRREF_ITEM_CRITICAL_THREAT = 38571,
           GUI_STRREF_NO_DESCRIPTION = 32172 };

    enum { GUI_STRING_SECURITY = 329, GUI_STRING_BASH = 368 };

    enum
    {
        GUI_STRING_OPEN = 365,
        GUI_STRING_USE = 366,
        GUI_STRING_DISABLE_MINE = 370,
        GUI_STRING_DIALOG = 371,
        GUI_STRING_RECOVER_MINE = 1531,
        GUI_STRING_NO_ACTION = 32236
    };
    CExoString GetGUIString(unsigned long nStrRef);
    void GetGUIString(CExoString& sText, unsigned long nStrRef);
    void GetGUIString(CExoString* pText, unsigned long nStrRef);
    BOOL GetCharacterChangeInProgress();

    BOOL ShowTutorialWindow(unsigned char nTutorial, OBJECT_ID oidInstigator,
                            OBJECT_ID oidTarget, unsigned long nActionParam);
    int SaveOptions();
    int LoadOptions();
#ifdef _XBOX
    void SetMinGlobalRim(BOOL bMinGlobalRim);
#endif
    int SetTexturePack(unsigned char nTexturePack);
    unsigned char GetCurrentTexturePack();
    CClientMsgSysAdmin* GetClientSysAdminMessenger();
    void SetMouseMode(unsigned char nMode);
    CSWCJournal* GetQuestJournal();
    void DestroyQuestJournal();
    void CreateWorldJournal();
    int GetClientLanguage();
    void SetClientLanguage(int nLanguage);
    void ExitProgram();
    void BusyWaitMenuMusic();
    CExoString GetClientName();
    void SetClientName(const CExoString& sName);
    CExoString& SetPlayerCharacterName(const CExoString& sName);
    void DisableInput();
    CExoString GetLoadMusicByModuleName(const CExoString& sModule);
    void SetLoadMusic(const CExoString& sMusic);
    void SetLoadScreenByModuleName(const CExoString& sModule);
    void ShowLoadScreen(BOOL bFade, BOOL bPlayMusic, BOOL bSaving);
    BOOL GetLoadScreenVisible();
    void HandleInputEvent(int nEvent, int nState);
    int GetNextLoadScreenHintSTRREF(const CExoString& sModule,
                                    unsigned char nHintType);
    void SetLoadScreenHint(unsigned long nHint);
    unsigned long GetLoadScreenHint();
    void ShowMouse(int nFlags);
    void HideMouse(int nFlags);
    int GetLastTarget();
    CAurCamera* GetModuleCamera();
    BOOL ChangeCharacterToNextLivingPartyMember(BOOL bCheckDead, BOOL bPlaySound,
                                                unsigned char nPartyMembers);
#ifdef _XBOX
    BOOL ChangeCharacterToNextLivingPartyMember(BOOL bCheckDead, BOOL bPlaySound);
#endif
#ifdef _XBOX

    void SetInputClass(int nClass);
    void SetInputClass(int nClass, BOOL) { SetInputClass(nClass); }  // PC 0x005EDA60
#else
    void SetInputClass(int nClass, BOOL bHideInterface);
#endif
    CSWCItem* GetItemByGameObjectID(OBJECT_ID nId);
    BOOL CreatureAcquireItem(OBJECT_ID oidObject, const CResRef& cResRef);
    void OnCDChange();
    void OnExit();
    void OnGainFocus();
    void OnLostFocus();
    void OnPlayModulePanelExit(BOOL bExit);
    void OnVideoChange();
    void EndPazaakGame(int nResult, int nWager, BOOL bPlayAgain,
                      OBJECT_ID oidOpponent);
    BOOL SetVideoMode(unsigned long nVideoMode);
    void ReadAndSetVideoMode(BOOL bStartup, BOOL bFullScreen);
    unsigned long GetCurrentVideoMode();
    unsigned long GetNearestVideoMode(unsigned long nWidth, unsigned long nHeight, unsigned char nBitsPerPixel, unsigned long nRefreshRate);
    unsigned long GetVideoMode(unsigned long nWidth, unsigned long nHeight, unsigned char nBitsPerPixel, unsigned long nRefreshRate);
    BOOL GetVideoModeSpec(unsigned long nVideoMode, unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnBitsPerPixel, unsigned long* pnRefreshRate);
    BOOL IsValidResolution(unsigned long nWidth, unsigned long nHeight);
    BOOL GetAllowHighMonitorFrequency();
    BOOL IsMoviePlaying();
    BOOL GetCreditSequenceInProgress();
    void SetCreditSequenceInProgress(BOOL bInProgress);
    void SetInputActive(BOOL bActive, BOOL bClearEvents);
    void InitializeClientOptions();
    void SetOptionsPanelOpen(BOOL bOpen);
    void SetPointerToCharGenPanel(CCharacterGenerationPanel* pPanel);
    int GetCaptureEvents();
    void SetCaptureEvents(const CExoString& sFileName);
    CExoFile* GetCaptureEventFile();
    void TurnOffKeyboardModal();
    BOOL GetLoadBarState();
    void SetEndMovie(const CExoString& sMovie);
    CExoString GetEndMovie();
    BOOL GetDisableMovies();
    BOOL GetDisableIntroMovies();
    void PauseMovie();
    void UnpauseMovie();
    void SetSendAreaLoadedMessageAfterMovie();
    void ReloadDynamicEventDescriptions();
    void EndLoadBar();
    void CreateQuestJournal();
    void AddFeedbackMessage(unsigned short nType, CSWCCMessageData* pMessage,
                            const CExoString& sString);
    unsigned char* GetCharacterFileBuffer();
    unsigned long GetCharacterFileSize();
    BOOL GetCharacterFileSubDir();
    void ResetCharacterFile();
    int GetCaptureEventPlayBack();

    void SetCaptureEventPlayBack(const CExoString& sFileName);
    void SetCaptureEventPlayBackRate(int nRate);
    BOOL IsClientImeUI();
    CExoImeUI* GetImeUI();
    void CancelMovie();
    void StopMovie();
    void QueryExitProgram();
    BOOL GetQuitClicked();
    void SetQuitClicked(BOOL bQuitClicked);
    BOOL GetWMCLOSEQuery();
    void SetWMCLOSEQuery(BOOL bQuery);
    BOOL GetReachedMainMenu();
    void RestartMoviesIfNecessary();
    BOOL IsClientInitialized();
    void SetEventDescriptions();
    BOOL Initialize();
    int Uninitialize();
#ifndef _XBOX
    BOOL StartServices(BOOL bPlayLoadMusic, const CExoString& sModule,
                       const CExoString& sLoadMusic, const CExoString& sLoadScreen,
                       unsigned long nPlayerId);
#endif
    void StopServices();
    void CleanUpModuleServices();
    void SetContainerOpened(OBJECT_ID oidContainer);
    OBJECT_ID GetContainerOpened();
    void SetLoadStep(int nStep, unsigned char cValue);
    void SetLoadBarProgress(int nProgress, BOOL bUpdateHint);
    int GetLoadBarProgress();
    void BeginIntro();
    void DisplayMainMenu(BOOL bScanContent);
    void DestroyMainMenuPanel();
#ifdef _XBOX

    void StartServices(BOOL bPlayLoadMusic, const CExoString& sModule, const CExoString& sLoadMusic, const CExoString& sLoadScreen, unsigned long nPlayerId);
#endif
    void DisplayStartScreen();
    void ShutDownLegalScreen();
    void StartMenuMusic(BOOL bCultTheme, int nVolume, int nPriorityGroup);
    void StopMenuMusic();
    void StopLoadMusic();
#ifdef _XBOX

    void HideLoadScreen(BOOL bFade);
    void HideLoadScreen(BOOL bFade, BOOL bUpdateScreen) { HideLoadScreen(bFade); }  // PC 0x005EDA90
#else
    void HideLoadScreen(BOOL bFade, BOOL bUpdateScreen);
#endif
    BOOL MainLoop();
    void EnableMouseAtEndOfLoadModuleMovie();

    enum { RUMBLE_TABLE_FOOTSTEPSOUNDS = 0, RUMBLE_TABLE_VISUALEFFECTS = 1 };
    void LookUpAndPerformRumbleWithCutOff(int nEntry, unsigned char nTable,
                                          const Vector& vPosition);
    BOOL GetPlayerMovementInput();
    void JournalUpdated(BOOL bFromServer, BOOL bActive, const CExoString& sName);
    BOOL GetObjectName(OBJECT_ID oidObject, CExoString& sName);
    void SetCharacterFile(unsigned long nDataSize, unsigned char* pCharacterData,
                          BOOL bSubDir);
    void UnloadModule();
    CSWCModule* CreateModule();
    CWorldTimer* GetAnimationTimer();
    CSWCPlayer* GetPlayerByGameObjectID(OBJECT_ID oidObject);
    CSWCArea* GetAreaByGameObjectID(OBJECT_ID oidObject);
    CSWCTrigger* GetTriggerByGameObjectID(OBJECT_ID oidObject);
    CSWCProjectile* GetProjectileByGameObjectID(OBJECT_ID oidObject);
    BOOL GetPauseState(unsigned char nPauseType);
    void SetPauseState(unsigned char nPauseState, BOOL bPause,
                      CExoLinkedList<OBJECT_ID>* pExclusionList);
    void ReprocessExclusionList();
    CWorldTimer* GetActiveTimer(OBJECT_ID oidObject);
    void ClearPauseExclusionList();
    void AddToPauseExclusionList(OBJECT_ID oidObject);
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
    BOOL SendCharacterResponse(BOOL bAccept);
    void AddCDKey(const CExoString& sCDKey);
    CExoString GetCDKey(int nKey);
    int GetNumCDKeys();
    void ClearAllCDKeys();
    int GetPlayModulePanel();
    int GetLoadModulePanel();
    CClientAIMaster* GetClientAIMaster();
    CExoLinkedList<CSWCPlayer>* GetPlayerList();
    CSWCPlayer* GetPlayerByPlayerID(unsigned long nPlayerId);
    CSWCPlayer* GetPlayerByPlayerName(const CExoString& sPlayerName);
    CServerInfo* GetServerInfo();
    void AttachPlayerGameObjectToArea();
    BOOL InitializeInGameGUI();
    void ServerModeChange(unsigned char nServerMode);
    short GetServerMode();
    int WalkPlayerToPoint(float fX, float fY, float fZ, BOOL bRun, OBJECT_ID oidTarget);
    void AddObjectToHitcheckIgnoreList(OBJECT_ID oidObject);
    void AddObjectModelDirectlyToIgnoreList(OBJECT_ID oidObject,
                                           List<CAurObject*>* pIgnoreList);
    OBJECT_ID GetLastDialogSpeaker();
    void SetLastDialogSpeaker(OBJECT_ID oidSpeaker);
    void RemoveObjectFromHitcheckIgnoreList(OBJECT_ID oidObject);
    void EmptyHitcheckIgnoreList();
    int SetPlayerCreature(OBJECT_ID oidObject);
    virtual void SetApplicationIdsMatch(BOOL bMatch);
    CSoundSetList* GetSoundSetList();
    CResRef GetItemDropSound(unsigned char nType);
    void SetStartMenuMusicOnMovieEnd(BOOL bValue);
    void RenderTilePathNodes(BOOL bRender);
    BOOL GetRenderTilePathNodes();
    CSWCPlayer* GetPlayerByCreatureName(const CExoString& sCreatureName);
    unsigned char GetActivePauseState();
    CSWCVisualEffect* GetWalkToRingVFX();
    BOOL GetShowWalkToRingVFX();
    BOOL IsPlayerCreature(CSWCCreature* pCreature);
    CExoString& GetPlayerCharacterName();
    BOOL GetPlayerCharacterSet();
    int GetAreaNotReadyToDisplay();
    void SetAreaNotReadyToDisplay(BOOL bNotReady);
    BOOL PlayLoadModuleMovies();
    int PlayMovie(const CExoString& sMovie, int& nResult, BOOL bAnyButtonSkips, BOOL bNoMusic);
    BOOL AddMoveToModuleMovie(const CExoString& sMovie);
    CExoArrayList<CExoString>* GetMoveToModuleMovies();
    void IndicateObject(CSWCObject* pObject, int nFlags);
    CSWCObject* SelectNearestObject(BOOL bNext);
    BOOL ReattachCreatureToScene(OBJECT_ID oidObject);
    void ResetDriveAcceleration();
    void EnableInput();
    BOOL DismissInGameGUI();
    void ChangeCharacter(int nCharacter, BOOL bPlaySound);
    BOOL GetControlledCharacterDead();
    BOOL SetGameOver(BOOL bGameOver);
    void RunDeathSequence();
    int GetGameOver();
    void SetGameSpeed(float fSpeed);
    void SetLastPartyMemberTempKilled(OBJECT_ID oidObject);
    void HurryDeathSequence();
    void SetCanSendDialog(BOOL bCanSend);
    BOOL GetCanSendDialog(OBJECT_ID oidSpeaker, OBJECT_ID oidListener,
                          CSWSDialog* pDialog);
    void SetDialogSent(BOOL bSent);
    BOOL GetDialogSent();
    void SetDialogModelsSent(BOOL bSent);
    BOOL GetDialogModelsSent();
    int GetClientRangedAnimation(OBJECT_ID oidAttacker, int nAttackType, BOOL bOverride, int nOverrideAnimation);
    int GetClientMeleeAnimation(OBJECT_ID oidAttacker, OBJECT_ID oidTarget,
                                unsigned short nAnimation, int nAttack, BOOL bOverride, int nOverrideAnimation);
    void SetLoadFromIFO(BOOL bValue);
    int GetLoadFromIFO();
    void SetLastTarget(OBJECT_ID oidObject, BOOL bChanged);
    void SetRunScript(const CExoString& sScript);
    void SetGuiGameSlow(BOOL bSlow);
    BOOL GetGuiGameSlow();
    void UpdateRoom(const Vector& vPosition);
    void StartPazaakGame(int nSideDeck, const CExoString& sEndScript, int nWager, BOOL bTutorial,
                        OBJECT_ID oidOpponent);
    void SetFutureLeader(OBJECT_ID oidObject);
    OBJECT_ID GetFutureLeader();
    BOOL GetEndGamePending();
    BOOL PlayRumblePattern(int nPattern);
    int StopRumblePattern(int nPattern);
    void TogglePartyFollow();
    void SetCombatMode(int nMode);
    void AddFloatyText(OBJECT_ID oidObject, unsigned char nType, int nValue);

    enum { FLOATY_TEXT_DAMAGE = 0, FLOATY_TEXT_MISS = 2, FLOATY_TEXT_XP = 3,
           FLOATY_TEXT_LEVEL = 4 };
    void DelayNextEnemyAutoPause();
    int ClearCachedCreatures(CSWCCreature* pCreature);
    BOOL CrownFutureLeader();
    void SetAttackMashTutorialTimer(unsigned long nTimer);
    unsigned long GetAttackMashTutorialTimer();
    int GetLoadingSaveGame();
    void SetLoadingSaveGame(BOOL bLoading);
    unsigned char GetLoadStep(int nStep);
    void ClearEnemySighted();
    CExoString& GetLiveContentName(int nIndex);
    BOOL GetLiveContentExists(int nIndex);
    BOOL GetLiveContentCorrupt(int nIndex);
    unsigned long GetLoadScreenHintUpdateTimer();
    void SetLoadScreenHintUpdateTimer(unsigned long nTimer);
    unsigned char GetGamePlayHint();
    void SetGamePlayHint(unsigned char nHint);
    unsigned char GetStoryHint();
    void SetStoryHint(unsigned char nHint);
    void SetModuleResourceLoaded(unsigned char nMask);

    enum { MODULE_RESOURCE_VOICE = 8 };
    void ResetModuleResourcesLoaded();
    BOOL GetModuleResourceLoaded(unsigned char nMask);
    BOOL GetTargetChanging();
    BOOL GetTogglePauseAtEndOfFrame();
    void BusyWaitMuteSound();
#ifdef _XBOX
    void SetMissingFilePending(BOOL bPending);
#endif
    BOOL GetPazaakIsRunning();
    void SetCharacterChangeInProgress(BOOL bInProgress);
    void FadeAndStopStreamingSoundSource(CExoStreamingSoundSource* pSource,
                                         unsigned long nFadeTime);
    void StartCreditSequence(const Vector& vColor, const CExoString& sMusic);
    void StopCreditSequence();
    void SetLastClickedOnTarget(OBJECT_ID oidObject);
    OBJECT_ID GetLastClickedOnTarget();
    OBJECT_ID GetObjectMouseOver();
    BOOL AddMovieToMovieQueue(const CExoString& sMovie, int nFlags);
    int PlayMovieQueue(int nFlags);
    int GetSoundPausedByCombat();
    void SetSoundPausedByCombat(int nPaused);
    BOOL DontUseThisSetPlayerCreature(OBJECT_ID oidObject);
    void HandleExitGameButton();
    void RemoveMoveToModuleMovies();
    CClientExoAppInternal* GetExoAppInternal()
    {
        return m_pcExoAppInternal;
    }
    CClientExoAppInternal* m_pcExoAppInternal;
    int SetDebugMode(int nDebugMode);
    int GetDebugMode();
    void SetViewTriggers(BOOL bViewTriggers);
    BOOL GetViewTriggers();
};

char* SetFramesPerSecond(char* szFrameRate);
extern int g_nSetMovieFrameRate;
extern CAurObject* g_pDialogIconModel;
extern CAurObject* g_pGroundRing;
extern int g_nHSMode;

extern BOOL g_bLogConversations;
extern BOOL g_bShowFogOfWar;

extern OBJECT_ID LockRenderDev;
int LoadScreenUpdate(int nStep, int nSteps, int nStart, int nRange);

#endif

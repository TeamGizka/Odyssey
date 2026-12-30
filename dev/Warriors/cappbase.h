#ifndef _CAPPBASE_H_
#define _CAPPBASE_H_
#include "cpreventgamefromdrawing.h"
#include "cdyingeffects.h"
#include "exobase.h"
#include "cobjectid.h"
#include "fafinterp.h"
#include "../minigame/cminigame.h"
#include "xbinput.h"
#include "../Math3D/math3d.h"
class CCampaign;
class CRebootInfo;
class CAIMaster;
class CCombat;
class CCombatLog;
class CTrigger;
class CGameOptions;
class CManagerWarriors;
class CWorldTimer;
class CWarTlkTable;
class CAurCamera;
class CAnimationSystem;
class CExoMoviePlayer;
class CGemRepository;
class CActionTrigger;
class CInputTypeManager;
class CAttractMode;
class CVirtualMachine;
class CVirtualMachineCommands;
class CCreature;
class CSelectModes
{
public:
    CSelectModes()
    {
        m_nSelectPreviousMode = 1;
        m_nSelectNextMode = 0;
    }
    int m_nSelectPreviousMode;
    int m_nSelectNextMode;
};

///////////////////////////////////////////////////////////////////////////////
//  CAppBase
//
//  The application: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CAppBase
{
public:
    CAppBase();
    ~CAppBase();
    void PostRebootInitialize();
    void Update(BOOL bDrawScene);
    void StartServices();
    void CheckForRebootInfoFromXBox();
    void UpdateGlobalSaturationSetting();
    void GetGlobalSaturation(Vector& vColor, float& fSaturation);
    void SetGlobalSaturation(const Vector& vColor, float fSaturation);
    BOOL IsPlayerInCombatState();
    void GrassInit();
    static int DISPLAY_FPSMEM;
    void DeactivatePlayerCombatAreas();
    void AttachPlayerCreatureToArea(CAurCamera* pCamera);
    void StopCombatInput(BOOL bStop);
    void DoMGEncounter(CExoString& sArea, CExoString& sWaypoint, int nGroup, CTrigger* pTrigger);
    void DeactivateCombatMode(CObjectId oidCreature);
    void ActivateFocusMode(CObjectId oidCreature);
    unsigned short GetCombatState();
    void EnableCombatInput(BOOL bEnable);
    void DeactivateFocusMode(BOOL bInstant = TRUE, BOOL bForce = FALSE);
    const char* GetLastWorldMapDestination();
    void SetLastWorldMapDestination(CExoString sDestination);
    BOOL TestAndSetCutscene(const CExoString& sCutscene);
    void PlayBlockingMovie(const CExoString& sMovie, const CExoString& sCompleteScript);
    void SetRebootInfo(CRebootInfo* pRebootInfo, BOOL bImmediate = FALSE);
    BOOL IsJadeMasterSave(const CExoString& sSaveName);
    int ReadCRCFile(const CExoString& sFileName, unsigned char** ppData, unsigned long& nSize, unsigned long nFlags);
    void SetGamePaused(BOOL bPaused, BOOL bCombatPause);
    void ActivateAttractMode();
    BOOL AttractModePossible();
    void HandlePlaceableInput(const CActionTrigger* pTrigger);
    void SetPlaceablesNonTransparent();
    void SetCombatPaused(BOOL bPaused, BOOL bUnpause = FALSE);
    static void CheckForDemoRebootInfoFromXBox();
    void CreateRebootInfoFromLaunchData(struct KINGDOM_LAUNCH_DATA& cLaunchData);
    void HandlePotentialReboot();
    void PreRebootCleanup();
    BOOL HandlePotentialRebootRecovery();
    int RequestCacheList(const CExoString& sList, int* pNumRequested);
    unsigned __int64 GetFadeEndTime() { return m_nFadeEndTime; }
    void ResetInputTime()
    {
        m_nFadeEndTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        m_nLastInputTime = m_nFadeEndTime;
    }
    void ResetIdleTime() { SetFadeEndTime(g_pExoBase->GetExoTimers()->GetHighResolutionTimer()); }
    void SetFadeEndTime(unsigned __int64 nTime) { m_nFadeEndTime = nTime; }
    void DeactivateAttractMode();
    void SetInputClass(int nInputClass);
    void SetEventDescriptions();
    void LoadResources();
    void ActivateCombatGUI();
    void DeactivateCombatGUI();
    void HandleInputPanic();
    void ProcessInput();
    int HandlePotentialRebootLoadScreen();
    void UpdateGamePaused();
    void UpdateCombatPaused();
    void HideLoad(float fTime, BOOL bFadeIn, BOOL bShowLoadScreen);
    void ActivatePlayerCombatMode(CObjectId oidObject);
    void Clean();
    void CreateFakeMinigameRebootInfo(BOOL);
    void CreateFakeRebootInfo(BOOL);
    void DeactivatePlayerCombatSystems();
    float GetObjectTimeFactor(CCreature*, CCreature*);
    void GiveLastWorldMapDestination(CExoString*);
    BOOL ReadContentFile(const CExoString&, unsigned char**, unsigned long&);
    void SetupSpecialBuilds();
    int WriteCRCFile(const CExoString&, unsigned char*, unsigned long, unsigned long);
    void SetHenchmenRims(int nBaseCamp, int nState)
    {
        m_nRimBaseCamp = nBaseCamp;
        m_nRimState = nState;
    }
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CCampaign* GetCampaign() { return m_pCampaign; }
    CManagerWarriors* GetGuiManager() { return m_pGuiManager; }
    CCombatLog* GetCombatLog() { return m_pCombatLog; }
    BOOL IsPaused() { return m_bGamePaused || m_bPauseRequested; }
    void RequestPause()
    {
        m_bPauseRequested = TRUE;
        m_bUnpauseRequested = FALSE;
    }
    CGameOptions* GetGameOptions() { return m_pGameOptions; }
    CCombat* GetCombat() { return m_pCombat; }
    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
    CAIMaster* GetAIMaster() { return m_pAIMaster; }
    CWarTlkTable* GetTlkTable() { return m_pTlkTable; }
    CWorldTimer* GetPauseTimer() { return m_pPauseTimer; }
    CXbInput* GetXbInput() { return &m_cXbInput; }
    BOOL GetGamePaused() { return m_bGamePaused; }
    BOOL GetPauseRequested() { return m_bPauseRequested; }
    BOOL GetRestoreCombatState() { return m_bRestoreCombatState; }
    CExoMoviePlayer* GetMoviePlayer() { return m_pMoviePlayer; }
    float GetFrameTime() { return m_fFrameTime; }
    float GetElapsed() { return m_fElapsed; }
    float GetRealFrameTime() { return m_fRealFrameTime; }
    class CControllerRumble* GetControllerRumble() { return m_pControllerRumble; }
    CWorldTimer* GetGameTimer() { return m_pGameTimer; }

    int m_nBuildNumber;                     // +0
    unsigned long m_nVersion;               // +4, the version saved with the game
    CExoString m_sBuildName;                // +8
    CExoString m_sBuildDate;                // +20
    float m_fFrameTime;                     // +32, the seconds of the frame
    float m_fElapsed;                       // +36, the seconds since the last frame
    float m_fRealFrameTime;                 // +40, the same without the time scale
    BOOL m_bRestoreCombatState;              // +44, set when a save is loaded in combat
    BOOL m_bAttractMode;                     // +48
    BOOL m_bInMainMenu;                      // +52
    int m_nInputClass;                      // +56, INPUT_CLASS_ (the style panel takes no input while it is set)
    BOOL m_bGamePaused;                      // +60
    BOOL m_bPauseRequested;                  // +64
    BOOL m_bUnpauseRequested;                // +68
    BOOL m_bCombatPaused;                    // +72
    BOOL m_bRunning;                        // +76
    unsigned __int64 m_nFadeEndTime;        // +80
    unsigned __int64 m_nLastInputTime;      // +88, when an action was last set
    BOOL m_bEnvironmentAnimated;            // +96
    int m_nPauseTime;                       // +100
    int m_nPausedTime;                      // +104
    int m_nPauseCount;                      // +108
    int m_nLaunchType;                      // +112
    CExoString m_sLaunchPath;               // +116
    unsigned __int64 m_nLaunchTime;         // +128
    float m_fHideLoadTime;                  // +136, how long the load is hidden
    BOOL m_bHideLoadShown;                   // +140, whether the load screen shows
    int m_nRimBaseCamp;                     // +144, the henchmen rims to load behind the load screen
    int m_nRimState;                        // +148
    CVirtualMachineCommands* m_pVirtualMachineCommands; // +152
    CVirtualMachine* m_pVirtualMachine;     // +156
    CCampaign* m_pCampaign;                 // +160
    void* m_pServer;                        // +164
    CAIMaster* m_pAIMaster;                 // +168
    CCombat* m_pCombat;                     // +172
    CExoMoviePlayer* m_pMoviePlayer;        // +176
    CManagerWarriors* m_pGuiManager;        // +180
    CGameOptions* m_pGameOptions;           // +184
    CWarTlkTable* m_pTlkTable;              // +188
    CAttractMode* m_pAttractMode;           // +192
    class CControllerRumble* m_pControllerRumble; // +196
    CCombatLog* m_pCombatLog;               // +200
    CWorldTimer* m_pGameTimer;              // +204
    CWorldTimer* m_pWorldTimer;             // +208
    CWorldTimer* m_pPauseTimer;             // +212
    CGemRepository* m_pGemRepository;       // +216
    CXbInput m_cXbInput;                    // +220
    CObjectId m_oidFocusCreature;           // +60296
    CDyingEffects m_cDyingEffects;          // +60300
    CRebootInfo* m_pRebootInfo;             // +60308
    CInputTypeManager* m_pGameInput;        // +60312, held while the player walks
    CInputTypeManager* m_pCombatInput;      // +60316, held while the player fights
    CAnimationSystem* m_pAnimationSystem;   // +60320
    float m_fEnvironmentSpeed;              // +60324, of the scene before the pause
    BOOL m_bCombatInputEnabled;              // +60328
    BOOL m_bThreadedMovie;                   // +60332, a movie plays over the loading screen
    CInterpManager m_cInterpManager;        // +60336
    CMiniGameStats m_cMiniGameStats;        // +60348, the statistics of the last minigame
    BOOL m_bMiniGameScriptRun;               // +60428
    float m_afStatScales[3];                // +60432
    BOOL m_bInGameMenuRequested;            // +60444
    int m_nStyleSortMode;                   // +60448, the order of the style page (STYLE_SORT_)
    CObjectId m_oidDepthOfFieldCenter;      // +60452
    void SetDepthOfFieldCenter(CObjectId oidCenter) { m_oidDepthOfFieldCenter = oidCenter; }
    float m_fDepthOfFieldWidth;             // +60456
    float m_fDepthOfFieldDistance;          // +60460
    BOOL m_bSepiaEffect;                     // +60464
    char m_szLastWorldMapDestination[256];  // +60468
    Vector m_vSaturation;                   // +60724, of the whole screen
    float m_fSaturation;                    // +60736
    int m_nMainMenuSelection;               // +60740
    BOOL m_bPlayingMovie;                    // +60744
    BOOL m_bJadeMasterSaveExists;            // +60748
    BOOL m_bJadeMasterMode;                  // +60752
    BOOL m_bIsInPOPBattle2;                  // +60756
    CSelectModes m_cSelectModes;            // +60760
    CObjectId GetFocusCreature() { return m_oidFocusCreature; }
};

#include "crebootinfo.h"
extern CAppBase* g_pAppBase;
extern int E3;
extern int Kiosk;
extern int CoverMount;
extern HWND g_hWnd;
extern unsigned __int64 g_nCurrentUpdate;
extern BOOL g_bBeginScene;
extern BOOL g_bDrawThisFrame;
extern bool g_ShuttingDown;
#define BUILDTYPE_NORMAL        0
#define BUILDTYPE_E3            1
#define BUILDTYPE_KIOSK         2
#define BUILDTYPE_COVERMOUNT    3
#define BUILDTYPE_PREORDER      4
void UpdateGameWorldTimerForChangeInGameTimer(unsigned __int64 nTimeChange, BOOL bUpdateSnapshot);
extern const int focusmodefuzzyness;
extern bool g_PrevJadeTimeout;
#endif

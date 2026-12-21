#ifndef _CAPPBASE_H_
#define _CAPPBASE_H_

#include "exobase.h"
#include "cobjectid.h"
#include "fafinterp.h"
#include "xbinput.h"
#include "../Math3D/math3d.h"
class CCampaign;
class CAIMaster;
class CCombat;
class CCombatLog;
class CRebootInfo;
class CTrigger;
class CGameOptions;
class CManagerWarriors;
class CWorldTimer;
class CWarTlkTable;
class CAurCamera;
class CAnimationSystem;
class CExoMoviePlayer;
class CGemRepository; class CActionTrigger; class CInputTypeManager;

///////////////////////////////////////////////////////////////////////////////
//  CDeathType
//
//  One row of death.2da: the effect a death of this type applies (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CDeathType
{
public:
    int m_bKeepBody; int m_nFadeStart; int m_nFadeTime; // +0, the columns of the table
    int m_nEffect;                          // +12
    int m_nEffectParameter;                 // +16
    int m_nOnDie;                           // +20
};
class CVirtualMachine;
class CVirtualMachineCommands;

///////////////////////////////////////////////////////////////////////////////
//  CAppBase
//
//  The application: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CAppBase
{
public:
    void UpdateGlobalSaturationSetting();
    void GetGlobalSaturation(Vector& vColor, float& fSaturation);
    void SetGlobalSaturation(const Vector& vColor, float fSaturation);
    BOOL IsPlayerInCombatState();
    void DeactivatePlayerCombatAreas();
    void AttachPlayerCreatureToArea(CAurCamera* pCamera);
    void StopCombatInput(int bStop);
    void DoMGEncounter(CExoString& sArea, CExoString& sWaypoint, int nGroup, CTrigger* pTrigger);
    void DeactivateCombatMode(CObjectId oidCreature);
    int ActivateFocusMode(CObjectId oidCreature);
    unsigned short GetCombatState();
    void EnableCombatInput(int bEnable);
    void DeactivateFocusMode(int bInstant, int bForce);
    const char* GetLastWorldMapDestination();
    void SetLastWorldMapDestination(CExoString sDestination);
    BOOL TestAndSetCutscene(const CExoString& sCutscene);
    void PlayBlockingMovie(const CExoString& sMovie, const CExoString& sSecondMovie);
    void SetRebootInfo(CRebootInfo* pRebootInfo, int bImmediate);
    BOOL IsJadeMasterSave(const CExoString& sSaveName);
    int ReadCRCFile(const CExoString& sFileName, unsigned char** ppData, unsigned int& nSize, unsigned int nFlags);
    void SetGamePaused(int bPaused, int bCombatPause);
    void ActivateAttractMode(); BOOL AttractModePossible(); void HandlePlaceableInput(const CActionTrigger* pTrigger); void SetPlaceablesNonTransparent();
    void SetCombatPaused(int bPaused, int bUnpause); void CheckForDemoRebootInfoFromXBox(); void HandlePotentialReboot(); void PreRebootCleanup(); void HandlePotentialRebootRecovery(); void RequestCacheList(const CExoString& sList, int* pNumRequested);
    void ResetIdleTime() { m_nFadeEndTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer(); }
    void DeactivateAttractMode();
    void SetInputClass(int nInputClass);
    int SetEventDescriptions(); void LoadResources(); void ActivateCombatGUI(); void DeactivateCombatGUI(); void HandleInputPanic(); void ProcessInput();
    void HideLoad(float fTime, int bFadeIn, int bShowLoadScreen);
    void SetHenchmenRims(int nBaseCamp, int nState) { m_nRimBaseCamp = nBaseCamp; m_nRimState = nState; }
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CCampaign* GetCampaign() { return m_pCampaign; }
    CManagerWarriors* GetGuiManager() { return m_pGuiManager; }
    CGameOptions* GetGameOptions() { return m_pGameOptions; }
    CCombat* GetCombat() { return m_pCombat; }
    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
    CAIMaster* GetAIMaster() { return m_pAIMaster; }
    CWarTlkTable* GetTlkTable() { return m_pTlkTable; }
    CWorldTimer* GetPauseTimer() { return m_pPauseTimer; }
    class CControllerRumble* GetControllerRumble() { return m_pControllerRumble; }
    CWorldTimer* GetGameTimer() { return m_pGameTimer; }

    int m_nBuildNumber;                     // +0
    unsigned long m_nVersion;               // +4, the version saved with the game
    unsigned char m_pReserved8[24];         // +8, not named yet
    float m_fFrameTime;                     // +32, the seconds of the frame
    float m_fElapsed;                       // +36, the seconds since the last frame
    unsigned char m_pReserved40[4];         // +40, not named yet
    int m_bRestoreCombatState;              // +44, set when a save is loaded in combat
    int m_bAttractMode;                     // +48
    int m_bInMainMenu;                      // +52
    int m_nInputClass;                      // +56, INPUT_CLASS_ (the style panel takes no input while it is set)
    int m_bGamePaused;                      // +60
    int m_bPauseRequested;                  // +64
    int m_bUnpauseRequested;                // +68
    int m_bCombatPaused;                    // +72
    int m_nReserved76;                      // +76, not named yet
    unsigned __int64 m_nFadeEndTime;        // +80
    unsigned __int64 m_nLastInputTime; unsigned char m_pReserved96[40]; // +88, when an action was last set; +96, not named yet
    float m_fHideLoadTime; int m_bHideLoadShown; // +136, how long the load is hidden, and whether the load screen shows
    int m_nRimBaseCamp;                     // +144, the henchmen rims to load behind the load screen
    int m_nRimState;                        // +148
    CVirtualMachineCommands* m_pVirtualMachineCommands; // +152
    CVirtualMachine* m_pVirtualMachine;     // +156
    CCampaign* m_pCampaign;                 // +160
    unsigned char m_pReserved164[4];        // +164, not named yet
    CAIMaster* m_pAIMaster;                 // +168
    CCombat* m_pCombat;                     // +172
    CExoMoviePlayer* m_pMoviePlayer;        // +176
    CManagerWarriors* m_pGuiManager;        // +180
    CGameOptions* m_pGameOptions;           // +184
    CWarTlkTable* m_pTlkTable;              // +188
    unsigned char m_pReserved192[4];        // +192, not named yet
    class CControllerRumble* m_pControllerRumble; // +196
    CCombatLog* m_pCombatLog;               // +200
    CWorldTimer* m_pGameTimer;              // +204
    CWorldTimer* m_pWorldTimer;             // +208
    CWorldTimer* m_pPauseTimer;             // +212
    CGemRepository* m_pGemRepository;       // +216
    CXbInput m_cXbInput;                    // +220
    CObjectId m_oidFocusCreature;           // +60296
    int m_nNumDeathTypes;                   // +60300
    CDeathType* m_pDeathTypes;              // +60304
    CRebootInfo* m_pRebootInfo;             // +60308
    CInputTypeManager* m_pGameInput; CInputTypeManager* m_pCombatInput; // +60312, held while the player walks or fights
    CAnimationSystem* m_pAnimationSystem;   // +60320
    unsigned char m_pReserved60324[4]; int m_bCombatInputEnabled; int m_bThreadedMovie; // +60324, not named yet; +60332, a movie plays over the loading screen
    CInterpManager m_cInterpManager;        // +60336
    int m_nMiniGameStats[4];                // +60348, the statistics of the last minigame
    unsigned char m_pReserved60364[84];     // +60364, not named yet
    int m_nStyleSortMode;                   // +60448, the order of the style page (STYLE_SORT_)
    CObjectId m_oidDepthOfFieldCenter;      // +60452
    float m_fDepthOfFieldWidth;             // +60456
    unsigned char m_pReserved60460[4];      // +60460, not named yet
    int m_bSepiaEffect;                     // +60464
    char m_szLastWorldMapDestination[256]; Vector m_vSaturation; float m_fSaturation; // +60468; +60724, of the whole screen
    int m_nMainMenuSelection;               // +60740
    int m_bPlayingMovie;                    // +60744
    int m_bJadeMasterSaveExists;            // +60748
    int m_bJadeMasterMode;                  // +60752
    int m_bIsInPOPBattle2;                  // +60756

    CObjectId GetFocusCreature() { return m_oidFocusCreature; }
    CDeathType* GetDeathType(int nDeathType)
    {
        if (nDeathType >= 0 && nDeathType < m_nNumDeathTypes)
        {
            return &m_pDeathTypes[nDeathType];
        }
        return m_pDeathTypes;
    }
};

///////////////////////////////////////////////////////////////////////////////
//  CPreventGameFromDrawing
//
//  Held while the game screen must not be drawn.
///////////////////////////////////////////////////////////////////////////////

class CPreventGameFromDrawing
{
public:
    static int m_nReferences;
};

extern CAppBase* g_pAppBase;
extern int E3;
extern int Kiosk;

void UpdateGameWorldTimerForChangeInGameTimer(unsigned __int64 nTimeChange, int bUnused);

#endif

#ifndef __CLIENTOPTIONS_H__
#define __CLIENTOPTIONS_H__

class CResRef;
#ifdef _XBOX
class CResGFF;
class CResStruct;
#endif
#include "exobase.h"
#include "exoresman.h"

class CSWGuiManager;

extern float creaturewindintensity;

class CClientOptions
{
public:
    CClientOptions();
    ~CClientOptions();

    enum { GORE_LEVEL_FULL = 2 };

    static const int AMBIENT_SOUND_OPTION_MASK = 3;

    static const int DEFAULT_AMBIENT_SOUND_OPTIONS = 16;

    enum { CAMERA_MODE_WORLD_CLICK_DISABLED = 5 };

    enum CameraMode
    {
        CAMERA_MODE_CHASE = 0, CAMERA_MODE_BG = 1, CAMERA_MODE_EQ = 2,

        CAMERA_MODE_ON_A_STICK = 3,
        CAMERA_MODE_DIALOG = 4,
        CAMERA_MODE_COMBAT_FACING = 6,

        CAMERA_MODE_NAVIGATE = 7
    };

    void SetCameraMode(unsigned char nMode);
    unsigned char GetCameraMode() { return m_nCameraMode; }

    void SetEAXMode(unsigned char nMode) { m_nEAXMode = nMode; }

    enum { TEXTURE_QUALITY_COUNT = 4 };
    void SetFullScreenEnabled(BOOL bEnabled);
    void SetShadowDetail(unsigned char nDetail);
    void SetActionFeedbackMode(unsigned char nMode);
    void SetHideFadeGeometryMode(unsigned char nMode);
    void SetNumShadowLights(unsigned char nLights);
    void SetCreatureWindMode(unsigned char nMode);
    void SetAutoLevelUpNPCs(BOOL bEnabled);
    int SaveOptions();
    BOOL LoadOptions();
    void ApplySoundOptions();
#ifdef _XBOX
    void SetMovieShown(const CResRef& sMovie, BOOL bShown);
#else
    void SetMovieShown(const CExoString& sMovie, BOOL bShown);
#endif
    int GetMovieShown(const CResRef& sMovie);
    void SetDefaultGameplayOptions();
    void SetDefaultAutopauseOptions();
    void SetDefaultAdvancedGraphicsOptions();
    void SetDefaultSoundOptions();
    int SetDefaultAdvancedSoundOptions();
    float GetGammaSetting();
    float GetMouseSenSetting();
    float GetCameraKeyboardDPS();
    void SetCameraKeyboardDPS(float fDPS);
    float GetCameraKeyboardAcceleration();
    void SetCameraKeyboardAcceleration(float fAcceleration);
    float GetCameraKeyboardDeceleration();
    void SetCameraKeyboardDeceleration(float fDeceleration);
    void SetEnableHardwareMouseCursor(BOOL bEnabled);
    void SetShadows(unsigned long nShadows);
    void SetSoftShadows(unsigned long nSoftShadows);
    void SetGrass(unsigned long nGrass);
    void SetAntiAlias(unsigned char nAntiAlias);
    int SetTexQual(unsigned char nTexQual);
    void SetFrameBuffer(unsigned long nFrameBuffer);
    void SetAnisotropy(unsigned long nAnisotropy);
    void SetTexCon(unsigned long nTexCon);
    void SetVSync(unsigned long nVSync);
    void SetToolTipTimeDelay(float fDelay);
    void SetUseSmallFonts(BOOL bSmallFonts);
    void SetAlwaysRun(BOOL bAlwaysRun);
    void ToggleCameraMode();
    void SetDefaultFeedbackOptions();
    int SetDefaultGraphicsOptions();
    void SetDefaultMouseOptions();
    void SetDefaultScreenShotOptions();
    void SetDefaultKeyboardCamera();
    void SetDefaultGamma();
    void SetDefaultMouseSen();
    void SetAllMoviesShown();
    void SetDefaultOptions();
#ifdef _XBOX

    void LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct);
    void SaveToGFF(CResGFF* pGFF, CResStruct* pStruct);

    void SetOptionsData(const struct KOTOR_LAUNCH_OPTIONS_DATA* pData);

    void GetOptionsData(struct KOTOR_LAUNCH_OPTIONS_DATA* pData);


    void SetVSyncEnabled(BOOL bEnabled);
    void SetAnisotropicFiltering(BOOL bEnabled);
    void SetEnableShinyWater(BOOL bEnabled);
    void SetTruform(BOOL bEnabled);
    void SetEnableGrass(BOOL bEnabled);
    void SetEnableFastGrass(BOOL bEnabled);
    void SetGoreLevel(unsigned char nLevel) { m_nGoreLevel = nLevel; }
    void SetZoomSpeed(float fSpeed) { m_fCameraZoomSpeed = fSpeed; }
    void SetCameraTurnSpeed(float fSpeed) { m_fCameraTurnSpeed = fSpeed; }
    void SetVisualEffectsHigh(BOOL bEnabled) { m_bVisualEffectsHigh = bEnabled; }
    void SetScreenEdgeCameraTurn(BOOL bEnabled) { m_bScreenEdgeCameraTurn = bEnabled; }
    BOOL GetShinyWaterAvailable();
#endif

#ifdef _XBOX

    unsigned int m_bTileBorderEnabled : 1;
    unsigned int m_bAlwaysRun : 1;
    unsigned int m_bDialogZoom : 1;
    unsigned int m_bHardwareMouseCursor : 1;
    unsigned int m_bCameraShake : 1;
    unsigned int m_bFullScreen : 1;
    unsigned int m_bTimedEventDisplay : 1;
    unsigned int m_bFloatyFeedback : 1;
    unsigned int m_bScreenEdgeCameraTurn : 1;

    unsigned int m_bVSync : 1;
    unsigned int m_bTruform : 1;
    unsigned int m_bAnisotropicFiltering : 1;
    unsigned int m_bShinyWater : 1;
    unsigned int m_bGrass : 1;
    unsigned int m_bFastGrass : 1;
    unsigned int m_bVisualEffectsHigh : 1;
    unsigned int m_bAutoLevelUpNPCs : 1;
    unsigned int m_bMouseLook : 1;
    unsigned int m_bAutoSave : 1;
    unsigned int m_bReverseMinigameYAxis : 1;
    unsigned int m_bCombatMovement : 1;
    unsigned int m_bHideUnequippable : 1;
    unsigned int m_bTutorialPopups : 1;
    unsigned int m_bSubtitles : 1;
    unsigned int m_bMiniMap : 1;
    unsigned int m_bRumble : 1;
    unsigned int m_bFloatingNumbers : 1;
    unsigned int m_bStatusSummary : 1;
    unsigned int m_bAutopauseEndOfCombatRound : 1;
    unsigned int m_bAutopauseEnemySighted : 1;
    unsigned int m_bAutopausePartyKilled : 1;
    unsigned int m_bAutopauseActionMenu : 1;
    unsigned int m_bPauseVertMenu : 1;
    unsigned int m_bAutopauseNewTargetSelected : 1;
    unsigned int m_nAutopauseBits : 30;
    unsigned char m_nHideFadeGeometryMode;
    enum ObjectShadowMode
    {
        OBJECT_SHADOWS_PLAYER = 1,
        OBJECT_SHADOWS_ALL = 2
    };
    unsigned char m_nObjectShadowMode;
    unsigned char m_nCameraMode;
    unsigned char m_nPreviousCameraMode;
    unsigned char m_nNumShadowLights;
    unsigned char m_nActionFeedbackMode;
    enum WindMode { WIND_PLAYER = 1, WIND_ALL = 2 };
    unsigned char m_nCreatureWindMode;
    unsigned char m_nGoreLevel;
    unsigned char m_nAmbientSoundOptions;
    unsigned char m_nAntiAliasingMode;
    unsigned char m_nDifficultyLevel;
    unsigned char m_nBrightness;
    float m_fGammaMin;
    float m_fGammaMax;
    unsigned char m_nMusicVolume;
    unsigned char m_nVoiceVolume;
    unsigned char m_nSoundEffectsVolume;
    unsigned char m_nMovieVolume;
    unsigned char m_aMoviesShown[11];
    float m_fCameraZoomSpeed;
    float m_fCameraTurnSpeed;

    unsigned int m_bDialogSubtitles : 1;
    unsigned int m_bTooltipHelp : 1;
    unsigned int m_bUseSmallFonts : 1;
    unsigned int m_bHideInGameGUI : 1;
    unsigned int m_bEnableTooltips : 1;
    unsigned int m_bAutopauseMineSighted : 1;
    unsigned int m_bGUIsInScreenShot : 1;
    float m_fToolTipDelay;
    BOOL m_bMouseTeleporting;
    unsigned long m_nShadows;
    unsigned long m_nSoftShadows;
    unsigned long m_nGrass;
    unsigned long m_nFrameBuffer;
    unsigned long m_nAnisotropy;
    int m_nTexCon;
    unsigned char m_nTexQual;
    unsigned char m_nScreenRes;
    unsigned long m_nVSync;
    unsigned char m_nAntiAlias;
    unsigned char m_nEAXMode;
    BOOL m_bForceSoftware;
    unsigned char m_nMouseSensitivity;
    BOOL m_bReverseMouseButtons;
    unsigned char m_bEnableScreenShot;
    int m_nInputFlags;
    unsigned char m_nFontMode;
    float m_fCameraFollowRate;
    int m_nCheatFlags;
    int m_nDebugFlags;
    BOOL m_bEnableCheats;
    float m_fKeyboardCameraDPS;
    float m_fKeyboardCameraAcceleration;
    float m_fKeyboardCameraDeceleration;
#else
    unsigned int m_bAlwaysRun : 1;
    unsigned int m_bHardwareMouseCursor : 1;
    unsigned int m_bCameraShake : 1;
    unsigned int m_bFullScreen : 1;
    unsigned int m_bTimedEventDisplay : 1;
    unsigned int m_bFloatyFeedback : 1;
    unsigned int m_bScreenEdgeCameraTurn : 1;
    unsigned int m_bVisualEffectsHigh : 1;
    unsigned int m_nDisplayBits : 24;
    unsigned char m_nDifficultyLevel;
    unsigned int m_bAutoLevelUpNPCs : 1;
    unsigned int m_bMouseLook : 1;
    unsigned int m_bAutoSave : 1;
    unsigned int m_bReverseMinigameYAxis : 1;
    unsigned int m_bCombatMovement : 1;
    unsigned int m_nGameplayBits : 27;
    float m_fToolTipDelay;
    BOOL m_bMouseTeleporting;
    unsigned int m_bHideUnequippable : 1;
    unsigned int m_bTutorialPopups : 1;
    unsigned int m_bSubtitles : 1;
    unsigned int m_bMiniMap : 1;
    unsigned int m_bFloatingNumbers : 1;
    unsigned int m_bStatusSummary : 1;
    unsigned int m_bDialogSubtitles : 1;
    unsigned int m_bTooltipHelp : 1;
    unsigned int m_bUseSmallFonts : 1;
    unsigned int m_bHideInGameGUI : 1;
    unsigned int m_bEnableTooltips : 1;
    unsigned int m_bAutopauseEndOfCombatRound : 1;
    unsigned int m_bAutopauseEnemySighted : 1;
    unsigned int m_bAutopauseMineSighted : 1;
    unsigned int m_bAutopausePartyKilled : 1;
    unsigned int m_bAutopauseActionMenu : 1;
    unsigned int m_bAutopauseNewTargetSelected : 1;
    unsigned int m_nAutopauseBits : 15;
    unsigned char m_nBrightness;
    float m_fGammaMin;
    float m_fGammaMax;
    unsigned long m_nShadows;
    unsigned long m_nSoftShadows;
    unsigned long m_nGrass;
    unsigned long m_nFrameBuffer;
    unsigned long m_nAnisotropy;
    int m_nTexCon;
    unsigned char m_nTexQual;
    unsigned char m_nScreenRes;
    unsigned long m_nVSync;
    unsigned char m_nAntiAlias;
    unsigned char m_nMusicVolume;
    unsigned char m_nVoiceVolume;
    unsigned char m_nSoundEffectsVolume;
    unsigned char m_nMovieVolume;
    unsigned char m_nEAXMode;
    BOOL m_bForceSoftware;
    unsigned char m_nMouseSensitivity;
    BOOL m_bReverseMouseButtons;
    unsigned char m_bEnableScreenShot;
    unsigned int m_bGUIsInScreenShot : 1;
    unsigned int m_nScreenShotBits : 31;
    unsigned char m_aMoviesShown[11];

    unsigned char m_nHideFadeGeometryMode;

    enum ObjectShadowMode
    {
        OBJECT_SHADOWS_PLAYER = 1,
        OBJECT_SHADOWS_ALL = 2
    };
    unsigned char m_nObjectShadowMode;
    unsigned char m_nCameraMode;
    unsigned char m_nPreviousCameraMode;
    unsigned char m_nNumShadowLights;
    unsigned char m_nActionFeedbackMode;

    enum WindMode { WIND_PLAYER = 1, WIND_ALL = 2 };
    unsigned char m_nCreatureWindMode;

    unsigned char m_nGoreLevel;

    unsigned char m_nAmbientSoundOptions;
    int m_nInputFlags;
    float m_fCameraZoomSpeed;
    float m_fCameraTurnSpeed;
    unsigned char m_nFontMode;
    float m_fCameraFollowRate;
    int m_nCheatFlags;
    int m_nDebugFlags;
    BOOL m_bEnableCheats;
    float m_fKeyboardCameraDPS;
    float m_fKeyboardCameraAcceleration;
    float m_fKeyboardCameraDeceleration;
#endif
};

extern CSWGuiManager* g_pGuiMan;
extern int g_nReInitializing;
extern CExoString g_sUnlockedMovie;
extern float KeyboardCameraRotationSpeed;
extern float KeyboardCameraRotationAccl;
extern float KeyboardCameraRotationDecel;

#endif

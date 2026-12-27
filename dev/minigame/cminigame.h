#ifndef _CMINIGAME_H_
#define _CMINIGAME_H_

#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"
#include "../Aurora/aurlist.h"
#include "../Aurora/aurcamera.h"
#include "../exosound/exosound.h"
#include "../Warriors/cguidrawable.h"
#include "../Warriors/crebootinfo.h"
#include "mgobject.h"
#include "cmgmosquitoship.h"
#include "mgobjmanager.h"
#include "mgtimeline.h"

class CLYT;
class CMGProjectile;
class CMGSpecials;
class CRoom;

extern CAurScene* g_pScene;
extern float g_fMiniGameShipSpeedBase;
extern float g_fMiniGameShipSpeedIncrement;

// The planes of the view volume that the camera hands out
#define MG_PLANE_LEFT                   2
#define MG_PLANE_RIGHT                  3
#define MG_PLANE_TOP                    4
#define MG_PLANE_BOTTOM                 5

// One coordinate of the point of a plane, from the products of the other two with the normal
#define MG_SOLVE_PLANE(fA, fB, fDistance, fNormal) \
    (-((fA) + (fB) + (fDistance)) / (fNormal))

///////////////////////////////////////////////////////////////////////////////
//  CMGDamageBark: what is said when the damage passes a percentage (8 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGDamageBark
{
public:
    // PC 0x006818C0
    CMGDamageBark()
    {
        m_nPercent = 0;
        m_nStrRef = 0xFFFFFFFF;
    }

    int m_nPercent;                         // +0
    STRREF m_nStrRef;                       // +4
};

#define MG_NUM_RIMS                     64
#define MG_NUM_REMOVED_RIMS             16
#define MG_NUM_FRUSTUM_PLANES           6

///////////////////////////////////////////////////////////////////////////////
//  CMiniGame
//
//  A mission of the flying mini-game (175152 bytes): its rooms, its camera,
//  the ships of the players and the time line that spawns the others.
///////////////////////////////////////////////////////////////////////////////

class CMiniGame : public IRoomSettingsReader
{
public:
    CMiniGame();
    void SetSaveName(CExoString sSaveName) { m_sSaveName = sSaveName; }
    virtual ~CMiniGame();

    // PC 0x006822B0
    virtual CAurScene* RSRGetScene() { return g_pScene; }
    virtual CAurCamera* RSRGetCamera() { return NULL; }
    virtual CPlayerCreature* RSRGetPlayerCreature() { return NULL; }
    virtual BOOL RSRAllowFadingSettings() { return TRUE; }

    void UnloadResources();
    void HandleInputEvent(const CActionTrigger** ppTriggers);
    void ClampToScreen(Vector& vPosition, float fRadius);
    void Go(int nMission, int nMissionGroup, int nWeapon1, int nWeapon2, bool bTwoPlayers, int nGamepad, bool bFromMenu, int* pnSpecials);
    BOOL LoadData(int nMission, int nMissionGroup);
    void Stop();
    void EndCombatMusic();
    BOOL LoadLayoutInfo(CResRef& cLayout, CLYT* pLayout);
    bool IsSaturated();
    void GetSaturation(Vector& vColor, float& fSaturation);
    void Update();
    void FadeOut(float fDeltaTime);
    void SetFreezeDuration(float fDuration);
    void SetCameraShake(float fDuration, float fStrength);
    void SetClipDist(float fNear, float fFar);
    void PlayVO(const CExoString& sSound);
    // PC 0x00681DE0
    void SetFadeOutTime(float fTime)
    {
        m_fFadeOutTime = fTime;

        if (fTime < 3.0f)
        {
            m_fFadeOutTime = 3.0f;
        }
    }
    bool InScreen(const Vector& vPosition, float fRadius);
    bool FullyInScreen(const Vector& vPosition, float fRadius);
    BOOL CollidePlayer(CMGObject* pObject, int nPlayer);
    float ComputeHeight(Vector vPosition, bool bWalkable);
    CMGProjectile* SpawnWeapon(CMGWeaponDef nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    void AddAllegiancePoints(int nPoints);
    void StopGracefully();
    void StartCombatMusic();
    void Restart();
    void CancelExit(void*, int);
    void ConfirmExit(void*, int);
    void GetClipDist(float* pfNear, float* pfFar);
    int GetMissionGroup(int);
    void LoadResources();
    void Resume();
    // PC 0x00681A80
    void SetCameraAngle(float fAngle)
    {
        m_fCameraAngle = fAngle;
        m_vCameraOrientation = Vector(0.0f, fAngle, 0.0f);
        m_pCamera->SetOrientation(YawPitchRoll(m_vCameraOrientation.m_fX, m_vCameraOrientation.m_fY, m_vCameraOrientation.m_fZ));
    }
    // PC 0x00681B20
    void SetCameraPosition(Vector vPosition)
    {
        m_vCameraStart = vPosition;
        m_pCamera->SetPosition(vPosition);
    }
    // PC 0x006818F0
    Vector GetCameraPosition() { return m_pCamera->GetPosition(); }

    CExoString m_asRims[MG_NUM_RIMS];       // +4, the layout, its -a file, then those of the rooms
    float m_fBossDestroyedTime;             // +772
    int m_nBossDestroyedStage;              // +776
    bool m_bBossDestroyed;                  // +780
    float m_fFadeOutTime;                   // +784
    bool m_bFrozen;                         // +788
    float m_fFreezeDuration;                // +792
    float m_fFreezeTime;                    // +796
    float m_fFreezeFactor;                  // +800
    CMGPlayerShip* m_pHealthDrainShip;      // +804
    bool m_bStopping;                       // +808
    CRoom* m_pRooms;                        // +812
    int m_nNumRooms;                        // +816
    CResGFF m_cResGFF;                      // +820
    CResStruct m_cResStruct;                // +980
    unsigned char m_bReserved984;           // +984, not named yet
    bool m_bReserved985;                    // +985, not named yet
    CResRef m_cTimeLineResRef;              // +986
    CResRef m_cResRef;              // +1002
    CAurCamera* m_pCamera;                  // +1020
    float m_fNearClip;                      // +1024
    float m_fFarClip;                       // +1028
    int m_nReserved1032;                    // +1032, not named yet
    CResRef m_cMusic;                       // +1036
    Vector m_vCameraOrientation;            // +1052
    Vector m_vCameraStart;                  // +1064
    float m_fScrollSpeed;                   // +1076
    float m_fTargetScrollSpeed;             // +1080
    float m_fTargetCameraHeight;            // +1084
    int m_nNumPlayers;                      // +1088
    CMGMosquitoShip* m_pPlayerShips;        // +1092
    CMGObjManager m_cObjManager;            // +1096
    CVOSoundBank* m_pVOSoundBank;           // +134624
    CSoundCue m_cVOCue;                     // +134628
    CAurObject* m_pCameraTracker;           // +134720
    BOOL m_bTwoPlayers;                      // +134724
    float m_fCameraAngle;                   // +134728
    float m_fPlaneHeight;                   // +134732
    float m_fTargetPlaneHeight;             // +134736
    Vector m_vCameraPosition;               // +134740
    Vector m_vShakeOffset;                  // +134752
    float m_fShakeTime;                     // +134764
    float m_fShakeDuration;                 // +134768
    float m_fShakeStrength;                 // +134772
    int m_nEnemyPoints;                     // +134776
    int m_nFriendlyPoints;                  // +134780
    int m_nEnemiesToEnd;                    // +134784
    int m_nFriendliesToEnd;                 // +134788
    CMGTimeLine m_cTimeLine;                // +134792
    CExoString m_sSaveName;                 // +174804
    bool m_bFromMenu;                       // +174816
    bool m_bExiting;                        // +174817, the ships leave the screen
    CExoString m_sAmbientSound;             // +174820
    CSoundCue m_cAmbientSound;              // +174832
    CSoundCue m_cReserved174924;            // +174924, not named yet
    unsigned char m_pReserved175016[8];     // +175016, not named yet
    CMiniGameStats m_cStats;                // +175024
    CResRef m_cEndMovie;                    // +175104
    BOOL m_bEndMovieStarted;                 // +175120
    CMGSpecials* m_pSpecials;               // +175124
    List<CMGDamageBark> m_lstDamageBarks;   // +175128
    int m_nCombatMusic;                     // +175140
    int m_nMission;                         // +175144
    int m_nMissionGroup;                    // +175148
};

extern CMiniGame* g_pMiniGame;

#endif

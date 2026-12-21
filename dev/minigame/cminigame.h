#ifndef _CMINIGAME_H_
#define _CMINIGAME_H_

///////////////////////////////////////////////////////////////////////////////
//  CMiniGame
//
//  The flying mini-game: the declaration the panels need.
///////////////////////////////////////////////////////////////////////////////

#include "mgobject.h"
#include "cmgmosquitoship.h"
#include "mgobjmanager.h"
#include "mgtimeline.h"

class CAurCamera;
class CMGProjectile;
class CRoom;

class CMiniGame
{
public:
    CMiniGame();
    virtual ~CMiniGame();

    void Go(int nMission, int nMissionGroup, int nWeapon1, int nWeapon2, bool bUnused1, int nUnused2, bool bUnused3, int* pStats);
    void Stop();
    void Update();
    float ComputeHeight(Vector vPosition, bool bWalkable);
    bool InScreen(const Vector& vPosition, float fRadius);
    void AddAllegiancePoints(int nPoints);
    void PlayVO(const CExoString& sSound);
    void SetFreezeDuration(float fDuration);
    void EndCombatMusic();
    void StopGracefully();
    BOOL CollidePlayer(CMGObject* pObject, int nPlayer);
    CMGProjectile* SpawnWeapon(CMGWeaponDef nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);

    unsigned char m_pReserved4[776];        // +4, not named yet
    bool m_bBossDestroyed;                  // +780
    unsigned char m_pReserved781[7];        // +781, not named yet
    bool m_bFrozen;                         // +788
    float m_fFreezeDuration;                // +792
    float m_fFreezeTime;                    // +796
    float m_fFreezeFactor;                  // +800
    CMGPlayerShip* m_pHealthDrainShip;      // +804
    unsigned char m_pReserved808[4];        // +808, not named yet
    CRoom* m_pRooms;                        // +812
    int m_nNumRooms;                        // +816
    unsigned char m_pReserved820[164];      // +820, not named yet
    unsigned char m_bReserved984;           // +984, not named yet
    unsigned char m_pReserved985[35];       // +985, not named yet
    CAurCamera* m_pCamera;                  // +1020
    unsigned char m_pReserved1024[52];      // +1024, not named yet
    float m_fScrollSpeed;                   // +1076
    unsigned char m_pReserved1080[8];       // +1080, not named yet
    int m_nNumPlayers;                      // +1088
    CMGMosquitoShip* m_pPlayerShips;        // +1092
    CMGObjManager m_cObjManager;            // +1096
    unsigned char m_pReserved134624[108];   // +134624, not named yet
    float m_fPlaneHeight;                   // +134732
    unsigned char m_pReserved134736[56];    // +134736, not named yet
    CMGTimeLine m_cTimeLine;                // +134792
    unsigned char m_pReserved134796[40020]; // +134796, not named yet
    bool m_bFromMenu;                       // +174816
    unsigned char m_pReserved174817[335];   // +174817, not named yet (175152 bytes)
};

extern CMiniGame* g_pMiniGame;

#endif

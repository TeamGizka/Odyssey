#ifndef _MGOBJMANAGER_H_
#define _MGOBJMANAGER_H_

#include "exobase.h"
#include "mgobject.h"
#include "mgprojectile.h"
#include "mgenemy.h"
#include "mgpowerup.h"
#include "mgexplosion.h"
#include "mgenemyparams.h"
#include "mgweaponparams.h"

// Columns of mgenemies.2da
#define MGENEMIES_COLUMN_MODEL_NAME             1
#define MGENEMIES_COLUMN_INVERT_MODEL           2
#define MGENEMIES_COLUMN_MAX_DAMAGE             3
#define MGENEMIES_COLUMN_INFLICT_DAMAGE         4
#define MGENEMIES_COLUMN_PRIMARY_WEAPON         5
#define MGENEMIES_COLUMN_SECONDARY_WEAPON       6
#define MGENEMIES_COLUMN_DIE_SOUND              7
#define MGENEMIES_COLUMN_SCORE_POINTS           8
#define MGENEMIES_COLUMN_ALLEGIANCE_POINTS      9
#define MGENEMIES_COLUMN_EXPL_MATERIAL          10
#define MGENEMIES_COLUMN_ENGINE_SOUND           11
#define MGENEMIES_COLUMN_ELEMENT                12

// Columns of mgweapons.2da
#define MGWEAPONS_COLUMN_CLASS                  1
#define MGWEAPONS_COLUMN_MODEL_NAME             2
#define MGWEAPONS_COLUMN_MAX_RATE_OF_FIRE       3
#define MGWEAPONS_COLUMN_RAPID_FIRE             4
#define MGWEAPONS_COLUMN_PARAM1                 5
#define MGWEAPONS_COLUMN_PARAM2                 6
#define MGWEAPONS_COLUMN_SPEED                  7
#define MGWEAPONS_COLUMN_MAX_DAMAGE             8
#define MGWEAPONS_COLUMN_INFLICT_DAMAGE         9
#define MGWEAPONS_COLUMN_LAUNCH_SOUND           10
#define MGWEAPONS_COLUMN_DIE_SOUND              11
#define MGWEAPONS_COLUMN_EXPLOSION_MODE         12
#define MGWEAPONS_COLUMN_SCORE_POINTS           13
#define MGWEAPONS_COLUMN_EXPL_TYPE              14
#define MGWEAPONS_COLUMN_IS_SPECIAL             15
#define MGWEAPONS_COLUMN_NAME_STRREF            16
#define MGWEAPONS_COLUMN_CHI_COST               17
#define MGWEAPONS_COLUMN_ICON                   18
#define MGWEAPONS_COLUMN_DESC_STRREF            19

class C2DA;
class CMGPlayerShip;

///////////////////////////////////////////////////////////////////////////////
//  CMGObjManager
//
//  The pools of objects of the mini-game and the tables they are made from
//  (133528 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGObjManager
{
public:
    CMGObjManager();
    // PC 0x00682F60
    ~CMGObjManager()
    {
        if (m_pWeaponParams != NULL)
        {
            delete[] m_pWeaponParams;
        }

        if (m_pEnemyParams != NULL)
        {
            delete[] m_pEnemyParams;
        }
    }

    int LoadParams();
    int LoadEnemyParams(C2DA* pModels);
    int LoadWeaponParams(C2DA* pModels);

    int AddKamikaze(int nType, Vector& vPosition, float fSpeed, float fFrequency, float fHomingTime, float fRange, int nPowerUp);
    int AddWayPointEnemy(int nType, int nNumWaypoints, int* pnWaypoints, int nCurveType, float fSpeed, float fFrequency, int nPowerUp);
    int AddEndBoss(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, int nPowerUp);
    int AddSpiritBoss(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, int nPowerUp);
    int AddTurret(int nType, Vector& vPosition, float fSpeed, float fYaw);
    int AddPowerUp(char* sModel, Vector& vPosition, unsigned int nType);
    int AddShockWave(Vector& vPosition, int nTeam, CMGElement eElement);
    int AddExplosion(char* sModel, Vector& vPosition, CMGObject* pOwner);

    CMGProjectile* AddWeapon(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddAirRocket(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddGroundRocket(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddBomb(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddFlak(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddMine(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddBarrel(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddHoming(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddTrackingProjectile(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddDamageOverTime(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddFreeze(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    void HealthDrain(CMGPlayerShip* pShip, int nWeapon);

    void Update(float fDeltaTime);
    void ResolveCollisions();
    void CollideEnemies(CMGObject* pObject, bool bAllies);
    void CollidePlayers(CMGObject* pObject);
    void CollidePlayersShockWave(CMGShockWave* pShockWave);
    bool DoDamage(CMGObject* pAttacker, CMGObject* pTarget);
    void DamageAll(int nDamage, bool bEverything);
    CMGEnemy* GetFirstEnemy();
    CMGEnemy* GetNextEnemy();
    CMGWeaponParams* GetWeaponParams() { return m_pWeaponParams; }  // name inferred: no symbol in the Android or Mac builds

    int FindModel(CExoString& sModel, C2DA* pModels);
    int FindOpenSlot(CMGObject* pFirst, int nCount, CMGObject* pNext, int& nNext);
    int UpdateArray(CMGObject* pFirst, int nCount, float fDeltaTime);
    BOOL AddInvisibility(int, Vector&, int, CMGElement);
    void CollideList(CMGObject*, CMGObject*, int);
    void CollidePowerUps(CMGObject*);
    int GetCorrectedDamage(CMGElement, int, CMGElement);

    CMGKamikaze m_aKamikazes[30];                           // +0
    int m_nNextKamikaze;                                    // +10800
    CMGAirRocket m_aAirRockets[70];                         // +10804
    int m_nNextAirRocket;                                   // +27884
    CMGGroundRocket m_aGroundRockets[70];                   // +27888
    int m_nNextGroundRocket;                                // +47488
    CMGWaypointEnemy m_aWaypointEnemies[30];                // +47492
    int m_nNextWaypointEnemy;                               // +58772
    CMGEndBoss m_aEndBosses[3];                             // +58776
    int m_nNextEndBoss;                                     // +59856
    CMGSpiritBoss m_aSpiritBosses[1];                       // +59860
    int m_nNextSpiritBoss;                                  // +60280
    CMGSpiritBossBall m_aSpiritBossBalls[5];                // +60284
    int m_nNextSpiritBossBall;                              // +62064
    CMGTurret m_aTurrets[30];                               // +62068
    int m_nNextTurret;                                      // +72388
    CMGBomb m_aBombs[10];                                   // +72392
    int m_nNextBomb;                                        // +75512
    CMGFlak m_aFlaks[50];                                   // +75516
    int m_nNextFlak;                                        // +87716
    CMGBarrel m_aBarrels[20];                               // +87720
    int m_nNextBarrel;                                      // +93400
    CMGMine m_aMines[30];                                   // +93404
    int m_nNextMine;                                        // +100724
    CMGShockWave m_aShockWaves[20];                         // +100728
    int m_nNextShockWave;                                   // +105208
    CMGPowerUp m_aPowerUps[10];                             // +105212
    int m_nNextPowerUp;                                     // +107412
    CMGHomingProjectile m_aHomingProjectiles[50];           // +107416
    int m_nNextHomingProjectile;                            // +120416
    CMGTrackingProjectile m_aTrackingProjectiles[30];       // +120420
    int m_nNextTrackingProjectile;                          // +127740
    CMGExplosion m_aExplosions[20];                         // +127744
    int m_nNextExplosion;                                   // +132144
    CMGDamageOverTimeAttack m_aDamageOverTimes[5];          // +132148
    int m_nNextDamageOverTime;                              // +133488
    CMGWeaponParams* m_pWeaponParams;                       // +133492
    int m_nNumWeaponParams;                                 // +133496
    CMGEnemyParams* m_pEnemyParams;                         // +133500
    int m_nNumEnemyParams;                                  // +133504
    CMGEnemy* m_pEnemyArray;                                // +133508, the pool GetNextEnemy is in
    int m_nEnemyIndex;                                      // +133512
    CMGEnemy* m_pCurrentEnemy;                              // +133516
    int m_nEnemyCount;                                      // +133520
    int m_nNumActiveEnemies;                                // +133524
};

#endif

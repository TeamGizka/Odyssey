#ifndef _MGENEMY_H_
#define _MGENEMY_H_

#include "mgobject.h"

class CMGEnemyParams;
class CMGPlayerShip;
class CMGSpiritBoss;

///////////////////////////////////////////////////////////////////////////////
//  CMGEnemy
//
//  An enemy of the flying mini-game: its row of the enemy table, its weapon
//  timers and its ambient sound (336 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGEnemy : public CMGObject
{
public:
    CMGEnemy();
    virtual ~CMGEnemy();

    virtual void Update(float fDeltaTime);
    virtual void Deactivate();
    virtual bool TakeDamage(int nDamage);
    virtual void FirePrimary();
    virtual void FireSecondary();
    virtual CMGProjectile* FireWeaponAt(int nWeapon, CMGObject* pTarget);

    int Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, unsigned int nPowerUp);
    float GetAzimuth(Vector& vDirection);

    static float m_MinSkill;

    float m_fFrequency;                     // +212
    CMGPlayerShip* m_pTarget;               // +216
    bool m_bGroundUnit;                     // +220
    unsigned int m_nPowerUp;                // +224
    CMGEnemyParams* m_pParams;              // +228
    float m_fPrimaryTimer;                  // +232
    float m_fSecondaryTimer;                // +236
    CMGObject* m_pAttacker;                 // +240
    CSoundCue m_cAmbientSound;              // +244
};

///////////////////////////////////////////////////////////////////////////////
//  CMGKamikaze: flies at the player (360 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGKamikaze : public CMGEnemy
{
public:
    CMGKamikaze();

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }

    int Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, float fHomingTime, float fRange, unsigned int nPowerUp);

    float m_fHomingTime;                    // +336
    float m_fTimer;                         // +340
    float m_fRangeSquared;                  // +344
    int m_nPhase;                           // +348
    float m_fRoll;                          // +352
    float m_fTurnRate;                      // +356
};

///////////////////////////////////////////////////////////////////////////////
//  CMGGroundEnemy: an enemy on the ground (340 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGGroundEnemy : public CMGEnemy
{
public:
    static const float MAX_ANGLE_SHIFT_PER_SEC;

    CMGGroundEnemy()
    {
        m_bGroundUnit = true;
        m_fYaw = 0.0f;
    }
    virtual ~CMGGroundEnemy() {}

    virtual void Update(float fDeltaTime);
    BOOL Spawn(int, Vector&, float);
    virtual CMGObject* GetNext() { return this + 1; }

    float m_fYaw;                           // +336
};

///////////////////////////////////////////////////////////////////////////////
//  CMGTurret: a ground enemy that turns to its target (344 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGTurret : public CMGGroundEnemy
{
public:
    CMGTurret();

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }

    int Spawn(int nType, Vector& vPosition, float fSpeed, float fYaw);

    float m_fTargetYaw;                     // +340
};

///////////////////////////////////////////////////////////////////////////////
//  CMGWaypointEnemy: follows a curve through waypoints (376 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGWaypointEnemy : public CMGEnemy
{
public:
    CMGWaypointEnemy();
    virtual ~CMGWaypointEnemy();

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }

    int Spawn(int nType, int nNumWaypoints, int* pnWaypoints, int nCurveType, float fSpeed, float fUnused, unsigned int nPowerUp);
    void ClearData();
    void SetNumWaypoints(int nNumWaypoints);
    void SetWaypoint(int nIndex, int nPosition);
    void DoneWaypoints();
    int GetSegment(float fTime);
    float Basis(int nIndex, float fTime);
    Vector GetCurvePoint(float fTime);
    int GetI(float);

    float m_fTime;                          // +336
    float m_fEndTime;                       // +340
    float m_fScroll;                        // +344
    float m_fYaw;                           // +348
    float m_fRoll;                          // +352
    float m_fTargetRoll;                    // +356
    int m_nCurveType;                       // +360
    int m_nNumWaypoints;                    // +364
    float* m_pfTimes;                       // +368
    Vector* m_pvWaypoints;                  // +372
};

///////////////////////////////////////////////////////////////////////////////
//  CMGEndBoss: the boss at the end of a mission (360 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGEndBoss : public CMGEnemy
{
public:
    CMGEndBoss();
    virtual ~CMGEndBoss() {}

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }
    virtual bool TakeDamage(int nDamage);

    int Spawn(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, float fFrequency, unsigned int nPowerUp);

    Vector m_vTarget;                       // +336
    int m_nStage;                           // +348
    float m_fStageTime;                     // +352
    float m_fClosestDistance;               // +356
};

///////////////////////////////////////////////////////////////////////////////
//  CMGSpiritBossBall: one of the five balls around the spirit boss (356 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGSpiritBossBall : public CMGEnemy
{
public:
    CMGSpiritBossBall();
    virtual ~CMGSpiritBossBall() {}

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Activate();
    virtual bool TakeDamage(int nDamage);
    virtual void FirePrimary();
    virtual void FireSecondary();

    int Spawn(char* sModel, Vector& vPosition, float fSpeed, int nMaxDamage, int nHitDamage, int nTeam);
    BOOL CanFire();
    void SetPosition(const Vector& vPosition);

    CMGSpiritBoss* m_pBoss;                 // +336
    float m_fSpin;                          // +340
    float m_fAngle;                         // +344
    float m_fDistance;                      // +348
    bool m_bSpinning;                       // +352
};

///////////////////////////////////////////////////////////////////////////////
//  CMGSpiritBoss: the end boss with five balls (420 bytes).
///////////////////////////////////////////////////////////////////////////////

#define MG_SPIRITBOSS_BALLS     5

class CMGSpiritBoss : public CMGEndBoss
{
public:
    CMGSpiritBoss();

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }
    virtual bool TakeDamage(int nDamage);
    virtual void FirePrimary();

    int Spawn(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, float fFrequency, unsigned int nPowerUp);
    void ChildDied();

    CMGSpiritBossBall* m_apBalls[MG_SPIRITBOSS_BALLS];  // +360
    float m_fTargetBallSpeed;               // +380
    float m_fSavedBallSpeed;                // +384
    float m_fBallSpeed;                     // +388
    float m_fBallAngle;                     // +392
    float m_fBallSpacing;                   // +396
    unsigned char m_pReserved400[4];        // +400, not named yet
    float m_fSpawnTime;                     // +404
    int m_nNumBalls;                        // +408
    bool m_bPreparing;                      // +412
    bool m_bFired;                          // +413
    bool m_bFinished;                       // +414
    float m_fPrepareTime;                   // +416
};

#endif

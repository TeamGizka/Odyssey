#ifndef _MGENEMY_H_
#define _MGENEMY_H_

#include "mgobject.h"

class CMGEnemyParams;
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
    virtual CMGObject* FireWeaponAt(int nWeapon, CMGObject* pTarget);

    int Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, unsigned int nPowerUp);
    float GetAzimuth(Vector& vDirection);

    float m_fFrequency;                     // +212
    int m_nPrimaryShots;                    // +216
    bool m_bGroundUnit;                     // +220
    unsigned int m_nPowerUp;                // +224
    CMGEnemyParams* m_pParams;              // +228
    float m_fPrimaryTimer;                  // +232
    float m_fSecondaryTimer;                // +236
    int m_nSecondaryShots;                  // +240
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

    int Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, float fAmplitude, float fDiveDistance, unsigned int nPowerUp);

    float m_fAmplitude;                     // +336
    int m_nPhase;                           // +340
    float m_fDiveDistance;                  // +344
    int m_bDiving;                          // +348
    float m_fTime;                          // +352
    float m_fPhaseRate;                     // +356
};

///////////////////////////////////////////////////////////////////////////////
//  CMGGroundEnemy: an enemy on the ground (340 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGGroundEnemy : public CMGEnemy
{
public:
    virtual void Update(float fDeltaTime);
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

    int Spawn(int nType, int nNumWaypoints, int* pnWaypoints, int nPath, float fSpeed, float fUnused, unsigned int nPowerUp);
    void ClearData();
    void SetNumWaypoints(int nNumWaypoints);
    void SetWaypoint(int nIndex, int nPosition);
    void DoneWaypoints();
    float Basis(int nIndex, float fTime);
    Vector GetCurvePoint(float fTime);

    int m_nSegment;                         // +336
    float m_fSegmentTime;                   // +340
    float m_fTime;                          // +344
    float m_fLength;                        // +348
    float m_fDistance;                      // +352
    float m_fSegmentLength;                 // +356
    int m_nPath;                            // +360
    int m_nNumWaypoints;                    // +364
    int* m_pnWaypoints;                     // +368
    Vector* m_pvWaypoints;                  // +372
};

///////////////////////////////////////////////////////////////////////////////
//  CMGEndBoss: the boss at the end of a mission (360 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGEndBoss : public CMGEnemy
{
public:
    CMGEndBoss();

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }
    virtual bool TakeDamage(int nDamage);

    int Spawn(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, unsigned int nPowerUp);

    Vector m_vTarget;                       // +336
    int m_nStage;                           // +348
    float m_fStageTime;                     // +352
    float m_fNextStageTime;                 // +356
};

///////////////////////////////////////////////////////////////////////////////
//  CMGSpiritBossBall: one of the five balls around the spirit boss (356 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGSpiritBossBall : public CMGEnemy
{
public:
    CMGSpiritBossBall();

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Activate();
    virtual bool TakeDamage(int nDamage);
    virtual void FirePrimary();
    virtual void FireSecondary();

    int Spawn(char* sModel, Vector& vPosition, float fAngle, int nMaxDamage, int nIndex, int nPowerUp);

    CMGSpiritBoss* m_pBoss;                 // +336
    float m_fAngle;                         // +340
    int m_nIndex;                           // +344
    int m_nShots;                           // +348
    float m_fFireTime;                      // +352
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

    int Spawn(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, unsigned int nPowerUp);

    CMGSpiritBossBall* m_apBalls[MG_SPIRITBOSS_BALLS];  // +360
    float m_fBallRadius;                    // +380
    float m_fPreviousBallRadius;            // +384
    unsigned char m_pReserved388[4];        // +388, not named yet
    float m_fBallAngle;                     // +392
    float m_fBallSpeed;                     // +396
    unsigned char m_pReserved400[4];        // +400, not named yet
    int m_bBallHit;                         // +404
    int m_nNumBalls;                        // +408
    bool m_bPreparing;                      // +412
    float m_fPrepareTime;                   // +416
};

#endif

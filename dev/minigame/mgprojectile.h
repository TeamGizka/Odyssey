#ifndef _MGPROJECTILE_H_
#define _MGPROJECTILE_H_

#include "exobase.h"
#include "mgobject.h"
#include <float.h>

class CAurObject;
class CMGWeaponParams;
class Part;

///////////////////////////////////////////////////////////////////////////////
//  CMGProjectile
//
//  What a weapon of the mini-game fires (244 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGProjectile : public CMGObject
{
public:
    CMGProjectile();

    virtual bool IsProjectile() { return true; }
    // PC 0x006866E0
    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Activate() { CMGObject::Activate(); }
    virtual void Deactivate();
    virtual bool TakeDamage(int nDamage);
    // PC 0x006866F0
    virtual void SetOwner(CMGObject* pOwner, Part* pOwnerPart)
    {
        m_pOwner = pOwner;
        m_pOwnerPart = pOwnerPart;
    }
    // PC 0x00686710
    virtual void CompensateScrollSpeed(bool bCompensate)
    {
        m_bCompensateScrollSpeed = bCompensate;
    }

    int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);

    float m_fAcceleration;                  // +212
    float m_fDuration;                      // +216
    char* m_sFireSound;                     // +220
    CMGObject* m_pOwner;                    // +224
    bool m_bCompensateScrollSpeed;          // +228
    Part* m_pOwnerPart;                     // +232
    CMGWeaponParams* m_pParams;             // +236
    CAurObject* m_pTrail;                   // +240
};

///////////////////////////////////////////////////////////////////////////////
//  CMGAirRocket (244 bytes)
///////////////////////////////////////////////////////////////////////////////

class CMGAirRocket : public CMGProjectile
{
public:
    // PC 0x0068E800
    CMGAirRocket() { }

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Activate();
    virtual void Update(float fDeltaTime);
};

///////////////////////////////////////////////////////////////////////////////
//  CMGHomingProjectile (260 bytes)
///////////////////////////////////////////////////////////////////////////////

class CMGHomingProjectile : public CMGProjectile
{
public:
    // PC 0x0068E080
    CMGHomingProjectile()
    {
        m_pTarget = NULL;
        m_fLifeTime = FLT_MAX;
    }

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Activate();
    virtual void Update(float fDeltaTime);
    virtual void FindTarget();

    int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);

    CMGObject* m_pTarget;                   // +244
    float m_fLifeTime;                      // +248
    unsigned char m_pReserved252[8];        // +252, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CMGGroundRocket (280 bytes)
///////////////////////////////////////////////////////////////////////////////

class CMGGroundRocket : public CMGProjectile
{
public:
    static const float MIN_HEIGHT;
    static const float MAX_HEIGHT;

    CMGGroundRocket();

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Update(float fDeltaTime);

    int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);
    void SetInitialVelocity(Vector*);

    float m_fTime;                          // +244
    Vector m_vStartVelocity;                // +248
    Vector m_vStartPosition;                // +260
    int m_nPhase;                           // +272
    float m_fHeight;                        // +276
};

///////////////////////////////////////////////////////////////////////////////
//  CMGWeaponStyle
//
//  The weapons of a style by level: one table of three columns.
///////////////////////////////////////////////////////////////////////////////

struct CMGWeaponStyleLevel
{
    int m_nPrimaryWeapon;                   // +0
    int m_nSecondaryWeapon;                 // +4
    int m_nChargedWeapon;                   // +8
};

class CMGWeaponStyle
{
public:
    CMGWeaponStyle()
    {
        m_pLevels = NULL;
        m_nNumLevels = 0;
    }
    ~CMGWeaponStyle() { delete[] m_pLevels; }

    bool Load(CResRef cResRef);
    int GetWeapon(int nLevel, int nType);

    CResRef m_cResRef;                      // +0
    CMGWeaponStyleLevel* m_pLevels;         // +16
    int m_nNumLevels;                       // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CMGBomb (312 bytes)
///////////////////////////////////////////////////////////////////////////////

class CMGBomb : public CMGProjectile
{
public:
    CMGBomb();

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Update(float fDeltaTime);
    virtual void Deactivate();

    int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);
    void ComputeHitPoint();
    static Vector ComputeTrajectory(Vector&, Vector&, float);
    Vector GetInitialVelocity();

    // PC 0x00681590
    static void SetReticle(CResRef cResRef) { m_ReticleResRef = cResRef; }

    static CResRef m_ReticleResRef;
    static float m_fReticleScale;

    float m_fTime;                          // +244
    float m_fHeight;                        // +248
    Vector m_vStartVelocity;                // +252
    Vector m_vStartPosition;                // +264
    Vector m_vCameraPosition;               // +276
    CAurObject* m_pReticle;                 // +288
    Vector m_vHitPoint;                     // +292
    float m_fLead;                          // +304
    float m_fDropSpeed;                     // +308
};

///////////////////////////////////////////////////////////////////////////////
//  CMGFlak (244 bytes)
///////////////////////////////////////////////////////////////////////////////

class CMGFlak : public CMGProjectile
{
public:
    // PC 0x0068E0C0
    CMGFlak() { }

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Update(float fDeltaTime);
};

///////////////////////////////////////////////////////////////////////////////
//  CMGMine (244 bytes)
///////////////////////////////////////////////////////////////////////////////

class CMGMine : public CMGProjectile
{
public:
    // PC 0x0068E0E0
    CMGMine() { }

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Update(float fDeltaTime);
    virtual bool TakeDamage(int nDamage);
};

///////////////////////////////////////////////////////////////////////////////
//  CMGBarrel (284 bytes)
///////////////////////////////////////////////////////////////////////////////

class CMGBarrel : public CMGProjectile
{
public:
    // PC 0x0068E100
    CMGBarrel()
    {
        m_bFlash = false;
    }

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Update(float fDeltaTime);

    int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);
    void SelectGoalDir();
    void ToggleHilite();

    float m_fTime;                          // +244
    float m_fLifeTime;                      // +248
    float m_fRange;                         // +252
    Vector m_vGoalDir;                      // +256
    Vector m_vStartPosition;                // +268
    bool m_bFlash;                          // +280
};

///////////////////////////////////////////////////////////////////////////////
//  CMGShockWave
//
//  The blast of a barrel, which grows until it dies out (224 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGShockWave : public CMGObject
{
public:
    CMGShockWave();

    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Update(float fDeltaTime);

    int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);

    float m_fTime;                          // +212
    float m_fScale;                         // +216
    bool m_bHitPlayer;                      // +220
};

///////////////////////////////////////////////////////////////////////////////
//  CMGTrackingProjectile
//
//  Stays with its owner: a shield, or a side car that fires with it
//  (244 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGTrackingProjectile : public CMGProjectile
{
public:
    // PC 0x0068E150
    CMGTrackingProjectile() { }

    virtual bool IsShield() { return true; }
    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Update(float fDeltaTime);
    virtual void SetOwner(CMGObject* pOwner, Part* pOwnerPart);
    virtual bool TakeDamage(int nDamage);
    virtual void FireSideCar(int nWeapon);
};

///////////////////////////////////////////////////////////////////////////////
//  CMGDamageOverTimeAttack
//
//  Hits everything on the screen again and again (268 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGDamageOverTimeAttack : public CMGProjectile
{
public:
    CMGDamageOverTimeAttack();

    virtual void Update(float fDeltaTime);
    // PC 0x00687FF0
    virtual bool TakeDamage(int nDamage) { return false; }
    virtual CMGObject* GetNext() { return this + 1; }
    virtual int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);

    float m_fDelay;                         // +244
    int m_nNumHits;                         // +248
    float m_fHitPeriod;                     // +252
    int m_nHits;                            // +256
    float m_fHitTime;                       // +260
    float m_fTime;                          // +264
};

#endif

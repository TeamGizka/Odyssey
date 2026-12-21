///////////////////////////////////////////////////////////////////////////////
//  mgenemy.cpp
//
//  The enemies of the flying mini-game.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "exobase.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "mgenemy.h"
#include "mgenemyparams.h"
#include "mgweaponparams.h"
#include "mgobjmanager.h"
#include "mgpowerup.h"
#include "mgtimeline.h"
#include "cminigame.h"

#define MGENEMY_AMBIENT_SOUND_DISTANCE  200.0f

// PC 0x0068A1D0
CMGEnemy::CMGEnemy()
{
    m_fFrequency = 0.0f;
    m_nMaxDamage = 0;
    m_bGroundUnit = false;
    m_nPrimaryShots = 0;
    m_nPowerUp = 0;
    m_pParams = NULL;
    m_fPrimaryTimer = 0.0f;
    m_fSecondaryTimer = 0.0f;
    m_nSecondaryShots = 0;
}

// PC 0x0068A250
CMGEnemy::~CMGEnemy()
{
    m_cAmbientSound.Stop(TRUE);
}

// PC 0x0068A2C0
void CMGEnemy::Deactivate()
{
    m_cAmbientSound.Stop(TRUE);
    CMGObject::Deactivate();
}

// PC 0x0068A2E0
void CMGEnemy::Update(float fDeltaTime)
{
    m_fPrimaryTimer += fDeltaTime;
    m_fSecondaryTimer += fDeltaTime;

    if (m_pParams->m_nPrimaryWeapon != -1 &&
        m_fPrimaryTimer >= g_pMiniGame->m_cObjManager.m_pWeaponParams[m_pParams->m_nPrimaryWeapon].m_fFireRate)
    {
        FirePrimary();
        m_fPrimaryTimer = 0.0f;
    }
    if (m_pParams->m_nSecondaryWeapon != -1 &&
        m_fSecondaryTimer >= g_pMiniGame->m_cObjManager.m_pWeaponParams[m_pParams->m_nSecondaryWeapon].m_fFireRate)
    {
        FireSecondary();
        m_fSecondaryTimer = 0.0f;
    }

    if (m_pParams->m_sAmbientSound != "")
    {
        Vector vPosition = GetPosition();
        Vector vListener = g_pAppBase->m_pCampaign->m_pCamera->GetPosition();
        if (magnitude(vListener - vPosition) > MGENEMY_AMBIENT_SOUND_DISTANCE)
        {
            m_cAmbientSound.Stop(TRUE);
        }
        else if (!m_cAmbientSound.m_bPlaying && !m_cAmbientSound.m_bStarting)
        {
            m_cAmbientSound.Stop(TRUE);
            g_pExoSound->Play3DCue(&m_cAmbientSound, m_pParams->m_sAmbientSound, GetPosition(), 0xFFFFFFFF);
        }
    }

    m_cAmbientSound.SetPosition(GetPosition());
    CMGObject::Update(fDeltaTime);
}

// TODO 0x0068C080 CMGEnemy::FirePrimary
// TODO 0x0068C4B0 CMGEnemy::FireSecondary

// PC 0x0068A4B0
int CMGEnemy::Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, unsigned int nPowerUp)
{
    m_nSecondaryShots = 0;
    m_pParams = &g_pMiniGame->m_cObjManager.m_pEnemyParams[nType];
    if (CMGObject::Spawn(m_pParams->m_sModel.CStr(), vPosition, fSpeed, m_pParams->m_nHitPoints,
                          m_pParams->m_nPoints, m_pParams->m_nAllegiancePoints < 0, m_pParams->m_eElement))
    {
        m_fFrequency = fFrequency;
        m_nPowerUp = nPowerUp;
        m_bGroundUnit = false;
        m_nPrimaryShots = 0;
        m_pModel->SetObjectScale(m_pParams->m_fScale, true);
        if (m_pParams->m_sAmbientSound != "")
        {
            m_cAmbientSound.Stop(TRUE);
            g_pExoSound->Play3DCue(&m_cAmbientSound, m_pParams->m_sAmbientSound, GetPosition(), 0xFFFFFFFF);
        }
        return 1;
    }
    return 0;
}

// PC 0x0068A5D0
bool CMGEnemy::TakeDamage(int nDamage)
{
    Vector vPosition = GetPosition();
    bool bKilled = CMGObject::TakeDamage(nDamage);
    if (bKilled == true)
    {
        g_pMiniGame->AddAllegiancePoints(m_pParams->m_nAllegiancePoints);
        if (m_nPowerUp != 0)
        {
            g_pMiniGame->m_cObjManager.AddPowerUp(CMGPowerUp::GetModelFromType(m_nPowerUp), vPosition, m_nPowerUp);
        }
        g_pExoSound->Play3DOneShotCue(m_pParams->m_sDeathSound, vPosition, 0xFFFFFFFF);
        m_cAmbientSound.Stop(TRUE);

        CExoString sExplosion;
        sExplosion.Format("%s", m_pParams->m_sExplosion.CStr());
        g_pMiniGame->m_cObjManager.AddExplosion(sExplosion.CStr(), vPosition, this);

        if (m_pParams->m_sModel == "C_SiegeSAM_")
        {
            g_pMiniGame->m_bBossDestroyed = true;
        }
    }
    return bKilled;
}

// PC 0x0068A740
float CMGEnemy::GetAzimuth(Vector& vDirection)
{
    float fAngle = asin(vDirection.m_fY);
    if (vDirection.m_fX < 0.0f)
    {
        return (PI - fAngle) * RAD_TO_DEG;
    }
    if (vDirection.m_fY < 0.0f)
    {
        fAngle += TWO_PI;
    }
    return fAngle * RAD_TO_DEG;
}

// PC 0x0068A790
CMGKamikaze::CMGKamikaze()
{
    m_fAmplitude = 0.0f;
    m_nPhase = 0;
    m_fDiveDistance = 0.0f;
    m_bDiving = 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0068A7C0
int CMGKamikaze::Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, float fAmplitude, float fDiveDistance, unsigned int nPowerUp)
{
    if (fSpeed == 0.0f)
    {
        EXOWARNING(FALSE, "CMGKamikaze::Spawn(): Kamikaze with 0 speed. Kick Sheldon in the nuts.");
    }
    if (CMGEnemy::Spawn(nType, vPosition, fSpeed, fFrequency, nPowerUp))
    {
        m_fDiveDistance = fDiveDistance;
        m_nPhase = 0;
        m_fPhaseRate = fFrequency * PI;
        m_bDiving = 0;
        m_fTime = 0.0f;
        m_fAmplitude = fAmplitude;
        return 1;
    }
    return 0;
}

// TODO 0x0068A860 CMGKamikaze::Update
// TODO 0x0068B050 CMGGroundEnemy::Update

// PC 0x0068C920
CMGTurret::CMGTurret()
{
    m_fYaw = 0.0f;
    m_fTargetYaw = 0.0f;
    m_bGroundUnit = true;
}

// PC 0x0068B200
int CMGTurret::Spawn(int nType, Vector& vPosition, float fSpeed, float fYaw)
{
    m_fYaw = fYaw;
    if (CMGEnemy::Spawn(nType, vPosition, 0.0f, fSpeed, 0))
    {
        m_bGroundUnit = true;
        m_pModel->SetOrientation(YawPitchRoll(fYaw, 0.0f, 0.0f));
        return 1;
    }
    return 0;
}

// PC 0x0068B2A0
void CMGWaypointEnemy::ClearData()
{
    m_nSegment = 0;
    m_fSegmentTime = 0.0f;
    m_fTime = 0.0f;
    m_fPrimaryTimer = 0.0f;
    m_fSecondaryTimer = 0.0f;
    m_nPath = -1;
    m_nNumWaypoints = 0;
    delete[] m_pnWaypoints;
    delete[] m_pvWaypoints;
    m_pnWaypoints = NULL;
    m_pvWaypoints = NULL;
    m_fDistance = 0.0f;
    m_fSegmentLength = 0.0f;
    m_fLength = 0.0f;
}

// PC 0x0068C980
CMGWaypointEnemy::CMGWaypointEnemy()
{
    m_pnWaypoints = NULL;
    m_pvWaypoints = NULL;
    ClearData();
}

// PC 0x0068C9F0
CMGWaypointEnemy::~CMGWaypointEnemy()
{
    ClearData();
}

// PC 0x0068DA80
int CMGWaypointEnemy::Spawn(int nType, int nNumWaypoints, int* pnWaypoints, int nPath, float fSpeed, float fUnused, unsigned int nPowerUp)
{
    ClearData();
    m_nPath = nPath;
    m_fSpeed = fSpeed;
    SetNumWaypoints(nNumWaypoints);
    for (int nWaypoint = 0; nWaypoint < nNumWaypoints; nWaypoint++)
    {
        SetWaypoint(nWaypoint, pnWaypoints[nWaypoint]);
    }
    DoneWaypoints();

    Vector vPosition;
    vPosition = CMGTimeLine::GeneratePosition(pnWaypoints[0], 0.0f);
    return CMGEnemy::Spawn(nType, vPosition, fSpeed, 1.0f, nPowerUp);
}

// PC 0x0068B310
void CMGWaypointEnemy::SetNumWaypoints(int nNumWaypoints)
{
    m_nNumWaypoints = nNumWaypoints + 2;
    m_pnWaypoints = new int[m_nNumWaypoints];
    m_pvWaypoints = new Vector[m_nNumWaypoints];
}

// TODO 0x0068B390 CMGWaypointEnemy::SetWaypoint
// TODO 0x0068CA40 CMGWaypointEnemy::DoneWaypoints
// TODO 0x0068B5B0 CMGWaypointEnemy::Basis
// TODO 0x0068DB30 CMGWaypointEnemy::Update
// TODO 0x0068CBF0 CMGWaypointEnemy::GetCurvePoint

// PC 0x0068B740
CMGEndBoss::CMGEndBoss()
{
    m_fStageTime = 0.0f;
    m_nStage = 0;
    m_fNextStageTime = 1000000000.0f;
}

// TODO 0x0068B780 CMGEndBoss::Spawn
// TODO 0x0068B8A0 CMGEndBoss::Update
// TODO 0x0068CCC0 CMGEndBoss::TakeDamage

// PC 0x0068BB80
CMGObject* CMGEnemy::FireWeaponAt(int nWeapon, CMGObject* pTarget)
{
    CMGObject* pProjectile = Fire(nWeapon, MG_WEAPON_PRIMARY, 0);
    Vector vDirection = pTarget->GetPosition() - GetPosition();
    vDirection.Normalize();
    if (pProjectile != NULL)
    {
        pProjectile->m_vVelocity = vDirection;
    }
    return pProjectile;
}

// PC 0x0068CF20
CMGSpiritBoss::CMGSpiritBoss()
{
    for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
    {
        m_apBalls[nBall] = NULL;
    }
    m_fBallAngle = 0.0f;
    m_fBallRadius = 50.0f;
    m_fBallSpeed = 72.0f;
}

// TODO 0x0068BC00 CMGSpiritBoss::Spawn
// TODO 0x0068CFD0 CMGSpiritBoss::Update

// PC 0x0068D610
bool CMGSpiritBoss::TakeDamage(int nDamage)
{
    bool bKilled = false;
    for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
    {
        int nState = m_apBalls[nBall]->m_nState;
        if (nState == MGOBJECT_STATE_SPAWNING || nState == MGOBJECT_STATE_ACTIVE || nState == MGOBJECT_STATE_INVULNERABLE)
        {
            return bKilled;
        }
    }

    bKilled = CMGEndBoss::TakeDamage(nDamage);
    if (bKilled)
    {
        for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
        {
            m_apBalls[nBall]->TakeDamage(0x40000000);
        }
    }
    return bKilled;
}

// PC 0x0068BDB0
void CMGSpiritBoss::FirePrimary()
{
    m_bPreparing = true;
    m_fPrepareTime = 0.0f;
    m_fPreviousBallRadius = m_fBallRadius;
    m_fBallRadius = 0.0f;
    for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
    {
        m_apBalls[nBall]->m_pModel->PlayAnimation("pre", 1.0f, 1, 0.0f, -1.0f, NULL);
    }
}

// PC 0x0068BE10
CMGSpiritBossBall::CMGSpiritBossBall()
{
    m_bOwnsModel = false;
}

// TODO 0x0068BE30 CMGSpiritBossBall::Spawn

// PC 0x0068BEE0
void CMGSpiritBossBall::Activate()
{
    m_pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
    m_nShots = 0;
    CMGObject::Activate();
    m_nDamage = 0;
}

// TODO 0x0068BF20 CMGSpiritBossBall::Update

// PC 0x0068C030
bool CMGSpiritBossBall::TakeDamage(int nDamage)
{
    bool bKilled = CMGEnemy::TakeDamage(nDamage);
    if (bKilled)
    {
        CMGSpiritBoss* pBoss = m_pBoss;
        pBoss->m_nNumBalls--;
        pBoss->m_bBallHit = 0;
    }
    return bKilled;
}

// TODO 0x0068D670 CMGSpiritBossBall::FirePrimary
// TODO 0x0068D840 CMGSpiritBossBall::FireSecondary

///////////////////////////////////////////////////////////////////////////////
//  mgenemy.cpp
//  The enemies of the flying mini-game.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <float.h>
#include <stdlib.h>
#include "exobase.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/auremitter.h"
#include "../Warriors/cwartlktable.h"
#include "../Warriors/cguimanager.h"
#include "../Warriors/cguiareatransition.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "mgenemy.h"
#include "mgenemyparams.h"
#include "mgweaponparams.h"
#include "mgobjmanager.h"
#include "mgpowerup.h"
#include "mgtimeline.h"
#include "mgprojectile.h"
#include "cmgplayership.h"
#include "cminigame.h"

#define MGENEMY_AMBIENT_SOUND_DISTANCE  200.0f
#define MGENEMY_TURN_RATE               180.0f
const float CMGGroundEnemy::MAX_ANGLE_SHIFT_PER_SEC = 180.0f;

// How the model of an enemy turns to its course
#define MGENEMY_ORIENTATION_NONE        0
#define MGENEMY_ORIENTATION_REVERSED    1
#define MGENEMY_ORIENTATION_COURSE      2

// The phases of a kamikaze
#define MGKAMIKAZE_PHASE_SEARCH         0
#define MGKAMIKAZE_PHASE_APPROACH       1
#define MGKAMIKAZE_PHASE_HOMING         2
#define MGKAMIKAZE_PHASE_LEAVE          3

// The curves a waypoint enemy can follow
#define MGWAYPOINT_CURVE_CATMULLROM     0
#define MGWAYPOINT_CURVE_BSPLINE        1
#define MGWAYPOINT_CURVE_STEPS          12

#define TLK_STRREF_MG_VICTORY           119434
#define MGENDBOSS_TEXT_BORDER           5

#define MGENDBOSS_STAGE_APPROACH        0
#define MGENDBOSS_STAGE_HOLD            1

#define MGSPIRITBOSS_BALL_DISTANCE      40.0f
#define MGSPIRITBOSS_BALL_ENEMY         116
#define MGSPIRITBOSS_BALL_WEAPON        33

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0068A1D0
CMGEnemy::CMGEnemy()
{
    m_fFrequency = 0.0f;
    m_nMaxDamage = 0;
    m_bGroundUnit = false;
    m_pTarget = NULL;
    m_nPowerUp = 0;
    m_pParams = NULL;
    m_fPrimaryTimer = 0.0f;
    m_fSecondaryTimer = 0.0f;
    m_pAttacker = NULL;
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
        Vector vListener = g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
        if (magnitude(vListener - vPosition) > MGENEMY_AMBIENT_SOUND_DISTANCE)
        {
            m_cAmbientSound.Stop(TRUE);
        }
        else if (!m_cAmbientSound.IsPlaying() && !m_cAmbientSound.m_bStarting)
        {
            m_cAmbientSound.Stop(TRUE);
            g_pExoSound->Play3DCue(&m_cAmbientSound, m_pParams->m_sAmbientSound, GetPosition(), SOUND_CUE_DEFAULT_FLAGS);
        }
    }

    m_cAmbientSound.SetPosition(GetPosition());
    CMGObject::Update(fDeltaTime);
}

// PC 0x0068C080
void CMGEnemy::FirePrimary()
{
    CMGWeaponParams* pWeapon = &g_pMiniGame->m_cObjManager.m_pWeaponParams[m_pParams->m_nPrimaryWeapon];
    CMGPlayerShip* pPlayerShips = g_pMiniGame->m_pPlayerShips;
    Vector vPosition = m_pModel->GetPosition();
    bool bTargetFound = false;
    Vector vDirection;
    Vector vTarget;
    float fClosest = FLT_MAX;

    if (pWeapon->m_nType != MG_WEAPONTYPE_STRAIGHTROCKET)
    {
        for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++)
        {
            if (!pPlayerShips[nPlayer].m_bInvisible)
            {
                Vector vDelta = vPosition - pPlayerShips[nPlayer].GetPosition();
                if (magnitude(vDelta) < fClosest)
                {
                    fClosest = magnitude(vDelta);
                    vTarget = pPlayerShips[nPlayer].GetPosition();
                    bTargetFound = true;
                }
            }
        }
        if (!bTargetFound)
        {
            return;
        }
    }

    for (int nHook = 0; nHook < m_lstPrimWeapHooks.GetSize(); nHook++)
    {
        CMGProjectile* pProjectile = Fire(m_pParams->m_nPrimaryWeapon, MG_WEAPON_PRIMARY, nHook);
        if (pProjectile != NULL)
        {
            vPosition = ((Part*)m_lstPrimWeapHooks[nHook])->m_vPosition + m_pModel->GetPosition();
            if (pWeapon->m_nType == MG_WEAPONTYPE_STRAIGHTROCKET)
            {
                Quaternion qHook;
                Vector vHook;
                m_lstPrimWeapHooks[nHook]->GetWorld(vHook, qHook);
                vDirection = qHook.ydir();
                vDirection.m_fZ = 0.0f;
                if (pProjectile->m_fSpeed != 0.0f)
                {
                    vDirection.m_fY += g_pMiniGame->m_fScrollSpeed / pProjectile->m_fSpeed;
                }
            }
            else
            {
                float fTime = (fClosest / pProjectile->m_fSpeed);
                vTarget.m_fY += (fTime * g_pMiniGame->m_fScrollSpeed);
                vDirection = vTarget - vPosition;
                float fDistance = magnitude(vDirection);
                if (fDistance >= 0.000001f)
                {
                    vDirection /= fDistance;
                }
                else
                {
                    vDirection = xaxis;
                }
            }

            CAurObject* pModel = pProjectile->m_pModel;
            pProjectile->m_vVelocity = vDirection;
            pModel->SetOrientation(YawPitchRoll(-RAD_TO_DEG * (atan2(vDirection.m_fX, vDirection.m_fY)), asin(vDirection.m_fZ) * RAD_TO_DEG, 0.0f));
            pProjectile->SetOwner(this, (Part*)m_lstPrimWeapHooks[nHook]);
            pProjectile->m_nTeam = 0;
        }
    }
}

// PC 0x0068C4B0
void CMGEnemy::FireSecondary()
{
    CMGWeaponParams* pWeapon = &g_pMiniGame->m_cObjManager.m_pWeaponParams[m_pParams->m_nSecondaryWeapon];
    CMGPlayerShip* pPlayerShip = g_pMiniGame->m_pPlayerShips;
    Vector vPosition = m_pModel->GetPosition();
    bool bTargetFound = false;
    Vector vTarget;
    float fClosest = FLT_MAX;
    Vector vDirection;

    if (pWeapon->m_nType != MG_WEAPONTYPE_STRAIGHTROCKET)
    {
        for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++, pPlayerShip++)
        {
            if (!pPlayerShip->m_bInvisible)
            {
                Vector vDelta = vPosition - pPlayerShip->GetPosition();
                if (magnitude(vDelta) < fClosest)
                {
                    fClosest = magnitude(vDelta);
                    vTarget = pPlayerShip->GetPosition();
                    bTargetFound = true;
                }
            }
        }
        if (!bTargetFound)
        {
            return;
        }
    }

    for (int nHook = 0; nHook < m_lstSecWeapHooks.m_nCount; nHook++)
    {
        CMGProjectile* pProjectile = Fire(m_pParams->m_nSecondaryWeapon, MG_WEAPON_SECONDARY, nHook);
        if (pProjectile != NULL)
        {
            vPosition = ((Part*)m_lstSecWeapHooks[nHook])->m_vPosition + m_pModel->GetPosition();
            if (pWeapon->m_nType == MG_WEAPONTYPE_STRAIGHTROCKET || pWeapon->m_nType == MG_WEAPONTYPE_HOMING)
            {
                Quaternion qHook = ((Part*)m_lstSecWeapHooks[nHook])->m_qOrientation * m_pModel->GetOrientation();
                vDirection = qHook.ydir();
                if (pWeapon->m_nType == MG_WEAPONTYPE_STRAIGHTROCKET)
                {
                    vDirection.m_fY += g_pMiniGame->m_fScrollSpeed / pProjectile->m_fSpeed;
                }
            }
            else
            {
                float fTime = (fClosest / pProjectile->m_fSpeed);
                vTarget.m_fY += (fTime * g_pMiniGame->m_fScrollSpeed);
                Vector vDirection = vTarget - vPosition;
                float fDistance = magnitude(vDirection);
                if (fDistance >= 0.000001f)
                {
                    vDirection /= fDistance;
                }
                else
                {
                    vDirection = xaxis;
                }
            }

            CAurObject* pModel = pProjectile->m_pModel;
            pProjectile->m_vVelocity = vDirection;
            if (pModel != NULL)
            {
                float fYaw = (vDirection.m_fY < 0.0f ? 180.0f : 0.0f) - atan2(vDirection.m_fX, vDirection.m_fY) * RAD_TO_DEG;
                pModel->SetOrientation(YawPitchRoll(fYaw, asin(vDirection.m_fZ) * RAD_TO_DEG, 0.0f));
            }
            pProjectile->SetOwner(this, NULL);
            pProjectile->m_nTeam = 0;
        }
    }
}

// PC 0x0068A4B0
int CMGEnemy::Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, unsigned int nPowerUp)
{
    m_pAttacker = NULL;
    m_pParams = &g_pMiniGame->m_cObjManager.m_pEnemyParams[nType];
    int nTeam = m_pParams->m_nAllegiancePoints < 0;
    if (CMGObject::Spawn(m_pParams->m_sModel.CStr(), vPosition, fSpeed, m_pParams->m_nHitPoints,
                          m_pParams->m_nHitDamage, nTeam, m_pParams->m_eElement))
    {
        m_fFrequency = fFrequency;
        m_nPowerUp = nPowerUp;
        m_bGroundUnit = false;
        m_pTarget = NULL;
        m_pModel->SetObjectScale(m_pParams->m_fScale, true);
        if (m_pParams->m_sAmbientSound != "")
        {
            m_cAmbientSound.Stop(TRUE);
            g_pExoSound->Play3DCue(&m_cAmbientSound, m_pParams->m_sAmbientSound, GetPosition(), SOUND_CUE_DEFAULT_FLAGS);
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
            CMGObjManager* pObjManager = &g_pMiniGame->m_cObjManager;
            pObjManager->AddPowerUp(CMGPowerUp::GetModelFromType(m_nPowerUp), vPosition, m_nPowerUp);
        }
        g_pExoSound->Play3DOneShotCue(m_pParams->m_sDeathSound, vPosition, SOUND_CUE_DEFAULT_FLAGS);
        m_cAmbientSound.Stop(TRUE);

        {
            CExoString sExplosion;
            sExplosion.Format("%s", m_pParams->m_sExplosion.CStr());
            CMGObjManager* pObjManager = &g_pMiniGame->m_cObjManager;
            pObjManager->AddExplosion(sExplosion.CStr(), vPosition, this);
        }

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
    m_fHomingTime = 0.0f;
    m_fTimer = 0.0f;
    m_fRangeSquared = 0.0f;
    m_nPhase = MGKAMIKAZE_PHASE_SEARCH;
}

// PC 0x0068A7C0
int CMGKamikaze::Spawn(int nType, Vector& vPosition, float fSpeed, float fFrequency, float fHomingTime, float fRange, unsigned int nPowerUp)
{
    if (fSpeed == 0.0f)
    {
        EXOWARNING(FALSE, "CMGKamikaze::Spawn(): Kamikaze with 0 speed. Kick Sheldon in the nuts.");
    }
    if (CMGEnemy::Spawn(nType, vPosition, fSpeed, fFrequency, nPowerUp))
    {
        m_fRangeSquared = fRange;
        m_fTimer = 0.0f;
        m_fTurnRate = fFrequency * PI;
        m_nPhase = MGKAMIKAZE_PHASE_SEARCH;
        m_fRoll = 0.0f;
        m_fHomingTime = fHomingTime;
        return 1;
    }
    return 0;
}

// PC 0x0068A860
void CMGKamikaze::Update(float fDeltaTime)
{
    Vector vMinimum;
    Vector vMaximum;
    Vector vDirection;
    float fClosest = FLT_MAX;

    CMGEnemy::Update(fDeltaTime);
    if (!IsAlive())
    {
        return;
    }

    if (m_pTarget != NULL && m_pTarget->m_bInvisible)
    {
        m_nPhase = MGKAMIKAZE_PHASE_SEARCH;
        vDirection.m_fX = 0.0f;
        vDirection.m_fY = -1.0f;
        vDirection.m_fZ = 0.0f;
    }

    switch (m_nPhase)
    {
    case MGKAMIKAZE_PHASE_SEARCH:
    {
        m_pTarget = NULL;
        for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++)
        {
            if (!g_pMiniGame->m_pPlayerShips[nPlayer].m_bInvisible)
            {
                Vector vPlayer = g_pMiniGame->m_pPlayerShips[nPlayer].GetPosition();
                float fDistance = (vPlayer - m_pModel->GetPosition()) * (vPlayer - m_pModel->GetPosition());
                if (fDistance < fClosest)
                {
                    fClosest = fDistance;
                    m_pTarget = &g_pMiniGame->m_pPlayerShips[nPlayer];
                }
            }
        }
        if (m_pTarget != NULL)
        {
            m_pTarget->m_pModel->GetBoundingBox(vMinimum, vMaximum);
            m_fRangeSquared = (vMaximum - vMinimum) * (vMaximum - vMinimum) * 0.5f;
            vDirection = m_pTarget->GetPosition() - m_pModel->GetPosition();
            m_nPhase = MGKAMIKAZE_PHASE_APPROACH;
        }
        break;
    }

    case MGKAMIKAZE_PHASE_APPROACH:
    {
        vDirection = m_pTarget->GetPosition() - m_pModel->GetPosition();
        Vector vPlayer;
        vPlayer = m_pTarget->GetPosition();
        if ((vPlayer - m_pModel->GetPosition()) * (vPlayer - m_pModel->GetPosition()) < m_fRangeSquared)
        {
            m_nPhase = MGKAMIKAZE_PHASE_HOMING;
            m_fTimer = 0.0f;
        }
        break;
    }

    case MGKAMIKAZE_PHASE_HOMING:
        vDirection = m_pTarget->GetPosition() - m_pModel->GetPosition();
        m_fTimer += fDeltaTime;
        if (m_fTimer > m_fHomingTime)
        {
            m_nPhase = MGKAMIKAZE_PHASE_LEAVE;
        }
        break;

    case MGKAMIKAZE_PHASE_LEAVE:
        vDirection.m_fX = 0.0f;
        vDirection.m_fY = -1.0f;
        vDirection.m_fZ = 0.0f;
        break;
    }

    vDirection.m_fZ = 0.0f;
    vDirection.Normalize();

    float fTurn = m_fTurnRate * fDeltaTime;
    float fCosine = __min(1.0f, __max(-1.0f, m_vVelocity * vDirection));
    if (fabs(acos(fCosine)) > fTurn)
    {
        if (cross(m_vVelocity, vDirection).m_fZ < 0.0f)
        {
            fTurn = -fTurn;
        }
        m_vVelocity = Quaternion(zaxis, fTurn) * m_vVelocity;
        m_vVelocity.m_fZ = 0.0f;
        m_vVelocity.Normalize();
    }
    else
    {
        m_vVelocity = vDirection;
    }

    m_fRoll = (m_vVelocity.m_fY < 0.0f ? 180.0f : 0.0f) - atan(m_vVelocity.m_fX / m_vVelocity.m_fY) * RAD_TO_DEG;
    m_pModel->SetOrientation(YawPitchRoll(m_fRoll, 0.0f, 0.0f));

    Vector vCourse = m_vVelocity;
    vCourse.m_fY += g_pMiniGame->m_fScrollSpeed / m_fSpeed;
    m_pModel->SetPosition(m_pModel->GetPosition() + vCourse * m_fSpeed * fDeltaTime);
}

BOOL CMGGroundEnemy::Spawn(int nType, Vector& vPosition, float fFrequency)
{
    if (CMGEnemy::Spawn(nType, vPosition, 0.0f, fFrequency, 0))
    {
        m_bGroundUnit = true;
        return 1;
    }
    return 0;
}

// PC 0x0068B050
void CMGGroundEnemy::Update(float fDeltaTime)
{
    CMGEnemy::Update(fDeltaTime);
    if (IsAlive() && m_pParams->m_nOrientation != MGENEMY_ORIENTATION_NONE)
    {
        CMGPlayerShip* pPlayerShip = g_pMiniGame->m_pPlayerShips;
        Vector vDirection = pPlayerShip->GetPosition() - m_pModel->GetPosition();
        vDirection.m_fZ = 0.0f;
        vDirection.Normalize();

        float fYaw = GetAzimuth(vDirection) - 90.0f;
        float fTurn = fDeltaTime * MGENEMY_TURN_RATE;
        float fRight;
        float fLeft;
        if (m_fYaw < fYaw)
        {
            fRight = m_fYaw + 360.0f - fYaw;
            fLeft = fYaw - m_fYaw;
        }
        else
        {
            fRight = m_fYaw - fYaw;
            fLeft = 360.0f - m_fYaw + fYaw;
        }

        if (fRight < fLeft)
        {
            if (fRight < fTurn)
            {
                m_fYaw = fYaw;
            }
            else
            {
                m_fYaw -= fTurn;
                if (m_fYaw < 0.0f)
                {
                    m_fYaw += 360.0f;
                }
            }
        }
        else
        {
            if (fLeft < fTurn)
            {
                m_fYaw = fYaw;
            }
            else
            {
                m_fYaw += fTurn;
                if (m_fYaw > 360.0f)
                {
                    m_fYaw -= 360.0f;
                }
            }
        }
        m_pModel->SetOrientation(YawPitchRoll(m_fYaw, 0.0f, 0.0f));
    }
}

// PC 0x0068C920
CMGTurret::CMGTurret()
{
    m_fTargetYaw = 0.0f;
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

// PC 0x0068B290
void CMGTurret::Update(float fDeltaTime)
{
    CMGGroundEnemy::Update(fDeltaTime);
}

// PC 0x0068C980
CMGWaypointEnemy::CMGWaypointEnemy()
{
    m_pfTimes = NULL;
    m_pvWaypoints = NULL;
    ClearData();
}

// PC 0x0068C9F0
CMGWaypointEnemy::~CMGWaypointEnemy()
{
    ClearData();
}

// PC 0x0068B2A0
void CMGWaypointEnemy::ClearData()
{
    m_fTime = 0.0f;
    m_fEndTime = 0.0f;
    m_fScroll = 0.0f;
    m_fPrimaryTimer = 0.0f;
    m_fSecondaryTimer = 0.0f;
    m_nCurveType = -1;
    m_nNumWaypoints = 0;
    delete[] m_pfTimes;
    delete[] m_pvWaypoints;
    m_pfTimes = NULL;
    m_pvWaypoints = NULL;
    m_fRoll = 0.0f;
    m_fTargetRoll = 0.0f;
    m_fYaw = 0.0f;
}

// PC 0x0068DA80
int CMGWaypointEnemy::Spawn(int nType, int nNumWaypoints, int* pnWaypoints, int nCurveType, float fSpeed, float fUnused, unsigned int nPowerUp)
{
    ClearData();
    m_fSpeed = fSpeed;
    m_nCurveType = nCurveType;
    SetNumWaypoints(nNumWaypoints);
    for (int nWaypoint = 0; nWaypoint < nNumWaypoints; nWaypoint++)
    {
        SetWaypoint(nWaypoint, pnWaypoints[nWaypoint]);
    }
    DoneWaypoints();

    Vector vPosition = Vector(CMGTimeLine::GeneratePosition(pnWaypoints[0], 0.0f));
    return CMGEnemy::Spawn(nType, vPosition, fSpeed, 1.0f, nPowerUp);
}

// PC 0x0068B310
void CMGWaypointEnemy::SetNumWaypoints(int nNumWaypoints)
{
    m_nNumWaypoints = nNumWaypoints + 2;
    m_pfTimes = new float[m_nNumWaypoints];
    m_pvWaypoints = new Vector[m_nNumWaypoints];
}

// PC 0x0068B390
void CMGWaypointEnemy::SetWaypoint(int nIndex, int nPosition)
{
    if (nIndex == 1)
    {
        m_pvWaypoints[2] = CMGTimeLine::GeneratePosition(nPosition, 0.0f);
        Vector vDelta = m_pvWaypoints[2] - m_pvWaypoints[1];
        m_pvWaypoints[0] = m_pvWaypoints[1] - vDelta;
    }
    if (nIndex == m_nNumWaypoints - 3)
    {
        m_pvWaypoints[nIndex + 1] = CMGTimeLine::GeneratePosition(nPosition, 0.0f);
        Vector vDelta = m_pvWaypoints[nIndex + 1] - m_pvWaypoints[nIndex];
        m_pvWaypoints[nIndex + 2] = m_pvWaypoints[nIndex + 1] + vDelta;
    }
    else
    {
        m_pvWaypoints[nIndex + 1] = CMGTimeLine::GeneratePosition(nPosition, 0.0f);
    }
}

// PC 0x0068CA40
void CMGWaypointEnemy::DoneWaypoints()
{
    m_pfTimes[0] = 0.0f;
    m_pfTimes[1] = 0.0f;

    Vector vLast(m_pvWaypoints[1].m_fX, m_pvWaypoints[1].m_fY, 0.0f);
    for (int nWaypoint = 2; nWaypoint < m_nNumWaypoints - 1; nWaypoint++)
    {
        float fLength = 0.0f;
        for (int nStep = 0; nStep <= MGWAYPOINT_CURVE_STEPS; nStep++)
        {
            float fX = 0.0f;
            float fY = 0.0f;
            float fTime = nStep * (1.0f / MGWAYPOINT_CURVE_STEPS);
            for (int nPoint = -2; nPoint <= 1; nPoint++)
            {
                fX += m_pvWaypoints[nWaypoint + nPoint].m_fX * Basis(nPoint, fTime);
                fY += m_pvWaypoints[nWaypoint + nPoint].m_fY * Basis(nPoint, fTime);
            }
            fLength += magnitude(vLast - Vector(fX, fY, 0.0f));
            vLast = Vector(fX, fY, 0.0f);
        }
        m_pfTimes[nWaypoint] = m_pfTimes[nWaypoint - 1] + fLength / m_fSpeed;
    }
    m_pfTimes[m_nNumWaypoints - 1] = m_pfTimes[m_nNumWaypoints - 2];
    m_fEndTime = m_pfTimes[m_nNumWaypoints - 1];
}

// PC 0x0068DB30
void CMGWaypointEnemy::Update(float fDeltaTime)
{
    CMGEnemy::Update(fDeltaTime);
    if (!IsAlive())
    {
        return;
    }

    m_fTime += fDeltaTime;
    m_fScroll += g_pMiniGame->m_fScrollSpeed * fDeltaTime;
    if (GetSegment(m_fTime) == m_nNumWaypoints - 2)
    {
        Vector vCourse = m_vVelocity;
        vCourse.m_fY += g_pMiniGame->m_fScrollSpeed / m_fSpeed;
        if (vCourse.m_fY == 0.0f)
        {
            vCourse.m_fY = -0.00001f;
        }
        m_pModel->SetPosition(m_pModel->GetPosition() + vCourse * m_fSpeed * fDeltaTime);
    }
    else
    {
        Vector vLast = m_pModel->GetPosition();
        vLast.m_fY += g_pMiniGame->m_fScrollSpeed * fDeltaTime;
        m_pModel->SetPosition(GetCurvePoint(m_fTime));
        Vector vPosition = m_pModel->GetPosition();
        m_vVelocity = vPosition - vLast;
        m_vVelocity = normalize(m_vVelocity);

        float fYaw = (m_vVelocity.m_fY < 0.0f ? 180.0f : 0.0f) - atan(m_vVelocity.m_fX / m_vVelocity.m_fY) * RAD_TO_DEG;
        if (m_pParams->m_nOrientation != MGENEMY_ORIENTATION_NONE)
        {
            m_fTargetRoll = (fYaw - m_fYaw) * -10.0f;
            if (m_fRoll < m_fTargetRoll - 2.0)
            {
                m_fRoll += fDeltaTime * MGENEMY_TURN_RATE;
            }
            else if (m_fRoll > m_fTargetRoll + 2.0)
            {
                m_fRoll -= fDeltaTime * MGENEMY_TURN_RATE;
            }
            else
            {
                m_fRoll = m_fTargetRoll;
            }
        }
        else
        {
            m_fRoll = 0.0f;
        }
        m_pModel->SetOrientation(YawPitchRoll(fYaw, 0.0f, m_fRoll));
        m_fYaw = fYaw;
    }
}

// PC 0x0068CBF0
Vector CMGWaypointEnemy::GetCurvePoint(float fTime)
{
    Vector vPoint;
    int nWaypoint = GetSegment(fTime) + 1;
    float fSegmentTime = (fTime - m_pfTimes[nWaypoint - 1]) / (m_pfTimes[nWaypoint] - m_pfTimes[nWaypoint - 1]);
    for (int nPoint = -2; nPoint <= 1; nPoint++)
    {
        vPoint.m_fX += m_pvWaypoints[nWaypoint + nPoint].m_fX * Basis(nPoint, fSegmentTime);
        vPoint.m_fY += m_pvWaypoints[nWaypoint + nPoint].m_fY * Basis(nPoint, fSegmentTime);
    }
    vPoint.m_fY += m_fScroll;
    vPoint.m_fZ = g_pMiniGame->m_fPlaneHeight;
    return vPoint;
}

// PC 0x0068B500
int CMGWaypointEnemy::GetSegment(float fTime)
{
    int nSegment = 0;
    for (int nWaypoint = 0; nWaypoint < m_nNumWaypoints; nWaypoint++)
    {
        if (fTime > m_pfTimes[nWaypoint])
        {
            nSegment = nWaypoint;
        }
    }
    if (nSegment == m_nNumWaypoints - 1)
    {
        nSegment--;
    }
    return nSegment;
}

// PC 0x0068B5B0
float CMGWaypointEnemy::Basis(int nIndex, float fTime)
{
    if (m_nCurveType == MGWAYPOINT_CURVE_CATMULLROM)
    {
        switch (nIndex)
        {
        case -2:
            return ((2.0f - fTime) * fTime - 1.0f) * fTime * 0.5f;
        case -1:
            return ((3.0f * fTime - 5.0f) * fTime * fTime + 2.0f) * 0.5f;
        case 0:
            return ((4.0f - 3.0f * fTime) * fTime + 1.0f) * fTime * 0.5f;
        case 1:
            return (fTime - 1.0f) * fTime * fTime * 0.5f;
        }
    }
    else if (m_nCurveType == MGWAYPOINT_CURVE_BSPLINE)
    {
        switch (nIndex)
        {
        case -2:
            return (((3.0f - fTime) * fTime - 3.0f) * fTime + 1.0f) * (1.0f / 6.0f);
        case -1:
            return ((3.0f * fTime - 6.0f) * fTime * fTime + 4.0f) * (1.0f / 6.0f);
        case 0:
            return (((3.0f - 3.0f * fTime) * fTime + 3.0f) * fTime + 1.0f) * (1.0f / 6.0f);
        case 1:
            return fTime * fTime * fTime * (1.0f / 6.0f);
        }
    }
    return 0.0f;
}

// PC 0x0068B740
CMGEndBoss::CMGEndBoss()
{
    m_fStageTime = 0.0f;
    m_nStage = MGENDBOSS_STAGE_APPROACH;
    m_fClosestDistance = 1000000000.0f;
}

// PC 0x0068B780
int CMGEndBoss::Spawn(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, float fFrequency, unsigned int nPowerUp)
{
    if (CMGEnemy::Spawn(nType, vPosition, fSpeed, fFrequency, nPowerUp))
    {
        m_vVelocity = normalize(vTarget - vPosition);
        m_vTarget = vTarget;
        m_nStage = MGENDBOSS_STAGE_APPROACH;
        m_fClosestDistance = FLT_MAX;
        m_pModel->SetPosition(vPosition - m_vVelocity * m_fRadius);
        return 1;
    }
    return 0;
}

// PC 0x0068B8A0
void CMGEndBoss::Update(float fDeltaTime)
{
    if (m_nStage == MGENDBOSS_STAGE_APPROACH)
    {
        float fYaw = m_pParams->m_nOrientation == MGENEMY_ORIENTATION_REVERSED ? 180.0f : 0.0f;

        Vector vCourse = m_vVelocity;
        vCourse.m_fY += g_pMiniGame->m_fScrollSpeed / m_fSpeed;
        m_pModel->SetPosition(m_pModel->GetPosition() + vCourse * m_fSpeed * fDeltaTime);
        if (m_pParams->m_nOrientation == MGENEMY_ORIENTATION_COURSE)
        {
            fYaw += (m_vVelocity.m_fY < 0.0f ? 180.0f : 0.0f) - atan(m_vVelocity.m_fX / m_vVelocity.m_fY) * RAD_TO_DEG + 180.0f;
        }
        m_pModel->SetOrientation(YawPitchRoll(fYaw, 0.0f, 0.0f));

        m_vTarget.m_fY += g_pMiniGame->m_fScrollSpeed * fDeltaTime;
        float fDistance = magnitude(m_vTarget - m_pModel->GetPosition());
        if (fDistance > m_fClosestDistance)
        {
            m_nStage = MGENDBOSS_STAGE_HOLD;
        }
        else
        {
            m_fClosestDistance = fDistance;
        }
    }
    else if (m_nStage == MGENDBOSS_STAGE_HOLD)
    {
        m_pModel->SetPosition(m_pModel->GetPosition() + Vector(0.0f, 1.0f, 0.0f) * g_pMiniGame->m_fScrollSpeed * fDeltaTime);
    }

    CMGEnemy::Update(fDeltaTime);
}

// PC 0x0068CCC0
bool CMGEndBoss::TakeDamage(int nDamage)
{
    bool bDestroyed = CMGEnemy::TakeDamage(nDamage);
    if (bDestroyed)
    {
        g_pMiniGame->EndCombatMusic();
        if (g_pMiniGame->m_fScrollSpeed == 0.0f)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_TRANSITION, 0);
            CGuiAreaTransition* pPanel = (CGuiAreaTransition*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION);
            CGuiExtent cExtent = pPanel->m_cExtent;
            CExoLocString lsText;
            lsText.m_dwStringRef = TLK_STRREF_MG_VICTORY;
            lsText.m_sString = "";
            pPanel->SetAreaTransitionText(lsText);
            pPanel->SetDeleteTimer(5.0f);
            pPanel->SetAlpha(0.5f);

            int nBorder = pPanel->m_lblAreaTrans.m_cBorder.m_cParams.GetBorderDim() + MGENDBOSS_TEXT_BORDER;
            cExtent.m_nHeight = pPanel->m_lblAreaTrans.m_cText.GetIdealHeight(-1) + 2 * nBorder;
            pPanel->SetExtent(cExtent);
            CGuiExtent cLabelExtent(nBorder, nBorder, cExtent.m_nWidth - nBorder, cExtent.m_nHeight - nBorder);
            pPanel->m_lblAreaTrans.SetExtent(cLabelExtent);

            STR_RES strRes;
            g_pAppBase->GetTlkTable()->Fetch(TLK_STRREF_MG_VICTORY, strRes, 0, FALSE, FALSE);
            g_pMiniGame->PlayVO(CExoString(strRes.m_nSound));
            g_pExoSound->Play2DOneShotCue("mg_success", SOUND_CUE_DEFAULT_FLAGS);
            g_pMiniGame->m_cObjManager.DamageAll(MG_DESTROY_DAMAGE, true);
            g_pMiniGame->m_cTimeLine.Reset();
            g_pMiniGame->SetFreezeDuration(0.0f);
        }
    }
    return bDestroyed;
}

// PC 0x0068BB80
CMGProjectile* CMGEnemy::FireWeaponAt(int nWeapon, CMGObject* pTarget)
{
    CMGProjectile* pProjectile = Fire(nWeapon, MG_WEAPON_PRIMARY, 0);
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
    m_fTargetBallSpeed = 50.0f;
    m_fBallSpacing = 360.0f / MG_SPIRITBOSS_BALLS;
}

// PC 0x0068BC00
int CMGSpiritBoss::Spawn(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, float fFrequency, unsigned int nPowerUp)
{
    m_fSpawnTime = 0.0f;
    m_fPrepareTime = 0.0f;
    m_bPreparing = false;
    m_nNumBalls = MG_SPIRITBOSS_BALLS;
    m_pParams = &g_pMiniGame->m_cObjManager.m_pEnemyParams[nType];
    int nResult;
    if (CMGObject::Spawn("MG_095_SpiritS", vPosition, fSpeed, 5000, 1000, 0, MG_ELEMENT_NONE))
    {
        m_vVelocity = normalize(vTarget - vPosition);
        m_vTarget = vTarget;
        m_nStage = MGENDBOSS_STAGE_APPROACH;
        m_fClosestDistance = FLT_MAX;
        m_pModel->SetPosition(vPosition - m_vVelocity * m_fRadius);
        m_fFrequency = fFrequency;
        m_bGroundUnit = false;
        m_pTarget = NULL;
        m_nPowerUp = nPowerUp;
        m_bFired = false;
        m_bFinished = false;
        m_fBallSpeed = 50.0f;
        m_pModel->SetObjectScale(1.0f, true);
        nResult = 1;
    }
    else
    {
        nResult = 0;
    }
    return nResult;
}

// PC 0x0068CFD0
void CMGSpiritBoss::Update(float fDeltaTime)
{
    CMGEndBoss::Update(fDeltaTime);

    if (m_fBallSpeed < m_fTargetBallSpeed)
    {
        m_fBallSpeed += fDeltaTime * 100.0f;
    }
    else if (m_fBallSpeed > m_fTargetBallSpeed)
    {
        m_fBallSpeed -= (m_fBallSpeed - m_fTargetBallSpeed) * fDeltaTime;
    }
    m_fBallAngle += m_fBallSpeed * fDeltaTime;

    for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
    {
        Vector vOffset;
        vOffset.m_fY = -m_apBalls[nBall]->m_fDistance;
        vOffset.m_fZ = 0.0f;
        Quaternion qAngle(Vector(0.0f, 0.0f, 1.0f), (nBall * m_fBallSpacing + m_fBallAngle) * DEG_TO_RAD);
        m_apBalls[nBall]->SetPosition(GetPosition() + qAngle * vOffset);
    }

    if (m_bPreparing)
    {
        m_fPrepareTime += fDeltaTime;
        if (m_fPrepareTime > 5.0f && !m_bFired)
        {
            m_bFired = true;
            for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
            {
                m_apBalls[nBall]->m_bSpinning = false;
                CMGSpiritBossBall* pBall = m_apBalls[nBall];
                if (pBall->m_fDistance == MGSPIRITBOSS_BALL_DISTANCE && pBall->IsAlive())
                {
                    Quaternion qAngle(Vector(0.0f, 0.0f, 1.0f), (nBall * m_fBallSpacing + m_fBallAngle + 180.0f) * DEG_TO_RAD);
                    CMGProjectile* pProjectile = FireWeaponAt(MGSPIRITBOSS_BALL_WEAPON, m_apBalls[nBall]);
                    if (pProjectile != NULL)
                    {
                        pProjectile->m_pModel->SetOrientation(qAngle);
                    }
                }
            }
        }
        if (m_fPrepareTime > 5.8f && !m_bFinished)
        {
            m_bFinished = true;
            for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
            {
                CMGSpiritBossBall* pBall = m_apBalls[nBall];
                if (pBall->m_fDistance == MGSPIRITBOSS_BALL_DISTANCE && pBall->IsAlive())
                {
                    pBall->m_pModel->PlayAnimation("preend", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
                    m_apBalls[nBall]->FirePrimary();
                }
            }
        }
        if (m_fPrepareTime > 8.0f)
        {
            for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
            {
                m_apBalls[nBall]->m_bSpinning = true;
            }
            m_fTargetBallSpeed = m_fSavedBallSpeed;
            m_bPreparing = false;
            m_bFired = false;
            m_bFinished = false;
        }
    }
    else
    {
        m_fTargetBallSpeed = 610.0f - m_nNumBalls * 112.0f;
        m_fSpawnTime += fDeltaTime;
        if (m_fSpawnTime > 2.0f)
        {
            m_fSpawnTime = 0.0f;
            for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
            {
                if (!m_apBalls[nBall]->IsAlive())
                {
                    m_apBalls[nBall]->Activate();
                    m_nNumBalls++;
                    m_fTargetBallSpeed -= 80.0f;
                    g_pExoSound->Play2DOneShotCue("mg_spiritspawn", SOUND_CUE_DEFAULT_FLAGS);
                    break;
                }
            }
        }
    }
}

BOOL CMGSpiritBossBall::CanFire()
{
    return m_fDistance == MGSPIRITBOSS_BALL_DISTANCE && IsAlive();
}

// PC 0x0068D610
bool CMGSpiritBoss::TakeDamage(int nDamage)
{
    bool bKilled = false;
    bool bBallActive = false;
    for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
    {
        CMGSpiritBossBall* pBall = m_apBalls[nBall];
        if (pBall->m_nState == MGOBJECT_STATE_SPAWNING || pBall->m_nState == MGOBJECT_STATE_ACTIVE || pBall->m_nState == MGOBJECT_STATE_INVULNERABLE)
        {
            bBallActive = true;
            break;
        }
    }
    if (!bBallActive)
    {
        bKilled = CMGEndBoss::TakeDamage(nDamage);
        if (bKilled)
        {
            for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
            {
                m_apBalls[nBall]->TakeDamage(MG_DESTROY_DAMAGE);
            }
        }
    }
    return bKilled;
}

void CMGSpiritBoss::ChildDied()
{
    m_nNumBalls--;
    m_fSpawnTime = 0.0f;
}

// PC 0x0068BDB0
void CMGSpiritBoss::FirePrimary()
{
    m_bPreparing = true;
    m_fPrepareTime = 0.0f;
    m_fSavedBallSpeed = m_fTargetBallSpeed;
    m_fTargetBallSpeed = 0.0f;
    for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
    {
        m_apBalls[nBall]->m_pModel->PlayAnimation("pre", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
    }
}

// PC 0x0068BE10
CMGSpiritBossBall::CMGSpiritBossBall()
{
    m_bOwnsModel = false;
}

// PC 0x0068BE30
int CMGSpiritBossBall::Spawn(char* sModel, Vector& vPosition, float fSpeed, int nMaxDamage, int nHitDamage, int nTeam)
{
    m_pParams = &g_pMiniGame->m_cObjManager.m_pEnemyParams[MGSPIRITBOSS_BALL_ENEMY];
    if (CMGObject::Spawn(sModel, vPosition, fSpeed, nMaxDamage, nHitDamage, nTeam, MG_ELEMENT_NONE))
    {
        m_bGroundUnit = false;
        m_fFrequency = 1.0f;
        m_pTarget = NULL;
        m_nPowerUp = 0;
        m_fAngle = 0.0f;
        m_fSpin = (float)(rand() % 270) + 90.0f;
        m_pModel->SetObjectScale(1.0f, true);
        return 1;
    }
    return 0;
}

// PC 0x0068BEE0
void CMGSpiritBossBall::Activate()
{
    m_pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
    m_fDistance = 0.0f;
    CMGObject::Activate();
    m_nDamage = 0;
}

// PC 0x0068BF20
void CMGSpiritBossBall::Update(float fDeltaTime)
{
    m_fDistance += fDeltaTime * 10.0f;
    if (m_fDistance > MGSPIRITBOSS_BALL_DISTANCE)
    {
        m_fDistance = MGSPIRITBOSS_BALL_DISTANCE;
    }
    if (m_bSpinning)
    {
        m_fAngle += m_fSpin * fDeltaTime;
        if (m_fAngle >= 360.0f)
        {
            m_fAngle -= 360.0f;
        }
        Quaternion qAngle(Vector(0.0f, 0.0f, 1.0f), m_fAngle * DEG_TO_RAD);
        m_pModel->SetOrientation(qAngle);
    }
    CMGEnemy::Update(fDeltaTime);
}

// PC 0x0068C030
bool CMGSpiritBossBall::TakeDamage(int nDamage)
{
    bool bKilled = CMGEnemy::TakeDamage(nDamage);
    if (bKilled)
    {
        CMGSpiritBoss* pBoss = m_pBoss;
        pBoss->m_nNumBalls--;
        pBoss->m_fSpawnTime = 0.0f;
    }
    return bKilled;
}

// PC 0x0068D670
void CMGSpiritBossBall::FirePrimary()
{
    for (int nHook = 0; nHook < m_lstPrimWeapHooks.GetSize(); nHook++)
    {
        CMGProjectile* pProjectile = Fire(m_pParams->m_nPrimaryWeapon, MG_WEAPON_PRIMARY, nHook);
        if (pProjectile != NULL)
        {
            Quaternion qHook;
            Vector vHook;
            m_lstPrimWeapHooks[nHook]->GetWorld(vHook, qHook);
            Vector vDirection;
            vDirection = qHook.ydir();
            vDirection.m_fZ = 0.0f;
            if (pProjectile->m_fSpeed != 0.0f)
            {
                vDirection.m_fY += g_pMiniGame->m_fScrollSpeed / pProjectile->m_fSpeed;
            }

            CAurObject* pModel = pProjectile->m_pModel;
            pProjectile->m_vVelocity = vDirection;
            float fYaw = atan2(vDirection.m_fX, vDirection.m_fY);
            pModel->SetOrientation(YawPitchRoll(-RAD_TO_DEG * fYaw, asin(vDirection.m_fZ) * RAD_TO_DEG, 0.0f));
            pProjectile->SetOwner(this, (Part*)m_lstPrimWeapHooks[nHook]);
            pProjectile->m_nTeam = 0;
            pProjectile->m_fRadius = 113.0f;
        }
    }
}

// PC 0x0068D840
void CMGSpiritBossBall::FireSecondary()
{
    for (int nHook = 0; nHook < m_lstSecWeapHooks.m_nCount; nHook++)
    {
        CMGProjectile* pProjectile = Fire(m_pParams->m_nSecondaryWeapon, MG_WEAPON_SECONDARY, nHook);
        if (pProjectile != NULL)
        {
            Vector vPosition = m_pModel->GetPosition();
            Vector vDirection;
            Quaternion qHook = ((Part*)m_lstSecWeapHooks[nHook])->m_qOrientation * m_pModel->GetOrientation();
            vDirection = qHook.ydir();
            vDirection.m_fY += g_pMiniGame->m_fScrollSpeed / pProjectile->m_fSpeed;

            CAurObject* pModel = pProjectile->m_pModel;
            pProjectile->m_vVelocity = vDirection;
            if (pModel != NULL)
            {
                float fYaw = (vDirection.m_fY < 0.0f ? 180.0f : 0.0f) - atan2(vDirection.m_fX, vDirection.m_fY) * RAD_TO_DEG;
                pModel->SetOrientation(YawPitchRoll(fYaw, asin(vDirection.m_fZ) * RAD_TO_DEG, 0.0f));
            }
            pProjectile->SetOwner(this, NULL);
            pProjectile->m_nTeam = 0;
            if (!pProjectile->IsOnScreen())
            {
                pProjectile->TakeDamage(MG_DESTROY_DAMAGE);
            }
        }
    }
}

// The ball follows its boss; the image has no copy of its own (the one call is expanded)
void CMGSpiritBossBall::SetPosition(const Vector& vPosition)
{
    m_pModel->SetPosition(vPosition);
}


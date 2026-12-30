///////////////////////////////////////////////////////////////////////////////
//  mgprojectile.cpp
//
//  What the weapons of the mini-game fire.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include "exobase.h"
#include "exo2da.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/auremitter.h"
#include "../exosound/exosound.h"
#include "../Warriors/croom.h"
#include "../Warriors/croomsurfacemesh.h"
#include "mgprojectile.h"
#include "mgenemy.h"
#include "mgenemyparams.h"
#include "mgweaponparams.h"
#include "mgobjmanager.h"
#include "cmgplayership.h"
#include "cminigame.h"

#define MG_TEAM_ENEMY                   0
#define MG_TEAM_PLAYER                  1

//

#define MGGROUNDROCKET_PHASE_DROP       0
#define MGGROUNDROCKET_PHASE_RUN        1

const float CMGGroundRocket::MIN_HEIGHT = 2.0f;
const float CMGGroundRocket::MAX_HEIGHT = 40.0f;
const float MGBOMB_FORWARD_SPEED = 100.0f;
#define MGBOMB_WATER_HEIGHT             -5.0f
#define MGBARREL_RANGE                  5.5f
#define MGSHOCKWAVE_MAX_SCALE           15.0f

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

CResRef CMGBomb::m_ReticleResRef;
float CMGBomb::m_fReticleScale = 1.0f;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006866A0
CMGProjectile::CMGProjectile()
{
    m_fAcceleration = 0.0f;
    m_fDuration = 0.0f;
    m_sFireSound = NULL;
    m_pOwner = NULL;
    m_pParams = NULL;
    m_pTrail = NULL;
    m_bCompensateScrollSpeed = false;
}

//
// PC 0x00686720
int CMGProjectile::Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement)
{
    int nResult;
    if (CMGObject::Spawn(pParams->m_sModel.CStr(), vPosition, pParams->m_fSpeed, pParams->m_nHitPoints, pParams->m_nHitDamage, nTeam, eElement))
    {
        m_fDuration = pParams->m_fDuration;
        m_fAcceleration = pParams->m_fAcceleration;
        m_pParams = pParams;
        m_pModel->SetObjectScale(pParams->m_fScale, true);
        g_pExoSound->Play3DOneShotCue(m_sFireSound, vPosition, SOUND_CUE_DEFAULT_FLAGS);
        nResult = 1;
    }
    else
    {
        nResult = 0;
    }

    delete m_pTrail;
    m_pTrail = NULL;
    return nResult;
}

void CMGProjectile::Activate()
{
    CMGObject::Activate();
}

// PC 0x00686830
void CMGProjectile::Deactivate()
{
    m_sFireSound = NULL;
    CMGObject::Deactivate();
}

// PC 0x00686840
bool CMGProjectile::TakeDamage(int nDamage)
{
    Vector vPosition = m_pModel->GetPosition();
    bool bDestroyed = CMGObject::TakeDamage(nDamage);
    if (bDestroyed && m_pParams != NULL && m_pParams->m_sExplosion != "" && m_pParams->m_sExplosion != "*")
    {
        CMGObjManager* pObjManager = &g_pMiniGame->m_cObjManager;
        pObjManager->AddExplosion(m_pParams->m_sExplosion.CStr(), vPosition, NULL);
    }
    return bDestroyed;
}

// PC 0x006868D0
void CMGAirRocket::Activate()
{
    CMGObject::Activate();
    m_pModel->PlayAnimation("start", 1.0f, 0, 0.0f, -1.0f, NULL);
}

// PC 0x00686900
void CMGAirRocket::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (IsAlive())
    {
        if (m_bCompensateScrollSpeed)
        {
            m_pModel->SetPosition(m_pModel->GetPosition() + m_vVelocity * fDeltaTime * m_fSpeed +
                                  Vector(0.0f, 1.0f, 0.0f) * g_pMiniGame->m_fScrollSpeed * fDeltaTime);
        }
        else
        {
            m_pModel->SetPosition(m_pModel->GetPosition() + m_vVelocity * fDeltaTime * m_fSpeed);
        }
    }
}

// PC 0x00686AE0
void CMGHomingProjectile::Activate()
{
    CMGProjectile::Activate();
}

// PC 0x00686AF0
int CMGHomingProjectile::Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement)
{
    int nResult = CMGProjectile::Spawn(pParams, vPosition, nTeam, eElement);
    m_pTarget = NULL;
    m_fLifeTime = pParams->m_fDuration;
    m_vVelocity = Vector(0.0f, 1.0f, 0.0f);
    return nResult;
}

// PC 0x00686B60
void CMGHomingProjectile::FindTarget()
{
    float fClosest = FLT_MAX;
    if (m_nTeam == MG_TEAM_ENEMY)
    {
        for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++)
        {
            Vector vTarget = g_pMiniGame->m_pPlayerShips[nPlayer].GetPosition();
            float fDistance = (vTarget - m_pModel->GetPosition()) * (vTarget - m_pModel->GetPosition());
            if (fDistance < fClosest)
            {
                fClosest = fDistance;
                m_pTarget = &g_pMiniGame->m_pPlayerShips[nPlayer];
            }
        }
    }
    else if (m_nTeam == MG_TEAM_PLAYER)
    {
        m_pTarget = NULL;
        for (CMGEnemy* pEnemy = g_pMiniGame->m_cObjManager.GetFirstEnemy(); pEnemy != NULL;
             pEnemy = g_pMiniGame->m_cObjManager.GetNextEnemy())
        {
            if (pEnemy->IsAlive() && pEnemy->m_pParams->m_nAllegiancePoints >= 0 && pEnemy->IsOnScreen())
            {
                Vector vTarget = pEnemy->GetPosition();
                float fDistance = (vTarget - m_pModel->GetPosition()) * (vTarget - m_pModel->GetPosition());
                if (fDistance < fClosest)
                {
                    fClosest = fDistance;
                    m_pTarget = pEnemy;
                }
            }
        }
    }
}

// PC 0x00686D70
void CMGHomingProjectile::Update(float fDeltaTime)
{
    Vector vDirection;
    CMGObject::Update(fDeltaTime);
    BOOL bFrozen = g_pMiniGame->m_bFrozen;
    if (bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (IsAlive())
    {
        if (m_pTarget == NULL)
        {
            FindTarget();
        }
        else if (m_pTarget->m_nState == MGOBJECT_STATE_INACTIVE)
        {
            FindTarget();
        }

        if (m_pTarget == NULL)
        {
            vDirection = m_vVelocity;
            vDirection.m_fZ = 0.0f;
            normalize(vDirection);
        }
        else
        {
            vDirection = m_pTarget->GetPosition() - m_pModel->GetPosition();
            vDirection = normalize(vDirection);
        }

        Quaternion qCurrent;
        Quaternion qTarget;
        qCurrent = pointto(m_vVelocity);
        qTarget = pointto(vDirection);
        float fAcceleration = m_fAcceleration;
        Quaternion qOrientation = slerp(qCurrent, qTarget, fDeltaTime * fAcceleration * 5.0f);
        m_vVelocity = qOrientation.zdir();
        qOrientation = qOrientation * YawPitchRoll(0.0f, 90.0f, 0.0f);
        m_pModel->SetOrientation(qOrientation);

        Vector vCourse = m_vVelocity;
        vCourse.m_fY += g_pMiniGame->m_fScrollSpeed / m_fSpeed;
        m_pModel->SetPosition(m_pModel->GetPosition() + vCourse * m_fSpeed * fDeltaTime);

        m_fLifeTime -= fDeltaTime;
        if (m_fLifeTime <= 0.0f)
        {
            TakeDamage(MG_DESTROY_DAMAGE);
        }
    }
}

// PC 0x006871B0
CMGGroundRocket::CMGGroundRocket()
{
    m_vStartVelocity.m_fX = 0.0f;
    m_vStartVelocity.m_fY = 0.0f;
    m_vStartVelocity.m_fZ = 0.0f;
    m_vStartPosition.m_fX = 0.0f;
    m_vStartPosition.m_fY = 0.0f;
    m_vStartPosition.m_fZ = 0.0f;
    m_fTime = 0.0f;
    m_nPhase = MGGROUNDROCKET_PHASE_DROP;
    m_fHeight = 0.0f;
}

// PC 0x006881D0
int CMGGroundRocket::Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (CMGProjectile::Spawn(pParams, vPosition, nTeam, eElement))
    {
        SetInitialVelocity(&vPosition);
        m_vStartPosition = vPosition;
        m_fTime = 0.0f;
        m_nPhase = MGGROUNDROCKET_PHASE_DROP;
        return 1;
    }
    return 0;
}

void CMGGroundRocket::SetInitialVelocity(Vector*)
{
    m_vStartVelocity.m_fX = 0.0f;
    m_vStartVelocity.m_fY = g_pMiniGame->m_fScrollSpeed;
    m_vStartVelocity.m_fZ = 0.0f;
}

// PC 0x00687260
void CMGGroundRocket::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (IsAlive())
    {
        Vector vPosition;
        m_fTime += fDeltaTime;
        switch (m_nPhase)
        {
        case MGGROUNDROCKET_PHASE_DROP:
            vPosition.m_fX = m_vStartPosition.m_fX + m_fTime * m_vStartVelocity.m_fX;
            vPosition.m_fY = m_vStartPosition.m_fY + m_fTime * m_vStartVelocity.m_fY;
            vPosition.m_fZ = m_vStartPosition.m_fZ - m_fTime * m_fAcceleration * m_fTime * 0.5f;
            m_fHeight = vPosition.m_fZ - g_pMiniGame->ComputeHeight(vPosition, false);
            if (m_fHeight < MIN_HEIGHT)
            {
                m_nPhase = MGGROUNDROCKET_PHASE_RUN;
                m_vStartVelocity = (vPosition - m_pModel->GetPosition()) / fDeltaTime;
                m_vStartPosition = vPosition;
                m_fTime = 0.0f;
                m_pModel->PlayAnimation("start", 1.0f, 0, 0.0f, -1.0f, NULL);
            }
            break;

        case MGGROUNDROCKET_PHASE_RUN:
            vPosition.m_fX = m_vStartPosition.m_fX;
            vPosition.m_fY = m_vStartPosition.m_fY + m_fTime * m_fDuration * m_fTime * 0.5f;
            vPosition.m_fZ = g_pMiniGame->ComputeHeight(vPosition, false) + m_fHeight;
            if (vPosition.m_fZ > MAX_HEIGHT)
            {
                TakeDamage(MG_DESTROY_DAMAGE);
            }
            break;
        }
        m_pModel->SetPosition(vPosition);
    }
}

// PC 0x006874C0
CMGBomb::CMGBomb()
{
    m_vStartVelocity.m_fX = 0.0f;
    m_vStartVelocity.m_fY = 0.0f;
    m_vStartVelocity.m_fZ = 0.0f;
    m_vStartPosition.m_fX = 0.0f;
    m_vStartPosition.m_fY = 0.0f;
    m_vStartPosition.m_fZ = 0.0f;
    m_fTime = 0.0f;
    m_fHeight = 0.0f;
    m_pReticle = NULL;
}

// PC 0x00687590
int CMGBomb::Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement)
{
    m_fDropSpeed = pParams->m_fDuration;
    m_fLead = pParams->m_fAcceleration;
    if (CMGProjectile::Spawn(pParams, vPosition, nTeam, eElement))
    {
        m_vStartVelocity.m_fX = 0.0f;
        m_vStartVelocity.m_fY = MGBOMB_FORWARD_SPEED;
        m_vStartVelocity.m_fZ = 0.0f;
        m_vStartPosition = vPosition;
        m_vCameraPosition = g_pMiniGame->m_pCamera->GetPosition();
        m_fTime = 0.0f;
        return 1;
    }
    return 0;
}

// PC 0x00688250
void CMGBomb::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (m_fTime == 0.0f)
    {
        ComputeHitPoint();
        if (m_ReticleResRef != "" && m_pOwner != NULL && m_pOwner->IsPlayerShip())
        {
            m_pReticle = NewCAurObject(m_ReticleResRef.GetResRefStr(), "", NULL, NULL, NULL);
            if (m_pReticle != NULL)
            {
                m_pReticle->SetObjectScale(m_fReticleScale, true);
                m_pReticle->SetPosition(((CMGPlayerShip*)m_pOwner)->GetReticlePosition());
                m_pReticle->AttachToScene(g_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
            }
        }
    }

    if (IsAlive())
    {
        if (m_pReticle != NULL)
        {
            Vector vCamera = g_pMiniGame->m_pCamera->GetPosition();
            Vector vDirection = m_vHitPoint - vCamera;
            fastnormalize(vDirection);
            Vector vReticle = vCamera + vDirection * (g_pMiniGame->m_fPlaneHeight - vCamera.m_fZ) / vDirection.m_fZ;
            m_pReticle->SetPosition(vReticle);
        }

        m_fTime += fDeltaTime;
        Vector vDirection = m_vHitPoint - m_vStartPosition;
        vDirection.Normalize();
        Vector vPosition = vDirection * m_fTime * m_fDropSpeed * (1.0f / (m_fTime + 1.0f) + 1.0f) + m_vStartPosition;
        m_pModel->SetPosition(vPosition);
        m_fHeight = vPosition.m_fZ - g_pMiniGame->ComputeHeight(vPosition, false);
        if (m_fHeight < 1.0f)
        {
            TakeDamage(MG_DESTROY_DAMAGE);
        }
    }
}

// PC 0x00687650
void CMGBomb::Deactivate()
{
    CMGProjectile::Deactivate();
    if (m_pReticle != NULL)
    {
        m_pReticle->AttachToScene(NULL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
        delete m_pReticle;
        m_pReticle = NULL;
    }
}

// Dead code: not in the PC executable
Vector CMGBomb::GetInitialVelocity()
{
    return Vector(0.0f, MGBOMB_FORWARD_SPEED, 0.0f);
}

// Dead code: not in the PC executable
Vector CMGBomb::ComputeTrajectory(Vector& vPosition, Vector& vVelocity, float fTime)
{
    Vector vResult;
    vResult.m_fX = vPosition.m_fX + vVelocity.m_fX * fTime;
    vResult.m_fY = vPosition.m_fY + vVelocity.m_fY * fTime;
    vResult.m_fZ = vPosition.m_fZ;
    return vResult;
}

// PC 0x006876A0
void CMGBomb::ComputeHitPoint()
{
    CRoomSurfaceMeshHitInfo cHitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    Vector vStart = m_pOwner->GetPosition();
    vStart.m_fY += m_fLead;
    Vector vDirection = vStart - m_vCameraPosition;
    vDirection.Normalize();
    Vector vEnd = vStart + vDirection * ((MGBOMB_WATER_HEIGHT - vStart.m_fZ) / vDirection.m_fZ);
    float fClosest = FLT_MAX;

    CRoom* pRooms = g_pMiniGame->m_pRooms;
    for (int nRoom = 0; nRoom < g_pMiniGame->m_nNumRooms; nRoom++)
    {
        if (pRooms[nRoom].GetAuroraRoom() == pRooms[nRoom].m_pWalkMeshRoom)
        {
            continue;
        }
        CRoomSurfaceMesh* pWalkMesh = pRooms[nRoom].GetWalkMesh();
        if (pWalkMesh)
        {
            Vector vMaximum;
            Vector vMinimum;
            pRooms[nRoom].GetWalkMesh()->GetMeshBoundingBox(vMinimum, vMaximum);
            if (BoxIntersect(vStart, vEnd, vMinimum, vMaximum))
            {
                cHitInfo.ClearAll(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
                cHitInfo.m_nMaterialMask = 0;
                pRooms[nRoom].GetWalkMesh()->GetMeshBoundingBoxLocal(vMinimum, vMaximum);
                if (pRooms[nRoom].CheckAABBAll(vStart, vEnd, cHitInfo))
                {
                    float fDistance = fastmag(cHitInfo.m_vHitPosition - m_vStartPosition);
                    if (fDistance < fClosest)
                    {
                        fClosest = fDistance;
                        m_vHitPoint = cHitInfo.m_vHitPosition;
                    }
                }
            }
        }
    }

    if (fClosest == FLT_MAX)
    {
        m_vHitPoint.m_fX = 0.0f;
        m_vHitPoint.m_fY = 0.0f;
        m_vHitPoint.m_fZ = 0.0f;
        EXOWARNING(FALSE, "CMGBomb::ComputeHitPoint(): No intersection with walkmesh");
    }
    m_vHitPoint.m_fZ += 0.5f;
}

// PC 0x00687940
void CMGFlak::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (IsAlive())
    {
        Vector vPosition = m_pModel->GetPosition() + m_vVelocity * fDeltaTime * m_fSpeed;
        m_pModel->SetPosition(vPosition);
        if (vPosition.m_fZ > g_pMiniGame->m_fPlaneHeight + 5.0f)
        {
            TakeDamage(MG_DESTROY_DAMAGE);
        }
    }
}

// PC 0x00687A60
void CMGMine::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (IsAlive())
    {
        Vector vPosition = m_pModel->GetPosition();
        vPosition.m_fY += fDeltaTime * g_pMiniGame->m_fScrollSpeed * 0.5f;
        m_pModel->SetPosition(vPosition);
    }
}

// PC 0x00687B10
bool CMGMine::TakeDamage(int nDamage)
{
    return CMGProjectile::TakeDamage(nDamage);
}

// PC 0x006885C0
int CMGBarrel::Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement)
{
    m_fTime = 0.0f;
    m_vStartPosition = vPosition;
    int nResult = CMGProjectile::Spawn(pParams, vPosition, nTeam, eElement);
    m_fRange = MGBARREL_RANGE;
    m_fLifeTime = pParams->m_fDuration;
    SelectGoalDir();
    return nResult;
}

// PC 0x00688630
void CMGBarrel::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (IsAlive())
    {
        Vector vStart = GetPosition();
        m_fTime += fDeltaTime;
        if (m_fTime > m_fLifeTime * 0.75)
        {
            m_bFlash = !m_bFlash;
            if (m_bFlash)
            {
                m_pModel->SetLocalMaterial("om_MGFlash");
            }
            else
            {
                m_pModel->DeleteLocalMaterial();
            }

            if (m_fTime > m_fLifeTime)
            {
                Vector vPosition = GetPosition();
                m_pModel->DeleteLocalMaterial();
                g_pMiniGame->m_cObjManager.AddShockWave(vPosition, m_nTeam, m_eElement);
                TakeDamage(MG_DESTROY_DAMAGE);
                return;
            }
        }

        m_pModel->SetOrientation(YawPitchRoll(0.0f, m_fTime * 17.0f, m_fTime * 11.0f));
        if (magnitude(GetPosition() - m_vStartPosition) > m_fRange)
        {
            SelectGoalDir();
        }
        m_pModel->SetPosition(GetPosition() + m_vGoalDir * fDeltaTime * m_fSpeed);

        Vector vPosition = m_pModel->GetPosition();
        vPosition.m_fY += fDeltaTime * g_pMiniGame->m_fScrollSpeed * 0.5f;
        m_pModel->SetPosition(vPosition);
    }
}

void CMGBarrel::ToggleHilite()
{
    m_bFlash = !m_bFlash;
    if (m_bFlash)
    {
        m_pModel->SetLocalMaterial("om_MGFlash");
    }
    else
    {
        m_pModel->DeleteLocalMaterial();
    }
}

// PC 0x00687B20
void CMGBarrel::SelectGoalDir()
{
    m_vGoalDir.m_fX = rand() - 16383.0f;
    m_vGoalDir.m_fY = rand() - 16383.0f;
    m_vGoalDir.m_fZ = 0.0f;
    m_vGoalDir.Normalize();
}

// PC 0x00687B70
CMGShockWave::CMGShockWave()
{
    m_fTime = 0.0f;
    m_fScale = 1.0f;
}

// PC 0x00687BB0
int CMGShockWave::Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement)
{
    m_fTime = 0.0f;
    m_fScale = 1.0f;
    m_bHitPlayer = false;
    int nResult = CMGObject::Spawn(pParams->m_sModel.CStr(), vPosition, pParams->m_fSpeed, pParams->m_nHitPoints, pParams->m_nHitDamage, nTeam, eElement);
    if (nResult)
    {
        m_pModel->PlayAnimation("impact", 1.0f, 0, 0.0f, -1.0f, NULL);
    }
    return nResult;
}

// PC 0x00687C30
void CMGShockWave::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    if (IsAlive())
    {
        m_fTime += fDeltaTime;
        if (m_fScale < MGSHOCKWAVE_MAX_SCALE)
        {
            m_fScale += fDeltaTime * m_fSpeed;
            m_pModel->SetObjectScale(m_fScale, true);
        }
        else
        {
            TakeDamage(MG_DESTROY_DAMAGE);
        }
    }
}

// PC 0x00687CE0
void CMGTrackingProjectile::Update(float fDeltaTime)
{
    if (m_pParams->m_fDuration == 0.0f)
    {
        m_pModel->SetPosition(m_pOwner->GetPosition());
    }
    CMGObject::Update(fDeltaTime);
}

// PC 0x00687D50
void CMGTrackingProjectile::SetOwner(CMGObject* pOwner, Part* pOwnerPart)
{
    m_pOwner = pOwner;
    m_pOwnerPart = pOwnerPart;
    if (m_pParams->m_fDuration != 0.0f)
    {
        m_pModel->AttachToPart(pOwner->m_pModel, pOwnerPart, 0, 3);
    }
}

// PC 0x00687DA0
bool CMGTrackingProjectile::TakeDamage(int nDamage)
{
    bool bDestroyed = CMGProjectile::TakeDamage(nDamage);
    if (bDestroyed)
    {
        ((CMGPlayerShip*)m_pOwner)->ResetShield();
    }
    return bDestroyed;
}

// PC 0x006888F0
void CMGTrackingProjectile::FireSideCar(int nWeapon)
{
    Vector vDirection(0.0f, 1.0f, 0.0f);
    for (int nHook = 0; nHook < m_lstPrimWeapHooks.GetSize(); nHook++)
    {
        Vector vPosition = ((Part*)m_lstPrimWeapHooks[nHook])->m_vPosition + m_pOwner->GetPosition();
        CMGProjectile* pProjectile = g_pMiniGame->m_cObjManager.AddWeapon(nWeapon, vPosition, MG_TEAM_PLAYER, MG_ELEMENT_NONE);
        if (pProjectile != NULL)
        {
            pProjectile->m_vVelocity = vDirection;
            pProjectile->CompensateScrollSpeed(true);
            pProjectile->SetOwner(m_pOwner, NULL);
        }
    }
}

// PC 0x00687DD0
bool CMGWeaponStyle::Load(CResRef cResRef)
{
    C2DA* p2DA = new C2DA(cResRef, FALSE);
    if (p2DA == NULL)
    {
        return false;
    }
    if (!p2DA->Load2DArray())
    {
        return false;
    }
    m_nNumLevels = p2DA->GetNumRows();
    m_pLevels = new CMGWeaponStyleLevel[m_nNumLevels];
    if (m_pLevels == NULL)
    {
        return false;
    }

    m_cResRef = cResRef;
    for (int nRow = 0; nRow < p2DA->GetNumRows(); nRow++)
    {
        CMGWeaponStyleLevel* pLevel = &m_pLevels[nRow];
        if (p2DA->GetINTEntry(nRow, 0, &pLevel->m_nPrimaryWeapon) &&
            p2DA->GetINTEntry(nRow, 1, &pLevel->m_nSecondaryWeapon))
        {
            p2DA->GetINTEntry(nRow, 2, &pLevel->m_nChargedWeapon);
        }
    }
    delete p2DA;
    return true;
}

// PC 0x00687F30
int CMGWeaponStyle::GetWeapon(int nLevel, int nType)
{
    if (nLevel >= 0 && nLevel < m_nNumLevels)
    {
        switch (nType)
        {
        case 0:
            return m_pLevels[nLevel].m_nPrimaryWeapon;
        case 1:
            return m_pLevels[nLevel].m_nSecondaryWeapon;
        case 2:
            return m_pLevels[nLevel].m_nChargedWeapon;
        }
    }
    return -1;
}

// PC 0x00687F80
CMGDamageOverTimeAttack::CMGDamageOverTimeAttack()
{
    m_nHits = 0;
    m_fDelay = 0.0f;
    m_fHitPeriod = 0.0f;
    m_nNumHits = 0;
    m_fHitTime = 0.0f;
    m_fTime = 0.0f;
}

// PC 0x00688010
int CMGDamageOverTimeAttack::Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement)
{
    m_fDelay = pParams->m_fDuration;
    m_fHitPeriod = pParams->m_fSpeed;
    m_nNumHits = (int)pParams->m_fAcceleration;
    m_fHitTime = m_fHitPeriod;
    m_fTime = 0.0f;
    m_nHits = 0;
    return CMGProjectile::Spawn(pParams, vPosition, nTeam, eElement);
}

// PC 0x00688070
void CMGDamageOverTimeAttack::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);
    if (g_pMiniGame->m_bFrozen && m_nTeam == MG_TEAM_PLAYER)
    {
        fDeltaTime /= g_pMiniGame->m_fFreezeFactor;
    }
    m_pModel->SetPosition(m_pModel->GetPosition() + Vector(0.0f, 1.0f, 0.0f) * g_pMiniGame->m_fScrollSpeed * fDeltaTime);
    if (m_fTime < m_fDelay)
    {
        m_fTime += fDeltaTime;
    }
    else
    {
        m_fHitTime += fDeltaTime;
        if (m_fHitTime >= m_fHitPeriod)
        {
            if (m_nHits < m_nNumHits)
            {
                m_fHitTime = 0.0f;
                g_pMiniGame->m_cObjManager.DamageAll(m_pParams->m_nHitDamage, false);
                m_nHits++;
            }
            else
            {
                CMGProjectile::TakeDamage(MG_DESTROY_DAMAGE);
            }
        }
    }
}

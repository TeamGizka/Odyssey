///////////////////////////////////////////////////////////////////////////////
//  ccrowdobject.cpp
//  A crowd: people of the background that walk between goals inside an area.
//  Each is a vehicle steered by the sum of simple forces.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include "exoresman.h"

#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "ccrowdobject.h"
#include "canimbasehead.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccollisionmesh.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "cplayercreature.h"
#include "crescrowd.h"
#include "croom.h"
#include "crules.h"
#include "exo2da.h"
#include "pathfind.h"
#include "resgff.h"

// The table that says the ground of a crowd is flat
#define ISFLAT_COLUMN_FLAT              0
#define TWODA_ISFLAT_CROWD              181

#define ACTIVITY_LEVEL_DEFAULT          5
#define NUM_ACTIVITY_LEVELS             10
#define SPAWN_POINT_TRIES               20

#define CROWD_ACTIVITY_TALK             2
#define CROWD_ACTIVITY_SCRATCH          3
#define CROWD_ACTIVITY_BROWSE           4
#define CROWD_ACTIVITY_WALK             5
#define CROWD_ANIMATION_STAND           8
#define CROWD_ANIMATION_FLEE            4
#define CROWD_ANIMATION_LAST_STAND      12

// The costs of the cells nobody walks on
#define GRID_COST_NOT_WALKABLE          254
#define GRID_COST_BLOCKED               255
extern unsigned __int64 g_nCurrentUpdate;
BOOL g_CrowdVisualize = FALSE;
const unsigned char CCrowdVehicle::STATE_NONE = 1;
const unsigned char CCrowdVehicle::STATE_SEEK = 2;
const unsigned char CCrowdVehicle::STATE_WAIT = 3;
const unsigned char CCrowdVehicle::STATE_ACTION = 4;
const unsigned char CCrowdVehicle::STATE_DIE = 5;
const unsigned char CCrowdVehicle::STATE_STOP = 6;
const __int64 CCrowdObject::DEFAULT_FREQUENCY = 5;
const float CCrowdObject::DEFAULT_RADIUS = 0.5f;
float CCrowdVehicle::MASS = 10.0f;
float CCrowdVehicle::MAX_FORCE = 10.0f;
float CCrowdVehicle::MAX_SPEED = 0.06f;
float CCrowdVehicle::HEIGHT = 1.0f;
float CCrowdVehicle::RADIUS = 2.0f;
float CCrowdVehicle::MIN_SPEED_STAND = 0.005f;

CCrowdGoal::CCrowdGoal()
{
    memset(this, 0, sizeof(CCrowdGoal));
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// A field is written only when it does not hold its default.
static BOOL WriteOptionalBYTE(CResGFF* pRes, CResStruct* pStruct, unsigned char nValue, char* szLabel, unsigned char nDefault)
{
    if (nValue == nDefault)
    {
        return TRUE;
    }
    return pRes->WriteFieldBYTE(pStruct, nValue, szLabel);
}
static BOOL WriteOptionalDWORD(CResGFF* pRes, CResStruct* pStruct, unsigned long nValue, char* szLabel, unsigned long nDefault)
{
    if (nValue == nDefault)
    {
        return TRUE;
    }
    return pRes->WriteFieldDWORD(pStruct, nValue, szLabel);
}
static BOOL WriteOptionalFLOAT(CResGFF* pRes, CResStruct* pStruct, float fValue, char* szLabel, float fDefault)
{
    if (fValue == fDefault)
    {
        return TRUE;
    }
    return pRes->WriteFieldFLOAT(pStruct, fValue, szLabel);
}
static BOOL WriteOptionalVector(CResGFF* pRes, CResStruct* pStruct, const Vector& vValue, char* szLabel, const Vector& vDefault)
{
    if (equal(vValue, vDefault))
    {
        return TRUE;
    }
    return pRes->WriteFieldVector(pStruct, vValue, szLabel);
}
static int RandomInt(int nRange)
{
    return rand() % nRange;
}
// Dead code: not in the PC executable
void CCrowdGoal::Init()
{
}

// Dead code: not in the PC executable
void CCrowdGoal::Clean()
{
}

// Dead code: not in the PC executable
void CCrowdGoal::CleanVisualize()
{
}

void CCrowdGoal::SetPosition(Vector vPosition)
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    m_vPosition = vPosition;
    if (pArea)
    {
        m_vPosition.m_fZ = pArea->ComputeHeight(m_vPosition, FALSE, FALSE);
    }
}

// Dead code: not in the PC executable
void CCrowdGoal::SetRadius(float fRadius)
{
    m_fRadius = fRadius;
}

// PC 0x004D42E0
void CCrowdVehicle::SetOrientation(Vector vOrientation)
{
    m_vOrientation = normalize(vOrientation);
    m_vSide = cross(m_vOrientation, Vector(0.0f, 0.0f, 1.0f));
}

// PC 0x004D4360
BOOL CCrowdGoal::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cActionList;
    CResStruct cAction;
    BOOL bResult;

    WriteOptionalBYTE(pRes, pStruct, m_nType, "Type", 0);
    WriteOptionalVector(pRes, pStruct, m_vPosition, "Position", Vector(0.0f, 0.0f, 0.0f));
    WriteOptionalFLOAT(pRes, pStruct, m_fRadius, "Radius", 0.0f);
    WriteOptionalDWORD(pRes, pStruct, (int)m_fLoiter, "Loiter", 0);

    pRes->AddList(&cActionList, pStruct, "ActionList");
    for (int i = 0; i < CROWDGOAL_NUM_ACTIONS; i++)
    {
        pRes->AddListElement(&cAction, &cActionList, 0);
        bResult = WriteOptionalBYTE(pRes, &cAction, m_nActions[i], "Action", 0);
    }
    return bResult;
}

// PC 0x004D44A0
BOOL CCrowdGoal::LoadActionList(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cActionList;
    BOOL bSuccess = FALSE;

    memset(m_nActions, 1, sizeof(m_nActions));
    bSuccess = pRes->GetList(&cActionList, pStruct, "ActionList");
    if (!bSuccess)
    {
        return FALSE;
    }

    unsigned long nActions = pRes->GetListCount(&cActionList);
    if (nActions > CROWDGOAL_NUM_ACTIONS)
    {
        return FALSE;
    }

    CResStruct cAction;
    for (unsigned int i = 0; i < nActions; i++)
    {
        if (!pRes->GetListElement(&cAction, &cActionList, i))
        {
            return FALSE;
        }
        m_nActions[i] = pRes->ReadFieldBYTE(&cAction, "Action", bSuccess, 0);
    }
    return TRUE;
}

// PC 0x004D4560
CCrowdVehicle::CCrowdVehicle()
{
    m_vPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vVelocity = Vector(0.0f, 0.0f, 0.0f);
    m_vSteer = Vector(0.0f, 0.0f, 0.0f);
    m_vOrientation = Vector(0.0f, 0.0f, 0.0f);
    m_vSide = Vector(0.0f, 0.0f, 0.0f);
    m_pGoal = NULL;
    m_vGoalPosition = Vector(0.0f, 0.0f, 0.0f);
    m_fStateTime = 0.0f;
    m_fDistanceMoved = 0.0f;
    m_pAnimBase = NULL;
    m_pAppearance = NULL;
    m_nAnimationType = 0;
    m_nPreviousState = 0;
    m_nState = STATE_SEEK;
    m_bNearPlayer = FALSE;
    m_nActivityLevel = 0;
    m_nAnimation = -1;
}

CCrowdVehicle::~CCrowdVehicle()  // PC 0x004D6DF0
{
    Clean();
}

// Dead code: not in the PC executable
void CCrowdVehicle::Init()
{
}

// Dead code: not in the PC executable
void CCrowdVehicle::CleanVisualize()
{
}

//
void CCrowdVehicle::Clean()
{
    UnloadAppearance();
    delete m_pAppearance;
    m_pAppearance = NULL;
}
//

void CCrowdVehicle::UnloadAppearance()
{
    if (m_pAnimBase)
    {
        m_pAnimBase->UnloadModel(ANIMBASE_MODEL_HEAD);
    }
    delete m_pAnimBase;
    m_pAnimBase = NULL;
//
}

// PC 0x004D61E0
void CCrowdVehicle::LoadAppearance(const CCrowdAttribute& cAttribute)
{
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pAnimBase = new CAnimBaseHead();
    m_pAppearance = new CCreatureAppearance(m_pAnimBase);
    m_pAppearance->CreateBodyAppearance(cAttribute.m_nAppearance);
    m_pAppearance->CreateHeadAppearance(-1, TRUE);
    m_pAppearance->InitShadowSets(cAttribute.m_nAppearance);

    if (cAttribute.m_lPalette.num > 0)
    {
        int nBodyColor = RandomInt(cAttribute.m_lPalette.num);
        int nHeadColor = RandomInt(cAttribute.m_lPalette.num);
        m_pAppearance->m_pAnimBase->CAnimBase::SetDecalTint(cAttribute.m_lPalette[nBodyColor]);
        ((CAnimBaseHead*)m_pAppearance->m_pAnimBase)->SetDecalTint(cAttribute.m_lPalette[nHeadColor]);
    }
}

// PC 0x004D6E40
Vector CCrowdVehicle::Steer(Vector vCentre, float fRadius, Vector vPlayer, CCrowdVehicle* pVehicles, int nVehicles, bool bThink,
                            CResCrowdObject* pRes, CCrowdObject* pCrowd, Vector vFollower)
{
    Vector vContainment(0.0f, 0.0f, 0.0f);
    Vector vBoundary(0.0f, 0.0f, 0.0f);

    switch (m_nState)
    {
        case STATE_SEEK:
            if (bThink)
            {
                if (rand() % 10000 < 25 && m_nState != STATE_STOP)
                {
                    m_vSteer = SteerStop(0);
                }
                else
                {
                    m_vSteer += SteerSeek() * 0.3f;
                    m_vSteer += SteerSeperation(pVehicles, nVehicles) * 0.3f;
                    m_vSteer += SteerSeperationPlayer(vPlayer, vFollower) * 0.2f;
                    m_vSteer += SteerContainment(FALSE) * 0.1f;
                    m_vSteer += SteerBoundary(vCentre, fRadius * 0.75f, pCrowd, FALSE) * 0.1f;
                }
            }
            else
            {
                vContainment = SteerContainment(FALSE);
                vBoundary = SteerBoundary(vCentre, fRadius, pCrowd, FALSE);
                if (!equal(vContainment, Vector(0.0f, 0.0f, 0.0f)))
                {
                    m_vSteer += vContainment;
                }
                else if (!equal(vBoundary, Vector(0.0f, 0.0f, 0.0f)))
                {
                    m_vSteer += SteerBoundary(vCentre, fRadius, pCrowd, FALSE) * 0.2f;
                }
            }
            break;

        case STATE_WAIT:
            if (bThink)
            {
                m_vSteer = SteerSeek() * 0.6f;
                m_vSteer += SteerSeperationPlayer(vPlayer, vFollower) * 0.2f;
            }
            break;

        case STATE_STOP:
            if (bThink)
            {
                m_vSteer = SteerStop(0);
            }
            break;
    }

    if (magnitude(m_vSteer) > MAX_FORCE)
    {
        m_vSteer = normalize(m_vSteer) * MAX_FORCE;
    }

    Vector vAcceleration = GetSteer() / MASS;
    m_vVelocity += vAcceleration;

    if (m_pAppearance && magnitude(m_vVelocity) > m_pAppearance->GetDriveAnimWalk() * g_pAppBase->GetElapsed() && !m_bNearPlayer)
    {
        m_vVelocity = normalize(m_vVelocity) * m_pAppearance->GetDriveAnimWalk() * g_pAppBase->GetElapsed();
    }
    else if (m_pAppearance && m_bNearPlayer)
    {
        m_vVelocity = m_pAppearance->GetDriveAnimRun() * normalize(m_vVelocity) * g_pAppBase->GetElapsed();
    }

    CWalkHitInfo cHitInfo;
    BOOL bBlocked = TRUE;
    if (&g_pAppBase->GetCampaign()->GetActiveArea()->m_cGrid)
    {
        Vector vNext = m_vVelocity + m_vPosition;
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        unsigned long nCell = pArea->m_cGrid.GetCellAtPoint(vNext.m_fX, vNext.m_fY, FALSE);
        if (nCell != (unsigned long)-1)
        {
            pArea = g_pAppBase->GetCampaign()->GetActiveArea();
            int nCost = pArea->m_cGrid.m_pCosts[nCell];
            if (nCost != GRID_COST_NOT_WALKABLE && nCost != GRID_COST_BLOCKED)
            {
                bBlocked = FALSE;
            }
        }
    }
    if (!bBlocked)
    {
        m_vPosition += m_vVelocity;
    }
    else
    {
        m_vVelocity = SteerStop(0);
    }

    if (magnitude(m_vVelocity) > MIN_SPEED_STAND)
    {
        SetOrientation(GetVelocity());
    }
    UpdateModel(pRes, pCrowd->m_bFlat);
    return m_vSteer;
}

// PC 0x004D4650
void CCrowdVehicle::UpdateModel(CResCrowdObject* pRes, BOOL bFlat)
{
    int nAnimation = CROWD_ANIMATION_STAND;
    float fSpeed = magnitude(m_vVelocity);

    if (!m_pAnimBase)
    {
        return;
    }

    if (m_nState == STATE_WAIT)
    {
        m_nActivity = m_pGoal->m_nActions[0];
        switch (m_nActivity)
        {
            case CROWD_ACTIVITY_TALK:
                nAnimation = pRes->m_nActionTalk;
                break;
            case CROWD_ACTIVITY_SCRATCH:
                nAnimation = pRes->m_nActionScratch;
                break;
            case CROWD_ACTIVITY_BROWSE:
                nAnimation = pRes->m_nActionBrowse;
                break;
        }
    }
    else if (m_nState == STATE_STOP)
    {
        nAnimation = CROWD_ANIMATION_STAND;
    }
    else
    {
        if (m_bNearPlayer)
        {
            nAnimation = CROWD_ANIMATION_FLEE;
        }
        else
        {
            nAnimation = pRes->m_nActionWalk;
            if (nAnimation < 0)
            {
                nAnimation = 0;
            }
        }
        m_nActivity = CROWD_ACTIVITY_WALK;
    }

    if (fSpeed > MIN_SPEED_STAND)
    {
        if (m_bNearPlayer)
        {
            nAnimation = CROWD_ANIMATION_FLEE;
        }
        else
        {
            nAnimation = pRes->m_nActionWalk;
            if (nAnimation < 0)
            {
                nAnimation = 0;
            }
        }
    }

    m_pAnimBase->SetOrientation(m_vOrientation);
    m_fDistanceMoved += magnitudesqr(m_vPosition - m_pAnimBase->GetPosition());
    if (!bFlat && m_fDistanceMoved > 0.0025)
    {
        m_vPosition.m_fZ = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(m_vPosition, TRUE, FALSE);
        m_fDistanceMoved = 0.0f;
    }
    m_pAnimBase->SetPosition(m_vPosition, TRUE);

    if (m_nState == STATE_STOP &&
        m_nAnimation >= CROWD_ANIMATION_STAND && m_nAnimation <= CROWD_ANIMATION_LAST_STAND &&
        nAnimation >= CROWD_ANIMATION_STAND && nAnimation <= CROWD_ANIMATION_LAST_STAND)
    {
        return;
    }
    if (m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY) && nAnimation != m_nAnimation)
    {
        m_pAnimBase->SetAnimation(nAnimation, 1.0f, FALSE, 0.0f);
        m_nAnimation = nAnimation;
    }
}

// PC 0x004D4830
void CCrowdVehicle::SetPosition(Vector vPosition)
{
    m_vPosition.m_fX = vPosition.m_fX;
    m_vPosition.m_fY = vPosition.m_fY;
    m_vPosition.m_fZ = 0.0f;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea)
    {
        m_vPosition.m_fZ = pArea->ComputeHeight(m_vPosition, FALSE, FALSE);
    }
    if (m_pAnimBase)
    {
        m_pAnimBase->SetPosition(m_vPosition, TRUE);
        m_pAnimBase->SetOrientation(m_vOrientation);
    }
}

// PC 0x004D6340
Vector CCrowdVehicle::SteerBoundary(Vector vCentre, float fRadius, CCrowdObject* pCrowd, BOOL bReverse)
{
    Vector vSteer(0.0f, 0.0f, 0.0f);
    Vector vOffset;
    vOffset = vCentre - m_vPosition;
    magnitude(vOffset);

    Vector vNext = m_vVelocity + m_vPosition;
    if (bReverse)
    {
        vNext = -vNext;
    }
    if (!pCrowd->IsInCrowdPoly(vNext))
    {
        vSteer = vOffset * (1.0f / RADIUS);
    }
    vSteer.m_fZ = 0.0f;
    return vSteer;
}

// PC 0x004D6470
Vector CCrowdVehicle::SteerContainment(BOOL bReverse)
{
    int nCost = GRID_COST_NOT_WALKABLE;
    Vector vSteer(0.0f, 0.0f, 0.0f);
    unsigned long nCell;
    CWalkHitInfo cHitInfo;
    float fSign = -1.0f;
    if (!bReverse)
    {
        fSign = 1.0f;
    }

    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (!pArea)
    {
        return Vector(0.0f, 0.0f, 0.0f);
    }

    if (&pArea->m_cGrid)
    {
        Vector vAhead;
        vAhead = m_vPosition + RADIUS * m_vOrientation * fSign;
        nCell = pArea->m_cGrid.GetCellAtPoint(vAhead.m_fX, vAhead.m_fY, FALSE);
        if (nCell != (unsigned long)-1)
        {
            nCost = pArea->m_cGrid.m_pCosts[nCell];
        }
    }
    if (nCost == GRID_COST_NOT_WALKABLE || nCost == GRID_COST_BLOCKED)
    {
        if (&pArea->m_cGrid)
        {
            Vector vAhead;
            vAhead = m_vPosition + (m_vOrientation + m_vSide * 1.0f * fSign);
            nCell = pArea->m_cGrid.GetCellAtPoint(vAhead.m_fX, vAhead.m_fY, FALSE);
            if (nCell != (unsigned long)-1)
            {
                nCost = pArea->m_cGrid.m_pCosts[nCell];
            }
        }
        if (nCost != GRID_COST_NOT_WALKABLE && nCost != GRID_COST_BLOCKED)
        {
            vSteer += -m_vOrientation * fSign;
        }
        else
        {
            if (&pArea->m_cGrid)
            {
                Vector vAhead;
                vAhead = m_vPosition + (m_vOrientation + m_vSide * -1.0f * fSign);
                nCell = pArea->m_cGrid.GetCellAtPoint(vAhead.m_fX, vAhead.m_fY, FALSE);
                if (nCell != (unsigned long)-1)
                {
                    nCost = pArea->m_cGrid.m_pCosts[nCell];
                }
            }
            if (nCost != GRID_COST_NOT_WALKABLE && nCost != GRID_COST_BLOCKED)
            {
                vSteer += -m_vOrientation * fSign;
            }
            else
            {
                vSteer += -m_vOrientation;
            }
        }
        vSteer -= m_vVelocity * fSign;
    }
    vSteer.m_fZ = 0.0f;
    return vSteer;
}

// PC 0x004D48D0
Vector CCrowdVehicle::SteerSeperationPlayer(Vector vPlayer, Vector vFollower)
{
    Vector vSteer(0.0f, 0.0f, 0.0f);
    m_bNearPlayer = FALSE;

    Vector vOffset;
    vOffset = vPlayer - m_vPosition;
    float fDistance = magnitude(vOffset);
    if (fDistance < RADIUS)
    {
        normalize(vOffset);
        vSteer = -vOffset * (1.0f / RADIUS);
        vSteer += m_vVelocity * (RADIUS - fDistance);
        if (fDistance < RADIUS * 0.1)
        {
            m_bNearPlayer = TRUE;
        }
    }

    vOffset = vPlayer - m_vPosition;
    fDistance = magnitude(vOffset);
    if (fDistance < RADIUS)
    {
        normalize(vOffset);
        vSteer += -vOffset * (1.0f / RADIUS);
        vSteer += m_vVelocity * (RADIUS - fDistance);
        if (fDistance < RADIUS * 0.1)
        {
            m_bNearPlayer = TRUE;
        }
    }
    vSteer.m_fZ = 0.0f;
    return vSteer;
}

// PC 0x004D4B20
Vector CCrowdVehicle::SteerSeperation(CCrowdVehicle* pVehicles, int nVehicles)
{
    Vector vSteer(0.0f, 0.0f, 0.0f);
    Vector vOffset(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < nVehicles; i++)
    {
        if (!equal(pVehicles[i].GetPosition(), m_vPosition))
        {
            vOffset = pVehicles[i].GetPosition() - m_vPosition;
            float fDistance = magnitude(vOffset);
            if (fDistance < RADIUS)
            {
                vOffset = normalize(vOffset);
                vSteer += -vOffset * (1.0f / (RADIUS * RADIUS));
                vSteer += m_vVelocity * (RADIUS - fDistance);
            }
        }
    }
    vSteer.m_fZ = 0.0f;
    return vSteer;
}

// PC 0x004D4D20
Vector CCrowdVehicle::SteerStop(int nReason)
{
    if (m_nState != STATE_WAIT && m_nState != STATE_STOP)
    {
        m_nState = STATE_STOP;
        m_fStateTime = (float)(rand() % 5);
    }
    else if (m_nState == STATE_STOP && m_fStateTime <= 0.0f)
    {
        m_nState = STATE_NONE;
        m_fStateTime = 0.0f;
    }
    if (m_fStateTime > 0.0f)
    {
        m_fStateTime -= g_pAppBase->GetElapsed();
    }
    Vector vSteer;
    vSteer = Vector(0.0f, 0.0f, 0.0f);
    vSteer.m_fZ = 0.0f;
    return vSteer;
}

// PC 0x004D4DE0
Vector CCrowdVehicle::SteerSeek()
{
    Vector vSteer(0.0f, 0.0f, 0.0f);
    if (!m_pGoal)
    {
        return m_vOrientation;
    }

    Vector vOffset;
    vOffset = m_vGoalPosition - m_vPosition;
    float fDistance = magnitude(vOffset);
    if (fDistance < m_pGoal->GetRadius() && m_nState != STATE_WAIT)
    {
        m_nState = STATE_WAIT;
        m_fStateTime = 1.0f;
    }
    else if (m_nState == STATE_WAIT && m_fStateTime <= 0.0f)
    {
        m_nState = STATE_NONE;
        m_fStateTime = 0.0f;
    }
    if (m_fStateTime > 0.0f)
    {
        m_fStateTime -= g_pAppBase->GetElapsed();
    }

    if (magnitude(g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition - m_vPosition) < RADIUS)
    {
        m_nState = STATE_NONE;
    }

    if (fDistance > m_pGoal->GetRadius())
    {
        vSteer = normalize(vOffset) * MAX_SPEED * (fDistance / m_pGoal->GetRadius());
    }
    else
    {
        vSteer -= m_vVelocity;
    }
    vSteer.m_fZ = 0.0f;
    return vSteer;
}

// Dead code: not in the PC executable
Vector CCrowdVehicle::SteerWander()
{
    return m_vOrientation;
}

// PC 0x004D7660
CCrowdObject::CCrowdObject()
{
    SetParents();
    m_fMinX = FLT_MAX;
    m_fMinY = FLT_MAX;
    m_fMaxX = -FLT_MAX;
    m_fMaxY = -FLT_MAX;
    m_bFlat = FALSE;
}

// PC 0x004D67B0
void CCrowdObject::Clean()
{
    CGameObject::Clean();
    for (int i = 0; i < m_nVehicles; i++)
    {
        m_cVehicles[i].Clean();
//
//
//
//
    }
}

// Dead code: not in the PC executable
void CCrowdObject::CleanVisualize()
{
}

// PC 0x004D4FE0
void CCrowdObject::Init()
{
    CGameObject::Init();
    m_nPoints = 0;
    for (int i = 0; i != CROWD_MAX_POINTS; i++)
    {
        m_vPolygon[i] = Vector(0.0f, 0.0f, 0.0f);
    }
    m_vCentre = Vector(0.0f, 0.0f, 0.0f);
    m_fRadius = 0.0f;
    m_vPlayerPosition = Vector(0.0f, 0.0f, 0.0f);
    m_fGoalRadius = DEFAULT_RADIUS;
    m_nGoals = 0;
    m_nVehicles = 0;
    m_nThinkInterval = DEFAULT_FREQUENCY;
    m_nLastThinkUpdate = g_nCurrentUpdate;
    ClearBit(GAMEOBJECT_BIT_ACTIVE);
    m_nSelectedVehicle = -1;
    m_nFrameCount = 0;
    m_fPersonalSpace = 0.1f;
    m_nActivityLevel = 0;
}

int CCrowdObject::GetAppearanceType() { return ((CResCrowdObject*)m_pStaticCResObject)->m_nAppearance; }  // name inferred: no symbol in the Android or Mac builds

// PC 0x004D7A60
void CCrowdObject::LoadAppearance()
{
    CExoString sAttributes;
    int nLoaded = 0;

    C2DA* pCrowdList = new C2DA("CrowdList", FALSE);
    pCrowdList->Load2DArray();
    pCrowdList->GetCExoStringEntry(GetAppearanceType(), "CrowdAttrib", &sAttributes);
    pCrowdList->Unload2DArray();
    delete pCrowdList;

    CResGFF* pRes = new CResGFF(RESTYPE_CROWD_ATTRIBUTE, "CWA ", sAttributes.CStr());
    if (!pRes->m_bLoaded)
    {
        EXOWARNING(FALSE, "Failed to find crowd attribute file. Using defaults.");
        delete pRes;
        return;
    }

    CResStruct cTopLevelStruct;
    BOOL bSuccess;
    if (!pRes->GetTopLevelStruct(&cTopLevelStruct))
    {
        // Nothing to read
        EXOWARNING(FALSE, "Failed to get top level in crowd attribute GFF");
        delete pRes;
    }
    else
    {
        CResList cCharacterTypes;
        CResStruct cCharacterType;
        if (pRes->GetList(&cCharacterTypes, &cTopLevelStruct, "CharacterTypes"))
        {
            for (unsigned long nType = 0; nType < pRes->GetListCount(&cCharacterTypes); nType++)
            {
                CCrowdAttribute cAttribute;
                pRes->GetListElement(&cCharacterType, &cCharacterTypes, nType);
                cAttribute.m_fMixRatio = pRes->ReadFieldFLOAT(&cCharacterType, "MixRatio", bSuccess, 0.0f);
                cAttribute.m_nAppearance = pRes->ReadFieldINT(&cCharacterType, "AppearanceRow", bSuccess, 0);

                CResList cPalette;
                CResStruct cColor;
                if (pRes->GetList(&cPalette, &cCharacterType, "Palette"))
                {
                    for (unsigned int i = 0; i < pRes->GetListCount(&cPalette); i++)
                    {
                        pRes->GetListElement(&cColor, &cPalette, i);
                        cAttribute.m_lPalette.Add(pRes->ReadFieldVector(&cColor, "AngryGuy", bSuccess, Vector(0.0f, 0.0f, 0.0f)));
                    }
                }

                int nCount = (int)(m_nVehicles * cAttribute.m_fMixRatio);
                if (nCount == 0)
                {
                    nCount = 1;
                }
                if (nLoaded + nCount > m_nVehicles)
                {
                    nCount = m_nVehicles - nLoaded;
                }
                for (int i = 0; i < nCount; i++)
                {
                    m_cVehicles[nLoaded + i].LoadAppearance(cAttribute);
                }
                nLoaded += nCount;
            }
        }
        delete pRes;
    }
}

// PC 0x004D5100
void CCrowdObject::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    cData.Free();
}

// PC 0x004D5150
void CCrowdObject::UnloadAppearance()
{
    for (int i = 0; i < m_nVehicles; i++)
    {
        CCrowdVehicle* pVehicle = &m_cVehicles[i];
        if (pVehicle->m_pAnimBase)
        {
            pVehicle->m_pAnimBase->UnloadModel(ANIMBASE_MODEL_HEAD);
        }
        delete pVehicle->m_pAnimBase;
        pVehicle->m_pAnimBase = NULL;
    }
}

// PC 0x004D51A0
BOOL CCrowdObject::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;

    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }

    m_nActivityLevel = pRes->ReadFieldBYTE(pStruct, "ActivityLevel", bSuccess, ACTIVITY_LEVEL_DEFAULT);
    int nVehicles = pRes->ReadFieldBYTE(pStruct, "NumVehicles", bSuccess, 0);
    if (!bSuccess)
    {
        return FALSE;
    }
    if (nVehicles < CROWD_MAX_VEHICLES)
    {
        m_nVehicles = nVehicles;
    }
    else
    {
        m_nVehicles = CROWD_MAX_VEHICLES;
    }

    CResList cPolygon;
    bSuccess = pRes->GetList(&cPolygon, pStruct, "AreaPolygon");
    if (!bSuccess)
    {
        return FALSE;
    }
    unsigned long nPoints = pRes->GetListCount(&cPolygon);
    if (nPoints > CROWD_MAX_POINTS)
    {
        nPoints = CROWD_MAX_POINTS;
    }

    CResStruct cPoint;
    m_nPoints = nPoints;
    for (unsigned long nPoint = 0; nPoint < nPoints; nPoint++)
    {
        if (!pRes->GetListElement(&cPoint, &cPolygon, nPoint))
        {
            return FALSE;
        }
        m_vPolygon[nPoint] = pRes->ReadFieldVector(&cPoint, "Position", bSuccess, Vector(0.0f, 0.0f, 0.0f));
        if (m_vPolygon[nPoint].m_fX < m_fMinX)
        {
            m_fMinX = m_vPolygon[nPoint].m_fX;
        }
        if (m_vPolygon[nPoint].m_fX > m_fMaxX)
        {
            m_fMaxX = m_vPolygon[nPoint].m_fX;
        }
        if (m_vPolygon[nPoint].m_fY < m_fMinY)
        {
            m_fMinY = m_vPolygon[nPoint].m_fY;
        }
        if (m_vPolygon[nPoint].m_fY > m_fMaxY)
        {
            m_fMaxY = m_vPolygon[nPoint].m_fY;
        }
    }

    m_vCentre = Vector(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < m_nPoints; i++)
    {
        m_vCentre.m_fX += m_vPolygon[i].m_fX;
        m_vCentre.m_fY += m_vPolygon[i].m_fY;
        m_vCentre.m_fZ += m_vPolygon[i].m_fZ;
    }
    if (m_nPoints > 0)
    {
        float fScale = 1.0f / m_nPoints;
        m_vCentre.m_fX *= fScale;
        m_vCentre.m_fY *= fScale;
        m_vCentre.m_fZ *= fScale;
    }
    m_fRadius = magnitude(m_vPolygon[0] - m_vCentre);

    CResList cGoalList;
    bSuccess = pRes->GetList(&cGoalList, pStruct, "GoalList");
    if (!bSuccess)
    {
        return FALSE;
    }
    unsigned long nGoals = pRes->GetListCount(&cGoalList);
    if (nGoals > CROWD_MAX_GOALS)
    {
        return FALSE;
    }
    m_nGoals = nGoals;

    CResStruct cGoal;
    for (unsigned long nGoal = 0; nGoal < nGoals; nGoal++)
    {
        if (!pRes->GetListElement(&cGoal, &cGoalList, nGoal))
        {
            return FALSE;
        }
        m_cGoals[nGoal].m_nType = pRes->ReadFieldBYTE(&cGoal, "Type", bSuccess, 0);
        m_cGoals[nGoal].SetPosition(pRes->ReadFieldVector(&cGoal, "Position", bSuccess, Vector(0.0f, 0.0f, 0.0f)));
        m_cGoals[nGoal].m_fRadius = pRes->ReadFieldFLOAT(&cGoal, "Radius", bSuccess, 0.0f);
        m_cGoals[nGoal].m_fLoiter = (float)pRes->ReadFieldDWORD(&cGoal, "Loiter", bSuccess, 0);
        m_cGoals[nGoal].LoadActionList(pRes, &cGoal);
        if (m_cGoals[nGoal].m_fRadius <= 0.0f)
        {
            m_cGoals[nGoal].m_fRadius = 1.0f;
        }
    }

    if (m_nGoals == 0)
    {
        m_cGoals[0].m_nType = CROWDGOAL_TYPE_NORMAL;
        m_cGoals[0].SetPosition(m_vCentre);
        m_cGoals[0].m_fRadius = m_fRadius * 0.25f;
        m_cGoals[0].m_fLoiter = 10.0f;
        memset(m_cGoals[0].m_nActions, 1, sizeof(m_cGoals[0].m_nActions));
        m_nGoals = 1;
    }
    if (m_nGoals == 0)
    {
        m_nVehicles = 0;
    }

    BOOL bFlat;
    m_bFlat = g_pRules->Get2DArrays()->Get2DA(TWODA_ISFLAT_CROWD)->GetINTEntry(m_sTag, ISFLAT_COLUMN_FLAT, &bFlat) ? bFlat : FALSE;
    return TRUE;
}

// PC 0x004D56E0
BOOL CCrowdObject::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cGoalList;
    CResList cPolygon;
    CResStruct cGoal;
    CResStruct cPoint;
    BOOL bResult;

    bResult = CGameObject::Save(pRes, pStruct);
    if (!bResult)
    {
        return FALSE;
    }

    WriteOptionalBYTE(pRes, pStruct, m_nActivityLevel, "ActivityLevel", ACTIVITY_LEVEL_DEFAULT);
    pRes->WriteFieldBYTE(pStruct, (unsigned char)m_nVehicles, "NumVehicles");

    pRes->AddList(&cGoalList, pStruct, "GoalList");
    for (int nGoal = 0; nGoal < m_nGoals; nGoal++)
    {
        pRes->AddListElement(&cGoal, &cGoalList, 0);
        m_cGoals[nGoal].Save(pRes, &cGoal);
    }

    bResult = pRes->AddList(&cPolygon, pStruct, "AreaPolygon");
    for (int nPoint = 0; nPoint < m_nPoints; nPoint++)
    {
        pRes->AddListElement(&cPoint, &cPolygon, 0);
        bResult = WriteOptionalVector(pRes, &cPoint, m_vPolygon[nPoint], "Position", Vector(0.0f, 0.0f, 0.0f));
    }
    return bResult;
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

// PC 0x004D6840
void CCrowdObject::SetRandomSpawnPoint()
{
    CPathInfo* pPathInfo = new CPathInfo();
    pPathInfo->m_pCreature = this;

    for (int i = 0; i < m_nVehicles; i++)
    {
        Vector vForward(1.0f, 0.0f, 0.0f);
        BOOL bSafe = FALSE;
        int nTries = 0;
        Vector vPoint = m_vCentre;
        vPoint.m_fZ = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(m_vCentre, FALSE, FALSE);
        do
        {
            if (nTries < SPAWN_POINT_TRIES)
            {
                if (m_fRadius > 0.0)
                {
                    vPoint.m_fX += fabs((g_pExoBase->GetExoRand()->Rand() % (int)m_fRadius) * 0.5f) - fabs((g_pExoBase->GetExoRand()->Rand() % (int)m_fRadius) * 0.5f);
                    vPoint.m_fY += fabs((g_pExoBase->GetExoRand()->Rand() % (int)m_fRadius) * 0.5f) - fabs((g_pExoBase->GetExoRand()->Rand() % (int)m_fRadius) * 0.5f);
                }
            }
            else
            {
                vPoint = m_vCentre;
            }

            EXOWARNING(GetArea(), "Couldn't find an area!");
            CRoom* pRoom = GetArea()->GetRoom(vPoint, NULL, NULL);
            if (pRoom)
            {
                vPoint.m_fZ = pRoom->ComputeHeight(vPoint, FALSE, FALSE);
                int nCost = GRID_COST_NOT_WALKABLE;
                if (g_pAppBase->GetCampaign()->GetActiveArea()->GetGrid())
                {
                    Vector vCell = vPoint;
                    nCost = g_pAppBase->GetCampaign()->GetActiveArea()->GetGrid()->GetCellCost(g_pAppBase->GetCampaign()->GetActiveArea()->GetGrid()->GetCellAtPoint(vCell.m_fX, vCell.m_fY, FALSE));
                }
                if (nCost == GRID_COST_NOT_WALKABLE)
                {
                    vPoint = m_vCentre;
                }
                if (!IsInCrowdPoly(vPoint))
                {
                    vPoint = m_vCentre;
                }
                bSafe = TRUE;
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
            if (nTries++ > SPAWN_POINT_TRIES)
            {
                EXOASSERTMSG(FALSE, "CCrowdObject::SetRandomSpawnPoint(): Couldn't find a safe location for the crowd vehicle.");
                break;
            }
        }
        while (!bSafe);

        m_cVehicles[i].SetGoal(&m_cGoals[g_pExoBase->GetExoRand()->Rand() % m_nGoals]);
        m_cVehicles[i].m_vPosition.m_fX = vPoint.m_fX;
        m_cVehicles[i].m_vPosition.m_fY = vPoint.m_fY;
        m_cVehicles[i].m_vPosition.m_fZ = 0.0f;
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        if (pArea)
        {
            m_cVehicles[i].m_vPosition.m_fZ = pArea->ComputeHeight(m_cVehicles[i].m_vPosition, FALSE, FALSE);
        }
        if (m_cVehicles[i].m_pAnimBase)
        {
            m_cVehicles[i].m_pAnimBase->SetPositionFar(m_cVehicles[i].m_vPosition);
            m_cVehicles[i].m_pAnimBase->SetOrientation(m_cVehicles[i].GetOrientation());
        }
        m_cVehicles[i].SetOrientation(vForward);
        m_cVehicles[i].m_nState = CCrowdVehicle::STATE_SEEK;
        m_cVehicles[i].m_nActivity = CROWD_ACTIVITY_WALK;
    }

    delete pPathInfo;
}

// PC 0x004D7E70
void CCrowdObject::Update()
{
    DefaultUpdate();
    if (m_nRoom >= 0)
    {
        float fNear;
        float fFar;
        float fDistance = fastmag(m_vCentre - g_pAppBase->GetCampaign()->GetCamera()->GetPosition()) - m_fRadius;
        CAurRenderOptions::GetCharacterFadeDistance(&fNear, &fFar);
        if (fDistance < fFar * 2.0f)
        {
            SpawnAndKill();
            if (m_nLastThinkUpdate + m_nThinkInterval < g_nCurrentUpdate)
            {
                m_nLastThinkUpdate = g_nCurrentUpdate;
                UpdateVehicles(true);
            }
            else
            {
                UpdateVehicles(false);
            }
        }
        m_nFrameCount++;
    }
}

// PC 0x004D5840
BOOL CCrowdObject::IsInCrowdPoly(const Vector& vPosition)
{
    if (vPosition.m_fX < m_fMinX || vPosition.m_fX > m_fMaxX || vPosition.m_fY < m_fMinY || vPosition.m_fY > m_fMaxY)
    {
        return FALSE;
    }

    int nCrossings = 0;
    for (int i = 0; i < m_nPoints; i++)
    {
        int nNext;
        if (i != m_nPoints - 1)
        {
            nNext = i + 1;
        }
        else
        {
            nNext = 0;
        }

        if (m_vPolygon[nNext].m_fX == m_vPolygon[i].m_fX && m_vPolygon[nNext].m_fY == m_vPolygon[i].m_fY)
        {
            continue;
        }

        if (m_vPolygon[nNext].m_fX != m_vPolygon[i].m_fX)
        {
            float fSlope = (m_vPolygon[nNext].m_fY - m_vPolygon[i].m_fY) / (m_vPolygon[nNext].m_fX - m_vPolygon[i].m_fX);
            float fY = m_vPolygon[i].m_fY - fSlope * (m_vPolygon[i].m_fX - vPosition.m_fX);
            if (fY > vPosition.m_fY)
            {
                if (m_vPolygon[nNext].m_fX == m_vPolygon[i].m_fX ||
                    fabs(m_vPolygon[nNext].m_fY - m_vPolygon[i].m_fY) / (m_vPolygon[nNext].m_fX - m_vPolygon[i].m_fX) > 1.0f)
                {
                    if (m_vPolygon[nNext].m_fY > m_vPolygon[i].m_fY)
                    {
                        if (fY >= m_vPolygon[i].m_fY && fY < m_vPolygon[nNext].m_fY)
                        {
                            nCrossings++;
                        }
                    }
                    else if (m_vPolygon[i].m_fY > m_vPolygon[nNext].m_fY)
                    {
                        if (fY > m_vPolygon[nNext].m_fY && fY <= m_vPolygon[i].m_fY)
                        {
                            nCrossings++;
                        }
                    }
                }
                else
                {
                    if (m_vPolygon[nNext].m_fX > m_vPolygon[i].m_fX)
                    {
                        if (vPosition.m_fX >= m_vPolygon[i].m_fX && vPosition.m_fX < m_vPolygon[nNext].m_fX)
                        {
                            nCrossings++;
                        }
                    }
                    else if (m_vPolygon[i].m_fX > m_vPolygon[nNext].m_fX)
                    {
                        if (vPosition.m_fX > m_vPolygon[nNext].m_fX && vPosition.m_fX <= m_vPolygon[i].m_fX)
                        {
                            nCrossings++;
                        }
                    }
                }
            }
        }
        if (m_vPolygon[i].m_fX == vPosition.m_fX && m_vPolygon[nNext].m_fX == vPosition.m_fX &&
            (m_vPolygon[nNext].m_fY > vPosition.m_fY || m_vPolygon[i].m_fY >= vPosition.m_fY))
        {
            nCrossings++;
        }
    }
    return nCrossings % 2 == 1;
}

// PC 0x004D5A60
void CCrowdObject::SpawnAndKill()
{
    for (int i = 0; i < m_nVehicles; i++)
    {
        CCrowdGoal* pGoal = m_cVehicles[i].GetGoal();
        if (pGoal->m_nType == CROWDGOAL_TYPE_KILL)
        {
            if (magnitude(pGoal->GetPosition() - m_cVehicles[i].GetPosition()) < m_cVehicles[i].GetGoal()->GetRadius())
            {
                for (int nGoal = 0; nGoal < m_nGoals; nGoal++)
                {
                    if (m_cGoals[nGoal].m_nType == CROWDGOAL_TYPE_SPAWN)
                    {
                        m_cVehicles[i].SetPosition(m_cGoals[nGoal].m_vPosition);
                        m_cVehicles[i].SetOrientation(Vector(1.0f, 0.0f, 0.0f));
                        m_cVehicles[i].m_nState = CCrowdVehicle::STATE_SEEK;
                        int nNewGoal = nGoal;
                        while (m_cGoals[nNewGoal].m_nType != CROWDGOAL_TYPE_SPAWN)
                        {
                            nNewGoal = (nNewGoal + i + 1) % m_nGoals;
                        }
                        m_cVehicles[i].SetGoal(&m_cGoals[nNewGoal]);
                    }
                }
            }
        }
    }
}

// PC 0x004D77B0
void CCrowdObject::UpdateVehicles(bool bThink)
{
    CPlayerCreature* pPlayerCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    Vector vPosition = pPlayerCreature->m_cPositional.GetPosition();
    m_vPlayerPosition = vPosition;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CCreature* pFollower = pPlayer->GetHenchmanObject(pPlayer->GetCurrentHenchman());

    for (int i = 0; i < m_nVehicles; i++)
    {
        m_cVehicles[i].Steer(m_vCentre, m_fRadius, m_vPlayerPosition, m_cVehicles, m_nVehicles, bThink,
                             (CResCrowdObject*)m_pStaticCResObject, this, pFollower ? pFollower->m_cPositional.m_vPosition : m_vPlayerPosition);
        if (m_cVehicles[i].m_nState == CCrowdVehicle::STATE_NONE)
        {
            m_cVehicles[i].m_nState = CCrowdVehicle::STATE_SEEK;
            m_cVehicles[i].SetGoal(&m_cGoals[g_pExoBase->GetExoRand()->Rand() % m_nGoals]);
        }
    }
    PrintSelectedVehicle();
}

// PC 0x004D5C30
void CCrowdObject::PrintSelectedVehicle()
{
    CExoString sText;
    if (m_nSelectedVehicle >= 0 && m_nSelectedVehicle < m_nVehicles)
    {
        sText.Format("Vehicle: %d ", m_nSelectedVehicle);
        AurPostString(sText.CStr(), 0, 24, 0.1f);
        sText.Format("Loc:      %5f %5f %5f", m_cVehicles[m_nSelectedVehicle].GetPosition().m_fX, m_cVehicles[m_nSelectedVehicle].GetPosition().m_fY, m_cVehicles[m_nSelectedVehicle].GetPosition().m_fZ);
        AurPostString(sText.CStr(), 0, 25, 0.1f);
        sText.Format("Forward:  %5f %5f %5f", m_cVehicles[m_nSelectedVehicle].GetOrientation().m_fX, m_cVehicles[m_nSelectedVehicle].GetOrientation().m_fY, m_cVehicles[m_nSelectedVehicle].GetOrientation().m_fZ);
        AurPostString(sText.CStr(), 0, 26, 0.1f);
        sText.Format("Velocity: %5f %5f %5f", m_cVehicles[m_nSelectedVehicle].GetVelocity().m_fX, m_cVehicles[m_nSelectedVehicle].GetVelocity().m_fY, m_cVehicles[m_nSelectedVehicle].GetVelocity().m_fZ);
        AurPostString(sText.CStr(), 0, 27, 0.1f);
        sText.Format("Steer:    %5f %5f %5f", m_cVehicles[m_nSelectedVehicle].GetSteer().m_fX, m_cVehicles[m_nSelectedVehicle].GetSteer().m_fY, m_cVehicles[m_nSelectedVehicle].GetSteer().m_fZ);
        AurPostString(sText.CStr(), 0, 28, 0.1f);
        sText.Format("MAXFORCE: %f MAXSPEED: %f MASS: %f RADIUS:%f", CCrowdVehicle::MAX_FORCE, CCrowdVehicle::MAX_SPEED, CCrowdVehicle::MASS, CCrowdVehicle::RADIUS);
        AurPostString(sText.CStr(), 0, 29, 0.1f);
    }
}

// PC 0x004D7920
void CCrowdObject::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_CROWD);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResCrowdObject();
        strncpy(((CResCrowdObject*)m_pStaticCResObject)->m_szFileType, "CWD ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_CROWD, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004D7F70
void CCrowdObject::Activate()
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    CGameObject::Activate();
    m_oidSelf.SetArea(m_oidSelf.GetArea());
    LoadAppearance();
    SetRandomSpawnPoint();
    AssignVehicleActivityLevels();
    if (pArea)
    {
        for (int i = 0; i < m_nVehicles; i++)
        {
            if (m_cVehicles[i].m_pAnimBase)
            {
                m_cVehicles[i].m_pAnimBase->AttachToScene(pArea->m_pScene);
            }
        }
    }
}

// PC 0x004D5FA0
void CCrowdObject::Deactivate(BOOL bKeepActive)
{
    CGameObject::Deactivate(bKeepActive);
    UnloadAppearance();
}

// PC 0x004D5FC0
void CCrowdObject::AssignVehicleActivityLevels()
{
    unsigned char nCounts[NUM_ACTIVITY_LEVELS];
    double fSaved = 0.0;
    bool bHaveSecond = false;
    memset(nCounts, 0, sizeof(nCounts));
    for (int i = 0; i < m_nVehicles; i++)
    {
        if (bHaveSecond)
        {
            bHaveSecond = false;
            unsigned char nLevel = (unsigned char)(m_nActivityLevel * fSaved + 0.001f) % NUM_ACTIVITY_LEVELS;
            nCounts[nLevel]++;
            m_cVehicles[i].m_nActivityLevel = nLevel;
        }
        else
        {
            double fFirst;
            double fSecond;
            double fLength;
            do
            {
                fFirst = 2.0f * (rand() / 32767.0f) - 1.0f;
                fSecond = 2.0f * (rand() / 32767.0f) - 1.0f;
                fLength = fFirst * fFirst + fSecond * fSecond;
            }
            while (fLength >= 1.0 || fLength < 1.0e-30);
            double fScale = sqrt(log(fLength) * (-2.0 / fLength));
            fSaved = fSecond * fScale;
            bHaveSecond = true;
            unsigned char nLevel = (unsigned char)(m_nActivityLevel * (fFirst * fScale) + 0.001f) % NUM_ACTIVITY_LEVELS;
            nCounts[nLevel]++;
            m_cVehicles[i].m_nActivityLevel = nLevel;
        }
    }
}

Vector CCrowdVehicle::SteerConstrain(Vector vSteer)
{
    const float fMaxTurn = 45.0f;
    Vector vResult(0.0f, 0.0f, 0.0f);
    float fAngle = (float)acos((double)(normalize(vSteer) * normalize(m_vOrientation))) * (180.0f / PI);

    if (fAngle > fMaxTurn)
    {
        double fTurn = fMaxTurn * DEG_TO_RAD;
        vResult.m_fX = (float)(m_vOrientation.m_fX * cos(fTurn) - m_vOrientation.m_fY * sin(fTurn));
        vResult.m_fY = (float)(m_vOrientation.m_fY * cos(fTurn) - m_vOrientation.m_fX * sin(fTurn));
        vResult.m_fZ = m_vOrientation.m_fZ;
    }
    else if (fAngle < -fMaxTurn)
    {
        double fTurn = fMaxTurn * DEG_TO_RAD;
        vResult.m_fX = -(float)(m_vOrientation.m_fX * cos(fTurn) - m_vOrientation.m_fY * sin(fTurn));
        vResult.m_fY = -(float)(m_vOrientation.m_fY * cos(fTurn) - m_vOrientation.m_fX * sin(fTurn));
        vResult.m_fZ = -m_vOrientation.m_fZ;
    }
    else
    {
        vResult = vSteer;
    }
    return vResult;
}

Vector CCrowdVehicle::SteerRandom(Vector vSteer)
{
    double fTurn = (rand() % 30 - 15.0f) * DEG_TO_RAD;
    Vector vRandom;

    vRandom.m_fX = (float)(m_vOrientation.m_fX * cos(fTurn) - m_vOrientation.m_fY * sin(fTurn));
    vRandom.m_fY = (float)(m_vOrientation.m_fY * cos(fTurn) - m_vOrientation.m_fX * sin(fTurn));
    vRandom.m_fZ = m_vOrientation.m_fZ;
    return vRandom + vSteer;
}

char* CrowdSelect(char* sArguments)
{
    int nIndex = -1;
    int nCrowd = 0;
    if (sscanf(sArguments, "%d%d", &nCrowd, &nIndex) != 2)
    {
        return "Usage: CrowdSelect <crowd index> <index> ( -1 to disable printing ) ";
    }
    g_pAppBase->GetCampaign()->GetCrowd(nCrowd)->m_nSelectedVehicle = nIndex;
    return "ok";
}

char* CrowdMass(char* sArguments)
{
    float fMass = 0.0f;
    if (sscanf(sArguments, "%f", &fMass) != 1)
    {
        return "Usage: CrowdMass mass";
    }
    CCrowdVehicle::MASS = fMass;
    return "ok";
}

char* CrowdMaxForce(char* sArguments)
{
    float fMaxForce = 0.0f;
    if (sscanf(sArguments, "%f", &fMaxForce) != 1)
    {
        return "Usage: CrowdMaxForce max_force";
    }
    CCrowdVehicle::MAX_FORCE = fMaxForce;
    return "ok";
}

char* CrowdMaxSpeed(char* sArguments)
{
    float fMaxSpeed = 0.0f;
    if (sscanf(sArguments, "%f", &fMaxSpeed) != 1)
    {
        return "Usage: CrowdMass max_speed";
    }
    CCrowdVehicle::MAX_SPEED = fMaxSpeed;
    return "ok";
}

char* CrowdRadius(char* sArguments)
{
    float fRadius = 0.0f;
    if (sscanf(sArguments, "%f", &fRadius) != 1)
    {
        return "Usage: CrowdMass radius";
    }
    CCrowdVehicle::RADIUS = fRadius;
    return "ok";
}

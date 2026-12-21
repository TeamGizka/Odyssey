///////////////////////////////////////////////////////////////////////////////
//  ccreatureactions.cpp
//
//  The actions a creature carries out from its action queue.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "cappbase.h"
#include "canimbase.h"
#include "ccampaign.h"
#include "CCreature.h"
#include "cgameobject.h"
#include "cplayercreature.h"
#include "cstatuslist.h"
#include "carea.h"

// How long a creature waits for its path, in seconds, and the player
#define PATHFINDING_WAIT_DELAY              0.3f
#define PATHFINDING_WAIT_DELAY_PLAYER       0.1f

// The wait ends with the path, not with a number of semaphores
#define PATHFINDING_WAIT_SEMAPHORES         0x7FFFFFFF

#define MOVE_TO_POINT_FLAGS                 3

#define OBJECT_INVALID                      0xFFFFFFFF
#define TURN_ANIMATION_NONE                 0xFFFF

// How near to its facing a creature counts as turned, and the turn of one step in degrees
#define FACING_POINT_TOLERANCE              0.0001f
#define FACING_POINT_ANGLE                  15.0f

// PC 0x004D0EA0
int CCreature::AddCastSpellActions(unsigned long nSpellId, unsigned long oidTarget, unsigned char nCasterLevel)
{
    int nLevel = nCasterLevel;
    Vector vTarget;
    if (oidTarget == OBJECT_INVALID)
    {
        return FALSE;
    }
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (!pTarget)
    {
        return FALSE;
    }
    if (!pTarget->AsCCreature())
    {
        return FALSE;
    }
    if (pTarget->GetArea() != GetArea())
    {
        return FALSE;
    }
    vTarget = pTarget->GetPosition();
    if (!GetArea())
    {
        return FALSE;
    }
    if (!GetAIActive())
    {
        return FALSE;
    }
    AddAction(ACTION_CASTSPELL, ACTION_GROUP_LAST, ACTION_PARAMETER_TYPE_INT, &nSpellId, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_FLOAT, &vTarget.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vTarget.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vTarget.m_fZ, ACTION_PARAMETER_TYPE_INT, &nLevel);
    return TRUE;
}

// PC 0x004D0FC0
int CCreature::AddMoveToPointAction(unsigned short nGroupId, Vector vPosition, unsigned long oidArea, int nMoveFlags, float fRange, float fTimeout, int bRun, int bStraightLine)
{
    int nFlags = nMoveFlags & MOVE_TO_POINT_FLAGS;
    if (!AsCPlayerCreature() || (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
    {
        AddAction(ACTION_MOVETOPOINT, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nFlags, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fTimeout, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_INT, &bStraightLine);
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->SetLockOrientationToObject(OBJECT_INVALID);
        }
    }
    return TRUE;
}

// PC 0x004D1090
int CCreature::AddMoveToPointActionToFront(unsigned short nGroupId, Vector vPosition, unsigned long oidArea, int nMoveFlags, float fRange, float fTimeout, int bRun, int bStraightLine)
{
    int nFlags = nMoveFlags & MOVE_TO_POINT_FLAGS;
    if (!AsCPlayerCreature() || (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
    {
        AddActionToFront(ACTION_MOVETOPOINT, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nFlags, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fTimeout, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_INT, &bStraightLine);
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->SetLockOrientationToObject(OBJECT_INVALID);
        }
    }
    return TRUE;
}

// PC 0x004D1160
int CCreature::AddPathfindingWaitActionToFront(unsigned short nGroupId)
{
    int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
    float fDelay = PATHFINDING_WAIT_DELAY;
    if (AsCPlayerCreature())
    {
        fDelay = PATHFINDING_WAIT_DELAY_PLAYER;
    }
    AddActionToFront(ACTION_WAIT, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
    return TRUE;
}

// PC 0x004D11F0
int CCreature::AIActionCastSpell(CAIActionNode* pNode)
{
    CExoString sScript;
    if (GetStatus(STATUS_STUNNED) || GetStatus(STATUS_KNOCKED_DOWN))
    {
        return ACTION_FAILED;
    }
    int nSpellId = (int)pNode->m_apParam[0];
    unsigned long oidTarget = (unsigned long)pNode->m_apParam[1];
    if (oidTarget == OBJECT_INVALID)
    {
        return ACTION_FAILED;
    }
    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->SetLockOrientationToObject(oidTarget);
    }
    if (!g_pAppBase->GetCampaign()->GetGameObject(oidTarget))
    {
        return ACTION_FAILED;
    }
    CastSpell(nSpellId, oidTarget, -1, -1, 1.0f);
    return ACTION_COMPLETE;
}

// PC 0x004D12D0
int CCreature::AIActionSetFacing(CAIActionNode* pNode)
{
    if (GetStatus(STATUS_STUNNED) || GetStatus(STATUS_KNOCKED_DOWN))
    {
        return ACTION_FAILED;
    }
    unsigned long oidTarget = (unsigned long)pNode->m_apParam[0];
    int bClockwise = (int)pNode->m_apParam[1];
    int bFirstTime = (int)pNode->m_apParam[2];
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (!pTarget)
    {
        return ACTION_FAILED;
    }
    if (pTarget->GetArea() != GetArea())
    {
        return ACTION_FAILED;
    }
    Vector vTarget = pTarget->GetPosition();
    const Vector& vPosition = GetPosition();
    Vector vDirection(vTarget.m_fX - vPosition.m_fX, vTarget.m_fY - vPosition.m_fY, 0.0f);
    if (magnitude(vDirection) < FACING_POINT_TOLERANCE)
    {
        return ACTION_COMPLETE;
    }
    if (bFirstTime)
    {
        if (!SetOrientation(normalize(vDirection), FALSE, bClockwise, FACING_POINT_ANGLE))
        {
            if (!GetAnimBase() || !GetAnimBase()->GetModel(255))
            {
                return ACTION_COMPLETE;
            }
            GetAnimBase()->GetModel(255)->ForceSingleFrameAnimate();
        }
        pNode->m_apParam[2] = NULL;
        return ACTION_IN_PROGRESS;
    }
    if (GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
    {
        if (m_nTurnAnimation == 0xFFFF)
        {
            return ACTION_IN_PROGRESS;
        }
        if (GetAnimBase() && GetAnimBase()->GetModel(255))
        {
            GetAnimBase()->GetModel(255)->ForceSingleFrameAnimate();
            return ACTION_IN_PROGRESS;
        }
    }
    return ACTION_COMPLETE;
}

// PC 0x004D14E0
int CCreature::AIActionChangeFacingPoint(CAIActionNode* pNode)
{
    if (GetStatus(STATUS_STUNNED) || GetStatus(STATUS_KNOCKED_DOWN))
    {
        return ACTION_FAILED;
    }
    float fX = *(float*)&pNode->m_apParam[0];
    float fY = *(float*)&pNode->m_apParam[1];
    int bFirstTime = (int)pNode->m_apParam[3];
    const Vector& vPosition = GetPosition();
    Vector vDirection(fX - vPosition.m_fX, fY - vPosition.m_fY, 0.0f);
    if (magnitude(vDirection) < FACING_POINT_TOLERANCE)
    {
        return ACTION_COMPLETE;
    }
    if (bFirstTime)
    {
        if (!SetOrientation(normalize(vDirection), FALSE, FALSE, FACING_POINT_ANGLE))
        {
            GetAnimBase()->GetModel(255)->ForceSingleFrameAnimate();
        }
        pNode->m_apParam[3] = NULL;
        return ACTION_IN_PROGRESS;
    }
    if (GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
    {
        if (m_nTurnAnimation != TURN_ANIMATION_NONE)
        {
            GetAnimBase()->GetModel(255)->ForceSingleFrameAnimate();
        }
        return ACTION_IN_PROGRESS;
    }
    return ACTION_COMPLETE;
}

// PC 0x004D1660
int CCreature::AIActionCheckMoveAwayFromLocation(CAIActionNode* pNode)
{
    if (GetStatus(STATUS_STUNNED) || GetStatus(STATUS_KNOCKED_DOWN))
    {
        return ACTION_FAILED;
    }
    Vector vLocation(0.0f, 0.0f, 0.0f);
    CArea* pArea = GetArea();
    if (!pArea)
    {
        return ACTION_FAILED;
    }
    vLocation.m_fX = *(float*)&pNode->m_apParam[0];
    vLocation.m_fY = *(float*)&pNode->m_apParam[1];
    vLocation.m_fZ = *(float*)&pNode->m_apParam[2];
    int bRun = (int)pNode->m_apParam[3];
    float fRange = *(float*)&pNode->m_apParam[4];
    int bStraightLine = (int)pNode->m_apParam[5];
    int nMoveAnimation = -1;
    if (pNode->m_nNumParams >= 7)
    {
        nMoveAnimation = (int)pNode->m_apParam[6];
    }
    if (magnitude(m_cPositional.m_vPosition - vLocation) <= fRange)
    {
        Vector vDestination = pArea->ComputeAwayVector(m_cPositional.m_vPosition, vLocation, fRange, GetPersonalSpace(), m_oidSelf.m_nId);
        unsigned short nGroupId = pNode->m_nGroupId;
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->AddActionToFront(ACTION_CHECKMOVEAWAYFROMLOCATION, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &vLocation.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vLocation.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vLocation.m_fZ, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_INT, &bStraightLine, ACTION_PARAMETER_TYPE_INT, &nMoveAnimation);
        }
        if (vDestination != m_cPositional.m_vPosition)
        {
            AddMoveToPointActionToFront(pNode->m_nGroupId, vDestination, 0xFFFFFFFF, bRun, 0.0f, 0.0f, nMoveAnimation, -1);
        }
        AddPathfindingWaitActionToFront(pNode->m_nGroupId);
    }
    return ACTION_COMPLETE;
}

// PC 0x004D3240
int CCreature::AIActionCheckFollowCreature(CAIActionNode* pNode)
{
    unsigned long oidTarget = (unsigned long)pNode->m_apParam[0];
    int nPosition = (int)pNode->m_apParam[1];
    float fDistance = *(float*)&pNode->m_apParam[2];
    int bRun = (int)pNode->m_apParam[3];
    AddActionToFront(ACTION_CHECKFOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &nPosition, ACTION_PARAMETER_TYPE_FLOAT, &fDistance, ACTION_PARAMETER_TYPE_INT, &bRun);
    AddActionToFront(ACTION_FOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &nPosition, ACTION_PARAMETER_TYPE_FLOAT, &fDistance, ACTION_PARAMETER_TYPE_INT, &bRun);
    return ACTION_COMPLETE;
}

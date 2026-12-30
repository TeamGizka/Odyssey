///////////////////////////////////////////////////////////////////////////////
//  ccreatureactions.cpp
//
//  The actions a creature carries out from its action queue.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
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
#include "artplaceablemesh.h"
#include "artplaceable.h"
#include "ccollisionmesh.h"
#include "ccombatai_npc.h"
#include "ccombatanimation.h"
#include "pathfind.h"
#include "ccrusteffect.h"
#include "ccombatdamage.h"
#include "aimaster.h"
#include "cforcedaction.h"
#include "worldtimer.h"

// How long a creature waits for its path, in seconds, and the player
#define PATHFINDING_WAIT_DELAY              0.3f
#define PATHFINDING_WAIT_DELAY_PLAYER       0.1f

// The wait ends with the path, not with a number of semaphores
#define PATHFINDING_WAIT_SEMAPHORES         0x7FFFFFFF

#define MOVE_TO_POINT_RUN               1
#define MOVE_TO_POINT_WALK_FAST         2
#define MOVE_TO_POINT_SLOW_RUN          3
#define MOVE_TO_POINT_FLAGS                 3

#define OBJECT_INVALID                      0xFFFFFFFF
#define TURN_ANIMATION_NONE                 0xFFFF

// How near to its facing a creature counts as turned, and the turn of one step in degrees
#define FACING_POINT_TOLERANCE              0.0001f
#define FACING_POINT_ANGLE                  15.0f

#define MOVE_TO_OBJECT_TRIES                5
#define MOVE_TO_OBJECT_MIN_RANGE            0.5f

// A push back: the step of one frame, when the end point counts as reached, and how close to its start a creature has to stop to hit a wall
#define PUSHBACK_MAX_FRAME_TIME             0.1f
#define PUSHBACK_FRAME_TIME                 (1.0f / 30.0f)
#define PUSHBACK_BLOCKED_PART               0.15f
#define PUSHBACK_REACHED_DISTANCE           0.0625f
#define PUSHBACK_WALL_DISTANCE              1.5f
#define PUSHBACK_CRUST_EFFECT               78
#define JUMP_PLACEABLE_DISTANCE             1.2f
#define JUMP_VISUAL_EFFECT                  8020
#define RANDOM_WALK_SHORTEN                 0.75f
#define RANDOM_WALK_MIN_DISTANCE            0.5f
#define CONSOLE_BUFFER_SIZE                 1024
extern char* g_sConsoleBuffer;
#define PATH_MAX_NODES_HENCHMAN             200
#define MOVE_TO_POINT_JUMP_RANGE            1000.0f
#define MOVE_TO_POINT_NEIGHBOUR_RANGE       0.25f
#define ANIMATION_WALK_FAST                 12
#define FOLLOW_TIMEOUT                      15.0f

// PC 0x004D0EA0
BOOL CCreature::AddCastSpellActions(unsigned long nSpellId, unsigned long oidTarget, unsigned char nCasterLevel)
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
BOOL CCreature::AddMoveToPointAction(unsigned short nGroupId, Vector vPosition, unsigned long oidArea, int nMoveFlags, float fRange, float fTimeout, int nAnimation, int nStraightLine)
{
    int nFlags = nMoveFlags & MOVE_TO_POINT_FLAGS;
    if (!AsCPlayerCreature() || (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
    {
        AddAction(ACTION_MOVETOPOINT, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nFlags, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fTimeout, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_INT, &nStraightLine);
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->SetLockOrientationToObject(OBJECT_INVALID);
        }
    }
    return TRUE;
}

// PC 0x004D1090
BOOL CCreature::AddMoveToPointActionToFront(unsigned short nGroupId, Vector vPosition, unsigned long oidArea, int nMoveFlags, float fRange, float fTimeout, int nAnimation, int nStraightLine)
{
    int nFlags = nMoveFlags & MOVE_TO_POINT_FLAGS;
    if (!AsCPlayerCreature() || (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
    {
        AddActionToFront(ACTION_MOVETOPOINT, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nFlags, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fTimeout, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_INT, &nStraightLine);
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->SetLockOrientationToObject(OBJECT_INVALID);
        }
    }
    return TRUE;
}

// PC 0x004D1160
BOOL CCreature::AddPathfindingWaitActionToFront(unsigned short nGroupId)
{
    int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
    float fWaitTime = PATHFINDING_WAIT_DELAY;
    if (AsCPlayerCreature())
    {
        fWaitTime = PATHFINDING_WAIT_DELAY_PLAYER;
    }
    AddActionToFront(ACTION_WAIT, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &fWaitTime, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
    return TRUE;
}

// PC 0x004D11F0
int CCreature::AIActionCastSpell(CAIActionNode* pNode)
{
    CExoString sScript;
    if (GetIsStunnedOrKnockedDown())
    {
        return ACTION_FAILED;
    }
    int nSpellId = (int)pNode->m_pParameter[0];
    unsigned long oidTarget = (unsigned long)pNode->m_pParameter[1];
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
    unsigned long oidTarget;
    memcpy(&oidTarget, &pNode->m_pParameter[0], sizeof(unsigned long));
    int nDirection = (int)pNode->m_pParameter[1];
    BOOL bFirstTime = (int)pNode->m_pParameter[2];
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (!pTarget)
    {
        return ACTION_FAILED;
    }
    CArea* pArea = pTarget->GetArea();
    if (pArea != GetArea())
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
        if (!SetOrientation(normalize(vDirection), FALSE, nDirection, FACING_POINT_ANGLE))
        {
            if (!GetAnimBase() || !GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                return ACTION_COMPLETE;
            }
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->ForceSingleFrameAnimate();
        }
        pNode->m_pParameter[2] = NULL;
        return ACTION_IN_PROGRESS;
    }
    if (GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
    {
        if (m_nTurnAnimation != TURN_ANIMATION_NONE)
        {
            if (!GetAnimBase() || !GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                return ACTION_COMPLETE;
            }
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->ForceSingleFrameAnimate();
        }
        return ACTION_IN_PROGRESS;
    }
    return ACTION_COMPLETE;
}

// PC 0x004D14E0
int CCreature::AIActionChangeFacingPoint(CAIActionNode* pNode)
{
    if (GetIsStunnedOrKnockedDown())
    {
        return ACTION_FAILED;
    }
    float fX = *(float*)&pNode->m_pParameter[0];
    float fY = *(float*)&pNode->m_pParameter[1];
    BOOL bFirstTime = (int)pNode->m_pParameter[3];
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
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->ForceSingleFrameAnimate();
        }
        pNode->m_pParameter[3] = NULL;
        return ACTION_IN_PROGRESS;
    }
    if (GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
    {
        if (m_nTurnAnimation != TURN_ANIMATION_NONE)
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->ForceSingleFrameAnimate();
        }
        return ACTION_IN_PROGRESS;
    }
    return ACTION_COMPLETE;
}

// PC 0x004D1660
int CCreature::AIActionCheckMoveAwayFromLocation(CAIActionNode* pNode)
{
    if (GetIsStunnedOrKnockedDown())
    {
        return ACTION_FAILED;
    }
    Vector vAway(0.0f, 0.0f, 0.0f);
    CArea* pArea = GetArea();
    if (!pArea)
    {
        return ACTION_FAILED;
    }
    vAway.m_fX = *(float*)&pNode->m_pParameter[0];
    vAway.m_fY = *(float*)&pNode->m_pParameter[1];
    vAway.m_fZ = *(float*)&pNode->m_pParameter[2];
    BOOL bRun = (int)pNode->m_pParameter[3];
    float fMoveAwayRange = *(float*)&pNode->m_pParameter[4];
    BOOL bStraightLine = (int)pNode->m_pParameter[5];
    int nMoveAnimation = -1;
    if (pNode->m_nNumParams >= 7)
    {
        nMoveAnimation = (int)pNode->m_pParameter[6];
    }
    if (magnitude(m_cPositional.m_vPosition - vAway) <= fMoveAwayRange)
    {
        Vector vDestination = pArea->ComputeAwayVector(m_cPositional.m_vPosition, vAway, fMoveAwayRange, GetPersonalSpace(), m_oidSelf.GetId());
        unsigned short nGroupId = pNode->m_nGroupActionId;
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->AddActionToFront(ACTION_CHECKMOVEAWAYFROMLOCATION, nGroupId, ACTION_PARAMETER_TYPE_FLOAT, &vAway.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vAway.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vAway.m_fZ, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fMoveAwayRange, ACTION_PARAMETER_TYPE_INT, &bStraightLine, ACTION_PARAMETER_TYPE_INT, &nMoveAnimation);
        }
        if (vDestination != m_cPositional.m_vPosition)
        {
            AddMoveToPointActionToFront(pNode->m_nGroupActionId, vDestination, OBJECT_INVALID, bRun, 0.0f, 0.0f, nMoveAnimation, -1);
        }
        AddPathfindingWaitActionToFront(pNode->m_nGroupActionId);
    }
    return ACTION_COMPLETE;
}

// PC 0x004D1850
int CCreature::AIActionCheckMoveAwayFromObject(CAIActionNode* pNode)
{
    if (GetIsStunnedOrKnockedDown())
    {
        return ACTION_FAILED;
    }
    unsigned long oidObject = (unsigned long)pNode->m_pParameter[0];
    BOOL bRun = (int)pNode->m_pParameter[1];
    float fMoveAwayRange = *(float*)&pNode->m_pParameter[2];
    int nRemainingChecks = (int)pNode->m_pParameter[3];
    int nMoveAnimation = -1;
    if (pNode->m_nNumParams >= 5)
    {
        nMoveAnimation = (int)pNode->m_pParameter[4];
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidObject), &pObject) == CObjectStorage::RC_SUCCESS)
    {
        Vector vFleeFrom = pObject->GetPosition();
        CArea* pArea = pObject->GetArea();
        BOOL bCancelled;
        do
        {
            bCancelled = FALSE;
            CExoLinkedList* pActionQueue = &GetCGameObject_AI()->m_lActionQueue;
            if (pActionQueue)
            {
                CAIActionNode* pAction = (CAIActionNode*)pActionQueue->GetHead();
                CExoLinkedListNode* pPos = pActionQueue->GetHeadPos();
                while (pAction && !bCancelled)
                {
                    if (pAction->m_nActionId == ACTION_CHECKMOVEAWAYFROMOBJECT)
                    {
                        if ((unsigned long)pAction->m_pParameter[0] == oidObject)
                        {
                            unsigned short nGroupId = pAction->m_nGroupActionId;
                            GetCGameObject_AI()->CancelAction(nGroupId);
                            bCancelled = TRUE;
                        }
                        else
                        {
                            pAction = (CAIActionNode*)pActionQueue->GetNext(pPos);
                        }
                    }
                    else
                    {
                        pAction = (CAIActionNode*)pActionQueue->GetNext(pPos);
                    }
                }
            }
        } while (bCancelled == TRUE);
        if (pArea == GetArea() && magnitude(m_cPositional.m_vPosition - vFleeFrom) <= fMoveAwayRange && nRemainingChecks >= 1)
        {
            nRemainingChecks--;
            Vector vDestination = pArea->ComputeAwayVector(m_cPositional.m_vPosition, vFleeFrom, fMoveAwayRange, GetPersonalSpace(), m_oidSelf.GetId());
            AddActionToFront(ACTION_CHECKMOVEAWAYFROMOBJECT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fMoveAwayRange, ACTION_PARAMETER_TYPE_INT, &nRemainingChecks, ACTION_PARAMETER_TYPE_INT, &nMoveAnimation);
            if (vDestination != m_cPositional.m_vPosition)
            {
                AddMoveToPointActionToFront(pNode->m_nGroupActionId, vDestination, OBJECT_INVALID, bRun, 0.0f, 0.0f, nMoveAnimation, -1);
            }
            AddPathfindingWaitActionToFront(pNode->m_nGroupActionId);
        }
        return ACTION_COMPLETE;
    }
    return ACTION_FAILED;
}

// PC 0x004D1B20
int CCreature::AIActionCheckMoveToObjectRadius(CAIActionNode* pNode)
{
    if (GetIsStunnedOrKnockedDown())
    {
        return ACTION_FAILED;
    }
    unsigned long oidObject = (unsigned long)pNode->m_pParameter[0];
    BOOL bRun = (int)pNode->m_pParameter[1];
    float fMoveRange = *(float*)&pNode->m_pParameter[2];
    float fRange = *(float*)&pNode->m_pParameter[3];
    BOOL bFollow = (int)pNode->m_pParameter[4];
    BOOL bNoLineOfSight = FALSE;
    if (pNode->m_nNumParams >= 6)
    {
        bNoLineOfSight = (int)pNode->m_pParameter[5];
    }
    int nTries = MOVE_TO_OBJECT_TRIES;
    if (pNode->m_nNumParams >= 7)
    {
        nTries = (int)pNode->m_pParameter[6];
    }
    int nMoveAnimation = -1;
    if (pNode->m_nNumParams >= 8)
    {
        nMoveAnimation = (int)pNode->m_pParameter[7];
    }
    Vector vUsePosition(0.0f, 0.0f, 0.0f);
    float fUseRange;
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidObject), &pObject) != CObjectStorage::RC_SUCCESS || !pObject)
    {
        return ACTION_FAILED;
    }
    GetUseRange(oidObject, vUsePosition, fUseRange);
    CArea* pArea = pObject->GetArea();
    if (!pArea || !GetArea())
    {
        return ACTION_FAILED;
    }
    BOOL bOtherArea = pArea != GetArea();
    BOOL bClear = TRUE;
    BOOL bInRange = GetIsInUseRange(oidObject, fRange - fUseRange, bNoLineOfSight, FALSE);
    if (pObject->GetId().GetObjectType() == OBJECT_TYPE_CREATURE)
    {
        if (fMoveRange < MOVE_TO_OBJECT_MIN_RANGE || fRange < MOVE_TO_OBJECT_MIN_RANGE)
        {
            return ACTION_FAILED;
        }
        Vector vStart(0.0f, 0.0f, 0.0f);
        Vector vEnd(0.0f, 0.0f, 0.0f);
        Vector vHit(0.0f, 0.0f, 0.0f);
        vStart = GetPosition();
        vStart.m_fZ += 1.0f;
        vEnd = pObject->AsCCreature()->GetPosition();
        vEnd.m_fZ += 1.0f;
        if (!GetArea()->ClearLineOfSight(vStart, vEnd, &vHit))
        {
            bClear = FALSE;
            fMoveRange *= 0.5f;
            fRange *= 0.5f;
        }
    }
    if (bOtherArea || !bInRange || !bClear)
    {
        if (nTries-- <= 0)
        {
            GetCGameObject_AI()->CancelAction(pNode->m_nGroupActionId);
            return ACTION_FAILED;
        }
        if (!AsCPlayerCreature() || (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
        {
            AddActionToFront(ACTION_CHECKMOVETOOBJECTRADIUS, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fMoveRange, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_INT, &bFollow, ACTION_PARAMETER_TYPE_INT, &bNoLineOfSight, ACTION_PARAMETER_TYPE_INT, &nTries, ACTION_PARAMETER_TYPE_INT, &nMoveAnimation);
            AddMoveToPointActionToFront(pNode->m_nGroupActionId, vUsePosition, oidObject, bRun, fMoveRange, 0.0f, nMoveAnimation, -1);
            AddPathfindingWaitActionToFront(pNode->m_nGroupActionId);
        }
    }
    return ACTION_COMPLETE;
}

// PC 0x004D3330
int CCreature::AIActionJumpToObject(CAIActionNode* pNode)
{
    unsigned long oidObject = (unsigned long)pNode->m_pParameter[0];
    BOOL bTestCreatures = TRUE;
    if (pNode->m_nNumParams > 1)
    {
        bTestCreatures = (int)pNode->m_pParameter[1];
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidObject));
    if (!pObject)
    {
        return ACTION_FAILED;
    }
    CArea* pArea = pObject->GetArea();
    if (!pArea || pArea != g_pAppBase->GetCampaign()->GetActiveArea())
    {
        return ACTION_FAILED;
    }
    Vector vSafe(0.0f, 0.0f, 0.0f);
    Vector vPoint;
    Vector vOrientation;
    switch (pObject->m_oidSelf.GetObjectType())
    {
    case OBJECT_TYPE_PLACEABLE:
    {
        CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
        vPoint = pPlaceable->GetNearestWalkTo(pPlaceable->GetPosition() - pPlaceable->GetOrientation())->m_vPosition;
        vPoint = vPoint - pPlaceable->m_cPositional.m_vOrientation * JUMP_PLACEABLE_DISTANCE;
        vOrientation = normalize(vPoint - pPlaceable->m_cPositional.m_vPosition);
        break;
    }
    case OBJECT_TYPE_WAYPOINT:
    {
        vPoint = pObject->GetPosition();
        vOrientation = pObject->GetOrientation();
        break;
    }
    default:
    {
        vPoint = pObject->GetPosition();
        vOrientation = normalize(pObject->GetPosition() - vPoint);
        break;
    }
    }
    SetPauseAnimation(FALSE);
    CWalkHitInfo cHitInfo;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_WALKABLE;
    vSafe = vPoint;
    if (CheckHexGrid() && pArea->ComputeSafeLocation(vPoint, 20.0f, &m_cPathInfo, bTestCreatures, &vSafe, &cHitInfo, TRUE, TRUE, TRUE) != TRUE)
    {
        g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Jumping To Point:Cannot find safe point\n");
        return ACTION_FAILED;
    }
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Jumping To Point:Found safe point at %f %f\n", vSafe.m_fX, vSafe.m_fY);
    BOOL bSafe = TRUE;
    if (GetCombatState() && m_pCombatAI->GetIsMoving(FALSE) && !IsPointInActiveCombatAreas(vSafe))
    {
        bSafe = FALSE;
        GetCombatAnimation()->Reset(FALSE, FALSE);
    }
    if (bSafe)
    {
        SetOrientation(vOrientation, TRUE, FALSE, 360.0f);
        SetPositionFar(vSafe, TRUE);
        if (GetCombatState() && m_pCombatAI->GetIsMoving(FALSE))
        {
            GetCGameObject_VisualEffects()->Create(JUMP_VISUAL_EFFECT, TRUE, EFFECT_LOD_HIGH, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
            if (GetAnimBase())
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
                if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
                }
                GetAnimBase()->FadeAlpha(1.0f, 3.0f);
            }
        }
        UpdateSubareasOnJumpPosition(vSafe, pArea->m_oidSelf);
        int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
        float fDelay = 0.75f;
        AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
        return ACTION_COMPLETE;
    }
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Jumping To Point:Cannot find safe point\n");
    return ACTION_FAILED;
}

// PC 0x004D38C0
int CCreature::AIActionJumpToPoint(CAIActionNode* pNode)
{
    float fOrientationX = m_cPositional.m_vOrientation.m_fX;
    float fOrientationY = m_cPositional.m_vOrientation.m_fY;
    BOOL bIgnoreCreatures = FALSE;
    BOOL bSkipCombatCheck = FALSE;
    BOOL bTestCreatures = TRUE;
    float fRange = 3.0f;
    float fX = *(float*)&pNode->m_pParameter[0];
    float fY = *(float*)&pNode->m_pParameter[1];
    float fZ = *(float*)&pNode->m_pParameter[2];
    if (pNode->m_nNumParams >= 5)
    {
        bTestCreatures = (int)pNode->m_pParameter[4];
    }
    if (pNode->m_nNumParams >= 6)
    {
        fRange = *(float*)&pNode->m_pParameter[5];
    }
    if (pNode->m_nNumParams >= 7)
    {
        fOrientationX = *(float*)&pNode->m_pParameter[6];
        fOrientationY = *(float*)&pNode->m_pParameter[7];
    }
    if (pNode->m_nNumParams >= 9)
    {
        bIgnoreCreatures = (int)pNode->m_pParameter[8];
    }
    if (pNode->m_nNumParams >= 10)
    {
        bSkipCombatCheck = (int)pNode->m_pParameter[9];
    }
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (!pArea || GetArea() != pArea)
    {
        return ACTION_FAILED;
    }
    g_pAppBase->GetCampaign()->GetPathEngine()->ResetCreatureCosts();
    g_pAppBase->GetCampaign()->GetPathEngine()->ClearPathInfo(&m_cPathInfo);
    SetPauseAnimation(FALSE);
    Vector vSafe(fX, fY, fZ);
    if (AsCPlayerCreature())
    {
        AsCPlayerCreature()->m_bIgnoreCreatures = bIgnoreCreatures;
    }
    CWalkHitInfo cHitInfo;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_WALKABLE;
    if (CheckHexGrid() && pArea->ComputeSafeLocation(Vector(fX, fY, fZ), fRange, &m_cPathInfo, bTestCreatures != FALSE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE) != TRUE)
    {
        if (AsCPlayerCreature())
        {
            AsCPlayerCreature()->m_bIgnoreCreatures = FALSE;
        }
        g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Jumping To Point:Cannot find safe point\n");
        return ACTION_FAILED;
    }
    if (AsCPlayerCreature())
    {
        AsCPlayerCreature()->m_bIgnoreCreatures = FALSE;
    }
    CExoDebug* pExoDebug = g_pExoBase->GetExoDebug();
    pExoDebug->m_sLogString.DummyFormat("Jumping To Point: %s found safe point at %f %f\n", m_sTag.CStr(), vSafe.m_fX, vSafe.m_fY);
    BOOL bSafe = TRUE;
    if (GetCombatState() && bSkipCombatCheck && !IsPointInActiveCombatAreas(vSafe))
    {
        bSafe = FALSE;
        GetCombatAnimation()->Reset(FALSE, FALSE);
    }
    if (bSafe)
    {
        if (fOrientationX == FLT_MAX || fOrientationY == FLT_MAX)
        {
            Vector vDirection(vSafe.m_fX - m_cPositional.m_vPosition.m_fX, vSafe.m_fY - m_cPositional.m_vPosition.m_fY, 0.0f);
            vDirection.Normalize();
            fOrientationX = vDirection.m_fX;
            fOrientationY = vDirection.m_fY;
        }
        SetPositionFar(vSafe, TRUE);
        if (GetCombatState() && m_pCombatAI->GetIsMoving(TRUE))
        {
            GetCGameObject_VisualEffects()->Create(JUMP_VISUAL_EFFECT, TRUE, EFFECT_LOD_HIGH, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
            if (GetAnimBase())
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
                if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
                }
                GetAnimBase()->FadeAlpha(1.0f, 3.0f);
            }
        }
        UpdateSubareasOnJumpPosition(vSafe, pArea->m_oidSelf);
        SetOrientation(normalize(Vector(fOrientationX, fOrientationY, 0.0f)), TRUE, FALSE, 360.0f);
        int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
        float fDelay = 0.75f;
        AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
        return ACTION_COMPLETE;
    }
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Jumping To Point:Cannot find safe point\n");
    return ACTION_FAILED;
}

// PC 0x004D1EC0
int CCreature::AIActionPushbackToPoint(CAIActionNode* pNode)
{
    int nResult = ACTION_COMPLETE;
    BOOL bKnockedDown = GetIsStunnedOrKnockedDown() && GetKnockbackInfo()->m_nGetUpType != GETUP_TYPE_BACK && GetKnockbackInfo()->m_nGetUpType != GETUP_TYPE_FRONT;
    if (bKnockedDown)
    {
        return nResult;
    }
    Vector vPoint;
    vPoint.m_fX = *(float*)&pNode->m_pParameter[0];
    vPoint.m_fY = *(float*)&pNode->m_pParameter[1];
    vPoint.m_fZ = *(float*)&pNode->m_pParameter[2];
    float fSpeed = *(float*)&pNode->m_pParameter[3];
    int nGetUpAnimation = GetKnockbackInfo()->m_nGetUpAnimation;
    if (nGetUpAnimation != -1 && !m_pCombatAnimation->IsAnimationPlaying())
    {
        nResult = ACTION_COMPLETE;
    }
    else
    {
        Vector vPosition(0.0f, 0.0f, 0.0f);
        float fFrameTime = g_pAppBase->GetFrameTime();
        if (fFrameTime >= PUSHBACK_MAX_FRAME_TIME)
        {
            fFrameTime = PUSHBACK_FRAME_TIME;
        }
        Vector vStart = m_cPositional.m_vPosition;
        float fDistance = fFrameTime * fSpeed;
        CAurObject* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
        if (pModel)
        {
            char* sAnimation;
            float fTime;
            float fLength;
            int nFlags;
            float fScale;
            if (g_pAppBase->GetFocusCreature() != CObjectId::INVALID_OID && pModel->GetCurrentAnimationState(&sAnimation, &fTime, &fLength, &nFlags, &fScale))
            {
                fDistance = GetTimeFactor() * fScale * fDistance;
            }
        }
        if (GetStatus(STATUS_HELPLESS))
        {
            if (g_pAppBase->GetFocusCreature() == CObjectId::INVALID_OID)
            {
                fDistance = fFrameTime * fSpeed;
            }
            else
            {
                fDistance = m_cFocus.GetTimeFactor() * fFrameTime * fSpeed;
            }
        }
        vPosition = m_cPositional.m_vPosition + fastnormalize(vPoint - m_cPositional.m_vPosition) * fDistance;
        if (!SetPrecalculatedPosition(vPosition, NULL))
        {
            nResult = ACTION_FAILED;
        }
        else
        {
            float fMoved = fastmag(vStart - m_cPositional.m_vPosition);
            float fMinDistance = fDistance - fDistance * PUSHBACK_BLOCKED_PART;
            if (fMoved < fMinDistance)
            {
                nResult = ACTION_FAILED;
            }
            else
            {
                Vector vDirection = GetKnockbackInfo()->m_vDirection;
                vPosition = vPoint - m_cPositional.m_vPosition;
                if (vPosition * vPosition < PUSHBACK_REACHED_DISTANCE || vDirection * vPosition < 0.0f)
                {
                    nResult = ACTION_COMPLETE;
                }
                else
                {
                    nResult = ACTION_IN_PROGRESS;
                }
            }
        }
    }
    if (nResult == ACTION_COMPLETE || nResult == ACTION_FAILED)
    {
        if (nResult == ACTION_FAILED && GetKnockbackInfo()->m_nGetUpType == GETUP_TYPE_BACK && !GetIsStunnedOrKnockedDown() && GetHealth() > 0.0f)
        {
            CCrustEffect::Create(PUSHBACK_CRUST_EFFECT, m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
            m_pCombatAnimation->ResetExcludingMeta(TRUE, FALSE);
            GetKnockbackInfo()->SetMoving(FALSE);
            m_pCombatAnimation->FinishKnockdownAnimation();
            float fMoved = fastmag(m_cPositional.m_vPosition - GetKnockbackInfo()->m_vStartPosition);
            if (fMoved <= PUSHBACK_WALL_DISTANCE)
            {
                if (GetKnockbackInfo()->GetWallFactor() > 1.0f || (GetKnockbackInfo()->GetWallFactor() <= 1.0f && fMoved <= GetKnockbackInfo()->GetWallFactor() * 0.2f))
                {
                    GetKnockbackInfo()->m_bMoving = TRUE;
                }
            }
        }
        SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, -1, 2.0f);
        SetStatus(STATUS_DAMAGE_REACTION, FALSE, -1, 2.0f);
        if (GetKnockbackInfo()->m_nGetUpType == GETUP_TYPE_NONE)
        {
            CCrustEffect::Finish(m_oidSelf, PUSHBACK_CRUST_EFFECT, FALSE);
        }
    }
    return nResult;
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

// PC 0x004D2390
int CCreature::AIActionMoveToPoint(CAIActionNode* pNode)
{
    int nResult;
    Vector vPosition(0.0f, 0.0f, 0.0f);
    CGameObject* pTarget = NULL;
    float fRange = 0.0f;
    int nMoveFlags = 0;
    float fTimeout = 0.0f;
    unsigned long oidTarget = OBJECT_INVALID;
    unsigned long nMaxNodes = 0xFFFFFFFF;
    int nStraightLine = -1;
    Vector vDelta;
    int nAnimation = -1;
    CPathEngine* pPathEngine = g_pAppBase->GetCampaign()->m_pPathEngine;
    CGrid* pGrid = g_pAppBase->GetCampaign()->GetActiveArea()->GetGrid();

    if (!GetIsStunnedOrKnockedDown())
    {
        if (pNode->m_nNumParams >= 3)
        {
            memcpy(&vPosition.m_fX, &pNode->m_pParameter[0], sizeof(float));
            memcpy(&vPosition.m_fY, &pNode->m_pParameter[1], sizeof(float));
            memcpy(&vPosition.m_fZ, &pNode->m_pParameter[2], sizeof(float));
            if (pNode->m_nNumParams >= 4)
            {
                oidTarget = (unsigned long)pNode->m_pParameter[3];
            }
            else
            {
                oidTarget = OBJECT_INVALID;
            }
            if (oidTarget != OBJECT_INVALID)
            {
                pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
                if (pTarget && pTarget->AsCArtPlaceable())
                {
                    CWalkToPoint* pWalkTo = pTarget->AsCArtPlaceable()->GetNearestWalkTo(m_cPositional.m_vPosition);
                    if (pWalkTo)
                    {
                        Vector vPlaceable = pTarget->AsCArtPlaceable()->m_cPositional.m_vPosition;
                        vPosition = pWalkTo->GetWorldPosition(vPlaceable, pTarget->AsCArtPlaceable()->GetAuroraOrientation());
                    }
                    else
                    {
                        vPosition = pTarget->AsCArtPlaceable()->m_cPositional.m_vPosition;
                    }
                }
            }
            nMoveFlags = (pNode->m_nNumParams >= 5 ? (int)pNode->m_pParameter[4] : 0) & MOVE_TO_POINT_FLAGS;
            if (pNode->m_nNumParams >= 6)
            {
                memcpy(&fRange, &pNode->m_pParameter[5], sizeof(float));
            }
            else
            {
                fRange = 0.0f;
            }
            if (pNode->m_nNumParams >= 7)
            {
                memcpy(&fTimeout, &pNode->m_pParameter[6], sizeof(float));
            }
            else
            {
                fTimeout = 0.0f;
            }
            if (pNode->m_nNumParams >= 8)
            {
                nAnimation = (int)pNode->m_pParameter[7];
            }
            if (pNode->m_nNumParams >= 9)
            {
                nStraightLine = (int)pNode->m_pParameter[8];
            }

            if (fTimeout > 0.0f)
            {
                g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("ForceMoveTo %s\n", m_sTag.CStr());
                if (!AsCPlayerCreature() || (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
                {
                    CForcedAction* pForcedAction = new CForcedAction;
                    pForcedAction->m_nGroupId = pNode->m_nGroupActionId;
                    pForcedAction->m_nActionId = ACTION_MOVETOPOINT;
                    CArea* pArea = GetArea();
                    Vector vTargetLocation = vPosition;
                    pForcedAction->m_oidTargetArea = pArea->m_oidSelf.m_nId;
                    pForcedAction->m_vTargetLocation = vTargetLocation;
                    pForcedAction->m_oidTargetObject = oidTarget;
                    unsigned long nTimeFromNow = g_pAppBase->GetWorldTimer()->GetTimeOfDayFromSeconds(fTimeout);
                    unsigned long nDaysFromNow = g_pAppBase->GetWorldTimer()->GetCalendarDayFromSeconds(fTimeout);
                    g_pAppBase->GetAIMaster()->AddEventDeltaTime(nDaysFromNow, nTimeFromNow, m_oidSelf, m_oidSelf, CAIMaster::EVENT_FORCED_ACTION, pForcedAction);
                    AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidTarget, nMoveFlags, fRange, -fTimeout, nAnimation, nStraightLine);
                    return ACTION_COMPLETE;
                }
                return ACTION_COMPLETE;
            }
            vDelta = m_cPositional.m_vPosition - vPosition;
            if (vDelta * vDelta > fRange * fRange)
            {
                unsigned long nStartCell = pGrid->GetCellAtPoint(m_cPositional.m_vPosition.m_fX, m_cPositional.m_vPosition.m_fY, FALSE);
                unsigned long nEndCell = pGrid->GetCellAtPoint(vPosition.m_fX, vPosition.m_fY, FALSE);
                if (nStartCell != GRID_CELL_INVALID && nEndCell != GRID_CELL_INVALID)
                {
                    if (pTarget && pTarget->AsCCreature())
                    {
                        Vector vTarget = pTarget->GetCGameObject_Positional()->m_vPosition;
                        unsigned long nTargetCell = pGrid->GetCellAtPoint(vTarget.m_fX, vTarget.m_fY, FALSE);
                        if (nTargetCell != nEndCell)
                        {
                            // The target has left its place: go to where it is now when the old place lies too far from it
                            if (pGrid->EstimateCost(nTargetCell, nEndCell) * 4 > pGrid->EstimateCost(nStartCell, nEndCell))
                            {
                                pPathEngine->ResetCreatureCosts();
                                pPathEngine->ClearPathInfo(&m_cPathInfo);
                                memcpy(&pNode->m_pParameter[0], &vTarget.m_fX, sizeof(float));
                                memcpy(&pNode->m_pParameter[1], &vTarget.m_fY, sizeof(float));
                                memcpy(&pNode->m_pParameter[2], &vTarget.m_fZ, sizeof(float));
                                nEndCell = nTargetCell;
                            }
                        }
                    }
                    if (!m_cPathInfo.m_bInitialised)
                    {
                        if (CheckHexGrid() && (pGrid->m_pCosts[nStartCell] == PATH_COST_INVALID || pGrid->m_pCosts[nStartCell] == PATH_COST_BLOCKED) &&
                            (!pGrid->IsNeighbour(nStartCell, nEndCell) || pGrid->m_pCosts[nEndCell] == PATH_COST_CREATURE))
                        {
                            // The creature stands on a blocked cell: first go to the nearest open neighbour
                            float fNearest = FLT_MAX;
                            unsigned long nNearestCell = GRID_CELL_INVALID;
                            int nFlags = 0;
                            float fJumpRange = MOVE_TO_POINT_JUMP_RANGE;
                            Vector vStart = vPosition;
                            vStart.m_fZ = 0.0f;
                            AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidTarget, nMoveFlags, fRange, fTimeout, nAnimation, nStraightLine);
                            for (int i = 0; i < GRID_CELL_NEIGHBOURS; i++)
                            {
                                unsigned long nCell = pGrid->GetNeighbourOfCell(nStartCell, i);
                                if (nCell != GRID_CELL_INVALID && pGrid->m_pCosts[nCell] != PATH_COST_INVALID && pGrid->m_pCosts[nCell] != PATH_COST_BLOCKED && pGrid->m_pCosts[nCell] != PATH_COST_CREATURE)
                                {
                                    float fDistance = magnitude(pGrid->GetCenterOfCell(nCell) - vStart);
                                    if (fDistance < fNearest)
                                    {
                                        fNearest = fDistance;
                                        nNearestCell = nCell;
                                    }
                                }
                            }
                            if (nNearestCell != GRID_CELL_INVALID)
                            {
                                vPosition = pGrid->GetCenterOfCell(nNearestCell);
                                vPosition.m_fZ = GetArea()->ComputeHeight(vPosition, TRUE, FALSE);
                                AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, OBJECT_INVALID, nMoveFlags, MOVE_TO_POINT_NEIGHBOUR_RANGE, fTimeout, nAnimation, nStraightLine);
                                return ACTION_COMPLETE;
                            }
                            else
                            {
                                float fOrientationX = FLT_MAX;
                                float fOrientationY = FLT_MAX;
                                BOOL bTestCreatures = TRUE;
                                CArea* pArea = GetArea();
                                AddActionToFront(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &m_cPositional.m_vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &m_cPositional.m_vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &m_cPositional.m_vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &pArea->m_oidSelf, ACTION_PARAMETER_TYPE_INT, &nFlags, ACTION_PARAMETER_TYPE_FLOAT, &fJumpRange, ACTION_PARAMETER_TYPE_FLOAT, &fOrientationX, ACTION_PARAMETER_TYPE_FLOAT, &fOrientationY, ACTION_PARAMETER_TYPE_INT, &bTestCreatures);
                                return ACTION_COMPLETE;
                            }
                        }
                        if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && GetIsHenchman())
                        {
                            nMaxNodes = PATH_MAX_NODES_HENCHMAN;
                        }
                        if (pPathEngine->InitPathInfo(nStartCell, nEndCell, vPosition, oidTarget, &m_cPathInfo, nMaxNodes, nStraightLine))
                        {
                            m_nPathStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
                            if (pPathEngine->FindPath(&m_cPathInfo) == PATHFIND_SUCCESS)
                            {
                                m_nPathUpdates = 0;
                                nResult = WalkUpdateLocation();
                                if (m_nTurnAnimation == TURN_ANIMATION_NONE)
                                {
                                    if (nAnimation >= 0)
                                    {
                                        SetAnimation(nAnimation, 1.0f, 0, 0.0f, NULL);
                                    }
                                    else
                                    {
                                        switch (nMoveFlags)
                                        {
                                        default:
                                            SetWalkAnimation();
                                            break;
                                        case MOVE_TO_POINT_SLOW_RUN:
                                            SetAnimation(ANIMATION_SLOW_RUN, 1.0f, 0, 0.0f, NULL);
                                            break;
                                        case MOVE_TO_POINT_WALK_FAST:
                                            SetAnimation(ANIMATION_WALK_FAST, 1.0f, 0, 0.0f, NULL);
                                            break;
                                        case MOVE_TO_POINT_RUN:
                                            SetAnimation(ANIMATION_RUN, 1.0f, 0, 0.0f, NULL);
                                            break;
                                        }
                                    }
                                }
                            }
                            else
                            {
                                g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
                                nResult = ACTION_FAILED;
                            }
                        }
                        else
                        {
                            nResult = ACTION_FAILED;
                        }
                    }
                    else
                    {
                        m_nPathUpdates++;
                        nResult = WalkUpdateLocation();
                        if (m_nTurnAnimation == TURN_ANIMATION_NONE)
                        {
                            if (nAnimation >= 0)
                            {
                                SetAnimation(nAnimation, 1.0f, 0, 0.0f, NULL);
                            }
                            else
                            {
                                switch (nMoveFlags)
                                {
                                default:
                                    SetWalkAnimation();
                                    break;
                                case MOVE_TO_POINT_SLOW_RUN:
                                    SetAnimation(ANIMATION_SLOW_RUN, 1.0f, 0, 0.0f, NULL);
                                    break;
                                case MOVE_TO_POINT_WALK_FAST:
                                    SetAnimation(ANIMATION_WALK_FAST, 1.0f, 0, 0.0f, NULL);
                                    break;
                                case MOVE_TO_POINT_RUN:
                                    SetAnimation(ANIMATION_RUN, 1.0f, 0, 0.0f, NULL);
                                    break;
                                }
                            }
                        }
                    }
                }
                else
                {
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CCreature::AIActionMoveToPoint(): Source or destination hex is NULL. Is the grid properly loaded?");
                    nResult = ACTION_FAILED;
                }
            }
            else
            {
                nResult = ACTION_COMPLETE;
            }
        }
        else
        {
            nResult = ACTION_FAILED;
        }
    }
    else
    {
        nResult = ACTION_FAILED;
    }
    if (nResult != ACTION_IN_PROGRESS)
    {
        m_fAnimationSpeedRate = 0.0f;
        SetPauseAnimation(FALSE);
        pPathEngine->ResetCreatureCosts();
        pPathEngine->ClearPathInfo(&m_cPathInfo);
        if (fTimeout < 0.0f && nResult == ACTION_FAILED)
        {
            int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
            float fDelay;
            if (m_nCombatState)
            {
                fDelay = (g_pExoBase->GetExoRand()->Rand() % 11) / 10.0f;
            }
            else
            {
                fDelay = (g_pExoBase->GetExoRand()->Rand() % 21) / 10.0f + 0.5f;
            }
            g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("ForceMoveTo failed %s is waiting %f then trying again\n", m_sTag.CStr(), fDelay);
            if (pTarget && pTarget->AsCCreature())
            {
                vPosition = pTarget->GetPosition();
            }
            vDelta = m_cPositional.m_vPosition - vPosition;
            if (vDelta * vDelta > fRange * fRange)
            {
                AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidTarget, nMoveFlags, fRange, -1.0f, nAnimation, nStraightLine);
                AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
            }
            nResult = ACTION_COMPLETE;
        }
        else if (m_nCombatState && nResult == ACTION_FAILED && fTimeout == 0.0f && !GetStatus(STATUS_REFLEXIVE_MOVE) && !GetIsNeutral() &&
                 (m_pCombatAI->GetIsMoving(TRUE) || m_nCutsceneMove != -1))
        {
            int nFlags = 0;
            Vector vOrientation = m_cPositional.m_vOrientation;
            BOOL bTestCreatures = FALSE;
            BOOL bVisualEffect = TRUE;
            CArea* pArea = GetArea();
            AddActionToFront(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &pArea->m_oidSelf, ACTION_PARAMETER_TYPE_INT, &nFlags, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fY, ACTION_PARAMETER_TYPE_INT, &bTestCreatures, ACTION_PARAMETER_TYPE_INT, &bVisualEffect);
            return ACTION_COMPLETE;
        }
    }
    return nResult;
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

// Dead code: not in the PC executable
char* gotopc(char* sArguments)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetObjectByTag(sArguments, (unsigned int)-1, OBJECT_TYPE_CREATURE);
    if (pObject)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature)
        {
            vPosition = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition;
            if (pCreature->GetCGameObject_AI())
            {
                pCreature->GetCGameObject_AI()->AddAction(ACTION_MOVETOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ);
            }
            safesprintf(g_sConsoleBuffer, CONSOLE_BUFFER_SIZE, "Success.");
        }
        else
        {
            safesprintf(g_sConsoleBuffer, CONSOLE_BUFFER_SIZE, "%s:%d: Object \"%s\" is not a creature.", __FILE__, __LINE__, sArguments);
        }
    }
    else
    {
        safesprintf(g_sConsoleBuffer, CONSOLE_BUFFER_SIZE, "%s:%d: Could not find object \"%s\".", __FILE__, __LINE__, sArguments);
    }
    return g_sConsoleBuffer;
}

//
//
//
//
//

// Dead code: not in the PC executable
char* gototag(char* sArguments)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetObjectByTag(sArguments, (unsigned int)-1, OBJECT_TYPE_CREATURE);
    if (pObject)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature)
        {
            vPosition = pCreature->m_cPositional.m_vPosition;
            CCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer->GetCGameObject_AI())
            {
                pPlayer->GetCGameObject_AI()->AddAction(ACTION_MOVETOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ);
            }
            safesprintf(g_sConsoleBuffer, CONSOLE_BUFFER_SIZE, "Success.");
        }
        else
        {
            safesprintf(g_sConsoleBuffer, CONSOLE_BUFFER_SIZE, "%s:%d: Object \"%s\" is not a creature.", __FILE__, __LINE__, sArguments);
        }
    }
    else
    {
        safesprintf(g_sConsoleBuffer, CONSOLE_BUFFER_SIZE, "%s:%d: Could not find object \"%s\".", __FILE__, __LINE__, sArguments);
    }
    return g_sConsoleBuffer;
}

// PC 0x004D3E10
int CCreature::AIActionRandomWalk(CAIActionNode* pNode)
{
    float fDelay = 3.0f;
    float fX = *(float*)&pNode->m_pParameter[0];
    float fY = *(float*)&pNode->m_pParameter[1];
    float fZ = *(float*)&pNode->m_pParameter[2];
    unsigned long oidArea = (unsigned long)pNode->m_pParameter[3];
    int nRange = (int)pNode->m_pParameter[4];
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidArea);
    if (!pObject || !pObject->AsCArea())
    {
        return ACTION_FAILED;
    }
    CArea* pArea = pObject->AsCArea();
    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->ClearAllActions();
    }
    if (GetCGameObject_AI()->m_nAILevel > -1)
    {
        int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
        AddActionToFront(ACTION_RANDOMWALK, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fX, ACTION_PARAMETER_TYPE_FLOAT, &fY, ACTION_PARAMETER_TYPE_FLOAT, &fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nRange);
        AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
        Vector vDestination(fX, fY, 0.0f);
        Vector vDirection(0.0f, 0.0f, 0.0f);
        vDestination.m_fX += g_pExoBase->GetExoRand()->Rand() % (2 * nRange + 1) - nRange;
        vDestination.m_fY += g_pExoBase->GetExoRand()->Rand() % (2 * nRange + 1) - nRange;
        vDestination.m_fZ = pArea->ComputeHeight(vDestination, FALSE, FALSE);
        vDirection = vDestination - m_cPositional.m_vPosition;
        float fDistance = magnitude(vDirection);
        vDirection = normalize(vDirection);
        CGrid* pGrid = pArea->GetGrid();
        if (pGrid)
        {
            CWalkHitInfo cHitInfo;
            BOOL bWalkable = g_pAppBase->GetCampaign()->GetPathEngine()->IsLineWalkable(m_cPositional.m_vPosition, vDestination, &m_cPathInfo, 1, OBJECT_INVALID);
            while (!bWalkable)
            {
                fDistance *= RANDOM_WALK_SHORTEN;
                if (fDistance < RANDOM_WALK_MIN_DISTANCE)
                {
                    return ACTION_COMPLETE;
                }
                vDestination = m_cPositional.m_vPosition + vDirection * fDistance;
                bWalkable = g_pAppBase->GetCampaign()->GetPathEngine()->IsLineWalkable(m_cPositional.m_vPosition, vDestination, &m_cPathInfo, 1, OBJECT_INVALID);
            }
            AddMoveToPointActionToFront(pNode->m_nGroupActionId, vDestination, OBJECT_INVALID, FALSE, 0.0f, 0.0f, -1, -1);
        }
    }
    else
    {
        int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
        fDelay = 15.0f;
        AddActionToFront(ACTION_RANDOMWALK, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fX, ACTION_PARAMETER_TYPE_FLOAT, &fY, ACTION_PARAMETER_TYPE_FLOAT, &fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nRange);
        AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
    }
    return ACTION_COMPLETE;
}

// PC 0x004D2FF0
int CCreature::AIActionFollowCreature(CAIActionNode* pNode)
{
    BOOL bFollow = TRUE;
    float fDistance = 0.0f;
    int nMoveAnimation = 0;
    float fDelay = 1.0f;
    unsigned long oidTarget = (unsigned long)pNode->m_pParameter[0];
    BOOL bRun = (int)pNode->m_pParameter[1];
    if (pNode->m_nNumParams >= 3)
    {
        fDistance = *(float*)&pNode->m_pParameter[2];
    }
    float fMoveRange = fDistance;
    if (pNode->m_nNumParams >= 4)
    {
        nMoveAnimation = (int)pNode->m_pParameter[3];
    }
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidTarget));
    if (pTarget && pTarget->AsCCreature())
    {
        Vector vTarget = pTarget->AsCCreature()->m_cPositional.m_vPosition;
        int nSemaphores = PATHFINDING_WAIT_SEMAPHORES;
        if (!AsCPlayerCreature() || (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
        {
            AddActionToFront(ACTION_FOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fDistance, ACTION_PARAMETER_TYPE_INT, &nMoveAnimation);
            AddActionToFront(ACTION_WAIT, ACTION_GROUP_LAST, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
            AddActionToFront(ACTION_CHECKMOVETOOBJECTRADIUS, ACTION_GROUP_LAST, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fMoveRange, ACTION_PARAMETER_TYPE_FLOAT, &fDistance, ACTION_PARAMETER_TYPE_INT, &bFollow);
            AddMoveToPointActionToFront(ACTION_GROUP_LAST, vTarget, oidTarget, bRun, fMoveRange, FOLLOW_TIMEOUT, -1, -1);
        }
        return ACTION_COMPLETE;
    }
    return ACTION_FAILED;
}

// PC 0x004D3240
int CCreature::AIActionCheckFollowCreature(CAIActionNode* pNode)
{
    unsigned long oidTarget = (unsigned long)pNode->m_pParameter[0];
    int nPosition = (int)pNode->m_pParameter[1];
    float fDistance = *(float*)&pNode->m_pParameter[2];
    BOOL bRun = (int)pNode->m_pParameter[3];
    AddActionToFront(ACTION_CHECKFOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &nPosition, ACTION_PARAMETER_TYPE_FLOAT, &fDistance, ACTION_PARAMETER_TYPE_INT, &bRun);
    AddActionToFront(ACTION_FOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &nPosition, ACTION_PARAMETER_TYPE_FLOAT, &fDistance, ACTION_PARAMETER_TYPE_INT, &bRun);
    return ACTION_COMPLETE;
}

char* JumpToPoint(char* sArguments)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    int nArea;
    CArea* pArea;
    BOOL bRun;
    int nCount = sscanf(sArguments, "%f %f %d", &vPosition.m_fX, &vPosition.m_fY, &nArea);
    if (nCount != 2 && nCount != 3)
    {
        return "Usage: JumpToPoint x y nArea   (nArea is optional)";
    }
    if (nCount == 2)
    {
        pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    }
    else
    {
        pArea = g_pAppBase->GetCampaign()->GetArea(nArea);
    }
    if (!pArea)
    {
        return "Area not active";
    }
    unsigned long oidArea = pArea->GetId().GetId();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    bRun = TRUE;
    if (pPlayer->GetCGameObject_AI())
    {
        pPlayer->GetCGameObject_AI()->AddAction(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &bRun);
    }
    return "ok";
}

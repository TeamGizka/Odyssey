///////////////////////////////////////////////////////////////////////////////
//  ccombat.cpp
//
//  The combat system of the game: input, styles, collision and the choice of
//  the player's target.
///////////////////////////////////////////////////////////////////////////////

#include "ccombat.h"
#include "crules.h"
#include "artplaceable.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccombatanimation.h"
#include "ccombatcd.h"
#include "ccombatinput.h"
#include "ccombatstyles.h"
#include "ccutscenemoves.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ctrigger.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "ccombatadvanimqueue.h"
#include "ccameracombat.h"
#include "ccollisionmesh.h"
#include "ccreatureappearance.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurbehavior.h"
#include <math.h>

#define COMBAT_STATE_NONE               0
#define COMBAT_STATE_FIGHTING           1
#define COMBAT_STATE_IN_AREA            2

#define ARTPLACEABLE_STATE_DESTROYED    2

// The animations a style stands ready with
#define TWODA_READYANIMATIONS       138

// The choice of the next target: how many are compared, how far they may be, and the angle that counts as the same direction
extern int WindowActive;
int g_bDisplaySoundSet = FALSE;
int g_bDisplayProbabilities = FALSE;
#define MAX_COMBAT_TARGETS          30
#define MIN_CLOSE_TARGETS           3
#define TARGET_CHANGE_DELAY         30
#define TARGET_RANGE_CLOSE          6.0f
#define TARGET_RANGE_WIDE           20.0f
#define TARGET_ANGLE_TOLERANCE      DEG_TO_RAD
#define TARGET_ANGLE_LIMIT          (359.0f * DEG_TO_RAD)
///////////////////////////////////////////////////////////////////////////////
//  CCombatTargetInfo
//  A target the player can change to and where it stands (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatTargetInfo
{
public:
    CCombatTargetInfo() : m_vPosition(0.0f, 0.0f, 0.0f) {}

    CObjectId GetTarget() { return m_oidTarget; }

    CObjectId m_oidTarget;                  // +0
    Vector m_vPosition;                     // +4
};

// PC 0x004358C0
CCombat::CCombat()
{
    m_bSignalBlockBroken = FALSE;
    m_nReserved4 = 0;
    m_nReserved0 = 0;
    m_pCombatInput = new CCombatInput(this);
    m_pCombatStyles = new CCombatStyles(this);
    m_pCombatCD = new CCombatCD(this);
    m_pCutsceneMoveSystem = new CCutsceneMoveSystem();
    m_nReserved36 = 0;
    m_cProbabilityModifiers.LoadProbabilityModifiers();
}

// PC 0x004336C0
void CCombat::Update()
{
    if (g_pAppBase->IsPlayerInCombatState())
    {
        m_pCombatInput->Update();
    }
    m_pCombatCD->Update();
}

// PC 0x004336F0
void CCombat::ResetCombatSystem()
{
    m_pCombatInput->Reset();
    m_pCombatStyles->Reset();
}

// PC 0x00434430
void CCombat::CombatCameraUpdate()
{
    CGameObject* pNearest = NULL;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
    float fNearest = TARGET_RANGE_WIDE * TARGET_RANGE_WIDE;
    if (WindowActive && CheckSelectNewTarget())
    {
        unsigned int nPass = 0;
        unsigned int nCount = 0;
        int bFound = FALSE;
        CObjectId* pList = NULL;
        for (; nPass < 2; nPass++)
        {
            switch (nPass)
            {
            case 0:
                nCount = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pPlayer->m_cPositional.m_vPosition, OBJECT_TYPE_CREATURE, TARGET_RANGE_WIDE, &pList, TRUE);
                break;
            case 1:
                nCount = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pPlayer->m_cPositional.m_vPosition, OBJECT_TYPE_PLACEABLE, TARGET_RANGE_WIDE, &pList, TRUE);
                break;
            }
            if (nCount)
            {
                for (unsigned int i = 0; i < nCount; i++)
                {
                    CGameObject* pObject = pCampaign->GetGameObject(pList[i]);
                    if (pObject &&
                        g_pAppBase->GetCampaign()->GetActiveArea()->ClearLineOfSight(pPlayer->GetPosition(), pObject->GetPosition(), NULL) &&
                        !(pObject->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNTARGETABLE)) &&
                        (!pObject->AsCCreature() || pPlayer->m_cTargetingSystem.ShareSameCombatAreas(pPlayer, pObject->AsCCreature())) &&
                        (pObject->AsCArtPlaceable() || (pObject->AsCCreature() && pObject->AsCCreature()->IsValidCombatTarget(pPlayer))))
                    {
                        Vector vDelta;
                        vDelta = pObject->GetPosition() - pPlayer->m_cPositional.m_vPosition;
                        float fDistance = vDelta * vDelta;
                        if (fDistance < fNearest)
                        {
                            fNearest = fDistance;
                            pNearest = pObject;
                            bFound = TRUE;
                        }
                    }
                }
            }
        }
        if (bFound == TRUE)
        {
            CObjectId oidNearest = pNearest->m_oidSelf;
            pPlayer->m_cTargetingSystem.SetMainCombatTarget(oidNearest, FALSE);
            ((CPanelCurrentSelectedObject*)g_pAppBase->GetGuiManager()->GetPanel100())->SetCurrentSelectedObject(pNearest);
            if (!g_pAppBase->m_bCombatPaused)
            {
                pPlayer->m_pCamTransitionManager->GetCombatCamera()->SetTargets(pPlayer->m_oidSelf, pNearest->m_oidSelf, TRUE);
                if (!pPlayer->m_pCombatAnimation->IsAnimationPlaying())
                {
                    pPlayer->ReorientToCombatTarget(NULL, TRUE, FALSE);
                }
            }
        }
        else
        {
            CObjectId oidTarget;
            oidTarget = pPlayer->GetMainCombatTarget();
            if (oidTarget != CObjectId::INVALID_OID)
            {
                CObjectId oidMain = pPlayer->GetMainCombatTarget();
                if (pCampaign->GetGameObject(oidMain) && pCampaign->GetGameObject(oidMain)->AsCCreature())
                {
                    if (pCampaign->GetGameObject(oidMain)->AsCCreature()->GetIsStunnedOrKnockedDown())
                    {
                        pPlayer->SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
                    }
                }
                else
                {
                    oidTarget = CObjectId::INVALID_OID;
                    pPlayer->SetMainCombatTarget(oidTarget, FALSE);
                }
            }
            ((CPanelCurrentSelectedObject*)g_pAppBase->GetGuiManager()->GetPanel100())->SetCurrentSelectedObject(NULL);
        }
    }
    if (pPlayer->GetMainCombatTarget() == CObjectId::INVALID_OID && pPlayer->GetSelectedObjectId() != CObjectId::INVALID_OID && pPlayer->m_bTargetLock)
    {
        CGameObject* pSelected = pCampaign->GetGameObject(pPlayer->GetSelectedObjectId());
        if (pSelected && pSelected->AsCCreature() && pSelected->IsActive() && !g_pAppBase->m_bCombatPaused)
        {
            pPlayer->m_pCamTransitionManager->GetCombatCamera()->SetTargets(pPlayer->m_oidSelf, pSelected->m_oidSelf, TRUE);
        }
    }
    int bNoTargets = FALSE;
    if (m_nReserved36)
    {
        bNoTargets = TRUE;
        m_nReserved36 = 0;
        CObjectId* pList = NULL;
        unsigned int nCount = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pPlayer->m_cPositional.m_vPosition, OBJECT_TYPE_CREATURE, TARGET_RANGE_WIDE, &pList, TRUE);
        for (unsigned int i = 0; i < nCount; i++)
        {
            CGameObject* pObject = pCampaign->GetGameObject(pList[i]);
            if (pObject && pObject->AsCCreature()->IsValidCombatTarget(pPlayer))
            {
                bNoTargets = FALSE;
                break;
            }
        }
    }
    if (!pPlayer->m_bTargetLock)
    {
        CObjectId oidTarget;
        oidTarget = pPlayer->GetMainCombatTarget();
        if (oidTarget != CObjectId::INVALID_OID)
        {
            oidTarget = CObjectId::INVALID_OID;
            pPlayer->m_cTargetingSystem.SetMainCombatTarget(oidTarget, FALSE);
        }
    }
    if (!g_pAppBase->m_bCombatPaused)
    {
        if (pPlayer->GetMainCombatTarget() != CObjectId::INVALID_OID && !bNoTargets)
        {
            if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_COMBAT_CAMERA &&
                g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_FIXED_CAMERA &&
                g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA &&
                g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_ORBIT_CAMERA)
            {
                pPlayer->SetCameraBehavior(BEHAVIOUR_TYPE_COMBAT_CAMERA, NULL);
            }
            if (AurIsDepthOfFieldEnabled())
            {
                g_pAppBase->m_oidDepthOfFieldCenter = pPlayer->GetMainCombatTarget();
            }
        }
        else
        {
            if (!g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1) ||
                (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_EXPLORE_CAMERA &&
                 g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_FIXED_CAMERA &&
                 g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA &&
                 g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_ORBIT_CAMERA))
            {
                pPlayer->SetCameraBehavior(BEHAVIOUR_TYPE_EXPLORE_CAMERA, NULL);
            }
            pPlayer->m_pCamTransitionManager->m_pCombatCamera->SetTargets(pPlayer->m_oidSelf, CObjectId::INVALID_OID, TRUE);
            if (AurIsDepthOfFieldEnabled())
            {
                g_pAppBase->m_oidDepthOfFieldCenter = g_pAppBase->GetFocusCreature();
            }
        }
    }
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

// PC 0x00434B90
void CCombat::SelectNextCombatTarget(int bLeft)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CCombatTargetInfo** ppTargets = new CCombatTargetInfo*[MAX_COMBAT_TARGETS];
    int nNumTargets = 0;
    int nNumClose = 0;
    int nCurrent = 0;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pCampaign->GetGameObject(pPlayer->GetMainCombatTarget()))
    {
        for (int i = 0; i < pPlayer->GetTriggerList()->m_lTriggers.GetSize(); i++)
        {
            CTrigger* pTrigger = pPlayer->m_pTriggerList->GetCombatArea(i, TRUE);
            if (pTrigger)
            {
                int nNumParticipants = pTrigger->GetCombatAreaInfo()->m_lParticipants.num;
                CObjectId oidParticipant;
                CWalkHitInfo cHitInfo;
                cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_NOT_DRIVABLE;
                for (int j = 0; j < nNumParticipants; j++)
                {
                    oidParticipant = pTrigger->GetCombatAreaInfo()->GetParticipant(j);
                    CGameObject* pObject = pCampaign->GetGameObject(oidParticipant);
                    if (!pObject || pObject->m_oidSelf == pPlayer->m_oidSelf)
                    {
                        continue;
                    }
                    Vector vStart = pPlayer->m_cPositional.m_vPosition;
                    Vector vEnd = pObject->GetPosition();
                    vStart.m_fZ += pPlayer->GetAppearance()->GetHeight();
                    vEnd.m_fZ += pPlayer->GetAppearance()->GetHeight();
                    if (pPlayer->GetArea()->TestDirectLine(vStart, vEnd, pPlayer->GetPersonalSpace(), pPlayer->GetAppearance()->GetHeight(), &cHitInfo, pPlayer->m_oidSelf, TRUE) != TRUE &&
                        cHitInfo.m_oidBlocker != oidParticipant.m_nId)
                    {
                        continue;
                    }
                    if (pObject->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNTARGETABLE))
                    {
                        continue;
                    }
                    BOOL bListed = FALSE;
                    for (int k = 0; k < nNumTargets; k++)
                    {
                        CObjectId oidListed = ppTargets[k]->m_oidTarget;
                        if (oidParticipant == oidListed)
                        {
                            bListed = TRUE;
                            break;
                        }
                    }
                    if (bListed)
                    {
                        continue;
                    }
                    if (pObject->AsCCreature() && !pPlayer->m_cTargetingSystem.ShareSameCombatAreas(pPlayer, pObject->AsCCreature()))
                    {
                        continue;
                    }
                    int nFaction = pObject->GetCGameObject_AI()->GetFaction();
                    if (!pObject->AsCArtPlaceable() && !pObject->AsCCreature()->IsValidCombatTarget(pPlayer) && nFaction != STANDARD_FACTION_LAST)
                    {
                        continue;
                    }
                    if (nNumTargets < MAX_COMBAT_TARGETS)
                    {
                        if (pObject->m_oidSelf == pPlayer->GetMainCombatTarget())
                        {
                            nCurrent = nNumTargets;
                        }
                        ppTargets[nNumTargets] = new CCombatTargetInfo;
                        ppTargets[nNumTargets]->m_vPosition = pObject->GetPosition();
                        ppTargets[nNumTargets]->m_oidTarget = oidParticipant.m_nId;
                        nNumTargets++;
                        Vector vDelta = pObject->GetPosition() - pPlayer->m_cPositional.m_vPosition;
                        if (vDelta * vDelta < TARGET_RANGE_CLOSE * TARGET_RANGE_CLOSE)
                        {
                            nNumClose++;
                        }
                    }
                    else
                    {
                        g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, "Too many targets in area. Increase list size.");
                    }
                }
            }
        }
        if (nNumTargets)
        {
            // With a few targets close by the far ones do not count
            int bWideRange = TRUE;
            if (nNumClose >= MIN_CLOSE_TARGETS)
            {
                bWideRange = FALSE;
            }
            int nNext = GetNextTarget(ppTargets, nNumTargets, nCurrent, pPlayer->m_cPositional.m_vPosition, bLeft == FALSE, bWideRange);
            if (nNext == nCurrent && ppTargets[nNext]->GetTarget() == pPlayer->GetMainCombatTarget())
            {
                ((CPanelCurrentSelectedObject*)g_pAppBase->GetGuiManager()->GetPanel100())->Pulse();
            }
            else
            {
                CObjectId oidTarget = ppTargets[nNext]->m_oidTarget;
                pPlayer->m_cTargetingSystem.m_nTargetChangeDelay = TARGET_CHANGE_DELAY;
                pPlayer->SetMainCombatTarget(oidTarget, FALSE);
                pPlayer->m_pCamTransitionManager->m_pCombatCamera->SetTargets(pPlayer->m_oidSelf, oidTarget, FALSE);
                ((CPanelCurrentSelectedObject*)g_pAppBase->GetGuiManager()->GetPanel100())->SetCurrentSelectedObject(pCampaign->GetGameObject(oidTarget));
                if (!g_pAppBase->m_bCombatPaused && !pPlayer->m_pCombatAnimation->IsAnimationPlaying())
                {
                    pPlayer->ReorientToCombatTarget(NULL, TRUE, FALSE);
                }
            }
        }
    }
    delete[] ppTargets;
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

// PC 0x00433710
int CCombat::GetNextTarget(CCombatTargetInfo** ppTargets, int nNumTargets, int nCurrent, const Vector& vCenter, bool bClockwise, int bWideRange)
{
    const Vector& vPosition = ppTargets[nCurrent]->m_vPosition;
    double dX = vPosition.m_fX - vCenter.m_fX;
    double dY = vPosition.m_fY - vCenter.m_fY;
    double dZ = vPosition.m_fZ - vCenter.m_fZ;
    float fCurrentAngle = atan2(dY, dX);
    if (fCurrentAngle < 0.0f)
    {
        fCurrentAngle += TWO_PI;
    }
    float fCurrentDistance = dX * dX + dY * dY;
    float fCurrentZ = dZ;
    float fCurrentX = dX;
    float fCurrentY = dY;
    int bWantNearer = bClockwise;
    int nBest = -1;
    float fBestDelta = 0.0f;
    float fBestAngle = 0.0f;
    float fBestDistance = 0.0f;
    float fBestZ = 0.0f;
    float fBestX = 0.0f;
    float fBestY = 0.0f;
    int bBestBehind = FALSE;
    for (int i = 0; i < nNumTargets; i++)
    {
        if (nCurrent == i)
        {
            continue;
        }
        Vector vTarget;
        vTarget = ppTargets[i]->m_vPosition - vCenter;

        if (!bWideRange ? (vTarget * vTarget) > TARGET_RANGE_CLOSE * TARGET_RANGE_CLOSE : (vTarget * vTarget) > TARGET_RANGE_WIDE * TARGET_RANGE_WIDE)
        {
            continue;
        }
        float fAngle = atan2(vTarget.m_fY, vTarget.m_fX);
        if (fAngle < 0.0f)
        {
            fAngle += TWO_PI;
        }
        float fDistance = vTarget.m_fX * vTarget.m_fX + vTarget.m_fY * vTarget.m_fY;
        float fDelta = fAngle - fCurrentAngle;
        while (fDelta < 0.0f)
        {
            fDelta += TWO_PI;
        }
        // A target in the same direction comes after the current one when it is farther away
        int bBehind = FALSE;
        if (fAngle == fCurrentAngle)
        {
            if (fDistance > fCurrentDistance)
            {
                bBehind = TRUE;
            }
            else if (fDistance == fCurrentDistance)
            {
                if (vTarget.m_fZ > fCurrentZ)
                {
                    bBehind = TRUE;
                }
                else if (vTarget.m_fZ == fCurrentZ)
                {
                    if (vTarget.m_fX > fCurrentX)
                    {
                        bBehind = TRUE;
                    }
                    else if (vTarget.m_fX == fCurrentX)
                    {
                        if (vTarget.m_fY > fCurrentY)
                        {
                            bBehind = TRUE;
                        }
                        else if (vTarget.m_fY == fCurrentY && ppTargets[i] > ppTargets[nCurrent])
                        {
                            bBehind = TRUE;
                        }
                    }
                }
            }
        }
        int bNearer = FALSE;
        if (nBest == -1)
        {
            bNearer = TRUE;
        }
        else
        {
            int nOrder = 0;
            if (fAngle == fCurrentAngle && fBestAngle != fCurrentAngle)
            {
                if (!bBehind)
                {
                    nOrder = 1;
                }
                else
                {
                    nOrder = -1;
                }
            }
            else if (fBestAngle == fCurrentAngle && fAngle != fCurrentAngle)
            {
                if (bBestBehind)
                {
                    nOrder = 1;
                }
                else
                {
                    nOrder = -1;
                }
            }
            else if (fAngle != fBestAngle)
            {
                if (TARGET_ANGLE_TOLERANCE < fDelta && fDelta < TARGET_ANGLE_LIMIT)
                {
                    if (TARGET_ANGLE_TOLERANCE < fBestDelta && fBestDelta < TARGET_ANGLE_LIMIT)
                    {
                        float fDifference = fDelta - fBestDelta;
                        if (fDifference < -TARGET_ANGLE_TOLERANCE || TARGET_ANGLE_TOLERANCE < fDifference)
                        {
                            nOrder = fDelta < fBestDelta ? -1 : 1;
                        }
                        else if ((fAngle < PI && fBestAngle < PI) || (fAngle >= PI && fBestAngle >= PI))
                        {
                            nOrder = fAngle < fBestAngle ? -1 : 1;
                        }
                        else if (fAngle < PI && fBestAngle >= PI)
                        {
                            nOrder = 1;
                        }
                        else if (fAngle >= PI && fBestAngle < PI)
                        {
                            nOrder = -1;
                        }
                        else
                        {
                            g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, NULL);
                            nOrder = -1;
                        }
                    }
                    else
                    {
                        BOOL bBefore;
                        if (fCurrentAngle < PI && fBestAngle > PI)
                        {
                            bBefore = TRUE;
                        }
                        else if (fCurrentAngle > PI && fBestAngle < PI)
                        {
                            bBefore = FALSE;
                        }
                        else
                        {
                            bBefore = fBestAngle < fCurrentAngle ? TRUE : FALSE;
                        }
                        nOrder = bBefore ? -1 : 1;
                    }
                }
                else if (TARGET_ANGLE_TOLERANCE < fBestDelta && fBestDelta < TARGET_ANGLE_LIMIT)
                {
                    BOOL bBefore;
                    if (fCurrentAngle < PI && fAngle > PI)
                    {
                        bBefore = TRUE;
                    }
                    else if (fCurrentAngle > PI && fAngle < PI)
                    {
                        bBefore = FALSE;
                    }
                    else
                    {
                        bBefore = fAngle < fCurrentAngle ? TRUE : FALSE;
                    }
                    nOrder = bBefore ? 1 : -1;
                }
                else if ((fCurrentAngle < PI && fAngle < PI && fBestAngle < PI) || (fCurrentAngle >= PI && fAngle >= PI && fBestAngle >= PI))
                {
                    if ((fCurrentAngle < fAngle && fAngle < fBestAngle) || (fBestAngle < fCurrentAngle && fCurrentAngle < fAngle) || (fAngle < fBestAngle && fBestAngle < fCurrentAngle))
                    {
                        nOrder = -1;
                    }
                    else
                    {
                        nOrder = 1;
                    }
                }
                else if ((fCurrentAngle < PI && fAngle < PI && fBestAngle >= PI) || (fCurrentAngle >= PI && fAngle >= PI && fBestAngle < PI))
                {
                    if (fAngle < fCurrentAngle)
                    {
                        nOrder = 1;
                    }
                    else
                    {
                        nOrder = -1;
                    }
                }
                else if ((fCurrentAngle < PI && fAngle >= PI && fBestAngle < PI) || (fCurrentAngle >= PI && fAngle < PI && fBestAngle >= PI))
                {
                    if (fBestAngle < fCurrentAngle)
                    {
                        nOrder = -1;
                    }
                    else
                    {
                        nOrder = 1;
                    }
                }
                else if ((fCurrentAngle < PI && fAngle >= PI && fBestAngle >= PI) || (fCurrentAngle >= PI && fAngle < PI && fBestAngle < PI))
                {
                    if (fAngle < fBestAngle)
                    {
                        nOrder = -1;
                    }
                    else
                    {
                        nOrder = 1;
                    }
                }
                else
                {
                    g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, NULL);
                }
            }
            if (nOrder == -1)
            {
                bNearer = TRUE;
            }
            else if (nOrder == 0)
            {
                if (fAngle == fCurrentAngle && bBehind != bBestBehind)
                {
                    if (bBehind)
                    {
                        bNearer = TRUE;
                    }
                }
                else
                {
                    if (fDistance < fBestDistance)
                    {
                        bNearer = TRUE;
                    }
                    else if (fDistance == fBestDistance)
                    {
                        if (vTarget.m_fZ < fBestZ)
                        {
                            bNearer = TRUE;
                        }
                        else if (vTarget.m_fZ == fBestZ)
                        {
                            if (vTarget.m_fX < fBestX)
                            {
                                bNearer = TRUE;
                            }
                            else if (vTarget.m_fX == fBestX)
                            {
                                if (vTarget.m_fY < fBestY)
                                {
                                    bNearer = TRUE;
                                }
                                else if (vTarget.m_fY == fBestY && ppTargets[i] < ppTargets[nBest])
                                {
                                    bNearer = TRUE;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (nBest == -1 || bWantNearer == bNearer)
        {
            nBest = i;
            fBestAngle = fAngle;
            fBestDelta = fDelta;
            fBestDistance = fDistance;
            fBestZ = vTarget.m_fZ;
            fBestX = vTarget.m_fX;
            fBestY = vTarget.m_fY;
            bBestBehind = bBehind;
        }
    }
    if (nBest == -1)
    {
        return nCurrent;
    }
    return nBest;
}

// PC 0x004351B0
unsigned short CCombat::GetCombatState()
{
    unsigned short nState = COMBAT_STATE_NONE;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!pPlayer)
    {
        nState = COMBAT_STATE_NONE;
    }
    else if (pPlayer->m_nCombatState)
    {
        nState = COMBAT_STATE_FIGHTING;
    }
    else
    {
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        if (pCampaign->GetActiveArea())
        {
            unsigned int nIterator;
            unsigned int nArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetIndex();
            for (CTrigger* pTrigger = (CTrigger*)pCampaign->GetFirst(nArea, OBJECT_TYPE_TRIGGER, nIterator); pTrigger; pTrigger = (CTrigger*)pCampaign->GetNext(nArea, OBJECT_TYPE_TRIGGER, nIterator))
            {
                if (pTrigger->m_pCombatAreaInfo)
                {
                    nState = COMBAT_STATE_IN_AREA;
                    break;
                }
            }
        }
    }
    return nState;
}

// PC 0x00434010
void CCombat::DeactivatePlayerCombatAreas(int bStopFight)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    for (int i = 0; i < pPlayer->m_pTriggerList->GetCombatAreaCount(TRUE); i++)
    {
        CTrigger* pTrigger = pPlayer->m_pTriggerList->GetCombatArea(i, FALSE);
        if (pTrigger && pTrigger->m_pCombatAreaInfo)
        {
            g_pAppBase->DeactivateCombatMode(pPlayer->m_pTriggerList->GetCombatArea(i, FALSE)->GetId());
            if (bStopFight && pTrigger->m_pCombatAreaInfo->m_bActive)
            {
                pTrigger->m_pCombatAreaInfo->SetActive(FALSE);
            }
        }
    }
}

// PC 0x00435260
void CCombat::DisableCombatAI(int bDisable)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned int nIterator;
    unsigned int nArea = pCampaign->GetActiveArea()->GetId().GetIndex();
    for (CCreature* pCreature = (CCreature*)pCampaign->GetFirst(nArea, OBJECT_TYPE_CREATURE, nIterator); pCreature; pCreature = (CCreature*)pCampaign->GetNext(nArea, OBJECT_TYPE_CREATURE, nIterator))
    {
        pCreature->DisableCreatureCombatAI(bDisable);
    }
}

// PC 0x004340C0
BOOL CCombat::CheckSelectNewTarget()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    if (pPlayer->m_bTargetLock)
    {
        if (pPlayer->GetMainCombatTarget() == CObjectId::INVALID_OID)
        {
            return TRUE;
        }
        if (!pCampaign->GetGameObject(pPlayer->GetMainCombatTarget()))
        {
            return TRUE;
        }
        if (pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNTARGETABLE))
        {
            return TRUE;
        }
        if (!pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCArtPlaceable())
        {
            CCreature* pTarget = pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCCreature();
            if (pTarget->GetIsStunnedOrKnockedDown())
            {
                if (!pPlayer->GetIsStunnedOrKnockedDown())
                {
                    pPlayer->m_pCombatAnimation->ResetExcludingMeta(FALSE, FALSE);
                }
                return TRUE;
            }
            if (pTarget->GetStatus(STATUS_STUNNED) || pTarget->GetCGameObject_AI()->GetFaction() == STANDARD_FACTION_NEUTRAL)
            {
                return TRUE;
            }
        }
        if (pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCArtPlaceable() &&
            pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCArtPlaceable()->m_nState == ARTPLACEABLE_STATE_DESTROYED)
        {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

// PC 0x004352E0
int CProbabilityModifiers::GetModifierPriority(int nState, int nRow)
{
    int nPriority = 0;
    if (nState >= 0 && nState <= 5)
    {
        int nIndex = nRow * 7;
        if (nIndex < m_lModifiers[nState].num)
        {
            nPriority = m_lModifiers[nState][nIndex];
        }
    }
    return nPriority;
}

// PC 0x00435360
int CProbabilityModifiers::GetModifierProbability(int nState, int nTarget, int nRow)
{
    int nProbability = 0;
    if (nState >= 0 && nState <= 5)
    {
        int nIndex = nRow * 7 + nTarget + 1;
        if (nIndex < m_lModifiers[nState].num)
        {
            nProbability = m_lModifiers[nState][nIndex];
        }
    }
    return nProbability;
}

// PC 0x00435610
void CProbabilityModifiers::LoadProbabilityModifiers()
{
    CExoString sLabel;
    int nIndex = 0;
    int nState = 0;
    int nRow = -1;
    int nModifier;
    int nTargetModifier = 0;
    int bContinue = TRUE;
    C2DA* p2DA = new C2DA();
    CExoString sTable("CombatAIProb");
    p2DA->SetResRef(sTable, FALSE);
    p2DA->Load2DArray();
    m_lModifiers.SetSize(PROBABILITY_MODIFIER_STATES);
    while (bContinue)
    {
        int nLabel = (nState + 1) * PROBABILITY_MODIFIER_STATE_ROWS + nIndex;
        sLabel = CExoString(nLabel);
        nRow++;
        if (p2DA->GetINTEntry(sLabel, 1, &nModifier))
        {
            m_lModifiers[nState].Add(nModifier);
            for (int i = 0; i < PROBABILITY_MODIFIER_TARGETS; i++)
            {
                nTargetModifier = 0;
                if (p2DA->GetINTEntry(nRow, i + 2, &nTargetModifier))
                {
                    m_lModifiers[nState].Add(nTargetModifier);
                }
            }
            nIndex++;
        }
        else
        {
            nState++;
            nIndex = 0;
            if (nState > PROBABILITY_MODIFIER_STATES - 1)
            {
                bContinue = FALSE;
            }
        }
    }
    delete p2DA;
}

// PC 0x004359E0
CCombat::~CCombat()
{
    if (m_pCutsceneMoveSystem)
    {
        delete m_pCutsceneMoveSystem;
        m_pCutsceneMoveSystem = NULL;
    }
    if (m_pCombatCD)
    {
        delete m_pCombatCD;
        m_pCombatCD = NULL;
    }
    if (m_pCombatStyles)
    {
        delete m_pCombatStyles;
        m_pCombatStyles = NULL;
    }
    if (m_pCombatInput)
    {
        delete m_pCombatInput;
        m_pCombatInput = NULL;
    }
}

// PC 0x0043F650
void CCombat::GetReadyAnimInfo(int nRow, CExoString& sAnimation, float* pfSpeed, float* pfBlendTime, int* pnTransition)
{
    g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetCExoStringEntry(nRow, 0, &sAnimation);
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, 1, pfSpeed))
    {
        *pfSpeed = 1.0f;
    }
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, 2, pfBlendTime))
    {
        *pfBlendTime = -1.0f;
    }
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetINTEntry(nRow, 3, pnTransition))
    {
        *pnTransition = -1;
    }
}

const int CCombat::LOG_ANIMATIONS = FALSE;

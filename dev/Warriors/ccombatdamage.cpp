///////////////////////////////////////////////////////////////////////////////
//  ccombatdamage.cpp
//  The knockback of a creature: where it goes and how it falls and gets up.
///////////////////////////////////////////////////////////////////////////////

#include "ccombatdamage.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "canimbase.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameobject_ai.h"
#include "cgameeffect.h"
#include "cplayercreature.h"
#include "ctargetingsystem.h"
#include "cstatuslist.h"
#include "worldtimer.h"
#include "ccombat.h"
#include "ccombatstyles.h"

#include "carea.h"
#include "ccollisionmesh.h"
#include "ccombatanimation.h"
#include "ccrusteffect.h"
#include "../Math3D/math3d.h"

// The animations the end of a slam plays, and the status a slam leaves
#define KNOCKBACK_ANIMATION_SLAM            43
#define COMBAT_ANIM_TYPE_SLAMMED_FRONT      7
#define COMBAT_ANIM_TYPE_SLAMMED_BACK       8
#define STATUS_SLAMMED                      33
#define PUSHBACK_CRUST_EFFECT               78
#define SHORT_KNOCKBACK_DISTANCE            1.0f
#define HEIGHT_INVALID                      -9.0f
//

// The knockback of every creature in a radius
#define KNOCKBACK_MAX_IN_RADIUS             10
#define KNOCKBACK_RADIUS_FACTOR             1.25f
#define KNOCKBACK_EFFECT_PUSH               1
#define KNOCKBACK_EFFECT_SLAM               2

#define KNOCKBACK_ANIMATION_DEFAULT         32
#define KNOCKBACK_ANIMATION_BACK            34
#define KNOCKBACK_ANIMATION_SPIN_LEFT       37
#define KNOCKBACK_ANIMATION_SPIN_RIGHT      39
#define KNOCKBACK_ANIMATION_FRONT           41
#define KNOCKBACK_ANIMATION_SLAM_FRONT      55

#define APPEARANCE_LONG_KNOCKBACK           55
#define SHORT_KNOCKBACK_SPACE               1.0f

// The least time a knockback takes, in seconds
#define MIN_ANIMATION_LENGTH                0.00000001f

const int CCombatDamageInfo::COMBAT_DAMAGE_HOLD_DURATION = 1;
const int CKnockbackInfo::KNOCKBACK_DAMAGE_THRESHOLD = 20;

void CCombatDamageStack::AddDamage(int nDamage, int nDuration)
{
    CCombatDamageInfo* pInfo = new CCombatDamageInfo;
    pInfo->m_nDamage = nDamage;
    pInfo->m_nEndTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime() + nDuration * 1000000;
    m_lDamage.Add(pInfo);
}

void CCombatDamageStack::Update()
{
    while (m_lDamage.num > 0)
    {
        CCombatDamageInfo* pInfo = m_lDamage[0];
        if (g_pAppBase->GetWorldTimer()->GetSnapshotTime() <= pInfo->m_nEndTime)
        {
            break;
        }
        FreeStackElement(0);
    }
}

int CCombatDamageStack::GetStackSize()
{
    return m_lDamage.num;
}

CCombatDamageInfo* CCombatDamageStack::GetStackElement(int nElement)
{
    if (nElement < m_lDamage.num)
    {
        return m_lDamage[nElement];
    }
    return NULL;
}

void CCombatDamageStack::FreeStackElement(int nElement)
{
    if (nElement < m_lDamage.num)
    {
        delete m_lDamage[nElement];
        m_lDamage[nElement] = NULL;
        m_lDamage.DelIndex(nElement);
    }
}

int CCombatDamageStack::GetTotalDamage()
{
    int nTotal = 0;
    for (int i = 0; i < m_lDamage.num; i++)
    {
        nTotal += m_lDamage[i]->m_nDamage;
    }
    return nTotal;
}

// PC 0x00447940
void CKnockbackInfo::Clean()
{
    m_bKnockbackMove = 0;
    m_fDistance = 0.0f;
    m_fSpeed = 0.0f;
    m_nTime = 0;
    m_bMove = FALSE;
    m_nGetUpAnimation = -1;
    m_nLandAnimation = -1;
    m_nDirection = KNOCKBACK_DIRECTION_BACK;
    m_nGetUpType = COMBAT_ANIM_TYPE_KNOCKBACK;
    m_nRow = 0;
    m_vDirection = Vector(0.0f, 0.0f, 0.0f);
    m_bMoving = FALSE;
    m_fWallFactor = 0.0f;
}

// PC 0x00447FF0
void CKnockbackInfo::SetMoving(BOOL bMoving)
{
    m_bKnockbackMove = bMoving;
    m_fAnimLength = 0.0f;
    if (bMoving && m_pCreature)
    {
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, -1, 2.0f);
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, TRUE, m_nGetUpType, 2.0f);
        m_pCreature->SetStatus(STATUS_KNOCKED_BACK, FALSE, -1, 2.0f);
        m_pCreature->GetCGameObject_AI()->ClearAllActions();
        m_fWallFactor = m_fDistance;
        if (m_pCreature->GetAnimBase() && m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            if (m_bMove)
            {
                if (equal(m_vDirection, Vector(0.0f, 0.0f, 0.0f)))
                {
                    ResolveOrientation(m_nDirection);
                }
                if (UseShortKnockback() && m_nGetUpAnimation != -1 && g_pAppBase->GetCampaign()->GetHexGridSize() <= 0)
                {
                    m_fWallFactor = m_fDistance = SHORT_KNOCKBACK_DISTANCE;
                }
                if (equal(m_vEndPosition, Vector(0.0f, 0.0f, 0.0f)))
                {
                    m_vEndPosition = m_vStartPosition + m_fDistance * m_vDirection;
                }
                CArea* pArea = m_pCreature->GetArea();
                if (pArea)
                {
                    if (m_pCreature->GetAppearance())
                    {
                        CWalkHitInfo cHitInfo;
                        cHitInfo.m_nCheckType = m_pCreature->AsCPlayerCreature() ? CWalkHitInfo::CHECK_NOT_DRIVABLE : CWalkHitInfo::CHECK_NOT_WALKABLE;
                        if (pArea->TestDirectLine(m_vStartPosition, m_vEndPosition, m_pCreature->GetPersonalSpace(), m_pCreature->GetAppearance()->GetHeight(), &cHitInfo, m_pCreature->GetId(), FALSE) != TRUE)
                        {
                            Vector vHit = cHitInfo.m_vHitPosition;
                            if (vHit != Vector(0.0f, 0.0f, 0.0f))
                            {
                                m_vEndPosition = vHit;
                            }
                        }
                    }
                    if (pArea->ComputeHeight(m_vEndPosition, FALSE, FALSE) == HEIGHT_INVALID)
                    {
                        m_vEndPosition = m_vStartPosition;
                    }
                }
                m_pCreature->m_cPathInfo.SetNonSearchDestination(m_vEndPosition);
                if (m_nGetUpAnimation != -1)
                {
                    CCombatAnimationElement cElement;
                    if (m_pCreature->GetStatus(STATUS_SLAMMED))
                    {
                        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, -1, 2.0f);
                        if (m_nGetUpAnimation == KNOCKBACK_ANIMATION_SLAM)
                        {
                            m_pCreature->GetCombatAnimation()->PlayDamageAnimation(m_nGetUpAnimation, COMBAT_ANIM_TYPE_SLAMMED_BACK, FALSE, FALSE);
                        }
                        else
                        {
                            m_pCreature->GetCombatAnimation()->PlayDamageAnimation(m_nGetUpAnimation, COMBAT_ANIM_TYPE_SLAMMED_FRONT, FALSE, FALSE);
                        }
                    }
                    else
                    {
                        m_pCreature->GetCombatAnimation()->ResetExcludingMeta(TRUE, FALSE);
                        m_fAnimLength = GetTotalAnimLength();
                        m_fDistance = fastmag(m_vStartPosition - m_vEndPosition);
                        m_fSpeed = m_fDistance / m_fAnimLength;
                        if (g_pAppBase->GetCampaign()->GetHexGridSize() <= 0)
                        {
                            m_fSpeed = m_fSpeed > 1.0f ? m_fSpeed : 1.0f;
                        }
                        cElement.m_bCombo = TRUE;
                        cElement.m_nAnimation = m_nGetUpAnimation;
                        cElement.m_nType = m_nGetUpType;
                        cElement.m_nStyle = m_pCreature->GetCurrentStyle();
                        cElement.m_nStyleLevel = 1;
                        m_pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE);
                        if (m_nGetUpType == COMBAT_ANIM_TYPE_PUSHBACK)
                        {
                            CCrustEffect::Create(PUSHBACK_CRUST_EFFECT, m_pCreature->GetId(), EFFECT_LOD_ALWAYS, 1000, TRUE, FALSE, TRUE);
                        }
                    }
                }
                m_pCreature->GetCGameObject_AI()->AddActionToFront(ACTION_PUSHBACKTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &m_vEndPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &m_vEndPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &m_vEndPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &m_fSpeed);
                m_vEndPosition = Vector(0.0f, 0.0f, 0.0f);
                m_pCreature->RemoveSlamVisualEffect();
            }
            else
            {
                m_pCreature->GetCombatAnimation()->ResetExcludingMeta(TRUE, FALSE);
                CCombatAnimationElement cElement;
                cElement.m_bCombo = TRUE;
                cElement.m_nAnimation = m_nGetUpAnimation;
                cElement.m_nType = m_nGetUpType;
                cElement.m_nStyle = m_pCreature->GetCurrentStyle();
                cElement.m_nStyleLevel = 1;
                m_pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE);
                m_pCreature->RemoveSlamVisualEffect();
            }
        }
    }
    else if (m_pCreature)
    {
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, -1, 2.0f);
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, -1, 2.0f);
        g_pAppBase->GetCombat()->StopCollisionCheck(m_pCreature->GetId());
    }
}

BOOL CKnockbackInfo::CreateKnockbackEffect(int nAnimation, const CObjectId& oidCreator, int nType)
{
    if (nType == KNOCKBACK_EFFECT_SLAM)
    {
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_KNOCKBACK, 0);
        pEffect->SetCreator(oidCreator);
        pEffect->SetInteger(0, KNOCKBACK_EFFECT_SLAM);
        m_pCreature->ApplyEffect(pEffect, FALSE, FALSE);
        return TRUE;
    }
    if (nType == KNOCKBACK_EFFECT_PUSH)
    {
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_KNOCKBACK, 0);
        pEffect->SetCreator(oidCreator);
        pEffect->SetInteger(0, KNOCKBACK_EFFECT_PUSH);
        m_pCreature->ApplyEffect(pEffect, FALSE, FALSE);
        return TRUE;
    }
    return FALSE;
}

void CKnockbackInfo::ApplyKnockbackInRadius(float fRadius, BOOL bSlam, BOOL bMainTarget)
{
    CObjectId aoidCreatures[KNOCKBACK_MAX_IN_RADIUS];
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CObjectId* pList = NULL;
    int nCount = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(m_pCreature->m_cPositional.m_vPosition, OBJECT_TYPE_CREATURE, fRadius, &pList, TRUE);
    if (nCount > 0)
    {
        int i;
        for (i = 0; i < nCount && i < KNOCKBACK_MAX_IN_RADIUS; i++)
        {
            aoidCreatures[i] = pList[i];
        }
        delete[] pList;
        pList = NULL;

        for (i = 0; i < nCount; i++)
        {
            if (pCampaign->GetGameObject(aoidCreatures[i]))
            {
                CCreature* pCreature = pCampaign->GetGameObject(aoidCreatures[i])->AsCCreature();
                if (!pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN) && !pCreature->GetStatus(STATUS_KNOCKED_BACK) && !pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
                {
                    CObjectId oidMainTarget = m_pCreature->GetTargetingSystem()->GetMainCombatTarget();
                    BOOL bReactOnly = !bMainTarget && pCreature->GetId() == oidMainTarget;
                    CCombatAnimationElement cElement;
                    CKnockbackInfo* pInfo = pCreature->GetKnockbackInfo();
                    pInfo->m_vEndPosition = pCreature->m_cPositional.m_vPosition + (pCreature->m_cPositional.m_vPosition - m_pCreature->m_cPositional.m_vPosition) * KNOCKBACK_RADIUS_FACTOR;
                    float fFacing = (m_pCreature->m_cPositional.m_vPosition - pCreature->m_cPositional.m_vPosition) * pCreature->m_cPositional.m_vOrientation;
                    if (fFacing >= 0.0f)
                    {
                        if (bReactOnly)
                        {
                            if (pCreature->GetStatus(STATUS_BLOCKING))
                            {
                                cElement.m_nAnimation = DAMAGE_ANIMATION_BLOCK_LEFT_STEP_BACK;
                            }
                            else
                            {
                                cElement.m_nAnimation = DAMAGE_ANIMATION_FRONT_LEFT_LOW + DAMAGE_ANIMATION_HEAVY;
                            }
                        }
                        else
                        {
                            pCreature->GetKnockbackInfo()->m_nDirection = KNOCKBACK_DIRECTION_BACK;
                        }
                    }
                    else if (fFacing <= 0.0f)
                    {
                        if (bReactOnly)
                        {
                            if (pCreature->GetStatus(STATUS_BLOCKING))
                            {
                                cElement.m_nAnimation = DAMAGE_ANIMATION_BLOCK_LEFT_STEP_BACK;
                            }
                            else
                            {
                                cElement.m_nAnimation = DAMAGE_ANIMATION_FRONT_RIGHT_LOW + DAMAGE_ANIMATION_HEAVY;
                            }
                        }
                        else
                        {
                            pCreature->GetKnockbackInfo()->m_nDirection = KNOCKBACK_DIRECTION_FRONT;
                        }
                    }
                    else
                    {
                        pCreature->GetKnockbackInfo()->m_nDirection = KNOCKBACK_DIRECTION_BACK;
                    }

                    if (bReactOnly)
                    {
                        pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE);
                    }
                    else if (bSlam)
                    {
                        if (pCreature->GetKnockbackInfo()->m_nDirection == KNOCKBACK_DIRECTION_FRONT)
                        {
                            pCreature->GetKnockbackInfo()->m_nGetUpAnimation = KNOCKBACK_ANIMATION_SLAM_FRONT;
                        }
                        else
                        {
                            pCreature->GetKnockbackInfo()->m_nGetUpAnimation = KNOCKBACK_ANIMATION_SLAM;
                        }
                        pCreature->GetKnockbackInfo()->CreateKnockbackEffect(0, m_pCreature->GetId(), KNOCKBACK_EFFECT_SLAM);
                    }
                    else
                    {
                        pCreature->GetKnockbackInfo()->CreateKnockbackEffect(0, m_pCreature->GetId(), KNOCKBACK_EFFECT_PUSH);
                    }
                }
            }
        }
    }
    if (pList)
    {
        delete[] pList;
    }
}

// PC 0x004487B0
void CKnockbackInfo::ResolveKnockbackAnimation(int nDirection)
{
    ResolveKnockbackDirection(nDirection);
    switch (m_nDirection)
    {
    case KNOCKBACK_DIRECTION_BACK:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_BACK;
        m_nGetUpType = COMBAT_ANIM_TYPE_KNOCKBACK;
        break;
    case KNOCKBACK_DIRECTION_FRONT:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_FRONT;
        m_nGetUpType = COMBAT_ANIM_TYPE_KNOCKDOWN;
        break;
    case KNOCKBACK_DIRECTION_RIGHT:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_SPIN_LEFT;
        m_nGetUpType = COMBAT_ANIM_TYPE_KNOCKBACK;
        break;
    case KNOCKBACK_DIRECTION_LEFT:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_SPIN_RIGHT;
        m_nGetUpType = COMBAT_ANIM_TYPE_KNOCKBACK;
        break;
    default:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_DEFAULT;
        m_nGetUpType = COMBAT_ANIM_TYPE_KNOCKBACK;
        break;
    }
}

// PC 0x00448560
void CKnockbackInfo::ResolveKnockbackDirection(int nDirection)
{
    Vector vOrientation = m_pCreature->m_cPositional.GetOrientation();
    if (nDirection)
    {
        switch (nDirection)
        {
        case KNOCKBACK_FORCE_BACK:
            m_nDirection = KNOCKBACK_DIRECTION_BACK;
            m_vDirection = -vOrientation;
            break;
        case KNOCKBACK_FORCE_FRONT:
            m_nDirection = KNOCKBACK_DIRECTION_FRONT;
            m_vDirection = vOrientation;
            break;
        case KNOCKBACK_FORCE_LEFT:
            m_nDirection = KNOCKBACK_DIRECTION_LEFT;
            m_vDirection.m_fY = vOrientation.m_fX;
            m_vDirection.m_fX = -vOrientation.m_fY;
            break;
        case KNOCKBACK_FORCE_RIGHT:
            m_nDirection = KNOCKBACK_DIRECTION_RIGHT;
            m_vDirection.m_fX = vOrientation.m_fY;
            m_vDirection.m_fY = -vOrientation.m_fX;
            break;
        default:
            break;
        }
        m_vDirection.m_fZ = 0.0f;
        m_vDirection.Normalize();
    }
    else
    {
        CObjectId oidSource = m_oidKnockbackSource;
        CCreature* pSource = g_pAppBase->GetCampaign()->GetCreature(oidSource);
        if (pSource && pSource != m_pCreature)
        {
            m_vDirection = m_pCreature->m_cPositional.GetPosition() - (pSource->m_cPositional.GetPosition() - pSource->m_cPositional.GetOrientation() * KNOCKBACK_SOURCE_OFFSET);
        }
        else
        {
            m_vDirection = -m_pCreature->m_cPositional.GetOrientation();
        }
        m_vDirection.m_fZ = 0.0f;
        m_vDirection.Normalize();
        m_nDirection = GetTargetDirection(vOrientation, m_vDirection);
    }
}

// PC 0x00447990
void CKnockbackInfo::ResolveOrientation(int nDirection)
{
    CCreature* pCreature = m_pCreature;
    Vector vOrientation = pCreature->m_cPositional.GetOrientation();
    switch (nDirection)
    {
    case KNOCKBACK_DIRECTION_FRONT:
        m_nDirection = KNOCKBACK_DIRECTION_FRONT;
        m_vDirection = vOrientation;
        break;
    case KNOCKBACK_DIRECTION_LEFT:
        m_nDirection = KNOCKBACK_DIRECTION_LEFT;
        m_vDirection.m_fY = vOrientation.m_fX;
        m_vDirection.m_fX = -vOrientation.m_fY;
        break;
    case KNOCKBACK_DIRECTION_RIGHT:
        m_nDirection = KNOCKBACK_DIRECTION_RIGHT;
        m_vDirection.m_fX = vOrientation.m_fY;
        m_vDirection.m_fY = -vOrientation.m_fX;
        break;
    case KNOCKBACK_DIRECTION_BACK:
        m_nDirection = KNOCKBACK_DIRECTION_BACK;
        m_vDirection = -vOrientation;
        break;
    default:
        m_nDirection = KNOCKBACK_DIRECTION_BACK;
        m_vDirection = -vOrientation;
        break;
    }
    m_vDirection.m_fZ = 0.0f;
    m_vDirection.Normalize();
}

// PC 0x00447AB0
float CKnockbackInfo::GetTotalAnimLength()
{
    float fTotalLength = 0.0f;
    float fLength = 0.0f;
    unsigned int nStyle = m_pCreature->GetCurrentStyle();
    if (!m_pCreature->GetAnimBase() || !m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        return 0.0f;
    }
    const char* szAnimation = g_pAppBase->GetCombat()->GetMoveName(m_nGetUpAnimation, nStyle);
    m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimationInfo((char*)szAnimation, &fLength, NULL);
    fTotalLength += fLength;
    int nAnimation = g_pAppBase->GetCombat()->GetContinuingAnimation(m_nGetUpAnimation, nStyle);
    if (nAnimation != -1)
    {
        while (nAnimation != -1)
        {
            szAnimation = g_pAppBase->GetCombat()->GetMoveName(nAnimation, nStyle);
            m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimationInfo((char*)szAnimation, &fLength, NULL);
            fTotalLength += fLength;
            nAnimation = g_pAppBase->GetCombat()->GetContinuingAnimation(nAnimation, nStyle);
        }
        fTotalLength -= fLength;
    }
    if (fTotalLength <= 0.0f)
    {
        return MIN_ANIMATION_LENGTH;
    }
    return fTotalLength;
}

// PC 0x00447C50
int CKnockbackInfo::GetTargetDirection(Vector vOrientation, Vector vDirection)
{
    float fDot = vOrientation * vDirection;
    if (fDot >= 0.0f && fDot < KNOCKBACK_SIDE_LIMIT)
    {
        return KNOCKBACK_DIRECTION_FRONT;
    }
    if (fDot >= -1.0f && fDot < -KNOCKBACK_SIDE_LIMIT)
    {
        return KNOCKBACK_DIRECTION_BACK;
    }
    if (vDirection.m_fY * vOrientation.m_fX - vDirection.m_fX * vOrientation.m_fY < 0.0f)
    {
        return KNOCKBACK_DIRECTION_RIGHT;
    }
    return KNOCKBACK_DIRECTION_LEFT;
}

// PC 0x00447CE0
void CRingOutInfo::ControlRingOut()
{
    CAnimBase* pAnimBase = m_pCreature->GetAnimBase();
    if (pAnimBase && pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
    {
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, (unsigned long)-1, 2.0f);
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, (unsigned long)-1, 2.0f);
        m_pCreature->GetCGameObject_AI()->ClearAllActions();
        if (m_nSteps < 1)
        {
            Vector vPosition = m_pCreature->m_cPositional.GetPosition() - m_pCreature->GetKnockbackInfo()->m_vStartPosition;
            vPosition.Normalize();
            vPosition = m_pCreature->m_cPositional.GetPosition() + vPosition * RINGOUT_DISTANCE;
            m_pCreature->SetPosition(vPosition, TRUE);
            m_nSteps++;
            m_vPosition = vPosition;
        }
        else
        {
            Vector vPosition = m_vPosition;
            vPosition.m_fZ -= RINGOUT_FALL_STEP;
            m_pCreature->SetPosition(vPosition, TRUE);
            m_vPosition = vPosition;
            m_fTime += RINGOUT_FALL_STEP;
            float fAlpha = pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha() - RINGOUT_FADE_STEP;
            if (0.0f > fAlpha)
            {
                fAlpha = 0.0f;
            }
            pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(fAlpha);
            if (pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
            {
                pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(fAlpha);
            }
        }
        if (m_fTime >= m_fDuration)
        {
            pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
            if (pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
            {
                pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
            }
            m_pCreature->VisualEffect_Destroy(m_nVisualEffect);
            g_pAppBase->GetCampaign()->GetPlayerCreature()->SetCombatCameraBehavior(0);
            m_pCreature->SetStatus(STATUS_NO_POSITION_CHECK, FALSE, (unsigned long)-1, 2.0f);
            m_pCreature->SetHealth(m_pCreature->GetHealth() * -2, FALSE);
            m_nSteps = 0;
        }
    }
}

// PC 0x00447FB0
BOOL CKnockbackInfo::UseShortKnockback()
{
    BOOL bShort = FALSE;
    if (m_pCreature->GetPersonalSpace() >= SHORT_KNOCKBACK_SPACE && m_pCreature->GetAppearance()->GetAppearance() != APPEARANCE_LONG_KNOCKBACK)
    {
        bShort = TRUE;
    }
    return bShort;
}

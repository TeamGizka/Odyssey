///////////////////////////////////////////////////////////////////////////////
//  ccombatdamage.cpp
//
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
#include "cplayercreature.h"
#include "ctargetingsystem.h"
#include "cstatuslist.h"
#include "cappbase.h"
#include "ccombat.h"
#include "ccombatstyles.h"

#define KNOCKBACK_ANIMATION_DEFAULT         32
#define KNOCKBACK_ANIMATION_BACK            34
#define KNOCKBACK_ANIMATION_RIGHT           37
#define KNOCKBACK_ANIMATION_LEFT            39
#define KNOCKBACK_ANIMATION_FRONT           41

#define APPEARANCE_LONG_KNOCKBACK           55
#define SHORT_KNOCKBACK_SPACE               1.0f

// The least time a knockback takes, in seconds
#define MIN_ANIMATION_LENGTH                0.00000001f

// PC 0x00447940
void CKnockbackInfo::Clean()
{
    m_nReserved4 = 0;
    m_fDistance = 0.0f;
    m_fSpeed = 0.0f;
    m_nReserved16 = 0;
    m_bMove = FALSE;
    m_nGetUpAnimation = -1;
    m_nLandAnimation = -1;
    m_nDirection = KNOCKBACK_DIRECTION_BACK;
    m_nGetUpType = GETUP_TYPE_BACK;
    m_nRow = 0;
    m_vDirection = Vector(0.0f, 0.0f, 0.0f);
    m_bMoving = FALSE;
    m_fWallFactor = 0.0f;
}

// PC 0x00447990
void CKnockbackInfo::ResolveOrientation(int nDirection)
{
    Vector vOrientation = m_pCreature->m_cPositional.m_vOrientation;
    switch (nDirection)
    {
    case KNOCKBACK_DIRECTION_FRONT:
        m_vDirection = vOrientation;
        m_nDirection = KNOCKBACK_DIRECTION_FRONT;
        break;
    case KNOCKBACK_DIRECTION_LEFT:
        m_vDirection.m_fX = -vOrientation.m_fY;
        m_vDirection.m_fY = vOrientation.m_fX;
        m_nDirection = KNOCKBACK_DIRECTION_LEFT;
        break;
    case KNOCKBACK_DIRECTION_RIGHT:
        m_vDirection.m_fX = vOrientation.m_fY;
        m_vDirection.m_fY = -vOrientation.m_fX;
        m_nDirection = KNOCKBACK_DIRECTION_RIGHT;
        break;
    case KNOCKBACK_DIRECTION_BACK:
    default:
        m_vDirection = -vOrientation;
        m_nDirection = KNOCKBACK_DIRECTION_BACK;
        break;
    }
    m_vDirection.m_fZ = 0.0f;
    m_vDirection.Normalize();
}

// PC 0x00447AB0
float CKnockbackInfo::GetTotalAnimLength()
{
    float fLength = 0.0f;
    unsigned int nStyle = m_pCreature->GetCurrentStyle();
    if (!m_pCreature->GetAnimBase() || !m_pCreature->GetAnimBase()->GetModel(255))
    {
        return 0.0f;
    }
    const char* szAnimation = g_pAppBase->GetCombat()->GetMoveName(m_nGetUpAnimation, nStyle);
    m_pCreature->GetAnimBase()->GetModel(255)->GetAnimationInfo((char*)szAnimation, &fLength, NULL);
    int nAnimation = m_nGetUpAnimation;
    float fTotalLength = fLength;
    nAnimation = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nAnimation, nStyle);
    if (nAnimation != -1)
    {
        while (nAnimation != -1)
        {
            szAnimation = g_pAppBase->GetCombat()->GetMoveName(nAnimation, nStyle);
            m_pCreature->GetAnimBase()->GetModel(255)->GetAnimationInfo((char*)szAnimation, &fLength, NULL);
            fTotalLength += fLength;
            nAnimation = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nAnimation, nStyle);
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
int CKnockbackInfo::GetKnockbackDirection(Vector vOrientation, Vector vDirection)
{
    float fDot = vOrientation.m_fX * vDirection.m_fX + vOrientation.m_fY * vDirection.m_fY + vOrientation.m_fZ * vDirection.m_fZ;
    if (fDot >= 0.0f && fDot < KNOCKBACK_SIDE_LIMIT)
    {
        return KNOCKBACK_DIRECTION_FRONT;
    }
    if (fDot >= -1.0f && fDot < -KNOCKBACK_SIDE_LIMIT)
    {
        return KNOCKBACK_DIRECTION_BACK;
    }
    if (vOrientation.m_fX * vDirection.m_fY - vOrientation.m_fY * vDirection.m_fX < 0.0f)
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
            Vector vPosition = m_pCreature->m_cPositional.m_vPosition - m_pCreature->m_pKnockbackInfo->m_vStartPosition;
            vPosition.Normalize();
            vPosition = m_pCreature->m_cPositional.m_vPosition + vPosition * RINGOUT_DISTANCE;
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
            m_pCreature->SetHealth((float)(m_pCreature->GetHealth() * -2), FALSE);
            m_nSteps = 0;
        }
    }
}

// PC 0x00447FB0
BOOL CKnockbackInfo::UseShortKnockback()
{
    BOOL bShort = FALSE;
    if (m_pCreature->GetPersonalSpace() >= SHORT_KNOCKBACK_SPACE && m_pCreature->m_pAppearance->m_nAppearance != APPEARANCE_LONG_KNOCKBACK)
    {
        bShort = TRUE;
    }
    return bShort;
}

// PC 0x00448560
void CKnockbackInfo::ResolveKnockbackDirection(int nDirection)
{
    Vector vOrientation = m_pCreature->m_cPositional.m_vOrientation;
    if (nDirection)
    {
        switch (nDirection)
        {
        case KNOCKBACK_FORCE_BACK:
            m_vDirection = -vOrientation;
            m_nDirection = KNOCKBACK_DIRECTION_BACK;
            break;
        case KNOCKBACK_FORCE_FRONT:
            m_vDirection = vOrientation;
            m_nDirection = KNOCKBACK_DIRECTION_FRONT;
            break;
        case KNOCKBACK_FORCE_LEFT:
            m_vDirection.m_fY = vOrientation.m_fX;
            m_vDirection.m_fX = -vOrientation.m_fY;
            m_nDirection = KNOCKBACK_DIRECTION_LEFT;
            break;
        case KNOCKBACK_FORCE_RIGHT:
            m_vDirection.m_fX = vOrientation.m_fY;
            m_vDirection.m_fY = -vOrientation.m_fX;
            m_nDirection = KNOCKBACK_DIRECTION_RIGHT;
            break;
        default:
            return;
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
            m_vDirection = m_pCreature->m_cPositional.m_vPosition - (pSource->m_cPositional.m_vPosition - pSource->m_cPositional.m_vOrientation * KNOCKBACK_SOURCE_OFFSET);
        }
        else
        {
            m_vDirection = -m_pCreature->m_cPositional.m_vOrientation;
        }
        m_vDirection.m_fZ = 0.0f;
        m_vDirection.Normalize();
        m_nDirection = GetKnockbackDirection(vOrientation, m_vDirection);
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
        m_nGetUpType = GETUP_TYPE_BACK;
        break;
    case KNOCKBACK_DIRECTION_FRONT:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_FRONT;
        m_nGetUpType = GETUP_TYPE_FRONT;
        break;
    case KNOCKBACK_DIRECTION_RIGHT:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_RIGHT;
        m_nGetUpType = GETUP_TYPE_BACK;
        break;
    case KNOCKBACK_DIRECTION_LEFT:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_LEFT;
        m_nGetUpType = GETUP_TYPE_BACK;
        break;
    default:
        m_nGetUpAnimation = KNOCKBACK_ANIMATION_DEFAULT;
        m_nGetUpType = GETUP_TYPE_BACK;
        break;
    }
}

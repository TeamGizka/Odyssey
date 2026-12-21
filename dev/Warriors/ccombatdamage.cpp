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
#include "ccombat.h"
#include "ccombatstyles.h"

#define GETUP_TYPE_FRONT                    5
#define GETUP_TYPE_BACK                     6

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
    m_nReserved8 = 0;
    m_nReserved12 = 0;
    m_nReserved16 = 0;
    m_nReserved64 = 0;
    m_nGetUpAnimation = -1;
    m_nLandAnimation = -1;
    m_nDirection = KNOCKBACK_DIRECTION_BACK;
    m_nGetUpType = GETUP_TYPE_BACK;
    m_nReserved0 = 0;
    m_vDirection = Vector(0.0f, 0.0f, 0.0f);
    m_bMoving = FALSE;
    m_nReserved92 = 0;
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

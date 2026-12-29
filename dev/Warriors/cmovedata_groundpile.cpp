///////////////////////////////////////////////////////////////////////////////
//  cmovedata_groundpile.cpp
//
//  A step of a ground pile that moves towards the player.
///////////////////////////////////////////////////////////////////////////////

#include "cmovedata.h"
#include "cgroundpile.h"

#define GROUNDPILE_ACCELERATION     1000.0f
#define GROUNDPILE_MAX_VELOCITY     40.0f
#define GROUNDPILE_HEIGHT           0.1f

// PC 0x0045CE30
CMoveDataGroundPile::CMoveDataGroundPile(CGroundPile* pGroundPile)
    : CMoveData(NULL)
{
    BOOL bValid;
    m_pGroundPile = pGroundPile;
    if (!m_pGroundPile)
    {
        bValid = FALSE;
    }
    else
    {
        m_vPosition = m_pGroundPile->m_cPositional.GetPosition();
        m_vDesiredPosition = m_pGroundPile->m_cPositional.GetPosition();
        m_vVelocity = Vector(0.0f, 0.0f, 0.0f);
        m_vDesiredOrientation = m_vOrientation;
        bValid = TRUE;
        m_fAcceleration = GROUNDPILE_ACCELERATION;
        m_fSpinRate = 0.0f;
        m_fPersonalSpace = 1.0f;
        m_fHeight = GROUNDPILE_HEIGHT;
        m_fMaxVelocity = GROUNDPILE_MAX_VELOCITY;
        m_nCombatState = 0;
    }
    m_bValid = bValid;
}

// PC 0x0045CF10
void CMoveDataGroundPile::ApplyNewValuesToObject(const Vector& vPosition, const Vector& vOrientation, const Vector& vVelocity)
{
    m_pGroundPile->SetPositionFar(vPosition);
}

int CMoveDataGroundPile::GetBlockingMaterialMask()
{
    return 1;
}

int CMoveDataGroundPile::GetNonBlockingMaterialMask()
{
    return 0;
}

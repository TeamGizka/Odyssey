///////////////////////////////////////////////////////////////////////////////
//  cplayercreature.cpp
//
//  The creature of the player.
///////////////////////////////////////////////////////////////////////////////

#include "cplayercreature.h"

#define PLAYER_MAX_JITTER_FRAMES 30

// PC 0x004E92F0
BOOL CPlayerCreature::ShouldPreventJitter() const
{
    return m_bPreventJitter;
}

// PC 0x004E9300
Vector CPlayerCreature::GetJitterPreviousMovement() const
{
    return m_vJitterPreviousMovement;
}

// PC 0x004E9330
Vector CPlayerCreature::GetJitterPreviousDesiredMovement() const
{
    return m_vJitterPreviousDesiredMovement;
}

// PC 0x004E9360
int CPlayerCreature::GetJitterFrameCount() const
{
    return m_nJitterFrameCount;
}

// PC 0x004E9370
void CPlayerCreature::ClearJittering()
{
    m_bPreventJitter = FALSE;
}

// PC 0x004E9380
void CPlayerCreature::SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount)
{
    if (nFrameCount < PLAYER_MAX_JITTER_FRAMES)
    {
        m_nJitterFrameCount = nFrameCount;
        m_bPreventJitter = TRUE;
        m_vJitterPreviousMovement = vMovement;
        m_vJitterPreviousDesiredMovement = vDesiredMovement;
    }
    else
    {
        m_bPreventJitter = FALSE;
    }
}

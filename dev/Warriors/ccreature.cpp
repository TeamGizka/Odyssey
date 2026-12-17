///////////////////////////////////////////////////////////////////////////////
//  ccreature.cpp
//
//  The creatures of the game world.
///////////////////////////////////////////////////////////////////////////////

#include "CCreature.h"
#include "cgameeffect.h"

// PC 0x004B6D20
void CCreature::RemoveDyingEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DYING, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004B6D40
void CCreature::RemoveDeathEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DEATH, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004B87E0
void CCreature::ResetAppearanceType()
{
    m_nAppearance = ((CResCreature*)m_pStaticCResObject)->m_nAppearance;
}

// PC 0x004B8960
BOOL CCreature::GetIsHenchman()
{
    return m_bIsHenchman;
}

// PC 0x004B8E70
void CCreature::SetTravelGiver(int bTravelGiver)
{
    m_bTravelGiver = bTravelGiver;
}

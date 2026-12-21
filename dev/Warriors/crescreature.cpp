///////////////////////////////////////////////////////////////////////////////
//  crescreature.cpp
//
//  The template of a creature.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "crescreature.h"

#define CREATURE_DEFAULT_TINT       0.5f
#define CREATURE_DEFAULT_STAT       100

// TODO 0x004A68D0 CResCreature::ParseFile(void*)

// PC 0x004A6DF0
CResCreature::CResCreature()
{
    m_vDecalTint = Vector(CREATURE_DEFAULT_TINT, CREATURE_DEFAULT_TINT, CREATURE_DEFAULT_TINT);
    m_nGender = 0;
    m_nReserved212 = 0;
    m_nHealth = CREATURE_DEFAULT_STAT;
    m_nChi = CREATURE_DEFAULT_STAT;
    m_nFocus = CREATURE_DEFAULT_STAT;
    m_nDrunk = CREATURE_DEFAULT_STAT;
    m_nReserved280 = 0;
    m_nAppearance = 0;
    m_nExperienceValue = 0;
    m_nAutoBalance = 0;
    m_nHeadType = -1;
    m_nRank = 1;
    memset(m_aStyles, 0, sizeof(m_aStyles));
}

// PC 0x004A6F50
const CExoString& CResCreature::GetSoundSet()
{
    return m_sSoundSet;
}

///////////////////////////////////////////////////////////////////////////////
//  canimmovestorage.cpp
//
//  One move of a fighting style, a row of the style's 2da.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "cstyleanimstorage.h"
#include "../Math3D/math3d.h"

// PC 0x004088F0
CAnimMoveStorage::CAnimMoveStorage()
{
    m_sAnim = "";
    m_fAnimSpeed = 1.0f;
    m_fMinRange = 0.0f;
    m_fMaxRange = 0.0f;
    m_nHealthDamage = 0;
    m_nChiDamage = 0;
    m_nFocusDamage = 0;
    m_nDrunkDamage = 0;
    m_nEnergyDamage = 0;
    m_nHitSound = -1;
    m_nActiveParts = 0;
    m_nAIMoveType = -1;
    m_nContinueAnim = -1;
    m_nRefractTime = 0;
    m_nTimeBuffer = 0;
    m_nSpellId = -1;
    m_cImpactScript = "";
    m_nEffectId = -1;
    m_nEffectParameter = 0;
    m_nImpactVisualVFXId = -1;
    m_nMoveVisualEffectId = -1;
    m_bUnblockable = FALSE;
    m_bWeaponStreak = 0;
    m_fReserved144 = -1.0f;
    m_nReserved148 = 0;
    m_nReserved152 = 0;
}

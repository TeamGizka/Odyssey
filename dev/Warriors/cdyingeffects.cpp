///////////////////////////////////////////////////////////////////////////////
//  cdyingeffects.cpp
//
//  The ways a creature can die.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "cdyingeffects.h"

// PC 0x00454170
void CDyingEffects::Unload()
{
    if (m_pDeathTypes)
    {
        delete[] m_pDeathTypes;
        m_pDeathTypes = NULL;
    }
}

// PC 0x00454190
void CDyingEffects::Load()
{
    C2DA* p2DA = new C2DA;
    p2DA->SetResRef("dyingType", FALSE);
    p2DA->Load2DArray();
    m_nNumDeathTypes = p2DA->GetNumRows();
    m_pDeathTypes = new CDeathType[m_nNumDeathTypes];
    for (int i = 0; i < m_nNumDeathTypes; i++)
    {
        m_pDeathTypes[i].m_bKeepBody = p2DA->GetINTEntry(i, DYINGTYPE_COLUMN_KEEPBODY);
        m_pDeathTypes[i].m_nFadeStart = p2DA->GetINTEntry(i, DYINGTYPE_COLUMN_FADESTART);
        m_pDeathTypes[i].m_nFadeTime = p2DA->GetINTEntry(i, DYINGTYPE_COLUMN_FADETIME);
        m_pDeathTypes[i].m_nEffect = p2DA->GetINTEntry(i, DYINGTYPE_COLUMN_DEATHEFFECT);
        m_pDeathTypes[i].m_nEffectParameter = p2DA->GetINTEntry(i, DYINGTYPE_COLUMN_EFFECTPARAM);
        m_pDeathTypes[i].m_nOnDie = p2DA->GetINTEntry(i, DYINGTYPE_COLUMN_ONDIE);
    }
    delete p2DA;
}

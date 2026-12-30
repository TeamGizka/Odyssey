///////////////////////////////////////////////////////////////////////////////
//  cfocusrules.cpp
//
//  The effects a creature gains when its focus rises past a threshold.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exo2da.h"
#include "../Math3D/math3d.h"
#include "cfocusrules.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccreature.h"
#include "cgameeffect.h"

int CFocusRules::m_nMaxPackets = 0;
BOOL g_boForceAllowEffects = FALSE;

CExoArrayList<CFocusEffect> CFocusRules::m_aEffects;

// PC 0x00456BA0
CFocusRules::CFocusRules()
{
    LoadRules();
}

// PC 0x004569C0
void CFocusRules::Clean()
{
    m_aEffects.SetSize(0);
}

// PC 0x004569F0
void CFocusRules::LoadRules()
{
    if (m_aEffects.num <= 0)
    {
        C2DA* pFocusEffects = new C2DA("focuseffects", FALSE);
        pFocusEffects->Load2DArray();

        int nNumRows = pFocusEffects->GetNumRows();
        m_aEffects.SetSize(nNumRows);
        for (int nRow = 0; nRow < nNumRows; nRow++)
        {


            float fMagnitude;
            m_aEffects[nRow].m_nThreshold = pFocusEffects->GetINTEntry(nRow, FOCUSEFFECTS_COLUMN_THRESHOLD);
            m_aEffects[nRow].m_nEffect = pFocusEffects->GetINTEntry(nRow, FOCUSEFFECTS_COLUMN_EFFECT);
            m_aEffects[nRow].m_fMagnitude = !pFocusEffects->GetFLOATEntry(nRow, FOCUSEFFECTS_COLUMN_MAGNITUDE, &fMagnitude) ? 0.0f : fMagnitude;
        }

        delete pFocusEffects;
    }
}

// PC 0x00456830
BOOL CFocusRules::ApplyEffects(CCreature* pCreature, int nOldFocus, int nNewFocus)
{
    if (pCreature == NULL)
    {
        return FALSE;
    }

    int nNumEffects = m_aEffects.num;
    for (int i = 0; i < nNumEffects; i++)
    {
        int nThreshold = m_aEffects[i].m_nThreshold;
        if (nThreshold > nOldFocus && nThreshold <= nNewFocus)
        {
            g_boForceAllowEffects = TRUE;
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(m_aEffects[i].m_nEffect, 0);
            pEffect->SetFloat(0, m_aEffects[i].m_fMagnitude);
            pCreature->ApplyEffect(pEffect, FALSE, FALSE);
            g_boForceAllowEffects = FALSE;
        }
    }
    return TRUE;
}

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

int g_boForceAllowEffects = FALSE;

BOOL CFocusRules::m_bApplyingEffects;
CExoArrayList<CFocusEffect> CFocusRules::m_lEffects;

// PC 0x00456830
BOOL CFocusRules::ApplyEffects(CCreature* pCreature, int nOldFocus, int nNewFocus)
{
    if (pCreature == NULL)
    {
        return FALSE;
    }

    int nNumEffects = m_lEffects.num;
    for (int i = 0; i < nNumEffects; i++)
    {
        int nThreshold = m_lEffects[i].m_nThreshold;
        if (nThreshold > nOldFocus && nThreshold <= nNewFocus)
        {
            m_bApplyingEffects = TRUE;
            int nEffect = m_lEffects[i].m_nEffect;
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, 0);
            pEffect->SetFloat(0, m_lEffects[i].m_fMagnitude);
            pCreature->ApplyEffect(pEffect, FALSE, FALSE);
            m_bApplyingEffects = FALSE;
        }
    }
    return TRUE;
}

// PC 0x004569C0
void CFocusRules::Clean()
{
    m_lEffects.SetSize(0);
}

// PC 0x004569F0
void CFocusRules::LoadRules()
{
    if (m_lEffects.num <= 0)
    {
        C2DA* pFocusEffects = new C2DA("focuseffects", FALSE);
        pFocusEffects->Load2DArray();

        int nNumRows = pFocusEffects->GetNumRows();
        m_lEffects.SetSize(nNumRows);
        for (int nRow = 0; nRow < nNumRows; nRow++)
        {
            int nThreshold;
            int nEffect;
            float fMagnitude;
            m_lEffects[nRow].m_nThreshold = pFocusEffects->GetINTEntry(nRow, FOCUSEFFECTS_COLUMN_THRESHOLD, &nThreshold) ? nThreshold : 0;
            m_lEffects[nRow].m_nEffect = pFocusEffects->GetINTEntry(nRow, FOCUSEFFECTS_COLUMN_EFFECT, &nEffect) ? nEffect : 0;
            m_lEffects[nRow].m_fMagnitude = pFocusEffects->GetFLOATEntry(nRow, FOCUSEFFECTS_COLUMN_MAGNITUDE, &fMagnitude) ? fMagnitude : 0.0f;
        }

        delete pFocusEffects;
    }
}

// PC 0x00456BA0
CFocusRules::CFocusRules()
{
    LoadRules();
}

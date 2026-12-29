///////////////////////////////////////////////////////////////////////////////
//  ceffectlodmanager.cpp
///////////////////////////////////////////////////////////////////////////////
#include "ceffectlodmanager.h"
#include "ccrusteffect.h"
#include "cvisualeffect.h"
#include "cappbase.h"
#include "ccampaign.h"

extern const int enableeffectlod = 1;
extern const int visualeffectlodmax = 10;
const float LOD_EFFECT_SPARSE_PERCENT = 0.5f;
int CEffectLodManager::cm_nVisualEffectCount = 0;
BOOL CEffectLodManager::cm_bFreezeAdditions = FALSE;
CExoArrayList<LodEffectDatum> CEffectLodManager::cm_lstLodEffectData;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0050F280
void CEffectLodManager::Clean()
{
    while (cm_lstLodEffectData.num > 0)
    {
        RemoveEffectImpl(cm_lstLodEffectData[0].m_pEffect);
    }
    cm_lstLodEffectData.SetSize(0);
}

// PC 0x0050F3E0
void CEffectLodManager::PruneLodEffectList()
{
    cm_bFreezeAdditions = TRUE;
    while (cm_nVisualEffectCount > visualeffectlodmax)
    {
        if (cm_lstLodEffectData.num == 0)
        {
            g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, "Error: cm_nVisualEffectCount != 0, but cm_lstLodEffectData.GetSize() == 0.  mpeters");
            return;
        }
        LodEffectDatum& cDatum = cm_lstLodEffectData[0];
        void* pEffect = cDatum.m_pEffect;
        if (cDatum.m_nType == LOD_EFFECT_TYPE_VISUAL)
        {
            RemoveLodEffect((CVisualEffect*)pEffect);
            ((CVisualEffect*)pEffect)->SetDeletedByLod();
        }
        else
        {
            RemoveLodEffect((CCrustEffect*)pEffect);
            ((CCrustEffect*)pEffect)->SetDeletedByLod();
        }
    }
    cm_bFreezeAdditions = FALSE;
}

// PC 0x0050F2D0
void CEffectLodManager::AddLodEffect(CVisualEffect* pEffect)
{
    if (!cm_bFreezeAdditions)
    {
        LodEffectDatum cDatum = { LOD_EFFECT_TYPE_VISUAL, pEffect, 1 };
        cm_lstLodEffectData.Add(cDatum);
        cm_nVisualEffectCount += cm_lstLodEffectData[cm_lstLodEffectData.num - 1].m_nWeight;
    }
}

// PC 0x0050F350
void CEffectLodManager::AddLodEffect(CCrustEffect* pEffect)
{
    if (!cm_bFreezeAdditions)
    {
        LodEffectDatum cDatum = { LOD_EFFECT_TYPE_CRUST, pEffect, 1 };
        cm_lstLodEffectData.Add(cDatum);
        cm_nVisualEffectCount += cm_lstLodEffectData[cm_lstLodEffectData.num - 1].m_nWeight;
    }
}

// PC 0x0050F3D0
void CEffectLodManager::RemoveLodEffect(CVisualEffect* pEffect)
{
    RemoveEffectImpl(pEffect);
}

void CEffectLodManager::RemoveLodEffect(CCrustEffect* pEffect)
{
    RemoveEffectImpl(pEffect);
}

// PC 0x0050F160
void CEffectLodManager::RemoveEffectImpl(void* pEffect)
{
    int nSize = cm_lstLodEffectData.num;
    for (int nIndex = 0; nIndex < nSize; nIndex++)
    {
        if (cm_lstLodEffectData[nIndex].m_pEffect == pEffect)
        {
            cm_nVisualEffectCount -= cm_lstLodEffectData[nIndex].m_nWeight;
            cm_lstLodEffectData.DelIndex(nIndex);
            return;
        }
    }
}

// PC 0x0050F050
BOOL CEffectLodManager::IsEffectLodEnabled()
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    return enableeffectlod && pCampaign != NULL && pCampaign->GetHexGridSize() <= 0;
}

float CEffectLodManager::GetPercentPopulated()
{
    float fPercent = cm_nVisualEffectCount * 0.1f;
    return 1.0f < fPercent ? 1.0f : fPercent;
}

// PC 0x0050F080
BOOL CEffectLodManager::AllowDustpuffs()
{
    if (IsEffectLodEnabled())
    {
        return GetPercentPopulated() <= LOD_EFFECT_SPARSE_PERCENT;
    }
    return TRUE;
}

BOOL CEffectLodManager::AllowFootsteps()
{
    if (IsEffectLodEnabled())
    {
        return GetPercentPopulated() <= LOD_EFFECT_SPARSE_PERCENT;
    }
    return TRUE;
}

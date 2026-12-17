#ifndef _CEFFECTLODMANAGER_H_
#define _CEFFECTLODMANAGER_H_

#include "exobase.h"

class CVisualEffect;
class CCrustEffect;

///////////////////////////////////////////////////////////////////////////////
//  CEffectLodManager
//
//  Keeps the count of the visual and crust effects that may be dropped when
//  too many play at once, and removes the oldest ones past the limit.
///////////////////////////////////////////////////////////////////////////////

#define EFFECT_LOD_MAX_EFFECTS      10

#define LOD_EFFECT_TYPE_VISUAL      0
#define LOD_EFFECT_TYPE_CRUST       1

struct LodEffectDatum
{
    int m_nType;
    void* m_pEffect;
    int m_nWeight;
};

class CEffectLodManager
{
public:
    static BOOL IsEffectLodEnabled();
    static BOOL AllowDustpuffs();
    static BOOL AllowFootsteps();
    static float GetPercentPopulated()
    {
        float fPercent = cm_nVisualEffectCount * 0.1f;
        return 1.0f < fPercent ? 1.0f : fPercent;
    }

    static void Clean();
    static void AddLodEffect(CVisualEffect* pEffect);
    static void AddLodEffect(CCrustEffect* pEffect);
    static void RemoveLodEffect(CVisualEffect* pEffect);
    static void RemoveLodEffect(CCrustEffect* pEffect);
    static void PruneLodEffectList();

private:
    static void RemoveEffectImpl(void* pEffect);

    static int cm_nVisualEffectCount;
    static BOOL cm_bFreezeAdditions;
    static CExoArrayList<LodEffectDatum> cm_lstLodEffectData;
};

#endif

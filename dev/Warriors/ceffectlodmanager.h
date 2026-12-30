#ifndef _CEFFECTLODMANAGER_H_
#define _CEFFECTLODMANAGER_H_

#include "exobase.h"

class CVisualEffect;
class CCrustEffect;

//
//
//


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
    static float GetPercentPopulated();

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

extern const int enableeffectlod;
extern const int visualeffectlodmax;

#endif

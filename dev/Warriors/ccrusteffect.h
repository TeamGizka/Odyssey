#ifndef _CCRUSTEFFECT_H_
#define _CCRUSTEFFECT_H_

#include "exobase.h"
#include "cobjectid.h"
#include "cgameobject_visualeffects.h"

///////////////////////////////////////////////////////////////////////////////
//  CCrustEffect
//
//  An effect drawn as a crust over a creature's model: the declaration the
//  creature needs.
///////////////////////////////////////////////////////////////////////////////

#define CRUST_EFFECT_HEALING_DURATION 10
#define CRUST_EFFECT_CHI_MODE       16
#define CRUST_EFFECT_BLOCK          141
#define CRUST_EFFECT_GENERIC_UNBLOCKABLE 142
#define CRUST_EFFECT_UNBLOCKABLE_STATUS 174
#define CRUST_EFFECT_NO_CHI         180
#define CRUST_EFFECT_SLAM           182
#define CRUST_EFFECT_BLOCK_HIT      183
#define CRUST_EFFECT_BLOCK_HIT_LARGE 189
#define CRUST_EFFECT_BLOCK_LARGE    190
#define CRUST_EFFECT_SLAM_LARGE     191
#define CRUST_EFFECT_HARMONIC_START 241
#define CRUST_EFFECT_WFLOWER_CHAI_DIALOG 250
#define CRUST_EFFECT_WFLOWER_YAHZ_DIALOG 251

class CCrustEffect
{
public:
    static BOOL IsEffectActive(CObjectId oidTarget, int nEffect, int bAny);
    static BOOL IsEffectActive(CObjectId oidTarget, CCrustEffect* pEffect);
    static void Finish(CObjectId oidTarget, int nEffect, int bInstant);
    static void Finish(CCrustEffect* pEffect, int bInstant);
    static void FinishWithAnimation(CObjectId oidTarget, int nEffect, CExoString& sAnimation, int bInstant);
    static void RestorePostponedEffects(CObjectId oidTarget);
    static void Clean();
    static CCrustEffect* Create(int nEffect, CObjectId oidTarget, EffectLodability nLod, int nDuration, int bLoop, int bInstant, int bAttach);
    void SetDeletedByLod();
};

#endif

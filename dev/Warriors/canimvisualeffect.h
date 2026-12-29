#ifndef _CANIMVISUALEFFECT_H_
#define _CANIMVISUALEFFECT_H_

#include "canimbase.h"

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseProjectile, CAnimBaseVisualEffect
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseProjectile : public CAnimBase
{
public:
    CAnimBaseProjectile() { m_nAnimationType = ANIMATION_TYPE_PROJECTILE; }
    virtual ~CAnimBaseProjectile() {}
};

class CAnimBaseVisualEffect : public CAnimBase
{
public:
    CAnimBaseVisualEffect();
    virtual ~CAnimBaseVisualEffect();

    virtual BOOL LoadModel(CResRef cResRef, unsigned char nType);
};

#endif

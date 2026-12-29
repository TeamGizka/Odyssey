#ifndef _CANIMVISUALEFFECT_H_
#define _CANIMVISUALEFFECT_H_

#include <stdlib.h>
#include "canimbase.h"

// A random value from 0 up to 1
inline float RandomFraction()
{
    float fRandom = rand() * (1.0f / 32768.0f);
    return fRandom;
}

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseProjectile, CAnimBaseVisualEffect
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseProjectile : public CAnimBase
{
public:
    CAnimBaseProjectile() { m_nAnimationType = ANIMATION_TYPE_PROJECTILE; }
};

class CAnimBaseVisualEffect : public CAnimBase
{
public:
    CAnimBaseVisualEffect();
    virtual ~CAnimBaseVisualEffect();

    virtual BOOL LoadModel(CResRef cResRef, unsigned char nType);
};

#endif

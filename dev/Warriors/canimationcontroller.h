#ifndef _CANIMATIONCONTROLLER_H_
#define _CANIMATIONCONTROLLER_H_

#include "exobase.h"

class CCreature;
class CAnimation;

///////////////////////////////////////////////////////////////////////////////
//  CAnimationController
///////////////////////////////////////////////////////////////////////////////

#define ANIMATION_PAUSE         8

class CAnimationController
{
public:
    CAnimationController();

    void Init(CCreature* pCreature);

    int SetAnimation(unsigned short nAnimation, float fSpeed, int bLoop, float fBlend, CAnimation* pAnimation);
    int PlayAnimationBySpeed(int nAnimation, int bLoop);

    CCreature* m_pCreature;
    int m_nCurrentAnimation;
};

#endif

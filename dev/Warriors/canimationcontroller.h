#ifndef _CANIMATIONCONTROLLER_H_
#define _CANIMATIONCONTROLLER_H_

#include "exobase.h"

class CCreature;
class CAnimation;

///////////////////////////////////////////////////////////////////////////////
//  CAnimationController
///////////////////////////////////////////////////////////////////////////////

#define ANIMATION_WALK          0
#define ANIMATION_COMBAT_WALK   2
#define ANIMATION_RUN           4
#define ANIMATION_PAUSE         8
#define ANIMATION_SLOW_RUN      28
#define ANIMATION_HELPLESS      98
#define ANIMATION_SUPERRUN      270

class CAnimationController
{
public:
    CAnimationController();

    void Init(CCreature* pCreature);

    int SetAnimation(unsigned short nAnimation, float fSpeed, int bLoop, float fBlend, CAnimation* pAnimation);
    int PlayAnimationControlled(const CExoString& sAnimation, float fSpeed, int bLoop, float fBlend, float fLength);
    int GetAnimationBySpeed(int nDirection, int bLoop, float& fAnimationSpeed);
    int PlayAnimationBySpeed(int nDirection, int bLoop);

    CCreature* m_pCreature;
    int m_nCurrentAnimation;
    int GetCurrentAnimation() { return m_nCurrentAnimation; }
};

#endif

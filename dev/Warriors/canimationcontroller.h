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
#define ANIMATION_JOG           28
#define ANIMATION_FAINT_PAUSE   98
#define ANIMATION_SUPERRUN      270

class CAnimationController
{
public:
    CAnimationController();

    void Init(CCreature* pCreature);

    BOOL SetAnimation(unsigned short nAnimation, float fSpeed, int nPlayFlags, float fBlend = 0.0f, CAnimation* pAnimation = NULL);
    int PlayAnimationControlled(const CExoString& sAnimation, float fSpeed, BOOL bLoop, float fBlend, float fLength);
    int GetAnimationBySpeed(int nDirection, int nPlayFlags, float& fAnimationSpeed);
    BOOL PlayAnimationBySpeed(int nDirection, int nPlayFlags);
    void Deactivate();
    BOOL Update(unsigned long);

    CCreature* m_pCreature;
    int m_nCurrentAnimation;
    int GetCurrentAnimation() { return m_nCurrentAnimation; }
};

#endif

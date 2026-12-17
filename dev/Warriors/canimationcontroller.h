#ifndef _CANIMATIONCONTROLLER_H_
#define _CANIMATIONCONTROLLER_H_

#include "exobase.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CAnimationController
///////////////////////////////////////////////////////////////////////////////

class CAnimationController
{
public:
    CAnimationController()
    {
        m_pCreature = NULL;
        m_nCurrentAnimation = -1;
    }

    void Init(CCreature* pCreature)
    {
        m_pCreature = pCreature;
        m_nCurrentAnimation = -1;
    }

    CCreature* m_pCreature;
    int m_nCurrentAnimation;
};

#endif

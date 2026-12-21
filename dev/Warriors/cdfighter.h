#ifndef _CDFIGHTER_H_
#define _CDFIGHTER_H_

#include "cdtree.h"

class CCreature;

#define CDFIGHTER_MAX_PARTS     14

///////////////////////////////////////////////////////////////////////////////
//  CCdFighter
//
//  The collision parts of a fighting creature (100 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCdFighter : public CCdTree
{
public:
    CCdFighter(CCreature* pCreature, int nSkeleton);

    void AttachWeapons(CCdTree* pRight, int nRight, CCdTree* pLeft, int nLeft);

    PartCollision* m_apFighterParts[CDFIGHTER_MAX_PARTS]; // +44
};

#endif

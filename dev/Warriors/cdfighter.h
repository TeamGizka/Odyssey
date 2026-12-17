#ifndef _CDFIGHTER_H_
#define _CDFIGHTER_H_

#include "cdtree.h"

///////////////////////////////////////////////////////////////////////////////
//  CCdFighter
//
//  The collision parts of a fighting creature (100 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCdFighter : public CCdTree
{
public:
    int AttachWeapons(CCdTree* pRight, int nRight, CCdTree* pLeft, int nLeft);

    unsigned char m_pReserved44[56];        // +44, not named yet
};

#endif

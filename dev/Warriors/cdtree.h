#ifndef _CDTREE_H_
#define _CDTREE_H_

#include "exobase.h"

class Part;
class Gob;

// The collision parts of a creature
#define CDTREE_PART_FOOT_LEFT   5
#define CDTREE_PART_FOOT_RIGHT  7

///////////////////////////////////////////////////////////////////////////////
//  CCdTree
//
//  The collision parts of a model (44 bytes): the declaration the creature
//  needs.
///////////////////////////////////////////////////////////////////////////////

class CCdTree
{
public:
    CCdTree();
    virtual ~CCdTree();

    int BuildUnknown(Gob* pGob, int nFlags);
    int AttackViciously(CCdTree& cOther, float fTime);
    int AttackSphereViciously(Vector& vCenter, float fRadius);

    unsigned char m_pReserved4[16];         // +4, not named yet
    Part** m_ppParts;                       // +20
    unsigned char m_pReserved24[20];        // +24, not named yet
};

#endif

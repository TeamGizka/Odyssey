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
    CCdFighter();
    CCdFighter(CCreature* pCreature, int nSkeleton);
    // PC 0x00453840
    virtual ~CCdFighter() {}

    void AttachWeapons(CCdTree* pRight, int nRight, CCdTree* pLeft, int nLeft);
    void Init(CCreature* pCreature);

    PartCollision* m_apFighterParts[CDFIGHTER_MAX_PARTS]; // +44

    static char* m_PartNamesAux[];
    static char* m_PartNamesAuxGolem[];
    static char* m_PartNamesAuxRat[];
    static char* m_PartNamesAuxToad[];
    static char* m_PartNamesAuxElephant[];
    static char* m_PartNamesAuxBull[];
    static char* m_PartNamesAuxHorse[];
    static char* m_PartNamesAuxFox[];
    static char* m_PartNamesAuxDweller[];
};

#endif

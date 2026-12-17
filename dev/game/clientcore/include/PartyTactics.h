#ifndef PARTYTACTICS_H
#define PARTYTACTICS_H

#include "../SmartData/SmartObject.h"

class PartyTactics : public SmartData::SmartObject
{
public:
    virtual ~PartyTactics();

    unsigned char m_aTacticsData[156];
};

#endif // PARTYTACTICS_H

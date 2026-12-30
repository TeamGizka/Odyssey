#ifndef PARTYTACTICS_H
#define PARTYTACTICS_H

#include "../SmartData/SmartObject.h"

class PartyTactics : public SmartData::SmartObject
{
public:
    PartyTactics(unsigned int a_oidOwner);
    virtual ~PartyTactics();

    unsigned char m_aTacticsData[156];
};

#endif // PARTYTACTICS_H

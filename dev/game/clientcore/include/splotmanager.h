#ifndef SPLOTMANAGER_H
#define SPLOTMANAGER_H

#include "../SmartData/Attribute.h"

class CPlotManager
{
public:
    unsigned char m_aPlotState[168];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> m_attrEnabled;
};

#endif // SPLOTMANAGER_H

#ifndef WORLDDATABASE_H
#define WORLDDATABASE_H

#include "../BaseClasses/ECString.h"
#include "ResourceProxy.h"

class WorldDatabase
{
public:
    static int s_nImmediatePriority;
    static int s_nHighPriority;
    static int s_nDefaultPriority;

    static ResourceProxy RequestResource(const ECBase::ECString& a_sName, int a_nPriority = s_nDefaultPriority);
    static ResourceProxy DemandResource(const ECBase::ECString& a_sName, int a_nPriority = s_nDefaultPriority);
};

#endif // WORLDDATABASE_H

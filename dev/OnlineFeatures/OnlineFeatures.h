#ifndef ONLINEFEATURES_H
#define ONLINEFEATURES_H

#include "../Shared/BaseClasses/ECString.h"

const unsigned int TELEMETRY_CATEGORY_GAME = 0x47414D45;
const unsigned int TELEMETRY_EVENT_BACKPACK_FULL = 0x49425447;

class Telemetry
{
public:
    void SendEvent(unsigned int a_nCategory, unsigned int a_nEvent, const ECBase::ECString& a_sData, int a_nFlags);
};

namespace ECResMan
{
class ErfSource;
}

class PRCContentManager
{
public:
    bool CanOpenERF(ECResMan::ErfSource* a_pSource);
};

class OnlineFeatures
{
public:
    static OnlineFeatures* GetInstance();
    Telemetry* GetTelemetry();
    PRCContentManager* GetContentManager();
};

#endif // ONLINEFEATURES_H

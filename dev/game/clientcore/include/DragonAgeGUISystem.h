#ifndef DRAGONAGEGUISYSTEM_H
#define DRAGONAGEGUISYSTEM_H

#include "../SmartData/SmartObject.h"

namespace GUI
{

class DragonAgeGUISystem : public SmartData::SmartObject
{
public:
    void SetSelectedChar(unsigned int a_nId);
    void UpdateMinimap(int a_nUpdate, ECBase::ECDynArray<unsigned int>& a_aIds, float a_fDeltaTime);

    unsigned char m_aGUIState[240];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMinimapOpen;
};

}

#endif // DRAGONAGEGUISYSTEM_H

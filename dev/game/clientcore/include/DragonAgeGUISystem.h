#ifndef DRAGONAGEGUISYSTEM_H
#define DRAGONAGEGUISYSTEM_H

#include "../SmartData/SmartObject.h"

namespace GUI
{

class DragonAgeGUISystem : public SmartData::SmartObject
{
public:
    void SetSelectedChar(unsigned int a_nId);
};

}

#endif // DRAGONAGEGUISYSTEM_H
